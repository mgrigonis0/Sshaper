// Sshaper display: the FILTER and AMP pages' bodies (build 08a, mockup v21; the SHAPE page until 07b). One class, three
// kinds, each its own box (RULEBOOK: no Live control over a C++ display, so each envelope's A / D / S / R number boxes
// sit under its box, in a jsui strip, sshaper.adsr.js):
//   kind 0  the EQ well (FILTER page, 355 x 142 at the device's (222, 27)): the curve over frequency, the filter as one
//           more handle. The cutoff is drawn as the real low-pass it is (Engine::filterDb: 12 or 24 dB per octave above
//           it, a resonant bump at it; user 12-07), with a faint tint under the curve.
//   kind 1  the FILTER envelope (FILTER page, 138 x 108 at (527, 27)), full height beside the EQ, its AMOUNT knob.
//   kind 2  the AMP page (560 x 108 at (155, 27)): HARMONIC, INHARMONIC and NOISE (each layer's own level envelope;
//           08b: they start as an amp shape that changes nothing: 0 ms up, full, a 2 s release) and, set a little apart, the master AMP envelope (an accent tick, "master").
//
//   The EQ: measured from the played note (agreed 12-04; 05a: as far as EQ FOLLOW says). The picture is pinned to the
//   note: 2 octaves under it .. 10 above. Handles: L (low shelf), 1, 2, 3 (bumps), H (high shelf): drag sideways =
//   where, up/down = how much; alt-drag a bump up/down = its Q; F (the cutoff): sideways = where, up/down = resonance.
//   Double-click a handle: back to flat (F: 15 kHz at A2, no resonance).
//   The envelopes (Operator-style, 04f): hollow square nodes initial, peak, sustain, end, each a time (sideways: the
//   segment before it, 0 ms .. 10 s; 08b: 3 ms .. 10 s over 250 px, Shift 10x finer) and a level (up / down; 08b: 0.5 dB
//   a pixel, FILTER 0.5 % a pixel); 08b: each envelope is drawn to fill 85 % of its well; a diamond in each segment's middle bends it (up / down;
//   double-click: even), drawn as the engine shapes it; a faint tint under the curve (user 12-07). FILTER levels are
//   0 .. 1 of its AMOUNT (the knob, -6 .. +6 octaves; drag up / down, double-click: 0); the others in dB.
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
// the low-pass at x octaves over its cutoff (08a: as Engine::filterDb): one (12 dB/oct) or two (24) two-pole stages,
// each 1 / sqrt((1 - r^2)^2 + (r / q)^2), r = 2^x; the resonance raises q (HAND-PICKED: about +12 dB at full)
inline double filterQ(double res, double slope) { return 0.70710678 * std::exp2(std::max(0.0, std::min(1.0, res)) * (slope > 18 ? 1.5 : 2.5)); }
// 11a: the high-pass at x octaves over its cutoff (as Engine::hpDb): Butterworth, one or two stages, no resonance
inline double hpCurve(double x, double slope = 12) { return -10 * std::log10(1 + std::exp2(-4 * std::max(-14.0, x))) * (slope > 18 ? 2 : 1); }
inline double filterCurve(double x, double res, double slope = 12) {
    const double q = filterQ(res, slope), r2 = std::exp2(2 * std::min(x, 14.0));
    const double m = (1 - r2) * (1 - r2) + r2 / (q * q);
    return -10 * std::log10(m) * (slope > 18 ? 2 : 1);
}

