// Sshaper: the brain (main thread): the two memory lines (timbre commits and movement commits, build 04d), the shaping
// bases, both circles' deals, the preview while a circle is held, commits and undo (RULES.md "Shaping circle and
// memory"). It makes plans (plan.h) for the audio thread; it never touches audio itself.
//
//   The memory lines: every commit is a point, evenly spaced, in commit order. A position p (0 .. n-1) sounds like the
//   road plan between commit floor(p) and the next, at p - floor(p). The sound circle commits onto the timbre line,
//   the movement circle onto the movement line (agreed 12-04: movement on its own line).
//   The circles: a deal picks, per arc, a random set of elements in a random order (prune: blocks that are there;
//   add: new rolls; blend: a newly rolled timbre's rolls; movement +: every tone, each with a rolled wobble; the wave:
//   the wobbling tones, each with a new speed; movement -: the wobbling tones). Along an arc, left to right, takes the
//   first K of them, K chosen by how much the ear hears (build 05a, agreed 12-05: ear.h): the fewest picks whose summed
//   audible change reaches that share of the arc's top; the pull's distance from the centre is the strength (agreed
//   12-03; squared, 12-03).
//   The sound circle's + arc is the exception (build 05b, user 12-05: "just build it for me to try"): along it is WHERE
//   in the spectrum the new tones lean (left low, the middle anywhere as before, right high; loosely: they still land
//   at random around that place), and the whole deal is taken (EAR_TOP of audible change); the distance alone says
//   how much (the strength fades them in).
//   06b (agreed 12-06, mockup v11): the sound - arc aims like + (where the tones taken away sit, SPREAD wide; its whole
//   deal is taken). The movement circle's third arc picks a speed along it (slow .. fast) and its reach says how many
//   of the moving tones take it; - only calms tones (along: how many, reach: how far toward still).
//   Glue (agreed 12-05): every movement point also holds a "together" amount: that share of each tone's motion is one
//   motion all the note's tones share. 06b: the SYNC dial says what it should be; every movement pull moves the new
//   point's glue toward SYNC, as far as the pull's strength.
//   08a (agreed 12-08, mockups v13-v21): the movement circle's third arc is AMP: along = how many tones (few .. all, by
//   how much the ear hears them), the pull's distance = how deep their slow loudness drift goes. It commits onto a
//   third line, AMP (each tone's drift: depth, curve, swell), with its own road and steps. CALM (-) calms the tones it
//   picks on both the movement and the AMP line by the same amount (a full pull: still and steady); one Undo takes
//   both back. Wobble speed is no longer an arc: SPEED is a dial (synth.h speedS).
//   08b (user 12-08, gestures D and E): SWEEP, the sound circle's second mode: one held press picks ADD, BLEND or PRUNE
//   and a band of the spectrum (0 low .. 1 high: SWEEP_TOP octaves over the note). The candidates are dealt once, at
//   the press, so moving the band only picks among them (nothing reshuffles): ADD, a pool of new rolls (the band's
//   come in, the strength fades them in); PRUNE, the tones there in an order set at the press (the strength says how
//   many of the band's go; 09a: every tone of the band fades out together, the strength says how far); BLEND, a newly rolled sound (the band's tones go toward the band of it, as far as the
//   strength).
//   08d (user 12-08: "seamless blendy when I'm choosing the area"; "spread to also govern the blend"): the sound arcs
//   glide. A hold deals each arc once (+: new rolls across the whole spectrum; -: the blocks that are there; blend: a
//   newly rolled timbre); along any of the three arcs is where it aims, and each pick only takes a share, by how near
//   it sits to the aim (a Gaussian, SPREAD octaves wide), so moving the dot slides the shares instead of swapping
//   deals. + and - take shares in their deal's order until the ear hears EAR_TOP of change (the last pick a part
//   share); blend moves each tone toward the new timbre by its share (its own tones in, the old ones out).
//   Releasing a pull commits what is heard, unless the strength was ~0. Every commit goes at the end of its line
//   (agreed), and both circles are dealt again (agreed).
#pragma once
#include "ear.h"
#include "model.h"
#include "plan.h"

#include <memory>
#include <string>
#include <vector>

