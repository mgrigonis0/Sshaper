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
//   (format 5, 10a: movement as pulls, pulls.h) the movement and AMP points above are written with no wobbles (a build
//   before 10a opens the set still), then: pulls: n, per pull: kind, from, to (octaves), s, tones, per tone: id (hi, lo),
//   octave, dB, noise, a, b, turn, swell, seed (hi, lo); per movement point, then per AMP point: refs, (pull, share)...
//   (format 6, 12h: the SHAPE lines, shape.h) per line (REVOICE, VOWEL, SIEVE): n, per point: k, (index, value) x k (its
//   non-zero numbers); the three SHAPE cursors; the three SHAPE lanes' markers, legs and steps. The undo order may then
//   hold HIST_SHAPE + line too.
//   (format 7, 15b: FM in SIEVE's place) per FM point: k, (carrier n, modulator, depth) x k. A format 6 set's SIEVE
//   points are read and emptied (SIEVE is gone; its lane keeps its points as FM points without FM)
//   (format 8, 25a) after FORMAT, before ids-next: the sum of every other number (hi, lo: stateSum), so that stores of two
//   different saves put together are known for what they are (Live's Cmd+Z takes the stores back one at a time)
// The undo order keeps no lane clears and no hand's moves (what they were is not saved): an undo after a reload skips them.
// Each store holds: CHUNK_MAGIC, save id, its index, how many stores this save uses, then its part of the list.
// Numbers may come back as 32-bit floats: whole numbers above 2^24 are split in two (hi * 4096 + lo).
#pragma once
#include "brain.h"
#include "pack.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace sh {

constexpr double STATE_MAGIC = 5150, CHUNK_MAGIC = 5151;
constexpr int STATE_FORMAT = 8;
constexpr int STORES = 32;         // pattrs in the device (8 until 25a: the sets saved then used 0 .. 7)
constexpr int STORES_25A = 8;
constexpr int STORE_MAX = 29000;   // numbers each (RULEBOOK: under 30000)

struct LaneMarks { std::vector<int> marks, legs; std::vector<int> steps; };   // steps: a, b, t triples (b = -1: a point)
// 15e (user 12-15 23:31, mockup v6): a lane's road and steps after its point k was deleted: the markers and steps on it
// go (a road's two legs around a marker become one, the first's time kept), the ones past it move one point down; a
// road left with one marker, or two the same in a row, is tidied
inline LaneMarks laneWithout(const LaneMarks& L, int k) {
    LaneMarks o;
    o.marks = L.marks; o.legs = L.legs;
    o.legs.resize(o.marks.size() > 1 ? o.marks.size() - 1 : 0);
    for (size_t i = o.marks.size(); i-- > 0;) {
        if (o.marks[i] != k) continue;
        if (!o.legs.empty()) o.legs.erase(o.legs.begin() + (long)(i + 1 == o.marks.size() ? i - 1 : i));
        o.marks.erase(o.marks.begin() + (long)i);
    }
    for (int& m : o.marks) if (m > k) m--;
    for (size_t i = 1; i < o.marks.size();) {
        if (o.marks[i] == o.marks[i - 1]) { o.marks.erase(o.marks.begin() + (long)i); o.legs.erase(o.legs.begin() + (long)(i - 1)); } else i++;
    }
    if (o.marks.size() < 2) { o.marks.clear(); o.legs.clear(); }
    for (size_t i = 0; i + 2 < L.steps.size(); i += 3) {
        int a = L.steps[i], b = L.steps[i + 1];
        if (a == k || b == k) continue;
        if (a > k) a--;
        if (b > k) b--;
        o.steps.insert(o.steps.end(), {a, b, L.steps[i + 2]});
    }
    return o;
}

inline void putId(std::vector<double>& v, uint32_t x) { v.push_back((double)(x >> 12)); v.push_back((double)(x & 4095)); }
inline void put32(std::vector<double>& v, uint32_t x) { v.push_back((double)(x >> 16)); v.push_back((double)(x & 65535)); }
inline float f32(double x) { return (float)x; }

