// sshaper~: the Max wrapper around the Sshaper engine (one object per device). Thin: everything that sounds or decides
// is in source/engine/ (controller.h, state.h) and tested offline.
//
// Argument: the device prefix ("sshaper~ ---shp"; Live turns "---" into a per-device number; only printed).
// Inlet 0 (messages):
//   note <pitch> <velocity>            MIDI (velocity 0 = off)
//   tempo <bpm>                        Live's tempo (roads and short roads are tempo-synced)
//   the Live parameters, by name:      mode, mmode, amode, order, morder, aorder, fade, gain, speed (unused), rate, harm, inh, noise, mamt, finh, fnoise, anchor,
//                                      (11a) drift, width, hpo, hps, tpos mpos apos (each lane's POSITION, 0 .. 100 % of it)
//                                      eqlo eqlg eq1o eq1g eq2o eq2g eqho eqhg eq3o eq3g eq1q eq2q eq3q, eqfo eqfr, eqfol, fslope, spread, sync, feamt, adrift,
//                                      fes fea fep fed feh fer fee fca fcd fcr, ai aa ap ad as ar ae aca acd acr,
//                                      the layer envelopes (08a): h.. (harmonic), j.. (inharmonic), n.. (noise) + i a p d s r e ca cd cr
//   defaults <name v name v ...>       every parameter's default (sent at load; Reset uses them)
//   undo, reset                        the header's buttons (Reset, 05a: fresh lines, every parameter but the page to its
//                                      default, the lanes' roads and steps cleared; an Undo straight after puts it all back)
//   cleared <lane>                     the line display is about to clear a lane by a double-click (05a: Undo puts it back)
//   pull <circle> <arc> <along> <strength>, release <circle>, redeal <circle>      from the circles (sshaper.circle)
//   sweep <circle> <arc> <from> <to> <strength> (08b), msweep <circle> <arc> <from> <to> <speed> <strength> [along: CALM's amount] (09a)
//   cursor <lane> <p>, road <lane> <i t i t ... i>, seq <lane> <a b t ...>         from the lines (sshaper.line)
//   hello                              the displays loaded: send them everything
//   init                               the device loaded (live.thisdevice): ask the stores for a saved state
//   12h: ssweep <wheel> <arc> <from> <to> <strength> <along> (a SHAPE wheel, sshaper.circle), the SHAPE lanes' rvmode
//   vwmode svmode, rvorder vworder svorder, rvpos vwpos svpos (lanes 3, 4, 5: REVOICE, VOWEL, FM), skey, sscale,
//   pitch; rcommit <lanes> (RANDOM COMMIT: bits 0 .. 5), raction <lanes> (RANDOM ACTION: passed on to the lines)
//   25a: padloop <0|1> (the PAD's Stop / Loop), fmute <0|1> (FUND's mute), mem <s> (MEMORY), vlev vfenv vfm <%> (VELOCITY),
//   mouse <0|1> (the mouse button, anywhere: a hand's moves on the controls are told from automation by it: hand.h, Undo)
//   load <k> <chunk...>                a store's value (pattr k; also its echo of our own save)
// Outlets: 0 left audio, 1 right audio, 2 the sound circle, 3 the movement circle, 4 the lines, 5 the header,
//   6 the EQ display, 7 the stores, 8 the parameters (<name> <value>: Reset and its Undo)
//   (circles: deal <m0 m1 m2>, kmap <arc k0 .. k100>, info <text>, shown <f dB layer width flags octaves ...> (25a: the sound as played, for the SPECTRUM); lines: line <lane> <n> <cursor>, heads <t m ...>, setroad, setseq;
//    header: canundo <0|1>, note <midi>; EQ: note <midi>, partials <o dB ...>; stores: getstate <k>, statelist <k> ...)
//   08a: three lanes (0 timbre, 1 movement, 2 AMP); heads are triples (t m a ...)
//   12h: six lanes (3 REVOICE, 4 VOWEL, 5 FM); heads are sixes
// Threads: the audio thread runs Engine::process (never allocates, locks or frees); everything else runs on the
// main thread. A 40 ms clock sets a qelem that frees used plans, sends the notes' positions (only when they move),
// and runs the saving (RULEBOOK "Saving in the Live set"): on load it asks at 0, 300 and 800 ms, calls it a new
// device after 1.5 s (a late saved state still wins within 10 s), saves nothing before that, saves 1.5 s after the
// last change, writes only the stores whose part changed and recognises its own save coming back. 25a: an older save
// coming back later (Live's own Cmd+Z took a save back, or Redo) is loaded too, once the stores hold one whole save.
#include "ext.h"
#include "ext_obex.h"
#include "z_dsp.h"

#include "../../engine/controller.h"
#include "../../engine/hand.h"
#include "../../engine/state.h"
#include "../../engine/version.h"
#include "../../display/line.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using namespace sh;

constexpr double TICK_MS = 40;
constexpr double ASK_MS[3] = {0, 300, 800};   // RULEBOOK: ask more than once on load
constexpr double NEW_DEVICE_MS = 1500;        // RULEBOOK: a new device only after 1.5 s
constexpr double LATE_MS = 10000;             // HAND-PICKED: a saved state arriving later than that is not loaded
constexpr double SAVE_AFTER_MS = 10000;       // 12h (user 12-13): save after 10 s of quiet (was 1.5 s): each save is an undo step in Live
constexpr int MAX_PARTIALS = 256;             // HAND-PICKED: the EQ display's faint partials (o, dB pairs)

struct LaneWas { int first; LaneMarks second; double off = -1; };   // a lane before an edit; off: its OFFSET, %, where the edit moved it (< 0: it did not)
typedef std::vector<LaneWas> LaneSet;   // lanes with their roads and steps (one Undo's: 25a, RANDOM ACTION edits several)

struct t_shaper {
    t_pxobject ob;
    Controller* c;
    void* out[7];          // sound circle, movement circle, lines, header, EQ, stores, parameters
    void* clock;
    void* q;
    float* bufL;
    float* bufR;
    long bufN;
    PlayData* play;        // the main thread's copy (sent as a new PlayData on every change)
    float lastHeads[VOICES][NLANES];
    int lastOn[VOICES];
    int lastDeal[2][3];
    int lastCanUndo;
    int pulling;           // 08a: the lanes the pull in progress would commit to (bits; the lines' ghost point)
    double tone[4];        // inharmonic dB, noise dB, harmonic dB (11a; the tilt is gone), (harmonic stretch: 0, on the Later list)
    double hp[2];          // (11a) the high-pass: octaves over the note (sh::HP_OFF: off), slope (0 = 12, 1 = 24 dB per octave)
    double follow[3];      // inharmonic %, noise %, anchor note
    double eq[EQ_P];       // the EQ curve (controller.h setEq)
    double filt[2];        // cutoff oct, resonance
    double fenv[10];       // initial, A ms, peak, D ms, sustain, R ms, end, the three bends (-1 .. 1); 06b: the levels are
                           // (22a: -1 .. 1, times FE_OCT octaves; feamt unused)
    double feamt;
    double amp[10];        // initial dB, A ms, peak dB, D ms, sustain dB, R ms, end dB, the three bends
    double lenv[3][10];    // the layer envelopes (08a), as amp
    double cut[3][4];      // the layer cuts (08c): low Hz, high Hz, low slope, high slope (0 = 12, 1 = 24 dB per octave)
    double range[NLANES][4];   // (22a) each lane's RANGE, as the cuts
    double pad[2], padl[NLANES][3];   // (24b) the PAD: X, Y (0 .. 100 %); each lane's TURN (degrees), FOLLOW (%), CURVE (%)
    double vel[3];                    // (25a) VELOCITY: LEVEL, FILTER ENV, FM (%)
    float lastPad[3 * NLANES];        // (24b) its bars as last sent
    // saving
    LaneMarks* lanes;      // [NLANES]: what the lines' markers and steps are (the line display tells us)
    Gather* gather;
    std::vector<double>* lastSaved;    // the list last saved or loaded
    std::vector<double>* written;      // [STORES]: what each store holds now (as far as we wrote it)
    double saveId;
    double initAt;         // ms (systime); < 0: no init yet
    int asked;             // how many of ASK_MS have gone out
    bool decided;          // the load is over (restored or a new device): saving may start
    bool dirty;
    double dirtyAt;
    bool torn;             // (25a) the stores hold parts of two saves (Live's Cmd+Z, one store at a time): written anew unless the rest follows
    // Reset and Undo (05a)
    Hand* hand;                                // (25a) the hand's moves on the controls and the points, for Undo
    std::map<std::string, double>* defaults;   // every parameter's default but the page's (the generator sends them)
    std::map<std::string, double>* params;     // every parameter's value as it last came in
    std::map<std::string, double>* resetParams;   // before the last Reset (with resetLanes; Undo straight after)
    LaneMarks* resetLanes;                     // [NLANES]
    double laneOff[NLANES]; bool offMoved[NLANES];   // each lane's OFFSET, %; ours to tell Live (keepStep)
    std::vector<LaneSet>* clears;              // the lanes' roads and steps before each edit of them, in order (Undo)
    std::vector<double>* lastLive;     // (08b) the live partials last sent to the EQ display
    bool liveShown;                    // (08b) the displays show live partials (else the sound at the cursor)
    std::vector<double>* lastShown;    // (25a) the sound at the cursor as last sent
    bool shownOld;                     // (25a) something changed since
    int lastNote;                      // (25a) the note played last (the picture stands for it)
};