class EqView {
public:
    // the boxes (build_device.py checks): kind 0 the EQ, 1 the FILTER envelope, 2 the AMP page
    static constexpr double EQ_W = 320, EQ_H = 142, FENV_W = 138, ENV_H = 108, AMP_W = 552;   // (15c: the pages fill the 648 px left panel; 15d, mockup v5: they start at the tool column, x 96: EQ 190 .. 510, AMP 96 .. 648)
    static constexpr double PANEL_H = 138;
    static constexpr double AMP_H = 108;                                 // (08c: the strip under it a row taller, the layers' cuts)
    static constexpr double GX = 4, GY = 0, GW = 311, GH = 134;         // the EQ well (kind 0; 08b: 5 px margins, mockup v22; 15d: 59 px to its right as before)
    static constexpr double DBR = 24, FOFF = 10, FDEF = 7.09;           // the curve's dB range; the filter's "open"; its
                                                                        // default (agreed 12-05: 15 kHz at A2)
    static constexpr double Q0 = 0.5 / 0.6, Q_LO = 0.3, Q_HI = 6;       // a bump's Q: default (the old 0.6-octave width);
                                                                        // HAND-PICKED range
    static constexpr double AMT_LO = -100, AMT_HI = 100, AMT_DEF = 0;      // the FILTER envelope's AMOUNT, octaves (build_device.py;
                                                                        // 08b, user 12-08: starts at 0)
    static constexpr int NH = 7;                                        // the handles: L, 1, 2, 3, H, F, HP (11a)
    static constexpr double HOFF = -2;                                  // (11a) the high-pass at the axis' left end: off (synth.h HP_OFF)
    static constexpr double O_LO = -2, O_HI = 10;                       // the axis: octaves from the note (the handles' range)
    static constexpr double ENV_WH = 134;                               // an envelope's well, all the way down (its last
                                                                        // 26 px drawn by the A / D / S / R strip)
    // the envelope wells: kind 1 one, kind 2 four (mockup v21: (560 - 16 - 3 * 6 - 14 + 6) / 4 wide, the master 14 apart)
    static constexpr double FENV_X = 5, FENV_WW = 128;
    static constexpr double AMP_GW = (AMP_W - 10 - 18 - 14) / 4.0;   // (08b: 5 px from both walls, 6 apart, the master 14 more)
    static double ampX(int i) { return 5 + i * (AMP_GW + 6) + (i == 3 ? 14 : 0); }
    // the parameters, by name (message names; Live parameter units: octaves from the note, dB, 0..1, ms)
    enum P { LO, LG, B1O, B1G, B2O, B2G, HO, HG, FO, FR, FES, FEA, FED, FEH, FER, AA, AD, AS, AR,
             FEP, FEE, FCA, FCD, FCR, AI, AP, AE, ACA, ACD, ACR,   // (04f: the Operator-style envelopes' peak, end, bends)
             B3O, B3G, Q1, Q2, Q3, EQFOL, ANCHOR, FSLOPE,   // (05a: bump 3, the bumps' Q, EQ FOLLOW, the anchor, slope)
             FEAMT,                                        // (06b: the FILTER envelope's AMOUNT)
             HPO, HPS,                                     // (11a: the high-pass, octaves; its slope 0 / 1 = 12 / 24 dB)
             LAY0, NP = LAY0 + 30 };                       // (08a: the layer envelopes, 10 each: i a p d s r e ca cd cr)
    static const char* name(int i) {
        static const char* N[NP] = {"eqlo", "eqlg", "eq1o", "eq1g", "eq2o", "eq2g", "eqho", "eqhg", "eqfo", "eqfr",
                                    "fes", "fea", "fed", "feh", "fer", "aa", "ad", "as", "ar",
                                    "fep", "fee", "fca", "fcd", "fcr", "ai", "ap", "ae", "aca", "acd", "acr",
                                    "eq3o", "eq3g", "eq1q", "eq2q", "eq3q", "eqfol", "anchor", "fslope", "feamt", "hpo", "hps",
                                    "hi", "ha", "hp", "hd", "hs", "hr", "he", "hca", "hcd", "hcr",
                                    "ji", "ja", "jp", "jd", "js", "jr", "je", "jca", "jcd", "jcr",
                                    "ni", "na", "np", "nd", "ns", "nr", "ne", "nca", "ncd", "ncr"};
        return N[i];
    }
    // an envelope: its parameters (initial, attack, peak, decay, sustain, release, end, the three bends), its levels'
    // kind (0 .. 1 of the AMOUNT, or dB), its well
    struct EnvDef { int I, A, Pk, D, S, R, E, CA, CD, CR; bool db; const char* name; double x, w; bool amount, master; };
    int kind = 0;
    // (08b, user 12-08, mockup v22: FILTER 5 / 600 ms, sustain 85 %, 200 ms; each layer an amp shape that leaves the
    // sound as it was: from silence in 0 ms, full, 2 s down to silence, so the master's release alone ends a note)
    double v[NP] = {0, 0, 2, 0, 4, 0, 6, 0, FDEF, 0, 0, 5, 600, 0.85, 200, 5, 300, 0, 80, 1, 0, 0, 0, 0, -60, 0, -60, 0, 0, 0,
                    5, 0, Q0, Q0, Q0, 100, 45, 0, AMT_DEF, HOFF, 0,
                    -60, 0, 0, 300, 0, 2000, -60, 0, 0, 0,  -60, 0, 0, 300, 0, 2000, -60, 0, 0, 0,  -60, 0, 0, 300, 0, 2000, -60, 0, 0, 0};
    int note = 45;
    std::vector<double> partials;   // o, dB pairs (dB against the fundamental)
    unsigned backVersion = 1;
    unsigned liveVersion = 1;       // (08b) the partials changed (kind 0: the layer between the grid and the curve)

    explicit EqView(EqSink* s, int k = 0) : kind(k), sink_(s) {}
    double W() const { return kind == 0 ? EQ_W : (kind == 1 ? FENV_W : AMP_W); }
    double H() const { return kind == 0 ? EQ_H : (kind == 1 ? ENV_H : AMP_H); }

    int envs() const { return kind == 1 ? 1 : (kind == 2 ? 4 : 0); }
    EnvDef env(int e) const {
        if (kind == 1) return {FES, FEA, FEP, FED, FEH, FER, FEE, FCA, FCD, FCR, false, "FILTER", FENV_X, FENV_WW, true, false};
        static const char* LN[3] = {"HARMONIC", "INHARMONIC", "NOISE"};
        if (e < 3) { const int b = LAY0 + 10 * e; return {b, b + 1, b + 2, b + 3, b + 4, b + 5, b + 6, b + 7, b + 8, b + 9, true, LN[e], ampX(e), AMP_GW, false, false}; }
        return {AI, AA, AP, AD, AS, AR, AE, ACA, ACD, ACR, true, "AMP", ampX(3), AMP_GW, false, true};
    }

