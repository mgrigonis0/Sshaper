// Sshaper display: the two memory lines (mockup v10, the LINES page's body). The box is 400 x 142 at the device's
// (155, 27): the panel's left part under the header (sshaper.header.js above it, the TONE view on its right).
//
//   Two lanes, TIMBRE (the sound circle's commits) on top and MOVEMENT (the movement circle's) below (agreed 12-04).
//   Each lane: its name and count, its own Drag / Road / Seq, shift (one commit per click) and stretch (from 1/2x
//   until the rightmost point reaches the last commit, around the leftmost mark, snapping to commits); the timbre lane also holds the inharmonic fade length.
//   Every commit is a dot, evenly spaced, numbered from 1.
//   Drag: press and drag along a lane's line: its cursor (where the sound / the movement comes from, and what the
//         circles shape).
//   Road: click commits to add markers in order (click a marker again to take it out); the road runs through them;
//         press and hold a connection's tag: a list of times (1/16 .. 2 bars), let go on one.
//   Seq:  click anywhere in the lane (its whole height): a step that plays the nearest commit; drag from one commit to another: a step that is a short
//         road (its tag: its time); click a point step again, or a short road's line, to take it out.
//   Double-click a lane: clear its steps (Seq: anywhere but a time tag) or its road (Road: off the dots). Double-click the stretch box: back to 1x.
//   Live: a vertical line where each sounding note is on each lane; a small triangle at each cursor.
//
// in:  line <lane> <n> <cursor>, mode <lane> <0|1|2>, heads <t m  t m ...>, fade <0..100>,
//      setroad <lane> <i t i t ... i>, setseq <lane> <a b t ...> (a saved set put back)
// out: Sink: cursor, road, seq (to sshaper~), mode, fade (to the hidden parameters), count (to the header's status)
#pragma once
#include "draw.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

namespace shd {

static const char* TIME_T[6] = {"1/16", "1/8", "1/4", "1/2", "1 bar", "2 bars"};
static const double TIME_BEATS[6] = {0.25, 0.5, 1, 2, 4, 8};   // agreed (12-03): tempo-synced only (4/4 bars)

struct Step { int a, b, t; };   // b < 0: a point

struct LineSink {
    virtual ~LineSink() {}
    virtual void cursor(int lane, double p) = 0;
    virtual void road(int lane, const std::vector<int>& marks, const std::vector<int>& legs) = 0;
    virtual void seq(int lane, const std::vector<Step>& steps) = 0;
    virtual void mode(int lane, int m) = 0;   // a tab clicked: the Live parameter (it echoes back as setMode)
    virtual void fade(double v) = 0;          // the fade box dragged: the Live parameter (it echoes back)
    virtual void count(int lane, int n) = 0;  // markers (Road) / steps (Seq) on a lane, for the header's status
    // a lane's road or steps about to be cleared by a double-click (05a: the wrapper keeps them for Undo); what was
    // published just before is what was there
    virtual void cleared(int) {}
};

class LineView {
public:
    static constexpr double W = 400, H = 142, PANEL_H = 138;
    static constexpr double WX = 106, WY = 0, WW = 284, WH = 134, LANE_H = 67;
    static constexpr double X0 = WX + 12, X1 = WX + WW - 12;
    static constexpr double COL_X = 8, TAB_Y = 15, TAB_W = 30, TAB_DX = 32, TAB_H = 12;   // per lane, from its top
    static constexpr double SHIFT_Y = 31, SHIFT_W = 14, STRETCH_X = 42, STRETCH_W = 60, FADE_X = 62, FADE_Y = 47, FADE_W = 40;
    static constexpr int ROAD_DEFAULT = 4, SEQ_DEFAULT = 2;   // HAND-PICKED: a road leg starts at 1 bar, a short road at 1/4
    static constexpr int STRETCH_MIN = 2;                     // agreed (12-04): from 1/2x, in quarters (4 = 1x); the most:
                                                              // until the rightmost reaches the last commit (user, 04f)

    struct Lane {
        int n = 1, mode = 0;
        double cur = 0;
        std::vector<int> marks, legs;   // as placed (before the stretch)
        std::vector<Step> steps;
        int stretch = 4;                // quarters: 4 = 1x
        std::vector<double> heads;
    };
    Lane lane[2];
    double fadeV = 40;
    unsigned backVersion = 1;