static t_class* s_class = nullptr;

static double nowMs() { return (double)systime_ms(); }
static void markDirty(t_shaper* x) { x->dirty = true; x->dirtyAt = nowMs(); }

static void outList(void* o, const char* sel, const std::vector<double>& v, long lead = -1) {
    std::vector<t_atom> a(v.size() + 1);
    long n = 0;
    if (lead >= 0) atom_setlong(&a[n++], lead);
    for (double d : v) {
        if (d == std::floor(d) && std::fabs(d) < 2e9) atom_setlong(&a[n++], (t_atom_long)d);
        else atom_setfloat(&a[n++], d);
    }
    outlet_anything(o, gensym(sel), n, a.data());
}

// 11a (user 12-10): each lane's POSITION knob (tpos, mpos, apos: 0 .. 100 % of the lane) follows the cursor: when the
// cursor sits somewhere else than the knob says (a drag on the strip, a commit, an Undo, a saved set), the knob is moved
// (its Live parameter echoes back here and changes nothing more)
static const char* POSN[NLANES] = {"tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"};   // (12h: the SHAPE lanes' too)
static constexpr double FE_OCT = 6;   // 22a: a FILTER envelope point at 100 % (level 1), octaves
static double slopeDb(double idx) { return idx >= 1.5 ? 48 : (idx >= 0.5 ? 24 : 12); }   // a slope parameter: 0 / 1 / 2 = 12 / 24 / 48 dB (22a)
static const char* MODEN[NLANES] = {"mode", "mmode", "amode", "rvmode", "vwmode", "svmode"};
// 21a: the EDIT page's per-lane parameters (REVOICE's CURVE stays rvcurve, 15d)
static const char* LANE_CURVE[NLANES] = {"tcurve", "mcurve", "acurve", "rvcurve", "vwcurve", "svcurve"};
static const char* LANE_RATE[NLANES] = {"tlr", "mlr", "alr", "rvlr", "vwlr", "svlr"};
static const char* LANE_OFF[NLANES] = {"toff", "moff", "aoff", "rvoff", "vwoff", "svoff"};
static const char* LANE_LEN[NLANES] = {"tlen", "mlen", "alen", "rvlen", "vwlen", "svlen"};
static const char* LANE_MUTE[NLANES] = {"", "mmute", "amute", "rvmute", "vwmute", "svmute"};
// 24b: the PAD's per-lane TURN, FOLLOW, CURVE
static const char* LANE_PAD[3][NLANES] = {{"tturn", "mturn", "aturn", "rvturn", "vwturn", "svturn"},
                                          {"tfol", "mfol", "afol", "rvfol", "vwfol", "svfol"},
                                          {"tpcv", "mpcv", "apcv", "rvpcv", "vwpcv", "svpcv"}};
// 22a: each lane's RANGE (not TIMBRE): LO / HI Hz and their slopes (0 / 1 / 2 = 12 / 24 / 48 dB)
static const char* LANE_PRE[NLANES] = {"", "m", "a", "rv", "vw", "sv"};
static const char* ORDERN[NLANES] = {"order", "morder", "aorder", "rvorder", "vworder", "svorder"};
static bool isPos(const std::string& n) { for (const char* p : POSN) if (n == p) return true; return false; }
// 12h (user 12-13: "keep the knob as it is, just stop turning it"): the device no longer moves the knob (every move
// was a step in Live's undo history, one per mouse step of a strip drag); POS_FOLLOWS keeps the old way
constexpr bool POS_FOLLOWS = false;
static void syncPos(t_shaper* x, int lane) {
    if (!POS_FOLLOWS) return;
    Controller& c = *x->c;
    const int n = c.brain.countOf(lane);
    const double cur = c.brain.cursorOf(lane);
    const auto it = x->params->find(POSN[lane]);
    // (not before Live has sent the knob's own value at load: that value must not be overwritten)
    if (it == x->params->end() || std::fabs((n > 1 ? it->second / 100 * (n - 1) : 0) - cur) < 1e-3) return;
    const double pct = n > 1 ? std::max(0.0, std::min(100.0, cur / (n - 1) * 100)) : 0;
    (*x->params)[POSN[lane]] = pct;
    t_atom a; atom_setfloat(&a, pct);
    outlet_anything(x->out[6], gensym(POSN[lane]), 1, &a);
}

// where a POS knob puts its lane (0 .. 100 % of it)
static double placeOf(t_shaper* x, int lane, double pct) { return std::max(0.0, std::min(100.0, pct)) / 100 * std::max(0, x->c->brain.countOf(lane) - 1); }

static void sendLine(t_shaper* x, int lane) {
    Controller& c = *x->c;
    syncPos(x, lane);
    t_atom l[3];
    atom_setlong(l, lane);
    atom_setlong(l + 1, c.brain.countOf(lane));
    atom_setfloat(l + 2, c.brain.cursorOf(lane));
    outlet_anything(x->out[2], gensym("line"), 3, l);
}

// 25a: the sound as a note plays it (controller.h soundNow), for the note played last: to the SPECTRUM, and its places and
// levels to the EQ display. A sounding note's own tones lead (sendLive); a held pull keeps the picture of its press
static void sendPartials(t_shaper* x) {
    x->shownOld = false;
    if (x->c->brain.holding() || x->c->brain.shapeHolding() || x->liveShown) return;
    std::vector<double> s, v;
    x->c->soundNow(x->lastNote, s);
    if (s == *x->lastShown) return;
    *x->lastShown = s;
    outList(x->out[0], "shown", s);
    for (size_t i = 0; i + 5 < s.size() && (int)v.size() < MAX_PARTIALS * 2; i += 6) { v.push_back(s[i + 5]); v.push_back(s[i + 1]); }
    outList(x->out[4], "partials", v);
}

static void sendCanUndo(t_shaper* x) {
    const int can = x->c->brain.canUndo() ? 1 : 0;
    if (can == x->lastCanUndo) return;
    x->lastCanUndo = can;
    t_atom a; atom_setlong(&a, can);
    outlet_anything(x->out[3], gensym("canundo"), 1, &a);
}

