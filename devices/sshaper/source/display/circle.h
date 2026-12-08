// Sshaper display: a shaping circle (mockup v04: SOUND on the left, MOVEMENT on the right). The box is the panel's
// column, 155 x 169: the background margin, the panel (4, 4, 147, 161) with its title and header, and the square
// well the circle fills.
//
//   Three arcs, clockwise from the top: add (+), then blend (two rings, sound) or change (a wave, movement), then
//   prune (-). Each arc widens from its left end to its right end (seen from the centre): a few elements .. a lot.
//   Press anywhere in the well and drag: the angle picks the arc and how far along it (K of the deal's M elements),
//   the distance from the centre's safe ring outward is the strength. Letting go commits; letting go inside the safe
//   ring (agreed 12-03, mockup v05) commits nothing. The round arrow in the well's top-right corner deals this circle
//   again (05a, mockup v10: it wraps about 330 degrees and flashes accent with a halo for 150 ms when clicked).
//   Header: the counts at rest ("23 blocks"), the pull while held ("+9 · 60 %"; the sound + arc, 05b: where its new
//   tones lean, "+ low · 60 %", low / mids / high, 06a), "safe" inside the safe ring. The K
//   shown is the brain's own (by audible change, 05a: its K map per arc, 1 % steps).
//
//   06b (mockup v11, agreed 12-06): each circle draws its own knob in the well's bottom-right corner (RULEBOOK: no
//   Live control over a C++ display): SPREAD on the sound circle (how far around the +/- arcs' aim tones land),
//   SYNC on the movement circle (the glue its pulls move toward); drag it up / down. Each arc's ends carry a dim word
//   for what along means there (lit while that arc is held), and the held arc's slice lights up softly with the
//   strength. Header words: sound + / - "low / mids / high", movement's third arc "slow / medium / fast".
//
//   08a (agreed 12-08, mockups v13-v21): each arc shows a small picture of what it does (theme B, 1 px strokes) with its
//   word under it: SOUND ADD (more bars), BLEND (bars, each with a dot where it was), PRUNE (fewer bars); MOVEMENT
//   WOBBLE (a wave), AMP (rising and falling bars), CALM (a still line). The end words are 0.8x and further in (R - 12).
//   While pulling, a read-out tag sits by the puck. The movement circle has no knobs (SPEED and SYNC are in the TONE
//   column); its third arc is AMP (few .. all tones; the distance: how deep).
//
//   08b (user 12-08, mockup v22, gestures D and E): SOUND has two gesture modes, a WHEEL | SWEEP switch right of its
//   title, so both can be tried. WHEEL is the above. SWEEP is one held press: press on ADD, BLEND or PRUNE and that
//   arc's circle opens at once round the press (frequency round it: low at the lower left, mids at the top, high at
//   the lower right); leave the middle toward where the band starts (further out = stronger, heard from the first
//   pixel), swing round to widen the band, let go to commit (let go in the middle: nothing), and the wheel is back.
//   The candidates are dealt once at the press (brain.h sweep), so the band only picks among them. No SPREAD in SWEEP.
//
// in:  deal <m0> <m1> <m2> (the deal's sizes, arcs 0..2), kmap <arc> <k0 .. k100>, info <text...> (the header at rest),
//      spread <octaves> (sound): the knob's Live parameter (08a: the movement circle has none), smode <0|1> (08b)
// out: Sink::pull(arc, along, strength), Sink::sweep(arc, from, to, strength) (08b), Sink::release(), Sink::redeal(),
//      Sink::param(name, value) (the knob; 08b: smode, the switch)
#pragma once
#include "draw.h"

#include <algorithm>
#include <string>