    explicit LineView(LineSink* s) : sink_(s) {}

    static double top(int l) { return WY + l * LANE_H; }
    static double LY(int l) { return top(l) + 54; }   // mockup v09: the line low, the roads above
    double xOf(int l, double p) const { const int n = lane[l].n; return n <= 1 ? (X0 + X1) / 2 : X0 + (X1 - X0) * p / (n - 1); }
    double pOf(int l, double x) const { const int n = lane[l].n; return n <= 1 ? 0 : std::max(0.0, std::min((double)n - 1, (x - X0) / (X1 - X0) * (n - 1))); }

    // ---- what is played: the placed marks after the stretch (around the leftmost), snapped to commits
    double factor(int l) const { return lane[l].stretch / 4.0; }
    // the most a lane's road or sequence may stretch (quarters): its rightmost point onto the line's last commit
    int stretchMax(int l) const {
        const Lane& L = lane[l];
        int a = 1 << 30, b = -1;
        auto see = [&](int p) { if (p >= 0) { a = std::min(a, p); b = std::max(b, p); } };
        if (L.mode == 2) for (const Step& s : L.steps) { see(s.a); see(s.b); }
        else for (int m : L.marks) see(m);
        if (b <= a) return 4;
        return std::max(4, (int)std::floor(4.0 * (L.n - 1 - a) / (b - a) + 1e-9));
    }
    // the stretch box's drag: quarters up to 2x, then halves up to 4x, then whole steps (HAND-PICKED: a long line
    // needs big stretches without a long drag)
    static int stretchQ(int i) { return i <= 6 ? i + 2 : (i <= 10 ? 8 + (i - 6) * 2 : 16 + (i - 10) * 4); }
    static int stretchI(int q) { int i = 0; while (stretchQ(i + 1) <= q) i++; return i; }
    int anchor(int l) const {
        const Lane& L = lane[l];
        int a = 1 << 30;
        if (L.mode == 2) for (const Step& s : L.steps) { a = std::min(a, s.a); if (s.b >= 0) a = std::min(a, s.b); }
        else for (int m : L.marks) a = std::min(a, m);
        return a == (1 << 30) ? 0 : a;
    }
    int eff(int l, int p) const {
        if (p < 0) return p;
        const int a = anchor(l);
        return std::max(0, std::min(lane[l].n - 1, (int)std::lround(a + (p - a) * factor(l))));
    }
    std::vector<int> marksOut(int l) const { std::vector<int> m; for (int x : lane[l].marks) m.push_back(eff(l, x)); return m; }
    std::vector<Step> stepsOut(int l) const {
        std::vector<Step> s;
        for (const Step& x : lane[l].steps) { Step y = x; y.a = eff(l, x.a); y.b = x.b < 0 ? -1 : eff(l, x.b); if (y.b == y.a) y.b = -1; s.push_back(y); }
        return s;
    }

