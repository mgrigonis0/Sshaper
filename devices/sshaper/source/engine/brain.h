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
//   point's glue toward SYNC, as far as the pull's strength. 11a (user 12-10: "yes, make sync global"): SYNC is one live
//   value the engine plays at every point; the points' own glue is kept in the saved sets but no longer heard.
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
#include "pulls.h"
#include "shape.h"

#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>

namespace sh {

// what the audio thread plays the lines from: one plan per gap between commits (one plan A->A for a single commit)
struct LineData { std::vector<Plan> segs; int n = 1; };
// 10a: a movement line is played on every TIMBRE point (pulls.h): segs[ti * nsegs + s] is gap s of the movement line
// with its pulls played on TIMBRE point ti; a note between two TIMBRE points glides from the one to the other
// (memory: the line once with every pull on its own tones, base[s]; per timbre only the tones that differ there, the
// stand-ins: a tone not in segs[ti * nsegs + s] moves as in base[s])
struct MoveLineData {
    std::vector<MovePlan> base, segs; int n = 1, nsegs = 1, nt = 1;
    const MovePlan* at(int ti, int s) const {
        if (segs.empty()) return nullptr;
        ti = std::max(0, std::min(ti, nt - 1)); s = std::max(0, std::min(s, nsegs - 1));
        return &segs[(size_t)ti * nsegs + s];
    }
    const MovePlan* baseAt(int s) const { return base.empty() ? nullptr : &base[std::max(0, std::min(s, (int)base.size() - 1))]; }
};

enum Circle { SOUND = 0, MOVE = 1 };
// 25b (user 12-25, RE-BLEND, the middle tool of every lane: "each affected tone starts to get the rerolled value depending on
// strength"; as much as before, a share of it rolled anew): a TIMBRE sweep's arc and VIBRATO's (REBLEND), AMP's (REBLEND_AMP)
enum Arc { ADD = 0, ARC2 = 1, PRUNE = 2, REBLEND = 3, REBLEND_AMP = 4 };   // ARC2: blend (sound), AMP (movement, 08a); clockwise from the top
enum LineId { TIMBRE = 0, MOTION = 1, AMPL = 2, CLEARED = 3 };   // CLEARED: an undo brought a lane's cleared road or steps back
constexpr int NLINES = 3;       // the memory lines (08a: timbre, movement, AMP)
constexpr int HIST_CLEAR = 3;   // in the undo order: a lane's road or steps cleared by a double-click (the wrapper keeps them)
constexpr int HIST_CALM = 4;    // in the undo order (08a): a CALM, one point on the movement and one on the AMP line
constexpr int UNDO_RESET = 5;   // undoWhat(): an Undo would bring back the lines a Reset replaced
constexpr int HIST_GROUP = 6, HIST_GROUP_END = 7;
constexpr int HIST_DEL = 8;   // 15e (user 12-15 23:31, mockup v6): a point deleted on POINTS; Undo puts it back (dels_)   // 15d (user 12-15: "yes, all at once"): RANDOM's xN commits, one Undo takes the batch
constexpr int HIST_PARAM = 9;   // 25a: a hand's move on the controls or the points (hand.h keeps what it was)
constexpr int HIST_SHAPE = 10;  // 12h: in the undo order and lastLine(): a commit on SHAPE line l is HIST_SHAPE + l
constexpr int NLANES = 6;       // 12h: the lanes (TIMBRE, PITCH MOD, AMP on BODY; REVOICE, VOWEL, SIEVE on SHAPE)

// HAND-PICKED deal sizes (RULES.md only says "a random number of elements"): enough room to go from a touch to a
// big change in one pull, without one add drowning the sound
constexpr int ADD_LO = 15, ADD_HI = 60;          // agreed (user 12-03, round 2): new rolls on the sound add arc (was 3-24;
                                                 // until 05a: the add deal now rolls until EAR_TOP, below)
constexpr int BLEND_LO = 60, BLEND_HI = 160;     // HAND-PICKED (12-03, round 2: "10 % of the complexity I expect" at 6-40):
                                                 // ~55-125 blocks once the slots fill (measured: 110 rolls -> 95 blocks)
// 11b (user 12-11: "where you press on the arc to start is the complexity of the tone that will be generated"): a SWEEP
// press on BLEND rolls its new sound there, BLEND_C_LO rolls at the arc's left end .. BLEND_C_HI at its right (log)
constexpr double BLEND_C_LO = 12, BLEND_C_HI = 320;   // HAND-PICKED: the middle (~62) as the old 60 .. 160's low end
inline int blendRolls(double along) { along = std::max(0.0, std::min(1.0, along)); return (int)std::lround(BLEND_C_LO * std::pow(BLEND_C_HI / BLEND_C_LO, along)); }
constexpr double RE_MOVE = 1.8;                  // HAND-PICKED (25b): RE-BLEND's new depths of movement, 1/1.8 .. 1.8 of the old ones
constexpr int START_LO = 0, START_HI = 0;        // user 12-09: the first timbre is a plain sine (the fundamental alone; was 3 .. 8 rolls)
constexpr double COMMIT_MIN = 0.02;              // a release under 2 % strength changes nothing: no commit
constexpr double THICK_LO = 0.1;                  // HAND-PICKED (15c): TIMBRE ADD / PRUNE at "sparse" / "few": 10 % of the band's
inline double thickShare(double a) { return THICK_LO + (1 - THICK_LO) * std::max(0.0, std::min(1.0, a)); }   //   candidates
// build 05a (agreed 12-05: strength as audible change, ear.h)
constexpr double EAR_TOP = 1.7;                  // measured: the median audible change of an old add deal (15-60 rolls,
                                                 // 400 bases): the sound arcs' add and prune reach this much at the right end
constexpr int ADD_ROLLS_MAX = 400;               // HAND-PICKED: an add deal stops rolling here even short of EAR_TOP
constexpr double TOGETHER_MAX = 0.7;             // agreed (12-05, "about 70 %"): tones never move fully in lockstep
constexpr double SYNC_MAX = 1.0;                 // 12c (user 12-12): SYNC to 100 %; past TOGETHER_MAX it locks the notes together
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
        moves_.push_back(MovePoint());
        deal();
    }

    // ---- the memory lines
    int count() const { return (int)commits_.size(); }
    int mcount() const { return (int)moves_.size(); }
    int acount() const { return (int)amps_.size(); }
    int countOf(int line) const { return line >= 3 ? scount(std::min(line, NLANES - 1) - 3) : line == TIMBRE ? count() : line == MOTION ? mcount() : acount(); }   // (12h: lanes 3 .. 5 the SHAPE lines)
    double cursor() const { return cursorT_; }
    double mcursor() const { return cursorM_; }
    double acursor() const { return cursorA_; }
    double cursorOf(int line) const { return line >= 3 ? scursor(std::min(line, NLANES - 1) - 3) : line == TIMBRE ? cursorT_ : line == MOTION ? cursorM_ : cursorA_; }
    // a movement / AMP point's movement, played on the timbre at the TIMBRE cursor (10a: points hold pulls)
    MoveState amp(int i) const { return res(amps_[i], at(cursorT_), true); }
    const Timbre& commit(int i) const { return commits_[i]; }
    MoveState move(int i) const { return res(moves_[i], at(cursorT_), false); }
    const MovePoint& movePoint(int i) const { return moves_[i]; }
    const MovePoint& ampPoint(int i) const { return amps_[i]; }
    // a point's pulls played on a timbre (pulls.h); amp: the AMP line's drift, else PITCH MOD's wobble
    MoveState res(const MovePoint& P, const Timbre& T, bool amp) const { return res(P, TimbreView(T), amp); }
    MoveState res(const MovePoint& P, const TimbreView& V, bool amp) const { return resolvePoint(P, V, amp, [this](uint32_t k) { return pullAt(k); }, (uint32_t)pulls_.size()); }
    // pull k of the pool (the one being held: pulls_.size())
    const Pull* pullAt(uint32_t k) const {
        if (k < pulls_.size()) return &pulls_[k];
        return havePending_ && k == pulls_.size() ? &pending_ : nullptr;
    }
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
    void setSync(double g) { sync_ = std::max(0.0, std::min(SYNC_MAX, g)); }
    double sync() const { return sync_; }
    void setFadeLen(double f) { fadeLen_ = std::max(0.0, std::min(1.0, f)); }
    double fadeLen() const { return fadeLen_; }

    // ---- 12h: the SHAPE lines (shape.h): REVOICE, VOWEL, SIEVE
    int scount(int l) const { return (int)shapes_[l].size(); }
    double scursor(int l) const { return cursorS_[l]; }
    void setSCursor(int l, double p) { cursorS_[l] = std::max(0.0, std::min(p, (double)scount(l) - 1)); }
    const std::vector<ShapeTable>& shapes(int l) const { return shapes_[l]; }
    ShapeTable shapeHere(int l) const { ShapeTable t; shapeAt(shapes_[l], (float)cursorS_[l], t); return t; }
    // a SHAPE wheel held: wheel 0 add, 1 take away; arc = the line; along where the press was (dealt then); f0 .. f1
    // where the puck aims; s its strength. True when what is heard changed (the preview: shapeHeld())
    bool shapePull(int wheel, int arc, double along, double f0, double f1, double s, const KeyCtx& kc = KeyCtx()) {
        if (arc < 0 || arc >= NSHAPE) return false;
        if (!sHold_ || wheel != sWheel_ || arc != sArc_) { sdeal_.deal(r_); sHold_ = true; sWheel_ = wheel; sArc_ = arc; sBase_ = shapeHere(arc); }
        bool present[SH_N] = {};
        for (const Block& x : at(cursorT_).blocks) if (x.layer == HARM && x.slot >= 1 && x.slot <= SH_N) present[x.slot - 1] = true;
        sK_ = shapeTarget(wheel, arc, along, f0, f1, s, sdeal_, sBase_, sTarget_, present, kc);
        sS_ = s;
        return true;
    }
    bool shapeHolding() const { return sHold_; }
    int shapeArc() const { return sArc_; }
    int shapeWheel() const { return sWheel_; }
    int shapeK() const { return sHold_ ? sK_ : 0; }
    const ShapeTable& shapeHeld() const { return sTarget_; }
    // let go: the target goes at the end of its line (unless it changed nothing)
    bool shapeRelease() {
        if (!sHold_) return false;
        sHold_ = false;
        if (sK_ <= 0 || sS_ < COMMIT_MIN) return false;
        shapes_[sArc_].push_back(sTarget_);
        cursorS_[sArc_] = scount(sArc_) - 1;
        lastLine_ = HIST_SHAPE + sArc_;
        hist_.push_back(lastLine_);
        before_.reset();
        return true;
    }
    void shapeCancel() { sHold_ = false; }
    // RANDOM COMMIT (user 13:45): one fully random gesture committed on SHAPE line l
    bool randomShape(int l) {
        const RandomGesture g = sh::randomShape(r_, l);
        shapePull(g.wheel, g.arc, g.along, g.f0, g.f1, g.s);
        const bool made = shapeRelease();
        sHold_ = false;
        return made;
    }
    void restoreShapes(const std::vector<ShapeTable>* L, const double* c) {
        for (int l = 0; l < NSHAPE; l++) {
            shapes_[l] = L[l].empty() ? std::vector<ShapeTable>(1) : L[l];
            cursorS_[l] = std::max(0.0, std::min(c[l], (double)scount(l) - 1));
        }
    }

    // 25a: the PAD's Loop: every line gets its closing way too; true when that changed
    bool setLoop(bool on) { if (on == loop_) return false; loop_ = on; return true; }
    std::unique_ptr<LineData> makeLine() const {
        auto L = std::make_unique<LineData>();
        L->n = count();
        if (L->n == 1) L->segs.push_back(buildPlan(commits_[0], commits_[0], ROAD, fadeLen_, 1));
        for (int i = 0; i + 1 < L->n; i++) L->segs.push_back(buildPlan(commits_[i], commits_[i + 1], ROAD, fadeLen_, (uint32_t)i + 1));
        if (loop_ && L->n > 1) L->segs.push_back(buildPlan(commits_[L->n - 1], commits_[0], ROAD, fadeLen_, (uint32_t)L->n));   // (25a: the ring's closing way)
        return L;
    }
    // 10a: a movement line's points played on every timbre of ts (pulls.h). What the audio thread gets is small: the
    // line once with every pull on its own tones (base), and for each timbre only the tones that differ there (the
    // stand-ins). rows: the timbres' rows made before, by timbre and points (CPU: a commit makes only what changed)
    std::unique_ptr<MoveLineData> makeMoveLineOf(const std::vector<MovePoint>& pts, const std::vector<Timbre>& ts, bool amp,
                                                 std::map<std::pair<uint64_t, uint64_t>, std::vector<MovePlan>>* rows = nullptr) const {
        auto L = std::make_unique<MoveLineData>();
        L->n = (int)pts.size(); L->nsegs = loop_ && L->n > 1 ? L->n : std::max(1, L->n - 1); L->nt = (int)ts.size();
        const Timbre U = unionOf(ts, pts);
        const TimbreView VU(U);
        const std::vector<MoveState> su = statesOn(pts, VU, amp);
        L->base = planRow(su, su, nullptr, loop_);
        const uint64_t pk = rows ? hashPoints(pts) ^ (loop_ ? 0x9E3779B97F4A7C15ull : 0) : 0;
        std::map<std::pair<uint64_t, uint64_t>, std::vector<MovePlan>> kept;
        std::map<uint64_t, std::shared_ptr<TimbreView>> views;
        L->segs.reserve((size_t)L->nt * L->nsegs);
        for (const Timbre& T : ts) {
            const uint64_t tk = rows ? hashTimbre(T) : 0;
            const std::pair<uint64_t, uint64_t> key{tk, pk};
            if (rows) {
                auto it = kept.find(key);
                if (it == kept.end()) { auto r = rows->find(key); if (r != rows->end()) it = kept.emplace(key, std::move(r->second)).first; }
                if (it != kept.end()) { L->segs.insert(L->segs.end(), it->second.begin(), it->second.end()); continue; }
            }
            // (each pull matched once per timbre; for the lines the matchings are kept from build to build)
            std::shared_ptr<TimbreView> pv;
            if (rows) {
                auto v = views_.find(tk);
                pv = v != views_.end() ? v->second : std::make_shared<TimbreView>(T, true);
                views[tk] = pv;
            } else pv = std::make_shared<TimbreView>(T);
            const std::vector<MovePlan> row = planRow(statesOn(pts, *pv, amp), su, pv.get(), loop_);
            L->segs.insert(L->segs.end(), row.begin(), row.end());
            if (rows) kept[key] = row;
        }
        if (rows) {   // (rows and views no timbre uses now are let go)
            rows->swap(kept);
            for (auto& v : views) views_[v.first] = v.second;
            for (auto it = views_.begin(); it != views_.end();) {
                bool used = views.count(it->first) > 0;
                for (const Timbre& T : commits_) if (!used && hashTimbre(T) == it->first) used = true;
                it = used ? std::next(it) : views_.erase(it);
            }
        }
        return L;
    }
    std::unique_ptr<MoveLineData> makeMoveLine() const { return makeMoveLineOf(moves_, commits_, false, &rowsM_); }
    // the AMP line (08a): each tone's slow loudness drift (Wob: db = depth, seed, swell), played like the movement line
    std::unique_ptr<MoveLineData> makeAmpLine() const { return makeMoveLineOf(amps_, commits_, true, &rowsA_); }
    // a movement pull's preview (10a): the way from the base point to the target, on every TIMBRE point. The base's
    // movement on each timbre is worked out once a hold (CPU: a drag only plays the held pull on top)
    std::unique_ptr<MoveLineData> previewMoveLine(bool amp) const {
        const int l = amp ? 1 : 0;
        const MovePoint& base = amp ? basePA_ : basePM_;
        const MovePoint& target = amp ? atargetP_ : mtargetP_;
        if (hc_.hold != holdN_) {
            hc_ = HoldCache();
            hc_.hold = holdN_;
            for (const Timbre& T : commits_) {
                const uint64_t tk = hashTimbre(T);
                auto v = views_.find(tk);
                hc_.V.push_back(v != views_.end() ? v->second : (views_[tk] = std::make_shared<TimbreView>(T, true)));
            }
        }
        if (!hc_.have[l]) {
            hc_.have[l] = true;
            std::vector<MovePoint> both{base, target};
            hc_.U[l] = unionOf(commits_, both);
            hc_.VU[l] = std::make_shared<TimbreView>(hc_.U[l]);
            auto get = [this](uint32_t k) { return pullAt(k); };
            hc_.su[l] = resolvePoint(base, *hc_.VU[l], amp, get, (uint32_t)pulls_.size());
            hc_.s[l].clear();
            for (const auto& V : hc_.V) hc_.s[l].push_back(resolvePoint(base, *V, amp, get, (uint32_t)pulls_.size()));
        }
        auto onTop = [&](const MoveState& st, const TimbreView& V) {   // the held pull on top of the base's movement
            MoveDense D((int)V.oct.size());
            for (const Wob& w : st.w) { const int b = V.find(w.id); if (b >= 0) { D.d[b] = w; D.on[b] = 1; } }
            if (havePending_) {
                const bool matched = usesTones(pending_, amp);
                std::vector<int> fresh;
                applyPull(D, pending_, 1, V, amp, matched ? &matchOn(0, pending_, V, fresh, 0) : nullptr);
            }
            return finishDense(D, V, amp, target.together);
        };
        auto L = std::make_unique<MoveLineData>();
        L->n = 2; L->nsegs = 1; L->nt = count();
        const std::vector<MoveState> su{hc_.su[l], onTop(hc_.su[l], *hc_.VU[l])};
        L->base = planRow(su, su, nullptr);
        for (int ti = 0; ti < count(); ti++) {
            const std::vector<MoveState> st{hc_.s[l][ti], onTop(hc_.s[l][ti], *hc_.V[ti])};
            L->segs.push_back(planRow(st, su, hc_.V[ti].get())[0]);
        }
        return L;
    }
    // a sound pull's preview (10a): the movement lines on the two ends of the sound's way (the base, the target)
    std::unique_ptr<MoveLineData> soundPreviewMoves(bool amp) const {
        return makeMoveLineOf(amp ? amps_ : moves_, std::vector<Timbre>{baseT_, target_}, amp);
    }
    // every tone of the timbres, and every tone the points' pulls picked (where no timbre has it: as the pull saw it),
    // so that on it each pull finds all its own tones
    Timbre unionOf(const std::vector<Timbre>& ts, const std::vector<MovePoint>& pts) const {
        Timbre U;
        std::unordered_set<uint32_t> have;
        auto add = [&](const Block& b) { if (have.insert(b.id).second) U.blocks.push_back(b); };
        for (const Timbre& T : ts) for (const Block& b : T.blocks) add(b);
        for (const MovePoint& P : pts) for (const auto& r : P.refs) if (const Pull* p = pullAt(r.first)) for (const PullTone& t : p->t) {
            Block x; x.id = t.id; x.layer = t.noise ? NOISE : HARM; x.ratio = std::exp2((double)t.oct); x.db = t.db;
            add(x);
        }
        return U;
    }
    // each point's movement on a view (CPU: a point that holds the one before it and more pulls after them, as a commit
    // at the end of the line does, starts from that point's movement and plays only the new pulls on top)
    std::vector<MoveState> statesOn(const std::vector<MovePoint>& pts, const TimbreView& V, bool amp) const {
        std::vector<MoveState> st(pts.size());
        MoveDense D;
        const uint32_t pend = (uint32_t)pulls_.size();
        for (size_t j = 0; j < pts.size(); j++) {
            const MovePoint& P = pts[j];
            const MovePoint* Q = j ? &pts[j - 1] : nullptr;
            const bool grows = Q && P.refs.size() >= Q->refs.size() && std::equal(Q->refs.begin(), Q->refs.end(), P.refs.begin());
            if (!grows) D = densePoint(P, V, amp, [this](uint32_t k) { return pullAt(k); }, pend);
            std::vector<int> fresh;
            for (size_t r = grows ? Q->refs.size() : P.refs.size(); r < P.refs.size(); r++) {
                const Pull* p = pullAt(P.refs[r].first);
                if (!p) continue;
                const bool matched = usesTones(*p, amp);
                applyPull(D, *p, P.refs[r].second, V, amp, matched ? &matchOn(P.refs[r].first, *p, V, fresh, pend) : nullptr);
            }
            st[j] = finishDense(D, V, amp, P.together);
        }
        return st;
    }
    // a row of plans, one per gap of the line (one point: a plan from it to itself). V: the states are on a timbre, and
    // only its tones whose movement differs from the base's (su, every pull on its own tones) go in (a tone still there
    // but moving in the base: a still entry)
    static std::vector<MovePlan> planRow(const std::vector<MoveState>& st, const std::vector<MoveState>& su, const TimbreView* V, bool ring = false) {   // (ring, 25a: and from the last back to the first)
        std::vector<MovePlan> row;
        const int n = (int)st.size();
        for (int i = 0; i == 0 || i + 1 < n || (ring && i < n); i++) {
            const int j = i, k = i + 1 < n ? i + 1 : 0;
            if (!V) { row.push_back(buildMovePlan(st[j], st[k])); continue; }
            auto same = [](const Wob* a, const Wob* b) {
                if (!a || !b) return !a && !b;
                return a->cents == b->cents && a->db == b->db && a->turn == b->turn && a->seed == b->seed && a->swell == b->swell &&
                       a->db2 == b->db2 && a->seed2 == b->seed2 && a->swell2 == b->swell2;
            };
            MoveState A, B;
            A.together = st[j].together; B.together = st[k].together;
            const std::vector<Wob>* L4[4] = {&st[j].w, &st[k].w, &su[j].w, &su[k].w};
            size_t at[4] = {0, 0, 0, 0};
            for (;;) {   // (the four lists, sorted by id, walked together)
                uint32_t id = 0xffffffffu;
                for (int q = 0; q < 4; q++) if (at[q] < L4[q]->size()) id = std::min(id, (*L4[q])[at[q]].id);
                if (id == 0xffffffffu) break;
                const Wob* w4[4];
                for (int q = 0; q < 4; q++) {
                    w4[q] = at[q] < L4[q]->size() && (*L4[q])[at[q]].id == id ? &(*L4[q])[at[q]] : nullptr;
                    if (w4[q]) at[q]++;
                }
                if (same(w4[0], w4[2]) && same(w4[1], w4[3])) continue;
                if (V->find(id) < 0) continue;
                Wob z; z.id = id;
                A.w.push_back(w4[0] ? *w4[0] : z); B.w.push_back(w4[1] ? *w4[1] : z);
            }
            row.push_back(buildMovePlan(A, B));
        }
        return row;
    }
    static uint64_t hashTimbre(const Timbre& T) {
        uint64_t h = 1469598103934665603ull;
        auto mix = [&](const void* p, size_t n) { const unsigned char* c = (const unsigned char*)p; for (size_t i = 0; i < n; i++) h = (h ^ c[i]) * 1099511628211ull; };
        for (const Block& b : T.blocks) { mix(&b.id, 4); mix(&b.ratio, 8); mix(&b.db, 8); mix(&b.layer, 1); }
        return h;
    }
    static uint64_t hashPoints(const std::vector<MovePoint>& pts) {
        uint64_t h = 1469598103934665603ull;
        auto mix = [&](const void* p, size_t n) { const unsigned char* c = (const unsigned char*)p; for (size_t i = 0; i < n; i++) h = (h ^ c[i]) * 1099511628211ull; };
        for (const MovePoint& P : pts) {
            const size_t n = P.refs.size(); mix(&n, sizeof n); mix(&P.together, 8);
            for (const auto& r : P.refs) { mix(&r.first, 4); mix(&r.second, 4); }
        }
        return h;
    }

    // 25b: which harmonics play at the two TIMBRE points round p (Plan::harm), and how far p is from the first to the second: as
    // the engine finds its way there (synth.h segOf)
    double harmonicsRound(double p, bool (&there)[2][SH_N]) const {
        const int n = count(), i = std::max(0, std::min(n - 2, (int)std::floor(p)));
        const Plan pl = n == 1 ? buildPlan(commits_[0], commits_[0], ROAD, fadeLen_, 1) : buildPlan(commits_[i], commits_[i + 1], ROAD, fadeLen_, (uint32_t)i + 1);
        for (int s = 0; s < 2; s++) std::copy(pl.harm[s], pl.harm[s] + SH_N, there[s]);
        return n == 1 ? 0 : std::max(0.0, std::min(1.0, p - i));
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
    // the point at a place on a movement line (10a): between two points, both sides' pulls at their shares
    static MovePoint pointOn(const std::vector<MovePoint>& L, double p) {
        const int n = (int)L.size();
        p = std::max(0.0, std::min(p, (double)n - 1));
        int i = (int)std::floor(p);
        if (i >= n - 1) return L[n - 1];
        const double f = p - i;
        if (f < 1e-9) return L[i];
        return mixPoints(L[i], L[i + 1], f);
    }
    MovePoint pointM(double p) const { return pointOn(moves_, p); }
    MovePoint pointA(double p) const { return pointOn(amps_, p); }
    // the movement there, played on the timbre at the TIMBRE cursor
    MoveState atM(double p) const { return res(pointM(p), at(cursorT_), false); }
    MoveState atA(double p) const { return res(pointA(p), at(cursorT_), true); }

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
            else takeBases();
            holding_ = true;
            holdN_++;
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
        const int q = (int)std::lround(strength * 200);   // (10a: the strength is in the pull, in 0.5 % steps)
        const int k = kOf(circle, arc, std::round(along * KMAP_N) / KMAP_N);   // (on the circle's K map: 1 % steps)
        if (havePlan_ && circle == pc_ && arc == pa_ && k == pk_ && q == pq_) return false;
        pc_ = circle; pa_ = arc; pk_ = k; pq_ = q;
        // the wheel's movement arcs (10a: as pulls over the whole spectrum): + the first k tones' rolled wobbles, AMP
        // their drifts at full depth (both faded by the strength), CALM every moving tone
        const double tt = t_;
        Pull p;
        if (arc == ADD) {
            p.kind = PULL_PITCH; p.s = 0;   // (a tone already moving keeps its turn)
            for (int i = 0; i < k && i < (int)madd_.size(); i++) {
                const Wob& a = madd_[i];
                p.t.push_back(toneOf(a.id, a.cents * tt, a.db * tt, a.turn, a.swell, a.seed));
            }
        } else if (arc == ARC2) {
            p.kind = PULL_AMP;
            for (int i = 0; i < k && i < (int)mdrift_.size(); i++) { const Wob& d = mdrift_[i]; p.t.push_back(toneOf(d.id, DRIFT_TOP * tt, 0, 0.2, d.swell, d.seed)); }
        } else { p.kind = PULL_CALM; p.s = (float)tt; }
        setPending(arc, std::move(p), tt);
        t_ = tt >= COMMIT_MIN ? 1.0 : 0.0;
        havePlan_ = true;
        return true;
    }
    // a SWEEP pull (08b): arc ADD / ARC2 (blend) / PRUNE, the band f0 .. f1 (0 .. 1), the strength; true when the
    // preview's plan changed. The first one of a hold deals the candidates.
    bool sweep(int arc, double f0, double f1, double strength, double along = -1) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {
            if (dealtT_ != cursorT_ || dealtM_ != cursorM_ || dealtA_ != cursorA_) deal();
            else takeBases();
            holding_ = true;
            holdN_++;
            dealSweep(arc, along);
        } else if (arc != sweepArc_) dealSweep(arc, along);
        const double o0 = std::min(f0, f1) * SWEEP_TOP, o1 = std::max(f0, f1) * SWEEP_TOP;
        auto inBand = [&](const Block& b) { const double o = std::log2(std::max(1.0, (double)b.ratio)); return o >= o0 && o <= o1; };
        Timbre t = baseT_;
        int k = 0;
        uint64_t key = 1469598103934665603ull;   // (what the band picks: the plan is built again only when it changes)
        auto mix = [&](uint64_t v) { key = (key ^ v) * 1099511628211ull; };
        // 15c (the redesign's tool lines, user 12-15): ADD and PRUNE take an amount by the press place (sweepAmt_,
        // 0 .. 1; -1 the wheels': all): how many of the band's candidates come in / go, in the deal's order
        auto most = [&](int n) { return sweepAmt_ < 0 || n == 0 ? n : std::max(1, (int)std::lround(thickShare(sweepAmt_) * n)); };
        if (arc == ADD) {
            int inN = 0;
            for (const Block& b : sweepAdd_) if (inBand(b)) inN++;
            const int lim = most(inN);
            for (const Block& b : sweepAdd_) if (k < lim && inBand(b)) { t.blocks.push_back(b); k++; mix(b.id); }
            t.s = sweepS_;
            t_ = strength * strength;   // (as the wheel: squared, the new tones fade in)
        } else if (arc == PRUNE) {
            std::vector<uint32_t> in;
            for (uint32_t id : sweepPrune_) if (const Block* b = baseT_.find(id)) if (inBand(*b)) in.push_back(id);
            in.resize((size_t)most((int)in.size()));
            k = (int)in.size();   // 09a (user 12-08: "at 99 % still undimmed, at 100 % it disappears"): every tone of the
            for (int i = 0; i < k; i++) {   // band fades out together, further out = quieter (all the way: gone)
                const uint32_t id = in[i]; mix(id);
                t.blocks.erase(std::remove_if(t.blocks.begin(), t.blocks.end(), [&](const Block& b) { return b.id == id; }), t.blocks.end());
            }
            t_ = k > 0 ? strength : 0.0;
        } else if (arc == REBLEND) {   // 25b: a share of the band's tones go, as many new ones come (of the same kind where the band has them)
            std::vector<const Block*> out;
            for (uint32_t id : sweepPrune_) if (const Block* b = baseT_.find(id)) if (inBand(*b)) out.push_back(b);
            out.resize((size_t)most((int)out.size()));
            std::vector<const Block*> in;
            for (const Block& b : sweepAdd_) if (inBand(b)) in.push_back(&b);
            sweepOut_.clear(); sweepIn_.clear();
            std::unordered_set<uint32_t> gone;
            for (const Block* o : out) {
                size_t best = in.size(); int bw = 9;   // (same kind on a new place, same kind, any)
                for (size_t i = 0; i < in.size() && bw; i++) {
                    if (!in[i]) continue;
                    const int w = (in[i]->layer != o->layer ? 2 : 0) + (sweepOld_.count({(int)in[i]->layer, in[i]->slot}) ? 1 : 0);
                    if (w < bw) { bw = w; best = i; }
                }
                if (best == in.size()) break;   // (no new tone left here: the rest stay)
                sweepIn_.push_back(*in[best]); in[best] = nullptr;
                sweepOut_.push_back(o->id); gone.insert(o->id);
                k++; mix(o->id); mix(sweepIn_.back().id);
            }
            t.blocks.erase(std::remove_if(t.blocks.begin(), t.blocks.end(), [&](const Block& b) { return gone.count(b.id) > 0; }), t.blocks.end());
            t.blocks.insert(t.blocks.end(), sweepIn_.begin(), sweepIn_.end());
            if (k) t.s = sweepS_;
            t_ = strength * strength;   // (as BLEND)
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
        plan_ = buildPlan(baseT_, target_, arc == ARC2 || arc == REBLEND ? ROAD : LINEAR, fadeLen_, 0x5EED);
        havePlan_ = true;
        return true;
    }
    // a MOVEMENT sweep (09a, user 12-08, mockups I and v24): the press on WOBBLE or AMP set the speed (WOBBLE: the
    // turn, seconds; AMP: bars per rise and fall, free); the band f0 .. f1 (0 low .. 1 high, as SOUND's) says which
    // tones, the strength how far they move. WOBBLE: each picked tone's rolled wobble (the deal's) on top, its turn
    // toward the speed; AMP: a drift at the speed (a tone already drifting at another rate takes it as its second one,
    // agreed: rhythms that vary and stack); CALM: the picked tones toward still on both lines. The plan goes all the
    // way to the target (the strength is in the target), so the preview and the commit are what is heard.
    // along: CALM's amount, few 0 .. 1 all (RETURN / LESS's share, takeShare), in this press's own random order; < 0: all
    bool msweep(int arc, double f0, double f1, double speed, double strength, double along = -1) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {
            if (dealtT_ != cursorT_ || dealtM_ != cursorM_ || dealtA_ != cursorA_) deal();
            else takeBases();
            holding_ = true;
            holdN_++;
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
            if (arc == REBLEND || arc == REBLEND_AMP) { const Wob* w = (arc == REBLEND ? baseM_ : baseA_).find(b.id); if (!w || !w->moving()) continue; }
            in.push_back(b.id);
        }
        bool part = false;   // CALM on a share of the place's moving tones
        if (arc >= PRUNE && along >= 0 && !in.empty()) {
            const size_t few = (size_t)std::max(1, (int)std::lround(takeShare(along) * in.size()));
            if (few < in.size()) {
                part = true;
                std::stable_sort(in.begin(), in.end(), [&](uint32_t a, uint32_t b) { return hash01(a, mseed_) < hash01(b, mseed_); });
                in.resize(few);
            }
        }
        for (uint32_t id : in) mix(id);
        mix(part ? 1 : 0);
        const int q = (int)std::lround(strength * 200);   // (0.5 % steps)
        mix((uint64_t)q); mix((uint64_t)std::lround(speed * 1e4)); mix((uint64_t)arc);
        const int k = q > 0 ? (int)in.size() : 0;
        const int qk = (int)(key & 0x3fffffff);
        if (havePlan_ && pc_ == MOVE && pa_ == arc && pk_ == k && pq_ == qk) return false;
        pc_ = MOVE; pa_ = arc; pk_ = k; pq_ = qk;
        const double s = strength;
        Pull p;
        p.o0 = (float)o0; p.o1 = (float)o1;
        if (arc == ADD) {   // PITCH MOD: each tone's rolled wobble (the deal's), squared as the wheel (a small pull is a touch)
            p.kind = PULL_PITCH; p.s = (float)s;   // (a tone already moving goes toward the speed, as far as the strength)
            const double turn = std::max(TURN_LO, std::min(TURN_HI, speed));
            for (uint32_t id : in) {
                const Wob* r = nullptr;
                for (const Wob& x : madd_) if (x.id == id) { r = &x; break; }
                if (r) p.t.push_back(toneOf(id, r->cents * s * s, r->db * s * s, turn, r->swell, r->seed));
            }
        } else if (arc == ARC2) {   // AMP: a drift at the speed, each tone its own place on the curve
            p.kind = PULL_AMP;
            const double sw = std::max(SWELL_MIN, std::min(SWELL_MAX, speed));
            for (uint32_t id : in) p.t.push_back(toneOf(id, s * DRIFT_TOP, 0, 0.2, sw, (uint32_t)(hash01(id, mseed_) * 4294967295.0) | 1u));
        } else if (arc == REBLEND || arc == REBLEND_AMP) {   // 25b: the picked moving tones toward values rolled anew: about as deep, at another speed
            const bool amp = arc == REBLEND_AMP;
            p.kind = amp ? PULL_RE_AMP : PULL_RE; p.s = (float)s;
            auto roll = [&](uint32_t id, uint32_t n) { return hash01(id * 8 + n, mseed_ ^ 0x26A0u); };
            auto deep = [&](double x, uint32_t id, uint32_t n, double ceil) { return std::min(ceil, x * std::pow(RE_MOVE, 2 * roll(id, n) - 1)); };
            for (uint32_t id : in) {
                const Wob& w = *(amp ? baseA_ : baseM_).find(id);
                if (!amp) {
                    p.t.push_back(toneOf(id, deep(w.cents, id, 0, PITCH_CEIL), deep(w.db, id, 1, AMP_CEIL), farFrom(w.turn, TURN_LO, TURN_HI, roll(id, 2)), w.swell, w.seed));
                    continue;
                }
                const bool one = w.db > 1e-6, two = w.db2 > 1e-6;
                const double sw = farFrom(one ? w.swell : w.swell2, SWELL_MIN, SWELL_MAX, roll(id, 2));
                p.t.push_back(toneOf(id, deep(one ? w.db : w.db2, id, 0, DRIFT_CEIL), deep(two ? w.db2 : w.db, id, 1, DRIFT_CEIL), 0.2, sw,
                                     (uint32_t)(roll(id, 3) * 4294967295.0) | 1u));
            }
        } else {   // CALM: the place's moving tones toward still (all: none listed, so it holds on every TIMBRE point)
            p.kind = PULL_CALM; p.s = (float)s;
            if (part) for (uint32_t id : in) p.t.push_back(toneOf(id, 0, 0, 0.2, 1, 1));
        }
        setPending(arc, std::move(p), s);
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
        if (sweepArc_ == REBLEND) return &sweepIn_;   // (25b: the ones that come in)
        return nullptr;
    }
    // 25b: the sound's tones a held RE-BLEND takes out
    const std::vector<uint32_t>* sweepLeaving() const { return holding_ && pc_ == SOUND && sweepArc_ == REBLEND ? &sweepOut_ : nullptr; }
    int pullCircle() const { return pc_; }
    const Timbre& previewTarget() const { return target_; }   // (the tests: what a sound pull goes toward)
    const Plan& previewPlan() const { return plan_; }
    // what a movement pull previews (08a): + the movement, AMP the drift, CALM both
    bool previewsMove() const { return pc_ == MOVE && onMove(pa_); }
    bool previewsAmp() const { return pc_ == MOVE && onAmp(pa_); }
    static bool onMove(int arc) { return arc != ARC2 && arc != REBLEND_AMP; }   // the lines a movement pull goes on (CALM: both)
    static bool onAmp(int arc) { return arc != ADD && arc != REBLEND; }
    double strength() const { return t_; }
    int pullK() const { return havePlan_ ? pk_ : 0; }
    bool holding() const { return holding_; }

    // release: commit what is heard (true when a commit was made)
    bool release() {
        const bool wasHolding = holding_;
        holding_ = false;
        const bool commit = wasHolding && havePlan_ && t_ >= COMMIT_MIN &&
                            pk_ > 0;
        havePlan_ = false;
        const bool pend = havePending_;
        havePending_ = false;
        if (!commit || (pc_ == MOVE && !pend)) return false;
        if (pc_ == SOUND) { commits_.push_back(materialise(plan_, t_, baseT_, target_)); cursorT_ = count() - 1; lastLine_ = TIMBRE; }
        else {   // (10a: the pull joins the pool; the new points hold it)
            pulls_.push_back(pending_);
            if (onMove(pa_)) { moves_.push_back(mtargetP_); cursorM_ = mcount() - 1; }
            if (onAmp(pa_)) { amps_.push_back(atargetP_); cursorA_ = acount() - 1; }
            lastLine_ = !onAmp(pa_) ? MOTION : !onMove(pa_) ? AMPL : HIST_CALM;
        }
        hist_.push_back(lastLine_);
        before_.reset();
        deal();
        return true;
    }
    int lastLine() const { return lastLine_; }   // the line the last commit or undo changed (HIST_CALM: movement and AMP)
    void cancel() { holding_ = false; havePlan_ = false; havePending_ = false; }

    // undo: the last commit, on whichever line it went (an undo straight after a reroll brings the old lines back)
    bool undo() {
        if (!hist_.empty() && (hist_.back() == HIST_CLEAR || hist_.back() == HIST_PARAM)) {   // a lane's clear, a hand's move: the wrapper puts it back
            hist_.pop_back();
            lastLine_ = CLEARED;
            return true;
        }
        if (before_) {
            commits_.swap(before_->commits); moves_.swap(before_->moves); amps_.swap(before_->amps); hist_.swap(before_->hist);
            for (int l = 0; l < NSHAPE; l++) { shapes_[l].swap(before_->shapes[l]); cursorS_[l] = std::min(before_->cS[l], (double)scount(l) - 1); }
            cursorT_ = std::min(before_->cT, (double)count() - 1); cursorM_ = std::min(before_->cM, (double)mcount() - 1);
            cursorA_ = std::min(before_->cA, (double)acount() - 1);
            before_.reset();
            lastLine_ = -1;
            deal();
            return true;
        }
        if (hist_.empty()) return false;
        if (hist_.back() == HIST_DEL) {   // 15e: a deleted point back in its place, its cursor as it was
            hist_.pop_back();
            if (dels_.empty()) { lastLine_ = -1; return true; }
            const Deleted d = dels_.back(); dels_.pop_back();
            if (d.line == TIMBRE) { commits_.insert(commits_.begin() + std::min(d.k, count()), d.t); cursorT_ = std::min(d.cur, (double)count() - 1); }
            else if (d.line == MOTION) { moves_.insert(moves_.begin() + std::min(d.k, mcount()), d.m); cursorM_ = std::min(d.cur, (double)mcount() - 1); }
            else if (d.line == AMPL) { amps_.insert(amps_.begin() + std::min(d.k, acount()), d.m); cursorA_ = std::min(d.cur, (double)acount() - 1); }
            else { const int s = d.line - 3; shapes_[s].insert(shapes_[s].begin() + std::min(d.k, scount(s)), d.s); cursorS_[s] = std::min(d.cur, (double)scount(s) - 1); }
            lastLine_ = d.line < 3 ? d.line : HIST_SHAPE + d.line - 3;
            deal();
            return true;
        }
        if (hist_.back() == HIST_GROUP_END) {   // 15d: a batch (RANDOM xN): every commit back to its start, as one Undo
            hist_.pop_back();
            while (!hist_.empty() && hist_.back() != HIST_GROUP) undoOne();
            if (!hist_.empty()) hist_.pop_back();
            lastLine_ = -1;
            deal();
            return true;
        }
        undoOne();
        deal();
        return true;
    }
    // one commit taken back (the last in the undo order)
    void undoOne() {
        const int line = hist_.back();
        hist_.pop_back();
        if (line == TIMBRE && count() > 1) { commits_.pop_back(); cursorT_ = std::min(cursorT_, (double)count() - 1); }
        if ((line == MOTION || line == HIST_CALM) && mcount() > 1) { moves_.pop_back(); cursorM_ = std::min(cursorM_, (double)mcount() - 1); }
        if ((line == AMPL || line == HIST_CALM) && acount() > 1) { amps_.pop_back(); cursorA_ = std::min(cursorA_, (double)acount() - 1); }
        if (line >= HIST_SHAPE && line < HIST_SHAPE + NSHAPE) {
            const int l = line - HIST_SHAPE;
            if (scount(l) > 1) { shapes_[l].pop_back(); cursorS_[l] = std::min(cursorS_[l], (double)scount(l) - 1); }
        }
        lastLine_ = line;
    }
    // 15d: a batch of commits (RANDOM xN): opened before the first, closed after the last (nothing kept: no marks)
    void beginGroup() { hist_.push_back(HIST_GROUP); }
    void endGroup() {
        if (!hist_.empty() && hist_.back() == HIST_GROUP) { hist_.pop_back(); return; }
        int n = 0;
        for (size_t i = hist_.size(); i-- > 0 && hist_[i] != HIST_GROUP;) n++;
        if (n <= 1) { for (size_t i = hist_.size(); i-- > 0;) if (hist_[i] == HIST_GROUP) { hist_.erase(hist_.begin() + (long)i); break; } return; }   // (one commit: an ordinary one)
        hist_.push_back(HIST_GROUP_END);
    }
    bool canUndo() const { return !hist_.empty() || (bool)before_; }
    // what an undo would take away: TIMBRE / MOTION / AMPL / HIST_CALM / HIST_CLEAR / HIST_PARAM, -1 nothing, UNDO_RESET a reroll
    int undoWhat() const { return before_ && hist_.empty() ? UNDO_RESET : (hist_.empty() ? -1 : hist_.back()); }   // (25a: what came after a Reset goes first)   // (15d: HIST_GROUP_END a batch)

    // a lane's road or steps cleared by a double-click (build 05a, user 12-05: Undo brings them back; the wrapper keeps
    // what was cleared, this keeps its place in the undo order)
    void markClear() { hist_.push_back(HIST_CLEAR); }
    // 25a: a hand's move began (hand.h keeps it), or is gone again
    void markHand() { hist_.push_back(HIST_PARAM); }
    bool handNewest() const { return !hist_.empty() && hist_.back() == HIST_PARAM; }
    void unmarkHand() { if (handNewest()) hist_.pop_back(); }
    // 15e (mockup v6): point k of lane l deleted (0 TIMBRE, 1 MOTION, 2 AMPL, 3 .. 5 the SHAPE lines); a lane's last
    // point stays. Its Drag cursor keeps its point (one lower past k). Undo puts it back in its place
    bool deletePoint(int l, int k) {
        Deleted d; d.line = l; d.k = k;
        if (l == TIMBRE) { if (count() < 2 || k < 0 || k >= count()) return false; d.t = commits_[k]; d.cur = cursorT_; commits_.erase(commits_.begin() + k); cursorT_ = shiftCur(cursorT_, k, count()); }
        else if (l == MOTION) { if (mcount() < 2 || k < 0 || k >= mcount()) return false; d.m = moves_[k]; d.cur = cursorM_; moves_.erase(moves_.begin() + k); cursorM_ = shiftCur(cursorM_, k, mcount()); }
        else if (l == AMPL) { if (acount() < 2 || k < 0 || k >= acount()) return false; d.m = amps_[k]; d.cur = cursorA_; amps_.erase(amps_.begin() + k); cursorA_ = shiftCur(cursorA_, k, acount()); }
        else if (l >= 3 && l < 3 + NSHAPE) {
            const int s = l - 3;
            if (scount(s) < 2 || k < 0 || k >= scount(s)) return false;
            d.s = shapes_[s][k]; d.cur = cursorS_[s]; shapes_[s].erase(shapes_[s].begin() + k); cursorS_[s] = shiftCur(cursorS_[s], k, scount(s));
        } else return false;
        dels_.push_back(d);
        hist_.push_back(HIST_DEL);
        lastLine_ = l < 3 ? l : HIST_SHAPE + l - 3;
        before_.reset();
        deal();
        return true;
    }
    int lastDeletedLane() const { return dels_.empty() ? -1 : dels_.back().line; }
    // the Reset button (Reroll until 05a; user, 12-03 and 12-05): a new seed, no commit. Both lines start over from it;
    // an Undo straight after brings the lines from before back (the wrapper also puts the parameters back)
    void reroll() {
        cancel();
        before_.reset(new Before{commits_, moves_, amps_, hist_, cursorT_, cursorM_, cursorA_, {}, {0, 0, 0}});
        for (int l = 0; l < NSHAPE; l++) { before_->shapes[l] = shapes_[l]; before_->cS[l] = cursorS_[l]; shapes_[l].assign(1, ShapeTable()); cursorS_[l] = 0; }
        sHold_ = false;
        commits_.assign(1, rollTimbre(r_, ids_, r_.irange(START_LO, START_HI)));
        moves_.assign(1, MovePoint());
        amps_.assign(1, MovePoint());
        hist_.clear();
        cursorT_ = cursorM_ = cursorA_ = 0;
        lastLine_ = -1;
        deal();
    }
    // 15c (the redesign's re-roll / cancel strip, user 12-15): while a pull is held, its random picks rolled again (a
    // new deal for the held tool; the bases and the hold stay). The caller sends the gesture again to hear it
    bool rerollHold() {
        if (sHold_) { sdeal_.deal(r_); return true; }
        if (!holding_) return false;
        if (pc_ == SOUND || sweepArc_ >= 0) dealSweep(sweepArc_, sweepAlong_);
        if (pc_ == MOVE) { dealMove(); mseed_ = (uint32_t)(r_.next() >> 32) | 1u; }
        havePlan_ = false;
        return true;
    }
    // one circle dealt again (its re-deal button); the other keeps its deal
    void redeal(int circle) {
        cancel();
        takeBases();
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
    void dealSweep(int arc, double along = -1) {
        sweepArc_ = arc;
        sweepAmt_ = arc == ARC2 ? -1 : along;   // (15c: ADD / PRUNE's amount; BLEND's along is its complexity)
        sweepAlong_ = along;
        sweepAdd_.clear(); sweepPrune_.clear(); sweepIn_.clear(); sweepOut_.clear(); sweepOld_.clear();
        Rng rr(r_.next());
        if (arc == ADD || arc == REBLEND) {
            const int pool = arc == ADD ? SWEEP_POOL : std::max(SWEEP_POOL, 3 * baseT_.count());   // (25b: enough of each kind)
            Timbre t = baseT_;
            Roller ro(t, rr, ids_, false);
            for (int tries = 0; tries < ADD_TRIES_MAX && (int)(t.blocks.size() - baseT_.blocks.size()) < pool; tries++) ro.roll();
            sweepAdd_.assign(t.blocks.begin() + baseT_.blocks.size(), t.blocks.end());
            sweepS_ = t.s;
        }
        if (arc == REBLEND) {   // (in a full sound the harmonics' places are taken: more rolled apart from it, for the places that come free)
            Timbre t; t.blocks.push_back(fundamental()); t.s = sweepS_;
            Roller ro(t, rr, ids_, false);
            for (int k = 0; k < 2 * baseT_.count(); k++) ro.roll();
            for (size_t i = 1; i < t.blocks.size(); i++) sweepAdd_.push_back(t.blocks[i]);
        }
        if (arc == REBLEND) for (const Block& b : baseT_.blocks) sweepOld_.insert({(int)b.layer, b.slot});
        if (arc == PRUNE || arc == REBLEND) {
            for (size_t i = 1; i < baseT_.blocks.size(); i++) sweepPrune_.push_back(baseT_.blocks[i].id);
            for (size_t i = sweepPrune_.size(); i > 1; i--) std::swap(sweepPrune_[i - 1], sweepPrune_[(size_t)rr.irange(0, (int)i - 1)]);
        } else if (arc == ARC2 && along >= 0) blend_ = rollTimbre(rr, ids_, blendRolls(along));   // (11b: the press's place, its complexity)
    }
    int sweepPoolSize() const { return sweepArc_ == ADD ? (int)sweepAdd_.size() : sweepArc_ == PRUNE ? (int)sweepPrune_.size() : (int)blend_.blocks.size() - 1; }

    // ---- the deal (after every commit and undo, and when a hold starts somewhere new)
    void deal() {
        takeBases();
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
    int movingAt(double pT, double pM, double pA = -1) const {
        const Timbre t = at(pT); const MoveState m = res(pointM(pM), t, false);
        const MoveState a = pA >= 0 ? res(pointA(pA), t, true) : MoveState();
        int n = 0;
        for (const Block& b : t.blocks) {
            const Wob* w = m.find(b.id); const Wob* d = a.find(b.id);
            if ((w && w->moving()) || (d && d->moving())) n++;
        }
        return n;
    }
    // 25a (the SPECTRUM): the tones that move at these places: VIBRATO's and AMP's (either: moving, by id)
    std::vector<uint32_t> movingIds(const Timbre& t, double pM, double pA, bool m, bool a) const {
        std::vector<uint32_t> v;
        const MoveState sm = m ? res(pointM(pM), t, false) : MoveState(), sa = a ? res(pointA(pA), t, true) : MoveState();
        for (const Block& b : t.blocks) {
            const Wob* w = sm.find(b.id); const Wob* d = sa.find(b.id);
            if ((w && w->moving()) || (d && d->moving())) v.push_back(b.id);
        }
        return v;
    }
    const Timbre& base() const { return baseT_; }
    const std::vector<Block>& addDeal() const { return add_; }

    // ---- saving (state.h)
    const std::vector<Timbre>& timbres() const { return commits_; }
    const std::vector<MovePoint>& moves() const { return moves_; }
    const std::vector<MovePoint>& amps() const { return amps_; }
    const std::vector<Pull>& pulls() const { return pulls_; }
    const std::vector<int>& history() const { return hist_; }
    uint32_t idsNext() const { return ids_.next; }
    void restore(std::vector<Timbre> t, std::vector<Pull> pl, std::vector<MovePoint> m, std::vector<MovePoint> a, std::vector<int> h,
                 uint32_t next, double cT, double cM, double cA = 0) {
        if (t.empty() || m.empty()) return;
        cancel();
        if (a.empty()) a.assign(1, MovePoint());   // (a set saved before 08a: the AMP line starts still)
        for (std::vector<MovePoint>* L : {&m, &a}) for (MovePoint& P : *L) {   // (refs to no pull are dropped; in pull order)
            P.refs.erase(std::remove_if(P.refs.begin(), P.refs.end(), [&](const std::pair<uint32_t, float>& r) { return r.first >= pl.size(); }), P.refs.end());
            std::sort(P.refs.begin(), P.refs.end());
        }
        rowsM_.clear(); rowsA_.clear(); views_.clear(); hc_ = HoldCache();   // (pull numbers change: nothing made before holds)
        commits_ = std::move(t); pulls_ = std::move(pl); moves_ = std::move(m); amps_ = std::move(a); hist_ = std::move(h);
        ids_.next = std::max(ids_.next, next);
        for (const Timbre& x : commits_) for (const Block& b : x.blocks) ids_.next = std::max(ids_.next, b.id + 1);
        before_.reset();
        lastLine_ = -1;
        cursorT_ = std::max(0.0, std::min(cT, (double)count() - 1));
        cursorM_ = std::max(0.0, std::min(cM, (double)mcount() - 1));
        cursorA_ = std::max(0.0, std::min(cA, (double)acount() - 1));
        deal();
    }
    // a set saved before 10a (each point held each tone's summed movement): each tone's movement on a point becomes a
    // pull of its own, one octave wide around the tone (the same movement on several points: one pull). A tone no
    // timbre holds is dropped (it never sounded).
    static void fromTones(const std::vector<Timbre>& ts, const std::vector<MoveState>& ms, const std::vector<MoveState>& as,
                          std::vector<Pull>& pl, std::vector<MovePoint>& mp, std::vector<MovePoint>& ap) {
        std::map<uint32_t, const Block*> where;
        for (const Timbre& T : ts) for (const Block& b : T.blocks) where.emplace(b.id, &b);
        std::map<std::vector<double>, uint32_t> seen;
        auto pullOf = [&](uint8_t kind, const Block& b, double x, double y, double turn, double swell, uint32_t seed) -> uint32_t {
            const std::vector<double> key = {(double)kind, (double)b.id, x, y, turn, swell, (double)seed};
            auto it = seen.find(key);
            if (it != seen.end()) return it->second;
            Pull p;
            p.kind = kind; p.s = 1;
            const double o = octOf(b);
            p.o0 = (float)std::max(0.0, o - 0.5); p.o1 = (float)(o + 0.5);
            PullTone t;
            t.id = b.id; t.oct = (float)o; t.db = (float)b.db; t.noise = b.layer == NOISE;
            t.a = (float)x; t.b = (float)y; t.turn = (float)turn; t.swell = (float)swell; t.seed = seed;
            p.t.push_back(t);
            pl.push_back(p);
            return seen[key] = (uint32_t)(pl.size() - 1);
        };
        mp.clear(); ap.clear();
        for (const MoveState& m : ms) {
            MovePoint P; P.together = m.together;
            for (const Wob& w : m.w) {
                auto it = where.find(w.id);
                if (it == where.end() || !w.moving()) continue;
                P.refs.push_back({pullOf(PULL_PITCH, *it->second, w.cents, w.db, w.turn, w.swell, w.seed), 1.f});
            }
            std::sort(P.refs.begin(), P.refs.end());
            mp.push_back(P);
        }
        for (const MoveState& m : as) {
            MovePoint P;
            for (const Wob& w : m.w) {
                auto it = where.find(w.id);
                if (it == where.end()) continue;
                if (w.db > 1e-6) P.refs.push_back({pullOf(PULL_AMP, *it->second, w.db, 0, 0.2, w.swell, w.seed), 1.f});
                if (w.db2 > 1e-6) P.refs.push_back({pullOf(PULL_AMP, *it->second, w.db2, 0, 0.2, w.swell2, w.seed2), 1.f});
            }
            std::sort(P.refs.begin(), P.refs.end());
            ap.push_back(P);
        }
    }

private:
    struct Deleted { int line = 0, k = 0; Timbre t; MovePoint m; ShapeTable s; double cur = 0; };
    std::vector<Deleted> dels_;   // (15e) the deleted points, for Undo (not saved: as the lanes' clears)
    static double shiftCur(double c, int k, int n) { return std::max(0.0, std::min(c > k ? c - 1 : c, (double)n - 1)); }
    struct Before { std::vector<Timbre> commits; std::vector<MovePoint> moves, amps; std::vector<int> hist; double cT, cM, cA;
                    std::vector<ShapeTable> shapes[NSHAPE]; double cS[NSHAPE] = {0, 0, 0}; };
    // 12h: the SHAPE lines, their cursors, and a held SHAPE pull
    std::vector<ShapeTable> shapes_[NSHAPE] = {std::vector<ShapeTable>(1), std::vector<ShapeTable>(1), std::vector<ShapeTable>(1)};
    double cursorS_[NSHAPE] = {0, 0, 0};
    ShapeDeal sdeal_;
    ShapeTable sBase_, sTarget_;
    bool sHold_ = false;
    int sWheel_ = -1, sArc_ = -1, sK_ = 0;
    double sS_ = 0;
    Rng r_;
    Ids ids_;
    std::vector<Timbre> commits_;
    std::vector<MovePoint> moves_;
    std::vector<MovePoint> amps_ = std::vector<MovePoint>(1);   // the AMP line (08a)
    std::vector<Pull> pulls_;                // 10a: every movement commit's pull (the points hold them by index)
    Pull pending_;                           // the pull being held (its index: pulls_.size())
    bool havePending_ = false;
    uint64_t holdN_ = 0;                     // (CPU) which hold this is
    struct HoldCache {
        uint64_t hold = ~0ull;
        std::vector<std::shared_ptr<TimbreView>> V;   // the committed timbres
        bool have[2] = {false, false};                // (per line: movement, AMP)
        Timbre U[2]; std::shared_ptr<TimbreView> VU[2];
        MoveState su[2]; std::vector<MoveState> s[2];  // the base point's movement on the union, on each timbre
    };
    mutable HoldCache hc_;                   // the base's movement on every timbre, for this hold's previews
    mutable std::map<std::pair<uint64_t, uint64_t>, std::vector<MovePlan>> rowsM_, rowsA_;   // the lines' rows made before
    mutable std::map<uint64_t, std::shared_ptr<TimbreView>> views_;   // each committed timbre's view, its pulls' matchings kept
    bool loop_ = false;                      // (25a) the PAD's Loop
    std::vector<int> hist_;                  // which line each commit went on, in order (for undo)
    std::unique_ptr<Before> before_;         // the lines a reroll replaced (until the next commit)
    double cursorT_ = 0, cursorM_ = 0, cursorA_ = 0, dealtT_ = -1, dealtM_ = -1, dealtA_ = -1, fadeLen_ = 0.4;   // agreed: fade length default 40 %
    int lastLine_ = -1;
    Timbre baseT_, target_;
    MoveState baseM_, baseA_;                  // the movement at the cursors, played on baseT_ (what a press sees)
    MovePoint basePM_, basePA_, mtargetP_, atargetP_;   // 10a: the points at the cursors, and a held pull's targets
    Plan plan_;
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
    double sync_ = 0;          // the SYNC dial (06b): glue, 0 .. TOGETHER_MAX; 12c: up to SYNC_MAX (past it: the notes lock)
    double spread_ = SPREAD_DEF;   // the + arc's SPREAD dial, octaves
    Timbre blend_;
    std::vector<Wob> madd_;
    std::vector<Wob> mdrift_;   // AMP (08a): every tone's drift at full depth, shuffled
    std::vector<uint32_t> mprune_;
    // SWEEP (08b): this press's candidates
    int sweepArc_ = -1;
    double sweepAmt_ = -1, sweepAlong_ = -1;   // (15c) the press's amount (ADD / PRUNE) and along, kept for a re-roll
    std::vector<Block> sweepAdd_;
    double sweepS_ = 0;
    std::vector<uint32_t> sweepPrune_;
    std::vector<Block> sweepIn_;               // (25b) RE-BLEND: the new tones that come in and the old ones that go, as aimed now
    std::vector<uint32_t> sweepOut_;
    std::set<std::pair<int, int>> sweepOld_;   // (layer, slot) the sound has
    // a speed rolled anew, at least half an octave from the old one (a new rhythm, not the same again)
    static double farFrom(double old, double lo, double hi, double u) {
        const double a = std::log2(lo), b = std::log2(hi), o = std::log2(std::max(lo, std::min(hi, old))), cut0 = std::max(a, o - 0.5), cut1 = std::min(b, o + 0.5);
        const double x = a + u * ((b - a) - (cut1 - cut0));
        return std::exp2(x < cut0 ? x : x + (cut1 - cut0));
    }
    uint32_t mseed_ = 1;   // 09a: this MOVEMENT press's curves (each tone its own place on them)

    template <typename T> void shuffle(std::vector<T>& v) {
        for (int i = (int)v.size() - 1; i > 0; i--) std::swap(v[i], v[r_.irange(0, i)]);
    }

    // the bases at the cursors: the sound, the movement points, and their movement played on the sound
    void takeBases() {
        baseT_ = at(cursorT_); basePM_ = pointM(cursorM_); basePA_ = pointA(cursorA_);
        baseM_ = res(basePM_, baseT_, false); baseA_ = res(basePA_, baseT_, true);
    }
    // a tone a pull picks (10a): where it sits and how loud (what a stand-in is matched by), and what the pull does to it
    PullTone toneOf(uint32_t id, double a, double b, double turn, double swell, uint32_t seed) const {
        PullTone t;
        t.id = id; t.a = (float)a; t.b = (float)b; t.turn = (float)turn; t.swell = (float)swell; t.seed = seed;
        if (const Block* x = baseT_.find(id)) { t.oct = (float)octOf(*x); t.db = (float)x->db; t.noise = x->layer == NOISE; }
        return t;
    }
    // a held movement pull: the target points are the bases with it on top (+: the movement line; AMP: the AMP line;
    // CALM: both). (Until 11a + and CALM moved the point's glue toward SYNC as far as the strength; SYNC is global now.)
    void setPending(int arc, Pull p, double /*s*/) {
        pending_ = std::move(p); havePending_ = true;
        const uint32_t k = (uint32_t)pulls_.size();
        mtargetP_ = basePM_; atargetP_ = basePA_;
        if (onMove(arc)) mtargetP_.refs.push_back({k, 1.f});   // (11a: SYNC is global and live; a point's glue stays as it was)
        if (onAmp(arc)) atargetP_.refs.push_back({k, 1.f});
    }
};

}  // namespace sh
