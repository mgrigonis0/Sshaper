// Sshaper display: the three memory lines (build 08b, mockup v22, the SEQUENCE page's body). The box is 392 x 142 at
// the device's (155, 27): the panel's left part under the header (sshaper.header.js above it, the TONE column on its
// right, sshaper.tone.js).
//
//   Three lanes: TIMBRE (the sound circle's commits), MOVEMENT (the movement circle's + and CALM) and AMP (its AMP arc
//   and CALM; agreed 12-08). One lane is in focus, tall (85 px); the other two are slim strips (21 px) that show their
//   points, marks and playheads; click a strip to bring it into focus. 08b (user 12-08): the lanes keep their order,
//   TIMBRE on top, MOVEMENT in the middle, AMP at the bottom; the one in focus opens where it is, at the same height.
//   The lane in focus: Drag / Road / Seq stacked at its left edge, under them its own ORDER (up, down, shuffle), the
//   shift bar under its marks with a stretch handle at both ends. The timbre lane holds the inharmonic FADE, a vertical
//   slider at its well's right wall (08b, user 12-08; the line ends early, so the ghost point fits before it).
//   While a circle is pulled, a dashed ghost point waits at the end of the line it will commit to.
//   Drag: press and drag along the line: its cursor (where the sound / the movement / the drift comes from, and what
//         the circles shape).
//   Road: click commits to add markers in order (click a marker again to take it out); the road runs through them.
//   Seq:  click anywhere in the lane: a step that plays the nearest commit; drag from one commit to another: a step
//         that is a short road; click a point step again to take it out.
//   08b (user 12-08): a leg (a Road leg or a Seq short road) owns its whole bracket. Legs that overlap, even partly,
//   form a group; a group splits the height between the line and the well's top into equal rows (as many as the most
//   legs over any one place); each leg takes the lowest row free along its span, its tag at the top of its row. A
//   lone leg has the full height. Hover a leg: it lights up white, its tag gets a red x; a click in its bracket (not
//   on the tag) takes it out (a Road leg: with its end marker, the first leg with its start marker). A click on a tag
//   opens the list of times (1/32 .. 4 bars, shortest first); a click on one picks it, anywhere else closes the list.
//   The shift bar: drag it sideways to move every mark (one commit at a time); drag a handle at its end to stretch
//   around the other end (snapping to commits); double-click a handle: back to 1x.
//   Double-click the lane: clear its steps (Seq: anywhere but a time tag or a leg) or its road (Road: off the dots).
//   Live: a vertical line where each sounding note is on each lane; a small triangle at each cursor.
//   11a (user 12-10: "the drag section for each lane needs a knob"): the lane in focus has its POSITION knob at the top
//   right (left of FADE on TIMBRE): a Live parameter (tpos, mpos, apos), 0 .. 100 % of the lane, so the Drag cursor can
//   be automated; drag it up / down (1 % a pixel); it follows a drag on the strip (sshaper~ moves the parameter).
//
//   12h (user 12-13, mockup new_layout_v3): two sets of three lanes, BODY (TIMBRE, PITCH MOD, AMP: lanes 0 .. 2) and
//   SHAPE (REVOICE, VOWEL, FM: lanes 3 .. 5); the page shows one set (setSet), the other keeps its lanes. Lanes in and
//   out are numbered 0 .. 5. The lines run on to just before POS (user 13:50: "lanes extend to pos and fade"; mockup
//   lane_longer_v1: RX 351, the line to 345). RANDOM ACTION (user 13:45 .. 13:47; 13b, user 16:40: "being in drag
//   doesnt mean you can't commit actions to road and seq"): on each lane asked for, whatever its mode, one random road
//   leg on its road and one random step (a point or a short road) on its Seq, their places and times random.
// in:  line <lane> <n> <cursor>, mode <lane> <0|1|2>, order <lane> <0|1|2>, heads <t m a  t m a ...>, fade <0..100>,
//      tpos / mpos / apos <0..100> (11a: the POSITION knobs' parameters),
//      pulling <lane mask> (0: none), setroad <lane> <i t i t ... i>, setseq <lane> <a b t ...> (a saved set put back)
// out: Sink: cursor, road, seq (to sshaper~), mode, order, fade (to the hidden parameters), count (to the header)
#pragma once
#include "draw.h"
#include "../engine/seq.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace shd {

// a leg's time, by index (saved in sets): 0..5 since 12-03, 08b appends 1/32 and 4 bars (user 12-08) so old sets keep
// their meaning; the list shows them shortest first (TIME_LIST)
static constexpr int NT = 8;
static const char* TIME_T[NT] = {"1/16", "1/8", "1/4", "1/2", "1 bar", "2 bars", "1/32", "4 bars"};
static const double TIME_BEATS[NT] = {0.25, 0.5, 1, 2, 4, 8, 0.125, 16};   // tempo-synced only (4/4 bars)
static const int TIME_LIST[NT] = {6, 0, 1, 2, 3, 4, 5, 7};
inline int timeIndex(int t) { return t < 0 ? 0 : (t >= NT ? NT - 1 : t); }

struct Step { int a, b, t; };   // b < 0: a point

struct LineSink {
    virtual ~LineSink() {}
    virtual void cursor(int lane, double p) = 0;
    virtual void road(int lane, const std::vector<int>& marks, const std::vector<int>& legs) = 0;
    virtual void seq(int lane, const std::vector<Step>& steps) = 0;
    virtual void mode(int lane, int m) = 0;   // a tab clicked: the Live parameter (it echoes back as setMode)
    virtual void order(int, int) {}           // 08a: a lane's order part clicked (it echoes back as setOrder)
    virtual void fade(double v) = 0;          // the fade dragged: the Live parameter (it echoes back)
    virtual void pos(int, double) {}          // 11a: a POSITION knob turned: its Live parameter, 0 .. 100 (it echoes back)
    virtual void count(int lane, int n) = 0;  // markers (Road) / steps (Seq) on a lane, for the header's status
    virtual void focused(int) {}              // 11b: a strip clicked into focus (the lanes' column, sshaper.lanes.js, follows; 12h: 0 .. 5)
    // a lane's road or steps about to change by the mouse (05a: a double-click's clear; 15d, user 12-15 20:28: "I'd like
    // at least the last 5 actions to be undoable": every edit, once per press): the wrapper keeps what was published
    // just before for Undo
    virtual void cleared(int) {}
    // 15e (mockup v6, user 12-15: "yeah, points are good"): a point's x clicked: the point goes (its markers / steps
    // with it, sshaper~ keeps the lane for Undo); the lane is 0 .. 5
    virtual void delPoint(int, int) {}
};