namespace sh {

// what the audio thread plays the lines from: one plan per gap between commits (one plan A->A for a single commit)
struct LineData { std::vector<Plan> segs; int n = 1; };
struct MoveLineData { std::vector<MovePlan> segs; int n = 1; };

enum Circle { SOUND = 0, MOVE = 1 };
enum Arc { ADD = 0, ARC2 = 1, PRUNE = 2 };   // ARC2: blend (sound), AMP (movement, 08a); clockwise from the top
enum LineId { TIMBRE = 0, MOTION = 1, AMPL = 2, CLEARED = 3 };   // CLEARED: an undo brought a lane's cleared road or steps back
constexpr int NLINES = 3;       // the memory lines (08a: timbre, movement, AMP)
constexpr int HIST_CLEAR = 3;   // in the undo order: a lane's road or steps cleared by a double-click (the wrapper keeps them)
constexpr int HIST_CALM = 4;    // in the undo order (08a): a CALM, one point on the movement and one on the AMP line
constexpr int UNDO_RESET = 5;   // undoWhat(): an Undo would bring back the lines a Reset replaced
constexpr double DRIFT_TOP = 24;   // HAND-PICKED (08a): an AMP pull's full depth, dB (the 07a AMP DRIFT knob's top, AMP_CEIL)
constexpr double DRIFT_CEIL = 60;  // HAND-PICKED (08b, user 12-08: "more and more"): AMP pulls stack up to this deep a dip

// HAND-PICKED deal sizes (RULES.md only says "a random number of elements"): enough room to go from a touch to a
// big change in one pull, without one add drowning the sound
constexpr int ADD_LO = 15, ADD_HI = 60;          // agreed (user 12-03, round 2): new rolls on the sound add arc (was 3-24;
                                                 // until 05a: the add deal now rolls until EAR_TOP, below)
constexpr int BLEND_LO = 60, BLEND_HI = 160;     // HAND-PICKED (12-03, round 2: "10 % of the complexity I expect" at 6-40):
                                                 // ~55-125 blocks once the slots fill (measured: 110 rolls -> 95 blocks)
constexpr int START_LO = 0, START_HI = 0;        // user 12-09: the first timbre is a plain sine (the fundamental alone; was 3 .. 8 rolls)
constexpr double COMMIT_MIN = 0.02;              // a release under 2 % strength changes nothing: no commit
// build 05a (agreed 12-05: strength as audible change, ear.h)
constexpr double EAR_TOP = 1.7;                  // measured: the median audible change of an old add deal (15-60 rolls,
                                                 // 400 bases): the sound arcs' add and prune reach this much at the right end
constexpr int ADD_ROLLS_MAX = 400;               // HAND-PICKED: an add deal stops rolling here even short of EAR_TOP
constexpr double TOGETHER_MAX = 0.7;             // agreed (12-05, "about 70 %"): tones never move fully in lockstep
constexpr int KMAP_N = 100;                      // HAND-PICKED: along is read in 1 % steps (the header shows the same K)
constexpr double LEAN_LO = 0.5, LEAN_HI = 6.5;    // HAND-PICKED (agreed 12-06): the + arc aims from here (left) to here
                                                 // (right), octaves over the note; the middle 3.5 = harmonic ~11
constexpr double SPREAD_LO = 0.3, SPREAD_HI = 4;  // HAND-PICKED (agreed 12-06): the SPREAD dial, octaves around the aim
constexpr double SHARE_SOFT = 0.4;                // HAND-PICKED (08b): how soft a tone's way in or out is, of its chance
constexpr double SPREAD_DEF = 1;                  // HAND-PICKED (agreed 12-06): SPREAD starts at 1 octave
constexpr double SWEEP_TOP = 7;                  // HAND-PICKED (08b): the SWEEP band's high end, octaves over the note
                                                 // (harmonic 128; the low end is the note)
constexpr int SWEEP_POOL = 240;                  // HAND-PICKED (08b): new rolls an ADD sweep deals at the press (about 4
                                                 // add deals; a narrow band still finds some)
constexpr int ADD_TRIES_MAX = 4000;              // HAND-PICKED: rolls tried (kept or dropped) per + deal, so a tight
                                                 // spread still finds its tones

class Brain {
public:
    explicit Brain(uint64_t seed = 1) : r_(seed) {
        commits_.push_back(rollTimbre(r_, ids_, r_.irange(START_LO, START_HI)));
        moves_.push_back(MoveState());
        deal();
    }

    // ---- the memory lines
    int count() const { return (int)commits_.size(); }
    int mcount() const { return (int)moves_.size(); }
    int acount() const { return (int)amps_.size(); }
    int countOf(int line) const { return line == TIMBRE ? count() : line == MOTION ? mcount() : acount(); }
    double cursor() const { return cursorT_; }
    double mcursor() const { return cursorM_; }
    double acursor() const { return cursorA_; }
    double cursorOf(int line) const { return line == TIMBRE ? cursorT_ : line == MOTION ? cursorM_ : cursorA_; }
    const MoveState& amp(int i) const { return amps_[i]; }
    const Timbre& commit(int i) const { return commits_[i]; }
    const MoveState& move(int i) const { return moves_[i]; }
    void setCursor(double p) { cursorT_ = std::max(0.0, std::min(p, (double)count() - 1)); }
    void setMCursor(double p) { cursorM_ = std::max(0.0, std::min(p, (double)mcount() - 1)); }
    void setACursor(double p) { cursorA_ = std::max(0.0, std::min(p, (double)acount() - 1)); }
    // the + arc's SPREAD (octaves around where it aims): the next pull deals again
    void setSpread(double o) {
        const double v = std::max(SPREAD_LO, std::min(SPREAD_HI, o));
        if (v != spread_) { spread_ = v; pAlong_ = -1; }   // (a hold's next pull takes the new width)
    }
    double spread() const { return spread_; }
    // SYNC (06b): the glue every movement pull moves toward, 0 .. TOGETHER_MAX
    void setSync(double g) { sync_ = std::max(0.0, std::min(TOGETHER_MAX, g)); }
    double sync() const { return sync_; }
    void setFadeLen(double f) { fadeLen_ = std::max(0.0, std::min(1.0, f)); }
    double fadeLen() const { return fadeLen_; }

    std::unique_ptr<LineData> makeLine() const {
        auto L = std::make_unique<LineData>();
        L->n = count();
        if (L->n == 1) L->segs.push_back(buildPlan(commits_[0], commits_[0], ROAD, fadeLen_, 1));
        for (int i = 0; i + 1 < L->n; i++) L->segs.push_back(buildPlan(commits_[i], commits_[i + 1], ROAD, fadeLen_, (uint32_t)i + 1));
        return L;
    }
    std::unique_ptr<MoveLineData> makeMoveLine() const {
        auto L = std::make_unique<MoveLineData>();
        L->n = mcount();
        if (L->n == 1) L->segs.push_back(buildMovePlan(moves_[0], moves_[0]));
        for (int i = 0; i + 1 < L->n; i++) L->segs.push_back(buildMovePlan(moves_[i], moves_[i + 1]));
        return L;
    }
    // the AMP line (08a): each point is every tone's slow loudness drift (Wob: db = depth, seed, swell), played like
    // the movement line
    std::unique_ptr<MoveLineData> makeAmpLine() const {
        auto L = std::make_unique<MoveLineData>();
        L->n = acount();
        if (L->n == 1) L->segs.push_back(buildMovePlan(amps_[0], amps_[0]));
        for (int i = 0; i + 1 < L->n; i++) L->segs.push_back(buildMovePlan(amps_[i], amps_[i + 1]));
        return L;
    }

