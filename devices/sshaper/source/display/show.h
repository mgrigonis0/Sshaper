// Sshaper display (15c, the redesign, user 12-15, mockup redesign_v3 / v4): the SPECTRUM strip on the SOUND page, over
// the chosen lane's points. It replaces the wheels and the show-case (09a): the tool column (sshaper.tool.js) arms a
// tool (a lane's action at an amount); a press here is that tool's pull. It always shows the sound at the cursor: the
// spectrum (the note at the left, SWEEP_TOP octaves over it at the right), every tone as a bar (noise a soft hill as
// wide as its band); while held, the band shaded and each tone's level as the pull leaves it (tones.h Gesture).
//
// The press (agreed 12-15, "way more intuitive than the wheel"):
//   - where it lands is the aim; moving sideways widens the band both ways (|dx|); higher = stronger (from the strip
//     just above the zone, 0 %, to the top, 100 %)
//   - the bottom quarter is the zone ("re-roll / cancel", see-through over the spectrum, user 12-15): moving into it
//     drops the pull (the sound goes back; let go there and nothing is kept); moving back up out of it rolls the tool's
//     picks again (a new deal) and goes on from there
//   - let go above the zone: the pull is kept (a new point on the lane)
// A press with no tool armed does nothing. The band never runs past the strip's ends (user 12-15).
//
// 25a (user 12-25: "the spectrum does not show REVOICE, VOWEL, FM"): the sound as it is played: every tone where it sounds and
// as loud as it sounds (REVOICE, VOWEL, FM's side tones, the levels, cuts, EQ and filter; while a note sounds its own tones,
// moving), with UNDER octaves of room under the note for what FM and REVOICE put there. A tool's band aims at the tones as
// committed (f).
// in:  shown <f dB layer width flags octaves ...> (tones.h, from sshaper~: the sound at the cursor, a sounding note's tones,
//      and at a press the sound with its candidates), tool <lane> <action> <amount> (from the tool column; lane -1: none armed)
// out (ShowSink): sweep / msweep / ssweep (as the wheels sent them), release, cancel, redeal <circle>
#pragma once
#include "draw.h"
#include "tones.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace shd {

struct ShowSink {
    virtual ~ShowSink() = default;
    virtual void sweep(int arc, double f0, double f1, double strength, double along) = 0;
    virtual void msweep(int arc, double f0, double f1, double speed, double strength, double along) = 0;
    virtual void ssweep(int wheel, int arc, double f0, double f1, double strength, double along) = 0;
    virtual void release() = 0;
    virtual void cancel() = 0;
    virtual void redeal(int circle) = 0;
};

// the lanes and their tools (sshaper.list.js TOOLS), three a lane (25b, user 12-25: RE-BLEND in the middle of each; on TIMBRE
// in BLEND's place): 0 TIMBRE ADD RE-BLEND PRUNE; 1 VIBRATO, 2 AMP .. CALM; 3 REVOICE .. RETURN; 4 VOWEL .. FLATTEN; 5 FM .. LESS
inline const char* laneWord(int l) { static const char* N[6] = {"timbre", "vibrato", "amp", "revoice", "vowel", "fm"}; return N[l < 0 ? 0 : l > 5 ? 5 : l]; }
inline const char* toolWord(int l, int a) {
    static const char* T[6][3] = {{"add", "re-blend", "prune"}, {"add", "re-blend", "calm"}, {"add", "re-blend", "calm"}, {"add", "re-blend", "return"}, {"add", "re-blend", "flatten"}, {"add", "re-blend", "less"}};
    return T[l < 0 ? 0 : l > 5 ? 5 : l][a < 0 ? 0 : a > 2 ? 2 : a];
}

// a tool's amount in its own unit, as the tool's cell reads it (sshaper.list.js amountT; the test checks both sides of it
// against the engine): TIMBRE's tools, RE-BLEND and the take-away tools the share they take, VIBRATO the turn,
// AMP the nearest note length, REVOICE semitones, VOWEL peaks, FM the modulator
inline std::string amountWord(int l, int a, double u) {
    char b[24];
    u = u < 0 ? 0 : (u > 1 ? 1 : u);
    if (l == 0 || a >= 1) { const double lo = l == 0 ? 0.1 : 0.15; std::snprintf(b, sizeof b, "%d %%", (int)std::lround((lo + (1 - lo) * u) * 100)); }
    else if (l == 1) std::snprintf(b, sizeof b, "%.2f s", speedAt(0, u));
    else if (l == 2) return speedWord(1, speedAt(1, u));
    else if (l == 3) std::snprintf(b, sizeof b, "%d st", 1 + (int)std::lround(11 * u));
    else if (l == 4) std::snprintf(b, sizeof b, "%d peaks", 2 + (int)std::lround(8 * u));
    else std::snprintf(b, sizeof b, "h%d", 1 + (int)std::lround(31 * u));
    return b;
}