namespace shd {

struct CircleSink {
    virtual ~CircleSink() {}
    virtual void pull(int arc, double along, double strength) = 0;
    virtual void release() = 0;
    virtual void redeal() = 0;
    virtual void param(const char*, double) {}
    // 08b: a SWEEP pull: the band from .. to (0 low .. 1 high round the circle), the strength 0 .. 1
    virtual void sweep(int, double, double, double) {}
};

class CircleView {
public:
    static constexpr double W = 155, H = 169;
    static constexpr double PX = 4, PY = 4, PW = 147, PH = 161;
    // the well (08b, mockup v22: 5 px from the panel's walls, its bottom with the middle section's, 160)
    static constexpr double S = PW - 10, SH = 133, WX = PX + 5, WY = 27;
    static constexpr double CX = WX + S / 2, CY = WY + SH / 2, R = SH / 2 - 11;
    static constexpr double HALF = 54;                                  // each arc spans 108 degrees, 12 apart
    static constexpr double SAFE = 0.15 * R;                            // agreed (12-03): the safe ring, 15 % of the radius
    static constexpr double RDX = WX + S - 10, RDY = WY + 10, RDR = 8;  // the re-deal button: centre, click radius

    int kind = 0;                 // 0 sound, 1 movement
    int m[3] = {0, 0, 0};
    std::string info;
    bool held = false, safe = false;
    int arc = 0;
    double along = 0, strength = 0;
    unsigned backVersion = 1;     // the stored back layer is out of date when this moves
    static constexpr int KN = 100;
    int kmap[3][KN + 1] = {};     // the K a pull takes along each arc (the brain's, by audible change)
    bool haveMap[3] = {false, false, false};
    double knobV = -1;            // the corner knob's value: SPREAD octaves (sound), SYNC % (movement); < 0: not shown
    static constexpr double KX = WX + S - 9, KY = WY + SH - 22, KR = 6.2;   // the corner knob (mockup v11)
    static constexpr double SP_LO = 0.3, SP_HI = 4, SY_HI = 70;        // the knobs' ranges (brain.h SPREAD_LO/HI, TOGETHER_MAX)
    double knobFrac() const {
        if (knobV < 0) return 0;
        return kind ? knobV / SY_HI : std::log(knobV / SP_LO) / std::log(SP_HI / SP_LO);
    }
    const char* knobName() const { return kind ? "sync" : "spread"; }
    bool flash = false;           // the re-deal arrow just clicked (the wrapper's clock clears it after 150 ms)
    // 08b: SWEEP (sound only)
    bool sweepMode = false;       // the switch (its Live parameter echoes back as setSweepMode)
    bool sweeping = false;        // a SWEEP press is held
    double bandLo = 0, bandHi = 0;   // the band, 0 low .. 1 high (what was sent)
    static constexpr double SWX = 53, SWY = 11, SWW = 46, SWH = 10;      // the switch (mockup v22)
    static constexpr double RS = 52, SAFE_S = 0.15 * RS;               // HAND-PICKED: the SWEEP circle's radius (its words
                                                                       // fit in the well round any press), its middle
    // 08c (user 12-08: "I can't select a point from where to draw without already starting"): the aim ring. Inside it
    // the band's start follows the mouse round (a thin slice heard there, quietly); past it the start locks, further
    // out is stronger and swinging round widens; back inside: aiming again; let go inside: nothing is kept
    static constexpr double AIM = 0.4 * RS, AIM_STR = 0.35;             // HAND-PICKED: the ring (40 % of the radius); the
                                                                       // aim's slice at 0.35 (0.12 squared, about -18 dB)
    bool aiming() const { return sweeping && !out_ && aimed_; }
    static constexpr double LO_DEG = 135, HI_DEG = 405;                // low .. high round it (gesture D)
    static constexpr double BAND_MIN = 0.03;                           // HAND-PICKED: the band's least half-width
    void setSweepMode(bool on) { if (on != sweepMode) { sweepMode = on; backVersion++; } }
    // the SWEEP circle's centre: the press, kept far enough in for the circle and its words
    double scx() const { return std::max(WX + RS + 10, std::min(WX + S - RS - 10, px_)); }
    double scy() const { return std::max(WY + RS + 10, std::min(WY + SH - RS - 10, py_)); }

    CircleView(CircleSink* s, int k) : sink_(s) { kind = k; }

