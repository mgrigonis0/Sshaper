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
        engine.send(SET_ALINE, brain.makeAmpLine().release());
        engine.send(SET_PLAY, new PlayData());
        engine.send(SET_SHAPE, makeShapes());
        setEq(eq_);
    }

    // a circle held (or dragged): arc 0 top (add), 1 lower right (blend / change), 2 lower left (prune);
    // along 0..1 left to right seen from the centre; strength 0..1 (the distance from the centre)
    void pull(int circle, int arc, double along, double strength) {
        if (brain.pull(circle, arc, along, strength)) {
            if (circle == SOUND) soundPreview();
            else movePreview();   // (08a: + previews the movement, AMP the drift, CALM both)
        }
        engine.previewT = (float)brain.strength();
    }
    // a SWEEP pull (08b): the sound circle, arc, the band f0 .. f1 (0 low .. 1 high), the strength
    void sweep(int arc, double f0, double f1, double strength, double along = -1) {
        if (brain.sweep(arc, f0, f1, strength, along)) soundPreview();
        engine.previewT = (float)brain.strength();
    }
    // a MOVEMENT sweep (09a): arc, the band f0 .. f1, the speed the press set (WOBBLE: turn s; AMP: bars), the strength;
    // along: CALM's amount (few .. all; < 0: all)
    void msweep(int arc, double f0, double f1, double speed, double strength, double along = -1) {
        if (brain.msweep(arc, f0, f1, speed, strength, along)) movePreview();
        engine.previewT = (float)brain.strength();
    }
    // let go: commit what is heard; true when a commit was made
    bool release() {
        const bool made = brain.release();
        if (made) sendLines(brain.lastLine());   // (before the preview goes: no gap)
        dropPreviews();
        return made;
    }
    // 12h: a SHAPE wheel held (shape.h): wheel 0 add, 1 take away; arc = the line (REVOICE, VOWEL, FM); along
    // where the press was; f0 .. f1 the puck's band; s its strength
    void shapePull(int wheel, int arc, double along, double f0, double f1, double s) {
        if (!brain.shapePull(wheel, arc, along, f0, f1, s)) return;
        ShapePreview* p = new ShapePreview();
        p->line = brain.shapeArc(); p->t = brain.shapeHeld();
        engine.send(SET_SPREVIEW, p);
    }
    bool shapeRelease() {
        const bool made = brain.shapeRelease();
        if (made) sendLines(brain.lastLine());
        engine.send(SET_SPREVIEW, nullptr);
        return made;
    }
    // 12h, RANDOM COMMIT (user 13:45): lane l (0 .. 5) gets one fully random wheel commit
    bool randomCommit(int l) {
        bool made = false;
        // 15d (user 12-15: "yes, make it retry"): a random stroke that changes nothing (a take-away on an empty lane, a
        // band where nothing can change) is rolled again, up to RANDOM_TRIES times, so every lane that is on gets its point
        for (int t = 0; t < RANDOM_TRIES && !made; t++) {
            if (l >= 3 && l < NLANES) made = brain.randomShape(l - 3);
            else if (l >= 0 && l < 3) {
                Rng& r = rng_;
                const double along = r.uni(), s = r.range(0.1, 1.0);
                if (l == TIMBRE) brain.pull(SOUND, r.irange(0, 2), along, s);
                else if (l == MOTION) brain.pull(MOVE, r.uni() < 0.5 ? ADD : PRUNE, along, s);
                else brain.pull(MOVE, r.uni() < 0.5 ? ARC2 : PRUNE, along, s);
                made = brain.release();
            }
        }
        if (made && !batch_) sendLines(brain.lastLine());
        dropPreviews();
        return made;
    }
    // 15d (mockup v5: "x16" beside RANDOM COMMIT's Roll): n rounds of a commit on every lane on in bits; one Undo takes
    // the whole batch back (user 12-15: "yes, all at once"); the engine gets the lines once, at the end
    bool randomCommits(int bits, int n) {
        n = std::max(1, std::min(RANDOM_N_MAX, n));
        bool any = false;
        batch_ = true;
        brain.beginGroup();
        for (int k = 0; k < n; k++) for (int l = 0; l < NLANES; l++) if (bits & (1 << l)) any |= randomCommit(l);
        brain.endGroup();
        batch_ = false;
        if (any) sendLines(-1);
        return any;
    }
    // 12h: KEY (0 .. 11 over C), SCALE (shape.h: 0 off), PITCH (semitones)
    void setKey(int k) { engine.keyRoot = ((k % 12) + 12) % 12; }
    void setScale(int s) { engine.scaleIdx = std::max(0, std::min(NSCALES - 1, s)); }
    void setPitch(double st) { engine.pitchSt = (float)std::max(-PITCH_MAX, std::min(PITCH_MAX, st)); }
    // 15e (mockup v6): a point deleted on POINTS (lane 0 .. 5), undoable
    bool deletePoint(int l, int k) {
        if (!brain.deletePoint(l, k)) return false;
        sendLines(brain.lastLine());
        dropPreviews();
        return true;
    }
    bool undo() {
        if (!brain.undo()) return false;
        if (brain.lastLine() != CLEARED) sendLines(brain.lastLine());   // (a lane's clear: the wrapper puts it back)
        return true;
    }
    // the Reset button (Reroll until 05a): a new simple start sound; both lines start over (the wrapper resets the
    // parameters)
    void reroll() {
        brain.reroll();
        sendLines(-1);
        dropPreviews();
    }
    // 15c (the redesign's re-roll / cancel strip): the held pull rolled again (its picks), or dropped (nothing kept)
    bool rerollHold() { return brain.rerollHold(); }
    void cancelHold() {
        if (brain.shapeHolding()) brain.shapeCancel(); else brain.cancel();
        dropPreviews();
    }
    // 15c: VOWEL STRENGTH (-2 .. 2: 1 as drawn, past 1 deeper, below 0 the curve turned over: its peaks become notches)
    void setVowAmt(double a) { engine.vowAmt = (float)std::max(-VOW_AMT_MAX, std::min(VOW_AMT_MAX, a)); }
    // a circle's re-deal button (nothing is committed; a hold in progress is dropped)
    void redeal(int circle) {
        brain.redeal(circle);
        dropPreviews();
    }
    // the TONE levels (agreed 12-03, mockup v05; stretch 12-04; 11a: the harmonic layer's level, the tilt gone), dB
    void setTone(double inhDb, double noiseDb, double harmDb = 0, double stretchSt = 0) {
        engine.inhDb = (float)inhDb; engine.noiseDb = (float)noiseDb; engine.harmDb = (float)harmDb; engine.stretchSt = (float)stretchSt;
    }
    // 11a (user 12-11): DRIFT, cents (0 .. DRIFT_MAX); WIDTH, 0 .. 1
    void setDrift(double ct) { engine.driftCt = (float)std::max(0.0, std::min(DRIFT_MAX, ct)); }
    // 12h: SHIMMER, cents (0 .. SHIMMER_MAX): the two copies' wander
    void setShimmer(double ct) { engine.shimmerCt = (float)std::max(0.0, std::min(SHIMMER_MAX, ct)); }
    // 15d: RATE, every Road and Seq interval scaled (1/16x .. 16x, 1 = as drawn); REVOICE CURVE (-1 .. 1, 0 even)
    void setRate(double r) { engine.laneRate = (float)std::max(RATE_LO, std::min(RATE_HI, r)); }
    void setRvCurve(double c) { engine.rvCurve = (float)std::max(-1.0, std::min(1.0, c)); }
    // 21a (the EDIT page): a lane's CURVE (-1 .. 1; REVOICE's: setRvCurve), RATE (x the global), OFFSET (0 .. 1 of its
    // Seq), MUTE (not TIMBRE); the globals CURVE AMT (-1 .. 1) and OFFSET (0 .. 1); Live's transport started
    void setLaneCurve(int l, double c) { if (l == 3) setRvCurve(c); else if (l >= 0 && l < NLANES) engine.laneCurve[l] = (float)std::max(-1.0, std::min(1.0, c)); }
    void setLaneRate(int l, double r) { if (l >= 0 && l < NLANES) engine.laneRateL[l] = (float)std::max(RATE_LO, std::min(RATE_HI, r)); }
    void setLaneOffset(int l, double o) { if (l >= 0 && l < NLANES) engine.laneOff[l] = (float)std::max(0.0, std::min(1.0, o)); }
    // 22a: a lane's RANGE (not TIMBRE): LO / HI Hz (CUT_LO_OFF or less / CUT_HI_OFF or more: off), slopes 12 / 24 / 48
    void setRange(int l, double lo, double hi, double loS, double hiS) {
        if (l < 1 || l >= NLANES) return;
        engine.rangeLo[l] = (float)std::max(CUT_LO_OFF, std::min(CUT_HI_OFF, lo)); engine.rangeHi[l] = (float)std::max(CUT_LO_OFF, std::min(CUT_HI_OFF, hi));
        engine.rangeLoS[l] = (float)slopeOf(loS); engine.rangeHiS[l] = (float)slopeOf(hiS);
    }
    void setGlide(double s) { engine.glideS = (float)std::max(0.0, std::min(GLIDE_MAX_S, s)); }   // 22a: GLIDE, s
    void setMute(int l, bool on) { if (l < 1 || l >= NLANES) return; int m = engine.muteBits.load(); m = on ? (m | 1 << l) : (m & ~(1 << l)); engine.muteBits = m; }
    void setCurveAmt(double a) { engine.curveAmt = (float)std::max(-1.0, std::min(1.0, a)); }
    // 24b, the PAD: the dot x, y (-1 .. 1), a lane's TURN (degrees), FOLLOW (0 .. 1), CURVE (-1 .. 1)
    void setPad(double x, double y) { padX_ = std::max(-1.0, std::min(1.0, x)); padY_ = std::max(-1.0, std::min(1.0, y)); for (int l = 0; l < NLANES; l++) padLane(l); }
    void setPadLane(int l, double turn, double follow, double curve) {
        if (l < 0 || l >= NLANES) return;
        padT_[l] = turn; padF_[l] = std::max(0.0, std::min(1.0, follow)); padC_[l] = std::max(-1.0, std::min(1.0, curve)); padLane(l);
    }
    void setPadLoop(bool on) {   // (25a) Loop: the lines with their closing way first, then the PAD may use it
        if (brain.setLoop(on)) { engine.send(SET_LINE, brain.makeLine().release()); engine.send(SET_MLINE, brain.makeMoveLine().release()); engine.send(SET_ALINE, brain.makeAmpLine().release()); }
        engine.padLoop = on ? 1 : 0;
    }
    // 25a: VELOCITY: LEVEL (0 .. 1), FILTER ENV and FM (-1 .. 1); MEMORY (s: under MEM_MIN off, over MEM_HOLD hold); FUND's mute
    void setVelocity(double level, double fenv, double fm) { engine.velLevel = (float)level; engine.velFenv = (float)fenv; engine.velFmAmt = (float)fm; }
    void setMemory(double s) { engine.memS = (float)std::max(0.0, s); }
    void setFundMute(bool on) { engine.fundMute = on ? 1 : 0; }
    void setOffsetAll(double o) { engine.offAll = (float)std::max(0.0, std::min(1.0, o)); }
    void restart() { engine.restarts.fetch_add(1); }
    void setFmAmt(double a) { engine.fmAmt = (float)std::max(0.0, std::min(FM_AMT_MAX, a)); }   // (15b) FM STRENGTH, 0 .. 2
    void setWidth(double w) { engine.width = (float)std::max(0.0, std::min(1.0, w)); }
    // 11a (user 12-10): the high-pass, octaves over the note (HP_OFF or less: off), 12 or 24 dB per octave
    void setHighpass(double oct, double slope) { engine.hpOct = (float)std::max(HP_OFF, oct); engine.hpSlope = (float)slopeOf(slope); }
    // FOLLOW (agreed 12-04): 5 .. 100 %, toward the anchor note (MIDI)
    void setFollow(double inh, double noise, double anchorNote) {
        engine.followInh = (float)std::max(0.05, std::min(1.0, inh));
        engine.followNoise = (float)std::max(0.05, std::min(1.0, noise));
        engine.anchorHz = (float)(440.0 * std::pow(2.0, (anchorNote - 69) / 12.0));
    }
    // the EQ curve (agreed 12-04; a third bump and the bumps' Q, 05a): p (EQ_P) = low shelf oct, dB; bump 1 oct, dB;
    // bump 2 oct, dB; high shelf oct, dB; bump 3 oct, dB; the bumps' Q (octaves from the played note)
    void setEq(const double* p) {
        bool same = haveEq_;
        for (int i = 0; i < EQ_P; i++) { if (eq_[i] != p[i]) same = false; eq_[i] = p[i]; }
        if (same) return;
        haveEq_ = true;
        bool flat = true;
        for (int i : {1, 3, 5, 7, 9}) if (std::fabs(p[i]) > 1e-9) flat = false;
        if (flat) { engine.send(SET_EQ, nullptr); return; }
        EqTable* t = new EqTable();
        for (int i = 0; i < EQ_N; i++) t->db[i] = Engine::eqDb(EQ_LO + i / 32.0, p);
        engine.send(SET_EQ, t);
    }
    void setFilter(double cutoffOct, double res) { engine.filterOct = (float)cutoffOct; engine.filterRes = (float)res; }
    // 05a (agreed 12-05): the filter's slope (12 or 24 dB per octave; 22a: or 48), EQ FOLLOW (0 .. 1)
    void setSlope(double dbPerOct) { engine.filterSlope = (float)slopeOf(dbPerOct); }
    void setEqFollow(double f) { engine.eqFollow = (float)std::max(0.0, std::min(1.0, f)); }
    // the filter envelope (Operator-style, 04f): levels in octaves from the cutoff (initial, peak, sustain, end); times
    // in seconds; the segments' bends -1 .. 1
    void setFilterEnv(double init, double a, double peak, double d, double sus, double r, double end, double ca, double cd, double cr) {
        engine.fStart = (float)init; engine.fA = (float)a; engine.fPeak = (float)peak; engine.fD = (float)d; engine.fHold = (float)sus;
        engine.fR = (float)r; engine.fEnd = (float)end; engine.fCa = (float)ca; engine.fCd = (float)cd; engine.fCr = (float)cr;
    }
    // (the 04d form: the peak is the cutoff itself, the release goes back to the start)
    void setFilterEnv(double start, double a, double d, double hold, double r) { setFilterEnv(start, a, 0, d, hold, r, start, 0, 0, 0); }
    // the volume envelope (AMP, Operator-style, 04f): levels in dB (-60 or less: silence), seconds, bends
    void setAmpEnv(double initDb, double a, double peakDb, double d, double sDb, double r, double endDb, double ca, double cd, double cr) {
        auto g = [](double db) { return (float)(db <= -60 ? 0 : std::pow(10.0, db / 20)); };
        engine.aInit = g(initDb); engine.aA = (float)a; engine.aPeak = g(peakDb); engine.aD = (float)d; engine.aS = g(sDb);
        engine.aR = (float)r; engine.aEnd = g(endDb); engine.aCa = (float)ca; engine.aCd = (float)cd; engine.aCr = (float)cr;
    }
    // (the 04d form: from silence to 0 dB, release to silence)
    void setAmpEnv(double a, double d, double sDb, double r) { setAmpEnv(-60, a, 0, d, sDb, r, -60, 0, 0, 0); }
    // a layer envelope (08a): layer HARM / INH / NOISE; the AMP envelope's form (dB, -60 or less: silence; s; bends)
    void setLayerEnv(int layer, double initDb, double a, double peakDb, double d, double sDb, double r, double endDb, double ca, double cd, double cr) {
        if (layer < 0 || layer > 2) return;
        auto g = [](double db) { return (float)(db <= -60 ? 0 : std::pow(10.0, std::min(0.0, db) / 20)); };
        engine.lInit[layer] = g(initDb); engine.lA[layer] = (float)a; engine.lPeak[layer] = g(peakDb); engine.lD[layer] = (float)d;
        engine.lSus[layer] = g(sDb); engine.lR[layer] = (float)r; engine.lEnd[layer] = g(endDb);
        engine.lCa[layer] = (float)ca; engine.lCd[layer] = (float)cd; engine.lCr[layer] = (float)cr;
    }
    // a layer's cuts (08c, agreed 12-08): layer HARM / INH / NOISE; hz (CUT_LO_OFF or less / CUT_HI_OFF or more: off), slope 12 or 24
    void setCut(int layer, bool high, double hz, double slope) {
        if (layer < 0 || layer > 2) return;
        const float s = (float)slopeOf(slope);
        if (high) { engine.cutHi[layer] = (float)std::max(CUT_LO_OFF, std::min(CUT_HI_OFF, hz)); engine.cutHiS[layer] = s; }
        else { engine.cutLo[layer] = (float)std::max(CUT_LO_OFF, std::min(CUT_HI_OFF, hz)); engine.cutLoS[layer] = s; }
    }
    // GAIN (08a, user 12-08): dB before the limiter, -inf (-90 or less) .. +6
    void setGain(double db) { engine.gainDb = (float)std::min(GAIN_MAX_DB, db); }
    // SPEED (08a): the wobble's turn in seconds (SPEED_LO .. SPEED_HI; GLUE_TURN = as committed)
    void setSpeed(double s) { engine.speedS = (float)std::max(SPEED_LO, std::min(SPEED_HI, s)); }
    // SPREAD (06a, agreed 12-06): how far around the + arc's aim new tones land, octaves
    void setSpread(double o) { brain.setSpread(o); }
    // SYNC (06b, agreed 12-06; 11a, user 12-10: "make sync global"): the share of every tone's PITCH MOD and AMP that
    // the note's tones share, one live value for every point, 0 .. TOGETHER_MAX
    void setSync(double g) { brain.setSync(g); engine.syncAmt = (float)brain.sync(); }
    // MOVE AMOUNT (04f): every wobble's depth together, 0 .. 2 (1 = as committed)
    void setMoveAmount(double a) { engine.moveAmount = (float)std::max(0.0, std::min(2.0, a)); }
    void setCursor(int line, double p) {
        if (line >= 3 && line < NLANES) { brain.setSCursor(line - 3, p); engine.scursor[line - 3] = (float)brain.scursor(line - 3); return; }
        if (line == TIMBRE) { brain.setCursor(p); engine.cursor = (float)brain.cursor(); }
        else if (line == MOTION) { brain.setMCursor(p); engine.mcursor = (float)brain.mcursor(); }
        else { brain.setACursor(p); engine.acursor = (float)brain.acursor(); }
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
    // (10a: the tones that move on either line, PITCH MOD or AMP)
    std::string moveInfo() const { char b[64]; std::snprintf(b, sizeof b, "%d moving", brain.movingAt(brain.cursor(), brain.mcursor(), brain.acursor())); return b; }

private:
    double padX_ = 0, padY_ = 0, padT_[NLANES] = {0, 120, 150, 30, 60, 90}, padF_[NLANES] = {1, 1, 1, 1, 1, 1}, padC_[NLANES] = {0, 0, 0, 0, 0, 0};   // (24b)
    void padLane(int l) { engine.push[l] = padPush((float)padX_, (float)padY_, (float)padT_[l], (float)padF_[l], (float)padC_[l]); }
    double eq_[EQ_P] = {0, 0, 2, 0, 4, 0, 6, 0, 5, 0, EQ_Q0, EQ_Q0, EQ_Q0};
    Rng rng_{0x5EEDu};   // (12h: RANDOM COMMIT's gestures)
    bool batch_ = false; // (15d: inside randomCommits: the lines go to the engine once, at the end)
    ShapeLines* makeShapes() const { ShapeLines* L = new ShapeLines(); for (int l = 0; l < NSHAPE; l++) L->line[l] = brain.shapes(l); return L; }
    bool haveEq_ = false;

    // a sound pull's preview: its plan, and the movement lines played on its base and its target (10a)
    void soundPreview() {
        PreviewData* pd = new PreviewData();
        pd->plan = brain.previewPlan();
        pd->m = std::move(*brain.soundPreviewMoves(false));
        pd->a = std::move(*brain.soundPreviewMoves(true));
        engine.send(SET_MPREVIEW, nullptr);
        engine.send(SET_APREVIEW, nullptr);
        engine.send(SET_PREVIEW, pd);
    }
    // a movement pull's preview: the way from the base point to the target on every TIMBRE point (10a)
    void movePreview() {
        engine.send(SET_PREVIEW, nullptr);
        engine.send(SET_MPREVIEW, brain.previewsMove() ? brain.previewMoveLine(false).release() : nullptr);
        engine.send(SET_APREVIEW, brain.previewsAmp() ? brain.previewMoveLine(true).release() : nullptr);
    }
    void dropPreviews() {
        engine.send(SET_SPREVIEW, nullptr);
        engine.send(SET_PREVIEW, nullptr);
        engine.send(SET_MPREVIEW, nullptr);
        engine.send(SET_APREVIEW, nullptr);
    }
    // the line(s) a commit / undo changed, and the cursors (a jump, no glide); -1: all (HIST_CALM: movement and AMP)
    void sendLines(int which) {
        const bool all = which < 0;
        if (all || which == TIMBRE) engine.send(SET_LINE, brain.makeLine().release());
        // (10a: the movement lines are played on every TIMBRE point, so a TIMBRE change makes them again too)
        if (all || which == TIMBRE || which == MOTION || which == HIST_CALM) engine.send(SET_MLINE, brain.makeMoveLine().release());
        if (all || which == TIMBRE || which == AMPL || which == HIST_CALM) engine.send(SET_ALINE, brain.makeAmpLine().release());
        engine.cursor = (float)brain.cursor(); engine.mcursor = (float)brain.mcursor(); engine.acursor = (float)brain.acursor();
        engine.cursorJumps++; engine.mcursorJumps++; engine.acursorJumps++;
        // 12h: the SHAPE lines (small: sent whole on any change of theirs)
        if (all || (which >= HIST_SHAPE && which < HIST_SHAPE + NSHAPE)) engine.send(SET_SHAPE, makeShapes());
        for (int l = 0; l < NSHAPE; l++) { engine.scursor[l] = (float)brain.scursor(l); engine.scursorJumps[l]++; }
    }
};

}  // namespace sh