// at a tool's press: the sound (25a: as played), and for TIMBRE's tools the candidates (flag 1: ADD's new rolls, BLEND's
// new sound) at their own places (09a)
static void sendPress(t_shaper* x, bool candidates) {
    const Brain& b = x->c->brain;
    std::vector<double> v;
    x->c->soundNow(x->lastNote, v, candidates ? b.sweepLeaving() : nullptr);
    if (candidates) if (const std::vector<Block>* cand = b.sweepCandidates())
        for (const Block& k : *cand) if (k.id != 1 && !b.base().find(k.id) && (int)v.size() < 2 * Controller::SHOWN_MAX * Controller::SHOWN) {
            const double hz = REF_HZ * k.ratio, o = std::log2(std::max(1.0, k.ratio));
            double w = 0;
            if (k.layer == NOISE) { const double bw = std::max(1.0, k.width * noiseMaxWidth(hz)); w = std::log2((hz + bw / 2) / std::max(1.0, hz - bw / 2)); }
            for (double q : {o / SWEEP_TOP, k.db, (double)k.layer, w, 1.0, o}) v.push_back(std::round(q * 1e4) / 1e4);
        }
    x->lastShown->clear(); x->lastLive->clear();   // (after the press, the picture is sent anew)
    outList(x->out[0], "shown", v);
}

static void sendInfo(t_shaper* x) {
    Controller& c = *x->c;
    for (int k = 0; k < 2; k++) {
        t_atom a[3];
        for (int i = 0; i < 3; i++) { atom_setlong(a + i, c.brain.dealSize(k, i)); x->lastDeal[k][i] = c.brain.dealSize(k, i); }
        outlet_anything(x->out[k], gensym("deal"), 3, a);
        for (int i = 0; i < 3; i++) {   // the K a pull takes along each arc (by audible change, 05a): the header shows it
            int km[KMAP_N + 1];
            c.brain.kmap(k == 0 ? SOUND : MOVE, i, km);
            t_atom m[KMAP_N + 2];
            atom_setlong(m, i);
            for (int j = 0; j <= KMAP_N; j++) atom_setlong(m + 1 + j, km[j]);
            outlet_anything(x->out[k], gensym("kmap"), KMAP_N + 2, m);
        }
        const std::string s = k == 0 ? c.soundInfo() : c.moveInfo();
        t_atom t; atom_setsym(&t, gensym(s.c_str()));
        outlet_anything(x->out[k], gensym("info"), 1, &t);
    }
    for (int l = 0; l < NLANES; l++) sendLine(x, l);
    x->lastCanUndo = -1; sendCanUndo(x);
    sendPartials(x);
}

static void sendPlay(t_shaper* x) { x->c->setPlay(*x->play); }

// a lane's road (markers, each leg's time index) into the play data and the saved marks
static void applyRoad(t_shaper* x, int lane, const std::vector<int>& marks, const std::vector<int>& legs) {
    LanePlay& p = x->play->lane[lane];
    p.nroad = 0;
    for (size_t i = 0; i < marks.size() && p.nroad < 32; i++) {
        const int ti = shd::timeIndex(i < legs.size() ? legs[i] : 0);
        p.road[p.nroad] = (float)marks[i];
        p.roadBeats[p.nroad] = (float)shd::TIME_BEATS[ti];
        p.nroad++;
    }
    x->lanes[lane].marks = marks; x->lanes[lane].legs = legs;
}
static void applySeq(t_shaper* x, int lane, const std::vector<int>& triples) {
    LanePlay& p = x->play->lane[lane];
    p.nsteps = 0;
    for (size_t i = 0; i + 2 < triples.size() + 0 && p.nsteps < 64; i += 3) {
        const int ti = shd::timeIndex(triples[i + 2]);
        p.steps[p.nsteps++] = {(float)triples[i], (float)triples[i + 1], (float)shd::TIME_BEATS[ti]};
    }
    x->lanes[lane].steps.assign(triples.begin(), triples.begin() + (size_t)p.nsteps * 3);
}

// a lane's road and steps put back (a saved state, an Undo): into the play data, and onto the line display
static void putLane(t_shaper* x, int l, const LaneMarks& L) {
    applyRoad(x, l, L.marks, L.legs);
    applySeq(x, l, L.steps);
    std::vector<double> r;
    for (size_t i = 0; i < L.marks.size(); i++) { r.push_back(L.marks[i]); if (i + 1 < L.marks.size()) r.push_back(i < L.legs.size() ? L.legs[i] : 0); }
    outList(x->out[2], "setroad", r, l);
    std::vector<double> s(L.steps.begin(), L.steps.end());
    outList(x->out[2], "setseq", s, l);
}

// parameters out to Live's (they echo back here, to the displays and the views)
static void sendParams(t_shaper* x, const std::map<std::string, double>& v, bool pos = false) {
    for (const auto& kv : v) {
        if (kv.first == "page" || (isPos(kv.first) && !pos)) continue;   // (12h: POS never set from here; 25a: but by the Undo of a turn of it)
        // 12h (user 12-13): only the controls that differ (each set from here is a step in Live's undo history)
        const auto it = x->params->find(kv.first);
        if (it != x->params->end() && std::fabs(it->second - kv.second) <= 1e-6 * std::max(1.0, std::fabs(kv.second))) continue;
        x->hand->expect(kv.first, nowMs());   // (25a: its echo is no hand's move)
        t_atom a; atom_setfloat(&a, kv.second);
        outlet_anything(x->out[6], gensym(kv.first.c_str()), 1, &a);
    }
}

// LENGTH (user 12-25): OFFSET is a share of the lane's steps, so with more or fewer of them it would land on another one. After an
// edit it stays on its step (seq.h seqKeep; k: that step's number now, < 0: as it was). At once in the engine; Live's control is
// told once, at the next tick (each set from here is a step in Live's undo history)
static void keepStep(t_shaper* x, int l, int n, int k = -1) {
    const double was = x->laneOff[l], now = 100 * seqKeep(was / 100, n, x->play->lane[l].nsteps, k);
    if (now == was) return;
    if (!x->clears->empty() && !x->c->brain.history().empty() && (x->c->brain.history().back() == HIST_CLEAR || x->c->brain.history().back() == HIST_DEL))
        for (LaneWas& w : x->clears->back()) if (w.first == l && w.off < 0) w.off = was;   // (this edit's Undo puts it back)
    x->laneOff[l] = now; x->offMoved[l] = true;
    x->c->setLaneOffset(l, now / 100);
}
static void tellOffsets(t_shaper* x) {
    std::map<std::string, double> v;
    for (int l = 0; l < NLANES; l++) if (x->offMoved[l]) { v[LANE_OFF[l]] = x->laneOff[l]; x->offMoved[l] = false; }
    if (!v.empty()) sendParams(x, v);
}
// an edit of the lanes taken back
static void putBack(t_shaper* x, const LaneSet& s) {
    for (const LaneWas& w : s) {
        putLane(x, w.first, w.second);
        if (w.off >= 0) { x->laneOff[w.first] = w.off; x->offMoved[w.first] = true; x->c->setLaneOffset(w.first, w.off / 100); }
    }
    tellOffsets(x);
}

// ---------------------------------------------------------------------------------------------------------- saving
static void save(t_shaper* x) {
    x->dirty = false;
    PackSpans spans;
    std::vector<double> v = encodeState(x->c->brain, x->lanes, nullptr, &spans);
    if (v == *x->lastSaved && !x->torn) return;
    x->torn = false;
    const std::vector<std::vector<double>> parts = splitState3(packState(v, spans), (int)x->saveId);   // (12h: few stores a save; after 25a: packed)
    if (parts.empty()) { object_warn((t_object*)x, "the memory lines are too long to save (%ld numbers); the last save stays", (long)v.size()); return; }
    *x->lastSaved = v;
    for (size_t k = 0; k < parts.size(); k++) {
        if (parts[k].empty() || parts[k] == x->written[k]) continue;   // RULEBOOK: rewrite a store only when its part changed (12h: unused stores keep what they hold)
        x->written[k] = parts[k];
        outList(x->out[5], "statelist", parts[k], (long)k);
    }
}