    static double midOf(int a) { return -90 + a * 120; }
    static int kFor(double al, int mm) { return mm <= 0 ? 0 : std::max(1, std::min(mm, (int)std::ceil(al * mm - 1e-9))); }
    int kAt(int a, double al) const {
        if (!haveMap[a]) return kFor(al, m[a]);
        return kmap[a][std::max(0, std::min(KN, (int)std::lround(al * KN)))];
    }
    void setKmap(int a, const int* k, int n) {
        if (a < 0 || a > 2) return;
        for (int i = 0; i <= KN; i++) kmap[a][i] = k[std::min(i, n - 1)];
        haveMap[a] = n > 0;
    }
    bool flashOff() { if (!flash) return false; flash = false; return true; }

    // the mouse: true when the view must repaint
    bool mouseDown(double x, double y) {
        if (kind == 0 && x >= SWX && x <= SWX + SWW && y >= SWY - 2 && y <= SWY + SWH + 2) {   // the switch
            const bool on = x >= SWX + SWW / 2;
            if (on != sweepMode && sink_) sink_->param("smode", on ? 1 : 0);   // (it echoes back)
            return false;
        }
        if (x < WX || x > WX + S || y < WY || y > WY + SH) return false;
        if (std::hypot(x - RDX, y - RDY) <= RDR) { flash = true; if (sink_) sink_->redeal(); return true; }
        if (kind == 0 && !sweepMode && knobV >= 0 && std::hypot(x - KX, y - KY) <= KR + 3) { knobGrab_ = 1; ky_ = y; k0_ = knobV; return true; }
        if (kind == 0 && sweepMode) {   // SWEEP: the slice pressed opens its circle round the press, no pause
            if (std::hypot(x - CX, y - CY) < SAFE) return false;
            track(x, y, false);
            held = sweeping = true; px_ = mx_ = x; py_ = my_ = y; out_ = aimed_ = false; cum_ = 0; strength = 0; safe = true;
            bandLo = bandHi = 0.5;
            if (sink_) sink_->sweep(arc, 0.5, 0.5, 0);   // (the brain deals its candidates once, now)
            return true;
        }
        held = true;
        return track(x, y);
    }
    bool mouseDrag(double x, double y) {
        if (knobGrab_) {   // HAND-PICKED: SPREAD doubles every 40 px up; SYNC 0.5 % a pixel (0 .. 70 in 140 px)
            const double dy = ky_ - y;
            double v = kind ? std::round(std::max(0.0, std::min(SY_HI, k0_ + dy * 0.5))) :
                              std::round(std::max(SP_LO, std::min(SP_HI, k0_ * std::exp2(dy / 40))) * 100) / 100;
            if (v != knobV) { knobV = v; if (sink_) sink_->param(knobName(), v); }
            return true;
        }
        if (sweeping) return sweepTo(x, y);
        return held && track(x, y);
    }
    bool mouseUp() {
        if (knobGrab_) { knobGrab_ = 0; return true; }
        if (!held) return false;
        if (sweeping && !out_ && sink_) sink_->sweep(arc, bandLo, bandHi, 0);   // (let go while aiming: nothing kept)
        held = false; sweeping = false;
        if (sink_) sink_->release();
        return true;
    }

    void paintBack(Painter& p) { d_.P = &p; back(); d_.P = nullptr; }
    void paintTop(Painter& p) { d_.P = &p; top(); d_.P = nullptr; }
    void paint(Painter& p) { paintBack(p); paintTop(p); }

