// Sshaper display: the memory line (mockup v04, the MEMORY panel's upper part). The box is 352 x 114 at the device's
// (155, 0): the background margin, the panel's top (title, the mode tabs' place, the header) and the well.
//
//   Every commit is a dot, evenly spaced, numbered from 1; "latest" under the last one.
//   Drag: press and drag along the line: the cursor (where the sound comes from, and what the circles shape).
//   Road: click commits to add markers in order (click a marker again to take it out); the road runs through them;
//         click a connection's tag to step its time (1/16 .. 2 bars).
//   Seq:  click a commit: a step that plays that point; drag from one commit to another: a step that is a short road
//         (its tag: its time); click a point step again to take it out.
//   Double-click an empty part of the well: clear this mode's road or steps.
//   Live: a vertical line where each sounding note is; a small triangle at the cursor.
//
// in:  line <n> <cursor>, mode <0|1|2>, heads <p...> (sounding notes' positions)
// out: Sink::cursor(p), Sink::road(...), Sink::seq(...)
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
    virtual void cursor(double p) = 0;
    virtual void road(const std::vector<int>& marks, const std::vector<int>& legs) = 0;
    virtual void seq(const std::vector<Step>& steps) = 0;
    virtual void mode(int m) = 0;   // a tab clicked: the Live parameter (it echoes back as setMode)
};

class LineView {
public:
    static constexpr double W = 352, H = 114;
    static constexpr double WX = 8, WY = 27, WW = 336, WH = 86, LY = WY + 56, X0 = WX + 16, X1 = WX + WW - 16;
    static constexpr double TAB_X = 90, TAB_Y = 9, TAB_W = 32, TAB_DX = 36, TAB_H = 13;   // Drag | Road | Seq
    static constexpr int ROAD_DEFAULT = 4, SEQ_DEFAULT = 2;   // HAND-PICKED: a road leg starts at 1 bar, a short road at 1/4

    int n = 1, mode = 0;
    double cur = 0;
    std::vector<int> marks, legs;
    std::vector<Step> steps;
    std::vector<double> heads;
    unsigned backVersion = 1;

    explicit LineView(LineSink* s) : sink_(s) {}

    double xOf(double p) const { return n <= 1 ? (X0 + X1) / 2 : X0 + (X1 - X0) * p / (n - 1); }
    double pOf(double x) const { return n <= 1 ? 0 : std::max(0.0, std::min((double)n - 1, (x - X0) / (X1 - X0) * (n - 1))); }

