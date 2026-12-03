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
        engine.send(SET_PLAY, new PlayData());
    }

    // a circle held (or dragged): arc 0 top (add), 1 lower right (blend / change), 2 lower left (prune);
    // along 0..1 left to right seen from the centre; strength 0..1 (the distance from the centre)
    void pull(int circle, int arc, double along, double strength) {
        if (brain.pull(circle, arc, along, strength)) {
            PreviewData* pd = new PreviewData();
            pd->plan = brain.previewPlan();
            engine.send(SET_PREVIEW, pd);
        }
        engine.previewT = (float)brain.strength();
    }
    // let go: commit what is heard; true when a commit was made
    bool release() {
        const bool made = brain.release();
        if (made) engine.send(SET_LINE, brain.makeLine().release());   // (before the preview goes: no gap)
        engine.cursor = (float)brain.cursor();
        if (made) engine.cursorJumps++;
        engine.send(SET_PREVIEW, nullptr);
        return made;
    }
    bool undo() {
        if (!brain.undo()) return false;
        engine.send(SET_LINE, brain.makeLine().release());
        engine.cursor = (float)brain.cursor();
        engine.cursorJumps++;
        return true;
    }
    // the Reroll button: a new simple start sound, committed at the end of the line
    void reroll() {
        brain.reroll();
        engine.send(SET_LINE, brain.makeLine().release());
        engine.cursor = (float)brain.cursor();
        engine.cursorJumps++;
        engine.send(SET_PREVIEW, nullptr);
    }
    // a circle's re-deal button (nothing is committed; a hold in progress is dropped)
    void redeal(int circle) { brain.redeal(circle); engine.send(SET_PREVIEW, nullptr); }
    // the TONE dials (agreed 12-03, mockup v05)
    void setTone(double harmDb, double noiseDb, double tiltDbOct) {
        engine.harmDb = (float)harmDb; engine.noiseDb = (float)noiseDb; engine.tiltDb = (float)tiltDbOct;
    }
    void setCursor(double p) { brain.setCursor(p); engine.cursor = (float)brain.cursor(); }
    void setFadeLen(double share) {
        if (std::fabs(share - brain.fadeLen()) < 1e-9) return;
        brain.setFadeLen(share);
        engine.send(SET_LINE, brain.makeLine().release());
    }
    void setPlay(const PlayData& p) { engine.send(SET_PLAY, new PlayData(p)); }
    void collect() { engine.collect(); }

    // the header readouts
    std::string soundInfo() const { return info(SOUND); }
    std::string moveInfo() const { return info(MOVE); }

private:
    std::string info(int circle) const {
        char b[64];
        const double p = brain.cursor();
        std::snprintf(b, sizeof b, circle == SOUND ? "%d blocks" : "%d groups", circle == SOUND ? brain.blocksAt(p) : brain.groupsAt(p));
        return b;
    }
};

}  // namespace sh