    static const char* word(int k, int a) { static const char* W[2][3] = {{"ADD", "BLEND", "PRUNE"}, {"WOBBLE", "AMP", "CALM"}}; return W[k][a]; }
    // the pull in words (the header and the tag by the puck): the arc, where / how many, how strong
    static const char* bandWord(double f) { return f < 0.2 ? "low" : f < 0.4 ? "low mids" : f < 0.6 ? "mids" : f < 0.8 ? "high mids" : "high"; }
    std::string readout() const {
        static const char* LW[2][3] = {{"add", "blend", "prune"}, {"wobble", "amp", "calm"}};
        std::string s = LW[kind][arc];
        if (sweeping) {
            const std::string a = bandWord(bandLo), b = bandWord(bandHi);
            return s + " " + (a == b ? a : a + " .. " + b) + MIDDOT + pct(strength);
        }
        if (kind == 0) s += std::string(" ") + (along < 0.35 ? "low" : (along > 0.65 ? "high" : "mids"));
        else s += " " + std::to_string(kAt(arc, along));
        return s + MIDDOT + pct(strength);
    }
    std::string header() const {
        if (!held) return info;
        if (safe) return "safe";
        return readout();
    }

private:
    CircleSink* sink_;
    Draw d_;
    int knobGrab_ = 0;   // 1 the corner knob, 2 the movement circle's SWELL
    double ky_ = 0, k0_ = 0;
    double px_ = 0, py_ = 0, mx_ = 0, my_ = 0;   // SWEEP: the press, the mouse now
    bool out_ = false;                  // SWEEP: past the aim ring (the band's first edge is locked)
    bool aimed_ = false;                // SWEEP: out of the middle at least once (a start point is aimed)
    double a0_ = 0, cum_ = 0, last_ = 0;   // SWEEP: the first edge's angle, how far round since, the last angle

    static double ringDeg(double ang) {   // a screen angle onto the low .. high ring (the gap at the bottom: its nearer end)
        while (ang < 90) ang += 360;
        while (ang >= 450) ang -= 360;
        return std::max(LO_DEG, std::min(HI_DEG, ang));
    }
    bool sweepTo(double x, double y) {
        mx_ = x; my_ = y;
        const double dx = x - px_, dy = y - py_, d = std::hypot(dx, dy), ang = std::atan2(dy, dx) * 180 / kPi;
        safe = d < SAFE_S;
        double sent = 0;
        if (d < AIM) {   // aiming: the start follows the mouse round (in the very middle it stays)
            out_ = false; strength = 0;
            if (d >= SAFE_S) { aimed_ = true; a0_ = ringDeg(ang); }
            if (aimed_) {
                const double f = (a0_ - LO_DEG) / (HI_DEG - LO_DEG);
                bandLo = std::max(0.0, f - BAND_MIN); bandHi = std::min(1.0, f + BAND_MIN);
                sent = AIM_STR;
            }
        } else {
            if (!out_) { const bool was = aimed_; out_ = aimed_ = true; if (!was) a0_ = ringDeg(ang); cum_ = 0; last_ = ang; }
            double dd = ang - last_;   // swing round: the band widens from the locked start (unwrapped: it can go round)
            while (dd > 180) dd -= 360;
            while (dd < -180) dd += 360;
            cum_ += dd; last_ = ang;
            strength = std::min(1.0, (d - AIM) / (RS - AIM));
            const double e = std::max(LO_DEG, std::min(HI_DEG, a0_ + cum_));
            const double f0 = (a0_ - LO_DEG) / (HI_DEG - LO_DEG), f1 = (e - LO_DEG) / (HI_DEG - LO_DEG);
            bandLo = std::max(0.0, std::min(f0, f1) - BAND_MIN); bandHi = std::min(1.0, std::max(f0, f1) + BAND_MIN);
            sent = strength;
        }
        if (sink_) sink_->sweep(arc, bandLo, bandHi, sent);
        return true;
    }

    bool track(double x, double y, bool send = true) {
        const double dx = x - CX, dy = y - CY;
        double ang = std::atan2(dy, dx) * 180 / kPi;   // screen: -90 = up
        // the nearest arc by angle; along = place within it, the gaps snap to the nearer end
        int best = 0; double bestD = 1e9;
        for (int a = 0; a < 3; a++) {
            double dd = ang - midOf(a);
            while (dd > 180) dd -= 360;
            while (dd < -180) dd += 360;
            if (std::fabs(dd) < bestD) { bestD = std::fabs(dd); best = a; along = std::min(1.0, std::max(0.0, (dd + HALF) / (2 * HALF))); }
        }
        arc = best;
        const double d = std::sqrt(dx * dx + dy * dy);
        safe = d < SAFE;
        strength = safe ? 0 : std::min(1.0, (d - SAFE) / (R - SAFE));
        if (send && sink_) sink_->pull(arc, along, strength);
        return true;
    }