class ShowView {
public:
    static constexpr double W = 425, H = 56;          // the strip (24a: device x 228.6 .. 653.6, y 6.4 .. 62.4)
    // the box round it (device 228, 0): the wrapper moves the drawing and the mouse by OX, OY; the panel and the device's
    // ground round the strip are drawn here too
    static constexpr double BOX_W = 428, BOX_H = 64, OX = 0.6, OY = 6.4;
    static constexpr double PAD = 8;                  // the spectrum's ends inside the strip (the band stops there)
    static constexpr double UNDER = 2;                // (25a) HAND-PICKED: octaves shown under the note
    static constexpr double FLOOR_DB = -48;           // HAND-PICKED (as 09a's show-case): a bar's foot; 0 dB fills the height
    static constexpr double ZT = H * 0.75;            // agreed (12-15: "1/4 of the whole lane's height"): the zone's top
    static constexpr double TOP = 14;                 // the bars' top (under the label line); full strength here
    std::vector<ToneDot> tones;
    Gesture g;
    int lane = -1, act = 0;                           // the armed tool (lane -1: none)
    double amount = 0.5;
    bool held = false, below = false;
    int roll = 1;                                     // the deal's number in this press (the readout)
    double x0 = 0, fAim = 0, hw = 0, str = 0;

    explicit ShowView(ShowSink* s = nullptr) : s_(s) {}
    void setTones(const double* a, int n) { readShown(tones, a, n); }
    void setTool(int l, int a, double amt) { if (held) return; lane = l; act = a; amount = std::max(0.0, std::min(1.0, amt)); }

    static constexpr double OCT_W = (W - 2 * PAD) / (TOP_OCT + UNDER);   // an octave's width
    double xOfOct(double o) const { return PAD + OCT_W * (o + UNDER); }
    double xOf(double f) const { return xOfOct(f * TOP_OCT); }
    double fOf(double x) const { return std::max(0.0, std::min(1.0, ((x - PAD) / OCT_W - UNDER) / TOP_OCT)); }
    double strengthAt(double y) const { return std::max(0.0, std::min(1.0, (ZT - 3 - y) / (ZT - 3 - TOP))); }

    // ---- the mouse (true: repaint)
    bool mouseDown(double x, double y) {
        if (lane < 0 || y >= ZT || x < 0 || x > W) return false;
        held = true; below = false; roll = 1;
        x0 = x; fAim = fOf(x); hw = 0; str = strengthAt(y);
        send();
        return true;
    }
    bool mouseDrag(double x, double y) {
        if (!held) return false;
        if (y >= ZT) {   // into the zone: the pull goes (the sound back as it was)
            if (!below) { below = true; if (s_) s_->cancel(); }
            return true;
        }
        if (below) {   // back up out of the zone: the tool's picks rolled again, the pull goes on
            below = false; roll++;
            if (s_ && lane < 3) s_->redeal(lane == 0 ? 0 : 1);
        }
        hw = std::fabs(x - x0) / (OCT_W * TOP_OCT);
        str = strengthAt(y);
        send();
        return true;
    }
    bool mouseUp() {
        if (!held) return false;
        held = false;
        if (s_) { if (below) s_->cancel(); else s_->release(); }
        below = false; g.on = g.out = g.aimed = false;
        return true;
    }

    // the band, kept inside the strip's ends
    double lo() const { return std::max(0.0, fAim - hw); }
    double hi() const { return std::min(1.0, fAim + hw); }
    // the pull as the wheels sent it
    void send() {
        const double f0 = lo(), f1 = hi(), s = str;
        g.on = true; g.aimed = true; g.out = s > 0; g.lo = f0; g.hi = f1; g.str = s;
        if (lane == 0) { g.kind = 0; g.arc = act == 1 ? 3 : act; g.speed = 0; if (s_) s_->sweep(g.arc, f0, f1, s, amount); }   // (brain.h: 3 RE-BLEND)
        else if (lane <= 2) {   // VIBRATO (WOBBLE: arc 0) / AMP (arc 1); CALM arc 2, RE-BLEND 3 / 4. The amount: the speed (slow .. fast); CALM, RE-BLEND: how many (few .. all)
            const int arc = act == 1 ? 2 + lane : act == 2 ? 2 : lane - 1;
            g.kind = 1; g.arc = arc; g.speed = arc >= 2 ? 0 : speedAt(arc, amount);
            if (s_) s_->msweep(arc, f0, f1, g.speed, s, arc >= 2 ? amount : -1);
        } else {
            g.kind = act == 2 ? 3 : 2; g.arc = lane - 3; g.speed = 0;
            if (s_) s_->ssweep(act == 0 ? 0 : 3 - act, lane - 3, f0, f1, s, amount);
        }
    }
    // the readout (top right): what is armed, and while held the roll and the strength
    std::string readout() const {
        if (lane < 0) return "";
        char b[96];
        std::snprintf(b, sizeof b, "%s \xC2\xB7 %s %s", laneWord(lane), toolWord(lane, act), amountWord(lane, act, amount).c_str());
        std::string t = b;
        if (held && !below) { std::snprintf(b, sizeof b, " \xC2\xB7 roll %d \xC2\xB7 strength %d %%", roll, (int)std::lround(str * 100)); t += b; }
        if (held && below) t += " \xC2\xB7 let go: nothing kept";
        return t;
    }
    // the zone's words (user 12-15: "write just that re-roll / cancel")
    static const char* zoneWords() { return "re-roll / cancel"; }