    // the timbre / the movement at a position on its line (the shaping bases)
    Timbre at(double p) const {
        const int n = count();
        p = std::max(0.0, std::min(p, (double)n - 1));
        int i = (int)std::floor(p);
        if (i >= n - 1) return commits_[n - 1];
        const double f = p - i;
        if (f < 1e-9) return commits_[i];
        const Plan pl = buildPlan(commits_[i], commits_[i + 1], ROAD, fadeLen_, (uint32_t)i + 1);
        return materialise(pl, f, commits_[i], commits_[i + 1]);
    }
    MoveState atM(double p) const {
        const int n = mcount();
        p = std::max(0.0, std::min(p, (double)n - 1));
        int i = (int)std::floor(p);
        if (i >= n - 1) return moves_[n - 1];
        const double f = p - i;
        if (f < 1e-9) return moves_[i];
        return materialiseMove(buildMovePlan(moves_[i], moves_[i + 1]), f);
    }
    MoveState atA(double p) const {
        const int n = acount();
        p = std::max(0.0, std::min(p, (double)n - 1));
        int i = (int)std::floor(p);
        if (i >= n - 1) return amps_[n - 1];
        const double f = p - i;
        if (f < 1e-9) return amps_[i];
        return materialiseMove(buildMovePlan(amps_[i], amps_[i + 1]), f);
    }

    // ---- the circles
    int dealSize(int circle, int arc) const {
        if (circle == SOUND) return arc == PRUNE ? (int)prune_.size() : (arc == ADD ? (int)add_.size() : (int)blend_.blocks.size() - 1);
        return arc == PRUNE ? (int)mprune_.size() : (arc == ADD ? (int)madd_.size() : (int)mdrift_.size());
    }
    static int kFor(double along, int m) { return m <= 0 ? 0 : std::max(1, std::min(m, (int)std::ceil(along * m - 1e-9))); }
    // how many picks a pull at `along` takes (by audible change, ear.h)
    int kAt(int circle, int arc, double along) const {
        if (circle == SOUND) return dealSize(circle, arc);   // (08b: the sound arcs take shares, not a count)
        return kForAudible(along, cumM_[arc], 1e30);
    }