    void pt(double r, double deg, double& x, double& y) const { x = CX + r * std::cos(deg * kPi / 180); y = CY + r * std::sin(deg * kPi / 180); }

    // a band widening from 0.8 px at its left end to 5 px at its right end
    void band(double a0, double a1, double amount, const Col& c) {
        const int N = 40;
        const double end = a0 + (a1 - a0) * amount;
        d_.col(c);
        d_.P->newPath();
        for (int i = 0; i <= N; i++) {
            const double a = a0 + (end - a0) * i / N, t = 0.8 + 4.2 * (a - a0) / (a1 - a0);
            double x, y; pt(R + t / 2, a, x, y);
            if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y);
        }
        for (int i = N; i >= 0; i--) {
            const double a = a0 + (end - a0) * i / N, t = 0.8 + 4.2 * (a - a0) / (a1 - a0);
            double x, y; pt(R - t / 2, a, x, y);
            d_.P->lineTo(x, y);
        }
        d_.P->closePath();
        d_.P->fill();
    }

    // the arcs' pictures (08a, theme B, mockup v21): x, y = the picture's centre; 1 px strokes, round caps
    void bar(double x, double y0, double h, const Col& c) { d_.line(x, y0, x, y0 - h, c, 1); }
    void sign(int a, double x, double y, const Col& c) {
        if (kind == 0) {
            if (a == 0) { const double B[5][2] = {{-6, 5}, {-3, 8}, {0, 4}, {3, 9}, {6, 6}}; for (auto& b : B) bar(x + b[0], y + 4.5, b[1], c); }
            else if (a == 1) {   // bars, each with a dot where it was
                const double B[4][3] = {{-6, 8, 4}, {-2, 4, 8}, {2, 7, 3}, {6, 3, 7}};
                for (auto& b : B) { bar(x + b[0], y + 4.5, b[2], c); d_.disc(x + b[0], y + 4.5 - b[1], 0.75, c); }
            } else { bar(x - 4, y + 4.5, 8, c); bar(x + 4, y + 4.5, 5, c); }
            return;
        }
        if (a == 0) {   // a wave
            d_.col(c); d_.P->lineWidth(1); d_.P->newPath();
            for (int i = 0; i <= 30; i++) {
                const double t = i / 30.0, px = x - 9 + 18 * t, py = y - 4 * std::sin(t * 1.5 * 2 * kPi);
                if (i == 0) d_.P->moveTo(px, py); else d_.P->lineTo(px, py);
            }
            d_.P->stroke();
        } else if (a == 1) { const double H5[5] = {3, 6, 8.5, 6, 3}; for (int i = 0; i < 5; i++) bar(x - 6 + i * 3, y + 4, H5[i], c); }
        else d_.line(x - 9, y, x + 9, y, c, 1);
    }

