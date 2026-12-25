// Sshaper: the hand's moves for Undo (25a, user 12-25 00:38: the button takes back every hand action in order). Live tells
// the device a parameter's new value, not who moved it, so a hand is told from automation by the mouse button: what
// changes while it is down (or just after) is one move, one Undo. Main thread only; no Max in here (tested offline).
//
// The caller keeps the undo order (brain.h HIST_PARAM, one per move here): param() and cursor() say when a move begins
// (mark it) and when the newest one is gone (take its mark away).
#pragma once
#include "shape.h"

#include <cmath>
#include <map>
#include <string>
#include <vector>

namespace sh {

class Hand {
public:
    // HAND-PICKED, ms: a value may come this long after the mouse is let go; this long before its press is told; a value that
    // moved this long before the press without a hand is automation's; our own value's echo is waited for this long
    static constexpr double TAIL_MS = 300, EARLY_MS = 100, AUTO_MS = 500, ECHO_MS = 1000;
    enum What { NOTHING, BEGUN, GONE };

    struct Move {
        std::map<std::string, double> was, now;   // each parameter before the move, and as it is
        std::map<int, double> cursor, cursorNow;  // each lane's place before (a drag on its points, or its POS knob)
    };

    // the mouse button (anywhere). GONE: the move before it changed nothing in the end
    What mouse(bool on, double t, bool newest) {
        if (!on) { if (down_) upAt_ = t; down_ = false; return NOTHING; }
        // (a drag on the points told before its press: the same move goes on)
        const What w = begun_ && t - early_ <= EARLY_MS ? NOTHING : close(newest);
        down_ = true;
        What b = NOTHING;
        for (const auto& s : strays_)   // (a value told just before its press)
            if (s.second.first > t - EARLY_MS && note(s.first, s.second.was, s.second.now, s.second.lane, s.second.cur, s.second.to)) b = BEGUN;
        if (b == BEGUN) strays_.clear();
        gone_ = w == GONE;
        return b == BEGUN ? BEGUN : w;
    }
    bool alsoGone() const { return gone_; }   // (after a BEGUN from mouse(): the move before it went too)

    // a parameter's new value; lane, cur, to: a POS knob's lane, its place before and now (lane -1: none). newest: the last thing in the
    // undo order is a move of ours
    What param(const std::string& n, double was, double now, double t, bool newest, int lane = -1, double cur = 0, double to = 0) {
        const auto e = expected_.find(n);
        if (e != expected_.end()) {   // (our own value back: an Undo, a Reset)
            const bool ours = t - e->second <= ECHO_MS;
            expected_.erase(e);
            if (ours) return NOTHING;
        }
        if (same(was, now)) return NOTHING;
        const auto s = strays_.find(n);
        const bool automated = s != strays_.end() && t - s->second.last <= AUTO_MS;
        if (open(t) && !automated) return note(n, was, now, lane, cur, to) ? BEGUN : NOTHING;
        if (automated) { s->second.last = t; s->second.now = now; s->second.to = to; }
        else strays_[n] = {t, t, was, now, lane, cur, to};
        if (open(t) || !newest || moves_.empty()) return NOTHING;
        // no hand on it, and every value of the newest move is back where it was: Live's own Cmd+Z took it back
        Move& m = moves_.back();
        const auto k = m.now.find(n);
        if (k == m.now.end()) return NOTHING;
        k->second = now;
        for (const auto& w : m.was) if (!same(w.second, m.now[w.first])) return NOTHING;
        moves_.pop_back(); begun_ = false;
        return GONE;
    }
    // a lane's place dragged on its points (always a hand; before the press is told too)
    What cursor(int lane, double was, double now, double t) {
        if (same(was, now)) return NOTHING;
        bool b = false;
        if (!open(t)) begun_ = false;
        if (!down_) upAt_ = t;   // (the move stays open while the drag goes on)
        if (!begun_) { moves_.push_back(Move()); begun_ = b = true; if (!down_) early_ = t; }
        Move& m = moves_.back();
        m.cursor.insert({lane, was}); m.cursorNow[lane] = now;
        return b ? BEGUN : NOTHING;
    }
    // once a tick: the move is over. GONE: it changed nothing in the end
    What tick(double t, bool newest) { return begun_ && !open(t) ? close(newest) : NOTHING; }
    // the move ends here (an Undo or a Reset follows)
    What close(bool newest) {
        const bool b = begun_;
        begun_ = false;
        if (!b || moves_.empty() || !newest) return NOTHING;
        const Move& m = moves_.back();
        for (const auto& w : m.was) if (!same(w.second, m.now.at(w.first))) return NOTHING;
        for (const auto& c : m.cursor) if (!same(c.second, m.cursorNow.at(c.first))) return NOTHING;
        moves_.pop_back();
        return GONE;
    }
    // Undo: the newest move, to put back
    bool take(Move& m) {
        begun_ = false;
        if (moves_.empty()) return false;
        m = std::move(moves_.back()); moves_.pop_back();
        return true;
    }
    void expect(const std::string& n, double t) { expected_[n] = t; }   // the device sets this one itself
    void clear() { moves_.clear(); begun_ = false; }
    size_t count() const { return moves_.size(); }

private:
    struct Stray { double first, last, was, now; int lane; double cur, to; };   // changed without a hand: since when, until when
    std::vector<Move> moves_;
    std::map<std::string, Stray> strays_;
    std::map<std::string, double> expected_;
    bool down_ = false, begun_ = false, gone_ = false;
    double upAt_ = -1e12, early_ = -1e12;

    bool open(double t) const { return down_ || t - upAt_ <= TAIL_MS; }
    static bool same(double a, double b) { return std::fabs(a - b) <= 1e-5 * std::max(1.0, std::fabs(a)); }
    bool note(const std::string& n, double was, double now, int lane, double cur, double to) {
        const bool b = !begun_;
        if (b) { moves_.push_back(Move()); begun_ = true; }
        Move& m = moves_.back();
        m.was.insert({n, was}); m.now[n] = now;
        if (lane >= 0) { m.cursor.insert({lane, cur}); m.cursorNow[lane] = to; }   // (the knob moved it: put back with it)
        return b;
    }
};

}  // namespace sh