    // ---- in
    void setLine(int l, int count, double cursor) {
        count = std::max(1, count);
        Lane& L = lane[l];
        const bool trimmed = trim(l, count);
        if (count != L.n || trimmed) backVersion++;
        L.n = count; L.cur = cursor;
        if (trimmed) publish(l);
    }
    void setMode(int l, int m) { Lane& L = lane[l]; if (m != L.mode) { L.mode = std::max(0, std::min(2, m)); backVersion++; publishCount(l); } }
    void setHeads(const std::vector<double>& h) {   // pairs: timbre, movement
        lane[0].heads.clear(); lane[1].heads.clear();
        for (size_t i = 0; i + 1 < h.size(); i += 2) { lane[0].heads.push_back(h[i]); lane[1].heads.push_back(h[i + 1]); }
    }
    void setFade(double v) { if (std::fabs(v - fadeV) > 1e-9) { fadeV = v; backVersion++; } }
    void setRoad(int l, const std::vector<int>& marks, const std::vector<int>& legs) {
        lane[l].marks = marks; lane[l].legs = legs; lane[l].stretch = 4;
        while (lane[l].legs.size() + 1 < lane[l].marks.size()) lane[l].legs.push_back(ROAD_DEFAULT);
        backVersion++; publishCount(l);
    }
    void setSeq(int l, const std::vector<Step>& steps) { lane[l].steps = steps; lane[l].stretch = 4; backVersion++; publishCount(l); }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y) {
        const int l = y < LANE_H ? 0 : 1;
        Lane& L = lane[l];
        const double y0 = top(l);
        for (int i = 0; i < 3; i++)
            if (in(x, y, COL_X + i * TAB_DX, y0 + TAB_Y, TAB_W, TAB_H)) { if (sink_) sink_->mode(l, i); return false; }   // (echoes back)
        if (L.mode != 0) {
            if (in(x, y, COL_X, y0 + SHIFT_Y, SHIFT_W, TAB_H)) return shift(l, -1);
            if (in(x, y, COL_X + 16, y0 + SHIFT_Y, SHIFT_W, TAB_H)) return shift(l, +1);
            if (in(x, y, STRETCH_X, y0 + SHIFT_Y, STRETCH_W, TAB_H)) { grab_ = STRETCH; grabLane_ = l; grabY_ = y; grabV_ = L.stretch; return true; }
        }
        if (l == 0 && in(x, y, FADE_X, y0 + FADE_Y, FADE_W, TAB_H)) { grab_ = FADE; grabY_ = y; grabV_ = fadeV; return true; }
        if (x < WX || x > WX + WW || y < WY || y > WY + WH) return false;
        press_ = -1; hover_ = -1; act_ = l;
        prePrev_ = pre_; pre_ = Snap{l, L.marks, L.legs, L.steps, L.stretch};   // (a double-click's first press)
        if (L.mode == 0) { dragging_ = true; L.cur = pOf(l, x); if (sink_) sink_->cursor(l, L.cur); return true; }
        const int tag = tagAt(l, x, y);
        if (tag >= 0) {   // press and hold a tag: the list of times opens; let go on the one you want (user, 12-03)
            double tx, ty; tagPos(l, tag, tx, ty);
            pop_ = tag; popLane_ = l;
            popSel_ = popCur_ = L.mode == 1 ? L.legs[tag] : L.steps[tag].t;
            popX_ = std::max(WX + 2, std::min(WX + WW - 2 - POP_W, tx - POP_W / 2));
            popY_ = std::max(WY + 2, std::min(WY + WH - 2 - 6 * POP_ROW, ty - 1.5 - POP_ROW * (popCur_ + 0.5)));
            return true;
        }
        if (L.mode == 2) {   // a click on a short road's line takes it out (user, 12-03)
            const int k = lineAt(l, x, y);
            if (k >= 0) { bake(l); L.steps.erase(L.steps.begin() + k); publish(l); return true; }
        }
        // Seq (user, 12-04, build 04e: the lane's whole height): a press anywhere in the lane picks the nearest commit,
        // a drag follows the nearest
        const int d = L.mode == 2 ? nearest(l, x) : dotAt(l, x);
        if (d < 0) return false;
        if (L.mode == 1) {
            bake(l);
            auto it = std::find(L.marks.begin(), L.marks.end(), d);
            if (it != L.marks.end()) {
                const int i = (int)(it - L.marks.begin());
                L.marks.erase(it);
                if (!L.legs.empty()) L.legs.erase(L.legs.begin() + std::min(i, (int)L.legs.size() - 1));
            } else {
                if (!L.marks.empty()) L.legs.push_back(ROAD_DEFAULT);
                L.marks.push_back(d);
            }
            publish(l);
            return true;
        }
        press_ = d; hover_ = d;   // seq: a click or a drag to another commit, decided on release
        return true;
    }
    bool mouseDrag(double x, double y) {
        if (grab_ == STRETCH) {   // HAND-PICKED: 8 px a step
            Lane& L = lane[grabLane_];
            const int i = std::max(0, stretchI((int)grabV_) + (int)std::lround((grabY_ - y) / 8));
            const int v = std::max(STRETCH_MIN, std::min(stretchMax(grabLane_), stretchQ(i)));
            if (v != L.stretch) { L.stretch = v; publish(grabLane_); return true; }
            return false;
        }
        if (grab_ == FADE) {   // HAND-PICKED: 1 px a percent
            const double v = std::max(0.0, std::min(100.0, std::round(grabV_ + (grabY_ - y))));
            if (v != fadeV) { fadeV = v; backVersion++; if (sink_) sink_->fade(v); return true; }
            return false;
        }
        const int l = act_;
        if (l < 0) return false;
        Lane& L = lane[l];
        if (pop_ >= 0) {
            int s = -1;
            if (x >= popX_ && x <= popX_ + POP_W && y >= popY_ && y < popY_ + 6 * POP_ROW) s = (int)((y - popY_) / POP_ROW);
            if (s != popSel_) { popSel_ = s; return true; }
            return false;
        }
        if (L.mode == 0 && dragging_) { L.cur = pOf(l, x); if (sink_) sink_->cursor(l, L.cur); return true; }
        if (L.mode == 2 && press_ >= 0) { const int h = nearest(l, x); if (h != hover_) { hover_ = h; return true; } }
        return false;
    }
    bool mouseUp() {
        dragging_ = false;
        if (grab_ != NONE) { grab_ = NONE; return true; }
        const int l = act_;
        act_ = -1;
        if (l < 0) return false;
        Lane& L = lane[l];
        if (pop_ >= 0) {   // let go on an item: that time; let go outside the list: no change
            const int t = pop_, s = popSel_;
            pop_ = -1;
            if (s >= 0 && s != popCur_) {
                if (L.mode == 1 && t < (int)L.legs.size()) L.legs[t] = s;
                else if (L.mode == 2 && t < (int)L.steps.size()) L.steps[t].t = s;
                publish(l);
            }
            return true;
        }
        if (L.mode != 2 || press_ < 0) return false;
        const int a = press_, b = hover_;
        press_ = -1; hover_ = -1;
        bake(l);
        if (b >= 0 && b != a) L.steps.push_back({a, b, SEQ_DEFAULT});
        else {
            auto it = std::find_if(L.steps.begin(), L.steps.end(), [&](const Step& s) { return s.b < 0 && s.a == a; });
            if (it != L.steps.end()) L.steps.erase(it); else L.steps.push_back({a, -1, SEQ_DEFAULT});
        }
        publish(l);
        return true;
    }
    bool doubleClick(double x, double y) {
        const int l = y < LANE_H ? 0 : 1;
        Lane& L = lane[l];
        if (in(x, y, STRETCH_X, top(l) + SHIFT_Y, STRETCH_W, TAB_H)) { if (L.stretch != 4) { L.stretch = 4; publish(l); } return true; }
        if (x < WX || x > WX + WW || y < WY || y > WY + WH || tagAt(l, x, y) >= 0) return false;
        if (L.mode == 1 && dotAt(l, x) >= 0) return false;   // (Seq: anywhere in the lane; the first click's step goes too)
        if ((L.mode == 1 && !L.marks.empty()) || (L.mode == 2 && !L.steps.empty())) {
            // Undo brings back what was there before the double-click's first press (its step or marker aside)
            if (prePrev_.l == l) { L.marks = prePrev_.marks; L.legs = prePrev_.legs; L.steps = prePrev_.steps; L.stretch = prePrev_.stretch; publish(l); }
            pre_.l = prePrev_.l = -1;
            if (sink_ && (L.mode == 1 ? !L.marks.empty() : !L.steps.empty())) sink_->cleared(l);
            if (L.mode == 1) { L.marks.clear(); L.legs.clear(); } else L.steps.clear();
            L.stretch = 4; publish(l);
            press_ = hover_ = act_ = -1;   // (a second press before the double-click must not add a step on release)
            return true;
        }
        return false;
    }

