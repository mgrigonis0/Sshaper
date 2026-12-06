// Sshaper display: the SHAPE page's body (mockup v10; the page was "EQ" until 05a): the EQ curve over frequency, the
// filter as one more handle, the filter envelope and the volume envelope (AMP). The box is 422 x 142 at the device's
// (243, 27), right of the SHAPE page's left column (EQ FOLLOW, SLOPE); it is shown on the SHAPE page only.
//
//   The curve is measured from the played note (agreed 12-04: it follows the note; 05a: as far as EQ FOLLOW says). The picture is pinned to the
//   note (user, 12-04, build 04e): 2 octaves under it .. 10 above, so the curve, the handles and the partials stay put
//   and only the Hz labels underneath slide when another note is played (A2 until then). Handles: L (low
//   shelf), 1, 2 and 3 (bumps; 3 from 05a), H (high shelf): drag sideways = where, up/down = how much; alt-drag a bump
//   up/down = its Q (05a); F (the filter's cutoff): sideways = where, up/down = resonance. Double-click a handle: back to
//   flat (a bump's Q too; F: its default, 15 kHz at A2, no resonance).
//   EQ FOLLOW (05a) under 100 %: the curve and the filter slide with the note only that much; the rest of the way they
//   stay where they sit for the anchor note, so on another note they move on this picture (the engine's eqShift).
//   FILTER and AMP (Operator-style, user 12-04, build 04f): square nodes initial, peak, sustain, end, each a time
//   (sideways: the segment before it, 0 ms .. 10 s, 06b) and a level (up / down); FILTER levels are 0 .. 1 of its AMOUNT
//   (06b, Operator-style, agreed 12-06: the knob at the FILTER well's top right, -6 .. +6 octaves from the cutoff F;
//   drag up / down, double-click: +3), AMP levels dB. A diamond in each segment's middle bends it (up / down; double-click: even), drawn as the engine shapes it.
//   The sound's partials stand faintly under the curve.
//
// in:  set <name> <value> (each parameter's value, echoed by Live; also eqfol, anchor, fslope), note <midi>,
//      partials <o dB  o dB ...>
// out: Sink::param(name, value) (to the hidden Live parameters; they echo back)
#pragma once
#include "draw.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

