// Sshaper display (09a, user 12-08, mockup v24/c): the show-case. While a wheel's sweep is held it covers the whole
// middle section (the header's panel and the page under it, 155 .. 715 x 4 .. 165) and shows what the pull does to
// the sound: the spectrum (the note at the left, SWEEP_TOP octaves over it at the right), every tone as a bar (noise a
// soft hill as wide as its band), the band shaded, the level each tone has while held (the old level dark behind
// it, candidates dashed until they come in), and for MOVEMENT the motion the pull gives the tones it picks (WOBBLE a
// wavy cap as deep as the pull, AMP the dip's range dashed under the top). Its title line says what, how fast,
// where and how much; the next step is on the right (the words that were on the wheel). It goes on let-go.
//
// in:  tones <f dB layer width flags ...> (tones.h, from sshaper~ at the press), gesture (from the held wheel)
// It draws nothing it is not told; it takes no clicks (the held wheel keeps the mouse).
#pragma once
#include "draw.h"
#include "tones.h"

#include <algorithm>
#include <string>
#include <vector>

namespace shd {

class ShowView {
public:
    static constexpr double W = 560, H = 161;          // the middle section from the header's panel down (mockup v24/c)
    static constexpr double M = 6;                     // HAND-PICKED (mockup v24/c): the well's margin
    static constexpr double FLOOR_DB = -48;            // HAND-PICKED (mockup v24/c): a bar's foot; 0 dB fills the height
    std::vector<ToneDot> tones;
    Gesture g;

    void setTones(const double* a, int n) { readTones(tones, a, n); }
    // the spectrum's box
    double L() const { return M + 12; }
    double Wd() const { return W - 2 * M - 24; }
    double B() const { return H - M - 14; }
    double T0() const { return M + 24; }
    double xOf(double f) const { return L() + Wd() * f; }
    int picked() const { int n = 0; for (const ToneDot& t : tones) if (g.picks(t)) n++; return n; }
    std::string titleLine() const {
        std::string s = gestureWord(g.kind, g.arc);
        if (g.kind == 1 && g.arc < 2) s += std::string(MIDDOT) + speedWord(g.arc, g.speed);
        if (g.aimed) s += std::string(MIDDOT) + octWords(g.lo, g.hi);
        if (g.out) s += std::string(MIDDOT) + g.amount();
        return s;
    }
    // where the band is, by harmonic number over the note (1 the note, 2 an octave up ...)
    static std::string octWords(double lo, double hi) {
        auto h = [](double f) { char b[16]; const double x = std::pow(2.0, f * TOP_OCT); std::snprintf(b, sizeof b, x < 10 ? "%.1f" : "%.0f", x); return std::string(b); };
        return "harmonic " + h(lo) + " .. " + h(hi);
    }

    void paint(Painter& p) {
        d_.P = &p;
        d_.box(0, 0, W, H, 0, C::panel);
        d_.box(M, M, W - 2 * M, H - 2 * M, 1, C::well);
        d_.text(titleLine(), M + 8, M + 13, 7.5, C::text, BOLDF, 0);
        d_.text(g.step(picked()), W - M - 8, M + 13, 6.5, g.out ? C::label : C::accent, SANS, 2);
        const double b = B(), t0 = T0(), hb = b - t0;
        for (int o = 0; o <= (int)TOP_OCT; o++) {   // the octaves: harmonic 1, 2, 4 .. 128
            const double x = xOf(o / TOP_OCT);
            d_.line(x, t0, x, b, C::divider, 0.5);
            d_.text(std::to_string(1 << o), x + 2, b + 9, 6, C::dim, SANS, 0);
        }
        if (g.aimed) {
            const double x0 = xOf(g.lo), x1 = xOf(g.hi);
            d_.box(x0, t0, x1 - x0, hb, 0, C::accent, g.out ? 0.10 : 0.05);
            d_.line(x0, t0, x0, b, C::accent, 0.6, 0.5); d_.line(x1, t0, x1, b, C::accent, 0.6, 0.5);
        }
        for (const ToneDot& t : tones) {
            if (t.f > 1.0001f) continue;
            const bool cand = t.cand(), inb = g.out && g.inBand(t), pick = g.picks(t);
            if (cand && (g.kind != 0 || g.arc == 2 || !g.inBand(t))) continue;   // (candidates: only the band's)
            const double full = hb * std::max(0.0, (t.db - FLOOR_DB) / -FLOOR_DB), sh = std::max(0.0, std::min(1.0, g.share(t)));
            const double x = xOf(t.f), h = full * sh;
            const bool moving = t.wob() || t.drift();
            const Col& c = pick ? (cand || g.kind == 1 ? C::accent : C::text) : moving ? C::accent : C::label;
            const double ca = pick ? 1 : moving ? 0.55 : 0.75;
            if (t.noise()) {
                const double hw = std::max(1.5, Wd() * t.w / TOP_OCT / 2);
                if (!cand && inb && sh < 0.999) hill(x, hw, full, nullptr, &C::track, 0.6, false);   // what it was
                if (cand) hill(x, hw, full, nullptr, &C::accent, 0.45, true);
                if (h > 0.2) { hill(x, hw, h, &c, nullptr, 0.22 * ca, false); hill(x, hw, h, nullptr, &c, 0.8 * ca, false); }
            } else {
                if (!cand && inb && sh < 0.999) d_.line(x, b, x, b - full, C::divider, 2);   // what it was, dark behind
                if (cand) { d_.P->dash(1.2, 1.2); d_.line(x, b, x, b - full, C::accent, 0.5, 0.35); d_.P->dash(0, 0); }
                if (h > 0.2) d_.line(x, b, x, b - h, c, 2, ca);
            }
            if (pick && g.kind == 1 && g.arc == 0 && h > 1) {   // WOBBLE: a wavy cap, as wide as the pull is deep
                const double a = 1 + 3 * g.str;
                d_.col(C::accent); d_.P->lineWidth(0.8); d_.P->newPath();
                for (int i = 0; i <= 12; i++) { const double y = b - h - 2 - 8.0 * i / 12; const double xx = x + a * std::sin(i * kPi / 3); if (i) d_.P->lineTo(xx, y); else d_.P->moveTo(xx, y); }
                d_.P->stroke();
            }
            if (pick && g.kind == 1 && g.arc == 1 && h > 1) {   // AMP: the dip's range under the top
                const double dip = h * (1 - std::pow(10.0, -g.str * 24 / 20));   // (brain.h DRIFT_TOP)
                d_.P->dash(1.2, 1); d_.line(x + 2.2, b - h, x + 2.2, b - h + dip, C::accent, 0.8); d_.P->dash(0, 0);
            }
        }
        d_.P = nullptr;
    }

private:
    Draw d_;
    // a noise band: a soft hill (a Gaussian) x +- hw wide, h tall, filled or outlined
    void hill(double x, double hw, double h, const Col* fill, const Col* stroke, double a, bool dashed) {
        const double b = B();
        d_.P->newPath(); d_.P->moveTo(x - hw, b);
        for (int k = 0; k <= 24; k++) { const double u = k / 24.0, e = std::exp(-std::pow((u - 0.5) * 4, 2)); d_.P->lineTo(x - hw + 2 * hw * u, b - h * e); }
        d_.P->lineTo(x + hw, b);
        if (fill) { d_.col(*fill, a); d_.P->fill(); }
        else if (stroke) { d_.col(*stroke, a); d_.P->lineWidth(0.6); if (dashed) d_.P->dash(1.2, 1.2); d_.P->stroke(); d_.P->dash(0, 0); }
    }
};

}  // namespace shd
