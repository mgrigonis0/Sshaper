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
//   11b (user 12-11): the arrow is gone (REDEAL_ARROW); while a sweep is held, coming back from out into the middle
//   ring deals the circle again (the middle flashes for 150 ms) and the press goes on, on the new candidates.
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
//   11a (user 12-10: "remove the old one for now, but keep the code somewhere. leave only the newest design in"): SOUND
//   is SWEEP only. The WHEEL | SWEEP switch and WHEEL (with its SPREAD knob) are off: SOUND_WHEEL below; their code
//   stays (and branch claude/sound-wheel-archive holds the last commit with them in the UI).
//
//   09a (agreed 12-08, mockups I, v24 a-c; user: "just go build what we have settled"): MOVEMENT is a sweep, like
//   SOUND's SWEEP: press on WOBBLE or AMP and where along the arc you press is the speed (free; the arc's small ticks are
//   guides only, named on the arc under the mouse); CALM has none. Both wheels' sweeps now happen in the wheel itself
//   (it turns into the sweep view until you let go; no new circle round the press), the dot starts in the middle at
//   the press (the mouse moves it from there), and swinging either way widens the band equally on both sides of where
//   it was aimed. The sweep view shows the tones as dots on the ring (fading with their level as the pull goes;
//   candidates as empty rings filling in; noise as a soft smear on an inner track) and depth rings with their values;
//   the words for the next step are in the show-case (show.h), not on the wheel. At rest the header says what a press
//   on the arc under the mouse would do ("-> amp 1/8").
//
// in:  deal <m0> <m1> <m2> (the deal's sizes, arcs 0..2), kmap <arc> <k0 .. k100>, info <text...> (the header at rest),
//      spread <octaves> (sound): the knob's Live parameter (08a: the movement circle has none), smode <0|1> (08b)
//      tones <f dB layer width flags ...> (09a, tones.h: at a sweep's press)
// out: Sink::pull(arc, along, strength), Sink::sweep(arc, from, to, strength) (08b), Sink::release(), Sink::redeal(),
//      Sink::param(name, value) (the knob; 08b: smode, the switch), Sink::msweep(arc, from, to, speed, strength) (09a),
//      Sink::gesture(g) (09a: the show-case)
#pragma once
#include "draw.h"
#include "tones.h"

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
    virtual void sweep(int, double, double, double, double /*along: the press's place on its arc, 11b*/) {}
    // 09a: a MOVEMENT sweep (the speed the press set: WOBBLE turn s, AMP bars); the held gesture for the show-case
    virtual void msweep(int, double, double, double, double) {}
    // 12h: a SHAPE wheel's sweep: wheel (0 add, 1 take away), arc, the band, the strength, the press's place on its arc
    virtual void ssweep(int, int, double, double, double, double) {}
    virtual void gesture(const Gesture&) {}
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
    static constexpr bool REDEAL_ARROW = false;   // (11b, user 12-11) the arrow is gone: a held dot back in the middle ring deals again

    int kind = 0;                 // 0 sound, 1 movement; 12h (the SHAPE page): 2 SHAPE (add), 3 TAKE AWAY
    int base = 0;                 // 12h: this wheel's BODY kind (0 left, 1 right)
    // 12h (user 12-13 13:22, mockup new_layout_v3): on the SHAPE page both wheels swap out, the left adding (REVOICE,
    // VOWEL, FM), the right taking away (RETURN, FLATTEN, LESS), arcs in the same places
    void setSet(int s) {
        const int k = base + (s == 1 ? 2 : 0);
        if (k == kind) return;
        kind = k; held = sweeping = false; hovArc = -1; backVersion++;
    }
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
    bool flash = false;           // just dealt again (11b: the held dot back in the middle ring; the wrapper's clock clears it after 150 ms)
    // 08b: SWEEP (sound only)
    static constexpr bool SOUND_WHEEL = false;   // (11a) SOUND's WHEEL mode and its switch; false: SWEEP only
    bool sweepMode = !SOUND_WHEEL;  // the switch (its Live parameter echoes back as setSweepMode)
    bool sweeping = false;        // a SWEEP press is held
    double bandLo = 0, bandHi = 0;   // the band, 0 low .. 1 high (what was sent)
    static constexpr double SWX = 53, SWY = 11, SWW = 46, SWH = 10;      // the switch (mockup v22)
    static constexpr double RS = R, SAFE_S = 0.15 * RS;                // 09a (user 12-08): the wheel itself is the sweep
                                                                       // circle; its middle
    // 08c (user 12-08: "I can't select a point from where to draw without already starting"): the aim ring. Inside it
    // the band's start follows the mouse round (a thin slice heard there, quietly); past it the start locks, further
    // out is stronger and swinging round widens; back inside: aiming again; let go inside: nothing is kept
    static constexpr double AIM = 0.4 * RS, AIM_STR = 0.35;             // HAND-PICKED: the ring (40 % of the radius); the
                                                                       // aim's slice at 0.35 (0.12 squared, about -18 dB)
    bool aiming() const { return sweeping && !out_ && aimed_; }
    static constexpr double LO_DEG = 135, HI_DEG = 405;                // low .. high round it (gesture D)
    static constexpr double BAND_MIN = 0.03;                           // HAND-PICKED: the band's least half-width
    void setSweepMode(bool on) { if (!SOUND_WHEEL) on = true; if (on != sweepMode) { sweepMode = on; backVersion++; } }
    // the SWEEP circle's centre (09a: the wheel's own)
    double scx() const { return CX; }
    double scy() const { return CY; }
    // 09a: the tones the sweep view draws (sent at the press), the speed the press set, the arc under the mouse
    std::vector<ToneDot> tones;
    void setTones(const double* a, int n) { readTones(tones, a, n); }
    double speed = 0;
    int hovArc = -1; double hovAlong = 0;
    bool sweepsHere() const { return kind == 1 || sweepMode; }
    Gesture gesture() const {
        Gesture g;
        g.kind = kind; g.arc = arc; g.on = sweeping; g.aimed = aimed_; g.out = out_;
        g.lo = bandLo; g.hi = bandHi; g.str = out_ ? strength : 0; g.speed = speed;
        return g;
    }
    // the header at rest: what a press on the arc under the mouse would do (sweeps only)
    std::string hint() const {
        if (held || hovArc < 0 || !sweepsHere()) return "";
        std::string s = std::string("\xE2\x86\x92 ") + LW(kind, hovArc);
        if (kind >= 2) return s + " " + shapeWord(hovArc, hovAlong);
        if (kind == 1 && hovArc < 2) s += " " + speedWord(hovArc, speedAt(hovArc, hovAlong));
        if (kind == 0 && hovArc == 1) s += " " + blendWord(hovAlong);
        return s;
    }

    CircleView(CircleSink* s, int k) : sink_(s) { kind = base = k; }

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
        if (SOUND_WHEEL && kind == 0 && x >= SWX && x <= SWX + SWW && y >= SWY - 2 && y <= SWY + SWH + 2) {   // the switch
            const bool on = x >= SWX + SWW / 2;
            if (on != sweepMode && sink_) sink_->param("smode", on ? 1 : 0);   // (it echoes back)
            return false;
        }
        if (x < WX || x > WX + S || y < WY || y > WY + SH) return false;
        if (REDEAL_ARROW && std::hypot(x - RDX, y - RDY) <= RDR) { flash = true; if (sink_) sink_->redeal(); return true; }
        if (kind == 0 && !sweepMode && knobV >= 0 && std::hypot(x - KX, y - KY) <= KR + 3) { knobGrab_ = 1; ky_ = y; k0_ = knobV; return true; }
        if (sweepsHere()) {   // SWEEP (09a: MOVEMENT too): the wheel turns into the slice's sweep view, the dot in its middle
            if (std::hypot(x - CX, y - CY) < SAFE) return false;
            track(x, y, false);
            held = sweeping = true; px_ = mx_ = x; py_ = my_ = y; out_ = aimed_ = false; cum_ = 0; strength = 0; safe = true;
            bandLo = bandHi = 0.5; hovArc = -1;
            speed = kind == 1 && arc < 2 ? speedAt(arc, along) : 0;   // (where along the arc: the speed, free)
            send(0);   // (the brain deals its candidates once, now)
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
        const bool was = sweeping;
        if (sweeping && !out_) send(0);   // (let go while aiming: nothing kept)
        held = false; sweeping = false;
        if (sink_) sink_->release();
        if (was && sink_) sink_->gesture(gesture());   // (off: the show-case goes)
        return true;
    }
    // 09a: the mouse over the wheel, not pressed: the arc under it lights and the header says what a press does
    bool mouseMove(double x, double y) {
        int a = -1; double al = 0;
        const double d = std::hypot(x - CX, y - CY);
        if (!held && sweepsHere() && x >= WX && x <= WX + S && y >= WY && y <= WY + SH && d >= SAFE && d <= R + 9 &&
            (!REDEAL_ARROW || std::hypot(x - RDX, y - RDY) > RDR)) {
            double ang = std::atan2(y - CY, x - CX) * 180 / kPi, bestD = 1e9;
            for (int k = 0; k < 3; k++) {
                double dd = ang - midOf(k);
                while (dd > 180) dd -= 360;
                while (dd < -180) dd += 360;
                if (std::fabs(dd) < bestD) { bestD = std::fabs(dd); a = k; al = std::min(1.0, std::max(0.0, (dd + HALF) / (2 * HALF))); }
            }
        }
        if (a == hovArc && (a < 0 || std::fabs(al - hovAlong) < 1e-3)) return false;
        hovArc = a; hovAlong = al;
        return true;
    }
    bool mouseLeave() { if (hovArc < 0) return false; hovArc = -1; return true; }

    void paintBack(Painter& p) { d_.P = &p; back(); d_.P = nullptr; }
    void paintTop(Painter& p) { d_.P = &p; top(); d_.P = nullptr; }
    void paint(Painter& p) { paintBack(p); paintTop(p); }

    static const char* word(int k, int a) { return gestureWord(k, a); }
    static const char* LW(int k, int a) {
        static const char* W[4][3] = {{"add", "blend", "prune"}, {"pitch mod", "amp", "calm"}, {"revoice", "vowel", "fm"}, {"return", "flatten", "less"}};
        return W[k & 3][a];
    }
    // the pull in words (the header and the tag by the puck): the arc, where / how many, how strong
    static const char* bandWord(double f) { return f < 0.2 ? "low" : f < 0.4 ? "low mids" : f < 0.6 ? "mids" : f < 0.8 ? "high mids" : "high"; }
    std::string readout() const {
        std::string s = LW(kind, arc);
        if (kind >= 2) {   // (12h)
            if (sweeping) { const std::string a = bandWord(bandLo), b = bandWord(bandHi); return s + " " + shapeWord(arc, along) + " " + (a == b ? a : a + " .. " + b) + MIDDOT + pct(strength); }
            return s + " " + shapeWord(arc, along) + MIDDOT + pct(strength);
        }
        if (sweeping) {
            const std::string a = bandWord(bandLo), b = bandWord(bandHi);
            return s + (kind == 1 && arc < 2 ? " " + speedWord(arc, speed) : "") + " " + (a == b ? a : a + " .. " + b) + MIDDOT + pct(strength);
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
            if (out_) {   // 11b (user 12-11): back in the middle ring while held: a new deal (it flashes; the arrow is gone)
                flash = true;
                if (sink_) sink_->redeal();   // (the hold is dropped; the send below starts it again on the new candidates)
            }
            out_ = false; strength = 0;
            if (d >= SAFE_S) { aimed_ = true; a0_ = ringDeg(ang); }
            if (aimed_) {
                const double f = (a0_ - LO_DEG) / (HI_DEG - LO_DEG);
                bandLo = std::max(0.0, f - BAND_MIN); bandHi = std::min(1.0, f + BAND_MIN);
                sent = kind == 0 ? AIM_STR : 0;   // (09a: MOVEMENT changes nothing until out)
            }
        } else {
            if (!out_) { const bool was = aimed_; out_ = aimed_ = true; if (!was) a0_ = ringDeg(ang); cum_ = 0; last_ = ang; }
            double dd = ang - last_;   // swing round: the band widens from the locked start (unwrapped: it can go round)
            while (dd > 180) dd -= 360;
            while (dd < -180) dd += 360;
            cum_ += dd; last_ = ang;
            cum_ = std::max(-(HI_DEG - LO_DEG), std::min(HI_DEG - LO_DEG, cum_));
            strength = std::min(1.0, (d - AIM) / (RS - AIM));
            // 09a (user 12-08): swinging either way widens the band equally on both sides of the aim (clamped at the ends)
            const double f = (a0_ - LO_DEG) / (HI_DEG - LO_DEG), hw = std::max(BAND_MIN, std::fabs(cum_) / (HI_DEG - LO_DEG));
            bandLo = std::max(0.0, f - hw); bandHi = std::min(1.0, f + hw);
            sent = strength;
        }
        send(sent);
        return true;
    }
    void send(double st) {
        if (!sink_) return;
        if (kind >= 2) sink_->ssweep(kind - 2, arc, bandLo, bandHi, st, along);   // (12h)
        else if (kind == 1) sink_->msweep(arc, bandLo, bandHi, speed, st); else sink_->sweep(arc, bandLo, bandHi, st, along);
        sink_->gesture(gesture());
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
        if (kind == 2) {   // 12h (mockup shape_page_v2): REVOICE bars with a dot where each was; VOWEL two peaks; FM (15b) a carrier with its sidebands
            if (a == 0) { const double B[4][3] = {{-6, 8, 4}, {-2, 4, 8}, {2, 7, 3}, {6, 3, 7}}; for (auto& b : B) { bar(x + b[0], y + 4.5, b[2], c); d_.disc(x + b[0], y + 4.5 - b[1], 0.75, c); } return; }
            if (a == 2) { const double B[7] = {1.5, 3, 5, 9, 5, 3, 1.5}; for (int i = 0; i < 7; i++) bar(x - 9 + i * 3, y + 4.5, B[i], c); return; }
            d_.col(c); d_.P->lineWidth(1); d_.P->newPath();
            for (int i = 0; i <= 40; i++) { const double t = i / 40.0, px = x - 9 + 18 * t, py = y + 4 - 8 * (std::exp(-std::pow((t - 0.25) / 0.09, 2)) + 0.7 * std::exp(-std::pow((t - 0.68) / 0.08, 2))); if (i == 0) d_.P->moveTo(px, py); else d_.P->lineTo(px, py); }
            d_.P->stroke(); return;
        }
        if (kind == 3) {   // RETURN bars and an arrow down; FLATTEN low humps; LESS (15b) the carrier, its sidebands small
            if (a == 0) { const double B[4] = {8, 4, 7, 3}; for (int i = 0; i < 4; i++) bar(x - 7 + i * 4, y + 4.5, B[i], c); d_.line(x + 7, y - 4, x + 7, y + 1, c, 1); d_.line(x + 5, y - 1, x + 7, y + 1, c, 1); d_.line(x + 9, y - 1, x + 7, y + 1, c, 1); return; }
            if (a == 2) { const double B[7] = {0, 0, 1.5, 9, 1.5, 0, 0}; for (int i = 0; i < 7; i++) { if (B[i] > 0) bar(x - 9 + i * 3, y + 4.5, B[i], c); else d_.disc(x - 9 + i * 3, y + 4, 0.6, c); } return; }
            d_.col(c); d_.P->lineWidth(1); d_.P->newPath();
            for (int i = 0; i <= 40; i++) { const double t = i / 40.0, px = x - 9 + 18 * t, py = y + 4 - 3.5 * (std::exp(-std::pow((t - 0.25) / 0.12, 2)) + 0.8 * std::exp(-std::pow((t - 0.68) / 0.11, 2))); if (i == 0) d_.P->moveTo(px, py); else d_.P->lineTo(px, py); }
            d_.P->stroke(); return;
        }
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
        d_.title(PX, PY, kind == 0 ? "SOUND" : kind == 1 ? "MOVEMENT" : kind == 2 ? "SHAPE" : "TAKE AWAY");
        if (SOUND_WHEEL && kind == 0) {   // 08b: WHEEL | SWEEP (mockup v22)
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
            if (guided(a)) speedMarks(a, false);
        }
    }
    // 09a (mockup v24/b): the speed guides along WOBBLE and AMP: one small tick a mark (inside the arc), named only on
    // the arc under the mouse
    bool guided(int a) const { return kind >= 2 || (kind == 1 && a < 2) || (kind == 0 && a == 1); }   // (12g, mockup blend_hover_v2: BLEND too, its complexity; 12h: every SHAPE arc)
    static const std::vector<Mark>& blendMarks() { static const std::vector<Mark> B = {{0, "simple", false}, {0.25, "", false}, {0.5, "medium", false}, {0.75, "", false}, {1, "rich", false}}; return B; }
    static std::string blendWord(double u) { return u < 1.0 / 3 ? "simple" : u < 2.0 / 3 ? "medium" : "rich"; }
    // 12h (user 14:08 "ok"): what along means on the SHAPE wheels: REVOICE its semitones, VOWEL its peaks, FM its
    // modulator h1 .. h32 (15b); RETURN, FLATTEN, LESS few / some / many
