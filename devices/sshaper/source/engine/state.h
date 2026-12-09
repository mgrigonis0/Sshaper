// Sshaper: saving in the Live set (RULEBOOK "Saving in the Live set", Lifegiver 15e's way): the brain's two memory
// lines, their cursors and undo order, and each line's placed road and steps, as one list of numbers, split over
// up to STORES hidden [pattr] blob parameters (one Max message holds at most 32767 items).
//
// The list (format 2 since 05a; later formats only ever grow at the end):
//   MAGIC, FORMAT, ids-next (hi, lo), cursor T, cursor M,
//   history: n, line...,
//   timbre line: n, per commit: s, blocks, per block: id (hi, lo), layer, slot, ratio, cents, dB, width,
//   movement line: n, per commit: wobbles, per wobble: id (hi, lo), cents, dB, turn, seed (hi, lo), swell,
//   per line (timbre, movement): markers: n, marker...; legs: n, time index...; steps: n, (a, b, time index)...,
//   (format 2) per movement commit: its "together" (glue)
//   (format 3, 08a) the AMP line: n, per commit: drifts, per drift: id (hi, lo), dB, seed (hi, lo), swell; cursor A;
//   the AMP lane's markers, legs and steps (as above). The undo order may then hold AMPL and HIST_CALM too.
//   (format 4, 09a) per AMP commit, per drift: its second drift: dB, seed (hi, lo), swell
// The undo order keeps no lane clears (what they cleared is not saved): an undo after a reload skips them.
// Each store holds: CHUNK_MAGIC, save id, its index, how many stores this save uses, then its part of the list.
// Numbers may come back as 32-bit floats: whole numbers above 2^24 are split in two (hi * 4096 + lo).
#pragma once
#include "brain.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace sh {

constexpr double STATE_MAGIC = 5150, CHUNK_MAGIC = 5151;
constexpr int STATE_FORMAT = 4;
constexpr int STORES = 8;          // pattrs in the device
constexpr int STORE_MAX = 29000;   // numbers each (RULEBOOK: under 30000)

struct LaneMarks { std::vector<int> marks, legs; std::vector<int> steps; };   // steps: a, b, t triples (b = -1: a point)

inline void putId(std::vector<double>& v, uint32_t x) { v.push_back((double)(x >> 12)); v.push_back((double)(x & 4095)); }
inline void put32(std::vector<double>& v, uint32_t x) { v.push_back((double)(x >> 16)); v.push_back((double)(x & 65535)); }
inline float f32(double x) { return (float)x; }

inline std::vector<double> encodeState(const Brain& b, const LaneMarks* lanes) {
    std::vector<double> v;
    v.push_back(STATE_MAGIC); v.push_back(STATE_FORMAT);
    putId(v, b.idsNext());
    v.push_back(f32(b.cursor())); v.push_back(f32(b.mcursor()));
    std::vector<int> hist;
    for (int h : b.history()) if (h == TIMBRE || h == MOTION || h == AMPL || h == HIST_CALM) hist.push_back(h);
    v.push_back((double)hist.size());
    for (int h : hist) v.push_back(h);
    v.push_back((double)b.timbres().size());
    for (const Timbre& t : b.timbres()) {
        v.push_back(f32(t.s)); v.push_back((double)t.blocks.size());
        for (const Block& x : t.blocks) {
            putId(v, x.id); v.push_back(x.layer); v.push_back(x.slot);
            v.push_back(f32(x.ratio)); v.push_back(f32(x.cents)); v.push_back(f32(x.db)); v.push_back(f32(x.width));
        }
    }
    v.push_back((double)b.moves().size());
    for (const MoveState& m : b.moves()) {
        v.push_back((double)m.w.size());
        for (const Wob& w : m.w) {
            putId(v, w.id); v.push_back(f32(w.cents)); v.push_back(f32(w.db)); v.push_back(f32(w.turn));
            put32(v, w.seed); v.push_back(f32(w.swell));
        }
    }
    auto lane = [&](const LaneMarks& L) {
        v.push_back((double)L.marks.size()); for (int x : L.marks) v.push_back(x);
        v.push_back((double)L.legs.size()); for (int x : L.legs) v.push_back(x);
        v.push_back((double)(L.steps.size() / 3)); for (int x : L.steps) v.push_back(x);
    };
    lane(lanes[0]); lane(lanes[1]);
    for (const MoveState& m : b.moves()) v.push_back(f32(m.together));
    v.push_back((double)b.amps().size());
    for (const MoveState& m : b.amps()) {
        v.push_back((double)m.w.size());
        for (const Wob& w : m.w) { putId(v, w.id); v.push_back(f32(w.db)); put32(v, w.seed); v.push_back(f32(w.swell)); }
    }
    v.push_back(f32(b.acursor()));
    lane(lanes[2]);
    for (const MoveState& m : b.amps())
        for (const Wob& w : m.w) { v.push_back(f32(w.db2)); put32(v, w.seed2); v.push_back(f32(w.swell2)); }
    return v;
}

