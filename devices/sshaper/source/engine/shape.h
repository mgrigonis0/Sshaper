// Sshaper: the SHAPE lines (12h, user 12-13 11:21 .. 14:08; labs KezwESYx745zivKPj8qq4w, Pocc1PU5Kx5aAqrpmBZNH2;
// mockups shape_page_v2, new_layout_v3). Three memory lines on the SHAPE page, each with Drag / Road / Seq like the
// BODY lanes:
//   REVOICE  some harmonics (never the fundamental) moved by semitones; with a SCALE set, each lands on a note of the
//            KEY / SCALE (default off: no quantising, user 13:53)
//   VOWEL    2 to 10 peaks in fixed Hz over every tone (broad .. metallic comb)
//   FM       (15b, replaces SIEVE; user 12-15 "FM replaces sieve") cross-FM inside the note: some harmonics (carriers)
//            frequency-modulated by another harmonic of the same note (the modulator, h1 .. h32), every sideband true
//            (the carrier's own sine, its phase pushed by the modulator's: synth.h), at most FM_SLOTS modulators a
//            carrier (user 08:19 "go with 2"); the fundamental is never a carrier
// A point on each line is one table of SH_N numbers: REVOICE semitones per harmonic n (index n - 1), VOWEL dB per
// frequency bin (VOW_LO Hz up, VOW_PER_OCT a octave); FM's point is its fm / fd pairs per carrier n. Between two points
// every number glides (FM: each pair's depth, a pair on one side only from or to 0).
//
// The SHAPE page's wheels (agreed 13:20 .. 13:53, along / aim / pull; aim is the band of the spectrum the puck points
// at, as the SWEEP gestures):
//   add (left)          REVOICE how far (1 .. 12 st) / which tones / how many tones
//                       VOWEL peaks (2 .. 10) / where the main peak sits / how strong
//                       FM the modulator (h1 .. h32) / which harmonics / depth and how many (1 .. 8 carriers)
//   re-blend (25b)      as much as before, rolled anew: along = how much of what is there changes; the pull = how far from the
//                       old values to the new ones (shapeTarget, wheel 2)
//   take away (right)   RETURN, FLATTEN, LESS (FM: how much of the depth goes, a full pull takes FM off): how much (few .. many) / where / how strong; each picks at random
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
constexpr int NSHAPE = 3;                    // REVOICE, VOWEL, FM
enum ShapeLine_ { REVOICE = 0, VOWEL = 1, FM = 2 };
constexpr double VOW_LO = 50;                // the VOWEL table's first bin, Hz
constexpr double VOW_PER_OCT = 16;           // its bins per octave (128 bins: 50 Hz .. 12.8 kHz)
constexpr double VOW_PEAK_LO = 200, VOW_PEAK_HI = 5000;   // HAND-PICKED (lab): where vowel peaks sit, Hz
constexpr double VOW_DB = 30;                // HAND-PICKED (lab: floor 0.02 .. 0.14): a full-strength vowel's valleys
constexpr double VOW_MAKEUP_DB = 30;         // 13d: VOWEL's make-up gain at most (its valleys' depth: a full cut comes back)
constexpr int FM_SLOTS = 2;                  // agreed (user 12-15 08:19 "go with 2"): modulators a carrier holds at most
constexpr int FM_GLIDE = 2 * FM_SLOTS;       // between two points a carrier may hold both sides' pairs
constexpr int FM_MOD_MAX = 32;               // agreed (user 12-15 05:50: "32 is good"): the modulator h1 .. h32
constexpr double FM_DEPTH_MAX = 12;          // agreed (user 12-15 05:41): a full pull's depth (the index), and stacking's top
constexpr int FM_CARRIERS = 8;               // agreed: a full pull puts FM on up to 8 carriers
constexpr double FM_DEPTH_MIN = 0.05;        // HAND-PICKED (mockup fm_wheel_13d): a pair under this depth is gone
constexpr int REV_ST_MAX = 12;               // agreed (13:53, "near .. octave"): REVOICE's along, 1 .. 12 semitones
constexpr int REV_PICK_MAX = 8;              // HAND-PICKED (lab: 1 .. 8 tones): a full REVOICE pull moves this many
constexpr double REV_LIMIT = 24;             // HAND-PICKED: a harmonic is never moved further than 2 octaves
constexpr double TAKE_LO = 0.15;             // HAND-PICKED: RETURN / FLATTEN / FILL at "few": 15 % of what is there
constexpr int FLAT_BUMPS_MAX = 6;            // HAND-PICKED: FLATTEN at "many" softens this many places
constexpr double RE_DEPTH = 1.6;              // HAND-PICKED (25b): RE-BLEND's new depths, 1/1.6 .. 1.6 of the old ones
constexpr double FLAT_W = 0.5;               // HAND-PICKED: each FLATTEN place is half an octave wide