public:
    std::string shapeWord(int a, double u) const {
        if (kind == 3) return u < 1.0 / 3 ? "few" : u < 2.0 / 3 ? "some" : "many";
        if (a == 0) return std::to_string(1 + (int)std::lround(std::max(0.0, std::min(1.0, u)) * 11)) + " st";   // (shape.h revoiceSt)
        if (a == 1) return std::to_string(2 + (int)std::lround(std::max(0.0, std::min(1.0, u)) * 8)) + " peaks";   // (shape.h vowelPeaks)
        return "h" + std::to_string(1 + (int)std::lround(std::max(0.0, std::min(1.0, u)) * 31)) + " mod";   // (shape.h fmMod)
    }
private:
    static const std::vector<Mark>& stMarks() { static std::vector<Mark> V; if (V.empty()) for (int i = 0; i <= 11; i++) V.push_back({i / 11.0, "", false}); return V; }
    static const std::vector<Mark>& peakMarks() { static std::vector<Mark> V; if (V.empty()) for (int i = 0; i <= 8; i++) V.push_back({i / 8.0, "", false}); return V; }
    double markDeg(int a, double v) const { return midOf(a) - HALF + 2 * HALF * (kind != 1 ? v : speedU(a, v)); }
    void speedMarks(int a, bool lit) {
        for (const Mark& m : (kind == 2 && a == 0 ? stMarks() : kind == 2 && a == 1 ? peakMarks() : kind != 1 ? blendMarks() : marks(a))) {
            const double g = markDeg(a, m.v);
            double ax, ay, bx, by; pt(R - 3.4, g, ax, ay); pt(R - 6.4, g, bx, by);
            d_.line(ax, ay, bx, by, lit ? C::text : C::dim, 0.8);
            if (lit && m.named) { double tx, ty; pt(R - 10, g, tx, ty); d_.text(m.word, tx, ty + 1.3, MARK_SIZE, C::label, SANS, 1); }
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
        static const char* W[4][3][2] = {{{"low", "high"}, {"simple", "rich"}, {"low", "high"}},   // (12g: BLEND's along is its complexity)
                                         {{"slow", "fast"}, {"slow", "fast"}, {"less", "still"}},   // (09a)
                                         {{"near", "octave"}, {"broad", "comb"}, {"h1", "h32"}},   // (12h; 15b: FM's modulator)
                                         {{"few", "many"}, {"few", "many"}, {"few", "many"}}};
        return W[kind][a][end];
    }
    void endWordAt(int a, int end, double& x, double& y) const { pt(R - 12, midOf(a) + (end ? HALF - 9 : -HALF + 9), x, y); }   // (08a: R - 12)
    static constexpr double END_SIZE = 4.4, WORD_SIZE = 4.8;   // agreed (12-07, mockup v15): 0.8x
    static constexpr double MARK_SIZE = 3.6;                   // agreed (mockup v24/b): the named speed marks
    // the tag by the puck (08a): its box (x, y, w, h)
    void tagBox(double& x, double& y, double& w, double& h) const {
        double px, py; pt(SAFE + (R - SAFE) * strength, midOf(arc) - HALF + 2 * HALF * along, px, py);
        w = readout().size() * 4.2 + 8; h = 11;
        const bool left = px > CX;   // (toward the middle, so it stays in the well)
        x = left ? px - w - 8 : px + 8; y = py - 16;
        x = std::max(WX + 2, std::min(WX + S - 2 - w, x)); y = std::max(WY + 2, std::min(WY + SH - 2 - h, y));
    }
private:
    // the sweep view (08b; 09a, mockups I and v24 a-c): the wheel turned into the held arc's sweep: the spectrum round
    // it (low at the lower left, mids at the top, high at the lower right), depth rings with their values, the tones as
    // dots fading with their level (candidates empty rings filling in, noise a smear on an inner track), the band equal
    // on both sides of the aim, the middle ring, the arc's word (and the speed), the dot (from the middle at the press)
    static constexpr double DOT_R = 1.15, NOISE_IN = 9;   // HAND-PICKED (mockup v24/b): a tone's dot; the noise track, px in
    void sweepTop() {
        d_.box(WX, WY, S, SH, 1, C::well);
        const double cx = scx(), cy = scy(), r = RS;
        const Gesture g = gesture();
        auto arcPath = [&](double rr, double b0, double b1) {
            d_.P->newPath();
            for (int i = 0; i <= 48; i++) { const double a = (b0 + (b1 - b0) * i / 48) * kPi / 180; const double x = cx + rr * std::cos(a), y = cy + rr * std::sin(a); if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y); }
        };
        auto deg = [&](double f) { return LO_DEG + (HI_DEG - LO_DEG) * f; };
        d_.disc(cx, cy, r + 6, C::accent, 0.035);
        for (int j = 1; j <= 4; j++) {   // the depth rings, their values under the middle (in the ring's gap)
            const double rr = AIM + (r - AIM) * j / 4;
            d_.P->dash(1, 1.6); d_.col(C::divider); d_.P->lineWidth(0.5); arcPath(rr, LO_DEG, HI_DEG); d_.P->stroke(); d_.P->dash(0, 0);
            Gesture q = g; q.str = j / 4.0;
            std::string v = q.amount();
            if (j < 4) v = v.substr(0, v.find(' '));
            d_.text(v, cx, cy + rr + 3.2, MARK_SIZE, C::dim, SANS, 1);
        }
        d_.col(C::track); d_.P->lineWidth(2.4); arcPath(r, LO_DEG, HI_DEG); d_.P->stroke();
        const char* LWD[3] = {"low", "mids", "high"};
        const double LA[3] = {LO_DEG, 270, HI_DEG}, LDX[3] = {-4, 0, 4}, LDY[3] = {3.5, 0, 3.5};
        for (int i = 0; i < 3; i++) d_.text(LWD[i], cx + (r + 6.5) * std::cos(LA[i] * kPi / 180) + LDX[i], cy + (r + 6.5) * std::sin(LA[i] * kPi / 180) + LDY[i], END_SIZE, C::dim, SANS, 1);
        if (aimed_) {   // the band: a wedge out to the strength, the ring's stretch lit
            const double b0 = deg(bandLo), b1 = deg(bandHi), rd = out_ ? AIM + (r - AIM) * strength : AIM;
            d_.col(C::accent, out_ ? 0.24 : 0.12); arcPath(rd, b0, b1); d_.P->lineTo(cx, cy); d_.P->closePath(); d_.P->fill();
            d_.col(C::accent, out_ ? 1 : 0.5); d_.P->lineWidth(3.2); arcPath(r, b0, b1); d_.P->stroke();
        }
        for (const ToneDot& t : tones) {   // the tones (09a: their dots fade with their level as the pull goes)
            if (t.f > 1.0001f) continue;
            if (t.cand() && (kind != 0 || arc == 2 || !g.inBand(t))) continue;   // (candidates: only the band's)
            const double a = deg(t.f), lv = std::max(0.0, std::min(1.0, g.share(t)));
            const bool pick = g.picks(t);
            const Col& c = pick ? (t.cand() || kind == 1 ? C::accent : C::text) : C::label;
            if (t.noise()) {   // a soft smear on an inner track, as wide as its band
                const double hw = std::max(1.5, (HI_DEG - LO_DEG) * t.w / TOP_OCT / 2);
                if (t.cand()) { d_.P->dash(0.8, 0.8); d_.col(C::accent, 0.35); d_.P->lineWidth(0.4); arcPath(r - NOISE_IN, a - hw, a + hw); d_.P->stroke(); d_.P->dash(0, 0); }
                if (lv > 0.004) { d_.col(c, lv * 0.55); d_.P->lineWidth(2.2); arcPath(r - NOISE_IN, a - hw, a + hw); d_.P->stroke(); }
                continue;
            }
            double x, y; pt(r - 5, a, x, y);
            if (t.cand()) d_.ring(x, y, DOT_R, C::accent, 0.4, 0.35);   // (a candidate: an empty ring that fills in)
            if (lv > 0.004) d_.disc(x, y, DOT_R, c, lv);
        }
        if (aimed_) {   // where it was aimed: a tick across the ring
            double ax, ay, bx, by; pt(r + 3, a0_, ax, ay); pt(r - 3, a0_, bx, by);
            d_.line(ax, ay, bx, by, C::text, 1);
        }
        if (!out_) d_.disc(cx, cy, AIM, C::accent, aimed_ ? 0.08 : 0.16);   // the middle ring (lit until out)
        if (flash) d_.disc(cx, cy, AIM, C::accent, 0.3);                     // (11b: just dealt again)
        d_.P->dash(2, 2); d_.ring(cx, cy, AIM, out_ ? C::dim : C::accent, aimed_ ? 0.7 : 1.4); d_.P->dash(0, 0);
        d_.text(word(kind, arc), cx, cy - 1, WORD_SIZE + 0.6, out_ ? C::dim : C::text, BOLDF, 1, 1, 0.64);
        if (kind == 0 && arc == 1) d_.text(blendWord(along), cx, cy + 6, END_SIZE, out_ ? C::dim : C::accent, SANS, 1);
        if (kind >= 2) d_.text(shapeWord(arc, along), cx, cy + 6, END_SIZE, out_ ? C::dim : C::accent, SANS, 1);
        if (kind == 1 && arc < 2) d_.text(speedWord(arc, speed), cx, cy + 6, END_SIZE, out_ ? C::dim : C::accent, SANS, 1);
        const double mx = std::max(WX + 4, std::min(WX + S - 4, cx + (mx_ - px_))), my = std::max(WY + 4, std::min(WY + SH - 4, cy + (my_ - py_)));
        d_.disc(mx, my, 4, C::well); d_.ring(mx, my, 4, C::text, 1.3); d_.disc(mx, my, 1.8, C::accent);
    }
    // 09a: the arc under the mouse at rest (sweeps): its slice lights softly, its arc in accent; MOVEMENT's speed marks
    // named, and a ghost tick where a press would set the speed
    void hoverTop() {
        if (hovArc < 0 || held) return;
        const double m = midOf(hovArc);
        d_.col(C::accent, 0.08); d_.P->newPath(); d_.P->moveTo(CX, CY);
        for (int i = 0; i <= 30; i++) { double x, y; pt(R, m - 60 + 120.0 * i / 30, x, y); d_.P->lineTo(x, y); }
        d_.P->closePath(); d_.P->fill();
        band(m - HALF, m + HALF, 1, C::accent);
        if (guided(hovArc)) {
            speedMarks(hovArc, true);
            const double g = m - HALF + 2 * HALF * hovAlong;
            double ax, ay, bx, by; pt(R + 4, g, ax, ay); pt(R * 0.42, g, bx, by);
            d_.P->dash(1.5, 1.2); d_.line(ax, ay, bx, by, C::text, 1.1); d_.P->dash(0, 0);
        }
    }
    void top() {
        if (REDEAL_ARROW) redealArrow();
        if (sweeping) {   // (09a: the header reads how far; the rest is in the show-case)
            const Gesture g = gesture();
            std::string h = out_ ? g.amount() : info;
            if (SOUND_WHEEL && kind == 0 && out_) h = h.substr(0, h.find(" %") + 2);   // (SOUND's switch leaves room for the number)
            sweepTop(); d_.text(h, PX + PW - 8, PY + 15, 7.5, out_ ? C::accent : C::text, MONOF, 2); return;
        }
        hoverTop();
        if (const double al = sliceAlpha()) {
            const double a0 = midOf(arc) - 60, a1 = midOf(arc) + 60;
            d_.col(C::accent, al); d_.P->newPath();
            for (int i = 0; i <= 30; i++) { double x, y; pt(R, a0 + (a1 - a0) * i / 30, x, y); if (i == 0) d_.P->moveTo(x, y); else d_.P->lineTo(x, y); }
            for (int i = 30; i >= 0; i--) { double x, y; pt(SAFE, a0 + (a1 - a0) * i / 30, x, y); d_.P->lineTo(x, y); }
            d_.P->closePath(); d_.P->fill();
        }
        for (int a = 0; a < 3; a++) for (int e = 0; e < 2; e++) {
            if (kind == 1 && a < 2 && a == hovArc) continue;   // (09a: its marks are named instead)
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
        const std::string hn = hint();   // (09a: at rest, what a press on the arc under the mouse does)
        if (!hn.empty()) d_.text(hn, PX + PW - 8, PY + 15, 7.5, C::accent, MONOF, 2);
        else d_.text(kind != 1 ? info : header(), PX + PW - 8, PY + 15, 7.5, C::text, MONOF, 2);   // (08b: SOUND's switch is there;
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