namespace shd {

struct EqSink {
    virtual ~EqSink() {}
    virtual void param(const char* name, double v) = 0;
};

// the curve's shape: the same formulas as the engine's (Engine::eqDb, Engine::filterDb; the display test checks).
// p: lo o, lo g, b1 o, b1 g, b2 o, b2 g, hi o, hi g, b3 o, b3 g, q1, q2, q3 (a bump is 0.5 / Q octaves wide)
inline double eqCurve(double o, const double* p) {
    double d = p[1] / (1 + std::exp(4 * (o - p[0])));
    const int B[3][3] = {{2, 3, 10}, {4, 5, 11}, {8, 9, 12}};
    for (const auto& b : B) {
        const double w = 0.5 / std::max(0.05, p[b[2]]), x = (o - p[b[0]]) / w;
        d += p[b[1]] * std::exp(-x * x);
    }
    d += p[7] / (1 + std::exp(-4 * (o - p[6])));
    return d;
}
// an envelope segment's shape: the same as the engine's (synth.h envShape; the display test checks)
inline double envShape(double u, double c) {
    u = u < 0 ? 0 : (u > 1 ? 1 : u);
    const double g = c >= 0 ? 1 - std::pow(1 - u, 1 + 3 * c) : std::pow(u, 1 - 3 * c);
    return g * g * (3 - 2 * g);
}
inline double filterCurve(double x, double res, double slope = 12) {
    double d = x > 0 ? -slope * x : 0;
    if (res > 0 && x > -1 && x < 1) d += res * 12 * std::exp(-(x / 0.25) * (x / 0.25));
    return d;
}

class EqView {
public:
    static constexpr double W = 422, H = 142, PANEL_H = 138;
    static constexpr double GX = 8, GY = 0, GW = 236, GH = 134;         // the curve's well
    static constexpr double EX = 256, EW = 158, EH = 65, EY0 = 0, EY1 = 69;   // the two envelopes' wells
    static constexpr double DBR = 18, FOFF = 10, FDEF = 7.09;           // the curve's dB range; the filter's "open"; its
                                                                        // default (agreed 12-05: 15 kHz at A2)
    static constexpr double Q0 = 0.5 / 0.6, Q_LO = 0.3, Q_HI = 6;       // a bump's Q: default (the old 0.6-octave width);
                                                                        // HAND-PICKED range
    static constexpr double AMT_LO = -6, AMT_HI = 6, AMT_DEF = 3;    // the FILTER envelope's AMOUNT, octaves (build_device.py)
    static constexpr double KX = EX + EW - 10, KY = EY0 + 11, KR = 6.2;   // its knob (mockup v11)
    static constexpr int NH = 6;                                        // the handles: L, 1, 2, 3, H, F
    static constexpr double O_LO = -2, O_HI = 10;                       // the axis: octaves from the note (the handles' range)
    // the parameters, by name (message names; Live parameter units: octaves from the note, dB, 0..1, ms)
    enum P { LO, LG, B1O, B1G, B2O, B2G, HO, HG, FO, FR, FES, FEA, FED, FEH, FER, AA, AD, AS, AR,
             FEP, FEE, FCA, FCD, FCR, AI, AP, AE, ACA, ACD, ACR,   // (04f: the Operator-style envelopes' peak, end, bends)
             B3O, B3G, Q1, Q2, Q3, EQFOL, ANCHOR, FSLOPE,   // (05a: bump 3, the bumps' Q, EQ FOLLOW, the anchor, slope)
             FEAMT, NP };                                  // (06b: the FILTER envelope's AMOUNT)
    static const char* name(int i) {
        static const char* N[NP] = {"eqlo", "eqlg", "eq1o", "eq1g", "eq2o", "eq2g", "eqho", "eqhg", "eqfo", "eqfr",
                                    "fes", "fea", "fed", "feh", "fer", "aa", "ad", "as", "ar",
                                    "fep", "fee", "fca", "fcd", "fcr", "ai", "ap", "ae", "aca", "acd", "acr",
                                    "eq3o", "eq3g", "eq1q", "eq2q", "eq3q", "eqfol", "anchor", "fslope", "feamt"};
        return N[i];
    }
    double v[NP] = {0, 0, 2, 0, 4, 0, 6, 0, FDEF, 0, 0, 5, 300, 0.4, 200, 5, 300, 0, 80, 1, 0, 0, 0, 0, -60, 0, -60, 0, 0, 0,
                    5, 0, Q0, Q0, Q0, 100, 45, 0, AMT_DEF};
    int note = 45;
    std::vector<double> partials;   // o, dB pairs (dB against the fundamental)
    unsigned backVersion = 1;

    explicit EqView(EqSink* s) : sink_(s) {}

    // ---- in
    bool set(const char* n, double x) {
        for (int i = 0; i < NP; i++) if (!std::strcmp(n, name(i))) { if (v[i] != x) { v[i] = x; backVersion++; return true; } return false; }
        return false;
    }
    void setNote(int n) { if (n != note) { note = n; backVersion++; } }
    void setPartials(const std::vector<double>& p) { partials = p; backVersion++; }