    // a pull: returns true when the preview's plan changed (publish previewPlan() / previewMove()); t is the strength
    bool pull(int circle, int arc, double along, double strength) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {   // a new hold: the bases are the sound and the movement at the cursors; deal again if they moved
            if (dealtT_ != cursorT_ || dealtM_ != cursorM_ || dealtA_ != cursorA_) deal();
            else { baseT_ = at(cursorT_); baseM_ = atM(cursorM_); baseA_ = atA(cursorA_); }
            holding_ = true;
        }
        // agreed (12-03, round 3): squared, so a small pull is near silent (10 % -> -40 dB); 08b (user 12-08): the AMP arc
        // straight, so half a pull is half the depth
        t_ = circle == MOVE && arc == ARC2 ? strength : strength * strength;
        along = std::max(0.0, std::min(1.0, along));
        if (circle == SOUND) {   // (08b: along is where every sound arc aims; the shares glide with it)
            if (havePlan_ && pc_ == SOUND && arc == pa_ && along == pAlong_) return false;
            pc_ = SOUND; pa_ = arc; pAlong_ = along;
            soundTarget(arc, along);
            havePlan_ = true;
            return true;
        }
        const int q = (int)std::lround(strength * 20);   // (the glue moves with the strength)
        const int k = kOf(circle, arc, std::round(along * KMAP_N) / KMAP_N);   // (on the circle's K map: 1 % steps)
        if (havePlan_ && circle == pc_ && arc == pa_ && k == pk_ && q == pq_) return false;
        pc_ = circle; pa_ = arc; pk_ = k; pq_ = q;
        if (arc != ARC2) { mtarget_ = mtargetFor(arc, k); mplan_ = buildMovePlan(baseM_, mtarget_); }
        if (arc != ADD) { atarget_ = atargetFor(arc, k); aplan_ = buildMovePlan(baseA_, atarget_); }
        havePlan_ = true;
        return true;
    }
    // a SWEEP pull (08b): arc ADD / ARC2 (blend) / PRUNE, the band f0 .. f1 (0 .. 1), the strength; true when the
    // preview's plan changed. The first one of a hold deals the candidates.
    bool sweep(int arc, double f0, double f1, double strength) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {
            if (dealtT_ != cursorT_ || dealtM_ != cursorM_ || dealtA_ != cursorA_) deal();
            else { baseT_ = at(cursorT_); baseM_ = atM(cursorM_); baseA_ = atA(cursorA_); }
            holding_ = true;
            dealSweep(arc);
        } else if (arc != sweepArc_) dealSweep(arc);
        const double o0 = std::min(f0, f1) * SWEEP_TOP, o1 = std::max(f0, f1) * SWEEP_TOP;
        auto inBand = [&](const Block& b) { const double o = std::log2(std::max(1.0, (double)b.ratio)); return o >= o0 && o <= o1; };
        Timbre t = baseT_;
        int k = 0;
        uint64_t key = 1469598103934665603ull;   // (what the band picks: the plan is built again only when it changes)
        auto mix = [&](uint64_t v) { key = (key ^ v) * 1099511628211ull; };
        if (arc == ADD) {
            for (const Block& b : sweepAdd_) if (inBand(b)) { t.blocks.push_back(b); k++; mix(b.id); }
            t.s = sweepS_;
            t_ = strength * strength;   // (as the wheel: squared, the new tones fade in)
        } else if (arc == PRUNE) {
            std::vector<uint32_t> in;
            for (uint32_t id : sweepPrune_) if (const Block* b = baseT_.find(id)) if (inBand(*b)) in.push_back(id);
            k = (int)in.size();   // 09a (user 12-08: "at 99 % still undimmed, at 100 % it disappears"): every tone of the
            for (int i = 0; i < k; i++) {   // band fades out together, further out = quieter (all the way: gone)
                const uint32_t id = in[i]; mix(id);
                t.blocks.erase(std::remove_if(t.blocks.begin(), t.blocks.end(), [&](const Block& b) { return b.id == id; }), t.blocks.end());
            }
            t_ = k > 0 ? strength : 0.0;
        } else {   // blend: the band's tones toward the band of a newly rolled sound
            const uint32_t fund = baseT_.blocks.empty() ? 0 : baseT_.blocks[0].id;
            t.blocks.erase(std::remove_if(t.blocks.begin(), t.blocks.end(), [&](const Block& b) {
                if (b.id == fund || !inBand(b)) return false;
                k++; mix(b.id); return true; }), t.blocks.end());
            for (size_t i = 1; i < blend_.blocks.size(); i++) if (inBand(blend_.blocks[i])) { t.blocks.push_back(blend_.blocks[i]); k++; mix(blend_.blocks[i].id); }
            t_ = strength * strength;
        }
        mix((uint64_t)k);
        const int q = (int)(key & 0x3fffffff);
        if (havePlan_ && pc_ == SOUND && pa_ == arc && pk_ == k && pq_ == q) return false;
        pc_ = SOUND; pa_ = arc; pk_ = k; pq_ = q;
        target_ = t;
        plan_ = buildPlan(baseT_, target_, arc == ARC2 ? ROAD : LINEAR, fadeLen_, 0x5EED);
        havePlan_ = true;
        return true;
    }
    // a MOVEMENT sweep (09a, user 12-08, mockups I and v24): the press on WOBBLE or AMP set the speed (WOBBLE: the
    // turn, seconds; AMP: bars per rise and fall, free); the band f0 .. f1 (0 low .. 1 high, as SOUND's) says which
    // tones, the strength how far they move. WOBBLE: each picked tone's rolled wobble (the deal's) on top, its turn
    // toward the speed; AMP: a drift at the speed (a tone already drifting at another rate takes it as its second one,
    // agreed: rhythms that vary and stack); CALM: the picked tones toward still on both lines. The plan goes all the
    // way to the target (the strength is in the target), so the preview and the commit are what is heard.
    bool msweep(int arc, double f0, double f1, double speed, double strength) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {
            if (dealtT_ != cursorT_ || dealtM_ != cursorM_ || dealtA_ != cursorA_) deal();
            else { baseT_ = at(cursorT_); baseM_ = atM(cursorM_); baseA_ = atA(cursorA_); }
            holding_ = true;
            mseed_ = (uint32_t)(r_.next() >> 32) | 1u;
        }
        const double o0 = std::min(f0, f1) * SWEEP_TOP, o1 = std::max(f0, f1) * SWEEP_TOP;
        uint64_t key = 1469598103934665603ull;
        auto mix = [&](uint64_t v) { key = (key ^ v) * 1099511628211ull; };
        std::vector<uint32_t> in;
        for (const Block& b : baseT_.blocks) {
            const double o = std::log2(std::max(1.0, (double)b.ratio));
            if (o < o0 || o > o1) continue;
            if (arc == PRUNE) { const Wob* w = baseM_.find(b.id); const Wob* a = baseA_.find(b.id); if (!(w && w->moving()) && !(a && a->moving())) continue; }
            in.push_back(b.id); mix(b.id);
        }
        const int q = (int)std::lround(strength * 200);   // (0.5 % steps)
        mix((uint64_t)q); mix((uint64_t)std::lround(speed * 1e4)); mix((uint64_t)arc);
        const int k = q > 0 ? (int)in.size() : 0;
        const int qk = (int)(key & 0x3fffffff);
        if (havePlan_ && pc_ == MOVE && pa_ == arc && pk_ == k && pq_ == qk) return false;
        pc_ = MOVE; pa_ = arc; pk_ = k; pq_ = qk;
        const double s = strength;
        if (arc == ADD) {
            MoveState t = baseM_;
            t.together = baseM_.together + (sync_ - baseM_.together) * s;
            const double turn = std::max(TURN_LO, std::min(TURN_HI, speed));
            for (uint32_t id : in) {
                const Wob* r = nullptr;
                for (const Wob& x : madd_) if (x.id == id) { r = &x; break; }
                if (!r) continue;
                Wob& w = t.at(id);
                if (!w.moving()) { w.seed = r->seed; w.swell = r->swell; w.turn = turn; }
                else w.turn = w.turn * std::pow(turn / w.turn, s);   // (a tone already wobbling goes toward the speed)
                w.cents = std::min(PITCH_CEIL, w.cents + r->cents * s * s);   // (squared, as the wheel: a small pull is a touch)
                w.db = std::min(AMP_CEIL, w.db + r->db * s * s);
            }
            mtarget_ = t; mplan_ = buildMovePlan(baseM_, mtarget_);
        }
        if (arc == ARC2) {
            MoveState t = baseA_;
            const double sw = std::max(SWELL_MIN, std::min(SWELL_MAX, speed)), dep = s * DRIFT_TOP;
            auto same = [&](double a) { return std::fabs(std::log2(a / sw)) < 0.05; };   // HAND-PICKED: within ~3.5 %: one rate
            for (uint32_t id : in) {
                Wob& w = t.at(id);
                const uint32_t sd = (uint32_t)(hash01(id, mseed_) * 4294967295.0) | 1u;   // (each tone its own place on the curve)
                if (w.db <= 1e-6) { w.db = dep; w.swell = sw; w.seed = sd; }
                else if (same(w.swell)) w.db = std::min(DRIFT_CEIL, w.db + dep);
                else if (w.db2 > 1e-6 && same(w.swell2)) w.db2 = std::min(DRIFT_CEIL, w.db2 + dep);
                else { w.db2 = dep; w.swell2 = sw; w.seed2 = sd; }   // (a third rate takes the second's place)
                w.cents = 0;
            }
            atarget_ = t; aplan_ = buildMovePlan(baseA_, atarget_);
        }
        if (arc == PRUNE) {
            MoveState m = baseM_, a = baseA_;
            m.together = baseM_.together + (sync_ - baseM_.together) * s;
            for (uint32_t id : in) {
                if (baseM_.find(id)) { Wob& w = m.at(id); w.cents *= 1 - s; w.db *= 1 - s; }
                if (baseA_.find(id)) { Wob& w = a.at(id); w.db *= 1 - s; w.db2 *= 1 - s; }
            }
            mtarget_ = m; mplan_ = buildMovePlan(baseM_, mtarget_);
            atarget_ = a; aplan_ = buildMovePlan(baseA_, atarget_);
        }
        t_ = strength >= COMMIT_MIN ? 1.0 : 0.0;
        havePlan_ = true;
        return true;
    }
    const MoveState& baseMove() const { return baseM_; }   // (09a: what the wheels show at a press)
    const MoveState& baseAmp() const { return baseA_; }
    // 09a: the press's candidates for the views: SOUND ADD the new rolls, BLEND the new sound's tones (none otherwise)
    const std::vector<Block>* sweepCandidates() const {
        if (sweepArc_ == ADD) return &sweepAdd_;
        if (sweepArc_ == ARC2) return &blend_.blocks;
        return nullptr;
    }
    int pullCircle() const { return pc_; }
    const Timbre& previewTarget() const { return target_; }   // (the tests: what a sound pull goes toward)
    const Plan& previewPlan() const { return plan_; }
    const MovePlan& previewMove() const { return mplan_; }
    const MovePlan& previewAmp() const { return aplan_; }
    // what a movement pull previews (08a): + the movement, AMP the drift, CALM both
    bool previewsMove() const { return pc_ == MOVE && pa_ != ARC2; }
    bool previewsAmp() const { return pc_ == MOVE && pa_ != ADD; }
    double strength() const { return t_; }
    int pullK() const { return havePlan_ ? pk_ : 0; }
    bool holding() const { return holding_; }

    // release: commit what is heard (true when a commit was made)
    bool release() {
        const bool wasHolding = holding_;
        holding_ = false;
        const bool commit = wasHolding && havePlan_ && t_ >= COMMIT_MIN &&
                            (pk_ > 0 || (pc_ == MOVE && pa_ != ARC2 && std::fabs(mtarget_.together - baseM_.together) > 1e-6));
        havePlan_ = false;
        if (!commit) return false;
        if (pc_ == SOUND) { commits_.push_back(materialise(plan_, t_, baseT_, target_)); cursorT_ = count() - 1; lastLine_ = TIMBRE; }
        else {
            if (pa_ != ARC2) { moves_.push_back(materialiseMove(mplan_, t_)); cursorM_ = mcount() - 1; }
            if (pa_ != ADD) { amps_.push_back(materialiseMove(aplan_, t_)); cursorA_ = acount() - 1; }
            lastLine_ = pa_ == ADD ? MOTION : pa_ == ARC2 ? AMPL : HIST_CALM;
        }
        hist_.push_back(lastLine_);
        before_.reset();
        deal();
        return true;
    }
    int lastLine() const { return lastLine_; }   // the line the last commit or undo changed (HIST_CALM: movement and AMP)
    void cancel() { holding_ = false; havePlan_ = false; }

    // undo: the last commit, on whichever line it went (an undo straight after a reroll brings the old lines back)
    bool undo() {
        if (!hist_.empty() && hist_.back() == HIST_CLEAR) {   // a lane's clear: the wrapper puts its road or steps back
            hist_.pop_back();
            lastLine_ = CLEARED;
            return true;
        }
        if (before_) {
            commits_.swap(before_->commits); moves_.swap(before_->moves); amps_.swap(before_->amps); hist_.swap(before_->hist);
            cursorT_ = std::min(before_->cT, (double)count() - 1); cursorM_ = std::min(before_->cM, (double)mcount() - 1);
            cursorA_ = std::min(before_->cA, (double)acount() - 1);
            before_.reset();
            lastLine_ = -1;
            deal();
            return true;
        }
        if (hist_.empty()) return false;
        const int line = hist_.back();
        hist_.pop_back();
        if (line == TIMBRE && count() > 1) { commits_.pop_back(); cursorT_ = std::min(cursorT_, (double)count() - 1); }
        if ((line == MOTION || line == HIST_CALM) && mcount() > 1) { moves_.pop_back(); cursorM_ = std::min(cursorM_, (double)mcount() - 1); }
        if ((line == AMPL || line == HIST_CALM) && acount() > 1) { amps_.pop_back(); cursorA_ = std::min(cursorA_, (double)acount() - 1); }
        lastLine_ = line;
        deal();
        return true;
    }
    bool canUndo() const { return !hist_.empty() || (bool)before_; }
    // what an undo would take away: TIMBRE / MOTION / AMPL / HIST_CALM / HIST_CLEAR, -1 nothing, UNDO_RESET a reroll
    int undoWhat() const { return before_ ? UNDO_RESET : (hist_.empty() ? -1 : hist_.back()); }

    // a lane's road or steps cleared by a double-click (build 05a, user 12-05: Undo brings them back; the wrapper keeps
    // what was cleared, this keeps its place in the undo order)
    void markClear() { hist_.push_back(HIST_CLEAR); }
    // the Reset button (Reroll until 05a; user, 12-03 and 12-05): a new seed, no commit. Both lines start over from it;
    // an Undo straight after brings the lines from before back (the wrapper also puts the parameters back)
    void reroll() {
        cancel();
        before_.reset(new Before{commits_, moves_, amps_, hist_, cursorT_, cursorM_, cursorA_});
        commits_.assign(1, rollTimbre(r_, ids_, r_.irange(START_LO, START_HI)));
        moves_.assign(1, MoveState());
        amps_.assign(1, MoveState());
        hist_.clear();
        cursorT_ = cursorM_ = cursorA_ = 0;
        lastLine_ = -1;
        deal();
    }
    // one circle dealt again (its re-deal button); the other keeps its deal
    void redeal(int circle) {
        cancel();
        baseT_ = at(cursorT_); baseM_ = atM(cursorM_); baseA_ = atA(cursorA_);
        dealtT_ = cursorT_; dealtM_ = cursorM_; dealtA_ = cursorA_;
        if (circle == SOUND) dealSound(); else dealMove();
    }
    // the K a pull takes at KMAP_N + 1 places along an arc (0, 1 % .. 100 %), for the circle's header
    void kmap(int circle, int arc, int* out) const { for (int i = 0; i <= KMAP_N; i++) out[i] = kOf(circle, arc, (double)i / KMAP_N); }
    int kOf(int circle, int arc, double along) const {
        if (circle == SOUND) return dealSize(circle, arc);   // (08b: along is where; the shares say how much)
        return kAt(circle, arc, along);
    }

    // SWEEP's candidates (08b), dealt once at the press: ADD a pool of new rolls over the whole spectrum; PRUNE the tones
    // there (not the fundamental) in a shuffled order; BLEND the deal's newly rolled sound (blend_)
    void dealSweep(int arc) {
        sweepArc_ = arc;
        sweepAdd_.clear(); sweepPrune_.clear();
        Rng rr(r_.next());
        if (arc == ADD) {
            Timbre t = baseT_;
            Roller ro(t, rr, ids_, false);
            for (int tries = 0; tries < ADD_TRIES_MAX && (int)(t.blocks.size() - baseT_.blocks.size()) < SWEEP_POOL; tries++) ro.roll();
            sweepAdd_.assign(t.blocks.begin() + baseT_.blocks.size(), t.blocks.end());
            sweepS_ = t.s;
        } else if (arc == PRUNE) {
            for (size_t i = 1; i < baseT_.blocks.size(); i++) sweepPrune_.push_back(baseT_.blocks[i].id);
            for (size_t i = sweepPrune_.size(); i > 1; i--) std::swap(sweepPrune_[i - 1], sweepPrune_[(size_t)rr.irange(0, (int)i - 1)]);
        }
    }
    int sweepPoolSize() const { return sweepArc_ == ADD ? (int)sweepAdd_.size() : sweepArc_ == PRUNE ? (int)sweepPrune_.size() : (int)blend_.blocks.size() - 1; }

    // ---- the deal (after every commit and undo, and when a hold starts somewhere new)
    void deal() {
        baseT_ = at(cursorT_); baseM_ = atM(cursorM_); baseA_ = atA(cursorA_);
        dealtT_ = cursorT_; dealtM_ = cursorM_; dealtA_ = cursorA_;
        dealSound();
        dealMove();
    }
    void dealSound() {
        // sound -: every block but the fundamental, in a shuffled order
        prune_.clear();
        for (size_t i = 1; i < baseT_.blocks.size(); i++) prune_.push_back(baseT_.blocks[i].id);
        shuffle(prune_);
        dealSeed_ = (uint32_t)(r_.next() >> 32);
        dealAdd();
        // blend: a newly rolled timbre (08b: each of its tones and the sound's own take shares by where they sit)
        blend_ = rollTimbre(r_, ids_, r_.irange(BLEND_LO, BLEND_HI));
    }
    // the sound + deal (08b): new rolls across the whole spectrum, each seeing the ones before it (the roller makes every
    // octave equally likely), as many as ADD_TRIES_MAX tries give (06a's tries for one place); rolls above the ear (20 kHz
    // at the test note) are dropped. A pull takes shares of them around its aim (soundTarget).
    void dealAdd() {
        Rng rr(r_.next());
        Timbre t = baseT_;
        Roller ro(t, rr, ids_, false);
        const double top = std::log2(20000.0 / REF_HZ);
        for (int tries = 0; tries < ADD_TRIES_MAX; tries++) {
            if (!ro.roll()) continue;
            if (std::log2(std::max(1.0, t.blocks.back().ratio)) >= top) t.blocks.pop_back();
        }
        add_.assign(t.blocks.begin() + baseT_.blocks.size(), t.blocks.end());
        addS_ = t.s;
    }
    // a tone's share for an aim (08b): 06a's Gaussian chance (its distance in octaves, SPREAD wide) against the tone's
    // own fixed draw u, made soft: a tone near the aim is in whole, one far off out, one at the edge of its chance part
    // way (SHARE_SOFT wide), so the aim moving fades tones in and out instead of swapping them
    double share(const Block& b, double aim) const {
        const double x = (std::log2(std::max(1.0, b.ratio)) - aim) / spread_;
        const double u = SHARE_SOFT / 2 + (1 - SHARE_SOFT) * hash01(b.id, dealSeed_);   // (far off: none; at the aim: whole)
        return std::max(0.0, std::min(1.0, (std::exp(-x * x) - u) / SHARE_SOFT + 0.5));
    }
    static double aimOf(double along) { return LEAN_LO + (LEAN_HI - LEAN_LO) * along; }
    // the sound arcs' target for a place along (08b): the plan from the base, each tone's end level set by its share
    void soundTarget(int arc, double along) {
        const double aim = aimOf(along);
        std::vector<std::pair<uint32_t, float>> g;   // a tone's amplitude at the end of the way
        target_ = baseT_;
        if (arc == ADD || arc == PRUNE) {   // shares in the deal's order until the ear hears EAR_TOP (the last a part)
            const EarProfile base = EarProfile::of(baseT_);
            EarProfile e = base;
            double d = 0;
            const int m = arc == ADD ? (int)add_.size() : (int)prune_.size();
            for (int i = 0; i < m && d < EAR_TOP; i++) {
                const Block* b = arc == ADD ? &add_[i] : baseT_.find(prune_[i]);
                if (!b) continue;
                double w = share(*b, aim);
                if (w < 1e-3) continue;   // (-60 dB: nothing)
                auto power = [&](double x) { return arc == ADD ? x * x : -(1 - (1 - x) * (1 - x)); };
                EarProfile f = e; f.add(*b, power(w));
                const double nd = f.dist(base);
                if (nd > EAR_TOP && nd > d) { w *= (EAR_TOP - d) / (nd - d); f = e; f.add(*b, power(w)); }
                e = f; d = std::max(d, f.dist(base));
                if (arc == ADD) { target_.blocks.push_back(*b); g.push_back({b->id, (float)w}); }
                else g.push_back({b->id, (float)(1 - w)});
            }
            if (arc == ADD) target_.s = addS_;
        } else {   // blend: the new timbre's tones in by their shares, the sound's own out by theirs
            for (size_t i = 1; i < baseT_.blocks.size(); i++) g.push_back({baseT_.blocks[i].id, (float)(1 - share(baseT_.blocks[i], aim))});
            for (size_t i = 0; i < blend_.blocks.size(); i++) {
                const Block& b = blend_.blocks[i];
                if (b.id == 1) continue;   // (one fundamental: the sound's)
                const double w = share(b, aim);
                if (w < 1e-3) continue;
                target_.blocks.push_back(b); g.push_back({b.id, (float)w});
            }
        }
        plan_ = buildPlan(baseT_, target_, LINEAR, fadeLen_, 0x5EED);
        for (Entry& en : plan_.e)
            for (const auto& x : g) if (x.first == (en.idB ? en.idB : en.idA)) { en.gb = x.second; break; }
        pk_ = 0;   // (how many picks take a share that is heard: a release with none commits nothing)
        for (const auto& x : g) if (arc == ADD || arc == ARC2 ? x.second > 1e-3f && !baseT_.find(x.first) : x.second < 0.999f) pk_++;
    }
    void dealMove() {
        // agreed (12-04): along an arc = how many of the deal's picks, one .. all
        madd_.clear(); mdrift_.clear(); mprune_.clear();
        for (const Block& b : baseT_.blocks) {
            madd_.push_back(Roller::rollWob(r_, b.id));   // + : every tone, each with its own rolled wobble
            // AMP (08a): every tone, each with its own drift curve and swell (a tone already drifting keeps its own)
            Wob d; d.id = b.id; d.db = DRIFT_TOP; d.cents = 0;
            d.seed = (uint32_t)(r_.next() >> 32) | 1u; d.swell = SWELLS[r_.irange(0, 3)];
            if (const Wob* a = baseA_.find(b.id)) if (a->moving()) { d.seed = a->seed; d.swell = a->swell; }
            mdrift_.push_back(d);
            const Wob* w = baseM_.find(b.id);
            const Wob* a = baseA_.find(b.id);
            if ((w && w->moving()) || (a && a->moving())) mprune_.push_back(b.id);   // CALM: wobbling or drifting
        }
        shuffle(madd_); shuffle(mdrift_); shuffle(mprune_);
        // along: by how much the ear hears the tones (their own loudness, ear.h), not by their count (agreed 12-05)
        auto w = [&](uint32_t id) { const Block* b = baseT_.find(id); return b ? earWeight(*b) : 0.0; };
        for (int a = 0; a < 3; a++) cumM_[a].assign(1, 0.0);
        for (const Wob& x : madd_) cumM_[ADD].push_back(cumM_[ADD].back() + w(x.id));
        for (const Wob& x : mdrift_) cumM_[ARC2].push_back(cumM_[ARC2].back() + w(x.id));
        for (uint32_t id : mprune_) cumM_[PRUNE].push_back(cumM_[PRUNE].back() + w(id));
    }

    // counts for the views
    int blocksAt(double p) const { return at(p).count(); }
    int movingAt(double pT, double pM) const {
        const Timbre t = at(pT); const MoveState m = atM(pM);
        int n = 0;
        for (const Block& b : t.blocks) { const Wob* w = m.find(b.id); if (w && w->moving()) n++; }
        return n;
    }
    const Timbre& base() const { return baseT_; }
    const std::vector<Block>& addDeal() const { return add_; }

    // ---- saving (state.h)
    const std::vector<Timbre>& timbres() const { return commits_; }
    const std::vector<MoveState>& moves() const { return moves_; }
    const std::vector<MoveState>& amps() const { return amps_; }
    const std::vector<int>& history() const { return hist_; }
    uint32_t idsNext() const { return ids_.next; }
    void restore(std::vector<Timbre> t, std::vector<MoveState> m, std::vector<int> h, uint32_t next, double cT, double cM,
                 std::vector<MoveState> a = {}, double cA = 0) {
        if (t.empty() || m.empty()) return;
        cancel();
        if (a.empty()) a.assign(1, MoveState());   // (a set saved before 08a: the AMP line starts still)
        commits_ = std::move(t); moves_ = std::move(m); amps_ = std::move(a); hist_ = std::move(h);
        ids_.next = std::max(ids_.next, next);
        for (const Timbre& x : commits_) for (const Block& b : x.blocks) ids_.next = std::max(ids_.next, b.id + 1);
        before_.reset();
        lastLine_ = -1;
        cursorT_ = std::max(0.0, std::min(cT, (double)count() - 1));
        cursorM_ = std::max(0.0, std::min(cM, (double)mcount() - 1));
        cursorA_ = std::max(0.0, std::min(cA, (double)acount() - 1));
        deal();
    }

