// Sshaper display: the EQ page's body (mockup v08): the EQ curve over frequency, the filter as one more handle, the
// filter envelope and the volume envelope (AMP). The box is 422 x 142 at the device's (243, 27), right of the FOLLOW
// view; it is shown on the EQ page only (the LINES page hides it).
//
//   The curve is measured from the played note (agreed 12-04: it follows the note fully). The picture is pinned to the
//   note (user, 12-04, build 04e): 2 octaves under it .. 10 above, so the curve, the handles and the partials stay put
//   and only the Hz labels underneath slide when another note is played (A2 until then). Handles: L (low
//   shelf), 1 and 2 (bumps), H (high shelf): drag sideways = where, up/down = how much; F (the filter's cutoff): sideways
//   = where, up/down = resonance. Double-click a handle: back to flat (F: open).
//   FILTER: the cutoff's own envelope per note: start (up/down), attack (sideways) up to the cutoff, decay (sideways)
//   to the held point (up/down), release (sideways) back to the start. AMP: attack, decay to the sustain (up/down),
//   release.
//   The sound's partials stand faintly under the curve.
//
// in:  set <name> <value> (each parameter's value, echoed by Live), note <midi>, partials <o dB  o dB ...>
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

// the curve's shape: the same formulas as the engine's (Engine::eqDb, Engine::filterDb; the display test checks)
inline double eqCurve(double o, const double* p) {
    double d = p[1] / (1 + std::exp(4 * (o - p[0])));
    d += p[3] * std::exp(-((o - p[2]) / 0.6) * ((o - p[2]) / 0.6));
    d += p[5] * std::exp(-((o - p[4]) / 0.6) * ((o - p[4]) / 0.6));
    d += p[7] / (1 + std::exp(-4 * (o - p[6])));
    return d;
}
inline double filterCurve(double x, double res) {
    double d = x > 0 ? -12 * x : 0;
    if (res > 0 && x > -1 && x < 1) d += res * 12 * std::exp(-(x / 0.25) * (x / 0.25));
    return d;
}