static void restore(t_shaper* x, const std::vector<double>& whole) {
    Controller& c = *x->c;
    LaneMarks L[NLANES];
    if (c.brain.holding() || c.brain.shapeHolding()) c.cancelHold();
    if (!decodeState(whole, c.brain, L)) { object_warn((t_object*)x, "a saved state this build can't read: starting new"); return; }
    c.restored();
    x->torn = false;
    x->hand->clear();   // (the saved undo order holds no hand's moves)
    *x->lastSaved = whole;
    x->decided = true;
    x->dirty = false;
    sendInfo(x);   // (the line counts first: the lines trim nothing they are about to get)
    for (int l = 0; l < NLANES; l++) putLane(x, l, L[l]);
    x->clears->clear();   // (a saved state holds no lane clears in its undo order)
    sendPlay(x);
    post("sshaper~: the saved memory lines are back (%d timbre, %d movement, %d AMP commits)", c.brain.count(), c.brain.mcount(), c.brain.acount());
}

static void ask(t_shaper* x) {
    for (int k = 0; k < STORES; k++) { t_atom a; atom_setlong(&a, k); outlet_anything(x->out[5], gensym("getstate"), 1, &a); }
}

static void stateTick(t_shaper* x) {
    if (x->initAt < 0) return;
    const double t = nowMs() - x->initAt;
    while (x->asked < 3 && t >= ASK_MS[x->asked]) { x->asked++; ask(x); }
    if (!x->decided && t >= NEW_DEVICE_MS) x->decided = true;   // nothing saved here: a new device
    if (x->decided && x->dirty && nowMs() - x->dirtyAt >= SAVE_AFTER_MS) save(x);
}

static void loadChunk(t_shaper* x, long argc, t_atom* argv) {
    if (argc < 1) return;
    const int k = (int)atom_getlong(argv);
    std::vector<double> chunk((size_t)(argc - 1));
    for (long i = 1; i < argc; i++) chunk[(size_t)(i - 1)] = atom_getfloat(argv + i);
    if (k >= 0 && k < STORES) x->written[k] = chunk;   // (what the store holds, ours or not)
    std::vector<double> whole;
    // 25a (user 12-25: "waht if I press cmd z out of habit?" .. "let's try it"): once there is a save of ours, another whole
    // one here is Live's Cmd+Z (or Redo) on it: the device follows. Parts of two saves wait for the rest; if it does not
    // come, the next save writes the stores anew (a Live set saved then would hold neither)
    const bool ours = x->decided && !x->lastSaved->empty();
    if (!x->gather->take(k, chunk, whole)) { if (ours && k >= 0 && k < STORES) { x->torn = true; markDirty(x); } return; }
    if (whole == *x->lastSaved) { x->torn = false; return; }   // our own save coming back
    if (ours && !stateIntact(whole)) { x->torn = true; markDirty(x); return; }
    if (x->initAt < 0 || (!ours && nowMs() - x->initAt > LATE_MS)) return;
    x->saveId = chunk[1];
    restore(x, whole);
}

// ---------------------------------------------------------------------------------------------------------- the clock
// the live partials (08b): what the newest note plays, to the EQ display when it changed (a frame gate: 0.1 dB, 0.005
// octaves; HAND-PICKED); when nothing sounds, the sound at the cursor again
static void sendLive(t_shaper* x) {
    std::vector<double> v, info;
    int note = -1;
    if (!x->c->engine.readLive(v, note, &info)) return;   // (written just now: next tick)
    if (note < 0) { if (x->liveShown) { x->liveShown = false; x->lastLive->clear(); x->lastShown->clear(); x->shownOld = true; } return; }
    const std::vector<double>& o = *x->lastLive;
    bool changed = !x->liveShown || o.size() != v.size();
    for (size_t i = 0; !changed && i < v.size(); i++) changed = std::fabs(v[i] - o[i]) > (i % 2 ? 0.1 : 0.005);
    if (!changed) return;
    x->liveShown = true; *x->lastLive = v;
    if (!x->c->brain.holding() && !x->c->brain.shapeHolding()) {   // 25a: the SPECTRUM too (a held pull keeps its press's picture)
        std::vector<double> s;
        for (size_t i = 0, j = 0; i + 1 < v.size() && j + 2 < info.size(); i += 2, j += 3)
            for (double q : {-1.0, std::round(v[i + 1] * 10) / 10, info[j], std::round(info[j + 1] * 1e3) / 1e3, info[j + 2] > 0 ? 4.0 : 0.0, std::round(v[i] * 1e3) / 1e3}) s.push_back(q);
        outList(x->out[0], "shown", s);
    }
    outList(x->out[4], "partials", v);
}

static void sh_q(t_shaper* x) {
    x->c->collect();
    stateTick(x);
    tellOffsets(x);
    if (x->hand->tick(nowMs(), x->c->brain.handNewest()) == Hand::GONE) { x->c->brain.unmarkHand(); sendCanUndo(x); }
    sendLive(x);
    if (x->shownOld) sendPartials(x);   // (25a: something changed what is heard: once a tick at most)
    bool changed = false;
    for (int i = 0; i < VOICES; i++) {
        const int on = x->c->engine.voiceOn[i].load();
        const Engine& e = x->c->engine;
        const float p[NLANES] = {e.voicePos[i].load(), e.voiceMPos[i].load(), e.voiceAPos[i].load(), e.voiceSPos[0][i].load(), e.voiceSPos[1][i].load(), e.voiceSPos[2][i].load()};
        if (on != x->lastOn[i]) changed = true;
        for (int l = 0; l < NLANES; l++) { if (on && std::fabs(p[l] - x->lastHeads[i][l]) > 0.002f) changed = true; x->lastHeads[i][l] = p[l]; }
        x->lastOn[i] = on;
    }
    {   // 24b: the PAD's bars, each lane's own place and where the push puts it (0 .. 1), when one moved
        const Engine& e = x->c->engine;
        bool moved = false;
        t_atom b[3 * NLANES];   // (25a: and whether Loop carried it round an end)
        for (int l = 0; l < NLANES; l++) for (int k = 0; k < 3; k++) {
            const float v = k == 2 ? (float)e.wrapPos[l].load() : (k ? e.outPos[l] : e.ownPos[l]).load();
            if (std::fabs(v - x->lastPad[3 * l + k]) > 0.002f) moved = true;
            atom_setfloat(b + 3 * l + k, v);
        }
        if (moved) {
            for (int i = 0; i < 3 * NLANES; i++) x->lastPad[i] = (float)atom_getfloat(b + i);
            outlet_anything(x->out[2], gensym("padpos"), 3 * NLANES, b);
        }
    }
    if (!changed) return;
    t_atom a[VOICES * NLANES];
    int n = 0;
    for (int i = 0; i < VOICES; i++) if (x->lastOn[i]) for (int l = 0; l < NLANES; l++) atom_setfloat(a + n++, x->lastHeads[i][l]);
    outlet_anything(x->out[2], gensym("heads"), n, a);
}
static void sh_tick(t_shaper* x) { qelem_set(x->q); clock_fdelay(x->clock, TICK_MS); }

// ---------------------------------------------------------------------------------------------------------- messages
static bool is(const char* a, const char* b) { return !std::strcmp(a, b); }

