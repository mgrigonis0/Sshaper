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
    // (true: what the band picks changed)
    bool sweep(int arc, double f0, double f1, double strength, double along = -1) {
        const bool other = brain.sweep(arc, f0, f1, strength, along);
        if (other) soundPreview();
        engine.previewT = (float)brain.strength();
        return other;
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
    // 12h: a SHAPE wheel held (shape.h): wheel 0 add, 1 take away, 2 re-blend (25b; note: the one it is heard on); arc = the line (REVOICE, VOWEL, FM); along
    // where the press was; f0 .. f1 the puck's band; s its strength
    void shapePull(int wheel, int arc, double along, double f0, double f1, double s, int note = 60) {
        KeyCtx kc; kc.note = note + (int)std::lround(engine.pitchSt.load()); kc.key = engine.keyRoot; kc.scale = engine.scaleIdx;
        if (!brain.shapePull(wheel, arc, along, f0, f1, s, kc)) return;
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
    void setLaneLength(int l, int n) { if (l >= 0 && l < NLANES) engine.laneLen[l] = std::max(0, std::min(SEQ_MAX, n)); }   // (0: all)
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
    void setPlay(const PlayData& p) { play_ = p; engine.send(SET_PLAY, new PlayData(p)); }
    void collect() { engine.collect(); }
    // a saved state put back (state.h)
    void restored() { sendLines(-1); }

    // 25a (user 12-25: "the spectrum does not show REVOICE, VOWEL, FM"): the sound at the lanes' places as a note plays it,
    // worked out here for when nothing sounds (while a note sounds the engine's own tones are shown: Engine::readLive):
    // REVOICE (snapped to the SCALE), VOWEL with its make-up, FM's side tones, the layers' levels, FUND's mute, the cuts, the
    // EQ, the high-pass, the filter where its envelope rests at a key's usual velocity, STRENGTHs, RANGEs, mutes, the PAD.
    // Per tone 6 numbers: its place on the axis the tools aim at (0 .. 1, SWEEP_TOP octaves; the tone as committed), dB against
    // the fundamental, layer, a band's width (octaves), flags (4 moving, 8 the fundamental, 16 an FM side tone: nothing to
    // pick; 25b: 32 a tone a held RE-BLEND takes out), octaves over the note as played. extra: the held pull's candidates are
    // the wrapper's to add
    static constexpr int SHOWN = 6, SHOWN_MAX = 900;
    static constexpr float SHOW_VEL = 100 / 127.f;   // HAND-PICKED: the velocity the picture stands for
    double playedPlace(int l) const {   // where the lane's own Drag place plays (its CURVE, the PAD); a Path's or Seq's own: its cursor
        const int n = brain.countOf(l);
        double p = brain.cursorOf(l);
        const bool drag = play_.lane[std::min(l, NLANES - 1)].mode == DRAG;
        const double c = std::max(-1.0, std::min(1.0, (double)engine.laneCurveOf(l) * engine.curveAmt.load()));
        if (drag && c != 0) { const double k = std::floor(p); p = k + curveT((float)(p - k), (float)c); }
        const double push = engine.push[l].load();
        if (n < 2 || push == 0) return p;
        if (!engine.padLoop.load()) return std::max(0.0, std::min(n - 1.0, p + push * (n - 1)));
        double q = p + push * n; q -= std::floor(q / n) * n;
        return q > n - 1 ? (q - (n - 1) < 0.5 ? n - 1 : 0) : q;   // (on the ring's closing way: the nearer end)
    }
    void soundNow(int note, std::vector<double>& out, const std::vector<uint32_t>* leaving = nullptr) const {
        out.clear();
        const Engine& e = engine;
        const Timbre t = brain.at(playedPlace(TIMBRE));
        const int mute = e.muteBits.load();
        ShapeTable sh[NSHAPE];
        for (int l = 0; l < NSHAPE; l++) if (!(mute >> (3 + l) & 1)) shapeAt(brain.shapes(l), (float)playedPlace(3 + l), sh[l]);
        // (REVOICE between two points: each end snapped, then glided, as the engine)
        // (25b: and between two TIMBRE points each one's own stand-ins, shape.h standIns, then glided)
        ShapeTable ra, rb; float rt = 0;
        std::vector<float> rv[2][2];   // (TIMBRE's point before, after; REVOICE's)
        bool there[2][SH_N] = {};
        float tt = 0;
        if (!(mute >> (3 + REVOICE) & 1)) {
            const auto& R = brain.shapes(REVOICE);
            if (!R.empty()) { const double p = playedPlace(3 + REVOICE); const int a = std::max(0, std::min((int)R.size() - 1, (int)p)), b = std::min((int)R.size() - 1, a + 1); ra = R[(size_t)a]; rb = R[(size_t)b]; rt = (float)(p - a); }
        }
        if (!zeroTable(ra) || !zeroTable(rb)) tt = (float)brain.harmonicsRound(playedPlace(TIMBRE), there);
        for (int s = 0; s < 2; s++) {
            for (int q = 0; q < 2; q++) { rv[s][q].resize(SH_N); standIns(q ? rb.v : ra.v, there[s], rv[s][q].data()); }
        }
        const std::vector<uint32_t> mv = brain.movingIds(t, playedPlace(MOTION), playedPlace(AMPL), !(mute >> 1 & 1) && e.moveAmount.load() > 0, !(mute >> 2 & 1) && e.moveAmount.load() > 0);
        auto range = [&](int l, double hz) { return cutGain(hz, e.rangeLo[l].load(), e.rangeLoS[l].load(), e.rangeHi[l].load(), e.rangeHiS[l].load()); };
        const double refHz = 440.0 * std::pow(2.0, (note - 69) / 12.0), noteHz = refHz * std::exp2(e.pitchSt.load() / 12.0), anc = std::max(8.f, e.anchorHz.load());
        const double base[3] = {noteHz, anc * std::pow(noteHz / anc, (double)e.followInh.load()), anc * std::pow(noteHz / anc, (double)e.followNoise.load())};
        const double eqShift = (1 - std::max(0.f, std::min(1.f, e.eqFollow.load()))) * std::log2(noteHz / anc), top = 0.45 * e.sampleRate();
        const bool filterOn = e.filterOct.load() < (float)FILTER_OFF - 1e-3f, hpOn = e.hpOct.load() > (float)HP_OFF + 1e-3f;
        const double fc = e.filterOct.load() + e.fHold.load() * Engine::velShare(e.velFenv.load(), SHOW_VEL);
        const float vowK = e.vowAmt.load();
        const bool vow = !zeroTable(sh[VOWEL]);
        const int key = e.keyRoot.load(), scale = e.scaleIdx.load();
        struct T { const Block* b; double hz, amp, own, cut, lv; };   // (own: without VOWEL)
        std::vector<T> v;
        double wa = 0, wn = 0, fund = 0, h234 = 0;
        // (a voice plays its loudest MAX_SINES sines and MAX_BANDS bands: plan.h keepLoudest)
        double least[2] = {-1e9, -1e9};
        for (int k = 0; k < 2; k++) {
            std::vector<double> lv;
            for (const Block& b : t.blocks) if ((b.layer == NOISE) == (k == 1) && b.id != 1) lv.push_back(b.db);
            const size_t most = k ? (size_t)MAX_BANDS : (size_t)MAX_SINES - 1;
            if (lv.size() > most) { std::nth_element(lv.begin(), lv.begin() + (long)most, lv.end(), [](double a, double b) { return a > b; }); least[k] = lv[most]; }
        }
        for (const Block& b : t.blocks) {
            if (b.id != 1 && b.db <= least[b.layer == NOISE]) continue;
            double hz = base[b.layer] * b.ratio * std::exp2(b.cents / 1200.0);
            const int n = (int)std::lround(b.ratio);
            if (b.layer == HARM && b.id != 1 && n >= 2 && n <= SH_N) {   // (as the engine's revoice)
                const double home = note + std::round(e.pitchSt.load()) + 12 * std::log2((double)n), at = home + b.cents / 100;
                const float rw = (float)range(3 + REVOICE, hz);
                auto side = [&](int s) {
                    float x = rv[s][0][(size_t)n - 1] * rw, y = rv[s][1][(size_t)n - 1] * rw;
                    if (scale > 0) { x = revoiceTo(home, at, x, key, scale); y = revoiceTo(home, at, y, key, scale); }
                    return x + (y - x) * rt;
                };
                const bool A = there[0][n - 1], B = there[1][n - 1];
                const float st = A && B ? side(0) + (side(1) - side(0)) * tt : side(A ? 0 : 1);
                if (st != 0) hz *= std::exp2(st / 12.0);
            }
            if (hz >= top || hz < 10) continue;
            const double o = std::log2(hz / noteHz) + eqShift;
            double db = b.db + (haveEq_ ? Engine::eqDb(o, eq_) : 0);
            if (filterOn) db += Engine::filterDb((float)(o - fc), std::max(0.f, std::min(1.f, e.filterRes.load())), e.filterSlope.load());
            if (hpOn) db += Engine::hpDb((float)(o - e.hpOct.load()), e.hpSlope.load());
            double vd = vow ? vowelDb(sh[VOWEL], hz) * range(3 + VOWEL, hz) : 0;
            if (vow && vowK != 1.f) vd = vowK >= 0 ? vd * vowK : (-VOW_DB - vd) * -vowK;
            T x; x.b = &b; x.hz = hz;
            x.own = std::pow(10.0, db / 20) * (b.layer == INH ? Engine::levelGain(e.inhDb.load()) : b.layer == NOISE ? Engine::levelGain(e.noiseDb.load()) : 1.f);
            x.amp = x.own * std::pow(10.0, vd / 20);
            wa += x.amp * x.amp; wn += vd < 0 ? x.own * x.own : x.amp * x.amp;
            x.lv = b.layer != HARM ? 1 : b.id == 1 ? (e.fundMute.load() ? 0 : 1) : Engine::levelGain(e.harmDb.load());
            x.cut = cutGain(hz, e.cutLo[b.layer].load(), e.cutLoS[b.layer].load(), e.cutHi[b.layer].load(), e.cutHiS[b.layer].load()) * x.lv;
            v.push_back(x);
        }
        const double mk = vow && wa > 1e-12 && wn > wa ? std::min(std::sqrt(wn / wa), std::pow(10.0, VOW_MAKEUP_DB * std::max(1.f, std::fabs(vowK)) / 20)) : 1;
        double fa = 0;
        for (T& x : v) {
            if (x.b->id == 1) { fund = x.own * mk; fa = x.amp * mk; }
            else if (x.b->layer == HARM && x.b->ratio > 1.5 && x.b->ratio < 4.5) h234 += x.amp * x.amp * mk * mk;
        }
        double duck = 1;   // (the fundamental steps back for the overtones that imply it, as the engine's)
        if (fa > 1e-6 && h234 > 0) { const double q = 10 * std::log10(h234 / (fa * fa)); if (q > MF_FROM) duck = std::pow(10.0, -std::min(MF_MAX, (q - MF_FROM) * MF_PER) / 20); }
        const double cap = fund * std::pow(10.0, -DOMINANCE_DB / 20);
        const T* at[SH_N + 1] = {};
        double peak = 1;
        for (T& x : v) {
            x.amp *= mk;
            if (x.b->id != 1 && x.b->layer != NOISE) x.amp = std::min(x.amp, cap);
            if (x.b->id == 1) x.amp *= duck;
            peak = std::max(peak, x.amp * x.cut);
            const int n = (int)std::lround(x.b->ratio);
            if (x.b->layer == HARM && n >= 1 && n <= SH_N) at[n] = &x;
        }
        auto dbOf = [&](double a) { return 20 * std::log10(std::max(1e-6, a / peak)); };
        std::vector<Engine::SidePair> sp;
        std::vector<double> side, info;
        const double fmA = std::max(0.f, std::min((float)FM_AMT_MAX, e.fmAmt.load())) * Engine::velShare(e.velFmAmt.load(), SHOW_VEL);
        auto put = [&](double f, double db, int layer, double w, int flags, double o) {
            if ((int)out.size() >= SHOWN_MAX * SHOWN || db < -60) return;
            out.push_back(std::round(f * 1e4) / 1e4); out.push_back(std::round(db * 10) / 10); out.push_back(layer);
            out.push_back(std::round(w * 1e3) / 1e3); out.push_back(flags); out.push_back(std::round(o * 1e3) / 1e3);
        };
        for (const T& x : v) {
            const int n = (int)std::lround(x.b->ratio);
            double own = 1;
            if (x.b->layer == HARM && x.b->id != 1 && n >= 2 && n <= SH_N) for (int q = 0; q < FM_GLIDE; q++) {
                const int m = sh[FM].fm[n - 1][q];
                const double I = m ? sh[FM].fd[n - 1][q] * fmA * range(3 + FM, x.hz) : 0;
                if (I < 1e-3) continue;
                int mm = 0;   // (its modulator, or the nearest harmonic there)
                for (int d = 0; d < SH_N && !mm; d++) { if (m - d >= 1 && at[m - d]) mm = m - d; else if (m + d <= SH_N && at[m + d]) mm = m + d; }
                if (!mm) continue;
                own *= std::fabs(Engine::besselJ(0, I));
                sp.push_back({x.hz / refHz, at[mm]->hz / refHz, I, dbOf(x.amp * x.lv)});
            }
            double w = 0;
            if (x.b->layer == NOISE) { const double bw = std::max(1.0, x.b->width * noiseMaxWidth(x.hz)); w = std::log2((x.hz + bw / 2) / std::max(1.0, x.hz - bw / 2)); }
            const bool moves = std::find(mv.begin(), mv.end(), x.b->id) != mv.end();
            put(std::log2(std::max(1.0, x.b->ratio)) / SWEEP_TOP, dbOf(x.amp * x.cut * own), x.b->layer, w, (moves ? 4 : 0) | (x.b->id == 1 ? 8 : 0) | (leaving && std::find(leaving->begin(), leaving->end(), x.b->id) != leaving->end() ? 32 : 0), std::log2(x.hz / refHz));
        }
        e.sideTones(sp, refHz, side, &info);
        for (size_t i = 0; i + 1 < side.size(); i += 2) put(0, side[i + 1], HARM, 0, 16, side[i]);
    }

    // the header readouts
    std::string soundInfo() const { char b[64]; std::snprintf(b, sizeof b, "%d blocks", brain.blocksAt(brain.cursor())); return b; }
    // (10a: the tones that move on either line, PITCH MOD or AMP)
    std::string moveInfo() const { char b[64]; std::snprintf(b, sizeof b, "%d moving", brain.movingAt(brain.cursor(), brain.mcursor(), brain.acursor())); return b; }

private:
    PlayData play_;   // (25a: as last sent, for soundNow)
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