class EqView {
public:
    static constexpr double W = 422, H = 142, PANEL_H = 138;
    static constexpr double GX = 8, GY = 0, GW = 236, GH = 134;         // the curve's well
    static constexpr double EX = 256, EW = 158, EH = 65, EY0 = 0, EY1 = 69;   // the two envelopes' wells
    static constexpr double DBR = 18, FOFF = 10;                        // the curve's dB range; the filter's "open"
    static constexpr double O_LO = -2, O_HI = 10;                       // the axis: octaves from the note (the handles' range)
    // the parameters, by name (message names; Live parameter units: octaves from the note, dB, 0..1, ms)
    enum P { LO, LG, B1O, B1G, B2O, B2G, HO, HG, FO, FR, FES, FEA, FED, FEH, FER, AA, AD, AS, AR, NP };
    static const char* name(int i) {
        static const char* N[NP] = {"eqlo", "eqlg", "eq1o", "eq1g", "eq2o", "eq2g", "eqho", "eqhg", "eqfo", "eqfr",
                                    "fes", "fea", "fed", "feh", "fer", "aa", "ad", "as", "ar"};
        return N[i];
    }
    double v[NP] = {0, 0, 2, 0, 4, 0, 6, 0, FOFF, 0, 0, 5, 300, 0, 200, 5, 300, 0, 80};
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
    double curve(double o) const {
        double d = eqCurve(o, v);
        if (v[FO] < FOFF - 1e-3) d += filterCurve(o - v[FO], v[FR]);
        return d;
    }
    // the five handles: L, 1, 2, H, F
    void handle(int h, double& x, double& y) const {
        static const int O[5] = {LO, B1O, B2O, HO, FO}, G[5] = {LG, B1G, B2G, HG, -1};
        x = xOfO(v[O[h]]);
        y = yOfDb(h == 4 ? std::max(-DBR, std::min(DBR, curve(v[FO]))) : v[G[h]]);
    }
    // the envelopes' points (env 0 FILTER, 1 AMP; point 0 start .. 4 release end)
    static double seg(double ms) { return 4 + 32 * std::log(std::max(3.0, ms) / 3) / std::log(10000.0 / 3); }
    static double msOf(double px) { return 3 * std::exp(std::max(0.0, px - 4) / 32 * std::log(10000.0 / 3)); }
    static double yTop(int e) { return (e ? EY1 : EY0) + 15; }
    static double yBot(int e) { return (e ? EY1 : EY0) + EH - 16; }
    static double yOfOct(double off) { return yBot(0) - (off + 6) / 8 * (yBot(0) - yTop(0)); }
    static double octOfY(double y) { return (yBot(0) - y) / (yBot(0) - yTop(0)) * 8 - 6; }
    double sustainGain() const { return v[AS] <= -60 ? 0 : std::pow(10.0, v[AS] / 20); }
    void point(int e, int k, double& x, double& y) const {
        const double x0 = EX + 6;
        const double a = e ? v[AA] : v[FEA], d = e ? v[AD] : v[FED], r = e ? v[AR] : v[FER];
        const double x1 = x0 + seg(a), x2 = x1 + seg(d), x3 = x2 + 30, x4 = x3 + seg(r);
        const double X[5] = {x0, x1, x2, x3, x4};
        x = X[k];
        if (e == 0) {
            const double Y[5] = {yOfOct(v[FES]), yOfOct(0), yOfOct(v[FEH]), yOfOct(v[FEH]), yOfOct(v[FES])};
            y = Y[k];
        } else {
            const double hy = yBot(1) - sustainGain() * (yBot(1) - yTop(1));
            const double Y[5] = {yBot(1), yTop(1), hy, hy, yBot(1)};
            y = Y[k];
        }
    }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y) {
        grab_ = -1;
        double best = 8;   // HAND-PICKED: 8 px around a handle or a point picks it
        for (int h = 0; h < 5; h++) { double hx, hy; handle(h, hx, hy); const double d = std::hypot(x - hx, y - hy); if (d < best) { best = d; grab_ = h; } }
        for (int e = 0; e < 2; e++) for (int k : {0, 1, 2, 4}) {
            if (e == 1 && k == 0) continue;   // the AMP starts from silence
            double px, py; point(e, k, px, py);
            const double d = std::hypot(x - px, y - py);
            if (d < best) { best = d; grab_ = 10 + e * 5 + k; }
        }
        if (grab_ < 0) return false;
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
        if (grab_ < 5) {
            static const int O[5] = {LO, B1O, B2O, HO, FO}, G[5] = {LG, B1G, B2G, HG, -1};
            put(O[grab_], std::round((g0_[O[grab_]] + dx * opx) * 48) / 48, grab_ == 4 ? -1 : -2, grab_ == 4 ? FOFF : 9);
            if (grab_ == 4) put(FR, g0_[FR] - dy / 60, 0, 1);   // HAND-PICKED: 60 px from none to full resonance
            else put(G[grab_], std::round((g0_[G[grab_]] - dy * DBR / (GH / 2 - 16)) * 10) / 10, -DBR, DBR);
            return true;
        }
        const int e = (grab_ - 10) / 5, k = (grab_ - 10) % 5;
        double px, py; point(e, k, px, py);
        // sideways: the segment before the point (attack, decay, release); up/down: its level
        auto time = [&](int i, int prevK) {
            double qx, qy; point(e, prevK, qx, qy);
            const double base = qx, g0 = base + seg(g0_[i]);
            put(i, std::round(msOf(g0 + dx - base)), 3, 10000);
        };
        if (k == 1) time(e ? AA : FEA, 0);
        if (k == 2) time(e ? AD : FED, 1);
        if (k == 4) time(e ? AR : FER, 3);
        if (e == 0 && k == 0) put(FES, std::round(octOfY(yOfOct(g0_[FES]) + dy) * 10) / 10, -6, 2);
        if (e == 0 && k == 2) put(FEH, std::round(octOfY(yOfOct(g0_[FEH]) + dy) * 10) / 10, -6, 2);
        if (e == 1 && k == 2) {
            const double g = std::max(0.0, std::min(1.0, (yBot(1) - (yBot(1) - std::pow(10.0, g0_[AS] / 20) * (yBot(1) - yTop(1)) + dy)) / (yBot(1) - yTop(1))));
            put(AS, g < 0.001 ? -60 : std::round(20 * std::log10(g) * 10) / 10, -60, 0);
        }
        (void)px; (void)py;
        return true;
    }
    bool mouseUp() { const bool was = grab_ >= 0; grab_ = -1; return was; }
    bool doubleClick(double x, double y) {
        for (int h = 0; h < 5; h++) {
            double hx, hy; handle(h, hx, hy);
            if (std::hypot(x - hx, y - hy) >= 8) continue;
            static const int G[4] = {LG, B1G, B2G, HG};
            if (h < 4) { v[G[h]] = 0; if (sink_) sink_->param(name(G[h]), 0); }
            else { v[FO] = FOFF; v[FR] = 0; if (sink_) { sink_->param(name(FO), FOFF); sink_->param(name(FR), 0); } }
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
        static const char* HL[5] = {"L", "1", "2", "H", "F"};
        for (int h = 0; h < 5; h++) {
            double x, y; handle(h, x, y);
            const bool sel = grab_ == h || (grab_ < 0 && h == 4 && v[FO] < FOFF - 1e-3);
            d_.disc(x, y, sel ? 5.2 : 4.4, sel ? C::text : C::well);
            d_.ring(x, y, sel ? 5.2 : 4.4, sel ? C::accent : C::label, 1.2);
            d_.text(HL[h], x, y + 2.3, 6.5, sel ? C::bg : C::label, BOLDF, 1);
        }
        std::string info = "pinned to the played note \xC2\xB7 F up/down = res";
        if (grab_ >= 0 && grab_ < 5) {
            static const int O[5] = {LO, B1O, B2O, HO, FO}, G[5] = {LG, B1G, B2G, HG, -1};
            char b[64];
            if (grab_ == 4) std::snprintf(b, sizeof b, "F %s \xC2\xB7 res %d %%", v[FO] >= FOFF - 1e-3 ? "open" : hz(noteHz() * std::pow(2.0, v[FO])).c_str(), (int)std::lround(v[FR] * 100));
            else std::snprintf(b, sizeof b, "%s %s \xC2\xB7 %+.1f dB", HL[grab_], hz(noteHz() * std::pow(2.0, v[O[grab_]])).c_str(), v[G[grab_]]);
            info = b;
        }
        d_.text(info, GX + 4, GY + 9, 6.5, grab_ >= 0 && grab_ < 5 ? C::text : C::dim, SANS, 0);
        // ---- the envelopes
        for (int e = 0; e < 2; e++) {
            const double y0 = e ? EY1 : EY0;
            d_.box(EX, y0, EW, EH, 1, C::well);
            d_.text(e ? "AMP" : "FILTER", EX + 4, y0 + 9, 6.8, C::text, BOLDF, 0, 1, 0.25);
            char r[48];
            if (e == 0) std::snprintf(r, sizeof r, "start %+.1f  hold %+.1f oct", v[FES], v[FEH]);
            else std::snprintf(r, sizeof r, "S %s", v[AS] <= -60 ? "-inf dB" : (std::to_string((int)std::lround(v[AS])) + " dB").c_str());
            d_.text(r, EX + EW - 4, y0 + 9, 6.5, C::label, MONOF, 2);
            if (e == 0) { d_.col(C::grid); d_.P->dash(1.5, 2); d_.P->lineWidth(0.6); d_.P->newPath(); d_.P->moveTo(EX + 4, yOfOct(0)); d_.P->lineTo(EX + EW - 4, yOfOct(0)); d_.P->stroke(); d_.P->dash(0, 0); }
            double px[5], py[5];
            for (int k = 0; k < 5; k++) point(e, k, px[k], py[k]);
            d_.col(C::accent); d_.P->lineWidth(1.3); d_.P->newPath(); d_.P->moveTo(px[0], py[0]);
            for (int k = 1; k < 5; k++) d_.P->lineTo(px[k], py[k]);
            d_.P->stroke();
            for (int k : {0, 1, 2, 4}) {
                if (e == 1 && k == 0) continue;
                const bool sel = grab_ == 10 + e * 5 + k;
                d_.disc(px[k], py[k], sel ? 3.2 : 2.6, C::text);
                d_.ring(px[k], py[k], sel ? 3.2 : 2.6, C::accent, 1);
            }
            const std::string t = "A " + ms(e ? v[AA] : v[FEA]) + "  D " + ms(e ? v[AD] : v[FED]) + "  R " + ms(e ? v[AR] : v[FER]) + (e ? "" : "  top = F");
            d_.text(t, EX + 4, y0 + EH - 4, 6.5, C::label, MONOF, 0);
        }
    }
};

}  // namespace shd