static void sh_anything(t_shaper* x, t_symbol* s, long argc, t_atom* argv) {
    Controller& c = *x->c;
    const char* n = s->s_name;
    auto f = [&](int i) { return i < argc ? atom_getfloat(argv + i) : 0.0; };
    auto ints = [&](long from) { std::vector<int> v; for (long i = from; i < argc; i++) v.push_back((int)std::lround(atom_getfloat(argv + i))); return v; };
    static const char* EQN[EQ_P] = {"eqlo", "eqlg", "eq1o", "eq1g", "eq2o", "eq2g", "eqho", "eqhg", "eq3o", "eq3g", "eq1q", "eq2q", "eq3q"};
    if (argc >= 1 && x->defaults->count(n)) {   // (every parameter's value, for Reset)
        const auto old = x->params->find(n);
        if (old != x->params->end() && x->decided) {   // 25a: a hand's move, for Undo (hand.h)
            int lane = -1;
            double cur = 0, to = 0;
            for (int l = 0; l < NLANES; l++) if (is(n, POSN[l])) { lane = l; cur = c.brain.cursorOf(l); to = placeOf(x, l, f(0)); }
            const Hand::What w = x->hand->param(n, old->second, f(0), nowMs(), c.brain.handNewest(), lane, cur, to);
            if (w == Hand::BEGUN) c.brain.markHand();
            if (w == Hand::GONE) c.brain.unmarkHand();
            if (w != Hand::NOTHING) sendCanUndo(x);
        }
        (*x->params)[n] = f(0);
    }
    static const char* FEN[10] = {"fes", "fea", "fep", "fed", "feh", "fer", "fee", "fca", "fcd", "fcr"};
    static const char* AMN[10] = {"ai", "aa", "ap", "ad", "as", "ar", "ae", "aca", "acd", "acr"};
    static const char* LEN[3][10] = {{"hi", "ha", "hp", "hd", "hs", "hr", "he", "hca", "hcd", "hcr"},
                                     {"ji", "ja", "jp", "jd", "js", "jr", "je", "jca", "jcd", "jcr"},
                                     {"ni", "na", "np", "nd", "ns", "nr", "ne", "nca", "ncd", "ncr"}};
    if (is(n, "note")) {
        const int p = (int)f(0), v = (int)f(1);
        if (p < 0 || p > 127) return;
        if (v > 0) {
            c.engine.noteOn(p, v);
            x->lastNote = p;
            t_atom a; atom_setlong(&a, p);
            outlet_anything(x->out[3], gensym("note"), 1, &a);
            outlet_anything(x->out[4], gensym("note"), 1, &a);
        } else c.engine.noteOff(p);
        return;
    }
    x->shownOld = true;   // (25a: whatever comes in may change the picture; it is sent only if it did)
    if (is(n, "tempo")) { if (f(0) > 1) c.engine.bpm = (float)f(0); return; }
    for (int l = 0; l < NLANES; l++) {   // (08a: each line its own mode and order; 12h: six lanes)
        if (is(n, MODEN[l])) { x->play->lane[l].mode = std::max(0, std::min(2, (int)f(0))); sendPlay(x); return; }
        if (is(n, ORDERN[l])) { x->play->lane[l].order = std::max(0, std::min(2, (int)f(0))); sendPlay(x); return; }
    }
    if (is(n, "skey")) { c.setKey((int)std::lround(f(0))); return; }        // (12h) KEY, 0 = C
    if (is(n, "sscale")) { c.setScale((int)std::lround(f(0))); return; }    // (12h) SCALE, 0 = off (shape.h)
    if (is(n, "pitch")) { c.setPitch(f(0)); return; }                       // (12h) PITCH, semitones
    if (is(n, "gain")) { c.setGain(f(0) <= -70 ? -100 : f(0)); return; }   // GAIN -inf (-70 on the slider) .. +6 dB (08a)
    if (is(n, "speed")) return;                                            // (08a's SPEED in s: kept for old sets, unused since 08b)
    if (is(n, "rate")) { c.setSpeed(sh::GLUE_TURN / std::max(0.05, f(0))); return; }   // SPEED as a rate, 1 = as committed (08b)
    if (is(n, "fade")) { c.setFadeLen(std::max(0.0, std::min(100.0, f(0))) / 100.0); return; }
    if (is(n, "mamt")) { c.setMoveAmount(f(0) / 100); return; }   // MOVE AMOUNT 0 .. 200 %
    if (is(n, "inh") || is(n, "noise") || is(n, "harm")) {   // (11a: HARMONIC's level; the tilt is gone)
        x->tone[is(n, "inh") ? 0 : is(n, "noise") ? 1 : 2] = f(0);
        c.setTone(x->tone[0], x->tone[1], x->tone[2], x->tone[3]);
        return;
    }
    if (is(n, "drift")) { c.setDrift(f(0)); return; }          // (11a) DRIFT, cents
    if (is(n, "shim")) { c.setShimmer(f(0)); return; }         // (12c) SHIMMER, cents (12h: the two copies)
    if (is(n, "width")) { c.setWidth(f(0) / 100); return; }    // (11a) WIDTH 0 .. 100 %
    if (is(n, "hpo") || is(n, "hps")) {                         // (11a) the high-pass: octaves over the note, 12 / 24 dB
        x->hp[is(n, "hpo") ? 0 : 1] = f(0);
        c.setHighpass(x->hp[0], slopeDb(x->hp[1]));
        return;
    }
    for (int lane = 0; lane < NLANES; lane++) if (is(n, POSN[lane])) {   // (11a) a lane's POSITION knob: its Drag cursor
        c.setCursor(lane, placeOf(x, lane, f(0)));
        sendLine(x, lane);
        if (lane >= 3) return;   // (12h: a SHAPE lane)
        t_atom a; atom_setsym(&a, gensym((lane == 0 ? c.soundInfo() : c.moveInfo()).c_str()));
        outlet_anything(x->out[lane == 0 ? 0 : 1], gensym("info"), 1, &a);
        // (12h, user 12-13: a POS move, by hand or automation, saves nothing: it goes with the next real change)
        return;
    }
    if (is(n, "finh") || is(n, "fnoise") || is(n, "anchor")) {
        x->follow[is(n, "finh") ? 0 : is(n, "fnoise") ? 1 : 2] = f(0);
        c.setFollow(x->follow[0] / 100, x->follow[1] / 100, x->follow[2]);
        return;
    }
    for (int i = 0; i < EQ_P; i++) if (is(n, EQN[i])) { x->eq[i] = f(0); c.setEq(x->eq); return; }
    if (is(n, "eqfo") || is(n, "eqfr")) { x->filt[n[3] == 'o' ? 0 : 1] = f(0); c.setFilter(x->filt[0], x->filt[1]); return; }
    if (is(n, "eqfol")) { c.setEqFollow(f(0) / 100); return; }   // EQ FOLLOW 0 .. 100 %
    if (is(n, "spread")) { c.setSpread(f(0)); return; }   // SPREAD 0.3 .. 4 octaves (06a)
    if (is(n, "sync")) { c.setSync(f(0) / 100); return; }  // SYNC 0 .. 100 % (06b; 12c: was 70)
    if (is(n, "adrift")) return;   // (07a's AMP DRIFT: kept for old sets, unused since 08a: the AMP line)
    if (is(n, "fslope")) { c.setSlope(slopeDb(f(0))); return; }   // the Slope parameter: 0 = 12, 1 = 24, 2 = 48 dB (22a)
    if (is(n, "feamt")) return;   // (22a, user 12-21: no AMOUNT; kept so old sets open, unused)
    for (int i = 0; i < 10; i++) if (is(n, FEN[i])) {
        // 22a (user 12-21: "amount is how I shape the filter envelope"): each point's level, -1 .. 1, is the move itself:
        // full = FE_OCT octaves up (or down) from the cutoff
        const double* e = x->fenv;
        const double m = FE_OCT;
        x->fenv[i] = f(0);
        c.setFilterEnv(e[0] * m, e[1] / 1000, e[2] * m, e[3] / 1000, e[4] * m, e[5] / 1000, e[6] * m, e[7], e[8], e[9]);
        return;
    }
    for (int i = 0; i < 10; i++) if (is(n, AMN[i])) {
        const double* e = x->amp;
        x->amp[i] = f(0);
        c.setAmpEnv(e[0], e[1] / 1000, e[2], e[3] / 1000, e[4], e[5] / 1000, e[6], e[7], e[8], e[9]);
        return;
    }
    for (int l = 0; l < 3; l++) for (int i = 0; i < 10; i++) if (is(n, LEN[l][i])) {
        double* e = x->lenv[l];
        e[i] = f(0);
        c.setLayerEnv(l, e[0], e[1] / 1000, e[2], e[3] / 1000, e[4], e[5] / 1000, e[6], e[7], e[8], e[9]);
        return;
    }
    {   // the layer cuts (08c): hlc / hhc (Hz) and hlcs / hhcs (0 = 12, 1 = 24, 2 = 48 dB per octave); j inharmonic, n noise
        static const char* CUT[3][4] = {{"hlc", "hhc", "hlcs", "hhcs"}, {"jlc", "jhc", "jlcs", "jhcs"}, {"nlc", "nhc", "nlcs", "nhcs"}};
        for (int l = 0; l < 3; l++) for (int i = 0; i < 4; i++) if (is(n, CUT[l][i])) {
            x->cut[l][i] = f(0);
            c.setCut(l, false, x->cut[l][0], slopeDb(x->cut[l][2]));
            c.setCut(l, true, x->cut[l][1], slopeDb(x->cut[l][3]));
            return;
        }
    }
    if (is(n, "page")) return;   // (the generator shows the page; nothing here)
    if (is(n, "defaults")) {
        x->defaults->clear();
        for (long i = 0; i + 1 < argc; i += 2)
            if (atom_gettype(argv + i) == A_SYM) (*x->defaults)[atom_getsym(argv + i)->s_name] = atom_getfloat(argv + i + 1);
        return;
    }
    if (is(n, "mouse")) {   // 25a: a hand on a control, or automation (hand.h)
        const Hand::What w = x->hand->mouse(f(0) > 0.5, nowMs(), c.brain.handNewest());
        if (w == Hand::GONE || (w == Hand::BEGUN && x->hand->alsoGone())) c.brain.unmarkHand();
        if (w == Hand::BEGUN) c.brain.markHand();
        if (w != Hand::NOTHING) sendCanUndo(x);
        return;
    }
    if (is(n, "undo")) {
        if (x->hand->close(c.brain.handNewest()) == Hand::GONE) c.brain.unmarkHand();
        const int what = c.brain.undoWhat();
        if (!c.undo()) return;
        if (what == HIST_DEL) {                // 15e: a deleted point back, and its lane's road and steps as they were
            if (!x->clears->empty()) {
                putBack(x, x->clears->back());
                x->clears->pop_back();
                sendPlay(x);
            }
        } else if (what == HIST_PARAM) {       // 25a: a hand's move: the controls and the lanes' places as they were
            Hand::Move m;
            if (x->hand->take(m)) {
                sendParams(x, m.was, true);
                for (const auto& k : m.cursor) c.setCursor(k.first, k.second);
            }
        } else if (c.brain.lastLine() == CLEARED) {   // a lane cleared by a double-click: its road or steps come back
            if (!x->clears->empty()) {
                putBack(x, x->clears->back());
                x->clears->pop_back();
                sendPlay(x);
            }
        } else if (what == UNDO_RESET) {       // a Reset: the parameters and the lanes from before it
            sendParams(x, *x->resetParams);
            for (int l = 0; l < NLANES; l++) putLane(x, l, x->resetLanes[l]);
            sendPlay(x);
        }
        sendInfo(x); markDirty(x);
        return;
    }
    if (is(n, "reset") || is(n, "reroll")) {
        if (x->hand->close(c.brain.handNewest()) == Hand::GONE) c.brain.unmarkHand();
        *x->resetParams = *x->params;
        for (int l = 0; l < NLANES; l++) x->resetLanes[l] = x->lanes[l];
        c.reroll();
        sendInfo(x);
        for (int l = 0; l < NLANES; l++) putLane(x, l, LaneMarks());
        for (bool& b : x->offMoved) b = false;
        sendPlay(x);
        sendParams(x, *x->defaults);
        markDirty(x);
        return;
    }
    if (is(n, "delpoint")) {   // 15e (mockup v6): a point's x on POINTS: lane 0 .. 5, point k; Undo brings it back
        const int l = std::max(0, std::min(NLANES - 1, (int)f(0))), k = (int)f(1);
        const LaneMarks before = x->lanes[l];
        if (!c.deletePoint(l, k)) return;
        x->clears->push_back({{l, before}});   // (in the clears' order, as HIST_DEL is in the undo order)
        const int n = x->play->lane[l].nsteps;
        int at = n > 0 ? std::min(n - 1, (int)std::floor(x->laneOff[l] / 100 * n + 1e-4)) : 0, gone = 0;   // OFFSET's step: the ones before it that go
        for (int i = 0; i < at; i++) if (before.steps[3 * i] == k || before.steps[3 * i + 1] == k) gone++;
        putLane(x, l, laneWithout(before, k));   // (before the new count reaches the line: nothing for it to trim)
        keepStep(x, l, n, at - gone);
        sendPlay(x); sendInfo(x); markDirty(x);
        return;
    }
    if (is(n, "cleared")) {   // (the line published what was there just before: that is what Undo brings back; 15d: any
        // road / step edit by the mouse, once a press, not only a double-click's clear)
        const int l = std::max(0, std::min(NLANES - 1, (int)f(0)));
        const LaneMarks& now = x->lanes[l];
        if (!x->clears->empty() && !c.brain.history().empty() && c.brain.history().back() == HIST_CLEAR && x->clears->back().size() == 1 && x->clears->back()[0].first == l
            && x->clears->back()[0].second.marks == now.marks && x->clears->back()[0].second.legs == now.legs && x->clears->back()[0].second.steps == now.steps)
            return;   // (a double-click: its first press already kept this, one Undo brings it back)
        x->clears->push_back({{l, now}});
        c.brain.markClear();
        sendCanUndo(x);
        return;
    }
    if (is(n, "cancel")) {   // 15c: the SPECTRUM's zone: the held pull goes, nothing is committed (the sound back as it was)
        c.cancelHold();
        if (x->pulling) { x->pulling = 0; t_atom a; atom_setlong(&a, 0); outlet_anything(x->out[2], gensym("pulling"), 1, &a); }
        sendInfo(x);
        return;
    }
    if (is(n, "fmamt")) { c.setFmAmt(f(0) / 100); return; }    // 15c: FM STRENGTH 0 .. 200 %
    if (is(n, "lrate")) { c.setRate(f(0)); return; }            // 15d: RATE, every Road / Seq interval 0.25 .. 4 x
    if (is(n, "rvcurve")) { c.setRvCurve(f(0) / 100); return; } // 15d: REVOICE CURVE -100 .. 100 %
    // 21a (the EDIT page): each lane's CURVE (-100 .. 100 %), RATE (x), OFFSET (0 .. 100 % of its Seq), MUTE (0 / 1; not
    // TIMBRE); CURVE AMT (-100 .. 100 %), OFFSET (0 .. 100 %); restart (Live's transport started: Seq from the start)
    for (int l = 0; l < NLANES; l++) {
        if (is(n, LANE_CURVE[l])) { c.setLaneCurve(l, f(0) / 100); return; }
        if (is(n, LANE_RATE[l])) { c.setLaneRate(l, f(0)); return; }
        if (is(n, LANE_OFF[l])) { x->laneOff[l] = f(0); x->offMoved[l] = false; c.setLaneOffset(l, f(0) / 100); return; }
        if (is(n, LANE_LEN[l])) { c.setLaneLength(l, (int)std::lround(f(0))); return; }   // LENGTH: how many of its Seq steps repeat, 0 = all
        if (l > 0 && is(n, LANE_MUTE[l])) { c.setMute(l, f(0) > 0.5); return; }
        for (int k = 0; k < 3; k++) if (is(n, LANE_PAD[k][l])) {   // (24b)
            x->padl[l][k] = f(0);
            c.setPadLane(l, x->padl[l][0], x->padl[l][1] / 100, x->padl[l][2] / 100);
            return;
        }
        if (l > 0 && !std::strncmp(n, LANE_PRE[l], std::strlen(LANE_PRE[l]))) {
            const char* r = n + std::strlen(LANE_PRE[l]);
            const int k = is(r, "rlo") ? 0 : is(r, "rhi") ? 1 : is(r, "rlos") ? 2 : is(r, "rhis") ? 3 : -1;
            if (k >= 0) {
                x->range[l][k] = f(0);
                c.setRange(l, x->range[l][0], x->range[l][1], slopeDb(x->range[l][2]), slopeDb(x->range[l][3]));
                return;
            }
        }
    }
    if (is(n, "padx") || is(n, "pady")) { x->pad[n[3] == 'y'] = f(0); c.setPad(x->pad[0] / 50 - 1, x->pad[1] / 50 - 1); return; }   // (24b) 50 %: the middle, no push
    if (is(n, "padloop")) { c.setPadLoop(f(0) > 0.5); return; }   // 25a: the PAD's Stop / Loop
    if (is(n, "fmute")) { c.setFundMute(f(0) > 0.5); return; }     // 25a: FUND's mute
    if (is(n, "mem")) { c.setMemory(f(0)); return; }               // 25a: MEMORY, s (synth.h MEM_MIN, MEM_HOLD)
    for (int k = 0; k < 3; k++) {                                  // 25a: VELOCITY: LEVEL, FILTER ENV, FM, %
        static const char* VELN[3] = {"vlev", "vfenv", "vfm"};
        if (is(n, VELN[k])) { x->vel[k] = f(0); c.setVelocity(x->vel[0] / 100, x->vel[1] / 100, x->vel[2] / 100); return; }
    }
    if (is(n, "gcurve")) { c.setCurveAmt(f(0) / 100); return; }
    if (is(n, "glide")) { c.setGlide(f(0) / 1000); return; }   // 22a: GLIDE, ms (25a: each held note glides to the nearest new one)
    if (is(n, "goff")) { c.setOffsetAll(f(0) / 100); return; }
    if (is(n, "restart")) { if (f(0) > 0.5) c.restart(); return; }
    if (is(n, "vowamt")) { c.setVowAmt(f(0) / 100); return; }  // 15c: VOWEL STRENGTH -200 .. 200 %
    if (is(n, "redeal")) {
        if (c.brain.shapeHolding()) { c.brain.shapeCancel(); return; }   // (12h: a SHAPE hold back in the middle: its next pull deals again)
        c.redeal((int)f(0) == 0 ? SOUND : MOVE); sendInfo(x); return;
    }
    if (is(n, "ssweep")) {   // 12h: a SHAPE wheel: wheel, arc, the band from .. to, strength, the press's along
        const bool was = c.brain.shapeHolding();
        const int arc = std::max(0, std::min(NSHAPE - 1, (int)f(1)));
        c.shapePull((int)f(0), arc, f(5), f(2), f(3), f(4), x->lastNote);
        if (!was) sendPress(x, false);
        const int mask = 8 << arc;   // (the ghost point on the SHAPE lane a release would commit to)
        if (mask != x->pulling) { x->pulling = mask; t_atom a; atom_setlong(&a, mask); outlet_anything(x->out[2], gensym("pulling"), 1, &a); }
        return;
    }
    if (is(n, "rcommit")) {   // 12h, RANDOM COMMIT: each lane on in the bits gets a random wheel commit (15d: n rounds, one Undo)
        if (c.randomCommits((int)f(0), argc >= 2 ? (int)f(1) : 1)) { sendInfo(x); markDirty(x); }
        return;
    }
    if (is(n, "raction")) {   // 12h, RANDOM ACTION: the lines make the roads and steps (they send them back as road / seq)
        LaneSet before;   // (25a: one Undo takes them all back)
        for (int l = 0; l < NLANES; l++) if ((int)f(0) >> l & 1) before.push_back({l, x->lanes[l]});
        if (before.empty()) return;
        x->clears->push_back(before);
        c.brain.markClear();
        sendCanUndo(x);
        t_atom a[2]; atom_setlong(a, (long)f(0)); atom_setlong(a + 1, std::max(1L, std::min((long)RANDOM_N_MAX, argc >= 2 ? (long)f(1) : 1L)));
        outlet_anything(x->out[2], gensym("raction"), 2, a);
        return;
    }
    if (is(n, "pull")) {
        c.pull((int)f(0) == 0 ? SOUND : MOVE, (int)f(1), f(2), f(3));
        {   // 08a: the ghost point on the line(s) a release would commit to
            const int arc = (int)f(1);
            const int mask = (int)f(0) == 0 ? 1 : (arc == ADD ? 2 : arc == ARC2 ? 4 : 6);
            if (mask != x->pulling) { x->pulling = mask; t_atom a; atom_setlong(&a, mask); outlet_anything(x->out[2], gensym("pulling"), 1, &a); }
        }
        const int k = (int)f(0) == 0 ? 0 : 1;
        bool dealt = false;   // a hold somewhere new deals again: the circles' sizes follow
        for (int i = 0; i < 3; i++) if (c.brain.dealSize(k, i) != x->lastDeal[k][i]) dealt = true;
        if (dealt) sendInfo(x);
        return;
    }
    if (is(n, "sweep")) {   // 08b: SOUND's SWEEP: arc, the band from .. to, strength
        const bool was = c.brain.holding();
        const bool other = c.sweep((int)f(1), f(2), f(3), f(4), argc > 5 ? f(5) : -1);   // (11b: the press's place along the arc)
        if (!was || (other && (int)f(1) == REBLEND)) sendPress(x, true);   // (25b: RE-BLEND shows the tones it takes and brings, as aimed)
        if (x->pulling != 1) { x->pulling = 1; t_atom a; atom_setlong(&a, 1); outlet_anything(x->out[2], gensym("pulling"), 1, &a); }
        return;
    }
    if (is(n, "msweep")) {   // 09a: MOVEMENT's sweep: arc, the band from .. to, the speed, strength
        const bool was = c.brain.holding();
        const int arc = (int)f(1);
        c.msweep(arc, f(2), f(3), f(4), f(5), argc > 6 ? f(6) : -1);   // (CALM's amount)
        if (!was) sendPress(x, false);
        const int mask = !Brain::onAmp(arc) ? 2 : !Brain::onMove(arc) ? 4 : 6;   // (the ghost point on the line(s) a release would commit to)
        if (mask != x->pulling) { x->pulling = mask; t_atom a; atom_setlong(&a, mask); outlet_anything(x->out[2], gensym("pulling"), 1, &a); }
        return;
    }
    if (is(n, "release")) {
        if (c.brain.shapeHolding() ? c.shapeRelease() : c.release()) markDirty(x);
        x->pulling = 0; { t_atom a; atom_setlong(&a, 0); outlet_anything(x->out[2], gensym("pulling"), 1, &a); }
        sendInfo(x);
        return;
    }
    if (is(n, "cursor")) {
        const int lane = std::max(0, std::min(NLANES - 1, (int)f(0)));
        const double from = c.brain.cursorOf(lane);
        c.setCursor(lane, f(1));
        if (x->decided && x->hand->cursor(lane, from, c.brain.cursorOf(lane), nowMs()) == Hand::BEGUN) { c.brain.markHand(); sendCanUndo(x); }   // (25a: Undo)
        sendLine(x, lane);
        if (lane >= 3) { markDirty(x); return; }   // (12h: a SHAPE lane)
        t_atom a; atom_setsym(&a, gensym((lane == 0 ? c.soundInfo() : c.moveInfo()).c_str()));
        outlet_anything(x->out[lane == 0 ? 0 : 1], gensym("info"), 1, &a);
        markDirty(x);
        return;
    }
    if (is(n, "road")) {   // lane, i t i t ... i
        if (argc < 1) return;
        const std::vector<int> v = ints(1);
        std::vector<int> marks, legs;
        for (size_t i = 0; i < v.size(); i += 2) { marks.push_back(v[i]); if (i + 1 < v.size()) legs.push_back(v[i + 1]); }
        applyRoad(x, std::max(0, std::min(NLANES - 1, (int)f(0))), marks, legs);
        sendPlay(x); markDirty(x);
        return;
    }
    if (is(n, "seq")) {    // lane, a b t ...
        if (argc < 1) return;
        const int l = std::max(0, std::min(NLANES - 1, (int)f(0))), n = x->play->lane[l].nsteps;
        const std::vector<int> was = x->lanes[l].steps;
        applySeq(x, l, ints(1));
        // OFFSET stays on its step: steps are added at the end; one taken out before it (the first that differs) moves it down
        const std::vector<int>& now = x->lanes[l].steps;
        const int m = x->play->lane[l].nsteps;
        int at = n > 0 ? std::min(n - 1, (int)std::floor(x->laneOff[l] / 100 * n + 1e-4)) : 0;
        if (m < n) {
            int i = 0;
            while (i < m && std::equal(now.begin() + 3 * i, now.begin() + 3 * i + 3, was.begin() + 3 * i)) i++;
            if (i < at) at = std::max(i, at - (n - m));
        }
        keepStep(x, l, n, at);
        sendPlay(x); markDirty(x);
        return;
    }
    if (is(n, "hello")) { x->lastShown->clear(); for (float& v : x->lastPad) v = -1; sendInfo(x); return; }   // (the displays ask when they load)
    if (is(n, "init")) {
        if (x->initAt < 0) { x->initAt = nowMs(); x->asked = 0; stateTick(x); }
        return;
    }
    if (is(n, "load")) { loadChunk(x, argc, argv); return; }
    object_warn((t_object*)x, "doesn't understand \"%s\"", n);
}
static void sh_int(t_shaper*, long) {}
static void sh_float(t_shaper*, double) {}