    // ---- where things are
    double noteHz() const { return 440.0 * std::pow(2.0, (note - 69) / 12.0); }
    static double xOfO(double o) { return GX + 6 + (GW - 12) * (o - O_LO) / (O_HI - O_LO); }
    static double oOfX(double x) { return O_LO + (x - GX - 6) / (GW - 12) * (O_HI - O_LO); }
    double xOfHz(double f) const { return xOfO(std::log2(std::max(1.0, f) / noteHz())); }
    static double yOfDb(double d) { return GY + GH / 2 - 6 - (GH / 2 - 16) * d / DBR; }
    // the engine's EQ numbers, in its order
    void eqp(double* p) const {
        const int I[13] = {LO, LG, B1O, B1G, B2O, B2G, HO, HG, B3O, B3G, Q1, Q2, Q3};
        for (int i = 0; i < 13; i++) p[i] = v[I[i]];
    }
    // EQ FOLLOW under 100 %: the curve, measured from this note, sits this far (octaves) to the left of its settings
    double shift() const {
        const double f = std::max(0.0, std::min(1.0, v[EQFOL] / 100));
        return (1 - f) * std::log2(noteHz() / (440.0 * std::pow(2.0, (v[ANCHOR] - 69) / 12.0)));
    }
    double curve(double o) const {
        double p[13]; eqp(p);
        const double s = shift();
        double d = eqCurve(o + s, p);
        if (v[FO] < FOFF - 1e-3) d += filterCurve(o + s - v[FO], v[FR], v[FSLOPE] > 0.5 ? 24 : 12);
        return d;
    }
    // the handles: L, 1, 2, 3, H, F
    static int hO(int h) { static const int O[NH] = {LO, B1O, B2O, B3O, HO, FO}; return O[h]; }
    static int hG(int h) { static const int G[NH] = {LG, B1G, B2G, B3G, HG, -1}; return G[h]; }
    static int hQ(int h) { static const int Q[NH] = {-1, Q1, Q2, Q3, -1, -1}; return Q[h]; }
    void handle(int h, double& x, double& y) const {
        const double o = v[hO(h)] - shift();
        x = xOfO(std::max(O_LO, std::min(O_HI, o)));   // (EQ FOLLOW can push one past the picture's edge: it waits there)
        y = yOfDb(h == 5 ? std::max(-DBR, std::min(DBR, curve(o))) : v[hG(h)]);
    }
    // the envelopes' points (env 0 FILTER, 1 AMP; point 0 start .. 4 release end)
    static double seg(double ms) { return 4 + 32 * std::log(std::max(3.0, ms) / 3) / std::log(10000.0 / 3); }
    static double msOf(double px) { return 3 * std::exp(std::max(0.0, px - 4) / 32 * std::log(10000.0 / 3)); }
    static double yTop(int e) { return e ? EY1 + 15 : EY0 + 22; }   // (06b: FILTER's curve stays under its AMOUNT knob)
    static double yBot(int e) { return (e ? EY1 : EY0) + EH - 16; }
    // the FILTER envelope's levels: 0 .. 1 of its AMOUNT (06b)
    static double yOfLvl(double l) { return yBot(0) - std::max(0.0, std::min(1.0, l)) * (yBot(0) - yTop(0)); }
    static double lvlOfY(double y) { return (yBot(0) - y) / (yBot(0) - yTop(0)); }
    static double gainOf(double db) { return db <= -60 ? 0 : std::pow(10.0, db / 20); }
    static double yOfGain(double g) { return yBot(1) - g * (yBot(1) - yTop(1)); }
    double sustainGain() const { return gainOf(v[AS]); }
    // the envelopes' nodes (env 0 FILTER, 1 AMP; k 0 initial, 1 peak, 2 sustain, 3 note off, 4 end): every node a time
    // and a level (Operator-style, user 12-04, build 04f)
    static constexpr double HOLD_W = 30;   // the sustain's stretch, drawn
    void point(int e, int k, double& x, double& y) const {
        const double x0 = EX + 6;
        const double a = e ? v[AA] : v[FEA], d = e ? v[AD] : v[FED], r = e ? v[AR] : v[FER];
        const double x1 = x0 + seg(a), x2 = x1 + seg(d), x3 = x2 + HOLD_W, x4 = x3 + seg(r);
        const double X[5] = {x0, x1, x2, x3, x4};
        x = X[k];
        if (e == 0) { const double Y[5] = {yOfLvl(v[FES]), yOfLvl(v[FEP]), yOfLvl(v[FEH]), yOfLvl(v[FEH]), yOfLvl(v[FEE])}; y = Y[k]; }
        else { const double Y[5] = {yOfGain(gainOf(v[AI])), yOfGain(gainOf(v[AP])), yOfGain(gainOf(v[AS])), yOfGain(gainOf(v[AS])), yOfGain(gainOf(v[AE]))}; y = Y[k]; }
    }
    // the bend handles (diamonds): segment 0 attack, 1 decay, 2 release, at the curve's middle
    static int bendParam(int e, int sg) { static const int B[2][3] = {{FCA, FCD, FCR}, {ACA, ACD, ACR}}; return B[e][sg]; }
    void bendPoint(int e, int sg, double& x, double& y) const {
        static const int K[3][2] = {{0, 1}, {1, 2}, {3, 4}};
        double ax, ay, bx, by; point(e, K[sg][0], ax, ay); point(e, K[sg][1], bx, by);
        x = (ax + bx) / 2; y = ay + (by - ay) * envShape(0.5, v[bendParam(e, sg)]);
    }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y, bool alt = false) {
        grab_ = -1;
        if (std::hypot(x - KX, y - KY) <= KR + 3) { grab_ = 30; gx_ = x; gy_ = y; for (int i = 0; i < NP; i++) g0_[i] = v[i]; return true; }
        double best = 8;   // HAND-PICKED: 8 px around a handle or a point picks it
        for (int h = 0; h < NH; h++) { double hx, hy; handle(h, hx, hy); const double d = std::hypot(x - hx, y - hy); if (d < best) { best = d; grab_ = h; } }
        for (int e = 0; e < 2; e++) {
            for (int k : {0, 1, 2, 4}) {   // the nodes (10 + e * 5 + k)
                double px, py; point(e, k, px, py);
                const double d = std::hypot(x - px, y - py);
                if (d < best) { best = d; grab_ = 10 + e * 5 + k; }
            }
            for (int sg = 0; sg < 3; sg++) {   // the bends (20 + e * 3 + sg)
                double px, py; bendPoint(e, sg, px, py);
                const double d = std::hypot(x - px, y - py);
                if (d < best) { best = d; grab_ = 20 + e * 3 + sg; }
            }
        }
        if (grab_ < 0) return false;
        qGrab_ = alt && grab_ < NH && hQ(grab_) >= 0;   // alt on a bump: its Q (05a)
        gx_ = x; gy_ = y;
        for (int i = 0; i < NP; i++) g0_[i] = v[i];
        return true;
    }
    bool mouseDrag(double x, double y) {
        if (grab_ < 0) return false;
        const double dx = x - gx_, dy = y - gy_;
        const double opx = (O_HI - O_LO) / (GW - 12);   // octaves per pixel
        auto put = [&](int i, double val, double lo, double hi) {
            val = std::max(lo, std::min(hi, val));
            if (std::fabs(val - v[i]) > 1e-9) { v[i] = val; backVersion++; if (sink_) sink_->param(name(i), val); }
        };
        if (grab_ == 30) {   // the AMOUNT knob: HAND-PICKED 0.1 octave a pixel, up = more
            put(FEAMT, std::round((g0_[FEAMT] - dy * 0.1) * 10) / 10, AMT_LO, AMT_HI);
            return true;
        }
        if (grab_ < NH) {
            if (qGrab_) {   // HAND-PICKED: 30 px up doubles the Q (0.3 .. 6 in about 130 px)
                const int q = hQ(grab_);
                put(q, std::round(g0_[q] * std::exp2(-dy / 30) * 100) / 100, Q_LO, Q_HI);
                return true;
            }
            const int o = hO(grab_), g = hG(grab_);
            put(o, std::round((g0_[o] + dx * opx) * 48) / 48, grab_ == 5 ? -1 : -2, grab_ == 5 ? FOFF : 9);
            if (grab_ == 5) put(FR, g0_[FR] - dy / 60, 0, 1);   // HAND-PICKED: 60 px from none to full resonance
            else put(g, std::round((g0_[g] - dy * DBR / (GH / 2 - 16)) * 10) / 10, -DBR, DBR);
            return true;
        }
        if (grab_ >= 20) {   // a bend: up / down bows its segment that way (HAND-PICKED: 40 px from even to the most)
            const int e = (grab_ - 20) / 3, sg = (grab_ - 20) % 3, i = bendParam(e, sg);
            static const int K[3][2] = {{0, 1}, {1, 2}, {3, 4}};
            double ax, ay, bx, by; point(e, K[sg][0], ax, ay); point(e, K[sg][1], bx, by);
            const double dir = by < ay ? 1 : -1;   // a rising segment bows up when it changes early
            put(i, std::round((g0_[i] - dir * dy / 40) * 20) / 20, -1, 1);
            return true;
        }
        const int e = (grab_ - 10) / 5, k = (grab_ - 10) % 5;
        // sideways: the segment before the node (attack, decay, release); up / down: its level
        auto time = [&](int i, int prevK) {
            double qx, qy; point(e, prevK, qx, qy);
            const double px = seg(g0_[i]) + dx;   // (06b: from 0 ms; the engine still fades over at least 3 ms)
            put(i, px <= 4 ? 0 : std::round(msOf(px)), 0, 10000);
            (void)qx; (void)qy;
        };
        if (k == 1) time(e ? AA : FEA, 0);
        if (k == 2) time(e ? AD : FED, 1);
        if (k == 4) time(e ? AR : FER, 3);
        static const int LV[2][5] = {{FES, FEP, FEH, -1, FEE}, {AI, AP, AS, -1, AE}};
        const int i = LV[e][k];
        if (i >= 0) {
            if (e == 0) put(i, std::round(lvlOfY(yOfLvl(g0_[i]) + dy) * 100) / 100, 0, 1);
            else {
                const double g = std::max(0.0, std::min(1.0, (yBot(1) - (yOfGain(gainOf(g0_[i])) + dy)) / (yBot(1) - yTop(1))));
                put(i, g < 0.001 ? -60 : std::round(20 * std::log10(g) * 10) / 10, -60, 0);
            }
        }
        return true;
    }
    bool mouseUp() { const bool was = grab_ >= 0; grab_ = -1; qGrab_ = false; return was; }
    bool doubleClick(double x, double y) {
        if (std::hypot(x - KX, y - KY) <= KR + 3) { v[FEAMT] = AMT_DEF; if (sink_) sink_->param(name(FEAMT), AMT_DEF); backVersion++; return true; }
        for (int h = 0; h < NH; h++) {
            double hx, hy; handle(h, hx, hy);
            if (std::hypot(x - hx, y - hy) >= 8) continue;
            auto put = [&](int i, double val) { v[i] = val; if (sink_) sink_->param(name(i), val); };
            if (h < 5) { put(hG(h), 0); if (hQ(h) >= 0) put(hQ(h), Q0); }
            else { put(FO, FDEF); put(FR, 0); }
            backVersion++;
            return true;
        }
        for (int e = 0; e < 2; e++) for (int sg = 0; sg < 3; sg++) {   // a bend: back to even
            double px, py; bendPoint(e, sg, px, py);
            if (std::hypot(x - px, y - py) >= 8) continue;
            const int i = bendParam(e, sg);
            v[i] = 0; if (sink_) sink_->param(name(i), 0);
            backVersion++;
            return true;
        }
        return false;
    }

