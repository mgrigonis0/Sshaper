// Sshaper: the brain (main thread): the memory line of commits, the shaping base, both circles' deals, the preview
// while a circle is held, commits and undo (RULES.md "Shaping circle and memory"). It makes plans (plan.h) for the
// audio thread; it never touches audio itself.
//
//   The memory line: every commit is a point, evenly spaced, in commit order. A position p (0 .. n-1) sounds like the
//   road plan between commit floor(p) and the next, at p - floor(p).
//   The circles: a deal picks, per arc, a random set of elements in a random order (prune: blocks that are there;
//   add: new rolls; blend: a newly rolled timbre's rolls; movement prune: memberships; movement add: joins and new
//   groups; change: groups with a new range and speed). Along an arc, left to right, takes the first K of them
//   (a few .. all); the pull's distance from the centre is the strength (agreed 12-03).
//   Releasing a pull commits what is heard (placeholder in RULES.md), unless the strength was ~0. Every commit goes
//   at the end of the line (agreed), and both circles are dealt again (agreed).
#pragma once
#include "model.h"
#include "plan.h"

#include <memory>
#include <string>
#include <vector>

namespace sh {

// what the audio thread plays the line from: one plan per gap between commits (one plan A->A for a single commit)
struct LineData {
    std::vector<Plan> segs;
    int n = 1;
};

enum Circle { SOUND = 0, MOVE = 1 };
enum Arc { ADD = 0, ARC2 = 1, PRUNE = 2 };   // ARC2: blend (sound), change (movement); clockwise from the top

// HAND-PICKED deal sizes (RULES.md only says "a random number of elements"): enough room to go from a touch to a
// big change in one pull, without one add drowning the sound
constexpr int ADD_LO = 15, ADD_HI = 60;          // agreed (user 12-03, round 2): new rolls on the sound add arc (was 3-24)
constexpr int BLEND_LO = 60, BLEND_HI = 160;     // HAND-PICKED (12-03, round 2: "10 % of the complexity I expect" at 6-40):
                                                 // ~55-125 blocks once the slots fill (measured: 110 rolls -> 95 blocks)
constexpr int START_LO = 3, START_HI = 8;        // agreed (12-03): the start is a simple rolled timbre with few elements
constexpr int MADD_LO = 2, MADD_HI = 12;         // movement add: joins / new groups
constexpr double NEW_GROUP_ODDS = 0.5;           // agreed (12-03, round 2): half of the movement adds start a new group
constexpr double COMMIT_MIN = 0.02;              // a release under 2 % strength changes nothing: no commit

struct MoveAdd {   // one movement "add" element: a block joins a group, or a new group with a few members
    bool newGroup = false;
    double crowd = 0;                           // the crowding when it was dealt: how much a join widens its group
    Group g;                                    // the new group (newGroup), else g.id = the group joined
    std::vector<std::pair<uint32_t, double>> members;   // (block id, strength)
};
struct Change { uint32_t group; double cents, db, turn; };

class Brain {
public:
    explicit Brain(uint64_t seed = 1) : r_(seed) {
        commits_.push_back(rollTimbre(r_, ids_, r_.irange(START_LO, START_HI)));
        cursor_ = 0;
        deal();
    }

    // ---- the memory line
    int count() const { return (int)commits_.size(); }
    double cursor() const { return cursor_; }
    const Timbre& commit(int i) const { return commits_[i]; }
    void setCursor(double p) { cursor_ = std::max(0.0, std::min(p, (double)count() - 1)); }
    void setFadeLen(double f) { fadeLen_ = std::max(0.0, std::min(1.0, f)); }
    double fadeLen() const { return fadeLen_; }

    std::unique_ptr<LineData> makeLine() const {
        auto L = std::make_unique<LineData>();
        L->n = count();
        if (L->n == 1) L->segs.push_back(buildPlan(commits_[0], commits_[0], ROAD, fadeLen_, 1));
        for (int i = 0; i + 1 < L->n; i++) L->segs.push_back(buildPlan(commits_[i], commits_[i + 1], ROAD, fadeLen_, (uint32_t)i + 1));
        return L;
    }

    // the timbre at a position on the line (the shaping base)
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

    // ---- the circles
    int dealSize(int circle, int arc) const {
        if (circle == SOUND) return arc == PRUNE ? (int)prune_.size() : (arc == ADD ? (int)add_.size() : (int)blend_.blocks.size() - 1);
        return arc == PRUNE ? (int)mprune_.size() : (arc == ADD ? (int)madd_.size() : (int)change_.size());
    }
    static int kFor(double along, int m) { return m <= 0 ? 0 : std::max(1, std::min(m, (int)std::ceil(along * m - 1e-9))); }