// fm[n - 1][k]: carrier n's k-th modulator (harmonic number, 0: none), fd its depth (the FM index); a point holds at most
// FM_SLOTS a carrier, a glided table up to FM_GLIDE (FM line only; the other lines leave them empty)
struct ShapeTable { float v[SH_N] = {}; uint8_t fm[SH_N][FM_GLIDE] = {}; float fd[SH_N][FM_GLIDE] = {}; };
struct ShapeLines { std::vector<ShapeTable> line[NSHAPE]; };   // what the audio thread plays; immutable once sent
struct ShapePreview { int line = -1; ShapeTable t; };           // a held SHAPE pull: what that line plays meanwhile

// a line at position p (0 .. n-1): the two points around it, glided
// (ring, 25a: a closed one: n - 1 .. n goes from the last point back to the first)
inline void shapeAt(const std::vector<ShapeTable>& L, float p, ShapeTable& out, bool ring = false) {
    if (L.empty()) { out = ShapeTable(); return; }
    const int n = (int)L.size();
    p = std::max(0.f, std::min(p, (float)(ring ? n : n - 1)));
    const int a = std::min(n - 1, (int)p), b = a + 1 < n ? a + 1 : (ring ? 0 : n - 1);
    const float t = p - a;
    for (int i = 0; i < SH_N; i++) out.v[i] = L[a].v[i] + (L[b].v[i] - L[a].v[i]) * t;
    // FM: per carrier the pairs of both points, each by its share (a pair on both sides glides its depth)
    for (int i = 0; i < SH_N; i++) {
        int k = 0;
        for (int j = 0; j < FM_GLIDE; j++) { out.fm[i][j] = 0; out.fd[i][j] = 0; }
        for (int j = 0; j < FM_GLIDE; j++) {
            const int m = L[a].fm[i][j];
            if (!m) continue;
            float d = L[a].fd[i][j];
            if (a != b) {
                d *= 1 - t;
                for (int q = 0; q < FM_GLIDE; q++) if (L[b].fm[i][q] == m) { d += L[b].fd[i][q] * t; break; }
            }
            if (k < FM_GLIDE && d > 1e-6f) { out.fm[i][k] = (uint8_t)m; out.fd[i][k] = d; k++; }
        }
        if (a != b) for (int q = 0; q < FM_GLIDE; q++) {
            const int m = L[b].fm[i][q];
            if (!m) continue;
            bool both = false;
            for (int j = 0; j < FM_GLIDE; j++) if (L[a].fm[i][j] == m) both = true;
            if (both) continue;
            const float d = L[b].fd[i][q] * t;
            if (k < FM_GLIDE && d > 1e-6f) { out.fm[i][k] = (uint8_t)m; out.fd[i][k] = d; k++; }
        }
    }
}
inline bool fmAny(const ShapeTable& t) { for (int i = 0; i < SH_N; i++) for (int j = 0; j < FM_GLIDE; j++) if (t.fm[i][j] && t.fd[i][j] > 1e-6f) return true; return false; }
inline bool zeroTable(const ShapeTable& t) { for (float x : t.v) if (std::fabs(x) > 1e-6f) return false; return !fmAny(t); }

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

