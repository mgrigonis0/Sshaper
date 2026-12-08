// Sshaper display: the three memory lines (build 08a, mockup v21, the SEQUENCE page's body). The box is 392 x 142 at
// the device's (155, 27): the panel's left part under the header (sshaper.header.js above it, the TONE column on its
// right, sshaper.tone.js).
//
//   Three lanes: TIMBRE (the sound circle's commits), MOVEMENT (the movement circle's + and CALM) and AMP (its AMP arc
//   and CALM; agreed 12-08). One lane is in focus, tall (85 px); the other two are slim strips (21 px) under it that
//   show their points, marks and playheads; click a strip to bring it into focus (user 12-07: "too cramped").
//   The lane in focus: Drag / Road / Seq stacked at its left edge, under them its own ORDER (up, down, shuffle; user
//   12-07: each line its own), the shift bar under its marks with a stretch handle at both ends (user 12-07); no point
//   numbers (user 12-07, to clear space). The timbre lane holds the inharmonic fade ("fade 40 %", drag up / down).
//   While a circle is pulled, a dashed ghost point waits at the end of the line it will commit to (no hint words).
//   Drag: press and drag along the line: its cursor (where the sound / the movement / the drift comes from, and what
//         the circles shape).
//   Road: click commits to add markers in order (click a marker again to take it out); the road runs through them;
//         press and hold a connection's tag: a list of times (1/16 .. 2 bars), let go on one.
//   Seq:  click anywhere in the lane: a step that plays the nearest commit; drag from one commit to another: a step
//         that is a short road (its tag: its time); click a point step again, or a short road's line, to take it out.
//   The shift bar: drag it sideways to move every mark (one commit at a time); drag a handle at its end to stretch
//   around the other end (snapping to commits); double-click a handle: back to 1x.
//   Double-click the lane: clear its steps (Seq: anywhere but a time tag) or its road (Road: off the dots).
//   Live: a vertical line where each sounding note is on each lane; a small triangle at each cursor.
//
// in:  line <lane> <n> <cursor>, mode <lane> <0|1|2>, order <lane> <0|1|2>, heads <t m a  t m a ...>, fade <0..100>,
//      pulling <lane mask> (0: none), setroad <lane> <i t i t ... i>, setseq <lane> <a b t ...> (a saved set put back)
// out: Sink: cursor, road, seq (to sshaper~), mode, order, fade (to the hidden parameters), count (to the header)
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
    virtual void order(int, int) {}           // 08a: a lane's order part clicked (it echoes back as setOrder)
    virtual void fade(double v) = 0;          // the fade dragged: the Live parameter (it echoes back)
    virtual void count(int lane, int n) = 0;  // markers (Road) / steps (Seq) on a lane, for the header's status
    // a lane's road or steps about to be cleared by a double-click (05a: the wrapper keeps them for Undo); what was
    // published just before is what was there
    virtual void cleared(int) {}
};

class LineView {
public:
    static constexpr int NL = 3;
    static constexpr double W = 392, H = 142, PANEL_H = 138;
    static constexpr double COL_X = 8, COL_W = 34;                         // the lanes' left column (modes, ORDER)
    static constexpr double WX = 45, WW = 343;                             // the wells
    static constexpr double FOCUS_H = 85, STRIP_H = 21, STRIP_Y0 = 88, STRIP_DY = 24;
    static constexpr double X0 = 58, X1 = 348;                             // the focused line (room for the ghost)
    static constexpr double SX0 = 108, SX1 = 364;                          // a strip's line
    static constexpr double LYF = 64, TOPF = 14;                           // the focused line's y, its grid's top
    static constexpr double TAB_DY = 14.3, TAB_H = 13;
    static constexpr double ORD_Y = 57, ORD_H = 13;                        // ORDER's control
    static constexpr double BAR_DY = 9, BAR_H = 5, HANDLE_W = 7, HANDLE_H = 10;   // the shift bar under the line
    static constexpr double FADE_R = 384, FADE_Y = 9;                      // "fade 40 %" (timbre, top right of its well)
    static constexpr int ROAD_DEFAULT = 4, SEQ_DEFAULT = 2;   // HAND-PICKED: a road leg starts at 1 bar, a short road at 1/4
    static constexpr int STRETCH_MIN = 2;                     // agreed (12-04): from 1/2x, in quarters (4 = 1x); the most:
                                                              // until the far end reaches the line's end (user, 04f)