class LineView {
public:
    static constexpr int NL = 3, NALL = 6;   // (12h) the lanes shown, and every lane
    // (15c: the geometry is per view: the redesign's SOUND page shows one lane alone, setSolo)
    double W = 392, H = 142, PANEL_H = 138;
    // 08b (user 12-08): 5 px from the panel's left wall, as GAIN's gap on the right
    double COL_X = 5, COL_W = 34;                         // the lanes' left column (modes, ORDER)
    double WX = 42, WW = 346;                             // the wells
    double FOCUS_H = 85; static constexpr double STRIP_H = 21, GAP = 3;           // 85 + 3 + 21 + 3 + 21 = 133
    // 12b (user 12-12: POS "where there's space", by FADE): the wells' right end, from RX on (POS, FADE and the strips'
    // chevrons), is drawn by sshaper.rcol.js under real Live controls, so this box ends at RX
    double RX = 351;                                      // (12h: was 344)
    double X0 = 55, X1 = 345;                             // the focused line (12h: to 345; the ghost before RX)
    static constexpr double SX0 = 105, SX1 = 345;                          // a strip's line (12h: to 345)
    // offsets in the focused lane, from its top
    double LYF = 64, TOPF = 14;                           // the line's y, its grid's top
    static constexpr double BAND_TOP = 16;                                 // where the legs' rows end (mockup v22)
    static constexpr double TAB_DY = 14.3, TAB_H = 13;
    static constexpr double ORD_Y = 57, ORD_H = 13;                        // ORDER's control
    double BAR_DY = 9; static constexpr double BAR_H = 5, HANDLE_W = 7, HANDLE_H = 10;   // the shift bar under the line (BAR_DY: a member for mockups)
    // FADE (mockup v22): 11 px wide, 3 px from the well's right wall, from 19 to 82 px; its word and value above
    static constexpr double FADE_W = 11, FADE_Y0 = 19, FADE_Y1 = 82;
    double FADE_X = 42 + 346 - FADE_W - 3;
    // 11a: the POSITION knob, left of FADE (its word and value above it, as FADE's), the same place on every lane
    double POS_X = 42 + 346 - FADE_W - 3 - 19; static constexpr double POS_Y = 27, POS_R = 6.2;
    static constexpr bool POS_KNOB = false;
    static constexpr bool FADE_HERE = false;   // (12b) FADE is drawn by sshaper.rcol.js under a Live slider; kept, switched off   // (11b, user 12-11: no right-click automation on a drawn knob) the knobs are real Live dials beside this view
    static constexpr int ROAD_DEFAULT = 4, SEQ_DEFAULT = 2;   // HAND-PICKED: a road leg starts at 1 bar, a short road at 1/4
    static constexpr int STRETCH_MIN = 2;                     // agreed (12-04): from 1/2x, in quarters (4 = 1x); the most:
                                                              // until the far end reaches the line's end (user, 04f)
    static constexpr double POP_W = 38, POP_ROW = 10;          // the list of times (mockup v22: 34 px items, 2 px inside)

    struct Lane {
        int n = 1, mode = 0, order = 0;
        double cur = 0;
        std::vector<int> marks, legs;   // as placed (before the stretch)
        std::vector<Step> steps;
        int stretch = 4;                // quarters: 4 = 1x
        bool fromRight = false;         // 08a: stretched by its left handle (around its rightmost point)
        std::vector<double> heads;
        double offset = 0;              // its OFFSET (0 .. 1) and LENGTH (0: all): which steps play (seq.h)
        int length = 0;
    };
    Lane lanes_[NALL];                  // (12h) every lane; lane: the set shown
    Lane* lane = lanes_;
    int set = 0;                        // (12h) 0 BODY, 1 SHAPE
    int focus = 0;
    int focusOf_[2] = {0, 0};
    int off() const { return set * NL; }   // (12h) the shown lanes' first number
    // 11b: the lane in focus set from outside (the lanes' column's strip buttons); nothing is sent back
    void setFocus(int l) { if (l < 0 || l >= NL || l == focus) return; focus = l; backVersion++; press_ = hover_ = act_ = hov_ = -1; }
    // 12h: from outside the lane is 0 .. 5 (a lane of the set not shown: it is in focus when that set shows)
    void setFocusG(int g) { if (g < 0 || g >= NALL) return; if (solo) { setSet(g / NL); setFocus(g % NL); backVersion++; return; } if (g / NL == set) setFocus(g % NL); else focusOf_[g / NL] = g % NL; }
    // 12h: the page shows one set of lanes
    void setSet(int s) {
        s = s == 1 ? 1 : 0;
        if (s == set) return;
        focusOf_[set] = focus; set = s; lane = lanes_ + off(); posV = posAll_ + off(); focus = focusOf_[s];
        press_ = hover_ = act_ = hov_ = pop_ = -1; grab_ = NONE; dragging_ = false; backVersion++;
    }
    // 25a: each lane's place (0 .. 1 of it) before and after the PAD's push and the CURVE, and whether Loop carried it round an end
    // (1 past the last point, -1 past the first); < 0: not told yet
    double own[NALL] = {-1, -1, -1, -1, -1, -1}, out[NALL] = {-1, -1, -1, -1, -1, -1};
    int wrap[NALL] = {0, 0, 0, 0, 0, 0};
    bool setPlaces(const double* a, int n) {   // own, out, wrap x lanes; true: the lane shown changed (repaint)
        bool shown = false;
        for (int l = 0; l < NALL && 3 * l + 2 < n; l++) {
            if ((own[l] != a[3 * l] || out[l] != a[3 * l + 1] || wrap[l] != (int)a[3 * l + 2]) && l == focus + off()) shown = true;
            own[l] = a[3 * l]; out[l] = a[3 * l + 1]; wrap[l] = (int)a[3 * l + 2];
        }
        return shown;
    }
    double offAll = 0;                  // the global OFFSET (0 .. 1)
    void setOffset(int g, double o) { if (g >= 0 && g < NALL && lanes_[g].offset != o) { lanes_[g].offset = o; backVersion++; } }
    void setLength(int g, int n) { if (g >= 0 && g < NALL && lanes_[g].length != n) { lanes_[g].length = n; backVersion++; } }
    void setOffsetAll(double o) { if (offAll != o) { offAll = o; backVersion++; } }
    bool plays(int l, int i) const {    // a Seq step that repeats (the others are drawn grey)
        const Lane& L = lane[l];
        const int n = std::min(sh::SEQ_MAX, (int)L.steps.size());
        return sh::seqPlays(i, sh::seqStart((float)L.offset + (float)offAll, n), L.length, n);
    }
    int pulling = 0;                    // the lanes a pull would commit to (bits 0 .. 5), for the ghost point
    double fadeV = 40;
    double posAll_[NALL] = {0, 0, 0, 0, 0, 0};   // (11a) the POSITION knobs, 0 .. 100 (12h: every lane's)
    double* posV = posAll_;
    unsigned backVersion = 1;

    explicit LineView(LineSink* s) : sink_(s) {}
    // 15c (the redesign, mockup redesign_v3): one lane alone in a w x h box (its mode and ORDER are in the tool column,
    // the lanes' list picks it: setFocusG); the line from 14 px in at both ends, the legs' rows above it
    bool solo = false;
    static constexpr double SOLO_W = 425, SOLO_H = 97.8;   // (24a: device x 228.6 .. 653.6, y 64.8 .. 162.6)
    // the box round it (device 228, 64): the wrapper moves the drawing and the mouse by SOLO_OX, SOLO_OY; the panel (to y
    // 165) and the device's ground under it are drawn here too
    static constexpr double SOLO_BOX_W = 428, SOLO_BOX_H = 105, SOLO_OX = 0.6, SOLO_OY = 0.8;
    void setSolo(double w, double h) {
        solo = true; W = w; H = h; PANEL_H = h; WX = 0; WW = w; RX = w; X0 = 44; X1 = w - 14; FOCUS_H = h;   // (X0: after the POINTS word, clear of the cursor)
       
        // 15e (mockup v6): the line 16 px higher, the bar 8 px further under it, the points' x row between the two
        LYF = h - 28; BAR_DY = 17;   // (21a, user 12-16: the bar ~3 px over the well's foot)
        TOPF = 14; FADE_X = w; POS_X = w; backVersion++;
    }

