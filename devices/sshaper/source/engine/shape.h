// Sshaper: the SHAPE lines (12h, user 12-13 11:21 .. 14:08; labs KezwESYx745zivKPj8qq4w, Pocc1PU5Kx5aAqrpmBZNH2;
// mockups shape_page_v2, new_layout_v3). Three memory lines on the SHAPE page, each with Drag / Road / Seq like the
// BODY lanes:
//   REVOICE  some harmonics (never the fundamental) moved by semitones; with a SCALE set, each lands on a note of the
//            KEY / SCALE (default off: no quantising, user 13:53)
//   VOWEL    2 to 10 peaks in fixed Hz over every tone (broad .. metallic comb)
//   SIEVE    which harmonics may sound (holes, a depth); the fundamental always stays
// A point on each line is one table of SH_N numbers: REVOICE semitones and SIEVE dB per harmonic n (index n - 1),
// VOWEL dB per frequency bin (VOW_LO Hz up, VOW_PER_OCT a octave). Between two points every number glides.
//
// The SHAPE page's wheels (agreed 13:20 .. 13:53, along / aim / pull; aim is the band of the spectrum the puck points
// at, as the SWEEP gestures):
//   add (left)          REVOICE how far (1 .. 12 st) / which tones / how many tones
//                       VOWEL peaks (2 .. 10) / where the main peak sits / how strong
//                       SIEVE how many harmonics stay (sparse .. dense) / where / how deep the holes
//   take away (right)   RETURN, FLATTEN, FILL: how much (few .. many) / where / how strong; each picks at random
//                       (user 13:20: "variation by taking something away not the same way that it was added")
// Every gesture's picks are dealt once at the press (as the sound circle's), so moving the puck only slides along them.
// Main thread: the deals and the commits (brain.h). Audio thread: shapeAt and the lookups (synth.h).
#pragma once
#include "model.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace sh {

constexpr int SH_N = 128;                    // harmonics 1 .. 128 (SWEEP_TOP octaves); VOWEL: 128 bins
constexpr int NSHAPE = 3;                    // REVOICE, VOWEL, SIEVE
enum ShapeLine_ { REVOICE = 0, VOWEL = 1, SIEVE = 2 };
constexpr double VOW_LO = 50;                // the VOWEL table's first bin, Hz
constexpr double VOW_PER_OCT = 16;           // its bins per octave (128 bins: 50 Hz .. 12.8 kHz)
constexpr double VOW_PEAK_LO = 200, VOW_PEAK_HI = 5000;   // HAND-PICKED (lab): where vowel peaks sit, Hz
constexpr double VOW_DB = 30;                // HAND-PICKED (lab: floor 0.02 .. 0.14): a full-strength vowel's valleys
constexpr double VOW_MAKEUP_DB = 30;         // 13d: VOWEL's make-up gain at most (its valleys' depth: a full cut comes back)
constexpr double SIEVE_DB = 48;              // HAND-PICKED: a full-depth hole (as good as gone)
constexpr int REV_ST_MAX = 12;               // agreed (13:53, "near .. octave"): REVOICE's along, 1 .. 12 semitones
constexpr int REV_PICK_MAX = 8;              // HAND-PICKED (lab: 1 .. 8 tones): a full REVOICE pull moves this many
constexpr double REV_LIMIT = 24;             // HAND-PICKED: a harmonic is never moved further than 2 octaves
constexpr double SIEVE_KEEP_LO = 0.15;       // HAND-PICKED: SIEVE's along at "sparse": 15 % of the band's harmonics stay
constexpr double TAKE_LO = 0.15;             // HAND-PICKED: RETURN / FLATTEN / FILL at "few": 15 % of what is there
constexpr int FLAT_BUMPS_MAX = 6;            // HAND-PICKED: FLATTEN at "many" softens this many places
constexpr double FLAT_W = 0.5;               // HAND-PICKED: each FLATTEN place is half an octave wide

struct ShapeTable { float v[SH_N] = {}; };
struct ShapeLines { std::vector<ShapeTable> line[NSHAPE]; };   // what the audio thread plays; immutable once sent
struct ShapePreview { int line = -1; ShapeTable t; };           // a held SHAPE pull: what that line plays meanwhile

// a line at position p (0 .. n-1): the two points around it, glided
inline void shapeAt(const std::vector<ShapeTable>& L, float p, ShapeTable& out) {
    if (L.empty()) { out = ShapeTable(); return; }
    const int n = (int)L.size();
    p = std::max(0.f, std::min(p, (float)(n - 1)));
    const int a = std::min(n - 1, (int)p), b = std::min(n - 1, a + 1);
    const float t = p - a;
    for (int i = 0; i < SH_N; i++) out.v[i] = L[a].v[i] + (L[b].v[i] - L[a].v[i]) * t;
}
inline bool zeroTable(const ShapeTable& t) { for (float x : t.v) if (std::fabs(x) > 1e-6f) return false; return true; }