// 25a (format 8): the sum over the list as 32-bit floats (as the stores give it back), but the sum's own two numbers
constexpr size_t SUM_AT = 2;
inline uint32_t stateSum(const std::vector<double>& v) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < v.size(); i++) {
        if (i == SUM_AT || i == SUM_AT + 1) continue;
        const float f = v[i] == 0 ? 0.f : (float)v[i];
        uint32_t u;
        std::memcpy(&u, &f, 4);
        for (int k = 0; k < 4; k++) { h ^= (u >> (8 * k)) & 255u; h *= 16777619u; }
    }
    return h;
}
// the list is one whole save, not parts of two
inline bool stateIntact(const std::vector<double>& v) {
    return v.size() > SUM_AT + 2 && v[0] == STATE_MAGIC && v[1] >= 8 && stateSum(v) == (uint32_t)std::lround(v[SUM_AT]) * 65536u + (uint32_t)std::lround(v[SUM_AT + 1]);
}

// span (12h): where the timbre commits sit in the list ([0] first number of the first commit, [1] one past the last)
// spans: the same, and where the pulls and the points' lists of pulls sit (pack.h)
inline std::vector<double> encodeState(const Brain& b, const LaneMarks* lanes, size_t* span = nullptr, PackSpans* spans = nullptr) {
    std::vector<double> v;
    v.push_back(STATE_MAGIC); v.push_back(STATE_FORMAT);
    put32(v, 0);   // (the sum, at the end)
    putId(v, b.idsNext());
    v.push_back(f32(b.cursor())); v.push_back(f32(b.mcursor()));
    std::vector<int> hist;
    for (int h : b.history()) if (h == TIMBRE || h == MOTION || h == AMPL || h == HIST_CALM || h == HIST_GROUP || h == HIST_GROUP_END || (h >= HIST_SHAPE && h < HIST_SHAPE + NSHAPE)) hist.push_back(h);
    v.push_back((double)hist.size());
    for (int h : hist) v.push_back(h);
    v.push_back((double)b.timbres().size());
    if (span) span[0] = v.size();
    if (spans) spans->t0 = v.size();
    for (const Timbre& t : b.timbres()) {
        v.push_back(f32(t.s)); v.push_back((double)t.blocks.size());
        for (const Block& x : t.blocks) {
            putId(v, x.id); v.push_back(x.layer); v.push_back(x.slot);
            v.push_back(f32(x.ratio)); v.push_back(f32(x.cents)); v.push_back(f32(x.db)); v.push_back(f32(x.width));
        }
    }
    if (span) span[1] = v.size();
    if (spans) spans->t1 = v.size();
    v.push_back((double)b.moves().size());
    for (size_t k = 0; k < b.moves().size(); k++) v.push_back(0);   // (10a: the points' pulls come at the end)
    auto lane = [&](const LaneMarks& L) {
        v.push_back((double)L.marks.size()); for (int x : L.marks) v.push_back(x);
        v.push_back((double)L.legs.size()); for (int x : L.legs) v.push_back(x);
        v.push_back((double)(L.steps.size() / 3)); for (int x : L.steps) v.push_back(x);
    };
    lane(lanes[0]); lane(lanes[1]);
    for (const MovePoint& m : b.moves()) v.push_back(f32(m.together));
    v.push_back((double)b.amps().size());
    for (size_t k = 0; k < b.amps().size(); k++) v.push_back(0);
    v.push_back(f32(b.acursor()));
    lane(lanes[2]);
    // format 5: the pulls the points hold (only those: a pull an undo left behind is not saved), renumbered
    std::vector<int> map(b.pulls().size(), -1);
    std::vector<uint32_t> used;
    for (const std::vector<MovePoint>* L : {&b.moves(), &b.amps()})
        for (const MovePoint& P : *L) for (const auto& r : P.refs) if (r.first < map.size() && map[r.first] < 0) { map[r.first] = 0; used.push_back(r.first); }
    std::sort(used.begin(), used.end());
    for (size_t k = 0; k < used.size(); k++) map[used[k]] = (int)k;
    v.push_back((double)used.size());
    if (spans) spans->p0 = v.size();
    for (uint32_t k : used) {
        const Pull& p = b.pulls()[k];
        v.push_back(p.kind); v.push_back(f32(p.o0)); v.push_back(f32(std::min(p.o1, 1e6f))); v.push_back(f32(p.s));
        v.push_back((double)p.t.size());
        for (const PullTone& t : p.t) {
            putId(v, t.id); v.push_back(f32(t.oct)); v.push_back(f32(t.db)); v.push_back(t.noise ? 1 : 0);
            v.push_back(f32(t.a)); v.push_back(f32(t.b)); v.push_back(f32(t.turn)); v.push_back(f32(t.swell)); put32(v, t.seed);
        }
    }
    if (spans) spans->p1 = v.size();
    for (const std::vector<MovePoint>* L : {&b.moves(), &b.amps()})
        for (const MovePoint& P : *L) {
            int n = 0;
            for (const auto& r : P.refs) if (r.first < map.size()) n++;
            v.push_back(n);
            for (const auto& r : P.refs) if (r.first < map.size()) { v.push_back(map[r.first]); v.push_back(f32(r.second)); }
        }
    if (spans) spans->r1 = v.size();
    // format 6 (12h): the SHAPE lines, their cursors and lanes
    for (int l = 0; l < NSHAPE; l++) {
        v.push_back((double)b.shapes(l).size());
        for (const ShapeTable& t : b.shapes(l)) {
            int k = 0;
            for (float x : t.v) if (x != 0) k++;
            v.push_back(k);
            for (int i = 0; i < SH_N; i++) if (t.v[i] != 0) { v.push_back(i); v.push_back(f32(t.v[i])); }
        }
    }
    for (int l = 0; l < NSHAPE; l++) v.push_back(f32(b.scursor(l)));
    for (int l = 3; l < NLANES; l++) lane(lanes[l]);
    // format 7 (15b): the FM pairs
    for (const ShapeTable& t : b.shapes(FM)) {
        int k = 0;
        for (int n = 0; n < SH_N; n++) for (int q = 0; q < FM_GLIDE; q++) if (t.fm[n][q]) k++;
        v.push_back(k);
        for (int n = 0; n < SH_N; n++) for (int q = 0; q < FM_GLIDE; q++) if (t.fm[n][q]) { v.push_back(n); v.push_back(t.fm[n][q]); v.push_back(f32(t.fd[n][q])); }
    }
    const uint32_t sum = stateSum(v);
    v[SUM_AT] = (double)(sum >> 16); v[SUM_AT + 1] = (double)(sum & 65535);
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
    if (fmt >= 8) u32();   // (the sum: stateIntact, for the caller)
    const uint32_t next = id();
    const double cT = num(), cM = num();
    std::vector<int> hist(cnt(1e6));
    for (int& h : hist) {
        const int x = (int)std::lround(num());
        h = x == MOTION ? MOTION : (fmt >= 3 && (x == AMPL || x == HIST_CALM)) ? x : (fmt >= 6 && x >= HIST_SHAPE && x < HIST_SHAPE + NSHAPE) ? x
            : (fmt >= 7 && (x == HIST_GROUP || x == HIST_GROUP_END)) ? x : TIMBRE;   // (25a: a batch's marks too: they came back as TIMBRE commits)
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
    LaneMarks L[NLANES];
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
    std::vector<Pull> pl;
    std::vector<MovePoint> mp, ap;
    Brain::fromTones(ts, ms, as, pl, mp, ap);   // (before 10a: each tone's movement as a pull of its own)
    if (fmt >= 5) {
        pl.clear();
        pl.resize(cnt(1e6));
        for (Pull& p : pl) {
            p.kind = (uint8_t)std::max(0, std::min(4, (int)std::lround(num())));
            p.o0 = (float)num(); p.o1 = (float)num(); p.s = (float)num();
            p.t.resize(cnt(1e5));
            for (PullTone& t : p.t) {
                t.id = id(); t.oct = (float)num(); t.db = (float)num(); t.noise = num() > 0.5;
                t.a = (float)num(); t.b = (float)num(); t.turn = (float)std::max(0.01, num()); t.swell = (float)std::max(SWELL_MIN, num());
                t.seed = u32() | 1u;
            }
            if (!ok) return false;
        }
        for (std::vector<MovePoint>* L : {&mp, &ap})
            for (MovePoint& P : *L) {
                P.refs.resize(cnt(1e6));
                for (auto& r : P.refs) { r.first = (uint32_t)cnt(1e6); r.second = (float)num(); }
            }
        if (!ok) return false;
    }
    std::vector<ShapeTable> S[NSHAPE];
    double cS[NSHAPE] = {0, 0, 0};
    if (fmt >= 6) {   // (12h)
        for (int l = 0; l < NSHAPE; l++) {
            S[l].resize(cnt(1e5));
            for (ShapeTable& t : S[l]) {
                const int k = cnt(SH_N);
                for (int j = 0; j < k; j++) { const int i = cnt(SH_N - 1); t.v[i] = (float)num(); }
            }
        }
        for (double& c : cS) c = num();
        for (int l = 3; l < NLANES; l++) lane(L[l]);
        if (!ok) return false;
        for (ShapeTable& t : S[FM]) for (float& x : t.v) x = 0;   // (15b: SIEVE's numbers are gone)
    }
    if (fmt >= 7) {   // (15b) the FM pairs
        for (ShapeTable& t : S[FM]) {
            const int k = cnt(SH_N * FM_GLIDE);
            for (int j = 0; j < k; j++) {
                const int n = cnt(SH_N - 1), m = cnt(FM_MOD_MAX * 4);
                const double d = num();
                if (ok && m >= 1) { int q = 0; while (q < FM_GLIDE && t.fm[n][q]) q++; if (q < FM_GLIDE) { t.fm[n][q] = (uint8_t)m; t.fd[n][q] = (float)std::max(0.0, std::min(FM_DEPTH_MAX, d)); } }
            }
        }
        if (!ok) return false;
    }
    b.restore(std::move(ts), std::move(pl), std::move(mp), std::move(ap), std::move(hist), next, cT, cM, cA);
    b.restoreShapes(S, cS);
    if (lanes) for (int l = 0; l < NLANES; l++) lanes[l] = L[l];
    return true;
}

// the list split over the stores (empty: too big for all of them; the last save stays: about 230000 numbers, ~300
// commits of 100 blocks)
inline std::vector<std::vector<double>> splitState(const std::vector<double>& v, int saveId) {
    std::vector<std::vector<double>> out;
    const int per = STORE_MAX - 4;
    const int n = std::max(1, (int)((v.size() + per - 1) / per));
    if (n > STORES_25A) return out;
    for (int k = 0; k < n; k++) {
        std::vector<double> c = {CHUNK_MAGIC, (double)saveId, (double)k, (double)n};
        const size_t a = (size_t)k * per, e = std::min(v.size(), a + per);
        c.insert(c.end(), v.begin() + a, v.begin() + e);
        out.push_back(c);
    }
    return out;
}

// 12h (user 12-13: Live's undo history fills up; "limit the undo to the absolute minimum"): every store Sshaper rewrites
// is one undo step in Live, so a save rewrites as few as it can. The timbre commits (most of the list, and they only
// grow or shrink at their end) fill the stores from store 0 up; everything else (the head, the movement and AMP points,
// the lanes, the pulls) from the last store down. A commit then rewrites the timbres' last store and the rest's first:
// two at most, often one. Store 0 .. nT-1: CHUNK_MAGIC2, save id, k, its part of the timbres. The rest's stores
// (STORES-1 down): CHUNK_MAGIC2, save id, k, and in the first (STORES-1) also nT, nR, where the timbres go back in.
constexpr double CHUNK_MAGIC2 = 5152;
inline std::vector<std::vector<double>> splitState2(const std::vector<double>& v, size_t t0, size_t t1, int saveId) {
    std::vector<std::vector<double>> out(STORES_25A);
    const size_t per = STORE_MAX - 6;
    t0 = std::min(t0, v.size()); t1 = std::max(t0, std::min(t1, v.size()));
    std::vector<double> R(v.begin(), v.begin() + t0);
    R.insert(R.end(), v.begin() + t1, v.end());
    const int nT = (int)((t1 - t0 + per - 1) / per), nR = std::max(1, (int)((R.size() + per - 1) / per));
    if (nT + nR > STORES_25A) return std::vector<std::vector<double>>();
    for (int k = 0; k < nT; k++) {
        std::vector<double> c = {CHUNK_MAGIC2, (double)saveId, (double)k};
        const size_t a = t0 + (size_t)k * per, e = std::min(t1, a + per);
        c.insert(c.end(), v.begin() + a, v.begin() + e);
        out[k] = c;
    }
    for (int j = 0; j < nR; j++) {
        const int k = STORES_25A - 1 - j;
        std::vector<double> c = {CHUNK_MAGIC2, (double)saveId, (double)k};
        if (j == 0) { c.push_back(nT); c.push_back(nR); c.push_back((double)t0); }
        const size_t a = (size_t)j * per, e = std::min(R.size(), a + per);
        c.insert(c.end(), R.begin() + a, R.begin() + e);
        out[k] = c;
    }
    return out;
}

// after 25a: the list packed (pack.h: about a tenth for TIMBRE's commits), in three streams that grow at their end, over the stores.
// The commits take stores 0, 2, 4 .., the pulls 1, 3, 5 .., the rest from the last one down: a point added rewrites the last
// store of its stream and the rest's, so Live's undo gets as few steps as before. A stream out of its own stores takes what is
// free. Each store: CHUNK_MAGIC3, save id, k, its part; the last store (the head) before its part: per stream (commits, pulls,
// rest) how many stores and which. Sets of 25a and before (stores 0 .. 7) still open, and are written this way at the next save.
constexpr double CHUNK_MAGIC3 = 5153;
constexpr int HEAD_MAX = STORES + 6;   // the head's own numbers at most
inline std::vector<std::vector<double>> splitState3(const Packed& p, int saveId) {
    const size_t per = STORE_MAX - 3 - HEAD_MAX;
    const Nums* S[3] = {&p.T, &p.P, &p.R};
    size_t need[3], all = 0;
    for (int q = 0; q < 3; q++) all += need[q] = std::max<size_t>(1, (S[q]->size() + per - 1) / per);
    if (all > (size_t)STORES) return std::vector<std::vector<double>>();
    std::vector<int> at[3];
    bool used[STORES] = {};
    auto take = [&](int q, int k) { if (at[q].size() < need[q] && !used[k]) { used[k] = true; at[q].push_back(k); } };
    for (int k = STORES - 1; k >= 0; k--) take(2, k);
    for (int k = 0; k < STORES; k++) take(k % 2, k);
    for (int k = 0; k < STORES; k++) { take(0, k); take(1, k); }
    std::vector<std::vector<double>> out(STORES);
    for (int q = 0; q < 3; q++) for (size_t j = 0; j < need[q]; j++) {
        std::vector<double>& c = out[(size_t)at[q][j]];
        c = {CHUNK_MAGIC3, (double)saveId, (double)at[q][j]};
        if (q == 2 && j == 0) for (const std::vector<int>& a : at) { c.push_back((double)a.size()); for (int k : a) c.push_back(k); }
        const size_t a = std::min(S[q]->size(), j * per), e = std::min(S[q]->size(), a + per);
        c.insert(c.end(), S[q]->begin() + (long)a, S[q]->begin() + (long)e);
    }
    return out;
}

// the stores' answers put back together: true once every part of one save is here
struct Gather {
    std::vector<double> part[STORES];
    bool take(int k, const std::vector<double>& c, std::vector<double>& whole) {
        if (k < 0 || k >= STORES) return false;
        part[k] = c;
        if (three(whole) || two(whole)) return true;
        if (c.size() < 4 || c[0] != CHUNK_MAGIC) return false;
        const double id = c[1];
        const int n = (int)std::lround(c[3]);
        if (n < 1 || n > STORES_25A) return false;
        whole.clear();
        for (int j = 0; j < n; j++) {
            const std::vector<double>& p = part[j];
            if (p.size() < 4 || p[0] != CHUNK_MAGIC || p[1] != id || (int)std::lround(p[2]) != j) return false;
            whole.insert(whole.end(), p.begin() + 4, p.end());
        }
        return true;
    }
    // after 25a: the split of splitState3, once its first rest store and every part it names are here
    bool three(std::vector<double>& whole) const {
        const std::vector<double>& h = part[STORES - 1];
        if (h.size() < 5 || h[0] != CHUNK_MAGIC3 || (int)std::lround(h[2]) != STORES - 1) return false;
        size_t at = 3;
        Packed p;
        bool used[STORES] = {};
        for (Nums* S : {&p.T, &p.P, &p.R}) {
            if (at >= h.size()) return false;
            const int n = (int)std::lround(h[at++]);
            if (n < 0 || n > STORES || at + (size_t)n > h.size()) return false;
            for (int j = 0; j < n; j++) {
                const int k = (int)std::lround(h[at++]);
                if (k < 0 || k >= STORES || used[k]) return false;
                used[k] = true;
                if (S == &p.R && j == 0) { if (k != STORES - 1) return false; continue; }   // (the head's own numbers: below)
                const std::vector<double>& c = part[k];
                if (c.size() < 3 || c[0] != CHUNK_MAGIC3 || c[1] != h[1] || (int)std::lround(c[2]) != k) return false;
                S->insert(S->end(), c.begin() + 3, c.end());
            }
        }
        if (!used[STORES - 1]) return false;
        p.R.insert(p.R.begin(), h.begin() + (long)at, h.end());
        return unpackState(p, whole);
    }
    // 12h: the split of splitState2, once its first rest store and every part it names are here
    bool two(std::vector<double>& whole) const {
        const std::vector<double>& h = part[STORES_25A - 1];
        if (h.size() < 6 || h[0] != CHUNK_MAGIC2 || (int)std::lround(h[2]) != STORES_25A - 1) return false;
        const double id = h[1];
        const int nT = (int)std::lround(h[3]), nR = (int)std::lround(h[4]);
        if (nT < 0 || nR < 1 || nT + nR > STORES_25A) return false;
        std::vector<double> T, R(h.begin() + 6, h.end());
        for (int j = 1; j < nR; j++) {
            const std::vector<double>& p = part[STORES_25A - 1 - j];
            if (p.size() < 3 || p[0] != CHUNK_MAGIC2 || p[1] != id || (int)std::lround(p[2]) != STORES_25A - 1 - j) return false;
            R.insert(R.end(), p.begin() + 3, p.end());
        }
        for (int k = 0; k < nT; k++) {
            const std::vector<double>& p = part[k];
            if (p.size() < 3 || p[0] != CHUNK_MAGIC2 || p[1] != id || (int)std::lround(p[2]) != k) return false;
            T.insert(T.end(), p.begin() + 3, p.end());
        }
        const size_t t0 = (size_t)std::lround(h[5]);
        if (t0 > R.size()) return false;
        whole.assign(R.begin(), R.begin() + t0);
        whole.insert(whole.end(), T.begin(), T.end());
        whole.insert(whole.end(), R.begin() + t0, R.end());
        return true;
    }
};

}  // namespace sh