    void paintBack(Painter& p) { d_.P = &p; back(); d_.P = nullptr; }
    void paintTop(Painter& p) { d_.P = &p; live(); d_.P = nullptr; }
    void paint(Painter& p) { paintBack(p); paintTop(p); }

    // (the tests read where things are)
    static double tagW(const char* t) { return std::strlen(t) * 4.3 + 7; }
    static constexpr double LEVEL_DY = 11;   // HAND-PICKED: a tag box is 10 px tall, 1 px apart
    static constexpr int LEVELS = 3;         // mockup v09 (approved 12-04): three rows between the line and the lane's top
    // each road leg's (or short road's) row: the lowest row where its tag and its span clear every earlier one's, so a
    // leg going back over another (e.g. 2 -> 9 -> 5) is drawn higher instead of on top of it (user, 12-03)
    std::vector<int> rows(int l) const {
        const Lane& L = lane[l];
        const std::vector<int> mk = marksOut(l);
        const std::vector<Step> st = stepsOut(l);
        std::vector<int> row;
        std::vector<double> lo, hi;
        const int count = L.mode == 1 ? (int)L.legs.size() : (L.mode == 2 ? (int)st.size() : 0);
        for (int i = 0; i < count; i++) {
            double a, b; const char* t;
            if (L.mode == 1) { if (i + 1 >= (int)mk.size()) { row.push_back(0); lo.push_back(1e9); hi.push_back(-1e9); continue; } a = xOf(l, mk[i]); b = xOf(l, mk[i + 1]); t = TIME_T[L.legs[i]]; }
            else if (st[i].b >= 0) { a = xOf(l, st[i].a); b = xOf(l, st[i].b); t = TIME_T[st[i].t]; }
            else { row.push_back(0); lo.push_back(1e9); hi.push_back(-1e9); continue; }
            const double w = tagW(t) / 2 + 2, q = (a + b) / 2;
            const double lo1 = std::min(std::min(a, b) + 1, q - w), hi1 = std::max(std::max(a, b) - 1, q + w);
            int r = 0;
            for (; r < LEVELS - 1; r++) {
                bool clash = false;
                for (int j = 0; j < i; j++) if (row[j] == r && lo1 < hi[j] && hi1 > lo[j]) { clash = true; break; }
                if (!clash) break;
            }
            row.push_back(r); lo.push_back(lo1); hi.push_back(hi1);
        }
        return row;
    }
    bool popItem(int i, double& x, double& y) const {
        if (pop_ < 0) return false;
        x = popX_ + POP_W / 2; y = popY_ + (i + 0.5) * POP_ROW;
        return true;
    }
    bool tagPos(int l, int i, double& tx, double& ty) const {
        const Lane& L = lane[l];
        const std::vector<int> row = rows(l);
        if (L.mode == 1 && i < (int)L.legs.size()) {
            const std::vector<int> mk = marksOut(l);
            if (i + 1 >= (int)mk.size()) return false;
            tx = (xOf(l, mk[i]) + xOf(l, mk[i + 1])) / 2; ty = LY(l) - 19.5 - LEVEL_DY * row[i]; return true;
        }
        const std::vector<Step> st = stepsOut(l);
        if (L.mode == 2 && i < (int)st.size() && st[i].b >= 0) { tx = (xOf(l, st[i].a) + xOf(l, st[i].b)) / 2; ty = LY(l) - 21 - LEVEL_DY * row[i]; return true; }
        return false;
    }

private:
    LineSink* sink_;
    Draw d_;
    bool dragging_ = false;
    int press_ = -1, hover_ = -1, act_ = -1;
    struct Snap { int l = -1; std::vector<int> marks, legs; std::vector<Step> steps; int stretch = 4; };
    Snap pre_, prePrev_;   // the lane as it was at the last two presses (a double-click clear keeps the first)
    enum { NONE, STRETCH, FADE } grab_ = NONE;
    int grabLane_ = 0;
    double grabY_ = 0, grabV_ = 0;
    int pop_ = -1, popLane_ = 0, popSel_ = -1, popCur_ = -1;
    double popX_ = 0, popY_ = 0;
    static constexpr double POP_W = 40, POP_ROW = 11;   // HAND-PICKED: the tags' 10 px boxes, 1 px apart