// VOWEL at a frequency (dB)
inline float vowelDb(const ShapeTable& t, double hz) {
    const double x = std::log2(std::max(1.0, hz) / VOW_LO) * VOW_PER_OCT;
    if (x <= 0) return t.v[0];
    if (x >= SH_N - 1) return t.v[SH_N - 1];
    const int i = (int)x; const float f = (float)(x - i);
    return t.v[i] + (t.v[i + 1] - t.v[i]) * f;
}
inline double vowelHz(int i) { return VOW_LO * std::exp2(i / VOW_PER_OCT); }

// KEY / SCALE (agreed 13:53): SCALE 0 = off (the default: no quantising)
constexpr int NSCALES = 8;
inline const char* scaleName(int s) {
    static const char* N[NSCALES] = {"off", "maj", "min", "dor", "mixo", "pent+", "pent-", "chrom"};   // (user 12-13 15:35: short, to fit the box)
    return N[std::max(0, std::min(NSCALES - 1, s))];
}
inline bool inScale(int pc, int scale) {   // pc: the pitch class over the key
    static const unsigned M[NSCALES] = {0xFFF, 0xAB5, 0x5AD, 0x6AD, 0x6B5, 0x295, 0x4A9, 0xFFF};   // bit k: k semitones over the key
    return (M[std::max(0, std::min(NSCALES - 1, scale))] >> (((pc % 12) + 12) % 12)) & 1u;
}
// a moved tone's place snapped to the nearest note of the scale (midi numbers, fractional): the move in semitones
inline float snapMove(double midiFrom, float st, int key, int scale) {
    if (scale <= 0 || std::fabs(st) < 1e-4f) return st;
    const double m = midiFrom + st;
    double best = std::round(m), bd = 1e9;
    for (int p = (int)std::floor(m) - 7; p <= (int)std::ceil(m) + 7; p++) {
        if (!inScale(p - key, scale)) continue;
        const double d = std::fabs(p - m);
        if (d < bd) { bd = d; best = p; }
    }
    return (float)(best - midiFrom);
}

// ------------------------------------------------------------------------------------------------ the gestures
// a band (0 .. 1, as the SWEEP's: SWEEP_TOP octaves over the note) as harmonics: n with log2(n) inside
inline bool inBand(int n, double f0, double f1, double top) {
    const double o = std::log2((double)n), lo = std::min(f0, f1) * top, hi = std::max(f0, f1) * top;
    return o >= lo - 1e-9 && o <= hi + 1e-9;
}
// a band as Hz for VOWEL (fixed Hz: the band's 0 .. 1 over VOW_PEAK_LO .. VOW_PEAK_HI)
inline double bandHz(double f) { return VOW_PEAK_LO * std::pow(VOW_PEAK_HI / VOW_PEAK_LO, std::max(0.0, std::min(1.0, f))); }

// what a press deals (once; the puck then only picks among it)
struct ShapeDeal {
    std::vector<int> order;        // harmonics 2 .. SH_N in a random order (REVOICE, SIEVE, RETURN, FILL)
    std::vector<int8_t> sign;      // REVOICE: each harmonic's direction (index n - 1)
    std::vector<double> peakHz;    // VOWEL: 9 more peaks' places (Hz), the main one goes where the puck aims
    std::vector<double> peakW, peakA;   // their widths (octaves) and heights (0 .. 1)
    std::vector<double> bumps;     // FLATTEN: places (0 .. 1 over the band)
    void deal(Rng& r) {
        order.clear();
        for (int n = 2; n <= SH_N; n++) order.push_back(n);
        for (int i = (int)order.size() - 1; i > 0; i--) std::swap(order[i], order[r.irange(0, i)]);
        sign.assign(SH_N, 1);
        for (auto& s : sign) s = r.uni() < 0.5 ? -1 : 1;
        peakHz.clear(); peakW.clear(); peakA.clear();
        for (int i = 0; i < 10; i++) { peakHz.push_back(r.logRange(VOW_PEAK_LO, VOW_PEAK_HI)); peakW.push_back(r.range(0.1, 0.45)); peakA.push_back(r.range(0.4, 1.0)); }
        bumps.clear();
        for (int i = 0; i < FLAT_BUMPS_MAX; i++) bumps.push_back(r.uni());
    }
};

// along 0 .. 1 in the words the header shows (agreed 14:08)
inline int revoiceSt(double along) { return 1 + (int)std::lround(std::max(0.0, std::min(1.0, along)) * (REV_ST_MAX - 1)); }
inline int vowelPeaks(double along) { return 2 + (int)std::lround(std::max(0.0, std::min(1.0, along)) * 8); }
inline double takeShare(double along) { return TAKE_LO + (1 - TAKE_LO) * std::max(0.0, std::min(1.0, along)); }