// 25b (user 12-25: "Can't have overtones out of key"): a harmonic REVOICE does not move goes to the nearest note too, by the
// harmonic's own pitch (midi, fractional), so its detuned copies keep their detune: the way there in semitones
inline float snapHome(double midi, int key, int scale) {
    if (scale <= 0) return 0;
    double best = 0, bd = 1e9;
    for (int p = (int)std::floor(midi) - 7; p <= (int)std::ceil(midi) + 7; p++) {
        if (!inScale(p - key, scale)) continue;
        const double d = std::fabs(p - midi);
        if (d < bd) { bd = d; best = p - midi; }
    }
    return (float)best;
}
constexpr float REV_STILL = 0.01f;           // HAND-PICKED: under a cent of REVOICE a tone is at home
// where a tone of harmonic pitch `home` (midi) that sits at `at` (its cents too) goes for REVOICE's st, in semitones
inline float revoiceTo(double home, double at, float st, int key, int scale) {
    if (scale <= 0) return st;
    return std::fabs(st) < REV_STILL ? snapHome(home, key, scale) : snapMove(at, st, key, scale);
}
// 25b, CONVENTIONS' stand-in rule for REVOICE (user 12-15 04:57, 12-25: "very necessary all throughout"): a point's moves
// (v, by harmonic) on a timbre that has the harmonics in present: a moved one that is not there is played by the nearest
// free one there within an octave (one to one, nearest pairs first; never one that is moved itself, nor the fundamental)
inline void standIns(const float* v, const bool* present, float* out) {
    int miss[SH_N], at[SH_N], nm = 0;
    float dist[SH_N];
    bool taken[SH_N] = {};
    for (int i = 0; i < SH_N; i++) {
        const bool moved = std::fabs(v[i]) >= REV_STILL;
        out[i] = present[i] ? v[i] : 0;
        taken[i] = i == 0 || !present[i] || moved;
        if (moved && !present[i] && i > 0) miss[nm++] = i;
    }
    if (!nm) return;
    auto nearest = [&](int k) {
        const int n = miss[k] + 1;
        int lo = n - 1, hi = n + 1;
        while (lo >= 2 && taken[lo - 1]) lo--;
        while (hi <= SH_N && taken[hi - 1]) hi++;
        const float a = lo >= 2 && 2 * lo >= n ? std::log2((float)n / lo) : 1e9f, b = hi <= SH_N && hi <= 2 * n ? std::log2((float)hi / n) : 1e9f;
        at[k] = a <= b ? lo - 1 : hi - 1; dist[k] = std::min(a, b);
    };
    for (int k = 0; k < nm; k++) nearest(k);
    for (;;) {
        int b = -1;
        for (int k = 0; k < nm; k++) if (dist[k] < 1e8f && (b < 0 || dist[k] < dist[b])) b = k;
        if (b < 0) return;
        const int t = at[b];
        out[t] = v[miss[b]]; taken[t] = true; dist[b] = 1e9f;
        for (int k = 0; k < nm; k++) if (dist[k] < 1e8f && at[k] == t) nearest(k);
    }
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
    std::vector<int> order;        // harmonics 2 .. SH_N in a random order (REVOICE, FM, RETURN, LESS)
    std::vector<int8_t> sign;      // REVOICE: each harmonic's direction (index n - 1)
    std::vector<double> peakHz;    // VOWEL: 9 more peaks' places (Hz), the main one goes where the puck aims
    std::vector<double> peakW, peakA;   // their widths (octaves) and heights (0 .. 1)
    std::vector<double> bumps;     // FLATTEN: places (0 .. 1 over the band)
    // 25b, RE-BLEND: a few new moves per harmonic (REVOICE, semitones), new modulators and how much their depth changes (FM)
    int8_t newSt[SH_N][4] = {};
    uint8_t newMod[SH_N][4] = {};
    float newK[SH_N][2] = {};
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
        Rng q(r.s ^ 0x26A0B1E4Dull);   // (its own numbers: the draws above stay what they were)
        for (int i = 0; i < SH_N; i++) {
            for (int k = 0; k < 4; k++) {
                newSt[i][k] = (int8_t)(q.irange(1, REV_ST_MAX) * (q.uni() < 0.5 ? -1 : 1));
                newMod[i][k] = (uint8_t)std::min(FM_MOD_MAX, (int)std::floor(q.logRange(1, FM_MOD_MAX + 1)));
            }
            for (int k = 0; k < 2; k++) newK[i][k] = (float)q.logRange(1 / RE_DEPTH, RE_DEPTH);
        }
    }
};