static void sh_perform64(t_shaper* x, t_object*, double**, long, double** outs, long numouts, long n, long, void*) {
    if (numouts < 2 || n > x->bufN) return;
    x->c->engine.process(x->bufL, x->bufR, (int)n);
    for (long i = 0; i < n; i++) { outs[0][i] = x->bufL[i]; outs[1][i] = x->bufR[i]; }
}

static void sh_dsp64(t_shaper* x, t_object* dsp64, short*, double samplerate, long maxvectorsize, long) {
    x->c->engine.prepare(samplerate);
    if (maxvectorsize > x->bufN) {   // (main thread: dsp is off while this runs)
        delete[] x->bufL; delete[] x->bufR;
        x->bufN = maxvectorsize;
        x->bufL = new float[x->bufN]; x->bufR = new float[x->bufN];
    }
    object_method(dsp64, gensym("dsp_add64"), x, sh_perform64, 0, NULL);
}

static void sh_assist(t_shaper*, void*, long m, long a, char* s) {
    if (m == ASSIST_INLET) { std::snprintf(s, 256, "notes, the parameters, the circles, the lines and the stores"); return; }
    const char* t[9] = {"(signal) Left out", "(signal) Right out", "To the sound circle", "To the movement circle", "To the lines",
                        "To the header", "To the EQ display", "To the stores (pattr)", "To the parameters (Reset, Undo)"};
    std::snprintf(s, 256, "%s", t[a < 0 ? 0 : (a > 8 ? 8 : a)]);
}