    // three parts (25b, RULEBOOK "Layers"; the wrapper stores the first and the last): 1 the back (the ground, the title, the
    // readout: drawn again when the readout changes), 2 the band and the tones (live), 4 the zone (when the pull enters or leaves it)
    bool inZone() const { return held && below; }
    void paint(Painter& p) { for (int part : {1, 2, 4}) paintPart(p, part); }
    void paintPart(Painter& p, int part) {
        d_.P = &p;
        if (part == 1) back(); else if (part == 2) live(); else zone();
        d_.P = nullptr;
    }

private:
    ShowSink* s_;
    Draw d_;
    Gesture idle_;
    void back() {
        d_.box(-OX, -OY, BOX_W, 4, 0, C::bg); d_.box(-OX, 4 - OY, BOX_W, BOX_H - 4, 0, C::panel);
        d_.box(0, 0, W, H, 0, C::well);
        d_.text("SPECTRUM", 5, 9.4, 6.2, C::label, BOLDF, 0, 1, 0.25);
        const std::string r = readout();
        if (!r.empty()) d_.text(r, W - 5, 9, 5.6, C::accent, MONOF, 2);
    }
    void live() {
        const double b = H - 3, hb = b - TOP;
        if (g.on && g.aimed && !below) {
            const double xa = xOf(g.lo), xb = xOf(g.hi);
            d_.box(xa, TOP - 2, std::max(0.6, xb - xa), b - TOP + 2, 0, C::accent, g.out ? 0.16 : 0.08);
            d_.line(xa, TOP - 2, xa, b, C::accent, 0.8, 0.8); d_.line(xb, TOP - 2, xb, b, C::accent, 0.8, 0.8);
        }
        const Gesture& G = g.on && !below ? g : idle_;
        for (const ToneDot& t : tones) {
            if (t.o > TOP_OCT + 0.001f || t.o < -UNDER) continue;
            const bool cand = t.cand(), pick = G.picks(t);
            if (cand && (!G.on || G.kind != 0 || G.arc == 2 || !G.inBand(t))) continue;   // (candidates: only the band's)
            const double full = hb * std::max(0.0, std::min(1.0, (t.db - FLOOR_DB) / -FLOOR_DB)), sh = std::max(0.0, std::min(1.0, G.share(t)));
            const double x = xOfOct(t.o), h = full * sh;
            const bool moving = t.wob() || t.drift();
            const Col& c = pick ? C::accent : moving ? C::accent : C::label;
            const double ca = pick ? 1 : moving ? 0.6 : 0.8;
            if (t.noise()) {
                const double hw2 = std::max(1.5, std::min(OCT_W * t.w / 2, std::min(x - PAD, W - PAD - x)));
                if (cand) hill(x, hw2, full, b, nullptr, &C::accent, 0.45, true);
                if (h > 0.2) { hill(x, hw2, h, b, &c, nullptr, 0.22 * ca, false); hill(x, hw2, h, b, nullptr, &c, 0.8 * ca, false); }
            } else {
                if (cand) { d_.P->dash(1.2, 1.2); d_.line(x, b, x, b - full, C::accent, 0.5, 0.35); d_.P->dash(0, 0); }
                if (h > 0.2) d_.line(x, b, x, b - h, c, 1.2, ca);
            }
        }
    }
    void zone() {
        // the zone: see-through over the spectrum's foot, its top a dashed line, two words (user 12-15)
        const bool act = inZone();
        d_.box(0, ZT, W, H - ZT, 0, C::well, act ? 0.55 : 0.35);
        d_.P->dash(2, 2); d_.line(PAD, ZT, W - PAD, ZT, act ? C::accent : C::track, 0.6, act ? 0.9 : 0.6); d_.P->dash(0, 0);
        d_.text(zoneWords(), W / 2, ZT + 9.3, 5.5, act ? C::accent : C::label, SANS, 1, act ? 0.75 : 0.32);
        d_.text("low", PAD + 3, H - 3.5, 5, C::dim, SANS, 0);
        d_.text("high", W - PAD - 3, H - 3.5, 5, C::dim, SANS, 2);
    }
    void hill(double x, double hw, double h, double b, const Col* fill, const Col* stroke, double a, bool dashed) {
        d_.P->newPath(); d_.P->moveTo(x - hw, b);
        for (int k = 0; k <= 24; k++) { const double u = k / 24.0, e = std::exp(-std::pow((u - 0.5) * 4, 2)); d_.P->lineTo(x - hw + 2 * hw * u, b - h * e); }
        d_.P->lineTo(x + hw, b);
        if (fill) { d_.col(*fill, a); d_.P->fill(); }
        else if (stroke) { d_.col(*stroke, a); d_.P->lineWidth(0.6); if (dashed) d_.P->dash(1.2, 1.2); d_.P->stroke(); d_.P->dash(0, 0); }
    }
};

}  // namespace shd