// FM (mockup fm_wheel_13d): along -> the modulator h1 .. h32; the pull -> the depth, gentle at first, wild at the end
inline int fmMod(double along) { return 1 + (int)std::lround(std::max(0.0, std::min(1.0, along)) * (FM_MOD_MAX - 1)); }
inline double fmDepth(double s) { return FM_DEPTH_MAX * std::pow(std::max(0.0, std::min(1.0, s)), 1.6); }
// a carrier's pairs to the front (no gaps)
inline void fmPack(ShapeTable& t, int n) {
    auto& M = t.fm[n - 1]; auto& D = t.fd[n - 1];
    int k = 0;
    for (int q = 0; q < FM_GLIDE; q++) if (M[q]) { M[k] = M[q]; D[k] = D[q]; k++; }
    for (; k < FM_GLIDE; k++) { M[k] = 0; D[k] = 0; }
}
// stacking (agreed 08:19): the same modulator again adds depth (up to FM_DEPTH_MAX); a new one acts with it; past
// FM_SLOTS the weakest drops
inline void fmStack(ShapeTable& t, int n, int m, float I) {
    auto& M = t.fm[n - 1]; auto& D = t.fd[n - 1];
    for (int q = 0; q < FM_GLIDE; q++) if (M[q] == m) { D[q] = std::min((float)FM_DEPTH_MAX, D[q] + I); return; }
    int k = 0;
    for (; k < FM_GLIDE && M[k]; k++) {}
    if (k < FM_GLIDE) { M[k] = (uint8_t)m; D[k] = I; k++; }
    while (k > FM_SLOTS) {   // (the weakest goes)
        int w = 0;
        for (int q = 1; q < k; q++) if (D[q] < D[w]) w = q;
        M[w] = 0; D[w] = 0; fmPack(t, n); k--;
    }
}

// a point holds at most FM_SLOTS a carrier (a pull made between two points starts from both sides' pairs)
inline void fmCap(ShapeTable& t) {
    for (int n = 1; n <= SH_N; n++) {
        int k = 0;
        for (int q = 0; q < FM_GLIDE; q++) if (t.fm[n - 1][q]) k++;
        while (k > FM_SLOTS) {
            int w = -1;
            for (int q = 0; q < FM_GLIDE; q++) if (t.fm[n - 1][q] && (w < 0 || t.fd[n - 1][q] < t.fd[n - 1][w])) w = q;
            t.fm[n - 1][w] = 0; t.fd[n - 1][w] = 0; k--;
        }
        fmPack(t, n);
    }
}

// along 0 .. 1 in the words the header shows (agreed 14:08)
inline int revoiceSt(double along) { return 1 + (int)std::lround(std::max(0.0, std::min(1.0, along)) * (REV_ST_MAX - 1)); }
inline int vowelPeaks(double along) { return 2 + (int)std::lround(std::max(0.0, std::min(1.0, along)) * 8); }
inline double takeShare(double along) { return TAKE_LO + (1 - TAKE_LO) * std::max(0.0, std::min(1.0, along)); }

// the note the REVOICE picks are heard on (25b, RE-BLEND: a jump to where the tone already sounds is no jump)
struct KeyCtx { int note = 60, key = 0, scale = 0; };