    static bool in(double x, double y, double rx, double ry, double rw, double rh) { return x >= rx - 2 && x < rx + rw + 2 && y >= ry - 3 && y < ry + rh + 3; }

    // what is played goes out; the lane's back is drawn again
    void publish(int l) {
        backVersion++;
        if (sink_) {
            sink_->road(l, marksOut(l), lane[l].legs);
            sink_->seq(l, stepsOut(l));
        }
        publishCount(l);
    }
    void publishCount(int l) {
        if (!sink_) return;
        const Lane& L = lane[l];
        sink_->count(l, L.mode == 1 ? (int)L.marks.size() : (L.mode == 2 ? (int)L.steps.size() : 0));
    }
    // an edit works on what is shown: the stretch is kept in the placed marks and goes back to 1x
    void bake(int l) {
        Lane& L = lane[l];
        if (L.stretch == 4) return;
        L.marks = marksOut(l);
        L.steps = stepsOut(l);
        L.stretch = 4;
    }
    // shift (agreed 12-04): every placed mark one commit left or right, as long as all of them stay on the line
    bool shift(int l, int dir) {
        Lane& L = lane[l];
        std::vector<int> pts;
        if (L.mode == 1) pts = marksOut(l);
        else for (const Step& s : stepsOut(l)) { pts.push_back(s.a); if (s.b >= 0) pts.push_back(s.b); }
        if (pts.empty()) return false;
        for (int p : pts) if (p + dir < 0 || p + dir > L.n - 1) return false;
        if (L.mode == 1) for (int& m : L.marks) m += dir;
        else for (Step& s : L.steps) { s.a += dir; if (s.b >= 0) s.b += dir; }
        publish(l);
        return true;
    }