    struct Lane {
        int n = 1, mode = 0, order = 0;
        double cur = 0;
        std::vector<int> marks, legs;   // as placed (before the stretch)
        std::vector<Step> steps;
        int stretch = 4;                // quarters: 4 = 1x
        bool fromRight = false;         // 08a: stretched by its left handle (around its rightmost point)
        std::vector<double> heads;
    };
    Lane lane[NL];
    int focus = 0;
    int pulling = 0;                    // the lanes a pull would commit to (bits), for the ghost point
    double fadeV = 40;
    unsigned backVersion = 1;

    explicit LineView(LineSink* s) : sink_(s) {}

    // ---- where the lanes are: the focused one on top, the others as strips in their own order
    int slot(int l) const { if (l == focus) return 0; int k = 1; for (int i = 0; i < l; i++) if (i != focus) k++; return k; }
    int laneAtSlot(int k) const { for (int l = 0; l < NL; l++) if (slot(l) == k) return l; return 0; }
    double top(int l) const { const int k = slot(l); return k == 0 ? 0 : STRIP_Y0 + (k - 1) * STRIP_DY; }
    double height(int l) const { return l == focus ? FOCUS_H : STRIP_H; }
    double LY(int l) const { return l == focus ? LYF : top(l) + STRIP_H / 2; }
    double x0(int l) const { return l == focus ? X0 : SX0; }
    double x1(int l) const { return l == focus ? X1 : SX1; }
    double xOf(int l, double p) const { const int n = lane[l].n; return n <= 1 ? (x0(l) + x1(l)) / 2 : x0(l) + (x1(l) - x0(l)) * p / (n - 1); }
    double pOf(int l, double x) const { const int n = lane[l].n; return n <= 1 ? 0 : std::max(0.0, std::min((double)n - 1, (x - x0(l)) / (x1(l) - x0(l)) * (n - 1))); }
    double step(int l) const { const int n = lane[l].n; return n <= 1 ? 30 : (x1(l) - x0(l)) / (n - 1); }
    // the ghost point: one step past the line's last point (at most 30 px, inside the well)
    double ghostX(int l) const { return l == focus ? std::min(X1 + std::min(30.0, step(l)), WX + WW - 8) : SX1 + 8; }

    // ---- what is played: the placed marks after the stretch (around the leftmost, or the rightmost), snapped to commits
    double factor(int l) const { return lane[l].stretch / 4.0; }
    void span(int l, int& a, int& b) const {   // the placed points' first and last commit
        const Lane& L = lane[l];
        a = 1 << 30; b = -1;
        auto see = [&](int p) { if (p >= 0) { a = std::min(a, p); b = std::max(b, p); } };
        if (L.mode == 2) for (const Step& s : L.steps) { see(s.a); see(s.b); }
        else for (int m : L.marks) see(m);
    }
    // the most a lane's road or sequence may stretch (quarters): its far point onto the line's end
    int stretchMax(int l) const {
        int a, b; span(l, a, b);
        if (b <= a) return 4;
        const double room = lane[l].fromRight ? (double)b : (double)(lane[l].n - 1 - a);
        return std::max(4, (int)std::floor(4.0 * room / (b - a) + 1e-9));
    }
    int anchor(int l) const { int a, b; span(l, a, b); if (b < 0) return 0; return lane[l].fromRight ? b : a; }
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
    bool hasPoints(int l) const { return lane[l].mode == 1 ? !lane[l].marks.empty() : (lane[l].mode == 2 && !lane[l].steps.empty()); }
    // the shift bar (focused lane, Road / Seq with points): x from .. to, y
    bool bar(double& xa, double& xb, double& by) const {
        const int l = focus;
        if (lane[l].mode == 0 || !hasPoints(l)) return false;
        int a = 1 << 30, b = -1;
        if (lane[l].mode == 1) for (int m : marksOut(l)) { a = std::min(a, m); b = std::max(b, m); }
        else for (const Step& s : stepsOut(l)) { a = std::min(a, s.a); b = std::max(b, s.a); if (s.b >= 0) { a = std::min(a, s.b); b = std::max(b, s.b); } }
        xa = xOf(l, a) - 6; xb = xOf(l, b) + 6; by = LYF + BAR_DY;
        return true;
    }

