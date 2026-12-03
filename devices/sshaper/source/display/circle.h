// Sshaper display: a shaping circle (mockup v04: SOUND on the left, MOVEMENT on the right). The box is the panel's
// column, 155 x 169: the background margin, the panel (4, 4, 147, 161) with its title and header, and the square
// well the circle fills.
//
//   Three arcs, clockwise from the top: add (+), then blend (two rings, sound) or change (a wave, movement), then
//   prune (-). Each arc widens from its left end to its right end (seen from the centre): a few elements .. a lot.
//   Press anywhere in the well and drag: the angle picks the arc and how far along it (K of the deal's M elements),
//   the distance from the centre is the strength. Letting go commits (the engine decides; nothing if ~0 %).
//   Header: the counts at rest ("23 blocks"), the pull while held ("+9 · 60 %").
//
// in:  deal <m0> <m1> <m2> (the deal's sizes, arcs 0..2), info <text...> (the header at rest)
// out: Sink::pull(arc, along, strength), Sink::release()
#pragma once
#include "draw.h"

#include <algorithm>
#include <string>

namespace shd {

struct CircleSink {
    virtual ~CircleSink() {}
    virtual void pull(int arc, double along, double strength) = 0;
    virtual void release() = 0;
};

class CircleView {
public:
    static constexpr double W = 155, H = 169;
    static constexpr double PX = 4, PY = 4, PW = 147, PH = 161;
    static constexpr double S = PW - 16, WX = PX + 8, WY = 27;          // the square well
    static constexpr double CX = WX + S / 2, CY = WY + S / 2, R = S / 2 - 11;
    static constexpr double HALF = 54;                                  // each arc spans 108 degrees, 12 apart

    int kind = 0;                 // 0 sound, 1 movement
    int m[3] = {0, 0, 0};
    std::string info;
    bool held = false;
    int arc = 0;
    double along = 0, strength = 0;
    unsigned backVersion = 1;     // the stored back layer is out of date when this moves

    CircleView(CircleSink* s, int k) : sink_(s) { kind = k; }

    static double midOf(int a) { return -90 + a * 120; }
    static int kFor(double al, int mm) { return mm <= 0 ? 0 : std::max(1, std::min(mm, (int)std::ceil(al * mm - 1e-9))); }

    // the mouse: true when the view must repaint
    bool mouseDown(double x, double y) {
        if (x < WX || x > WX + S || y < WY || y > WY + S) return false;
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
        const char* signs[2][3] = {{"+", "blend ", MINUS}, {"+", "change ", MINUS}};
        return std::string(signs[kind][arc]) + std::to_string(kFor(along, m[arc])) + MIDDOT + pct(strength);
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
        strength = std::min(1.0, std::sqrt(dx * dx + dy * dy) / R);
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

    void top() {
        // the header
        d_.text(header(), PX + PW - 8, PY + 15, 7.5, C::text, MONOF, 2);
        for (int a = 0; a < 3; a++) {
            const bool on = held && a == arc;
            if (on && along > 0.002) band(midOf(a) - HALF, midOf(a) + HALF, along, C::accent);
            double x, y; pt(R * 0.55, midOf(a), x, y);
            sign(a, x, y, on ? C::text : C::label);
        }
        if (held) {
            double px, py; pt(R * strength, midOf(arc) - HALF + 2 * HALF * along, px, py);
            d_.P->dash(2, 1.5); d_.line(CX, CY, px, py, C::accent, 1); d_.P->dash(0, 0);
            d_.disc(px, py, 9, C::accent, 0.14);
            d_.disc(px, py, 4.2, C::text);
            d_.ring(px, py, 4.2, C::accent, 1.4);
            d_.disc(CX, CY, 2, C::label);
        } else {
            d_.disc(CX, CY, 9, C::accent, 0.14);
            d_.disc(CX, CY, 3.4, C::label);
        }
    }
};

}  // namespace shd