    void paint(Painter& p) { d_.P = &p; draw(); d_.P = nullptr; }
    int grabbed() const { return grab_; }

private:
    EqSink* sink_;
    Draw d_;
    int grab_ = -1;
    bool qGrab_ = false;
    double gx_ = 0, gy_ = 0, g0_[NP] = {};

    static std::string hz(double f) {
        char b[24];
        if (f >= 10000) std::snprintf(b, sizeof b, "%.0f kHz", f / 1000);
        else if (f >= 1000) std::snprintf(b, sizeof b, "%.1f kHz", f / 1000);
        else std::snprintf(b, sizeof b, "%.0f Hz", f);
        return b;
    }
    static std::string ms(double t) {
        char b[24];
        if (t >= 1000) std::snprintf(b, sizeof b, "%.1fs", t / 1000); else std::snprintf(b, sizeof b, "%.0fms", t);
        return b;
    }
    static std::string noteName(int n) {
        static const char* N[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
        return std::string(N[((n % 12) + 12) % 12]) + std::to_string(n / 12 - 1);   // scientific: A2 = 110 Hz
    }

    void draw() {
        d_.box(0, 0, W, H, 0, C::bg);
        d_.box(0, 0, W, PANEL_H, 0, C::panel);
        d_.line(4, 0, 4, PANEL_H - 5, C::divider, 0.8);          // after FOLLOW
        d_.line(EX - 8, 0, EX - 8, PANEL_H - 5, C::divider, 0.8);  // before the envelopes
        // ---- the curve
        d_.box(GX, GY, GW, GH, 1, C::well);
        const double xl = GX + 4, xr = GX + GW - 4;   // the Hz grid slides with the note; the curve does not
        for (double f : {20.0, 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0, 20000.0})
            if (xOfHz(f) > xl && xOfHz(f) < xr) d_.line(xOfHz(f), GY + 4, xOfHz(f), GY + GH - 14, C::grid, 0.6);
        for (double db : {-12.0, 0.0, 12.0}) d_.line(GX + 4, yOfDb(db), GX + GW - 4, yOfDb(db), db == 0 ? C::divider : C::grid, 0.6);
        static const double LF[9] = {20, 50, 200, 500, 1000, 2000, 5000, 10000, 20000};
        static const char* LT[9] = {"20", "50", "200", "500", "1k", "2k", "5k", "10k", "20k"};
        const double nx = xOfO(0);
        for (int i = 0; i < 9; i++) {
            const double x = xOfHz(LF[i]);
            if (std::fabs(x - nx) > 10 && x > xl + 6 && x < xr - 14) d_.text(LT[i], x, GY + GH - 4, 6.5, C::dim, SANS, 1);
        }
        d_.text("Hz", GX + GW - 4, GY + GH - 4, 6.5, C::dim, SANS, 2);
        // the sound's partials, faintly (their level against the fundamental, -60 .. 0 dB as the lower 60 % of the well)
        for (size_t i = 0; i + 1 < partials.size(); i += 2) {
            const double x = xOfO(partials[i]);
            if (x < GX + 4 || x > GX + GW - 4) continue;
            const double h = std::max(0.0, (partials[i + 1] + 60) / 60) * (GH - 18) * 0.6;
            if (h > 0.5) d_.line(x, GY + GH - 14, x, GY + GH - 14 - h, C::track, 0.7, 0.7);
        }
        // the played note
        d_.col(C::accent, 0.7); d_.P->dash(2, 2); d_.P->lineWidth(0.8); d_.P->newPath(); d_.P->moveTo(nx, GY + 14); d_.P->lineTo(nx, GY + GH - 14); d_.P->stroke(); d_.P->dash(0, 0);
        d_.text(noteName(note), nx, GY + GH - 4, 6.5, C::text, MONOF, 1);
        // the curve
        d_.col(C::accent); d_.P->lineWidth(1.4); d_.P->newPath();
        for (int i = 0; i <= 180; i++) {
            const double x = GX + 6 + (GW - 12) * i / 180.0;
            const double y = yOfDb(std::max(-DBR, std::min(DBR, curve(oOfX(x)))));
            if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y);
        }
        d_.P->stroke();
        static const char* HL[NH] = {"L", "1", "2", "3", "H", "F"};
        for (int h = 0; h < NH; h++) {
            double x, y; handle(h, x, y);
            const bool sel = grab_ == h || (grab_ < 0 && h == 5 && v[FO] < FOFF - 1e-3);
            d_.disc(x, y, sel ? 5.2 : 4.4, sel ? C::text : C::well);
            d_.ring(x, y, sel ? 5.2 : 4.4, sel ? C::accent : C::label, 1.2);
            d_.text(HL[h], x, y + 2.3, 6.5, sel ? C::bg : C::label, BOLDF, 1);
        }
        std::string info = "F up/down = res \xC2\xB7 alt-drag a bump = Q";
        if (grab_ >= 0 && grab_ < NH) {
            char b[80];
            const double at = noteHz() * std::pow(2.0, v[hO(grab_)] - shift());
            if (grab_ == 5) std::snprintf(b, sizeof b, "F %s \xC2\xB7 res %d %% \xC2\xB7 %d dB/oct", v[FO] >= FOFF - 1e-3 ? "open" : hz(at).c_str(), (int)std::lround(v[FR] * 100), v[FSLOPE] > 0.5 ? 24 : 12);
            else if (hQ(grab_) >= 0) std::snprintf(b, sizeof b, "%s \xC2\xB7 %s \xC2\xB7 %+.1f dB \xC2\xB7 Q %.1f", HL[grab_], hz(at).c_str(), v[hG(grab_)], v[hQ(grab_)]);
            else std::snprintf(b, sizeof b, "%s \xC2\xB7 %s \xC2\xB7 %+.1f dB", HL[grab_], hz(at).c_str(), v[hG(grab_)]);
            info = b;
        }
        d_.text(info, GX + 4, GY + 9, 6.5, grab_ >= 0 && grab_ < NH ? C::text : C::dim, SANS, 0);
        // ---- the envelopes
        for (int e = 0; e < 2; e++) {
            const double y0 = e ? EY1 : EY0;
            d_.box(EX, y0, EW, EH, 1, C::well);
            d_.text(e ? "AMP" : "FILTER", EX + 4, y0 + 9, 6.8, C::text, BOLDF, 0, 1, 0.25);
            // the right label: the grabbed node's or bend's value, else the levels' unit
            static const char* KN[5] = {"initial", "peak", "sustain", "", "end"};
            static const char* SN[3] = {"attack bend", "decay bend", "release bend"};
            static const int LV[2][5] = {{FES, FEP, FEH, -1, FEE}, {AI, AP, AS, -1, AE}};
            std::string r = e ? "level dB" : "AMOUNT";
            bool hot = false;
            char b[48];
            if (grab_ >= 10 && grab_ < 20 && (grab_ - 10) / 5 == e) {
                const int k = (grab_ - 10) % 5, i = LV[e][k];
                if (e == 0) std::snprintf(b, sizeof b, "%s %d %%", KN[k], (int)std::lround(v[i] * 100));
                else if (v[i] <= -60) std::snprintf(b, sizeof b, "%s -inf dB", KN[k]);
                else std::snprintf(b, sizeof b, "%s %+.1f dB", KN[k], v[i]);
                r = b; hot = true;
            } else if (grab_ >= 20 && (grab_ - 20) / 3 == e) {
                const int sg = (grab_ - 20) % 3;
                std::snprintf(b, sizeof b, "%s %+d %%", SN[sg], (int)std::lround(v[bendParam(e, sg)] * 100));
                r = b; hot = true;
            }
            if (e == 1) d_.text(r, EX + EW - 4, y0 + 9, 6.5, hot ? C::text : C::label, MONOF, 2);
            else {   // 06b: the AMOUNT knob at the top right, its name (or the grabbed node's value) and value left of it
                d_.knob(KX, KY, KR, (v[FEAMT] - AMT_LO) / (AMT_HI - AMT_LO), true);
                char a[24]; std::snprintf(a, sizeof a, "%+.1f oct", v[FEAMT]);
                d_.text(r, KX - 11, y0 + 9, hot ? 6.5 : 6.8, hot ? C::text : C::label, hot ? MONOF : SANS, 2, 1, hot ? 0 : 0.25);
                d_.text(a, KX - 11, y0 + 18, 6.5, grab_ == 30 ? C::accent : C::text, MONOF, 2);
            }
            double px[5], py[5];
            for (int k = 0; k < 5; k++) point(e, k, px[k], py[k]);
            // the segments, each bent as the engine bends it (envShape); the sustain's stretch is flat
            d_.col(C::accent); d_.P->lineWidth(1.3); d_.P->newPath(); d_.P->moveTo(px[0], py[0]);
            for (int k = 0; k < 4; k++) {
                if (k == 2) { d_.P->lineTo(px[3], py[3]); continue; }
                const int sg = k == 0 ? 0 : (k == 1 ? 1 : 2);
                const double c = v[bendParam(e, sg)];
                const int n = std::max(2, (int)std::ceil((px[k + 1] - px[k]) / 2));
                for (int j = 1; j <= n; j++) {
                    const double u = (double)j / n;
                    d_.P->lineTo(px[k] + (px[k + 1] - px[k]) * u, py[k] + (py[k + 1] - py[k]) * envShape(u, c));
                }
            }
            d_.P->stroke();
                        // the bends: small diamonds at each segment's middle
            for (int sg = 0; sg < 3; sg++) {
                double bx, by; bendPoint(e, sg, bx, by);
                const bool sel = grab_ == 20 + e * 3 + sg;
                const double s = sel ? 3.4 : 2.8;
                d_.col(sel ? C::text : C::well); d_.P->newPath();
                d_.P->moveTo(bx, by - s); d_.P->lineTo(bx + s, by); d_.P->lineTo(bx, by + s); d_.P->lineTo(bx - s, by); d_.P->closePath(); d_.P->fill();
                d_.col(sel ? C::accent : C::label); d_.P->lineWidth(1); d_.P->newPath();
                d_.P->moveTo(bx, by - s); d_.P->lineTo(bx + s, by); d_.P->lineTo(bx, by + s); d_.P->lineTo(bx - s, by); d_.P->closePath(); d_.P->stroke();
            }
            // the nodes: squares (initial, peak, sustain, end)
            for (int k : {0, 1, 2, 4}) {
                const bool sel = grab_ == 10 + e * 5 + k;
                const double s = sel ? 3.2 : 2.6;
                d_.box(px[k] - s, py[k] - s, 2 * s, 2 * s, 0, sel ? C::accent : C::text);
            }
            const std::string t = "A " + ms(e ? v[AA] : v[FEA]) + "  D " + ms(e ? v[AD] : v[FED]) + "  R " + ms(e ? v[AR] : v[FER]);
            d_.text(t, EX + 4, y0 + EH - 4, 6.5, C::label, MONOF, 0);
        }
    }
};

}  // namespace shd