    // a pull: returns true when the preview's plan changed (publish previewPlan()); t is the strength
    bool pull(int circle, int arc, double along, double strength) {
        strength = std::max(0.0, std::min(1.0, strength));
        if (!holding_) {   // a new hold: the base is the sound at the cursor; deal again if the cursor moved
            const Timbre b = at(cursor_);
            if (dealtAt_ != cursor_) { base_ = b; deal(); } else base_ = b;
            holding_ = true;
        }
        t_ = strength * strength;   // agreed (12-03, round 3): squared, so a small pull is near silent (10 % -> -40 dB)
        const int k = kFor(along, dealSize(circle, arc));
        if (havePlan_ && circle == pc_ && arc == pa_ && k == pk_) return false;
        pc_ = circle; pa_ = arc; pk_ = k;
        target_ = targetFor(circle, arc, k);
        plan_ = buildPlan(base_, target_, circle == SOUND && arc == ARC2 ? ROAD : LINEAR, fadeLen_, 0x5EED);
        havePlan_ = true;
        return true;
    }
    const Plan& previewPlan() const { return plan_; }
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
        commits_.push_back(materialise(plan_, t_, base_, target_));
        before_.clear();
        cursor_ = count() - 1;
        deal();
        return true;
    }
    void cancel() { holding_ = false; havePlan_ = false; }

    bool undo() {
        if (count() == 1 && !before_.empty()) {   // undo a reroll: the old line comes back
            commits_.swap(before_); before_.clear();
            cursor_ = std::min(beforeCursor_, (double)count() - 1);
            deal();
            return true;
        }
        if (count() <= 1) return false;
        commits_.pop_back();
        cursor_ = std::min(cursor_, (double)count() - 1);
        deal();
        return true;
    }

    // the Reroll button (user, 12-03): a new seed, no commit. The line starts over from it; an Undo straight after
    // brings the line from before back (the user's choice, 12-03: "fresh line from a new seed")
    void reroll() {
        cancel();
        if (count() > 1) { before_ = commits_; beforeCursor_ = cursor_; }
        commits_.assign(1, rollTimbre(r_, ids_, r_.irange(START_LO, START_HI)));
        cursor_ = 0;
        deal();
    }
    bool canUndo() const { return count() > 1 || !before_.empty(); }
    // one circle dealt again (its re-deal button); the other keeps its deal
    void redeal(int circle) {
        cancel();
        base_ = at(cursor_);
        dealtAt_ = cursor_;
        if (circle == SOUND) dealSound(); else dealMove();
    }

    // ---- the deal (after every commit and undo, and when a hold starts somewhere new)
    void deal() {
        base_ = at(cursor_);
        dealtAt_ = cursor_;
        dealSound();
        dealMove();
    }
    void dealSound() {
        // sound prune: the blocks that are there (not the fundamental), shuffled, a random number of them
        prune_.clear();
        for (size_t i = 1; i < base_.blocks.size(); i++) prune_.push_back(base_.blocks[i].id);
        shuffle(prune_);
        if (!prune_.empty()) prune_.resize(r_.irange(1, (int)prune_.size()));
        // sound add: new rolls, each seeing the ones before it
        {
            Timbre t = base_;
            Roller ro(t, r_, ids_, false);
            const int m = r_.irange(ADD_LO, ADD_HI);
            for (int i = 0, tries = 0; i < m && tries < m * 3; tries++) if (ro.roll()) i++;
            add_.assign(t.blocks.begin() + base_.blocks.size(), t.blocks.end());
            addS_ = t.s;
        }
        // sound blend: a newly rolled timbre, its rolls in order
        blend_ = rollTimbre(r_, ids_, r_.irange(BLEND_LO, BLEND_HI));
    }
    void dealMove() {
        // movement prune: memberships
        mprune_.clear();
        for (const Block& b : base_.blocks) for (const Member& m : b.mem) mprune_.push_back({b.id, m.group});
        shuffle(mprune_);
        if (!mprune_.empty()) mprune_.resize(r_.irange(1, (int)mprune_.size()));
        // movement add: joins and new groups
        madd_.clear();
        {
            int groups = (int)base_.groups.size();
            const int m = r_.irange(MADD_LO, MADD_HI);
            for (int i = 0; i < m; i++) {
                MoveAdd a;
                const double crowd = std::min(1.0, (double)groups / MAX_GROUPS);
                a.crowd = crowd;
                if (groups == 0 || (groups < MAX_GROUPS && r_.uni() < NEW_GROUP_ODDS * (1 - crowd))) {
                    a.newGroup = true;
                    a.g = Roller::rollBoth(r_, ids_.take());
                    const int nm = r_.irange(1, std::max(1, std::min(4, (int)base_.blocks.size())));
                    for (int j = 0; j < nm; j++) a.members.push_back({base_.blocks[r_.irange(0, (int)base_.blocks.size() - 1)].id, r_.range(MEMBER_LO, MEMBER_HI)});
                    groups++;
                } else {
                    a.g = base_.groups.empty() ? madd_[r_.irange(0, (int)madd_.size() - 1)].g : base_.groups[r_.irange(0, (int)base_.groups.size() - 1)];
                    a.members.push_back({base_.blocks[r_.irange(0, (int)base_.blocks.size() - 1)].id, r_.range(MEMBER_LO, MEMBER_HI)});
                }
                madd_.push_back(a);
            }
        }
        // movement change: groups with a new range and speed
        change_.clear();
        for (const Group& g : base_.groups) {
            const Group n = Roller::rollGroup(r_, g.id);
            change_.push_back({g.id, g.cents > 0 ? r_.range(PITCH_LO, PITCH_HI) : 0.0, g.db > 0 ? r_.range(AMP_LO, AMP_HI) : 0.0, n.turn});
        }
        shuffle(change_);
        if (!change_.empty()) change_.resize(r_.irange(1, (int)change_.size()));
    }