    int lineAt(int l, double x, double y) const {
        const std::vector<int> row = rows(l);
        const std::vector<Step> st = stepsOut(l);
        for (int k = (int)st.size() - 1; k >= 0; k--) {
            const Step& s = st[k];
            if (s.b < 0) continue;
            const double a = xOf(l, s.a), b = xOf(l, s.b), yl = LY(l) - 12 - LEVEL_DY * row[k];
            if (x > std::min(a, b) + 5 && x < std::max(a, b) - 5 && std::fabs(y - yl) <= 3.5) return k;
        }
        return -1;
    }
    bool trim(int l, int count) {
        Lane& L = lane[l];
        bool changed = false;
        for (size_t i = 0; i < L.marks.size();) {
            if (L.marks[i] >= count) { L.marks.erase(L.marks.begin() + i); if (!L.legs.empty()) L.legs.erase(L.legs.begin() + std::min(i, L.legs.size() - 1)); changed = true; }
            else i++;
        }
        const size_t before = L.steps.size();
        L.steps.erase(std::remove_if(L.steps.begin(), L.steps.end(), [&](const Step& s) { return s.a >= count || s.b >= count; }), L.steps.end());
        return changed || L.steps.size() != before;
    }
    int nearest(int l, double x) const { return (int)std::lround(pOf(l, x)); }
    int dotAt(int l, double x) const {
        int best = -1; double bd = 7;   // HAND-PICKED: 7 px either side picks a commit
        for (int i = 0; i < lane[l].n; i++) { const double dd = std::fabs(xOf(l, i) - x); if (dd < bd) { bd = dd; best = i; } }
        return best;
    }
    int tagAt(int l, double x, double y) const {
        const Lane& L = lane[l];
        const int count = L.mode == 1 ? (int)L.legs.size() : (L.mode == 2 ? (int)L.steps.size() : 0);
        for (int i = 0; i < count; i++) {
            double tx, ty;
            if (!tagPos(l, i, tx, ty)) continue;
            const double w = tagW(L.mode == 1 ? TIME_T[L.legs[i]] : TIME_T[L.steps[i].t]);
            if (std::fabs(x - tx) <= w / 2 && y >= ty - 6.5 && y <= ty + 3.5) return i;
        }
        return -1;
    }

    void tag(double x, double y, const char* t) {
        const double w = tagW(t);
        d_.box(x - w / 2, y - 6.5, w, 10, 1, C::well);
        d_.frame(x - w / 2, y - 6.5, w, 10, 1, C::track, 1, 0.9);
        d_.text(t, x, y + 1, 6.5, C::label, MONOF, 1);
    }
    void marker(int l, double x, const char* label) {
        d_.ring(x, LY(l), 5, C::accent, 1.4);
        if (label) d_.text(label, x, LY(l) - 9, 6.5, C::text, SANS, 1);
    }
    void button(double x, double y, double w, const char* t, bool on, bool dim) {
        if (on) { d_.box(x, y, w, TAB_H, 1, C::accent); d_.text(t, x + w / 2, y + 8.6, 7.5, C::bg, BOLDF, 1); return; }
        d_.frame(x, y, w, TAB_H, 1, dim ? C::dim : C::track, 1, 1);
        d_.text(t, x + w / 2, y + 8.6, 7.5, dim ? C::dim : C::label, SANS, 1);
    }
    void triangle(double x, double y, bool left, const Col& c) {
        d_.col(c); d_.P->newPath();
        if (left) { d_.P->moveTo(x + 2.5, y - 3.5); d_.P->lineTo(x - 2.5, y); d_.P->lineTo(x + 2.5, y + 3.5); }
        else { d_.P->moveTo(x - 2.5, y - 3.5); d_.P->lineTo(x + 2.5, y); d_.P->lineTo(x - 2.5, y + 3.5); }
        d_.P->closePath(); d_.P->fill();
    }