private:
    struct Before { std::vector<Timbre> commits; std::vector<MoveState> moves, amps; std::vector<int> hist; double cT, cM, cA; };
    Rng r_;
    Ids ids_;
    std::vector<Timbre> commits_;
    std::vector<MoveState> moves_;
    std::vector<MoveState> amps_ = std::vector<MoveState>(1);   // the AMP line (08a)
    std::vector<int> hist_;                  // which line each commit went on, in order (for undo)
    std::unique_ptr<Before> before_;         // the lines a reroll replaced (until the next commit)
    double cursorT_ = 0, cursorM_ = 0, cursorA_ = 0, dealtT_ = -1, dealtM_ = -1, dealtA_ = -1, fadeLen_ = 0.4;   // agreed: fade length default 40 %
    int lastLine_ = -1;
    Timbre baseT_, target_;
    MoveState baseM_, mtarget_, baseA_, atarget_;
    Plan plan_;
    MovePlan mplan_, aplan_;
    bool holding_ = false, havePlan_ = false;
    int pc_ = -1, pa_ = -1, pk_ = -1, pq_ = -1;
    std::vector<double> cumM_[3];   // each arc's summed audible change after 0 .. all of its deal's picks
    double t_ = 0;
    // the deals
    std::vector<uint32_t> prune_;
    std::vector<Block> add_;
    double addS_ = 0;
    double pAlong_ = -1;       // the sound pull's along the plan was made for (08b)
    uint32_t dealSeed_ = 1;    // each tone's fixed draw against its chance (08b, share())
    double sync_ = 0;          // the SYNC dial (06b): glue, 0 .. TOGETHER_MAX
    double spread_ = SPREAD_DEF;   // the + arc's SPREAD dial, octaves
    Timbre blend_;
    std::vector<Wob> madd_;
    std::vector<Wob> mdrift_;   // AMP (08a): every tone's drift at full depth, shuffled
    std::vector<uint32_t> mprune_;
    // SWEEP (08b): this press's candidates
    int sweepArc_ = -1;
    std::vector<Block> sweepAdd_;
    double sweepS_ = 0;
    std::vector<uint32_t> sweepPrune_;
    uint32_t mseed_ = 1;   // 09a: this MOVEMENT press's curves (each tone its own place on them)

    template <typename T> void shuffle(std::vector<T>& v) {
        for (int i = (int)v.size() - 1; i > 0; i--) std::swap(v[i], v[r_.irange(0, i)]);
    }

    // agreed (12-04): + adds a rolled wobble on top of any wobble already there, up to +-600 cents and +-24 dB; - calms
    // picks (full strength = still). Glue: + and - move "together" toward SYNC (the strength fades it like the rest)
    MoveState mtargetFor(int arc, int k) const {
        MoveState t = baseM_;
        t.together = sync_;
        if (arc == ADD) {
            for (int i = 0; i < k && i < (int)madd_.size(); i++) {
                const Wob& a = madd_[i];
                Wob& w = t.at(a.id);
                if (!w.moving()) { w.turn = a.turn; w.seed = a.seed; w.swell = a.swell; }
                w.cents = std::min(PITCH_CEIL, w.cents + a.cents);
                w.db = std::min(AMP_CEIL, w.db + a.db);
            }
        } else {
            for (int i = 0; i < k && i < (int)mprune_.size(); i++) if (baseM_.find(mprune_[i])) { Wob& w = t.at(mprune_[i]); w.cents = 0; w.db = 0; }
        }
        return t;
    }
    // AMP (08a): the first k tones drift DRIFT_TOP deep (the strength fades it in); CALM: the picks' drift goes still
    MoveState atargetFor(int arc, int k) const {
        MoveState t = baseA_;
        if (arc == ARC2) {
            for (int i = 0; i < k && i < (int)mdrift_.size(); i++) {
                const Wob& d = mdrift_[i];
                Wob& w = t.at(d.id);
                w.seed = d.seed; w.swell = d.swell; w.cents = 0; w.db = std::min(DRIFT_CEIL, w.db + DRIFT_TOP);   // (08b: on top)
            }
        } else {
            for (int i = 0; i < k && i < (int)mprune_.size(); i++) if (baseA_.find(mprune_[i])) t.at(mprune_[i]).db = 0;
        }
        return t;
    }
};

}  // namespace sh