static void* sh_new(t_symbol*, long argc, t_atom* argv) {
    t_shaper* x = (t_shaper*)object_alloc(s_class);
    if (!x) return nullptr;
    dsp_setup((t_pxobject*)x, 1);
    for (int i = 6; i >= 0; i--) x->out[i] = outlet_new((t_object*)x, NULL);
    outlet_new((t_object*)x, "signal");
    outlet_new((t_object*)x, "signal");
    x->ob.z_misc |= Z_NO_INPLACE;
    const uint64_t seed = (uint64_t)std::chrono::steady_clock::now().time_since_epoch().count() ^ (uint64_t)(uintptr_t)x;
    x->c = new Controller(seed);
    x->c->engine.prepare(sys_getsr());
    x->bufN = 4096; x->bufL = new float[x->bufN]; x->bufR = new float[x->bufN];
    x->play = new PlayData();
    for (int i = 0; i < VOICES; i++) { for (int l = 0; l < NLANES; l++) x->lastHeads[i][l] = -1; x->lastOn[i] = 0; }
    for (int k = 0; k < 2; k++) for (int i = 0; i < 3; i++) x->lastDeal[k][i] = -1;
    x->lastCanUndo = -1;
    x->pulling = 0;
    for (int i = 0; i < 4; i++) x->tone[i] = 0;
    x->hp[0] = sh::HP_OFF; x->hp[1] = 0;
    x->pad[0] = x->pad[1] = 50;
    { static const double T[NLANES] = {0, 120, 150, 30, 60, 90}; for (int l = 0; l < NLANES; l++) { x->padl[l][0] = T[l]; x->padl[l][1] = 100; x->padl[l][2] = 0; } }
    for (float& v : x->lastPad) v = -1;
    x->follow[0] = x->follow[1] = 100; x->follow[2] = 45;
    const double eq0[EQ_P] = {0, 0, 2, 0, 4, 0, 6, 0, 5, 0, EQ_Q0, EQ_Q0, EQ_Q0};
    for (int i = 0; i < EQ_P; i++) x->eq[i] = eq0[i];
    x->filt[0] = FILTER_DEFAULT; x->filt[1] = 0;
    const double fe0[10] = {0, 5, 1, 600, 0.85, 200, 0, 0, 0, 0}, am0[10] = {-60, 5, 0, 300, 0, 80, -60, 0, 0, 0};   // (08b)
    const double le0[10] = {-60, 0, 0, 300, 0, 2000, -60, 0, 0, 0};   // (08b: 0 ms up, full, 2 s down: the sound as before)
    for (int i = 0; i < 10; i++) { x->fenv[i] = fe0[i]; x->amp[i] = am0[i]; for (int l = 0; l < 3; l++) x->lenv[l][i] = le0[i]; }
    for (int l = 0; l < NLANES; l++) { x->range[l][0] = sh::CUT_LO_OFF; x->range[l][1] = sh::CUT_HI_OFF; x->range[l][2] = x->range[l][3] = 0; }
    for (int l = 0; l < 3; l++) { x->cut[l][0] = sh::CUT_LO_OFF; x->cut[l][1] = sh::CUT_HI_OFF; x->cut[l][2] = 0; x->cut[l][3] = 0; }
    x->vel[0] = 100; x->vel[1] = x->vel[2] = 0;
    x->feamt = 0;   // (08b: AMOUNT starts at 0)
    x->lanes = new LaneMarks[NLANES];
    x->gather = new Gather();
    x->lastSaved = new std::vector<double>();
    x->lastLive = new std::vector<double>(); x->liveShown = false; x->lastShown = new std::vector<double>(); x->shownOld = false; x->lastNote = 45;
    x->written = new std::vector<double>[STORES];
    x->saveId = (double)(1 + (seed >> 8) % 16000000);   // (under 2^24: exact as a 32-bit float)
    x->initAt = -1; x->asked = 0; x->decided = false; x->dirty = false; x->dirtyAt = 0;
    x->torn = false;
    x->hand = new Hand();
    x->defaults = new std::map<std::string, double>();
    x->params = new std::map<std::string, double>();
    x->resetParams = new std::map<std::string, double>();
    x->resetLanes = new LaneMarks[NLANES];
    x->clears = new std::vector<LaneSet>();
    x->q = qelem_new(x, (method)sh_q);
    x->clock = clock_new(x, (method)sh_tick);
    clock_fdelay(x->clock, 50.);
    const char* pre = argc > 0 && atom_gettype(argv) == A_SYM ? atom_getsym(argv)->s_name : "";
    post("sshaper~ %s (engine) ready, device %s", VERSION, pre);
    return x;
}