    // counts for the views
    int blocksAt(double p) const { return at(p).count(); }
    int groupsAt(double p) const { return (int)at(p).groups.size(); }
    const Timbre& base() const { return base_; }

private:
    Rng r_;
    Ids ids_;
    std::vector<Timbre> commits_, before_;   // before_: the line a reroll replaced (until the next commit)
    double beforeCursor_ = 0;
    double cursor_ = 0, dealtAt_ = -1, fadeLen_ = 0.4;   // agreed: "Inharmonic fade length" default 40 %
    Timbre base_, target_;
    Plan plan_;
    bool holding_ = false, havePlan_ = false;
    int pc_ = -1, pa_ = -1, pk_ = -1;
    double t_ = 0;
    // the deals
    std::vector<uint32_t> prune_;
    std::vector<Block> add_;
    double addS_ = 0;
    Timbre blend_;
    std::vector<std::pair<uint32_t, uint32_t>> mprune_;   // (block, group)
    std::vector<MoveAdd> madd_;
    std::vector<Change> change_;

    template <typename T> void shuffle(std::vector<T>& v) {
        for (int i = (int)v.size() - 1; i > 0; i--) std::swap(v[i], v[r_.irange(0, i)]);
    }

    Timbre targetFor(int circle, int arc, int k) const {
        Timbre t = base_;
        if (circle == SOUND && arc == PRUNE) {
            for (int i = 0; i < k && i < (int)prune_.size(); i++)
                t.blocks.erase(std::remove_if(t.blocks.begin(), t.blocks.end(), [&](const Block& b) { return b.id == prune_[i]; }), t.blocks.end());
        } else if (circle == SOUND && arc == ADD) {
            for (int i = 0; i < k && i < (int)add_.size(); i++) t.blocks.push_back(add_[i]);
            t.s = addS_;
        } else if (circle == SOUND) {   // blend: the rolled timbre's fundamental and its first k rolls
            t = blend_;
            t.blocks.resize(std::min((int)blend_.blocks.size(), k + 1));
        } else if (arc == PRUNE) {
            for (int i = 0; i < k && i < (int)mprune_.size(); i++)
                for (Block& b : t.blocks) if (b.id == mprune_[i].first)
                    b.mem.erase(std::remove_if(b.mem.begin(), b.mem.end(), [&](const Member& m) { return m.group == mprune_[i].second; }), b.mem.end());
        } else if (arc == ADD) {
            for (int i = 0; i < k && i < (int)madd_.size(); i++) {
                const MoveAdd& a = madd_[i];
                if (a.newGroup && !t.group(a.g.id)) t.groups.push_back(a.g);
                if (!t.group(a.g.id)) continue;
                if (!a.newGroup && a.crowd > 0)   // crowding: a block pulled into an existing group widens it
                    for (Group& g : t.groups) if (g.id == a.g.id) {
                        g.cents = std::min(PITCH_CEIL, g.cents * (1 + WIDEN_RANGE * a.crowd));
                        g.db = std::min(AMP_CEIL, g.db * (1 + WIDEN_RANGE * a.crowd));
                        g.turn = std::max(TURN_FLOOR, g.turn * (1 - WIDEN_TURN * a.crowd));
                    }
                // agreed (12-03, round 2): a block is not kept by its old group: it is taken out and follows this one
                for (const auto& mb : a.members) for (Block& b : t.blocks) if (b.id == mb.first) {
                    b.mem.clear();
                    b.mem.push_back({a.g.id, mb.second});
                }
            }
        } else {   // change
            for (int i = 0; i < k && i < (int)change_.size(); i++)
                for (Group& g : t.groups) if (g.id == change_[i].group) { g.cents = change_[i].cents; g.db = change_[i].db; g.turn = change_[i].turn; }
        }
        return t;
    }
};

}  // namespace sh