// false when the list is not a state this build reads (nothing is changed then)
inline bool decodeState(const std::vector<double>& v, Brain& b, LaneMarks* lanes) {
    size_t i = 0;
    bool ok = true;
    auto num = [&]() -> double { if (i >= v.size()) { ok = false; return 0; } return v[i++]; };
    auto cnt = [&](double most) -> int { const double x = num(); if (!(x >= 0 && x <= most)) { ok = false; return 0; } return (int)std::lround(x); };
    auto id = [&]() -> uint32_t { const double h = num(), l = num(); return (uint32_t)std::lround(h) * 4096u + (uint32_t)std::lround(l); };
    auto u32 = [&]() -> uint32_t { const double h = num(), l = num(); return (uint32_t)std::lround(h) * 65536u + (uint32_t)std::lround(l); };
    if (num() != STATE_MAGIC) return false;
    const int fmt = (int)std::lround(num());
    if (fmt < 1) return false;
    const uint32_t next = id();
    const double cT = num(), cM = num();
    std::vector<int> hist(cnt(1e6));
    for (int& h : hist) {
        const int x = (int)std::lround(num());
        h = x == MOTION ? MOTION : (fmt >= 3 && (x == AMPL || x == HIST_CALM)) ? x : TIMBRE;
    }
    std::vector<Timbre> ts(cnt(1e5));
    for (Timbre& t : ts) {
        t.s = num();
        t.blocks.resize(cnt(1e5));
        for (Block& x : t.blocks) {
            x.id = id(); x.layer = (Layer)std::max(0, std::min(2, (int)std::lround(num()))); x.slot = (int)std::lround(num());
            x.ratio = num(); x.cents = num(); x.db = num(); x.width = num();
        }
        if (!ok) return false;
        if (t.blocks.empty() || t.blocks[0].id != 1) t.blocks.insert(t.blocks.begin(), fundamental());
    }
    std::vector<MoveState> ms(cnt(1e5));
    for (MoveState& m : ms) {
        m.w.resize(cnt(1e5));
        for (Wob& w : m.w) { w.id = id(); w.cents = num(); w.db = num(); w.turn = std::max(0.01, num()); w.seed = u32() | 1u; w.swell = std::max(SWELL_MIN, num()); }
        if (!ok) return false;
        std::sort(m.w.begin(), m.w.end(), [](const Wob& a, const Wob& c) { return a.id < c.id; });
    }
    LaneMarks L[3];
    auto lane = [&](LaneMarks& M) {
        M.marks.resize(cnt(32)); for (int& x : M.marks) x = (int)std::lround(num());
        M.legs.resize(cnt(32)); for (int& x : M.legs) x = (int)std::lround(num());
        M.steps.resize(cnt(64) * 3); for (int& x : M.steps) x = (int)std::lround(num());
    };
    lane(L[0]); lane(L[1]);
    if (fmt >= 2) for (MoveState& m : ms) m.together = std::max(0.0, std::min(1.0, num()));
    std::vector<MoveState> as;
    double cA = 0;
    if (fmt >= 3) {
        as.resize(cnt(1e5));
        for (MoveState& m : as) {
            m.w.resize(cnt(1e5));
            for (Wob& w : m.w) { w.id = id(); w.cents = 0; w.db = std::max(0.0, num()); w.seed = u32() | 1u; w.swell = std::max(SWELL_MIN, num()); }
            if (!ok) return false;
        }
        cA = num();
        lane(L[2]);
        if (fmt >= 4)   // 09a: the second drifts (in the saved order, before sorting)
            for (MoveState& m : as) for (Wob& w : m.w) { w.db2 = std::max(0.0, num()); w.seed2 = u32() | 1u; w.swell2 = std::max(SWELL_MIN, num()); }
        for (MoveState& m : as) std::sort(m.w.begin(), m.w.end(), [](const Wob& a, const Wob& c) { return a.id < c.id; });
    }
    if (!ok || ts.empty() || ms.empty() || (fmt >= 3 && as.empty())) return false;
    b.restore(std::move(ts), std::move(ms), std::move(hist), next, cT, cM, std::move(as), cA);
    if (lanes) { lanes[0] = L[0]; lanes[1] = L[1]; lanes[2] = L[2]; }
    return true;
}

// the list split over the stores (empty: too big for all of them; the last save stays: about 230000 numbers, ~300
// commits of 100 blocks)
inline std::vector<std::vector<double>> splitState(const std::vector<double>& v, int saveId) {
    std::vector<std::vector<double>> out;
    const int per = STORE_MAX - 4;
    const int n = std::max(1, (int)((v.size() + per - 1) / per));
    if (n > STORES) return out;
    for (int k = 0; k < n; k++) {
        std::vector<double> c = {CHUNK_MAGIC, (double)saveId, (double)k, (double)n};
        const size_t a = (size_t)k * per, e = std::min(v.size(), a + per);
        c.insert(c.end(), v.begin() + a, v.begin() + e);
        out.push_back(c);
    }
    return out;
}

// the stores' answers put back together: true once every part of one save is here
struct Gather {
    std::vector<double> part[STORES];
    bool take(int k, const std::vector<double>& c, std::vector<double>& whole) {
        if (k < 0 || k >= STORES) return false;
        part[k] = c;
        if (c.size() < 4 || c[0] != CHUNK_MAGIC) return false;
        const double id = c[1];
        const int n = (int)std::lround(c[3]);
        if (n < 1 || n > STORES) return false;
        whole.clear();
        for (int j = 0; j < n; j++) {
            const std::vector<double>& p = part[j];
            if (p.size() < 4 || p[0] != CHUNK_MAGIC || p[1] != id || (int)std::lround(p[2]) != j) return false;
            whole.insert(whole.end(), p.begin() + 4, p.end());
        }
        return true;
    }
};

}  // namespace sh