static void sh_free(t_shaper* x) {
    dsp_free((t_pxobject*)x);
    clock_unset(x->clock); object_free(x->clock);
    qelem_unset(x->q); qelem_free(x->q);
    delete x->c;
    delete x->play;
    delete[] x->lanes;
    delete x->gather;
    delete x->lastSaved; delete x->lastLive; delete x->lastShown;
    delete[] x->written;
    delete x->hand;
    delete x->defaults; delete x->params; delete x->resetParams; delete[] x->resetLanes; delete x->clears;
    delete[] x->bufL; delete[] x->bufR;
}

void ext_main(void*) {
    t_class* c = class_new("sshaper~", (method)sh_new, (method)sh_free, (long)sizeof(t_shaper), 0L, A_GIMME, 0);
    class_addmethod(c, (method)sh_dsp64, "dsp64", A_CANT, 0);
    class_addmethod(c, (method)sh_assist, "assist", A_CANT, 0);
    class_addmethod(c, (method)sh_int, "int", A_LONG, 0);
    class_addmethod(c, (method)sh_float, "float", A_FLOAT, 0);
    class_addmethod(c, (method)sh_anything, "anything", A_GIMME, 0);
    class_dspinit(c);
    class_register(CLASS_BOX, c);
    s_class = c;
}