    // ---- in
    bool set(const char* n, double x) {
        for (int i = 0; i < NP; i++) if (!std::strcmp(n, name(i))) { if (v[i] != x) { v[i] = x; backVersion++; return true; } return false; }
        return false;
    }
    void setNote(int n) { if (n != note) { note = n; backVersion++; } }
    void setPartials(const std::vector<double>& p) { partials = p; liveVersion++; }   // (08b: live, their own layer)

    // ---- where things are (the EQ)
    double noteHz() const { return 440.0 * std::pow(2.0, (note - 69) / 12.0); }
    static double xOfO(double o) { return GX + 6 + (GW - 12) * (o - O_LO) / (O_HI - O_LO); }
    static double oOfX(double x) { return O_LO + (x - GX - 6) / (GW - 12) * (O_HI - O_LO); }
    // 08b (user 12-08: "when EQ FOLLOW is 0 the dots start moving"): the picture is pinned to where the EQ sits, not to the
    // note. Its 0 is the note moved toward the anchor as far as EQ FOLLOW holds the EQ back (100 %: the note, as before;
    // 0 %: the anchor), so the handles stay still from note to note and the note's marker and partials move instead.
    double refHz() const { return noteHz() / std::pow(2.0, shift()); }
    double xOfHz(double f) const { return xOfO(std::log2(std::max(1.0, f) / refHz())); }
    static double yOfDb(double d) { return GY + GH / 2 - 6 - (GH / 2 - 16) * d / DBR; }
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
        if (v[HPO] > HOFF + 1e-3) d += hpCurve(o + s - v[HPO], v[HPS] > 0.5 ? 24 : 12);
        return d;
    }
    static int hO(int h) { static const int O[NH] = {LO, B1O, B2O, B3O, HO, FO, HPO}; return O[h]; }
    static int hG(int h) { static const int G[NH] = {LG, B1G, B2G, B3G, HG, -1, -1}; return G[h]; }
    static int hQ(int h) { static const int Q[NH] = {-1, Q1, Q2, Q3, -1, -1, -1}; return Q[h]; }
    void handle(int h, double& x, double& y) const {
        const double o = v[hO(h)] - shift();          // (from the note, for the curve)
        x = xOfO(std::max(O_LO, std::min(O_HI, v[hO(h)])));   // (08b: the picture is the EQ's own, so a handle sits at its setting)
        y = yOfDb(h >= 5 ? std::max(-DBR, std::min(DBR, curve(o))) : v[hG(h)]);   // (F and HP sit on the curve)
    }

    // ---- the envelopes
    double yTop(int e) const { return 18; }
    // 21a (user 12-16, mockup edit_v8 B): the FILTER envelope is drawn as it moves the filter: from a middle line (where
    // the filter sits in the EQ), up for a + AMOUNT, down for a -, its height the AMOUNT (the box's half: 100 %)
    double amtF() const { return std::max(-1.0, std::min(1.0, v[FEAMT] / AMT_HI)); }
    double yBase(int e) const { return env(e).amount ? (yTop(e) + yBot(e)) / 2 : yBot(e); }
    double yBot(int e) const { return kind == 2 ? AMP_H - 6 : ENV_WH - (env(e).w < 180 ? 32 : 20); }   // (the same 6 px over the strip)
    static double gainOf(double db) { return db <= -60 ? 0 : std::pow(10.0, db / 20); }
    double level(int e, int i) const { return env(e).db ? gainOf(v[i]) : std::max(0.0, std::min(1.0, v[i])); }
    double yOfLevel(int e, double l) const {
        if (env(e).amount) return yBase(e) - l * amtF() * (yBot(e) - yTop(e)) / 2;
        return yBot(e) - l * (yBot(e) - yTop(e));
    }
    // 21a (user 12-16: "my action to follow my exact mouse position"): a node's level and its segment's time from where
    // the mouse is (the drawing's own scales; Shift still drags finely by steps)
    double levelAtY(int e, double y) const {
        if (env(e).amount) { const double f = amtF(), s = (f < 0 ? -1 : 1) * std::max(0.15, std::fabs(f)); return (yBase(e) - y) / (s * (yBot(e) - yTop(e)) / 2); }
        return (yBot(e) - y) / (yBot(e) - yTop(e));
    }
    double msAtW(int e, double w) const {   // a segment drawn w px wide: its time (the inverse of seg())
        const double u = w / pxU(e), u3 = 4.0 / 36;
        if (u <= u3) return std::max(0.0, std::round(3 * u / u3 * 10) / 10);
        const double ms = 3 * std::exp((u * 36 - 4) / 32 * std::log(10000.0 / 3));
        return ms < 10 ? std::round(ms * 10) / 10 : (ms < 1000 ? std::round(ms) : std::round(ms / 10) * 10);
    }
    // time, drawn: each segment's width grows with the log of its time (3 ms .. 10 s, as 08a), the sustain's stretch
    // drawn flat. 08c (user 12-08: "make them static"): a fixed scale, the same in every envelope, that never rescales:
    // A, D and R each have up to a unit (10 s), the sustain HOLD_U; together they fill the well
    static constexpr double HOLD_U = 0.5;   // HAND-PICKED (mockup v22)
    static double segU(double ms) { return (4 + 32 * std::log(std::max(3.0, ms) / 3) / std::log(10000.0 / 3)) / 36; }
    double pxU(int e) const { return (env(e).w - 16) / (3 + HOLD_U); }
    double seg(int e, double ms) const { return pxU(e) * segU(ms); }
    double holdW(int e) const { return pxU(e) * HOLD_U; }
    // time, dragged (08b, user 12-08: "too sensitive"): its own scale, apart from the drawing. 3 ms .. 10 s over DRAG_PX
    // (about 5 % a pixel since 08c); under 3 ms a short linear stretch down to 0 ms; Shift: FINE as much
    static constexpr double DRAG_PX = 150, ZERO_T = 0.3, FINE = 0.1;   // HAND-PICKED (agreed 12-08; 08c: 250 -> 150 px,
                                                                       // "too conservative": 0 .. 100 ms in about 70 px)
    static constexpr double DB_PX = 0.5, LV_PX = 1 / 200.0;           // levels a pixel: dB (0 .. -60 in 120 px), FILTER 0 .. 1
                                                                       // in 200 px; HAND-PICKED (agreed 12-08)
    static double tPos(double ms) { return ms >= 3 ? std::log(ms / 3) : -ZERO_T * (1 - std::max(0.0, ms) / 3); }
    static double msAt(double t) {
        const double ms = t >= 0 ? 3 * std::exp(t) : (t <= -ZERO_T ? 0 : 3 * (1 + t / ZERO_T));
        return ms < 10 ? std::round(ms * 10) / 10 : (ms < 1000 ? std::round(ms) : std::round(ms / 10) * 10);
    }
    // the nodes (k 0 initial, 1 peak, 2 sustain, 3 note off, 4 end)
    void point(int e, int k, double& x, double& y) const {
        const EnvDef d = env(e);
        const double x0 = d.x + 8, xm = d.x + d.w - 4;
        const double x1 = x0 + seg(e, v[d.A]), x2 = x1 + seg(e, v[d.D]), x3 = x2 + holdW(e), x4 = x3 + seg(e, v[d.R]);
        const double X[5] = {x0, std::min(xm, x1), std::min(xm, x2), std::min(xm, x3), std::min(xm, x4)};
        const int L[5] = {d.I, d.Pk, d.S, d.S, d.E};
        x = X[k]; y = yOfLevel(e, level(e, L[k]));
    }
    int bendParam(int e, int sg) const { const EnvDef d = env(e); return sg == 0 ? d.CA : (sg == 1 ? d.CD : d.CR); }
    void bendPoint(int e, int sg, double& x, double& y) const {
        static const int K[3][2] = {{0, 1}, {1, 2}, {3, 4}};
        double ax, ay, bx, by; point(e, K[sg][0], ax, ay); point(e, K[sg][1], bx, by);
        x = (ax + bx) / 2; y = ay + (by - ay) * envShape(0.5, v[bendParam(e, sg)]);
    }
    // the AMOUNT knob (kind 1)
    static constexpr double KR = 6.2;
    static double KX() { return FENV_X + FENV_WW - 10; }
    static double KY() { return 12; }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y, bool alt = false) {
        grab_ = -1;
        double best = 8;   // HAND-PICKED: 8 px around a handle or a point picks it
        if (kind == 0) for (int h = 0; h < NH; h++) { double hx, hy; handle(h, hx, hy); const double d = std::hypot(x - hx, y - hy); if (d < best) { best = d; grab_ = h; } }
        for (int e = 0; e < envs(); e++) {
            for (int k : {0, 1, 2, 4}) {
                double px, py; point(e, k, px, py);
                const double d = std::hypot(x - px, y - py);
                if (d < best) { best = d; grab_ = NODE + e * 20 + k; }
            }
            for (int sg = 0; sg < 3; sg++) {
                double px, py; bendPoint(e, sg, px, py);
                const double d = std::hypot(x - px, y - py);
                if (d < best) { best = d; grab_ = NODE + e * 20 + 10 + sg; }
            }
        }
        if (grab_ < 0 && kind == 1) {   // 21a: anywhere else in the FILTER well: the curve up / down is its AMOUNT
            const EnvDef d = env(0);
            if (x >= d.x && x <= d.x + d.w && y >= yTop(0) - 6 && y <= yBot(0) + 6) grab_ = KNOB;
        }
        if (grab_ < 0) return false;
        qGrab_ = alt && grab_ < NH && hQ(grab_) >= 0;   // alt on a bump: its Q (05a)
        gx_ = x; gy_ = y; lx_ = x; ly_ = y;
        for (int i = 0; i < NP; i++) g0_[i] = v[i];
        if (grab_ >= NODE) {   // an envelope's point: its drawing scale holds; the drag runs on its own scale (08b)
            const int e = (grab_ - NODE) / 20, k = (grab_ - NODE) % 20;
            const EnvDef d = env(e);
            const int TI[5] = {-1, d.A, d.D, -1, d.R}, LV[5] = {d.I, d.Pk, d.S, -1, d.E};
            if (k >= 10) { gL_ = v[bendParam(e, k - 10)]; gT_ = 0; }
            else { gT_ = TI[k] >= 0 ? tPos(v[TI[k]]) : 0; gL_ = LV[k] >= 0 ? v[LV[k]] : 0; }
        }
        return true;
    }
    bool mouseDrag(double x, double y, bool fine = false) {
        if (grab_ < 0) return false;
        const double dx = x - gx_, dy = y - gy_;
        const double opx = (O_HI - O_LO) / (GW - 12);   // octaves per pixel
        auto put = [&](int i, double val, double lo, double hi) {
            val = std::max(lo, std::min(hi, val));
            if (std::fabs(val - v[i]) > 1e-9) { v[i] = val; backVersion++; if (sink_) sink_->param(name(i), val); }
        };
        if (grab_ == KNOB) {   // 21a: the curve dragged: AMOUNT, the box's half height = 100 % (up = more); Shift: finely
            const double pct = 100 / ((yBot(0) - yTop(0)) / 2) * (fine ? FINE : 1);
            put(FEAMT, std::round(g0_[FEAMT] - dy * pct), AMT_LO, AMT_HI);
            return true;
        }
        if (grab_ < NH) {
            if (qGrab_) {   // HAND-PICKED: 30 px up doubles the Q (0.3 .. 6 in about 130 px)
                const int q = hQ(grab_);
                put(q, std::round(g0_[q] * std::exp2(-dy / 30) * 100) / 100, Q_LO, Q_HI);
                return true;
            }
            const int o = hO(grab_), g = hG(grab_);
            if (grab_ == 6) { put(o, std::round((g0_[o] + dx * opx) * 48) / 48, HOFF, FOFF); return true; }   // (11a: HP sideways only)
            put(o, std::round((g0_[o] + dx * opx) * 48) / 48, grab_ == 5 ? -1 : -2, grab_ == 5 ? FOFF : 9);
            if (grab_ == 5) put(FR, g0_[FR] - dy / 60, 0, 1);   // HAND-PICKED: 60 px from none to full resonance
            else put(g, std::round((g0_[g] - dy * DBR / (GH / 2 - 16)) * 10) / 10, -18, 18);
            return true;
        }
        // an envelope's point (08b): moved by the steps since the last event, so Shift can come and go mid-drag
        const int e = (grab_ - NODE) / 20, k = (grab_ - NODE) % 20;
        const EnvDef d = env(e);
        const double f = fine ? FINE : 1, sx = (x - lx_) * f, sy = (y - ly_) * f;
        lx_ = x; ly_ = y;
        if (k >= 10) {   // a bend: up / down bows its segment that way (HAND-PICKED: 40 px from even to the most)
            const int sg = k - 10, i = bendParam(e, sg);
            static const int K[3][2] = {{0, 1}, {1, 2}, {3, 4}};
            double ax, ay, bx, by; point(e, K[sg][0], ax, ay); point(e, K[sg][1], bx, by);
            const double dir = by < ay ? 1 : -1;   // a rising segment bows up when it changes early
            gL_ = std::max(-1.0, std::min(1.0, gL_ - dir * sy / 40));
            put(i, std::round(gL_ * 100) / 100, -1, 1);
            return true;
        }
        // sideways: the segment before the node (attack, decay, release); up / down: its level
        const int TI[5] = {-1, d.A, d.D, -1, d.R};
        const int LV[5] = {d.I, d.Pk, d.S, -1, d.E};
        const int i = LV[k];
        if (!fine) {   // 21a: the node where the mouse is
            if (TI[k] >= 0) {
                double px, py; point(e, k == 4 ? 3 : k - 1, px, py);
                put(TI[k], msAtW(e, x - px), 0, 10000);
                gT_ = tPos(v[TI[k]]);
            }
            if (i >= 0) {
                const double l = std::max(0.0, std::min(1.0, levelAtY(e, y)));
                if (d.db) { const double db = l <= 0.001 ? -60 : std::max(-60.0, 20 * std::log10(l)); put(i, db <= -60 ? -60 : std::round(db * 10) / 10, -60, 0); }
                else put(i, std::round(l * 1000) / 1000, 0, 1);
                gL_ = v[i];
            }
            return true;
        }
        if (TI[k] >= 0) {
            gT_ = std::max(-ZERO_T - 0.05, std::min(std::log(10000.0 / 3), gT_ + sx * std::log(10000.0 / 3) / DRAG_PX));
            put(TI[k], msAt(gT_), 0, 10000);
        }
        if (i >= 0) {
            if (d.db) { gL_ = std::max(-60.0, std::min(0.0, gL_ - sy * DB_PX)); put(i, gL_ <= -60 ? -60 : std::round(gL_ * 10) / 10, -60, 0); }
            else { gL_ = std::max(0.0, std::min(1.0, gL_ - sy * LV_PX * (amtF() < 0 ? -1 : 1))); put(i, std::round(gL_ * 1000) / 1000, 0, 1); }
        }
        return true;
    }
    bool mouseUp() {
        const bool was = grab_ >= 0;
        grab_ = -1; qGrab_ = false;
        return was;
    }
    bool doubleClick(double x, double y) {
        auto put = [&](int i, double val) { v[i] = val; if (sink_) sink_->param(name(i), val); };
        if (kind == 0) {   // the nearest handle within 8 px (08b: two can sit close)
            int best = -1; double bd = 8;
            for (int h = 0; h < NH; h++) { double hx, hy; handle(h, hx, hy); const double dd = std::hypot(x - hx, y - hy); if (dd < bd) { bd = dd; best = h; } }
            if (best >= 0) {
                if (best < 5) { put(hG(best), 0); if (hQ(best) >= 0) put(hQ(best), Q0); }
                else if (best == 6) put(HPO, HOFF);   // (11a: HP back off)
                else { put(FO, FDEF); put(FR, 0); }
                backVersion++;
                return true;
            }
        }
        for (int e = 0; e < envs(); e++) for (int sg = 0; sg < 3; sg++) {   // a bend: back to even
            double px, py; bendPoint(e, sg, px, py);
            if (std::hypot(x - px, y - py) >= 8) continue;
            put(bendParam(e, sg), 0);
            backVersion++;
            return true;
        }
        if (kind == 1) {   // 21a: elsewhere in the FILTER well: AMOUNT back to 0
            const EnvDef d = env(0);
            if (x >= d.x && x <= d.x + d.w && y >= yTop(0) - 6 && y <= yBot(0) + 6) { put(FEAMT, AMT_DEF); backVersion++; return true; }
        }
        return false;
    }

    void paint(Painter& p) { d_.P = &p; if (kind == 0) drawEq(7); else drawEnvs(); d_.P = nullptr; }
    // (08b) the EQ in three layers: 1 the back (well, grid, labels), 2 the partials (live, ~25 a second), 4 the top (the
    // note, the curve, the handles, the read-out); the other kinds draw everything in layer 1
    void paintPart(Painter& p, int part) { d_.P = &p; if (kind == 0) drawEq(part); else if (part & 1) drawEnvs(); d_.P = nullptr; }
    int grabbed() const { return grab_; }
    static constexpr int KNOB = 30, NODE = 100;   // grab codes: 0 .. 5 the handles, KNOB, NODE + e * 20 + k (k >= 10: a bend)

