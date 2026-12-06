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
//   The sound circle's well holds the SPREAD dial in its bottom-left corner (06a, agreed 12-06: how far around the +
//   arc's aim new tones land); Live's own dial sits there and this view draws its label and value beside it.
//
// in:  deal <m0> <m1> <m2> (the deal's sizes, arcs 0..2), kmap <arc> <k0 .. k100>, info <text...> (the header at rest),
//      spread <octaves> (the SPREAD dial's value, sound only)
// out: Sink::pull(arc, along, strength), Sink::release(), Sink::redeal()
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
};

class CircleView {
public:
    static constexpr double W = 155, H = 169;
    static constexpr double PX = 4, PY = 4, PW = 147, PH = 161;
    static constexpr double S = PW - 16, WX = PX + 8, WY = 27;          // the square well
    static constexpr double CX = WX + S / 2, CY = WY + S / 2, R = S / 2 - 11;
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
    double spread = -1;           // the SPREAD dial's value in octaves (06a; < 0: not shown)
    static constexpr double SPX = WX + 12, SPY = WY + S - 12;          // the SPREAD dial's centre (build_device.py)
    bool flash = false;           // the re-deal arrow just clicked (the wrapper's clock clears it after 150 ms)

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
        if (x < WX || x > WX + S || y < WY || y > WY + S) return false;
        if (std::hypot(x - RDX, y - RDY) <= RDR) { flash = true; if (sink_) sink_->redeal(); return true; }
        held = true;
        return track(x, y);
    }
    bool mouseDrag(double x, double y) { return held && track(x, y); }
    bool mouseUp() {
        if (!held) return false;
        held = false;
        if (sink_) sink_->release();
        return true;
    }

    void paintBack(Painter& p) { d_.P = &p; back(); d_.P = nullptr; }
    void paintTop(Painter& p) { d_.P = &p; top(); d_.P = nullptr; }
    void paint(Painter& p) { paintBack(p); paintTop(p); }

    std::string header() const {
        if (!held) return info;
        if (safe) return "safe";
        const char* signs[2][3] = {{"+", "blend ", MINUS}, {"+", "change ", MINUS}};
        if (kind == 0 && arc == 0)   // 06a: the sound + arc says where the new tones aim (its whole deal is taken)
            return std::string("+ ") + (along < 0.35 ? "low" : (along > 0.65 ? "high" : "mids")) + MIDDOT + pct(strength);
        return std::string(signs[kind][arc]) + std::to_string(kAt(arc, along)) + MIDDOT + pct(strength);
    }

private:
    CircleSink* sink_;
    Draw d_;

    bool track(double x, double y) {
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
        if (sink_) sink_->pull(arc, along, strength);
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

    void sign(int a, double x, double y, const Col& c) {
        const double k = 4.2;
        d_.col(c);
        if (a == 0) { d_.line(x - k, y, x + k, y, c, 1.6); d_.line(x, y - k, x, y + k, c, 1.6); return; }
        if (a == 2) { d_.line(x - k, y, x + k, y, c, 1.6); return; }
        if (kind == 0) { d_.ring(x - 2.4, y, 3.6, c, 1.3); d_.ring(x + 2.4, y, 3.6, c, 1.3); return; }
        d_.P->lineWidth(1.4); d_.P->newPath();   // a wave that grows: a new range and speed
        for (int i = 0; i <= 24; i++) {
            const double t = i / 24.0, px = x - 6 + 12 * t, py = y - 3 * std::sin(t * 2 * kPi) * (0.5 + t * 0.9);
            if (i == 0) d_.P->moveTo(px, py); else d_.P->lineTo(px, py);
        }
        d_.P->stroke();
    }

    void back() {
        d_.box(0, 0, W, H, 0, C::bg);
        d_.box(PX, PY, PW, PH, 1, C::panel);
        d_.title(PX, PY, kind == 0 ? "SOUND" : "MOVEMENT");
        d_.box(WX, WY, S, S, 1, C::well);
        d_.line(WX, CY, WX + S, CY, C::grid, 0.6);
        d_.line(CX, WY, CX, WY + S, C::grid, 0.6);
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

    void top() {
        redealArrow();
        if (kind == 0 && spread >= 0) {   // the SPREAD dial's label and value, right of the dial
            char b[16]; std::snprintf(b, sizeof b, "%.1f oct", spread);
            d_.text("SPREAD", SPX + 10, SPY - 2, 6.8, C::label, SANS, 0, 1, 0.25);
            d_.text(b, SPX + 10, SPY + 7, 6.5, C::text, MONOF, 0);
        }
        // the header
        d_.text(header(), PX + PW - 8, PY + 15, 7.5, C::text, MONOF, 2);
        for (int a = 0; a < 3; a++) {
            const bool on = held && a == arc;
            if (on && !safe && along > 0.002) band(midOf(a) - HALF, midOf(a) + HALF, along, C::accent);
            double x, y; pt(R * 0.55, midOf(a), x, y);
            sign(a, x, y, on ? C::text : C::label);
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
        } else {
            d_.disc(CX, CY, 2.4, C::label);
        }
    }
};

}  // namespace shd