    // ---- in
    void setLine(int count, double cursor) {
        count = std::max(1, count);
        const bool trimmed = trim(count);
        if (count != n || trimmed) backVersion++;
        n = count; cur = cursor;
        if (trimmed && sink_) { sink_->road(marks, legs); sink_->seq(steps); }
    }
    void setMode(int m) { if (m != mode) { mode = std::max(0, std::min(2, m)); backVersion++; } }
    void setHeads(const std::vector<double>& h) { heads = h; }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y) {
        for (int i = 0; i < 3; i++)
            if (x >= TAB_X + i * TAB_DX - 2 && x < TAB_X + i * TAB_DX + TAB_W + 2 && y >= TAB_Y - 3 && y < TAB_Y + TAB_H + 3) {
                if (sink_) sink_->mode(i);
                return false;   // (the parameter echoes back: setMode repaints)
            }
        if (x < WX || x > WX + WW || y < WY || y > WY + WH) return false;
        press_ = -1; hover_ = -1;
        if (mode == 0) { dragging_ = true; cur = pOf(x); if (sink_) sink_->cursor(cur); return true; }
        const int tag = tagAt(x, y);
        if (tag >= 0) {   // press and hold a tag: the list of times opens; let go on the one you want (user, 12-03)
            double tx, ty; tagPos(tag, tx, ty);
            pop_ = tag;
            popSel_ = popCur_ = mode == 1 ? legs[tag] : steps[tag].t;
            popX_ = std::max(WX + 2, std::min(WX + WW - 2 - POP_W, tx - POP_W / 2));
            popY_ = std::max(WY + 2, std::min(WY + WH - 2 - 6 * POP_ROW, ty - 1.5 - POP_ROW * (popCur_ + 0.5)));
            return true;
        }
        if (mode == 2) {   // a click on a short road's line takes it out (user, 12-03)
            const int k = lineAt(x, y);
            if (k >= 0) { steps.erase(steps.begin() + k); if (sink_) sink_->seq(steps); backVersion++; return true; }
        }
        // Seq (user, 12-04: drawing failed when a press or a release missed a commit by a few px): a press anywhere in
        // the line's band (the dots and their numbers) picks the nearest commit, and a drag anywhere follows the
        // nearest; the rest of the well stays empty space (a double-click there clears)
        const int d = mode == 2 ? (std::fabs(y - LY) <= SEQ_BAND ? nearest(x) : -1) : dotAt(x);
        if (d < 0) return false;
        if (mode == 1) {
            auto it = std::find(marks.begin(), marks.end(), d);
            if (it != marks.end()) {
                const int i = (int)(it - marks.begin());
                marks.erase(it);
                if (!legs.empty()) legs.erase(legs.begin() + std::min(i, (int)legs.size() - 1));
            } else {
                if (!marks.empty()) legs.push_back(ROAD_DEFAULT);
                marks.push_back(d);
            }
            if (sink_) sink_->road(marks, legs);
            backVersion++;
            return true;
        }
        press_ = d; hover_ = d;   // seq: a click or a drag to another commit, decided on release
        return true;
    }
    bool mouseDrag(double x, double y) {
        if (pop_ >= 0) {
            int s = -1;
            if (x >= popX_ && x <= popX_ + POP_W && y >= popY_ && y < popY_ + 6 * POP_ROW) s = (int)((y - popY_) / POP_ROW);
            if (s != popSel_) { popSel_ = s; return true; }
            return false;
        }
        if (mode == 0 && dragging_) { cur = pOf(x); if (sink_) sink_->cursor(cur); return true; }
        if (mode == 2 && press_ >= 0) { const int h = nearest(x); if (h != hover_) { hover_ = h; return true; } }
        return false;
    }
    bool mouseUp() {
        dragging_ = false;
        if (pop_ >= 0) {   // let go on an item: that time; let go outside the list: no change
            const int t = pop_, s = popSel_;
            pop_ = -1;
            if (s >= 0 && s != popCur_) {
                if (mode == 1 && t < (int)legs.size()) { legs[t] = s; if (sink_) sink_->road(marks, legs); }
                else if (mode == 2 && t < (int)steps.size()) { steps[t].t = s; if (sink_) sink_->seq(steps); }
                backVersion++;
            }
            return true;
        }
        if (mode != 2 || press_ < 0) return false;
        const int a = press_, b = hover_;
        press_ = -1; hover_ = -1;
        if (b >= 0 && b != a) steps.push_back({a, b, SEQ_DEFAULT});
        else {
            auto it = std::find_if(steps.begin(), steps.end(), [&](const Step& s) { return s.b < 0 && s.a == a; });
            if (it != steps.end()) steps.erase(it); else steps.push_back({a, -1, SEQ_DEFAULT});
        }
        if (sink_) sink_->seq(steps);
        backVersion++;
        return true;
    }
    bool doubleClick(double x, double y) {
        if (x < WX || x > WX + WW || y < WY || y > WY + WH || tagAt(x, y) >= 0) return false;
        if (mode == 2 ? std::fabs(y - LY) <= SEQ_BAND : dotAt(x) >= 0) return false;
        if (mode == 1 && !marks.empty()) { marks.clear(); legs.clear(); if (sink_) sink_->road(marks, legs); backVersion++; return true; }
        if (mode == 2 && !steps.empty()) { steps.clear(); if (sink_) sink_->seq(steps); backVersion++; return true; }
        return false;
    }

    void paintBack(Painter& p) { d_.P = &p; back(); d_.P = nullptr; }
    void paintTop(Painter& p) { d_.P = &p; top(); d_.P = nullptr; }
    void paint(Painter& p) { paintBack(p); paintTop(p); }

private:
    LineSink* sink_;
    Draw d_;
    bool dragging_ = false;
    int press_ = -1, hover_ = -1;
    // the open list of times: the tag it belongs to (-1: closed), the item under the mouse (-1: none), the tag's time
    int pop_ = -1, popSel_ = -1, popCur_ = -1;
    double popX_ = 0, popY_ = 0;
    static constexpr double POP_W = 40, POP_ROW = 11;   // HAND-PICKED: the tags' 10 px boxes, 1 px apart

    // the short road (seq) whose line is under the mouse, -1: none
    int lineAt(double x, double y) const {
        const std::vector<int> row = rows();
        for (int k = (int)steps.size() - 1; k >= 0; k--) {
            const Step& s = steps[k];
            if (s.b < 0) continue;
            const double a = xOf(s.a), b = xOf(s.b), yl = LY - 12 - LEVEL_DY * row[k];
            if (x > std::min(a, b) + 5 && x < std::max(a, b) - 5 && std::fabs(y - yl) <= 3.5) return k;
        }
        return -1;
    }

    bool trim(int count) {
        bool changed = false;
        for (size_t i = 0; i < marks.size();) {
            if (marks[i] >= count) { marks.erase(marks.begin() + i); if (!legs.empty()) legs.erase(legs.begin() + std::min(i, legs.size() - 1)); changed = true; }
            else i++;
        }
        const size_t before = steps.size();
        steps.erase(std::remove_if(steps.begin(), steps.end(), [&](const Step& s) { return s.a >= count || s.b >= count; }), steps.end());
        return changed || steps.size() != before;
    }
    static constexpr double SEQ_BAND = 18;   // HAND-PICKED: from the short roads' line (LY - 12) to below the numbers
    int nearest(double x) const { return (int)std::lround(pOf(x)); }
    int dotAt(double x) const {
        int best = -1; double bd = 7;   // HAND-PICKED: 7 px either side picks a commit
        for (int i = 0; i < n; i++) { const double dd = std::fabs(xOf(i) - x); if (dd < bd) { bd = dd; best = i; } }
        return best;
    }