// the target a pull makes from the base (the line at the cursor). wheel 0 = add, 1 = take away, 2 = re-blend (25b); arc = line;
// f0 .. f1 the aim's band; s the pull's strength (0 .. 1); present: the harmonics the sound at the TIMBRE cursor has
// (REVOICE and FM pick among those; null: any). Returns how many things it changed (0: nothing to do)
inline int shapeTarget(int wheel, int arc, double along, double f0, double f1, double s, const ShapeDeal& d,
                       const ShapeTable& base, ShapeTable& out, const bool* present = nullptr, const KeyCtx& kc = KeyCtx()) {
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
    } else if (wheel == 0 && arc == FM) {   // along: the modulator; pull: the depth (gentle at first) and how many carriers
        if (s < 0.02) return 0;
        const int m = fmMod(along);
        const float I = (float)fmDepth(s);
        const int k = std::max(1, (int)std::lround(s * FM_CARRIERS));
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top) && (!present || present[n - 1])) c.push_back(n);
        for (int j = 0; j < k && j < (int)c.size(); j++) { fmStack(out, c[j], m, I); changed++; }
        fmCap(out);
    } else if (wheel == 1 && arc == FM) {   // LESS: a share of the band's FM'd carriers lose some (all: FM off) of their depth
        if (s < 0.02) return 0;
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top)) { bool on = false; for (int j = 0; j < FM_GLIDE; j++) on |= base.fm[n - 1][j] != 0; if (on) c.push_back(n); }
        const int k = c.empty() ? 0 : std::max(1, (int)std::lround(takeShare(along) * c.size()));
        for (int j = 0; j < k && j < (int)c.size(); j++) {
            auto& M = out.fm[c[j] - 1]; auto& D = out.fd[c[j] - 1];
            for (int q = 0; q < FM_GLIDE; q++) { D[q] *= (float)(1 - s); if (D[q] < FM_DEPTH_MIN) { M[q] = 0; D[q] = 0; } }
            fmPack(out, c[j]);
            changed++;
        }
        fmCap(out);
    } else if (wheel == 1 && arc == REVOICE) {   // RETURN: a random share of what is there goes home
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top) && std::fabs(base.v[n - 1]) > 0.01) c.push_back(n);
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
    } else if (wheel == 2 && arc == REVOICE) {   // RE-BLEND: a share of the moved tones go home, as many others move, one by one
        std::vector<int> was, fresh;             // (the pull: how many have jumped)
        for (int n : d.order) if (inBand(n, f0, f1, top)) {
            if (std::fabs(base.v[n - 1]) > 0.01) was.push_back(n); else if (n >= 2 && (!present || present[n - 1])) fresh.push_back(n);
        }
        const int all = was.empty() ? 0 : std::max(1, (int)std::lround(takeShare(along) * was.size()));
        const int k = s < 0.02 || !all ? 0 : std::max(1, (int)std::lround(s * all));
        auto heard = [&](int n, float st) { const double h = kc.note + 12 * std::log2((double)n); return h + revoiceTo(h, h, st, kc.key, kc.scale); };
        size_t at = 0;
        for (int j = 0; j < k; j++) {
            const int o = was[j];
            out.v[o - 1] = 0;
            int to = 0, st = 0;
            for (; at < fresh.size() && !to; at++) for (int q = 0; q < 4 && !to; q++) {
                const int n = fresh[at], x = d.newSt[n - 1][q];
                if (std::fabs(heard(n, (float)x) - heard(n, 0)) > 0.5) { to = n; st = x; }
            }
            for (int q = 0; q < 4 && !to; q++) {   // (no other tone left: this one, somewhere else)
                const int x = d.newSt[o - 1][q];
                if (std::fabs(heard(o, (float)x) - heard(o, base.v[o - 1])) > 0.5 && std::fabs(heard(o, (float)x) - heard(o, 0)) > 0.5) { to = o; st = x; }
            }
            if (!to) { out.v[o - 1] = base.v[o - 1]; continue; }
            out.v[to - 1] = (float)st;
            changed++;
        }
    } else if (wheel == 2 && arc == VOWEL) {     // RE-BLEND: toward another vowel with as many peaks, as deep; along: how much of the band
        double lo = 0, hi = -1e9;
        for (float x : base.v) { lo = std::min(lo, (double)x); hi = std::max(hi, (double)x); }
        if (lo > -0.5 || s < 0.02) return 0;
        int np = 0; double floor_ = 1e9;   // (a peak: higher than the lowest place since the last one, and than what follows)
        bool up = true; double best = -1e9;
        for (int i = 0; i < SH_N; i++) {
            const double x = base.v[i];
            if (up) { if (x > best) best = x; else if (best - x > 0.1 * (hi - lo)) { np++; up = false; floor_ = x; } }
            else if (x < floor_) floor_ = x; else if (x - floor_ > 0.1 * (hi - lo)) { up = true; best = x; }
        }
        np = std::max(2, std::min(10, np + (up ? 1 : 0)));
        const double share = takeShare(along), h0 = std::log2(bandHz(std::min(f0, f1))), h1 = std::log2(bandHz(std::max(f0, f1)));
        const int nb = std::max(1, (int)std::lround(share * FLAT_BUMPS_MAX));
        for (int i = 0; i < SH_N; i++) {
            const double hz = vowelHz(i), o = std::log2(hz);
            double g = 0, m = 0;
            for (int k = 0; k < np; k++) { const double x = std::log2(hz / d.peakHz[k]) / (d.peakW[k] * (np > 5 ? 0.5 : 1)); g += (k ? d.peakA[k] : 1.0) * std::exp(-x * x); }
            if (nb >= FLAT_BUMPS_MAX) { const double x = (o < h0 ? h0 - o : (o > h1 ? o - h1 : 0)) / FLAT_W; m = std::exp(-x * x); }   // (all of the band)
            else for (int k = 0; k < nb; k++) { const double x = (o - (h0 + (h1 - h0) * d.bumps[k])) / FLAT_W; m = std::max(m, std::exp(-x * x)); }
            out.v[i] = base.v[i] + (float)(s * m * (-lo * (std::min(1.0, g) - 1) - base.v[i]));
        }
        changed = np;
    } else if (wheel == 2 && arc == FM) {        // RE-BLEND: a share of the FM'd carriers get other modulators, about as deep
        if (s < 0.02) return 0;
        fmCap(out);
        std::vector<int> c;
        for (int n : d.order) if (inBand(n, f0, f1, top) && out.fm[n - 1][0]) c.push_back(n);
        const int k = c.empty() ? 0 : std::max(1, (int)std::lround(takeShare(along) * c.size()));
        for (int j = 0; j < k; j++) {
            auto& M = out.fm[c[j] - 1]; auto& D = out.fd[c[j] - 1];
            int om[2] = {M[0], M[1]}, nm[2] = {0, 0}; float od[2] = {D[0], D[1]}, nd[2] = {0, 0};
            const int np = om[1] ? 2 : 1;
            if (np == 2 && od[1] > od[0]) { std::swap(om[0], om[1]); std::swap(od[0], od[1]); }   // (the deeper first)
            for (int q = 0; q < np; q++) {
                for (int t = 0; t < 4 && !nm[q]; t++) { const int m = d.newMod[c[j] - 1][t]; if (m != om[0] && m != om[1] && m != nm[0]) nm[q] = m; }
                for (int m = 1; !nm[q]; m++) if (m != om[0] && m != om[1] && m != nm[0]) nm[q] = m;
                nd[q] = std::min((float)FM_DEPTH_MAX, od[q] * d.newK[c[j] - 1][q]);
            }
            // (one pair: the old one goes as the new one comes. Two: a carrier holds FM_SLOTS, so the shallower goes first, the
            // deeper turns into its new one, then the second new one comes: never more than two, nothing jumps)
            auto in01 = [](double x) { return (float)std::max(0.0, std::min(1.0, x)); };
            const float a = np == 1 ? (float)s : in01(3 * s - 1);
            for (int q = 0; q < FM_GLIDE; q++) { M[q] = 0; D[q] = 0; }
            int w = 0;
            auto put = [&](int m, float I) { if (m && I >= (float)FM_DEPTH_MIN && w < FM_GLIDE) { M[w] = (uint8_t)m; D[w] = I; w++; } };
            put(om[0], od[0] * (1 - a)); put(nm[0], nd[0] * a);
            if (np == 2) { put(om[1], od[1] * (1 - in01(3 * s))); put(nm[1], nd[1] * in01(3 * s - 2)); }
            changed++;
        }
        fmCap(out);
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
