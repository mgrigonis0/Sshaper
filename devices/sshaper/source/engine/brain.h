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
//   first K of them (one .. all); the pull's distance from the centre is the strength (agreed 12-03; squared, 12-03).
//   Releasing a pull commits what is heard, unless the strength was ~0. Every commit goes at the end of its line
//   (agreed), and both circles are dealt again (agreed).
#pragma once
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
enum Arc { ADD = 0, ARC2 = 1, PRUNE = 2 };   // ARC2: blend (sound), change (movement); clockwise from the top
enum LineId { TIMBRE = 0, MOTION = 1 };

// HAND-PICKED deal sizes (RULES.md only says "a random number of elements"): enough room to go from a touch to a
// big change in one pull, without one add drowning the sound
constexpr int ADD_LO = 15, ADD_HI = 60;          // agreed (user 12-03, round 2): new rolls on the sound add arc (was 3-24)
constexpr int BLEND_LO = 60, BLEND_HI = 160;     // HAND-PICKED (12-03, round 2: "10 % of the complexity I expect" at 6-40):
                                                 // ~55-125 blocks once the slots fill (measured: 110 rolls -> 95 blocks)
constexpr int START_LO = 3, START_HI = 8;        // agreed (12-03): the start is a simple rolled timbre with few elements
constexpr double COMMIT_MIN = 0.02;              // a release under 2 % strength changes nothing: no commit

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
    double cursor() const { return cursorT_; }
    double mcursor() const { return cursorM_; }
    const Timbre& commit(int i) const { return commits_[i]; }
    const MoveState& move(int i) const { return moves_[i]; }
    void setCursor(double p) { cursorT_ = std::max(0.0, std::min(p, (double)count() - 1)); }
    void setMCursor(double p) { cursorM_ = std::max(0.0, std::min(p, (double)mcount() - 1)); }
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

    // ---- the circles
    int dealSize(int circle, int arc) const {
        if (circle == SOUND) return arc == PRUNE ? (int)prune_.size() : (arc == ADD ? (int)add_.size() : (int)blend_.blocks.size() - 1);
        return arc == PRUNE ? (int)mprune_.size() : (arc == ADD ? (int)madd_.size() : (int)mwave_.size());
    }
    static int kFor(double along, int m) { return m <= 0 ? 0 : std::max(1, std::min(m, (int)std::ceil(along * m - 1e-9))); }

    // a pull: returns true when the preview's plan changed (publish previewPlan() / previewMove()); t is the strength
    bool pull(int circle, int arc, double along, double strength) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {   // a new hold: the bases are the sound and the movement at the cursors; deal again if they moved
            if (dealtT_ != cursorT_ || dealtM_ != cursorM_) deal();
            else { baseT_ = at(cursorT_); baseM_ = atM(cursorM_); }
            holding_ = true;
        }
        t_ = strength * strength;   // agreed (12-03, round 3): squared, so a small pull is near silent (10 % -> -40 dB)
        const int k = kFor(along, dealSize(circle, arc));
        if (havePlan_ && circle == pc_ && arc == pa_ && k == pk_) return false;
        pc_ = circle; pa_ = arc; pk_ = k;
        if (circle == SOUND) {
            target_ = targetFor(arc, k);
            plan_ = buildPlan(baseT_, target_, arc == ARC2 ? ROAD : LINEAR, fadeLen_, 0x5EED);
        } else {
            mtarget_ = mtargetFor(arc, k);
            mplan_ = buildMovePlan(baseM_, mtarget_);
        }
        havePlan_ = true;
        return true;
    }
    int pullCircle() const { return pc_; }
    const Plan& previewPlan() const { return plan_; }
    const MovePlan& previewMove() const { return mplan_; }
    double strength() const { return t_; }
    int pullK() const { return havePlan_ ? pk_ : 0; }
    bool holding() const { return holding_; }

    // release: commit what is heard (true when a commit was made)
    bool release() {
        const bool wasHolding = holding_;
        holding_ = false;
        const bool commit = wasHolding && havePlan_ && t_ >= COMMIT_MIN && pk_ > 0;
        havePlan_ = false;
        if (!commit) return false;
        if (pc_ == SOUND) { commits_.push_back(materialise(plan_, t_, baseT_, target_)); cursorT_ = count() - 1; hist_.push_back(TIMBRE); }
        else { moves_.push_back(materialiseMove(mplan_, t_)); cursorM_ = mcount() - 1; hist_.push_back(MOTION); }
        lastLine_ = pc_ == SOUND ? TIMBRE : MOTION;
        before_.reset();
        deal();
        return true;
    }
    int lastLine() const { return lastLine_; }   // the line the last commit or undo changed
    void cancel() { holding_ = false; havePlan_ = false; }

    // undo: the last commit, on whichever line it went (an undo straight after a reroll brings the old lines back)
    bool undo() {
        if (before_) {
            commits_.swap(before_->commits); moves_.swap(before_->moves); hist_.swap(before_->hist);
            cursorT_ = std::min(before_->cT, (double)count() - 1); cursorM_ = std::min(before_->cM, (double)mcount() - 1);
            before_.reset();
            lastLine_ = -1;
            deal();
            return true;
        }
        if (hist_.empty()) return false;
        const int line = hist_.back();
        hist_.pop_back();
        if (line == TIMBRE && count() > 1) { commits_.pop_back(); cursorT_ = std::min(cursorT_, (double)count() - 1); }
        else if (line == MOTION && mcount() > 1) { moves_.pop_back(); cursorM_ = std::min(cursorM_, (double)mcount() - 1); }
        lastLine_ = line;
        deal();
        return true;
    }
    bool canUndo() const { return !hist_.empty() || (bool)before_; }
    // what an undo would take away: TIMBRE / MOTION, -1 nothing, 2 a reroll (the old lines come back)
    int undoWhat() const { return before_ ? 2 : (hist_.empty() ? -1 : hist_.back()); }

    // the Reroll button (user, 12-03): a new seed, no commit. Both lines start over from it; an Undo straight after
    // brings the lines from before back (the user's choice, 12-03: "fresh line from a new seed")
    void reroll() {
        cancel();
        if (count() > 1 || mcount() > 1) before_.reset(new Before{commits_, moves_, hist_, cursorT_, cursorM_});
        commits_.assign(1, rollTimbre(r_, ids_, r_.irange(START_LO, START_HI)));
        moves_.assign(1, MoveState());
        hist_.clear();
        cursorT_ = cursorM_ = 0;
        lastLine_ = -1;
        deal();
    }
    // one circle dealt again (its re-deal button); the other keeps its deal
    void redeal(int circle) {
        cancel();
        baseT_ = at(cursorT_); baseM_ = atM(cursorM_);
        dealtT_ = cursorT_; dealtM_ = cursorM_;
        if (circle == SOUND) dealSound(); else dealMove();
    }

    // ---- the deal (after every commit and undo, and when a hold starts somewhere new)
    void deal() {
        baseT_ = at(cursorT_); baseM_ = atM(cursorM_);
        dealtT_ = cursorT_; dealtM_ = cursorM_;
        dealSound();
        dealMove();
    }
    void dealSound() {
        // sound prune: the blocks that are there (not the fundamental), shuffled, a random number of them
        prune_.clear();
        for (size_t i = 1; i < baseT_.blocks.size(); i++) prune_.push_back(baseT_.blocks[i].id);
        shuffle(prune_);
        if (!prune_.empty()) prune_.resize(r_.irange(1, (int)prune_.size()));
        // sound add: new rolls, each seeing the ones before it
        {
            Timbre t = baseT_;
            Roller ro(t, r_, ids_, false);
            const int m = r_.irange(ADD_LO, ADD_HI);
            for (int i = 0, tries = 0; i < m && tries < m * 3; tries++) if (ro.roll()) i++;
            add_.assign(t.blocks.begin() + baseT_.blocks.size(), t.blocks.end());
            addS_ = t.s;
        }
        // sound blend: a newly rolled timbre, its rolls in order
        blend_ = rollTimbre(r_, ids_, r_.irange(BLEND_LO, BLEND_HI));
    }
    void dealMove() {
        // agreed (12-04): along an arc = how many of the deal's picks, one .. all
        madd_.clear(); mwave_.clear(); mprune_.clear();
        for (const Block& b : baseT_.blocks) {
            madd_.push_back(Roller::rollWob(r_, b.id));   // + : every tone, each with its own rolled wobble
            const Wob* w = baseM_.find(b.id);
            if (w && w->moving()) {
                mwave_.push_back({b.id, r_.logRange(TURN_LO, TURN_HI)});   // the wave: a new speed
                mprune_.push_back(b.id);                                  // - : calmed
            }
        }
        shuffle(madd_); shuffle(mwave_); shuffle(mprune_);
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

    // ---- saving (state.h)
    const std::vector<Timbre>& timbres() const { return commits_; }
    const std::vector<MoveState>& moves() const { return moves_; }
    const std::vector<int>& history() const { return hist_; }
    uint32_t idsNext() const { return ids_.next; }
    void restore(std::vector<Timbre> t, std::vector<MoveState> m, std::vector<int> h, uint32_t next, double cT, double cM) {
        if (t.empty() || m.empty()) return;
        cancel();
        commits_ = std::move(t); moves_ = std::move(m); hist_ = std::move(h);
        ids_.next = std::max(ids_.next, next);
        for (const Timbre& x : commits_) for (const Block& b : x.blocks) ids_.next = std::max(ids_.next, b.id + 1);
        before_.reset();
        lastLine_ = -1;
        cursorT_ = std::max(0.0, std::min(cT, (double)count() - 1));
        cursorM_ = std::max(0.0, std::min(cM, (double)mcount() - 1));
        deal();
    }

private:
    struct Before { std::vector<Timbre> commits; std::vector<MoveState> moves; std::vector<int> hist; double cT, cM; };
    Rng r_;
    Ids ids_;
    std::vector<Timbre> commits_;
    std::vector<MoveState> moves_;
    std::vector<int> hist_;                  // which line each commit went on, in order (for undo)
    std::unique_ptr<Before> before_;         // the lines a reroll replaced (until the next commit)
    double cursorT_ = 0, cursorM_ = 0, dealtT_ = -1, dealtM_ = -1, fadeLen_ = 0.4;   // agreed: fade length default 40 %
    int lastLine_ = -1;
    Timbre baseT_, target_;
    MoveState baseM_, mtarget_;
    Plan plan_;
    MovePlan mplan_;
    bool holding_ = false, havePlan_ = false;
    int pc_ = -1, pa_ = -1, pk_ = -1;
    double t_ = 0;
    // the deals
    std::vector<uint32_t> prune_;
    std::vector<Block> add_;
    double addS_ = 0;
    Timbre blend_;
    std::vector<Wob> madd_;
    std::vector<std::pair<uint32_t, double>> mwave_;   // (tone, new turn)
    std::vector<uint32_t> mprune_;

    template <typename T> void shuffle(std::vector<T>& v) {
        for (int i = (int)v.size() - 1; i > 0; i--) std::swap(v[i], v[r_.irange(0, i)]);
    }

    Timbre targetFor(int arc, int k) const {
        Timbre t = baseT_;
        if (arc == PRUNE) {
            for (int i = 0; i < k && i < (int)prune_.size(); i++)
                t.blocks.erase(std::remove_if(t.blocks.begin(), t.blocks.end(), [&](const Block& b) { return b.id == prune_[i]; }), t.blocks.end());
        } else if (arc == ADD) {
            for (int i = 0; i < k && i < (int)add_.size(); i++) t.blocks.push_back(add_[i]);
            t.s = addS_;
        } else {   // blend: the rolled timbre's fundamental and its first k rolls
            t = blend_;
            t.blocks.resize(std::min((int)blend_.blocks.size(), k + 1));
        }
        return t;
    }
    // agreed (12-04): + adds a rolled wobble on top of any wobble already there, up to +-600 cents and +-24 dB; the
    // wave gives picks a new speed; - calms picks (full strength = still)
    MoveState mtargetFor(int arc, int k) const {
        MoveState t = baseM_;
        if (arc == ADD) {
            for (int i = 0; i < k && i < (int)madd_.size(); i++) {
                const Wob& a = madd_[i];
                Wob& w = t.at(a.id);
                if (!w.moving()) { w.turn = a.turn; w.seed = a.seed; w.swell = a.swell; }
                w.cents = std::min(PITCH_CEIL, w.cents + a.cents);
                w.db = std::min(AMP_CEIL, w.db + a.db);
            }
        } else if (arc == ARC2) {
            for (int i = 0; i < k && i < (int)mwave_.size(); i++) t.at(mwave_[i].first).turn = mwave_[i].second;
        } else {
            for (int i = 0; i < k && i < (int)mprune_.size(); i++) { Wob& w = t.at(mprune_[i]); w.cents = 0; w.db = 0; }
        }
        return t;
    }
};

}  // namespace sh
