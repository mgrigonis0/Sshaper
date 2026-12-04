// Sshaper: the controller (main thread): the brain and the engine together. The Max wrapper and the offline tests
// drive the device only through this, so what the tests play is what Live plays.
#pragma once
#include "brain.h"
#include "synth.h"

#include <cstdio>
#include <string>

namespace sh {

class Controller {
public:
    Brain brain;
    Engine engine;

    explicit Controller(uint64_t seed) : brain(seed) {
        engine.send(SET_LINE, brain.makeLine().release());
        engine.send(SET_MLINE, brain.makeMoveLine().release());
        engine.send(SET_PLAY, new PlayData());
        setEq(eq_);
    }

    // a circle held (or dragged): arc 0 top (add), 1 lower right (blend / change), 2 lower left (prune);
    // along 0..1 left to right seen from the centre; strength 0..1 (the distance from the centre)
    void pull(int circle, int arc, double along, double strength) {
        if (brain.pull(circle, arc, along, strength)) {
            if (circle == SOUND) {
                PreviewData* pd = new PreviewData(); pd->plan = brain.previewPlan();
                engine.send(SET_MPREVIEW, nullptr);
                engine.send(SET_PREVIEW, pd);
            } else {
                MovePreviewData* pd = new MovePreviewData(); pd->plan = brain.previewMove();
                engine.send(SET_PREVIEW, nullptr);
                engine.send(SET_MPREVIEW, pd);
            }
        }
        engine.previewT = (float)brain.strength();
    }
    // let go: commit what is heard; true when a commit was made
    bool release() {
        const bool made = brain.release();
        if (made) sendLines(brain.lastLine());   // (before the preview goes: no gap)
        engine.send(SET_PREVIEW, nullptr);
        engine.send(SET_MPREVIEW, nullptr);
        return made;
    }
    bool undo() {
        if (!brain.undo()) return false;
        sendLines(brain.lastLine());
        return true;
    }
    // the Reroll button: a new simple start sound; both lines start over
    void reroll() {
        brain.reroll();
        sendLines(-1);
        engine.send(SET_PREVIEW, nullptr);
        engine.send(SET_MPREVIEW, nullptr);
    }
    // a circle's re-deal button (nothing is committed; a hold in progress is dropped)
    void redeal(int circle) {
        brain.redeal(circle);
        engine.send(SET_PREVIEW, nullptr);
        engine.send(SET_MPREVIEW, nullptr);
    }
    // the TONE dials (agreed 12-03, mockup v05; stretch 12-04)
    void setTone(double inhDb, double noiseDb, double tiltDbOct, double stretchSt) {
        engine.inhDb = (float)inhDb; engine.noiseDb = (float)noiseDb; engine.tiltDb = (float)tiltDbOct; engine.stretchSt = (float)stretchSt;
    }
    // FOLLOW (agreed 12-04): 5 .. 100 %, toward the anchor note (MIDI)
    void setFollow(double inh, double noise, double anchorNote) {
        engine.followInh = (float)std::max(0.05, std::min(1.0, inh));
        engine.followNoise = (float)std::max(0.05, std::min(1.0, noise));
        engine.anchorHz = (float)(440.0 * std::pow(2.0, (anchorNote - 69) / 12.0));
    }
    // the EQ curve (agreed 12-04): p = low shelf oct, dB; bump 1 oct, dB; bump 2 oct, dB; high shelf oct, dB (octaves
    // from the played note); the filter's cutoff (octaves from the note) and resonance (0..1)
    void setEq(const double* p) {
        bool same = haveEq_;
        for (int i = 0; i < 8; i++) { if (eq_[i] != p[i]) same = false; eq_[i] = p[i]; }
        if (same) return;
        haveEq_ = true;
        bool flat = true;
        for (int i = 1; i < 8; i += 2) if (std::fabs(p[i]) > 1e-9) flat = false;
        if (flat) { engine.send(SET_EQ, nullptr); return; }
        EqTable* t = new EqTable();
        for (int i = 0; i < EQ_N; i++) t->db[i] = Engine::eqDb(EQ_LO + i / 32.0, p);
        engine.send(SET_EQ, t);
    }
    void setFilter(double cutoffOct, double res) { engine.filterOct = (float)cutoffOct; engine.filterRes = (float)res; }
    // the filter envelope: start and hold in octaves from the cutoff; times in seconds
    void setFilterEnv(double start, double a, double d, double hold, double r) {
        engine.fStart = (float)start; engine.fA = (float)a; engine.fD = (float)d; engine.fHold = (float)hold; engine.fR = (float)r;
    }
    // the volume envelope (AMP): seconds, sustain in dB
    void setAmpEnv(double a, double d, double sDb, double r) {
        engine.aA = (float)a; engine.aD = (float)d; engine.aS = (float)(sDb <= -60 ? 0 : std::pow(10.0, sDb / 20)); engine.aR = (float)r;
    }
    void setCursor(int line, double p) {
        if (line == TIMBRE) { brain.setCursor(p); engine.cursor = (float)brain.cursor(); }
        else { brain.setMCursor(p); engine.mcursor = (float)brain.mcursor(); }
    }
    void setFadeLen(double share) {
        if (std::fabs(share - brain.fadeLen()) < 1e-9) return;
        brain.setFadeLen(share);
        engine.send(SET_LINE, brain.makeLine().release());
    }
    void setPlay(const PlayData& p) { engine.send(SET_PLAY, new PlayData(p)); }
    void collect() { engine.collect(); }
    // a saved state put back (state.h)
    void restored() { sendLines(-1); }

    // the header readouts
    std::string soundInfo() const { char b[64]; std::snprintf(b, sizeof b, "%d blocks", brain.blocksAt(brain.cursor())); return b; }
    std::string moveInfo() const { char b[64]; std::snprintf(b, sizeof b, "%d wobbling", brain.movingAt(brain.cursor(), brain.mcursor())); return b; }

private:
    double eq_[8] = {0, 0, 2, 0, 4, 0, 6, 0};
    bool haveEq_ = false;

    // the line(s) a commit / undo changed, and the cursors (a jump, no glide); -1: both
    void sendLines(int which) {
        if (which != MOTION) engine.send(SET_LINE, brain.makeLine().release());
        if (which != TIMBRE) engine.send(SET_MLINE, brain.makeMoveLine().release());
        engine.cursor = (float)brain.cursor(); engine.mcursor = (float)brain.mcursor();
        engine.cursorJumps++; engine.mcursorJumps++;
    }
};

}  // namespace sh