    // ---- where the lanes are: always in their own order, the one in focus tall (08b)
    double height(int l) const { return l == focus ? FOCUS_H : (solo ? 0 : STRIP_H); }
    double top(int l) const { if (solo) return 0; double y = 0; for (int i = 0; i < l; i++) y += height(i) + GAP; return y; }
    double fy() const { return top(focus); }   // the focused lane's top
    double LY(int l) const { return l == focus ? fy() + LYF : top(l) + STRIP_H / 2; }
    double topF() const { return fy() + TOPF; }
    double x0(int l) const { return l == focus ? X0 : SX0; }
    double x1(int l) const { return l == focus ? X1 : SX1; }
    // 12h (user 13:50, mockup lane_longer_v1: the line runs on to 345, no room is left after it): a lane a pull would
    // commit to makes room for one more point, the ghost at the line's end
    int nShown(int l) const { return lane[l].n + (pulling >> (l + off()) & 1); }
    double xOf(int l, double p) const { const int n = nShown(l); return n <= 1 ? (x0(l) + x1(l)) / 2 : x0(l) + (x1(l) - x0(l)) * p / (n - 1); }
    double pOf(int l, double x) const { const int n = nShown(l); return n <= 1 ? 0 : std::max(0.0, std::min((double)lane[l].n - 1, (x - x0(l)) / (x1(l) - x0(l)) * (n - 1))); }
    // 15e: the delete row (solo only, a lane with more than one point): a 6 x 6 x under each point
    static constexpr double DEL_DY = 7, DEL_S = 6;
    bool delRow() const { return solo && lane[focus].n > 1; }
    int delAt(double x, double y) const {
        if (!delRow()) return -1;
        const double yt = LY(focus) + DEL_DY;
        if (y < yt - 1 || y > yt + DEL_S + 1) return -1;
        for (int i = 0; i < lane[focus].n; i++) if (std::fabs(x - xOf(focus, i)) <= 3.5) return i;
        return -1;
    }
    double step(int l) const { const int n = nShown(l); return n <= 1 ? 30 : (x1(l) - x0(l)) / (n - 1); }
    double rightWall(int l) const { return FADE_HERE && l == 0 ? FADE_X : RX; }   // what the focused lane's things stay left of
    // the ghost point: one step past the line's last point (at most 30 px, before FADE / the well's wall)
    double ghostX(int l) const { return xOf(l, lane[l].n); }   // (12h: the line's end, the line making room)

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
        xa = xOf(l, a) - 6; xb = xOf(l, b) + 6; by = LY(l) + BAR_DY;
        return true;
    }

    // ---- the legs (08b): Road legs or Seq short roads of the focused lane, and where each one's row is
    struct Leg {
        int i;              // its index: L.legs (Road) or L.steps (Seq)
        double a, b;        // x of its start and end
        int t;              // its time
        int row, rows;      // its row, and how many rows its group splits the height into
        double lo, hi;      // what it covers, with its tag
    };
    std::vector<Leg> legs(int l) const {
        std::vector<Leg> g;
        const Lane& L = lane[l];
        if (L.mode == 1) {
            const std::vector<int> mk = marksOut(l);
            for (size_t i = 0; i + 1 < mk.size() && i < L.legs.size(); i++) g.push_back({(int)i, xOf(l, mk[i]), xOf(l, mk[i + 1]), timeIndex(L.legs[i]), 0, 1, 0, 0});
        } else if (L.mode == 2) {
            const std::vector<Step> st = stepsOut(l);
            for (size_t i = 0; i < st.size(); i++) if (st[i].b >= 0) g.push_back({(int)i, xOf(l, st[i].a), xOf(l, st[i].b), timeIndex(st[i].t), 0, 1, 0, 0});
        }
        const int n = (int)g.size();
        for (Leg& e : g) {
            const double w = tagW(TIME_T[e.t]) / 2 + 2, q = (e.a + e.b) / 2;
            e.lo = std::min(std::min(e.a, e.b) + 1, q - w); e.hi = std::max(std::max(e.a, e.b) - 1, q + w);
        }
        auto meet = [&](int i, int j) { return g[i].lo < g[j].hi && g[j].lo < g[i].hi; };
        std::vector<int> grp(n);   // groups: legs joined by any overlap
        for (int i = 0; i < n; i++) grp[i] = i;
        auto find = [&](int i) { while (grp[i] != i) i = grp[i] = grp[grp[i]]; return i; };
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (meet(i, j)) grp[find(i)] = find(j);
        std::vector<int> ord(n);
        for (int i = 0; i < n; i++) ord[i] = i;
        std::stable_sort(ord.begin(), ord.end(), [&](int i, int j) { return g[i].lo < g[j].lo; });
        std::vector<int> placed;
        for (int i : ord) {   // the lowest row free along its whole span (from the left: as few rows as can be)
            int r = 0;
            for (bool clash = true; clash; r += clash) {
                clash = false;
                for (int j : placed) if (g[j].row == r && meet(i, j)) { clash = true; break; }
            }
            g[i].row = r; placed.push_back(i);
        }
        std::vector<int> k(n, 1);
        for (int i = 0; i < n; i++) k[find(i)] = std::max(k[find(i)], g[i].row + 1);
        for (int i = 0; i < n; i++) g[i].rows = k[find(i)];
        return g;
    }
    // a leg's row: from rowTop to rowBot; its tag at ty
    // 11b (user 12-11: "it starts as a high arc ... I have to squeeze my mouse in a little space above it"): a row is
    // LEG_ROW tall from the line up (a group squeezes only when its rows don't fit), so a lone leg sits low
    static constexpr double LEG_ROW = 13;
    double rowH(const Leg& e) const { return std::min(LEG_ROW, (LYF - 5 - BAND_TOP) / e.rows); }
    double rowBot(const Leg& e) const { return LY(focus) - 5 - e.row * rowH(e); }
    double rowTop(const Leg& e) const { return rowBot(e) - rowH(e); }
    double tagY(const Leg& e) const { return rowTop(e) + 6; }

    // ---- in (12h: lanes 0 .. 5; one of the set not shown is set as if shown, then the shown set is back)
    template <typename F> void inSet(int g, F f) {
        if (g < 0 || g >= NALL) return;
        Lane* keepL = lane; double* keepP = posV; const int keepS = set;
        set = g / NL; lane = lanes_ + set * NL; posV = posAll_ + set * NL;
        f(g % NL);
        set = keepS; lane = keepL; posV = keepP;
    }
    void setLine(int g, int count, double cursor) { inSet(g, [&](int l) { setLine1(l, count, cursor); }); }
    void setMode(int g, int m) { inSet(g, [&](int l) { setMode1(l, m); }); }
    void setOrder(int g, int o) { inSet(g, [&](int l) { setOrder1(l, o); }); }
    void setPos(int g, double v) { if (g >= 0 && g < NALL && std::fabs(v - posAll_[g]) > 1e-9) { posAll_[g] = v; backVersion++; } }
    void setRoad(int g, const std::vector<int>& marks, const std::vector<int>& legs) { inSet(g, [&](int l) { setRoad1(l, marks, legs); }); }
    void setSeq(int g, const std::vector<Step>& steps) { inSet(g, [&](int l) { setSeq1(l, steps); }); }
    // 12h, RANDOM ACTION (user 13:45 .. 13:47): lanes in the bits (0 .. 5) get one random road leg and one random step
    // (13b: in every mode; the mode only picks which of them plays)
    void randomAction(int bits) { for (int g = 0; g < NALL; g++) if (bits >> g & 1) inSet(g, [&](int l) { randomAction1(l); }); }
    uint32_t rnd_ = 0x9E3779B9u;
    int rint(int n) { rnd_ ^= rnd_ << 13; rnd_ ^= rnd_ >> 17; rnd_ ^= rnd_ << 5; return n <= 1 ? 0 : (int)(rnd_ % (uint32_t)n); }
    void randomAction1(int l) {
        Lane& L = lane[l];
        bake(l);
        const int n = L.n;
        bool any = false;
        // a road leg: from the road's end (or a random marker) to a new random marker (a road needs two points)
        if (n >= 2 && L.marks.size() + (L.marks.empty() ? 2 : 1) <= 32) {
            if (L.marks.empty()) L.marks.push_back(rint(n));
            int to = rint(n - 1);
            if (to >= L.marks.back()) to++;
            L.marks.push_back(to);
            while (L.legs.size() + 2 < L.marks.size()) L.legs.push_back(ROAD_DEFAULT);
            L.legs.push_back(TIME_LIST[rint(NT)]);
            any = true;
        }
        // a step: a point or a short road, at random
        if (L.steps.size() + 1 <= 64) {
            const int a = rint(n);
            int b = -1;
            if (n >= 2 && rint(2)) { b = rint(n - 1); if (b >= a) b++; }
            L.steps.push_back({a, b, TIME_LIST[rint(NT)]});
            any = true;
        }
        if (any) publish(l);
    }
    void setLine1(int l, int count, double cursor) {
        if (l < 0 || l >= NL) return;
        count = std::max(1, count);
        Lane& L = lane[l];
        const bool trimmed = trim(l, count);
        if (count != L.n || trimmed) backVersion++;
        L.n = count; L.cur = cursor;
        if (trimmed) publish(l);
    }
    void setMode1(int l, int m) { if (l < 0 || l >= NL) return; Lane& L = lane[l]; if (m != L.mode) { L.mode = std::max(0, std::min(2, m)); backVersion++; hov_ = -1; publishCount(l); } }
    void setOrder1(int l, int o) { if (l < 0 || l >= NL) return; o = std::max(0, std::min(2, o)); if (o != lane[l].order) { lane[l].order = o; backVersion++; } }
    void setPulling(int mask) { if (mask != pulling) { pulling = mask; backVersion++; } }
    bool setHeads(const std::vector<double>& h) {   // sixes (12h): timbre, movement, AMP, REVOICE, VOWEL, FM; true: a lane on show changed (repaint)
        bool shown = !solo;
        const int g = focus + off();
        for (size_t i = 0; solo && i < std::max(h.size() / NALL, lanes_[g].heads.size()); i++)
            if (i >= h.size() / NALL || i >= lanes_[g].heads.size() || lanes_[g].heads[i] != h[i * NALL + g]) shown = true;
        for (Lane& L : lanes_) L.heads.clear();
        for (size_t i = 0; i + NALL <= h.size(); i += NALL) for (int g = 0; g < NALL; g++) lanes_[g].heads.push_back(h[i + g]);
        return shown;
    }
    void setFade(double v) { if (std::fabs(v - fadeV) > 1e-9) { fadeV = v; backVersion++; } }
    void setRoad1(int l, const std::vector<int>& marks, const std::vector<int>& legs) {
        if (l < 0 || l >= NL) return;
        lane[l].marks = marks; lane[l].legs = legs; lane[l].stretch = 4; lane[l].fromRight = false;
        for (int& t : lane[l].legs) t = timeIndex(t);
        while (lane[l].legs.size() + 1 < lane[l].marks.size()) lane[l].legs.push_back(ROAD_DEFAULT);
        hov_ = pop_ = -1; backVersion++; publishCount(l);
    }
    void setSeq1(int l, const std::vector<Step>& steps) {
        if (l < 0 || l >= NL) return;
        lane[l].steps = steps; lane[l].stretch = 4; lane[l].fromRight = false;
        for (Step& s : lane[l].steps) s.t = timeIndex(s.t);
        hov_ = pop_ = -1; backVersion++; publishCount(l);
    }

    // ---- the left column's controls (the focused lane)
    double tabY(int i) const { return fy() + i * TAB_DY; }
    double ordY() const { return fy() + ORD_Y; }
    double ordX(int k) const { return COL_X + k * COL_W / 3; }
    double fadeYOf(double v) const { return fy() + FADE_Y1 - (FADE_Y1 - FADE_Y0) * std::max(0.0, std::min(100.0, v)) / 100; }

    // ---- the mouse (true: repaint)
    // 15d: a press is one Undo step per lane it changes (publish() tells the sink before the first change)
    void beginGesture() { gesture_ = true; marked_ = 0; }
    void endGesture() { gesture_ = false; }
    bool mouseDown(double x, double y) {
        beginGesture();
        delPrev_ = delNow_; delNow_ = false;
        if (pop_ >= 0) {   // the list of times is open: a click on a time picks it, anywhere else closes it
            const int k = popRow(x, y), i = pop_, l = popLane_;
            pop_ = -1;
            if (k >= 0) {
                const int t = TIME_LIST[k];
                Lane& L = lane[l];
                if (L.mode == 1 && i < (int)L.legs.size() && L.legs[i] != t) { L.legs[i] = t; publish(l); }
                else if (L.mode == 2 && i < (int)L.steps.size() && L.steps[i].t != t) { L.steps[i].t = t; publish(l); }
            }
            return true;
        }
        for (int l = 0; l < NL && !solo; l++) {   // a strip: bring it into focus
            if (l == focus) continue;
            if (y >= top(l) && y < top(l) + STRIP_H && x >= COL_X - 2 && x < WX + WW + 2) { setFocus(l); if (sink_) sink_->focused(l + off()); return true; }
        }
        const int l = focus;
        Lane& L = lane[l];
        const double y0 = fy();
        if (y < y0 - 1 || y >= y0 + FOCUS_H + 2) return false;
        for (int i = 0; i < 3 && !solo; i++)
            if (in(x, y, COL_X, tabY(i), COL_W, TAB_H)) { if (sink_) sink_->mode(l + off(), i); return false; }   // (echoes back)
        for (int k = 0; k < 3 && !solo; k++)   // (24a: alone it has no ORDER control: a press near the line's start changed it unseen)
            if (x >= ordX(k) && x < ordX(k) + COL_W / 3 && y >= ordY() - 2 && y < ordY() + ORD_H + 2) { if (sink_) sink_->order(l + off(), k); return false; }
        if (FADE_HERE && l == 0 && x >= FADE_X - 2 && x <= FADE_X + FADE_W + 2 && y >= y0 + FADE_Y0 - 4 && y <= y0 + FADE_Y1 + 4) {
            grab_ = FADE; fadeAt(y); return true;
        }
        if (POS_KNOB && std::hypot(x - POS_X, y - (y0 + POS_Y)) <= POS_R + 3) {   // (11a) the POSITION knob
            grab_ = POS; grabX_ = y; grabV_ = posV[l]; grabLane_ = l; backVersion++; return true;
        }
        {
            const int k = delAt(x, y);   // (15e) a point's x: before the bar's handles under it
            if (k >= 0) { delHov_ = -1; if (sink_) sink_->delPoint(l + off(), k); return true; }
        }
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
        if (x < WX || x > WX + WW || y > y0 + FOCUS_H) return false;
        press_ = -1; hover_ = -1; act_ = l;
        prePrev_ = pre_; pre_ = Snap{l, L.marks, L.legs, L.steps, L.stretch, L.fromRight};   // (a double-click's first press)
        if (L.mode == 0) { dragging_ = true; L.cur = pOf(l, x); if (sink_) sink_->cursor(l + off(), L.cur); return true; }
        const std::vector<Leg> g = legs(l);
        const int tg = tagAt(g, x, y);
        if (tg >= 0) {   // a click on a tag: the list of times opens (08b, user 12-08: click, then click the time)
            const Leg& e = g[tg];
            pop_ = e.i; popLane_ = l; popCur_ = e.t; popSel_ = -1; act_ = -1;
            const double ph = NT * POP_ROW + 4;
            popX_ = std::max(WX + 2, std::min(RX - 2 - POP_W, (e.a + e.b) / 2 - POP_W / 2));
            popY_ = std::max(2.0, std::min(H - 2 - ph, tagY(e) - 30));
            return true;
        }
        const int k = legAt(g, x, y);
        if (k >= 0) {   // a click in a leg's bracket: it goes (08b, user 12-08)
            bake(l);
            const int i = g[k].i;
            if (L.mode == 1) {   // with its end marker; the first leg (of several) with its start marker
                const int m = (i == 0 && L.legs.size() > 1) ? 0 : i + 1;
                L.marks.erase(L.marks.begin() + m); L.legs.erase(L.legs.begin() + i);
            } else L.steps.erase(L.steps.begin() + i);
            publish(l);
            delNow_ = true; act_ = -1;
            mouseMove(x, y);   // (the leg now under the mouse lights up)
            return true;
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
    // the mouse over the box, no button (08b): the leg under it lights up; in the open list, the time under it
    bool mouseMove(double x, double y) {
        if (pop_ >= 0) { const int k = popRow(x, y); if (k != popSel_) { popSel_ = k; return true; } return false; }
        int h = -1; bool onTag = false;
        const int l = focus;
        if (lane[l].mode != 0 && x >= WX && x <= WX + WW) {
            const std::vector<Leg> g = legs(l);
            const int t = tagAt(g, x, y);
            if (t >= 0) { h = t; onTag = true; } else h = legAt(g, x, y);
        }
        const int dh = delAt(x, y);
        if (dh >= 0) { h = -1; onTag = false; }
        if (h != hov_ || onTag != hovTag_ || dh != delHov_) { hov_ = h; hovTag_ = onTag; delHov_ = dh; return true; }
        return false;
    }
    bool mouseLeave() { const bool was = hov_ >= 0 || popSel_ >= 0 || delHov_ >= 0; hov_ = -1; popSel_ = -1; delHov_ = -1; return was; }
    int delHovered() const { return delHov_; }   // (the tests) the x lit up, or -1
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
        if (grab_ == FADE) return fadeAt(y);
        if (grab_ == POS) {   // HAND-PICKED: 1 % a pixel, up = further along
            const double v = std::max(0.0, std::min(100.0, std::round((grabV_ + (grabX_ - y)) * 10) / 10));
            if (v == posV[grabLane_]) return false;
            posV[grabLane_] = v; backVersion++; if (sink_) sink_->pos(grabLane_ + off(), v);
            return true;
        }
        const int l = act_;
        if (l < 0) return false;
        Lane& L = lane[l];
        if (L.mode == 0 && dragging_) { L.cur = pOf(l, x); if (sink_) sink_->cursor(l + off(), L.cur); return true; }
        if (L.mode == 2 && press_ >= 0) { const int h = nearest(l, x); if (h != hover_) { hover_ = h; return true; } }
        return false;
    }
    bool mouseUp() {
        dragging_ = false;
        if (grab_ != NONE) { grab_ = NONE; backVersion++; return true; }
        const int l = act_;
        act_ = -1;
        if (l < 0) return false;
        Lane& L = lane[l];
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
        beginGesture();
        const int l = focus;
        Lane& L = lane[l];
        if (y < fy() || y > fy() + FOCUS_H) return false;
        if (delNow_ || delPrev_) return false;   // (two quick clicks taking out legs are not a clear)
        if (delAt(x, y) >= 0) return false;      // (15e) two quick clicks on the x row: two points out, not a clear
        double xa, xb, by;
        if (bar(xa, xb, by) && y >= by - 4 && y <= by + BAR_H + 4 && (std::fabs(x - (xb + 2.5)) <= 5 || std::fabs(x - (xa - 2.5)) <= 5)) {
            if (L.stretch != 4) { L.stretch = 4; publish(l); }
            return true;
        }
        const std::vector<Leg> g = legs(l);
        if (x < WX || x > WX + WW || tagAt(g, x, y) >= 0 || legAt(g, x, y) >= 0) return false;
        if (L.mode == 1 && dotAt(l, x) >= 0) return false;   // (Seq: anywhere in the lane; the first click's step goes too)
        if ((L.mode == 1 && !L.marks.empty()) || (L.mode == 2 && !L.steps.empty())) {
            // Undo brings back what was there before the double-click's first press (its step or marker aside)
            if (prePrev_.l == l) { L.marks = prePrev_.marks; L.legs = prePrev_.legs; L.steps = prePrev_.steps; L.stretch = prePrev_.stretch; L.fromRight = prePrev_.fromRight; noMark_ = true; publish(l); noMark_ = false; }
            pre_.l = prePrev_.l = -1;   // (the clear's publish below marks the Undo step: what was there before the first press)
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
    bool popOpen() const { return pop_ >= 0; }
    bool popItem(int t, double& x, double& y) const {   // time index t's row in the open list
        if (pop_ < 0) return false;
        for (int k = 0; k < NT; k++) if (TIME_LIST[k] == t) { x = popX_ + POP_W / 2; y = popY_ + 2 + (k + 0.5) * POP_ROW; return true; }
        return false;
    }
    int hovered() const { return hov_ < 0 ? -1 : legs(focus)[hov_].i; }   // the leg (its index) lit up, or -1
    bool tagPos(int l, int i, double& tx, double& ty) const {
        if (l != focus) return false;
        for (const Leg& e : legs(l)) if (e.i == i) { tx = (e.a + e.b) / 2; ty = tagY(e); return true; }
        return false;
    }
    bool legRow(int l, int i, double& top, double& bot) const {
        if (l != focus) return false;
        for (const Leg& e : legs(l)) if (e.i == i) { top = rowTop(e); bot = rowBot(e); return true; }
        return false;
    }

private:
    LineSink* sink_;
    Draw d_;
    bool dragging_ = false;
    int press_ = -1, hover_ = -1, act_ = -1;
    int hov_ = -1; bool hovTag_ = false;
    int delHov_ = -1;                         // (15e) the point whose x is under the mouse      // the leg under the mouse (its place in legs()), on its tag
    bool delNow_ = false, delPrev_ = false;
    bool gesture_ = false, noMark_ = false; unsigned marked_ = 0;   // (15d) a press's Undo steps: the lanes it marked   // this press / the one before took out a leg
    struct Snap { int l = -1; std::vector<int> marks, legs; std::vector<Step> steps; int stretch = 4; bool fromRight = false; };
    Snap pre_, prePrev_;   // the lane as it was at the last two presses (a double-click clear keeps the first)
    Snap shift0_;          // the lane as the shift bar was grabbed
    int shifted_ = 0;
    enum { NONE, STRETCH, SHIFT, FADE, POS } grab_ = NONE;
    int grabLane_ = 0, grabA_ = 0, grabB_ = 0;
    double grabX_ = 0, grabV_ = 0;
    int pop_ = -1, popLane_ = 0, popSel_ = -1, popCur_ = -1;
    double popX_ = 0, popY_ = 0;

    static bool in(double x, double y, double rx, double ry, double rw, double rh) { return x >= rx - 1 && x < rx + rw + 1 && y >= ry - 1 && y < ry + rh + 1; }
    int popRow(double x, double y) const {
        if (x < popX_ || x > popX_ + POP_W || y < popY_ + 2 || y >= popY_ + 2 + NT * POP_ROW) return -1;
        return (int)((y - popY_ - 2) / POP_ROW);
    }
    bool fadeAt(double y) {   // FADE follows the mouse, as GAIN does (1 %)
        const double v = std::max(0.0, std::min(100.0, std::round((fy() + FADE_Y1 - y) / (FADE_Y1 - FADE_Y0) * 100)));
        if (v == fadeV) return false;
        fadeV = v; backVersion++; if (sink_) sink_->fade(v);
        return true;
    }

    // what is played goes out; the lane's back is drawn again
    void publish(int l) {
        backVersion++; hov_ = -1;
        if (sink_ && gesture_ && !noMark_ && !(marked_ >> (l + off()) & 1)) { marked_ |= 1u << (l + off()); sink_->cleared(l + off()); }
        if (sink_) {
            sink_->road(l + off(), marksOut(l), lane[l].legs);
            sink_->seq(l + off(), stepsOut(l));
        }
        publishCount(l);
    }
    void publishCount(int l) {
        if (!sink_) return;
        const Lane& L = lane[l];
        sink_->count(l + off(), L.mode == 1 ? (int)L.marks.size() : (L.mode == 2 ? (int)L.steps.size() : 0));
    }
    // an edit works on what is shown: the stretch is kept in the placed marks and goes back to 1x
    void bake(int l) {
        Lane& L = lane[l];
        if (L.stretch == 4) return;
        L.marks = marksOut(l);
        L.steps = stepsOut(l);
        L.stretch = 4;
    }

    // the leg under the point: 11b (user 12-11) only on its shape (its bar at the tag's height, 4 px either side, or
    // within LEG_HIT px of either end's upright), so the lane under and over it stays free to draw in; the nearest
    // middle if two
    static constexpr double LEG_HIT = 4;
    int legAt(const std::vector<Leg>& g, double x, double y) const {
        int best = -1; double bd = 1e9;
        const double ly = LY(focus) - 5;
        for (int k = 0; k < (int)g.size(); k++) {
            const Leg& e = g[k];
            const double lo = std::min(e.a, e.b), hi = std::max(e.a, e.b), ty = tagY(e);
            const bool bar = x >= lo - LEG_HIT && x <= hi + LEG_HIT && std::fabs(y - ty) <= LEG_HIT;
            const bool up = (std::fabs(x - e.a) <= LEG_HIT || std::fabs(x - e.b) <= LEG_HIT) && y >= ty - LEG_HIT && y <= ly + 2;
            if (!bar && !up) continue;
            const double dd = std::fabs(x - (e.a + e.b) / 2);
            if (dd < bd) { bd = dd; best = k; }
        }
        return best;
    }
    int tagAt(const std::vector<Leg>& g, double x, double y) const {
        for (int k = 0; k < (int)g.size(); k++) {
            const Leg& e = g[k];
            const double ty = tagY(e);
            if (std::fabs(x - (e.a + e.b) / 2) <= tagW(TIME_T[e.t]) / 2 && y >= ty - 6.5 && y <= ty + 3.5) return k;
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
        if (changed || L.steps.size() != before) hov_ = pop_ = -1;
        return changed || L.steps.size() != before;
    }
    int nearest(int l, double x) const { return (int)std::lround(pOf(l, x)); }
    int dotAt(int l, double x) const {
        int best = -1; double bd = 7;   // HAND-PICKED: 7 px either side picks a commit
        for (int i = 0; i < lane[l].n; i++) { const double dd = std::fabs(xOf(l, i) - x); if (dd < bd) { bd = dd; best = i; } }
        return best;
    }

    void tag(double x, double y, const char* t, bool lit = true) {
        const double w = tagW(t);
        d_.box(x - w / 2, y - 6.5, w, 10, 0, C::well);
        d_.frame(x - w / 2, y - 6.5, w, 10, 0, lit ? C::track : C::divider, 1, 0.9);
        d_.text(t, x, y + 1, 6.5, lit ? C::label : C::dim, MONOF, 1);
    }
    void marker(double x, double y, double r, double w, bool lit = true) { d_.ring(x, y, r, lit ? C::accent : C::track, w); }
    void button(double x, double y, double w, double h, const char* t, bool on) {
        if (on) { d_.box(x, y, w, h, 0, C::accent); d_.text(t, x + w / 2, y + h / 2 + 2.6, 7.5, C::bg, BOLDF, 1); return; }
        d_.frame(x, y, w, h, 0, C::track, 1, 1);
        d_.text(t, x + w / 2, y + h / 2 + 2.6, 7.5, C::label, SANS, 1);
    }
    // ORDER (mockup v19-v21): a small label and one square three-part control; the chosen part tinted, its word under it
    void orderControl(int o) {
        static const char* OW[3] = {"up", "down", "random"};
        const double ox = COL_X, oy = ordY(), ow = COL_W, oh = ORD_H, sw = ow / 3;
        d_.line(ox + 3, fy() + 45.5, ox + ow - 3, fy() + 45.5, C::divider, 0.8);
        d_.text("ORDER", ox + ow / 2, fy() + 53, 6, C::label, SANS, 1, 1, 0.6);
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

public:
    const char* laneName(int l) const { static const char* N[2][NL] = {{"TIMBRE", "VIBRATO", "AMP"}, {"REVOICE", "VOWEL", "FM"}}; return N[set][l]; }
private:

    void back() {
        d_.box(0, 0, W, H, 0, solo ? C::panel : C::bg);
        d_.box(0, 0, W, PANEL_H, 0, C::panel);   // (the panel continues from the header above and into TONE on the right)
        static const char* TABS[3] = {"Drag", "Path", "Seq"};
        if (solo) {   // 15c: the one lane, its well the whole box, "POINTS" at its top left (mockup redesign_v3)
            const int l = focus;
            const double foot = H + 2.4;   // the panel's (device y 165)
            d_.box(-SOLO_OX, -SOLO_OY, SOLO_BOX_W, foot + SOLO_OY, 0, C::panel); d_.box(-SOLO_OX, foot, SOLO_BOX_W, SOLO_BOX_H - SOLO_OY - foot, 0, C::bg);
            d_.box(0, 0, W, H, 0, C::well);
            d_.text("POINTS", 5, 9.4, 6.2, C::label, BOLDF, 0, 1, 0.25);
            focusBody(l);
            return;
        }
        for (int l = 0; l < NL; l++) {
            const Lane& L = lane[l];
            const double y0 = top(l), h = height(l);
            d_.box(WX, y0, WW, h, 1, C::well);
            if (l == focus) {
                for (int i = 0; i < 3; i++) button(COL_X, tabY(i), COL_W, TAB_H, TABS[i], i == L.mode);
                orderControl(L.order);
                d_.text(laneName(l), WX + 4, y0 + 9, 6.8, C::text, BOLDF, 0, 1, 0.25);
                if (FADE_HERE && l == 0) fadeSlider();
                if (POS_KNOB) posKnob(l);
                focusBody(l);
            } else {
                d_.frame(COL_X, y0, COL_W, h, 0, C::track, 1, 1);
                d_.text(TABS[L.mode], COL_X + COL_W / 2, y0 + h / 2 + 2.6, 7.5, C::label, SANS, 1);
                d_.text(laneName(l), WX + 4, y0 + h / 2 + 2.4, 6.8, C::label, BOLDF, 0, 1, 0.25);
                stripBody(l);
            }
        }
    }
    // FADE (08b, mockup v22): a vertical slider like GAIN, its word and value right-aligned above it
    void fadeSlider() {
        const double y0 = fy(), fx = FADE_X, ya = y0 + FADE_Y0, yb = y0 + FADE_Y1, ey = fadeYOf(fadeV);
        d_.text("FADE", fx + FADE_W, y0 + 9, 5.4, C::label, SANS, 2);
        char fb[8]; std::snprintf(fb, sizeof fb, "%d", (int)std::lround(fadeV));
        d_.text(fb, fx + FADE_W, y0 + 16, 5.4, grab_ == FADE ? C::text : C::second, MONOF, 2);
        d_.box(fx + 0.4, ya, FADE_W - 0.8, yb - ya, 1.2, C::well);
        d_.frame(fx + 0.4, ya, FADE_W - 0.8, yb - ya, 1.2, C::track, 1, 0.8);
        if (yb - ey > 1) d_.box(fx + 1.2, ey, FADE_W - 2.4, yb - ey - 0.8, 0, C::accent, 0.45);
        d_.line(fx, ey, fx + FADE_W, ey, C::text, 1.4);
    }
    // 11a: the POSITION knob, its word and value centred above it
    void posKnob(int l) {
        const double y0 = fy();
        d_.text("POS", POS_X, y0 + 9, 5.4, C::label, SANS, 1);
        char b[8]; std::snprintf(b, sizeof b, "%d", (int)std::lround(posV[l]));
        d_.text(b, POS_X, y0 + 16, 5.4, grab_ == POS ? C::text : C::second, MONOF, 1);
        d_.knob(POS_X, y0 + POS_Y, POS_R, std::max(0.0, std::min(1.0, posV[l] / 100)));
    }
    void ghost(int l) {
        if (!(pulling >> (l + off()) & 1)) return;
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
        // the chevron: click to open (12b: drawn by sshaper.rcol.js, right of RX)
        const double cx = WX + WW - 12;
        if (cx >= RX) return;
        d_.col(C::label); d_.P->lineWidth(0.9); d_.P->newPath(); d_.P->moveTo(cx, ly - 1.5); d_.P->lineTo(cx + 3, ly + 1.5); d_.P->lineTo(cx + 6, ly - 1.5); d_.P->stroke();
    }
    // a leg: up from the line at both ends, across at its tag's height (a short road: an arrow head at its end)
    void legShape(const Leg& e, bool arrow, const Col& c, double w, double a) {
        const double ly = LY(focus), ty = tagY(e);
        d_.col(c, a); d_.P->lineWidth(w); d_.P->newPath();
        d_.P->moveTo(e.a, ly - 5); d_.P->lineTo(e.a, ty); d_.P->lineTo(e.b, ty); d_.P->lineTo(e.b, ly - 5); d_.P->stroke();
        if (arrow) { d_.P->newPath(); d_.P->moveTo(e.b - 2.5, ly - 9.5); d_.P->lineTo(e.b, ly - 5.5); d_.P->lineTo(e.b + 2.5, ly - 9.5); d_.P->stroke(); }
    }
    void focusBody(int l) {
        const Lane& L = lane[l];
        const double ly = LY(l), y0 = fy();
        for (int i = 0; i < L.n; i++) d_.line(xOf(l, i), topF(), xOf(l, i), ly, C::grid, 0.6);
        d_.line(X0, ly, X1, ly, C::second, 1.1);
        const double r = L.n <= 40 ? 2.2 : 1.4;
        for (int i = 0; i < L.n; i++) d_.disc(xOf(l, i), ly, r, C::label);
        const double hintX = solo ? X0 : WX + 4 + 6.8 * 0.62 * std::strlen(laneName(l)) + 10;   // (24a: clear of POINTS, whatever the lane's name)
        const std::vector<Leg> g = legs(l);
        auto on = [&](int i) { return L.mode != 2 || plays(l, i); };   // (LENGTH: a step left out is grey, under the ones that play)
        for (bool lit : {false, true}) for (const Leg& e : g) if (on(e.i) == lit) legShape(e, L.mode == 2, lit ? C::accent : C::track, L.mode == 2 ? 1.2 : 0.9, lit ? 0.8 : 1);
        for (bool lit : {false, true}) for (const Leg& e : g) if (on(e.i) == lit) tag((e.a + e.b) / 2, tagY(e), TIME_T[e.t], lit);
        if (L.mode == 1) {
            const std::vector<int> mk = marksOut(l);
            for (int m : mk) marker(xOf(l, m), ly, 4.5, 1.3);
            if (mk.size() < 2) d_.text("click commits to make a path", hintX, y0 + 9, 6.5, C::dim, MONOF, 0);
        } else if (L.mode == 2) {
            const std::vector<Step> st = stepsOut(l);
            for (bool lit : {false, true}) for (size_t i = 0; i < st.size(); i++) if (on((int)i) == lit)
                for (int p : {st[i].a, st[i].b}) if (p >= 0) marker(xOf(l, p), ly, 4.5, 1.3, lit);
            if (st.empty()) d_.text("click a commit for a step, drag for a short path", hintX, y0 + 9, 6.5, C::dim, MONOF, 0);
        }
        ghost(l);
        if (delRow()) for (int i = 0; i < L.n; i++) delMark(xOf(l, i), ly + DEL_DY, false);
        double xa, xb, by;
        if (bar(xa, xb, by)) {   // the shift bar, its two stretch handles, the stretch
            const bool st = L.stretch != 4;
            d_.box(xa, by, xb - xa, BAR_H, 0, C::accent, 0.25);
            const double m = (xa + xb) / 2;
            // the stretch in the bar's middle, an arrow each side (user 12-15 23:15: "middle is best"; it ran under the
            // right handle at the wall); a short bar: the number alone
            char sb[16]; std::snprintf(sb, sizeof sb, "%.2f\xC3\x97", factor(l));
            const double tw = 5 * 6.5 * 0.6;
            d_.text(sb, m, by + 4.6, 6.5, st ? C::text : C::label, MONOF, 1);
            if (xb - xa > tw + 40) {
                for (int sd : {-1, 1}) {
                    const double a0 = m + sd * (tw / 2 + 4), a1 = a0 + sd * 8;
                    d_.line(a0, by + 2.5, a1, by + 2.5, C::text, 0.8);
                    d_.col(C::text); d_.P->newPath(); d_.P->moveTo(a1 + sd * 2, by + 2.5); d_.P->lineTo(a1, by + 0.9); d_.P->lineTo(a1, by + 4.1); d_.P->closePath(); d_.P->fill();
                }
            }
            for (double hx : {xb - 1, xa - HANDLE_W + 1}) {
                d_.box(hx, by - 2.5, HANDLE_W, HANDLE_H, 0, C::text);
                d_.line(hx + 2.5, by, hx + 2.5, by + 5, C::bg, 0.6); d_.line(hx + 4.5, by, hx + 4.5, by + 5, C::bg, 0.6);
            }
        }
    }

    void live() {
        for (int l = 0; l < NL; l++) {
            if (solo && l != focus) continue;
            const Lane& L = lane[l];
            const double y0 = top(l), ly = LY(l), f = l == focus;
            // the cursor: where this line's sound comes from in Drag, and what the circles shape
            // (25a: alone, in Drag, the markers below say it)
            const double cx = xOf(l, L.cur);
            const bool marks = solo && f && own[l + off()] >= 0;
            if (!(marks && L.mode == 0)) { d_.col(C::accent); d_.P->newPath(); d_.P->moveTo(cx - 3, y0 + 1.5); d_.P->lineTo(cx + 3, y0 + 1.5); d_.P->lineTo(cx, y0 + 5.5); d_.P->closePath(); d_.P->fill(); }
            if (f && act_ == l && L.mode == 2 && press_ >= 0 && hover_ >= 0 && hover_ != press_) {
                // 21a (user 12-16, mockup edit_v9): the short road being drawn, an arrow along the lane's top over every
                // leg, dotted drops to its two points
                const double xa = xOf(l, press_), xb = xOf(l, hover_), yy = y0 + 9.5, sd = xb > xa ? 1 : -1;
                d_.P->dash(1.5, 1.5); d_.line(xa, yy, xa, ly - 4, C::accent, 0.8, 0.7); d_.line(xb, yy, xb, ly - 4, C::accent, 0.8, 0.7); d_.P->dash(0, 0);
                d_.line(xa, yy, xb, yy, C::accent, 1.6, 1);
                d_.col(C::accent); d_.P->newPath(); d_.P->moveTo(xb, yy); d_.P->lineTo(xb - sd * 3.5, yy - 2.5); d_.P->lineTo(xb - sd * 3.5, yy + 2.5); d_.P->closePath(); d_.P->fill();
            }
            if (marks) { places(l, L); continue; }
            for (double hd : L.heads) {
                const double x = xOf(l, hd);
                if (f) {
                    d_.line(x, topF(), x, ly + 4, C::text, 1.2);
                    d_.disc(x, ly, 6.5, C::accent, 0.18);
                    d_.disc(x, ly, 2.8, C::text);
                } else d_.line(x, y0 + 3, x, y0 + STRIP_H - 3, C::text, 1);
            }
        }
        hoverLeg();
        if (delHov_ >= 0 && delRow() && delHov_ < lane[focus].n && pop_ < 0 && grab_ == NONE && act_ < 0) {   // (15e) the x lit red, its point ringed
            const double x = xOf(focus, delHov_), ly = LY(focus);
            delMark(x, ly + DEL_DY, true);
            d_.ring(x, ly, 4.2, hex(0xe0524a), 1);
        }
        if (pop_ >= 0) {   // the list of times, over everything (mockup v22)
            const double ph = NT * POP_ROW + 4, iw = POP_W - 4;
            d_.box(popX_ + 1, popY_ + 1.5, POP_W, ph, 2, Col{0, 0, 0}, 0.45);
            d_.box(popX_, popY_, POP_W, ph, 2, C::panel);
            d_.frame(popX_, popY_, POP_W, ph, 2, C::accent, 1, 0.8);
            for (int k = 0; k < NT; k++) {
                const int t = TIME_LIST[k];
                const double y = popY_ + 2 + k * POP_ROW;
                if (t == popCur_) d_.box(popX_ + 2, y, iw, POP_ROW, 1.2, C::accent);
                else if (k == popSel_) d_.box(popX_ + 2, y, iw, POP_ROW, 1.2, C::text, 0.12);
                d_.text(TIME_T[t], popX_ + 6, y + 7, 6.5, t == popCur_ ? C::bg : C::text, MONOF, 0);
            }
        }
    }
    // 25a (user 12-25, mockup next_v5): where the lane is, on every mode, at the thin lines' top (clear of the points, the rings and
    // the x row): a hollow box its own place, a solid blue one what plays (the PAD's push, the CURVE; one a sounding voice),
    // a blue line from the one to the other (with Loop round the lane's ends)
    void places(int l, const Lane& L) {
        const int g = l + off();
        const double end = std::max(1, L.n - 1), a = xOf(l, L.mode == 0 ? L.cur : own[g] * end), b = xOf(l, out[g] * end), ly = LY(l), w = 5.4, h = 11, ym = 12.5, yt = ym + h / 2;
        std::vector<double> xs;
        for (double hd : L.heads) { const double x = xOf(l, hd); bool same = false; for (double o : xs) same = same || std::fabs(o - x) < 1; if (!same) xs.push_back(x); }
        if (xs.empty()) xs.push_back(b);
        if (std::fabs(a - b) > 0.5 || wrap[g]) {
            if (wrap[g]) { d_.line(a, ym, wrap[g] > 0 ? X1 : X0, ym, C::accent, 1.4); d_.line(wrap[g] > 0 ? X0 : X1, ym, b, ym, C::accent, 1.4); }
            else d_.line(a, ym, b, ym, C::accent, 1.4);
            d_.line(a, yt, a, ly, C::label, 0.8, 0.45);
            d_.box(a - w / 2, ym - h / 2, w, h, 0, C::well); d_.frame(a - w / 2, ym - h / 2, w, h, 0, C::label, 1, 0.9);
        }
        for (double x : xs) { d_.line(x, yt, x, ly, C::text, 1.2); d_.box(x - w / 2, ym - h / 2, w, h, 0, C::accent); }
    }
    // the leg under the mouse (08b, mockup v22): its row tinted, the leg in white, a red x on its tag (a click takes it
    // out); the other legs of its group: their rows outlined, so the shares show; on its tag: the tag lit (a click
    // opens the list)
    // 15e (mockup v6): a point's x; lit: red
    void delMark(double cx, double y, bool lit) {
        const double h = DEL_S / 2;
        d_.box(cx - h, y, DEL_S, DEL_S, 0, lit ? hex(0x3a1d1d) : hex(0x100f11));
        d_.frame(cx - h, y, DEL_S, DEL_S, 0, lit ? hex(0xe0524a) : hex(0x4b4c4e), 1, 0.6);
        const Col c = lit ? hex(0xe0524a) : hex(0x6a6b6d);
        d_.line(cx - 1.5, y + 1.5, cx + 1.5, y + 4.5, c, 0.7);
        d_.line(cx + 1.5, y + 1.5, cx - 1.5, y + 4.5, c, 0.7);
    }
    void hoverLeg() {
        if (hov_ < 0 || pop_ >= 0 || grab_ != NONE || act_ >= 0) return;
        const int l = focus;
        const std::vector<Leg> g = legs(l);
        if (hov_ >= (int)g.size()) return;
        const Leg& e = g[hov_];
        const double xl = std::min(e.a, e.b) - 4, xr = std::max(e.a, e.b) + 4, tx = (e.a + e.b) / 2, ty = tagY(e);
        if (hovTag_) {
            const double w = tagW(TIME_T[e.t]);
            d_.frame(tx - w / 2, ty - 6.5, w, 10, 0, C::text, 1, 1);
            return;
        }
        if (e.rows > 1) {
            d_.P->dash(1.5, 1.5);
            for (const Leg& o : g) {
                if (&o == &e || o.rows != e.rows || o.hi <= e.lo - 1e-9 || o.lo >= e.hi + 1e-9) continue;
                d_.frame(std::min(o.a, o.b) - 4, rowTop(o), std::fabs(o.b - o.a) + 8, rowH(o), 2, C::label, 0.7, 0.5);
            }
            d_.P->dash(0, 0);
        }
        d_.box(xl, rowTop(e), xr - xl, rowH(e), 2, C::text, 0.08);
        legShape(e, lane[l].mode == 2, C::text, 1.8, 1);
        tag(tx, ty, TIME_T[e.t]);
        const Col red = hex(0xc55046);   // mockup v22's delete mark
        const double xx = tx + std::strlen(TIME_T[e.t]) * 2.15 + 3.5, yy = ty - 6;
        d_.disc(xx, yy, 4, red);
        d_.line(xx - 1.6, yy - 1.6, xx + 1.6, yy + 1.6, C::text, 0.9);
        d_.line(xx + 1.6, yy - 1.6, xx - 1.6, yy + 1.6, C::text, 0.9);
    }
};

}  // namespace shd
