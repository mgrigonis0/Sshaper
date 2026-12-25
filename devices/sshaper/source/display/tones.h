// Sshaper display (09a): what a held sweep shows, shared by the wheels (circle.h) and the show-case (show.h).
//
//   The tones: at a sweep's press sshaper~ sends the sound's tones ("tones <f dB layer width flags> ...": f the place
//   round the sweep ring, 0 the note .. 1 SWEEP_TOP octaves over it; a noise band's width in octaves; flags 1 a
//   candidate (SOUND ADD's new rolls, BLEND's new sound), 2 wobbling, 4 drifting on the AMP line, 8 the fundamental).
//   The gesture: which wheel and arc, aimed / out, the band lo .. hi, the strength, and (MOVEMENT) the speed the press
//   set. From the two, each tone's level share while held, by the engine's own rules (brain.h sweep / msweep): ADD's
//   candidates in the band fade in (squared), PRUNE fades the band's tones out together, BLEND crosses them (squared);
//   MOVEMENT changes no level.
//   Speeds (agreed 12-08, mockups I and v24): along WOBBLE or AMP, where the press lands is the speed, free (the marks
//   are guides only): WOBBLE the turn TURN_HI .. TURN_LO s (synth.h scales it by SPEED), AMP SWELL_MAX .. SWELL_MIN
//   bars per rise and fall (2 bars .. 1/32), both on a log scale.
#pragma once
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace shd {

struct ToneDot {
    float f = 0, db = 0, w = 0;      // (f < 0: a tone no tool can aim at: FM's side tones, the tones of a sounding note)
    float o = 0;                     // (25a) where it sounds, octaves over the note (REVOICE and VIBRATO move it off f)
    int layer = 0, flags = 0;
    bool cand() const { return flags & 1; }
    bool wob() const { return flags & 2; }
    bool drift() const { return flags & 4; }
    bool fund() const { return flags & 8; }
    bool leaves() const { return flags & 32; }   // (25b: a held RE-BLEND takes it out)
    bool noise() const { return layer == 2; }
};

// the tones message: 5 numbers a tone
inline void readTones(std::vector<ToneDot>& v, const double* a, int n) {
    v.clear();
    for (int i = 0; i + 4 < n; i += 5) {
        ToneDot t;
        t.f = (float)a[i]; t.db = (float)a[i + 1]; t.layer = (int)a[i + 2]; t.w = (float)a[i + 3]; t.flags = (int)a[i + 4]; t.o = 7 * t.f;
        v.push_back(t);
    }
}
// 25a: the SPECTRUM's message: 6 numbers a tone, the last where it sounds (octaves over the note; controller.h soundNow)
inline void readShown(std::vector<ToneDot>& v, const double* a, int n) {
    v.clear();
    for (int i = 0; i + 5 < n; i += 6) {
        ToneDot t;
        t.f = (float)a[i]; t.db = (float)a[i + 1]; t.layer = (int)a[i + 2]; t.w = (float)a[i + 3]; t.flags = (int)a[i + 4]; t.o = (float)a[i + 5];
        v.push_back(t);
    }
}

constexpr double TOP_OCT = 7;   // = brain.h SWEEP_TOP: f 1 is this many octaves over the note

// speeds along WOBBLE (arc 0) and AMP (arc 1): u 0 the arc's start (slow) .. 1 its end (fast)
constexpr double WOB_SLOW = 0.4, WOB_FAST = 0.05;          // = model.h TURN_HI, TURN_LO (seconds per turn)
constexpr double AMP_SLOW = 2, AMP_FAST = 1.0 / 32;        // = model.h SWELL_MAX, SWELL_MIN (bars)
inline double speedAt(int arc, double u) {
    u = u < 0 ? 0 : (u > 1 ? 1 : u);
    return arc == 0 ? WOB_SLOW * std::pow(WOB_FAST / WOB_SLOW, u) : AMP_SLOW * std::pow(AMP_FAST / AMP_SLOW, u);
}
inline double speedU(int arc, double v) {
    return arc == 0 ? std::log(v / WOB_SLOW) / std::log(WOB_FAST / WOB_SLOW) : std::log(v / AMP_SLOW) / std::log(AMP_FAST / AMP_SLOW);
}
// the guide marks: AMP one a beat value (bars), WOBBLE one an octave of the turn (seconds); named: their short words
struct Mark { double v; const char* word; bool named; };
inline const std::vector<Mark>& marks(int arc) {
    static const std::vector<Mark> W = {{0.4, ".4 s", true}, {0.2, ".2 s", false}, {0.1, ".1 s", true}, {0.05, ".05 s", true}};
    static const std::vector<Mark> A = {{2, "2 bars", false}, {1, "1 bar", true}, {0.5, "1/2", false}, {0.25, "1/4", true},
                                        {0.125, "1/8", false}, {1.0 / 16, "1/16", true}, {1.0 / 32, "1/32", false}};
    return arc == 0 ? W : A;
}
// a speed in words: AMP the nearest beat value ("1/8", "~1/8" between marks), WOBBLE seconds
inline std::string speedWord(int arc, double v) {
    char b[24];
    if (arc == 0) { std::snprintf(b, sizeof b, v >= 0.1 ? "%.2f s" : "%.3f s", v); return b; }
    const Mark* best = nullptr;
    for (const Mark& m : marks(1)) if (!best || std::fabs(std::log(m.v / v)) < std::fabs(std::log(best->v / v))) best = &m;
    const bool on = std::fabs(std::log2(best->v / v)) < 0.06;
    return std::string(on ? "" : "~") + best->word;
}

struct Gesture {
    int kind = 0, arc = 0;           // 0 SOUND (ADD, BLEND, PRUNE), 1 MOVEMENT (WOBBLE, AMP, CALM)
    bool on = false, aimed = false, out = false;
    double lo = 0, hi = 0, str = 0, speed = 0;
    bool inBand(const ToneDot& t) const { return aimed && t.f >= lo - 1e-9 && t.f <= hi + 1e-9; }
    // a tone this pull changes
    bool picks(const ToneDot& t) const {
        if (!out || !inBand(t)) return false;
        if (kind == 0 && arc == 3) return t.cand() || t.leaves();   // (25b, RE-BLEND: sshaper~ says which)
        if (kind == 0) return arc == 0 ? t.cand() : arc == 2 ? !t.cand() && !t.fund() : !t.fund();
        if (kind >= 2) return !t.cand() && !t.fund();   // (12h: the SHAPE wheels: the band's tones)
        return !t.cand() && (arc < 2 || t.wob() || t.drift());   // (CALM, RE-BLEND: what moves)
    }
    // a tone's level share while held (1: as it is; a candidate: how far it has come in)
    double share(const ToneDot& t) const {
        if (kind == 1 || kind >= 2) return t.cand() ? 0 : 1;
        const bool in = out && inBand(t) && !t.fund();
        if (t.cand()) return in && arc != 2 ? str * str : 0;
        if (!in) return 1;
        if (arc == 3) return t.leaves() ? 1 - str * str : 1;
        if (arc == 2) return 1 - str;
        if (arc == 1) return 1 - str * str;
        return 1;
    }
    // how far, in the pull's own unit
    std::string amount() const {
        char b[24];
        if (kind == 1 && arc == 1) { std::snprintf(b, sizeof b, "%d dB", (int)std::lround(str * 24)); return b; }   // (brain.h DRIFT_TOP)
        std::snprintf(b, sizeof b, "%d %%", (int)std::lround(str * 100));
        if (kind >= 2) return std::string(b) + (kind == 2 ? (arc == 1 ? " vowel" : arc == 2 ? " deep" : "") : " away");   // (12h)
        return std::string(b) + (kind == 0 ? (arc == 0 ? " in" : arc == 1 ? " blend" : " out") : (arc == 0 ? " depth" : " calm"));
    }
    // the next step, in words (the show-case's right-hand line; user 12-08: off the wheel)
    std::string step(int n) const {
        if (!out) return aimed ? "aim, then move out to start" : "aim: move round the middle";
        char b[48]; std::snprintf(b, sizeof b, "%d tone%s", n, n == 1 ? "" : "s");
        return std::string(b) + " \xC2\xB7 " + amount() + (str < 0.05 ? " \xC2\xB7 swing to widen" : "");
    }
};

inline const char* gestureWord(int kind, int arc) {
    static const char* W[4][3] = {{"ADD", "BLEND", "PRUNE"}, {"VIBRATO", "AMP", "CALM"},   // (24a, user 12-23: PITCH MOD is VIBRATO)
                                  {"REVOICE", "VOWEL", "FM"}, {"RETURN", "FLATTEN", "LESS"}};   // (12h: the SHAPE page)
    return W[kind & 3][arc < 0 ? 0 : arc > 2 ? 2 : arc];
}

}  // namespace shd