public:   // (the tests read where the tags are)
    static double tagW(const char* t) { return std::strlen(t) * 4.3 + 7; }
    static constexpr double LEVEL_DY = 11;   // HAND-PICKED: a tag box is 10 px tall, 1 px apart
    static constexpr int LEVELS = 3;         // HAND-PICKED: three rows fit between the line and the status text
    // each road leg's (or short road's) row: the lowest row where its tag and its span clear every earlier one's, so a
    // leg going back over another (e.g. 2 -> 9 -> 5) is drawn higher instead of on top of it (user, 12-03)
    std::vector<int> rows() const {
        std::vector<int> row;
        std::vector<double> lo, hi;
        const int count = mode == 1 ? (int)legs.size() : (mode == 2 ? (int)steps.size() : 0);
        for (int i = 0; i < count; i++) {
            double a, b; const char* t;
            if (mode == 1) { a = xOf(marks[i]); b = xOf(marks[i + 1]); t = TIME_T[legs[i]]; }
            else if (steps[i].b >= 0) { a = xOf(steps[i].a); b = xOf(steps[i].b); t = TIME_T[steps[i].t]; }
            else { row.push_back(0); lo.push_back(1e9); hi.push_back(-1e9); continue; }
            const double w = tagW(t) / 2 + 2, q = (a + b) / 2;
            // a leg's arc meets its neighbours at the markers: only spans that overlap by more than a point clash
            const double l = std::min(std::min(a, b) + 1, q - w), h = std::max(std::max(a, b) - 1, q + w);
            int r = 0;
            for (; r < LEVELS - 1; r++) {
                bool clash = false;
                for (int j = 0; j < i; j++) if (row[j] == r && l < hi[j] && h > lo[j]) { clash = true; break; }
                if (!clash) break;
            }
            row.push_back(r); lo.push_back(l); hi.push_back(h);
        }
        return row;
    }
    // the open list's item i: its centre (false: no list open)
    bool popItem(int i, double& x, double& y) const {
        if (pop_ < 0) return false;
        x = popX_ + POP_W / 2; y = popY_ + (i + 0.5) * POP_ROW;
        return true;
    }
    // a tag's centre: road legs over the arc, short-road steps over their line
    bool tagPos(int i, double& tx, double& ty) const {
        const std::vector<int> row = rows();
        if (mode == 1 && i < (int)legs.size()) { tx = (xOf(marks[i]) + xOf(marks[i + 1])) / 2; ty = LY - 19.5 - LEVEL_DY * row[i]; return true; }
        if (mode == 2 && i < (int)steps.size() && steps[i].b >= 0) { tx = (xOf(steps[i].a) + xOf(steps[i].b)) / 2; ty = LY - 21 - LEVEL_DY * row[i]; return true; }
        return false;
    }