private:
    EqSink* sink_;
    Draw d_;
    int grab_ = -1;
    bool qGrab_ = false;
    double gx_ = 0, gy_ = 0, g0_[NP] = {};
    double lx_ = 0, ly_ = 0, gT_ = 0, gL_ = 0;   // (08b) an envelope drag: the last mouse place, the time and level so far

    static std::string hz(double f) {
        char b[24];
        if (f >= 10000) std::snprintf(b, sizeof b, "%.0f kHz", f / 1000);
        else if (f >= 1000) std::snprintf(b, sizeof b, "%.1f kHz", f / 1000);
        else std::snprintf(b, sizeof b, "%.0f Hz", f);
        return b;
    }
    static std::string noteName(int n) {
        static const char* N[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
        return std::string(N[((n % 12) + 12) % 12]) + std::to_string(n / 12 - 1);   // scientific: A2 = 110 Hz
    }

    void drawEq(int part) {
        const double w = EQ_W, h = EQ_H;
        const double xl = GX + 4, xr = GX + GW - 4;   // the Hz grid slides with the note; the curve does not
        if (part & 1) {
        d_.box(0, 0, w, h, 0, C::bg);
        d_.box(0, 0, w, PANEL_H, 0, C::panel);
        d_.line(0.4, 0, 0.4, PANEL_H - 5, C::divider, 0.8);   // after the left column
        d_.box(GX, GY, GW, GH, 1, C::well);
        for (double f : {20.0, 50.0, 100.0, 200.0, 500.0, 1000.0, 2000.0, 5000.0, 10000.0, 20000.0})
            if (xOfHz(f) > xl && xOfHz(f) < xr) d_.line(xOfHz(f), GY + 4, xOfHz(f), GY + GH - 14, C::grid, 0.6);
        for (double db : {-12.0, 0.0, 12.0}) d_.line(GX + 4, yOfDb(db), GX + GW - 4, yOfDb(db), db == 0 ? C::divider : C::grid, 0.6);
        static const double LF[9] = {20, 50, 200, 500, 1000, 2000, 5000, 10000, 20000};
        static const char* LT[9] = {"20", "50", "200", "500", "1k", "2k", "5k", "10k", "20k"};
        const double nx = xOfO(shift());
        for (int i = 0; i < 9; i++) {
            const double x = xOfHz(LF[i]);
            if (std::fabs(x - nx) > 10 && x > xl + 6 && x < xr - 14) d_.text(LT[i], x, GY + GH - 4, 6, C::dim, SANS, 1);
        }
        d_.text("Hz", GX + GW - 4, GY + GH - 4, 6, C::dim, SANS, 2);
        }
        if (part & 2) {
        // the sound's partials, faintly (their level against the fundamental, -60 .. 0 dB up to the 0 dB line)
        // (08b: while a note sounds, what it plays now; one stroke for all, RULEBOOK)
        d_.col(C::track, 0.6); d_.P->lineWidth(0.7); d_.P->newPath();
        bool any = false;
        for (size_t i = 0; i + 1 < partials.size(); i += 2) {
            const double x = xOfO(partials[i] + shift());
            if (x < GX + 4 || x > GX + GW - 4) continue;
            const double top = yOfDb(std::max(-DBR, partials[i + 1] * DBR / 60));
            if (yOfDb(-DBR) - top > 0.5) { d_.P->moveTo(x, yOfDb(-DBR)); d_.P->lineTo(x, top); any = true; }
        }
        if (any) d_.P->stroke();
        }
        if (!(part & 4)) return;
        const double nx = xOfO(shift());   // (08b: the note's marker moves, not the EQ)
        // the played note (08b: it can leave the picture when EQ FOLLOW holds the EQ still)
        if (nx > xl && nx < xr) {
            d_.col(C::accent, 0.7); d_.P->dash(2, 2); d_.P->lineWidth(0.8); d_.P->newPath(); d_.P->moveTo(nx, GY + 14); d_.P->lineTo(nx, GY + GH - 14); d_.P->stroke(); d_.P->dash(0, 0);
            d_.text(noteName(note), nx, GY + GH - 4, 6.5, C::text, MONOF, 1);
        }
        // the curve, a faint tint under it (user 12-07: as under the envelopes), clipped to the plot
        const int N = 240;
        double ys[N + 1], xs[N + 1];
        const double yLo = yOfDb(-DBR - 2);
        for (int i = 0; i <= N; i++) { xs[i] = GX + 6 + (GW - 12) * i / (double)N; ys[i] = std::min(yLo, yOfDb(std::max(-DBR - 2, std::min(DBR, curve(oOfX(xs[i]) - shift()))))); }
        d_.col(C::accent, 0.05); d_.P->newPath(); d_.P->moveTo(xs[0], yLo);
        for (int i = 0; i <= N; i++) d_.P->lineTo(xs[i], ys[i]);
        d_.P->lineTo(xs[N], yLo); d_.P->closePath(); d_.P->fill();
        d_.col(C::accent); d_.P->lineWidth(1.4); d_.P->newPath();
        for (int i = 0; i <= N; i++) { if (i == 0) d_.P->moveTo(xs[i], ys[i]); else d_.P->lineTo(xs[i], ys[i]); }
        d_.P->stroke();
        static const char* HL[NH] = {"L", "1", "2", "3", "H", "F", "HP"};
        for (int hh = 0; hh < NH; hh++) {
            double x, y; handle(hh, x, y);
            const bool sel = grab_ == hh;
            d_.disc(x, y, sel ? 5.2 : 4.4, sel ? C::text : C::well);
            d_.ring(x, y, sel ? 5.2 : 4.4, sel ? C::accent : C::label, 1.2);
            d_.text(HL[hh], x, y + (hh == 6 ? 1.8 : 2.3), hh == 6 ? 4.6 : 6.5, sel ? C::bg : C::label, BOLDF, 1);   // (11a: HP, two letters)
        }
        std::string info = "F up/down = res \xC2\xB7 alt-drag a bump = Q";
        if (grab_ >= 0 && grab_ < NH) {
            char b[80];
            const double at = noteHz() * std::pow(2.0, v[hO(grab_)] - shift());
            if (grab_ == 6) std::snprintf(b, sizeof b, "HP %s \xC2\xB7 %d dB/oct", v[HPO] <= HOFF + 1e-3 ? "off" : hz(at).c_str(), v[HPS] > 0.5 ? 24 : 12);
            else if (grab_ == 5) std::snprintf(b, sizeof b, "F %s \xC2\xB7 res %d %% \xC2\xB7 %d dB/oct", v[FO] >= FOFF - 1e-3 ? "open" : hz(at).c_str(), (int)std::lround(v[FR] * 100), v[FSLOPE] > 0.5 ? 24 : 12);
            else if (hQ(grab_) >= 0) std::snprintf(b, sizeof b, "%s \xC2\xB7 %s \xC2\xB7 %+.1f dB \xC2\xB7 Q %.1f", HL[grab_], hz(at).c_str(), v[hG(grab_)], v[hQ(grab_)]);
            else std::snprintf(b, sizeof b, "%s \xC2\xB7 %s \xC2\xB7 %+.1f dB", HL[grab_], hz(at).c_str(), v[hG(grab_)]);
            info = b;
        }
        d_.text(info, GX + 4, GY + 9, 6.5, grab_ >= 0 && grab_ < NH ? C::text : C::dim, SANS, 0);
        (void)h;
    }

    void drawEnvs() {
        const double w = W(), h = H();
        d_.box(0, 0, w, h, 0, C::panel);
        if (kind == 1) d_.line(0.4, 0, 0.4, h, C::divider, 0.8);   // after the EQ
        if (kind == 2) d_.line(ampX(3) - 10, 4, ampX(3) - 10, h, C::divider, 0.8);   // the master, set apart
        static const char* KN[5] = {"initial", "peak", "sustain", "", "end"};
        static const char* SN[3] = {"attack bend", "decay bend", "release bend"};
        for (int e = 0; e < envs(); e++) {
            const EnvDef d = env(e);
            d_.box(d.x, 0, d.w, h, 0, C::well);   // (square: it runs on into the A / D / S / R strip under the box)
            if (d.master) { d_.box(d.x + 5, 3, 2, 9, 0, C::accent); d_.text(d.name, d.x + 10, 10, 6.8, C::text, BOLDF, 0, 1, 0.25); }
            else d_.text(d.name, d.x + 5, 10, 6.8, C::text, BOLDF, 0, 1, 0.25);
            // the right label: the grabbed node's or bend's value, else (the master) its word
            std::string r = d.master ? "master" : "";
            bool hot = false;
            char b[48];
            if (grab_ >= NODE && (grab_ - NODE) / 20 == e) {
                const int k = (grab_ - NODE) % 20;
                if (k >= 10) std::snprintf(b, sizeof b, "%s %+d %%", SN[k - 10], (int)std::lround(v[bendParam(e, k - 10)] * 100));
                else {
                    const int LV[5] = {d.I, d.Pk, d.S, -1, d.E};
                    const int i = LV[k];
                    if (!d.db) std::snprintf(b, sizeof b, "%s %d %%", KN[k], (int)std::lround(v[i] * 100));
                    else if (v[i] <= -60) std::snprintf(b, sizeof b, "%s -inf dB", KN[k]);
                    else std::snprintf(b, sizeof b, "%s %+.1f dB", KN[k], v[i]);
                }
                r = b; hot = true;
            }
            if (d.amount) {   // 21a: AMOUNT's readout right of the title (the curve is the control), or the grabbed value
                char a[24]; std::snprintf(a, sizeof a, "%+d %%", (int)std::lround(v[FEAMT]));
                const double ax = d.x + d.w - 5;
                if (hot) d_.text(r, ax, 10, 6, C::text, MONOF, 2);
                else {
                    d_.text(a, ax, 10, 6.5, grab_ == KNOB ? C::accent : C::text, MONOF, 2);
                    d_.text("AMOUNT", ax - 6.5 * 0.6 * std::strlen(a) - 4, 10, 6.8, C::label, SANS, 2, 1, 0.25);
                }
            } else if (!r.empty()) {   // (a grabbed value one row under the name: the narrow wells)
                d_.text(r, d.x + d.w - 5, hot ? 19 : 10, 6, hot ? C::text : C::label, hot ? MONOF : SANS, 2);
            }
            d_.line(d.x + 4, yBase(e), d.x + d.w - 4, yBase(e), C::divider, 0.6);
            double px[5], py[5];
            for (int k = 0; k < 5; k++) point(e, k, px[k], py[k]);
            // the curve: each segment bent as the engine bends it (envShape); the sustain's stretch flat; a tint under it
            std::vector<double> cx, cy;
            cx.push_back(px[0]); cy.push_back(py[0]);
            for (int k = 0; k < 4; k++) {
                if (k == 2) { cx.push_back(px[3]); cy.push_back(py[3]); continue; }
                const int sg = k == 0 ? 0 : (k == 1 ? 1 : 2);
                const double c = v[bendParam(e, sg)];
                const int n = std::max(2, (int)std::ceil((px[k + 1] - px[k]) / 2));
                for (int j = 1; j <= n; j++) { const double u = (double)j / n; cx.push_back(px[k] + (px[k + 1] - px[k]) * u); cy.push_back(py[k] + (py[k + 1] - py[k]) * envShape(u, c)); }
            }
            d_.col(C::accent, 0.05); d_.P->newPath(); d_.P->moveTo(cx[0], yBase(e));
            for (size_t j = 0; j < cx.size(); j++) d_.P->lineTo(cx[j], cy[j]);
            d_.P->lineTo(cx.back(), yBase(e)); d_.P->closePath(); d_.P->fill();
            d_.col(C::accent); d_.P->lineWidth(1.3); d_.P->newPath();
            for (size_t j = 0; j < cx.size(); j++) { if (j == 0) d_.P->moveTo(cx[j], cy[j]); else d_.P->lineTo(cx[j], cy[j]); }
            d_.P->stroke();
            for (int sg = 0; sg < 3; sg++) {   // the bends: small diamonds at each segment's middle
                double bx, by; bendPoint(e, sg, bx, by);
                const bool sel = grab_ == NODE + e * 20 + 10 + sg;
                const double s = sel ? 3.2 : 2.6;
                d_.col(sel ? C::text : C::well); d_.P->newPath();
                d_.P->moveTo(bx, by - s); d_.P->lineTo(bx + s, by); d_.P->lineTo(bx, by + s); d_.P->lineTo(bx - s, by); d_.P->closePath(); d_.P->fill();
                d_.col(sel ? C::accent : C::label); d_.P->lineWidth(1); d_.P->newPath();
                d_.P->moveTo(bx, by - s); d_.P->lineTo(bx + s, by); d_.P->lineTo(bx, by + s); d_.P->lineTo(bx - s, by); d_.P->closePath(); d_.P->stroke();
            }
            for (int k : {0, 1, 2, 4}) {   // the nodes: hollow squares (user 12-07)
                const bool sel = grab_ == NODE + e * 20 + k;
                const double s = sel ? 3 : 2.4;
                d_.box(px[k] - s, py[k] - s, 2 * s, 2 * s, 0, sel ? C::accent : C::well);
                d_.col(sel ? C::accent : C::text); d_.P->lineWidth(1.1); d_.P->newPath(); d_.P->rect(px[k] - s, py[k] - s, 2 * s, 2 * s); d_.P->stroke();
            }
        }
    }
};

}  // namespace shd