    void back() {
        d_.box(0, 0, W, H, 0, C::bg);
        d_.box(PX, PY, PW, PH, 1, C::panel);
        d_.title(PX, PY, kind == 0 ? "SOUND" : "MOVEMENT");
        if (kind == 0) {   // 08b: WHEEL | SWEEP (mockup v22)
            d_.box(SWX + 0.5, SWY + 0.5, SWW - 1, SWH - 1, 1.5, C::well);
            d_.frame(SWX + 0.5, SWY + 0.5, SWW - 1, SWH - 1, 1.5, C::track, 1, 0.7);
            for (int k = 0; k < 2; k++) {
                const double bx = SWX + k * SWW / 2;
                const bool on = (k == 1) == sweepMode;
                if (on) d_.box(bx + 1.2, SWY + 1.2, SWW / 2 - 2.4, SWH - 2.4, 1, C::accent, 0.25);
                d_.text(k ? "SWEEP" : "WHEEL", bx + SWW / 4, SWY + 6.6, 5, on ? C::accent : C::label, BOLDF, 1, 1, 0.2);
            }
        }
        d_.box(WX, WY, S, SH, 1, C::well);
        d_.line(WX, CY, WX + S, CY, C::grid, 0.6);
        d_.line(CX, WY, CX, WY + SH, C::grid, 0.6);
        d_.ring(CX, CY, R * 0.5, C::grid, 0.6);
        d_.P->dash(1.5, 2); d_.ring(CX, CY, R * 0.75, C::grid, 0.6); d_.P->dash(0, 0);
        for (int a = 0; a < 3; a++) {
            const double mid = midOf(a);
            double x0, y0, x1, y1; pt(R * 0.16, mid - 60, x0, y0); pt(R + 7, mid - 60, x1, y1);
            d_.line(x0, y0, x1, y1, C::divider, 0.8);
            band(mid - HALF, mid + HALF, 1, C::track);
        }
    }

    // the re-deal button (05a, mockup v10): a round arrow, clockwise from -52 to 262 degrees (about 330), its head a
    // triangle on the arc's end pointing along it (0.8 of the old head: the gap is small); just clicked: accent, a halo
    void redealArrow() {
        const double RA = 4.2, A0 = -52, A1 = 262, K = 0.8;
        const Col& c = flash ? C::accent : C::label;
        if (flash) d_.disc(RDX, RDY, RA + 2.5, C::accent, 0.22);
        d_.col(c); d_.P->lineWidth(1.3); d_.P->newPath();
        for (int i = 0; i <= 36; i++) {
            const double a = (A0 + (A1 - A0) * i / 36) * kPi / 180, x = RDX + RA * std::cos(a), y = RDY + RA * std::sin(a);
            if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y);
        }
        d_.P->stroke();
        const double ae = A1 * kPi / 180, ex = RDX + RA * std::cos(ae), ey = RDY + RA * std::sin(ae);
        const double tx = -std::sin(ae), ty = std::cos(ae), nx = std::cos(ae), ny = std::sin(ae);   // along, outward
        d_.P->newPath();
        d_.P->moveTo(ex + tx * 2.6 * K, ey + ty * 2.6 * K);
        d_.P->lineTo(ex - tx * 1.4 * K + nx * 2.6 * K, ey - ty * 1.4 * K + ny * 2.6 * K);
        d_.P->lineTo(ex - tx * 1.4 * K - nx * 2.6 * K, ey - ty * 1.4 * K - ny * 2.6 * K);
        d_.P->closePath(); d_.P->fill();
    }

public:
    // the held arc's slice (06b, user 12-06): between its divider lines, from the safe ring to the arc; accent at
    // SLICE_LO .. SLICE_HI opacity with the strength (HAND-PICKED, mockup v11)
    static constexpr double SLICE_LO = 0.04, SLICE_HI = 0.18;
    double sliceAlpha() const { return held && !safe ? SLICE_LO + (SLICE_HI - SLICE_LO) * strength : 0; }
    // the arcs' end words (06b): along's meaning at each end
    const char* endWord(int a, int end) const {
        static const char* W[2][3][2] = {{{"low", "high"}, {"low", "high"}, {"low", "high"}},   // (08b: blend aims too)
                                         {{"few", "all"}, {"few", "all"}, {"few", "all"}}};
        return W[kind][a][end];
    }
    void endWordAt(int a, int end, double& x, double& y) const { pt(R - 12, midOf(a) + (end ? HALF - 9 : -HALF + 9), x, y); }   // (08a: R - 12)
    static constexpr double END_SIZE = 4.4, WORD_SIZE = 4.8;   // agreed (12-07, mockup v15): 0.8x
    // the tag by the puck (08a): its box (x, y, w, h)
    void tagBox(double& x, double& y, double& w, double& h) const {
        double px, py; pt(SAFE + (R - SAFE) * strength, midOf(arc) - HALF + 2 * HALF * along, px, py);
        w = readout().size() * 4.2 + 8; h = 11;
        const bool left = px > CX;   // (toward the middle, so it stays in the well)
        x = left ? px - w - 8 : px + 8; y = py - 16;
        x = std::max(WX + 2, std::min(WX + S - 2 - w, x)); y = std::max(WY + 2, std::min(WY + SH - 2 - h, y));
    }