    // ---- in
    void setLine(int l, int count, double cursor) {
        if (l < 0 || l >= NL) return;
        count = std::max(1, count);
        Lane& L = lane[l];
        const bool trimmed = trim(l, count);
        if (count != L.n || trimmed) backVersion++;
        L.n = count; L.cur = cursor;
        if (trimmed) publish(l);
    }
    void setMode(int l, int m) { if (l < 0 || l >= NL) return; Lane& L = lane[l]; if (m != L.mode) { L.mode = std::max(0, std::min(2, m)); backVersion++; publishCount(l); } }
    void setOrder(int l, int o) { if (l < 0 || l >= NL) return; o = std::max(0, std::min(2, o)); if (o != lane[l].order) { lane[l].order = o; backVersion++; } }
    void setPulling(int mask) { if (mask != pulling) { pulling = mask; backVersion++; } }
    void setHeads(const std::vector<double>& h) {   // triples: timbre, movement, AMP
        for (Lane& L : lane) L.heads.clear();
        for (size_t i = 0; i + 3 <= h.size(); i += 3) for (int l = 0; l < NL; l++) lane[l].heads.push_back(h[i + l]);
    }
    void setFade(double v) { if (std::fabs(v - fadeV) > 1e-9) { fadeV = v; backVersion++; } }
    void setRoad(int l, const std::vector<int>& marks, const std::vector<int>& legs) {
        if (l < 0 || l >= NL) return;
        lane[l].marks = marks; lane[l].legs = legs; lane[l].stretch = 4; lane[l].fromRight = false;
        while (lane[l].legs.size() + 1 < lane[l].marks.size()) lane[l].legs.push_back(ROAD_DEFAULT);
        backVersion++; publishCount(l);
    }
    void setSeq(int l, const std::vector<Step>& steps) {
        if (l < 0 || l >= NL) return;
        lane[l].steps = steps; lane[l].stretch = 4; lane[l].fromRight = false; backVersion++; publishCount(l);
    }