    void back() {
        d_.box(0, 0, W, H, 0, C::bg);
        d_.box(0, 0, W, PANEL_H, 0, C::panel);   // (the panel continues from the header above and into TONE on the right)
        d_.box(WX, WY, WW, WH, 1, C::well);
        d_.line(WX + 4, LANE_H, WX + WW - 4, LANE_H, C::divider, 0.8);
        d_.line(W - 4, 0, W - 4, PANEL_H - 5, C::divider, 0.8);   // the divider before TONE
        static const char* NAMES[2] = {"TIMBRE", "MOVEMENT"};
        static const char* TABS[3] = {"Drag", "Road", "Seq"};
        for (int l = 0; l < 2; l++) {
            const Lane& L = lane[l];
            const double y0 = top(l);
            d_.text(NAMES[l], COL_X, y0 + 10, 6.8, C::text, BOLDF, 0, 1, 0.25);
            char nb[32]; std::snprintf(nb, sizeof nb, L.n == 1 ? "%d commit" : "%d commits", L.n);
            d_.text(nb, COL_X + 94, y0 + 10, 6.5, C::label, MONOF, 2);
            for (int i = 0; i < 3; i++) button(COL_X + i * TAB_DX, y0 + TAB_Y, TAB_W, TABS[i], i == L.mode, false);
            const bool dim = L.mode == 0;
            d_.frame(COL_X, y0 + SHIFT_Y, SHIFT_W, TAB_H, 1, dim ? C::dim : C::track, 1, 1);
            d_.frame(COL_X + 16, y0 + SHIFT_Y, SHIFT_W, TAB_H, 1, dim ? C::dim : C::track, 1, 1);
            triangle(COL_X + SHIFT_W / 2, y0 + SHIFT_Y + 6, true, dim ? C::dim : C::label);
            triangle(COL_X + 16 + SHIFT_W / 2, y0 + SHIFT_Y + 6, false, dim ? C::dim : C::label);
            const bool st = L.stretch != 4;
            d_.box(STRETCH_X, y0 + SHIFT_Y, STRETCH_W, TAB_H, 1, C::well);
            d_.frame(STRETCH_X, y0 + SHIFT_Y, STRETCH_W, TAB_H, 1, st ? C::accent : (dim ? C::dim : C::track), 1, 1);
            d_.text("stretch", STRETCH_X + 4, y0 + SHIFT_Y + 8.5, 6.5, dim ? C::dim : C::label, MONOF, 0);
            char sb[16]; std::snprintf(sb, sizeof sb, "%.2f\xC3\x97", factor(l));
            d_.text(sb, STRETCH_X + STRETCH_W - 4, y0 + SHIFT_Y + 8.5, 7.5, st ? C::text : (dim ? C::dim : C::label), MONOF, 2);
            if (l == 0) {
                d_.text("inharm fade", COL_X, y0 + FADE_Y + 8.5, 6.5, C::label, MONOF, 0);
                d_.box(FADE_X, y0 + FADE_Y, FADE_W, TAB_H, 1, C::well);
                d_.frame(FADE_X, y0 + FADE_Y, FADE_W, TAB_H, 1, C::track, 1, 1);
                char fb[16]; std::snprintf(fb, sizeof fb, "%d %%", (int)std::lround(fadeV));
                d_.text(fb, FADE_X + FADE_W - 4, y0 + FADE_Y + 8.5, 7.5, C::text, MONOF, 2);
            }
            laneBody(l);
        }
    }
    void laneBody(int l) {
        const Lane& L = lane[l];
        const double y0 = top(l), ly = LY(l);
        for (int i = 0; i < L.n; i++) d_.line(xOf(l, i), y0 + 6, xOf(l, i), ly, C::grid, 0.6);
        d_.line(X0, ly, X1, ly, C::second, 1.1);
        const int every = L.n <= 24 ? 1 : (L.n + 23) / 24;   // numbers thin out on a long line
        const double r = L.n <= 40 ? 2.2 : 1.4;
        for (int i = 0; i < L.n; i++) {
            d_.disc(xOf(l, i), ly, r, C::label);
            if (i % every == 0 || i == L.n - 1) d_.text(std::to_string(i + 1), xOf(l, i), ly + 10.5, 6.5, C::label, SANS, 1);
        }
        const std::vector<int> row = rows(l);
        if (L.mode == 1) {
            const std::vector<int> mk = marksOut(l);
            for (size_t i = 0; i + 1 < mk.size() && i < L.legs.size(); i++) {
                const double a = xOf(l, mk[i]), b = xOf(l, mk[i + 1]), q = (a + b) / 2;
                const double py = ly - 5, tagY = ly - 19.5 - LEVEL_DY * row[i], qy = 2 * tagY - py;
                d_.col(C::accent); d_.P->lineWidth(1); d_.P->newPath(); d_.P->moveTo(a, py);
                d_.P->curveTo(a + (q - a) * 2 / 3, py + (qy - py) * 2 / 3, b + (q - b) * 2 / 3, py + (qy - py) * 2 / 3, b, py);
                d_.P->stroke();
                tag(q, tagY, TIME_T[L.legs[i]]);
            }
            for (int m : mk) marker(l, xOf(l, m), nullptr);
            if (mk.size() < 2) d_.text("click commits to make a road", WX + 6, y0 + 9, 6.5, C::dim, MONOF, 0);
        } else if (L.mode == 2) {
            const std::vector<Step> st = stepsOut(l);
            for (size_t k = 0; k < st.size(); k++) {
                const Step& s = st[k];
                const std::string num = std::to_string(k + 1);
                if (s.b < 0) { marker(l, xOf(l, s.a), num.c_str()); continue; }
                const double a = xOf(l, s.a), b = xOf(l, s.b), dir = b > a ? 1 : -1, up = LEVEL_DY * row[k], y = ly - 12 - up;
                if (up > 0) { d_.line(a, ly - 5, a, y, C::accent, 0.8); d_.line(b, ly - 5, b, y, C::accent, 0.8); }
                d_.line(a, y, b, y, C::accent, 1.4);
                d_.line(b - 3 * dir, y - 2.5, b, y, C::accent, 1); d_.line(b - 3 * dir, y + 2.5, b, y, C::accent, 1);
                tag((a + b) / 2, ly - 21 - up, TIME_T[s.t]);
                marker(l, a, nullptr); marker(l, b, nullptr);
                d_.text(num, a - 6 * dir, y - 2, 6.5, C::text, SANS, 1);
            }
            if (st.empty()) d_.text("click a commit for a step, drag for a short road", WX + 6, y0 + 9, 6.5, C::dim, MONOF, 0);
        }
    }