private:
    int tagAt(double x, double y) const {
        const int count = mode == 1 ? (int)legs.size() : (mode == 2 ? (int)steps.size() : 0);
        for (int i = 0; i < count; i++) {
            double tx, ty;
            if (!tagPos(i, tx, ty)) continue;
            const double w = tagW(mode == 1 ? TIME_T[legs[i]] : TIME_T[steps[i].t]);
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
    void marker(double x, const char* label) {
        d_.ring(x, LY, 5, C::accent, 1.4);
        if (label) d_.text(label, x, LY - 9, 6.5, C::text, SANS, 1);
    }

    void back() {
        d_.box(0, 0, W, H, 0, C::bg);
        d_.box(0, 4, W, H - 4, 0, C::panel);   // (the panel goes on in the view below; its top corners square: 1 px)
        d_.title(0, 4, "MEMORY");
        char hb[32]; std::snprintf(hb, sizeof hb, n == 1 ? "%d commit" : "%d commits", n);
        d_.text(hb, W - 8, 19, 7.5, C::text, MONOF, 2);
        static const char* TABS[3] = {"Drag", "Road", "Seq"};
        for (int i = 0; i < 3; i++) {   // THEME buttons: On filled in the accent, Off a 1 px track outline
            const double bx = TAB_X + i * TAB_DX;
            if (i == mode) { d_.box(bx, TAB_Y, TAB_W, TAB_H, 1, C::accent); d_.text(TABS[i], bx + TAB_W / 2, TAB_Y + 9.3, 7.5, C::bg, BOLDF, 1); }
            else { d_.frame(bx, TAB_Y, TAB_W, TAB_H, 1, C::track, 1, 1); d_.text(TABS[i], bx + TAB_W / 2, TAB_Y + 9.3, 7.5, C::label, SANS, 1); }
        }
        d_.box(WX, WY, WW, WH, 1, C::well);
        for (int i = 0; i < n; i++) d_.line(xOf(i), WY + 6, xOf(i), WY + WH - 6, C::grid, 0.6);
        d_.line(X0, LY, X1, LY, C::second, 1.1);
        const int every = n <= 24 ? 1 : (n + 23) / 24;   // numbers thin out on a long line
        const double r = n <= 40 ? 2.2 : 1.4;
        for (int i = 0; i < n; i++) {
            d_.disc(xOf(i), LY, r, C::label);
            if (i % every == 0 || i == n - 1) d_.text(std::to_string(i + 1), xOf(i), LY + 13, 6.5, C::label, SANS, 1);
        }
        d_.text("latest", xOf(n - 1), LY + 22, 6.5, C::dim, SANS, 1);
        std::string status;
        if (mode == 0) status = "drag along the line";
        else if (mode == 1) {
            const std::vector<int> row = rows();
            for (size_t i = 0; i + 1 < marks.size(); i++) {
                const double a = xOf(marks[i]), b = xOf(marks[i + 1]), q = (a + b) / 2;
                // a quadratic arc as a cubic: control points 2/3 of the way to the peak; the tag sits on the peak
                const double py = LY - 5, tagY = LY - 19.5 - LEVEL_DY * row[i], qy = 2 * tagY - py;
                d_.col(C::accent); d_.P->lineWidth(1); d_.P->newPath(); d_.P->moveTo(a, py);
                d_.P->curveTo(a + (q - a) * 2 / 3, py + (qy - py) * 2 / 3, b + (q - b) * 2 / 3, py + (qy - py) * 2 / 3, b, py);
                d_.P->stroke();
                tag(q, tagY, TIME_T[legs[i]]);
            }
            for (int m : marks) marker(xOf(m), nullptr);
            status = marks.size() < 2 ? "click commits to make a road" : std::to_string(marks.size()) + " markers";
        } else {
            const std::vector<int> row = rows();
            for (size_t k = 0; k < steps.size(); k++) {
                const Step& s = steps[k];
                const std::string num = std::to_string(k + 1);
                if (s.b < 0) { marker(xOf(s.a), num.c_str()); continue; }
                const double a = xOf(s.a), b = xOf(s.b), dir = b > a ? 1 : -1, up = LEVEL_DY * row[k], y = LY - 12 - up;
                if (up > 0) { d_.line(a, LY - 5, a, y, C::accent, 0.8); d_.line(b, LY - 5, b, y, C::accent, 0.8); }
                d_.line(a, y, b, y, C::accent, 1.4);
                d_.line(b - 3 * dir, y - 2.5, b, y, C::accent, 1); d_.line(b - 3 * dir, y + 2.5, b, y, C::accent, 1);
                tag((a + b) / 2, LY - 21 - up, TIME_T[s.t]);
                marker(a, nullptr); marker(b, nullptr);
                d_.text(num, a - 6 * dir, y - 2, 6.5, C::text, SANS, 1);
            }
            status = steps.empty() ? "click a commit for a step, drag for a short road" : std::to_string(steps.size()) + " steps (click one to take it out)";
        }
        d_.text(status, WX + 6, WY + 10, 6.5, C::label, MONOF, 0);
    }

    void top() {
        // the cursor: where the sound comes from in Drag, and what the circles shape
        const double cx = xOf(cur);
        d_.col(C::accent); d_.P->newPath(); d_.P->moveTo(cx - 3.5, WY + 2); d_.P->lineTo(cx + 3.5, WY + 2); d_.P->lineTo(cx, WY + 7); d_.P->closePath(); d_.P->fill();
        if (mode == 2 && press_ >= 0 && hover_ >= 0 && hover_ != press_) d_.line(xOf(press_), LY - 12, xOf(hover_), LY - 12, C::accent, 1.4, 0.6);
        for (double h : heads) {
            const double x = xOf(h);
            d_.line(x, WY + 14, x, WY + WH - 4, C::text, 1.2);
            d_.disc(x, LY, 7, C::accent, 0.18);
            d_.disc(x, LY, 3, C::text);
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