    // ---- the left column's controls (the focused lane)
    static double tabY(int i) { return i * TAB_DY; }
    static double ordX(int k) { return COL_X + k * COL_W / 3; }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y) {
        for (int k = 1; k < NL; k++) {   // a strip: bring it into focus
            const int l = laneAtSlot(k);
            if (y >= top(l) && y < top(l) + STRIP_H && x >= COL_X - 2 && x < WX + WW + 2) { focus = l; backVersion++; press_ = hover_ = act_ = -1; return true; }
        }
        const int l = focus;
        Lane& L = lane[l];
        if (y >= FOCUS_H + 2) return false;
        for (int i = 0; i < 3; i++)
            if (in(x, y, COL_X, tabY(i), COL_W, TAB_H)) { if (sink_) sink_->mode(l, i); return false; }   // (echoes back)
        for (int k = 0; k < 3; k++)
            if (x >= ordX(k) && x < ordX(k) + COL_W / 3 && y >= ORD_Y - 2 && y < ORD_Y + ORD_H + 2) { if (sink_) sink_->order(l, k); return false; }
        if (l == 0 && x >= FADE_R - 44 && x <= FADE_R + 2 && y >= FADE_Y - 9 && y <= FADE_Y + 3) { grab_ = FADE; grabY_ = y; grabV_ = fadeV; return true; }
        double xa, xb, by;
        if (bar(xa, xb, by)) {
            if (y >= by - 4 && y <= by + BAR_H + 4) {
                const bool right = std::fabs(x - (xb + 2.5)) <= 5, left = std::fabs(x - (xa - 2.5)) <= 5;
                if (right || left) {   // a stretch handle: around the other end
                    if (L.fromRight != left && L.stretch != 4) bake(l);
                    L.fromRight = left;
                    grab_ = STRETCH; grabX_ = x; grabV_ = L.stretch; grabLane_ = l;
                    int a, b; span(l, a, b); grabA_ = a; grabB_ = b;
                    return true;
                }
                if (x > xa && x < xb) {   // the bar: shift
                    bake(l);
                    grab_ = SHIFT; grabX_ = x; grabLane_ = l; shift0_ = Snap{l, L.marks, L.legs, L.steps, L.stretch, L.fromRight}; shifted_ = 0;
                    return true;
                }
            }
        }
        if (x < WX || x > WX + WW || y < 0 || y > FOCUS_H) return false;
        press_ = -1; hover_ = -1; act_ = l;
        prePrev_ = pre_; pre_ = Snap{l, L.marks, L.legs, L.steps, L.stretch, L.fromRight};   // (a double-click's first press)
        if (L.mode == 0) { dragging_ = true; L.cur = pOf(l, x); if (sink_) sink_->cursor(l, L.cur); return true; }
        const int tag = tagAt(l, x, y);
        if (tag >= 0) {   // press and hold a tag: the list of times opens; let go on the one you want (user, 12-03)
            double tx, ty; tagPos(l, tag, tx, ty);
            pop_ = tag; popLane_ = l;
            popSel_ = popCur_ = L.mode == 1 ? L.legs[tag] : L.steps[tag].t;
            popX_ = std::max(WX + 2, std::min(WX + WW - 2 - POP_W, tx - POP_W / 2));
            popY_ = std::max(2.0, std::min(H - 2 - 6 * POP_ROW, ty - 1.5 - POP_ROW * (popCur_ + 0.5)));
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
        if (grab_ == STRETCH) {   // the handle follows the mouse: the far end lands on the nearest commit
            Lane& L = lane[grabLane_];
            if (grabB_ <= grabA_) return false;
            const double p = pOf(grabLane_, x);
            const double f = L.fromRight ? (grabB_ - p) / (grabB_ - grabA_) : (p - grabA_) / (grabB_ - grabA_);
            const int v = std::max(STRETCH_MIN, std::min(stretchMax(grabLane_), (int)std::lround(f * 4)));
            if (v != L.stretch) { L.stretch = v; publish(grabLane_); return true; }
            return false;
        }
        if (grab_ == SHIFT) {   // one commit per step dragged, as long as every point stays on the line
            Lane& L = lane[grabLane_];
            const int k = (int)std::lround((x - grabX_) / step(grabLane_));
            if (k == shifted_) return false;
            L.marks = shift0_.marks; L.steps = shift0_.steps;
            int a, b; span(grabLane_, a, b);
            const int kk = std::max(-a, std::min(L.n - 1 - b, k));
            for (int& m : L.marks) m += kk;
            for (Step& s : L.steps) { s.a += kk; if (s.b >= 0) s.b += kk; }
            shifted_ = k;
            publish(grabLane_);
            return true;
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
        const int l = focus;
        Lane& L = lane[l];
        if (y > FOCUS_H) return false;
        double xa, xb, by;
        if (bar(xa, xb, by) && y >= by - 4 && y <= by + BAR_H + 4 && (std::fabs(x - (xb + 2.5)) <= 5 || std::fabs(x - (xa - 2.5)) <= 5)) {
            if (L.stretch != 4) { L.stretch = 4; publish(l); }
            return true;
        }
        if (x < WX || x > WX + WW || tagAt(l, x, y) >= 0) return false;
        if (L.mode == 1 && dotAt(l, x) >= 0) return false;   // (Seq: anywhere in the lane; the first click's step goes too)
        if ((L.mode == 1 && !L.marks.empty()) || (L.mode == 2 && !L.steps.empty())) {
            // Undo brings back what was there before the double-click's first press (its step or marker aside)
            if (prePrev_.l == l) { L.marks = prePrev_.marks; L.legs = prePrev_.legs; L.steps = prePrev_.steps; L.stretch = prePrev_.stretch; L.fromRight = prePrev_.fromRight; publish(l); }
            pre_.l = prePrev_.l = -1;
            if (sink_ && (L.mode == 1 ? !L.marks.empty() : !L.steps.empty())) sink_->cleared(l);
            if (L.mode == 1) { L.marks.clear(); L.legs.clear(); } else L.steps.clear();
            L.stretch = 4; L.fromRight = false; publish(l);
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
        if (l != focus) return false;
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
    struct Snap { int l = -1; std::vector<int> marks, legs; std::vector<Step> steps; int stretch = 4; bool fromRight = false; };
    Snap pre_, prePrev_;   // the lane as it was at the last two presses (a double-click clear keeps the first)
    Snap shift0_;          // the lane as the shift bar was grabbed
    int shifted_ = 0;
    enum { NONE, STRETCH, SHIFT, FADE } grab_ = NONE;
    int grabLane_ = 0, grabA_ = 0, grabB_ = 0;
    double grabX_ = 0, grabY_ = 0, grabV_ = 0;
    int pop_ = -1, popLane_ = 0, popSel_ = -1, popCur_ = -1;
    double popX_ = 0, popY_ = 0;
    static constexpr double POP_W = 40, POP_ROW = 11;   // HAND-PICKED: the tags' 10 px boxes, 1 px apart

    static bool in(double x, double y, double rx, double ry, double rw, double rh) { return x >= rx - 1 && x < rx + rw + 1 && y >= ry - 1 && y < ry + rh + 1; }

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
        d_.box(x - w / 2, y - 6.5, w, 10, 0, C::well);
        d_.frame(x - w / 2, y - 6.5, w, 10, 0, C::track, 1, 0.9);
        d_.text(t, x, y + 1, 6.5, C::label, MONOF, 1);
    }
    void marker(double x, double y, double r, double w) { d_.ring(x, y, r, C::accent, w); }
    void button(double x, double y, double w, double h, const char* t, bool on) {
        if (on) { d_.box(x, y, w, h, 0, C::accent); d_.text(t, x + w / 2, y + h / 2 + 2.6, 7.5, C::bg, BOLDF, 1); return; }
        d_.frame(x, y, w, h, 0, C::track, 1, 1);
        d_.text(t, x + w / 2, y + h / 2 + 2.6, 7.5, C::label, SANS, 1);
    }
    // ORDER (mockup v19-v21): a small label and one square three-part control; the chosen part tinted, its word under it
    void orderControl(int o) {
        static const char* OW[3] = {"up", "down", "random"};
        const double ox = COL_X, oy = ORD_Y, ow = COL_W, oh = ORD_H, sw = ow / 3;
        d_.line(ox + 3, 45.5, ox + ow - 3, 45.5, C::divider, 0.8);
        d_.text("ORDER", ox + ow / 2, 53, 6, C::label, SANS, 1, 1, 0.6);
        d_.box(ox, oy, ow, oh, 0, C::well);
        d_.frame(ox, oy, ow, oh, 0, C::track, 1, 0.8);
        for (int k = 1; k < 3; k++) d_.line(ox + k * sw, oy + 2.5, ox + k * sw, oy + oh - 2.5, C::divider, 0.8);
        d_.box(ox + o * sw + 1, oy + 1.5, sw - 2, oh - 3, 0, C::accent, 0.22);
        for (int k = 0; k < 3; k++) {
            const double cx = ox + k * sw + sw / 2, cy = oy + oh / 2;
            const Col& c = k == o ? C::accent : C::label;
            d_.col(c); d_.P->lineWidth(1); d_.P->newPath();
            if (k < 2) {
                const double s = k ? -1 : 1;   // up, or turned over: down
                d_.P->moveTo(cx, cy + 3 * s); d_.P->lineTo(cx, cy - 3 * s);
                d_.P->moveTo(cx - 2.2, cy - 0.8 * s); d_.P->lineTo(cx, cy - 3.2 * s); d_.P->lineTo(cx + 2.2, cy - 0.8 * s);
            } else {   // shuffle: two crossing curves with heads
                d_.P->lineWidth(0.9);
                d_.P->moveTo(cx - 2.6, cy - 1.8); d_.P->curveTo(cx - 0.8, cy - 1.8, cx + 0.4, cy + 1.8, cx + 2.6, cy + 1.8);
                d_.P->moveTo(cx - 2.6, cy + 1.8); d_.P->curveTo(cx - 0.8, cy + 1.8, cx + 0.4, cy - 1.8, cx + 2.6, cy - 1.8);
                d_.P->moveTo(cx + 1.4, cy - 2.9); d_.P->lineTo(cx + 2.7, cy - 1.8); d_.P->lineTo(cx + 1.4, cy - 0.7);
                d_.P->moveTo(cx + 1.4, cy + 0.7); d_.P->lineTo(cx + 2.7, cy + 1.8); d_.P->lineTo(cx + 1.4, cy + 2.9);
            }
            d_.P->stroke();
        }
        d_.text(OW[o], ox + ow / 2, oy + oh + 8, 6, C::label, SANS, 1);
    }

    static const char* laneName(int l) { static const char* N[NL] = {"TIMBRE", "MOVEMENT", "AMP"}; return N[l]; }

    void back() {
        d_.box(0, 0, W, H, 0, C::bg);
        d_.box(0, 0, W, PANEL_H, 0, C::panel);   // (the panel continues from the header above and into TONE on the right)
        static const char* TABS[3] = {"Drag", "Road", "Seq"};
        for (int l = 0; l < NL; l++) {
            const Lane& L = lane[l];
            const double y0 = top(l), h = height(l);
            d_.box(WX, y0, WW, h, 1, C::well);
            if (l == focus) {
                for (int i = 0; i < 3; i++) button(COL_X, tabY(i), COL_W, TAB_H, TABS[i], i == L.mode);
                orderControl(L.order);
                d_.text(laneName(l), WX + 4, y0 + 9, 6.8, C::text, BOLDF, 0, 1, 0.25);
                if (l == 0) {
                    char fb[24]; std::snprintf(fb, sizeof fb, "fade %d %%", (int)std::lround(fadeV));
                    d_.text(fb, FADE_R, FADE_Y, 6.5, grab_ == FADE ? C::text : C::label, MONOF, 2);
                }
                focusBody(l);
            } else {
                d_.frame(COL_X, y0, COL_W, h, 0, C::track, 1, 1);
                d_.text(TABS[L.mode], COL_X + COL_W / 2, y0 + h / 2 + 2.6, 7.5, C::label, SANS, 1);
                d_.text(laneName(l), WX + 4, y0 + h / 2 + 2.4, 6.8, C::label, BOLDF, 0, 1, 0.25);
                stripBody(l);
            }
        }
    }
    void ghost(int l) {
        if (!(pulling >> l & 1)) return;
        const double gx = ghostX(l), gy = LY(l), r = l == focus ? 3.6 : 3;
        d_.P->dash(1.5, 1.2); d_.ring(gx, gy, r, C::accent, 1); d_.P->dash(0, 0);
    }
    void stripBody(int l) {
        const Lane& L = lane[l];
        const double ly = LY(l);
        d_.line(SX0, ly, SX1, ly, C::track, 1);
        const double r = L.n <= 60 ? 1.6 : 1;
        for (int i = 0; i < L.n; i++) d_.disc(xOf(l, i), ly, r, C::label);
        if (L.mode == 1) for (int m : marksOut(l)) marker(xOf(l, m), ly, 3.2, 1);
        if (L.mode == 2) for (const Step& s : stepsOut(l)) { marker(xOf(l, s.a), ly, 3.2, 1); if (s.b >= 0) { marker(xOf(l, s.b), ly, 3.2, 1); d_.line(xOf(l, s.a), ly - 5, xOf(l, s.b), ly - 5, C::accent, 1); } }
        ghost(l);
        // the chevron: click to open
        const double cx = WX + WW - 12;
        d_.col(C::label); d_.P->lineWidth(0.9); d_.P->newPath(); d_.P->moveTo(cx, ly - 1.5); d_.P->lineTo(cx + 3, ly + 1.5); d_.P->lineTo(cx + 6, ly - 1.5); d_.P->stroke();
    }
    void focusBody(int l) {
        const Lane& L = lane[l];
        const double ly = LYF;
        for (int i = 0; i < L.n; i++) d_.line(xOf(l, i), TOPF, xOf(l, i), ly, C::grid, 0.6);
        d_.line(X0, ly, X1, ly, C::second, 1.1);
        const double r = L.n <= 40 ? 2.2 : 1.4;
        for (int i = 0; i < L.n; i++) d_.disc(xOf(l, i), ly, r, C::label);
        const std::vector<int> row = rows(l);
        const double hintX = WX + 4 + 6.8 * 0.62 * std::strlen(laneName(l)) + 10;
        if (L.mode == 1) {
            const std::vector<int> mk = marksOut(l);
            for (size_t i = 0; i + 1 < mk.size() && i < L.legs.size(); i++) {
                const double a = xOf(l, mk[i]), b = xOf(l, mk[i + 1]);
                const double ty = ly - 19.5 - LEVEL_DY * row[i];
                d_.col(C::accent, 0.8); d_.P->lineWidth(0.9); d_.P->newPath();
                d_.P->moveTo(a, ly - 5); d_.P->lineTo(a, ty); d_.P->lineTo(b, ty); d_.P->lineTo(b, ly - 5); d_.P->stroke();
                tag((a + b) / 2, ty, TIME_T[L.legs[i]]);
            }
            for (int m : mk) marker(xOf(l, m), ly, 4.5, 1.3);
            if (mk.size() < 2) d_.text("click commits to make a road", hintX, 9, 6.5, C::dim, MONOF, 0);
        } else if (L.mode == 2) {
            const std::vector<Step> st = stepsOut(l);
            for (size_t k = 0; k < st.size(); k++) {
                const Step& s = st[k];
                if (s.b < 0) { marker(xOf(l, s.a), ly, 4.5, 1.3); continue; }
                const double a = xOf(l, s.a), b = xOf(l, s.b), dir = b > a ? 1 : -1, up = LEVEL_DY * row[k], y = ly - 12 - up;
                if (up > 0) { d_.line(a, ly - 5, a, y, C::accent, 0.8); d_.line(b, ly - 5, b, y, C::accent, 0.8); }
                d_.line(a, y, b, y, C::accent, 1.4);
                d_.line(b - 3 * dir, y - 2.5, b, y, C::accent, 1); d_.line(b - 3 * dir, y + 2.5, b, y, C::accent, 1);
                tag((a + b) / 2, ly - 21 - up, TIME_T[s.t]);
                marker(a, ly, 4.5, 1.3); marker(b, ly, 4.5, 1.3);
            }
            if (st.empty()) d_.text("click a commit for a step, drag for a short road", hintX, 9, 6.5, C::dim, MONOF, 0);
        }
        ghost(l);
        double xa, xb, by;
        if (bar(xa, xb, by)) {   // the shift bar, its two stretch handles, the stretch
            const bool st = L.stretch != 4;
            d_.box(xa, by, xb - xa, BAR_H, 0, C::accent, 0.25);
            const double m = (xa + xb) / 2;
            if (xb - xa > 24) {
                d_.line(m - 6, by + 2.5, m + 6, by + 2.5, C::text, 0.8);
                d_.col(C::text); d_.P->newPath(); d_.P->moveTo(m - 8, by + 2.5); d_.P->lineTo(m - 6, by + 0.9); d_.P->lineTo(m - 6, by + 4.1); d_.P->closePath(); d_.P->fill();
                d_.P->newPath(); d_.P->moveTo(m + 8, by + 2.5); d_.P->lineTo(m + 6, by + 0.9); d_.P->lineTo(m + 6, by + 4.1); d_.P->closePath(); d_.P->fill();
            }
            for (double hx : {xb - 1, xa - HANDLE_W + 1}) {
                d_.box(hx, by - 2.5, HANDLE_W, HANDLE_H, 0, C::text);
                d_.line(hx + 2.5, by, hx + 2.5, by + 5, C::bg, 0.6); d_.line(hx + 4.5, by, hx + 4.5, by + 5, C::bg, 0.6);
            }
            char sb[16]; std::snprintf(sb, sizeof sb, "%.2f\xC3\x97", factor(l));
            const double tx = std::min(xb + 9, WX + WW - 26);
            d_.text(sb, tx, by + 5, 6.5, st ? C::text : C::label, MONOF, 0);
        }
    }

    void live() {
        for (int l = 0; l < NL; l++) {
            const Lane& L = lane[l];
            const double y0 = top(l), ly = LY(l), f = l == focus;
            // the cursor: where this line's sound comes from in Drag, and what the circles shape
            const double cx = xOf(l, L.cur);
            d_.col(C::accent); d_.P->newPath(); d_.P->moveTo(cx - 3, y0 + 1.5); d_.P->lineTo(cx + 3, y0 + 1.5); d_.P->lineTo(cx, y0 + 5.5); d_.P->closePath(); d_.P->fill();
            if (f && act_ == l && L.mode == 2 && press_ >= 0 && hover_ >= 0 && hover_ != press_) d_.line(xOf(l, press_), ly - 12, xOf(l, hover_), ly - 12, C::accent, 1.4, 0.6);
            for (double hd : L.heads) {
                const double x = xOf(l, hd);
                if (f) {
                    d_.line(x, TOPF, x, ly + 4, C::text, 1.2);
                    d_.disc(x, ly, 6.5, C::accent, 0.18);
                    d_.disc(x, ly, 2.8, C::text);
                } else d_.line(x, y0 + 3, x, y0 + STRIP_H - 3, C::text, 1);
            }
        }
        if (pop_ >= 0) {   // the list of times, over everything
            d_.box(popX_ - 1, popY_ - 1, POP_W + 2, 6 * POP_ROW + 2, 0, C::panel);
            d_.frame(popX_ - 1, popY_ - 1, POP_W + 2, 6 * POP_ROW + 2, 0, C::track, 1, 0.9);
            for (int i = 0; i < 6; i++) {
                const double y = popY_ + i * POP_ROW;
                if (i == popSel_) d_.box(popX_, y, POP_W, POP_ROW, 0, C::accent);
                d_.text(TIME_T[i], popX_ + POP_W / 2, y + 7.8, 6.5, i == popSel_ ? C::bg : (i == popCur_ ? C::text : C::label), MONOF, 1);
            }
        }
    }
};

}  // namespace shd