    void live() {
        for (int l = 0; l < 2; l++) {
            const Lane& L = lane[l];
            const double y0 = top(l), ly = LY(l);
            // the cursor: where this line's sound comes from in Drag, and what the circles shape
            const double cx = xOf(l, L.cur);
            d_.col(C::accent); d_.P->newPath(); d_.P->moveTo(cx - 3.5, y0 + 2); d_.P->lineTo(cx + 3.5, y0 + 2); d_.P->lineTo(cx, y0 + 7); d_.P->closePath(); d_.P->fill();
            if (act_ == l && L.mode == 2 && press_ >= 0 && hover_ >= 0 && hover_ != press_) d_.line(xOf(l, press_), ly - 12, xOf(l, hover_), ly - 12, C::accent, 1.4, 0.6);
            for (double h : L.heads) {
                const double x = xOf(l, h);
                d_.line(x, y0 + 9, x, y0 + 62, C::text, 1.2);
                d_.disc(x, ly, 7, C::accent, 0.18);
                d_.disc(x, ly, 3, C::text);
            }
        }
        if (pop_ >= 0) {   // the list of times, over everything
            d_.box(popX_ - 1, popY_ - 1, POP_W + 2, 6 * POP_ROW + 2, 1, C::panel);
            d_.frame(popX_ - 1, popY_ - 1, POP_W + 2, 6 * POP_ROW + 2, 1, C::track, 1, 0.9);
            for (int i = 0; i < 6; i++) {
                const double y = popY_ + i * POP_ROW;
                if (i == popSel_) d_.box(popX_, y, POP_W, POP_ROW, 1, C::accent);
                d_.text(TIME_T[i], popX_ + POP_W / 2, y + 7.8, 6.5, i == popSel_ ? C::bg : (i == popCur_ ? C::text : C::label), MONOF, 1);
            }
        }
    }
};

}  // namespace shd