private:
    // SWEEP (08b, mockup v22 #lines-sweep): the held arc's circle over the wheel: frequency round it, the band swept,
    // the strength ring, the puck, the arc's word, the read-out tag at the bottom
    void sweepTop() {
        d_.box(WX, WY, S, SH, 1, C::well);
        const double cx = scx(), cy = scy(), r = RS;
        auto arcPath = [&](double rr, double b0, double b1) {
            d_.P->newPath();
            for (int i = 0; i <= 48; i++) { const double a = (b0 + (b1 - b0) * i / 48) * kPi / 180; const double x = cx + rr * std::cos(a), y = cy + rr * std::sin(a); if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y); }
        };
        d_.col(C::track); d_.P->lineWidth(2.6); arcPath(r, LO_DEG, HI_DEG); d_.P->stroke();
        const char* LW[3] = {"low", "mids", "high"};
        const double LA[3] = {LO_DEG, 270, HI_DEG}, LDX[3] = {-6, 0, 6};
        for (int i = 0; i < 3; i++) d_.text(LW[i], cx + (r + 7) * std::cos(LA[i] * kPi / 180) + LDX[i], cy + (r + 7) * std::sin(LA[i] * kPi / 180) + 2, END_SIZE, C::dim, SANS, 1);
        if (!out_) d_.disc(cx, cy, AIM, C::accent, 0.06);   // the aim ring (lit while aiming)
        d_.P->dash(2, 2); d_.ring(cx, cy, AIM, out_ ? C::dim : C::accent, 0.8); d_.P->dash(0, 0);
        if (aimed_) {   // the start point on the ring
            double sx, sy; sx = cx + r * std::cos(a0_ * kPi / 180); sy = cy + r * std::sin(a0_ * kPi / 180);
            if (!out_) { d_.col(C::accent, 0.8); d_.P->lineWidth(3); arcPath(r, a0_ - 4, a0_ + 4); d_.P->stroke(); }
            d_.disc(sx, sy, 2.6, C::text);
        }
        if (out_) {
            const double b0 = LO_DEG + (HI_DEG - LO_DEG) * bandLo, b1 = LO_DEG + (HI_DEG - LO_DEG) * bandHi, rd = AIM + (r - AIM) * strength;
            {
                d_.col(C::accent, 0.2); arcPath(rd, b0, b1); d_.P->lineTo(cx, cy); d_.P->closePath(); d_.P->fill();
                d_.P->dash(2, 2); d_.ring(cx, cy, rd, C::accent, 0.6, 0.8); d_.P->dash(0, 0);
            }
            d_.col(C::accent); d_.P->lineWidth(3); arcPath(r, b0, b1); d_.P->stroke();
        }
        d_.text(word(kind, arc), cx, cy + 20, WORD_SIZE + 1.2, C::text, BOLDF, 1, 1, 0.64);
        const double mx = cx + (mx_ - px_), my = cy + (my_ - py_);   // the puck: where the mouse is, from the press
        d_.disc(cx, cy, 2, C::label);
        d_.disc(mx, my, 4.4, C::well); d_.ring(mx, my, 4.4, C::text, 1.4); d_.disc(mx, my, 2, C::accent);
        const std::string t = out_ ? readout() : aimed_ ? std::string("aim ") + bandWord((bandLo + bandHi) / 2) : std::string(word(kind, arc)) + MIDDOT + "aim";
        const double tw = t.size() * 4.2 + 8, tx = std::max(WX + 2, std::min(WX + S - 2 - tw, cx - tw / 2)), ty = WY + SH - 13;
        d_.box(tx, ty, tw, 11, 0, C::text);
        d_.text(t, tx + 4, ty + 8, 6.5, C::bg, MONOF, 0);
    }
    void top() {
        redealArrow();
        if (sweeping) { sweepTop(); d_.text(info, PX + PW - 8, PY + 15, 7.5, C::text, MONOF, 2); return; }
        if (const double al = sliceAlpha()) {
            const double a0 = midOf(arc) - 60, a1 = midOf(arc) + 60;
            d_.col(C::accent, al); d_.P->newPath();
            for (int i = 0; i <= 30; i++) { double x, y; pt(R, a0 + (a1 - a0) * i / 30, x, y); if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y); }
            for (int i = 30; i >= 0; i--) { double x, y; pt(SAFE, a0 + (a1 - a0) * i / 30, x, y); d_.P->lineTo(x, y); }
            d_.P->closePath(); d_.P->fill();
        }
        for (int a = 0; a < 3; a++) for (int e = 0; e < 2; e++) {
            double x, y; endWordAt(a, e, x, y);
            d_.text(endWord(a, e), x, y + 1.6, END_SIZE, held && !safe && a == arc ? C::label : C::dim, SANS, 1);
        }
        if (kind == 0 && knobV >= 0 && !sweepMode) {   // the corner knob (08b: not in SWEEP), its name and value right-aligned under it
            d_.knob(KX, KY, KR, knobFrac());
            char b[16];
            if (kind) std::snprintf(b, sizeof b, "%d %%", (int)std::lround(knobV)); else std::snprintf(b, sizeof b, "%.1f oct", knobV);
            d_.text(kind ? "SYNC" : "SPREAD", WX + S - 3, WY + SH - 8.5, 6.2, C::label, SANS, 2, 1, 0.25);
            d_.text(b, WX + S - 3, WY + SH - 2.5, 6, C::text, MONOF, 2);
        }
        // the header
        d_.text(kind == 0 ? info : header(), PX + PW - 8, PY + 15, 7.5, C::text, MONOF, 2);   // (08b: SOUND's switch is there;
                                                                                           // the tag by the puck reads the pull)
        for (int a = 0; a < 3; a++) {
            const bool on = held && a == arc;
            if (on && !safe && along > 0.002) band(midOf(a) - HALF, midOf(a) + HALF, along, C::accent);
            double x, y; pt(R * 0.55, midOf(a), x, y);
            const Col& c = on ? C::text : C::label;
            sign(a, x, y - 4, c);
            d_.text(word(kind, a), x, y + 8, WORD_SIZE, c, BOLDF, 1, 1, 0.64);
        }
        d_.disc(CX, CY, SAFE, C::panel);
        d_.ring(CX, CY, SAFE, held && safe ? C::accent : C::track, 0.9);
        if (held && safe) {
            d_.disc(CX, CY, SAFE, C::accent, 0.18);
            d_.disc(CX, CY, 3.4, C::text);
        } else if (held) {
            double px, py; pt(SAFE + (R - SAFE) * strength, midOf(arc) - HALF + 2 * HALF * along, px, py);
            d_.P->dash(2, 1.5); d_.line(CX, CY, px, py, C::accent, 1); d_.P->dash(0, 0);
            d_.disc(px, py, 9, C::accent, 0.14);
            d_.disc(px, py, 4.2, C::text);
            d_.ring(px, py, 4.2, C::accent, 1.4);
            d_.disc(CX, CY, 2, C::label);
            double tx, ty, tw, th; tagBox(tx, ty, tw, th);   // the read-out tag (square corners: the theme)
            d_.box(tx, ty, tw, th, 0, C::text);
            d_.text(readout(), tx + 4, ty + 8, 6.5, C::bg, MONOF, 0);
        } else {
            d_.disc(CX, CY, 2.4, C::label);
        }
    }
};

}  // namespace shd