// the target a pull makes from the base (the line at the cursor). wheel 0 = add, 1 = take away; arc = line;
// f0 .. f1 the aim's band; s the pull's strength (0 .. 1); present: the harmonics the sound at the TIMBRE cursor has
// (REVOICE and SIEVE pick among those; null: any). Returns how many things it changed (0: nothing to do)
inline int shapeTarget(int wheel, int arc, double along, double f0, double f1, double s, const ShapeDeal& d,
                       const ShapeTable& base, ShapeTable& out, const bool* present = nullptr) {
    out = base;
    s = std::max(0.0, std::min(1.0, s));
    const double top = 7;   // (SWEEP_TOP, brain.h)
    int changed = 0;
    if (wheel == 0 && arc == REVOICE) {   // pull: how many tones (up to REV_PICK_MAX of the band's)
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top) && (!present || present[n - 1])) c.push_back(n);
        const int k = s < 0.02 ? 0 : std::max(1, (int)std::lround(s * std::min((int)c.size(), REV_PICK_MAX)));
        const int st = revoiceSt(along);
        for (int j = 0; j < k && j < (int)c.size(); j++) {
            const int n = c[j];
            out.v[n - 1] = (float)std::max(-REV_LIMIT, std::min(REV_LIMIT, (double)base.v[n - 1] + d.sign[n - 1] * st));
            changed++;
        }
    } else if (wheel == 0 && arc == VOWEL) {   // pull: how strong (the curve goes toward the new vowel)
        const int np = vowelPeaks(along);
        const double mainHz = bandHz((f0 + f1) / 2);
        for (int i = 0; i < SH_N; i++) {
            const double hz = vowelHz(i);
            double g = 0;
            for (int k = 0; k < np; k++) {
                const double ph = k == 0 ? mainHz : d.peakHz[k - 1], w = d.peakW[k] * (np > 5 ? 0.5 : 1), a = k == 0 ? 1.0 : d.peakA[k];
                const double x = std::log2(hz / ph) / w;
                g += a * std::exp(-x * x);
            }
            const float target = (float)(VOW_DB * (std::min(1.0, g) - 1));
            out.v[i] = base.v[i] + (float)s * (target - base.v[i]);
        }
        changed = s >= 0.02 ? np : 0;
    } else if (wheel == 0 && arc == SIEVE) {   // along: how many stay; pull: how deep the holes go
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top) && (!present || present[n - 1])) c.push_back(n);
        const double keep = SIEVE_KEEP_LO + (1 - SIEVE_KEEP_LO) * std::max(0.0, std::min(1.0, along));
        const int holes = (int)std::lround((1 - keep) * c.size());
        for (int j = 0; j < holes; j++) {
            const int n = c[j];
            out.v[n - 1] = base.v[n - 1] + (float)s * ((float)-SIEVE_DB - base.v[n - 1]);
            changed++;
        }
        if (s < 0.02) changed = 0;
    } else if (wheel == 1 && (arc == REVOICE || arc == SIEVE)) {   // RETURN / FILL: a random share of what is there goes home
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top) && std::fabs(base.v[n - 1]) > (arc == SIEVE ? 1.0 : 0.01)) c.push_back(n);
        const int k = c.empty() ? 0 : std::max(1, (int)std::lround(takeShare(along) * c.size()));
        for (int j = 0; j < k && j < (int)c.size(); j++) { out.v[c[j] - 1] = base.v[c[j] - 1] * (float)(1 - s); changed++; }
        if (s < 0.02) changed = 0;
    } else if (wheel == 1 && arc == VOWEL) {   // FLATTEN: some places in the band soften toward flat
        const int nb = std::max(1, (int)std::lround(takeShare(along) * FLAT_BUMPS_MAX));
        const double h0 = std::log2(bandHz(std::min(f0, f1))), h1 = std::log2(bandHz(std::max(f0, f1)));
        for (int i = 0; i < SH_N; i++) {
            const double o = std::log2(vowelHz(i));
            double m = 0;
            for (int k = 0; k < nb; k++) { const double x = (o - (h0 + (h1 - h0) * d.bumps[k])) / FLAT_W; m = std::max(m, std::exp(-x * x)); }
            out.v[i] = base.v[i] * (float)(1 - s * m);
        }
        bool any = false;
        for (float x : base.v) if (x < -0.5f) { any = true; break; }
        changed = any && s >= 0.02 ? nb : 0;
    }
    return changed;
}

// RANDOM COMMIT (user 13:45 .. 13:47: "fully random"): a random gesture for a SHAPE line
struct RandomGesture { int wheel, arc; double along, f0, f1, s; };
inline RandomGesture randomShape(Rng& r, int line) {
    RandomGesture g;
    g.wheel = r.uni() < 0.5 ? 0 : 1; g.arc = line; g.along = r.uni();
    const double a = r.uni(), b = r.uni();
    g.f0 = std::min(a, b); g.f1 = std::max(a, b); g.s = r.range(0.1, 1.0);
    return g;
}

}  // namespace sh
