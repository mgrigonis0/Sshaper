// Sshaper: the saved list (state.h) made small for the stores (after 25a; user 12-25: "the memory lines are too long to save
// (1107297 numbers); the last save stays"). The list itself stays as it is (format 8); only what goes into the stores is
// packed, and unpacking gives back exactly the same list, number for number.
//
// Why it was so long: every TIMBRE commit holds all of its tones again, though a commit leaves most as they were; and every
// movement pull holds eleven numbers a tone, many the same for the whole pull. Three streams, each only growing at its end
// when a point is added (a store is rewritten only when its part changed: one step each in Live's undo):
//   T  the TIMBRE commits, each as what differs from the one before: s; tones gone: n, (places passed)...; other level:
//      n, (places passed, dB)...; new: n, per tone: id (over the new tone before), kind, what is not plain of it
//   P  the pulls, by column: kind, from, to, s, tones, the columns' ways (COL_*), then each column
//   R  everything else, the points' lists of pulls each as what differs from the point before
// A stream that would not come back exactly (a shape this file does not foresee) is kept as it is: its first number says so.
// Every number is one a 32-bit float holds exactly (RULEBOOK: whole numbers under 2^24).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace sh {

typedef std::vector<double> Nums;
constexpr double PACK_RAW = 0, PACK_SMALL = 1;

struct PackSpans { size_t t0 = 0, t1 = 0, p0 = 0, p1 = 0, r1 = 0; };   // in the list: the commits; the pulls; from p1 the points' lists of pulls, to r1

namespace pack {

struct Tone { uint32_t id; double v[6]; };   // layer, slot, ratio, cents, dB, width
struct Reader {
    const Nums& v; size_t i, e; bool ok = true;
    Reader(const Nums& x, size_t a, size_t b) : v(x), i(a), e(std::min(b, x.size())) {}
    double num() { if (i >= e) { ok = false; return 0; } return v[i++]; }
    size_t cnt(double most = 1e7) { const double x = num(); if (!(x >= 0 && x <= most) || x != std::floor(x)) { ok = false; return 0; } return (size_t)x; }
    uint32_t id() { const double h = num(), l = num(); return (uint32_t)h * 4096u + (uint32_t)l; }
};
inline void id(Nums& o, uint32_t x) { o.push_back((double)(x >> 12)); o.push_back((double)(x & 4095)); }
constexpr uint32_t GAP_MAX = 1u << 24;
enum { RATIO_SLOT = 4, CENTS_0 = 8, WIDTH_0 = 16 };
typedef std::unordered_map<uint32_t, Tone> Tones;   // every tone the commits hold, by id (the last commit's that has it)
inline float octave(const Tone& t) { return (float)std::log2(std::max(1.0, t.v[2])); }

// ---- T. false: keep it as it is
inline bool packT(const Nums& v, size_t a, size_t b, Nums& o, Tones& all) {
    Reader r(v, a, b);
    std::vector<Tone> prev, cur;
    bool small = true;
    while (r.ok && r.i < r.e) {
        const double s = r.num(); const size_t n = r.cnt();
        if (!r.ok || n * 8 > r.e - r.i) return false;
        cur.resize(n);
        for (Tone& t : cur) { t.id = r.id(); for (double& x : t.v) x = r.num(); all[t.id] = t; }
        for (size_t k = 1; k < n; k++) if (cur[k].id <= cur[k - 1].id) small = false;
        if (!small) continue;   // (all is still filled: P reads it)
        Nums gone, other, fresh; size_t nG = 0, nO = 0, nF = 0, i = 0, lastG = 0, lastO = 0; uint32_t lastF = 0;
        for (size_t j = 0; i < prev.size() || j < n;) {
            if (j < n && i < prev.size() && prev[i].id == cur[j].id) {
                const Tone &p = prev[i], &c = cur[j];
                bool same = true;
                for (int q : {0, 1, 2, 3, 5}) same = same && p.v[q] == c.v[q];
                if (!same) return false;   // (a tone keeps its pitch for life: not foreseen)
                if (p.v[4] != c.v[4]) { other.push_back((double)(i - lastO)); other.push_back(c.v[4]); lastO = i; nO++; }
                i++; j++;
            } else if (j >= n || (i < prev.size() && prev[i].id < cur[j].id)) { gone.push_back((double)(i - lastG)); lastG = i; nG++; i++; }
            else {
                const Tone& c = cur[j];
                if (c.id - lastF >= GAP_MAX || !(c.v[0] >= 0 && c.v[0] <= 2)) return false;
                const int kind = (int)c.v[0] + (c.v[2] == c.v[1] ? RATIO_SLOT : 0) + (c.v[3] == 0 ? CENTS_0 : 0) + (c.v[5] == 0 ? WIDTH_0 : 0);
                fresh.push_back((double)(c.id - lastF)); fresh.push_back(kind); fresh.push_back(c.v[1]);
                if (!(kind & RATIO_SLOT)) fresh.push_back(c.v[2]);
                if (!(kind & CENTS_0)) fresh.push_back(c.v[3]);
                fresh.push_back(c.v[4]);
                if (!(kind & WIDTH_0)) fresh.push_back(c.v[5]);
                lastF = c.id; nF++; j++;
            }
        }
        o.push_back(s);
        o.push_back((double)nG); o.insert(o.end(), gone.begin(), gone.end());
        o.push_back((double)nO); o.insert(o.end(), other.begin(), other.end());
        o.push_back((double)nF); o.insert(o.end(), fresh.begin(), fresh.end());
        prev.swap(cur);
    }
    return small && r.ok;
}
inline bool unpackT(const Nums& v, Nums& o, Tones& all) {
    Reader r(v, 1, v.size());
    std::vector<Tone> prev, cur, fresh;
    while (r.ok && r.i < r.e) {
        const double s = r.num();
        std::vector<char> gone(prev.size(), 0);
        size_t at = 0;
        for (size_t n = r.cnt(); n-- > 0 && r.ok;) { at += r.cnt(); if (at >= prev.size()) return false; gone[at] = 1; }
        at = 0;
        for (size_t n = r.cnt(); n-- > 0 && r.ok;) { at += r.cnt(); if (at >= prev.size()) return false; prev[at].v[4] = r.num(); }
        fresh.clear();
        uint32_t last = 0;
        for (size_t n = r.cnt(); n-- > 0 && r.ok;) {
            Tone t; t.id = last += (uint32_t)r.cnt(GAP_MAX);
            const int kind = (int)r.cnt(31);
            t.v[0] = kind & 3; t.v[1] = r.num(); t.v[2] = kind & RATIO_SLOT ? t.v[1] : r.num(); t.v[3] = kind & CENTS_0 ? 0 : r.num();
            t.v[4] = r.num(); t.v[5] = kind & WIDTH_0 ? 0 : r.num();
            fresh.push_back(t);
        }
        if (!r.ok) return false;
        cur.clear();
        size_t j = 0;
        for (size_t i = 0; i < prev.size(); i++) {
            if (gone[i]) continue;
            while (j < fresh.size() && fresh[j].id < prev[i].id) cur.push_back(fresh[j++]);
            cur.push_back(prev[i]);
        }
        while (j < fresh.size()) cur.push_back(fresh[j++]);
        o.push_back(s); o.push_back((double)cur.size());
        for (const Tone& t : cur) { id(o, t.id); o.insert(o.end(), t.v, t.v + 6); all[t.id] = t; }
        prev.swap(cur);
    }
    return r.ok;
}

// ---- P: per pull: kind, from, to, s, tones: id (hi, lo), octave, dB, noise, a, b, turn, swell, seed (hi, lo)
enum { COL_ID = 1, COL_OCT = 2, COL_SWELL = 4 };   // every id is under 2^24: one number each; octave and noise are the tone's own, as the
                                         // commits hold it, but for a few (n, (places passed, octave, noise)...); at most 256 different swells:
                                         // the list of them, and which one a tone has goes on top of its seed lo
constexpr int COL_ONE = 8;               // from here a bit a column (of 9: octave, dB, noise, a, b, turn, swell, seed hi, seed lo): one number for the whole pull
inline void packP(const Nums& v, size_t a, size_t b, Nums& o, const Tones& all, bool& ok) {
    Reader r(v, a, b);
    std::vector<uint32_t> ids; Nums c[9];
    while (r.ok && r.i < r.e) {
        for (int k = 0; k < 4; k++) o.push_back(r.num());
        const size_t n = r.cnt();
        if (!r.ok || n * 11 > r.e - r.i) { ok = false; return; }
        ids.clear(); for (Nums& x : c) x.clear();
        for (size_t k = 0; k < n; k++) { ids.push_back(r.id()); for (Nums& x : c) x.push_back(r.num()); }
        int way = COL_ID;
        Nums odd, kinds, idx; size_t nOdd = 0, last = 0;
        for (size_t k = 0; k < n; k++) {
            if (ids[k] >= GAP_MAX) way &= ~COL_ID;
            const auto it = all.find(ids[k]);
            if (it == all.end() || octave(it->second) != c[0][k] || (it->second.v[0] == 2 ? 1 : 0) != c[2][k]) { odd.push_back((double)(k - last)); odd.push_back(c[0][k]); odd.push_back(c[2][k]); last = k; nOdd++; }
        }
        for (int q = 0; q < 9; q++) { bool one = n > 0; for (double x : c[q]) one = one && x == c[q][0]; if (one) way |= COL_ONE << q; }
        const bool plainOct = (way & (COL_ONE << 0)) && (way & (COL_ONE << 2));
        if (!plainOct && odd.size() < n) way |= COL_OCT;
        if (!(way & (COL_ONE << 6)) && !(way & (COL_ONE << 8))) {   // (the swell on top of the seed)
            for (double x : c[6]) { size_t q = 0; while (q < kinds.size() && kinds[q] != x) q++; if (q == kinds.size()) kinds.push_back(x); idx.push_back((double)q); if (kinds.size() > 256) break; }
            bool lo = kinds.size() <= 256 && kinds.size() < n;
            for (double x : c[8]) lo = lo && x >= 0 && x < 65536 && x == std::floor(x);
            if (lo) way |= COL_SWELL;
        }
        o.push_back((double)n); o.push_back(way);
        for (size_t k = 0; k < n; k++) if (way & COL_ID) o.push_back((double)ids[k]); else id(o, ids[k]);
        if (way & COL_OCT) { o.push_back((double)nOdd); o.insert(o.end(), odd.begin(), odd.end()); }
        if (way & COL_SWELL) { o.push_back((double)kinds.size()); o.insert(o.end(), kinds.begin(), kinds.end()); }
        for (int q = 0; q < 9; q++) {
            if (((way & COL_OCT) && (q == 0 || q == 2)) || ((way & COL_SWELL) && q == 6)) continue;
            if ((way & COL_SWELL) && q == 8) { for (size_t k = 0; k < n; k++) o.push_back(idx[k] * 65536 + c[8][k]); continue; }
            if (way & (COL_ONE << q)) o.push_back(c[q][0]); else o.insert(o.end(), c[q].begin(), c[q].end());
        }
    }
    ok = r.ok;
}
inline bool unpackP(const Nums& v, Nums& o, const Tones& all) {
    Reader r(v, 1, v.size());
    std::vector<uint32_t> ids; Nums c[9];
    while (r.ok && r.i < r.e) {
        double h[4]; for (double& x : h) x = r.num();
        const size_t n = r.cnt(); const int way = (int)r.cnt();
        if (!r.ok || n > r.e - r.i) return n == 0 && r.ok;
        ids.clear();
        for (size_t k = 0; k < n; k++) ids.push_back(way & COL_ID ? (uint32_t)r.cnt(GAP_MAX) : r.id());
        for (Nums& x : c) x.assign(n, 0);
        if (way & COL_OCT) {
            std::vector<char> set(n, 0);
            size_t k = 0;
            for (size_t m = r.cnt(); m-- > 0 && r.ok;) { k += r.cnt(); if (k >= n) return false; c[0][k] = r.num(); c[2][k] = r.num(); set[k] = 1; }
            if (!r.ok) return false;
            for (k = 0; k < n; k++) if (!set[k]) { const auto it = all.find(ids[k]); if (it == all.end()) return false; c[0][k] = (double)octave(it->second); c[2][k] = it->second.v[0] == 2 ? 1 : 0; }
        }
        Nums kinds;
        if (way & COL_SWELL) { const size_t m = r.cnt(256); for (size_t k = 0; k < m; k++) kinds.push_back(r.num()); }
        for (int q = 0; q < 9; q++) {
            if (((way & COL_OCT) && (q == 0 || q == 2)) || ((way & COL_SWELL) && q == 6)) continue;
            if (way & (COL_ONE << q)) { if (n) c[q].assign(n, r.num()); }
            else for (double& x : c[q]) x = r.num();
        }
        if (way & COL_SWELL) for (size_t k = 0; k < n; k++) {
            const size_t m = (size_t)(c[8][k] / 65536);
            if (m >= kinds.size()) return false;
            c[6][k] = kinds[m]; c[8][k] -= (double)m * 65536;
        }
        if (!r.ok) return false;
        o.insert(o.end(), h, h + 4); o.push_back((double)n);
        for (size_t k = 0; k < n; k++) { id(o, ids[k]); for (const Nums& x : c) o.push_back(x[k]); }
    }
    return r.ok;
}

// ---- the points' lists of pulls: n, (pull, share) x n; each point as: how many of the point before's it starts with, then the rest
inline void packL(const Nums& v, size_t a, size_t b, Nums& o, bool& ok) {
    Reader r(v, a, b);
    Nums prev, cur;
    while (r.ok && r.i < r.e) {
        const size_t n = r.cnt();
        if (!r.ok || n * 2 > r.e - r.i) { ok = false; return; }
        cur.assign(v.begin() + (long)r.i, v.begin() + (long)(r.i + 2 * n)); r.i += 2 * n;
        size_t k = 0;
        while (k < cur.size() && k < prev.size() && cur[k] == prev[k]) k++;
        k /= 2;
        o.push_back((double)k); o.push_back((double)(n - k)); o.insert(o.end(), cur.begin() + (long)(2 * k), cur.end());
        prev.swap(cur);
    }
    ok = r.ok;
}
inline bool unpackL(const Nums& v, size_t a, size_t b, Nums& o) {
    Reader r(v, a, b);
    Nums prev;
    while (r.ok && r.i < r.e) {
        const size_t k = r.cnt(), n = r.cnt();
        if (!r.ok || 2 * k > prev.size() || 2 * n > r.e - r.i) return false;
        prev.resize(2 * k);
        prev.insert(prev.end(), v.begin() + (long)r.i, v.begin() + (long)(r.i + 2 * n)); r.i += 2 * n;
        o.push_back((double)(prev.size() / 2)); o.insert(o.end(), prev.begin(), prev.end());
    }
    return r.ok;
}
}  // namespace pack

struct Packed { Nums T, P, R; };   // R: way of its lists, then the four places where the streams go back in, then the numbers

inline bool unpackState(const Packed& p, Nums& v) {
    using namespace pack;
    v.clear();
    if (p.T.empty() || p.P.empty() || p.R.size() < 6) return false;
    // R: PACK_*, t0, p0's place in R, the lists' place and end in R, ...
    const size_t H = 5, r0 = (size_t)p.R[1], r1 = (size_t)p.R[2], r2 = (size_t)p.R[3], r3 = (size_t)p.R[4], n = p.R.size() - H;
    if (r0 > r1 || r1 > r2 || r2 > r3 || r3 > n || r1 != r2) return false;
    const auto R = [&](size_t a, size_t b) { v.insert(v.end(), p.R.begin() + (long)(H + a), p.R.begin() + (long)(H + b)); };
    Tones all;
    R(0, r0);
    if (p.T[0] == PACK_SMALL) { if (!unpackT(p.T, v, all)) return false; } else v.insert(v.end(), p.T.begin() + 1, p.T.end());
    R(r0, r1);
    if (p.P[0] == PACK_SMALL) { if (!unpackP(p.P, v, all)) return false; } else v.insert(v.end(), p.P.begin() + 1, p.P.end());
    if (p.R[0] == PACK_SMALL) { if (!unpackL(p.R, H + r2, H + r3, v)) return false; } else R(r2, r3);
    R(r3, n);
    return true;
}
inline Packed packState(const Nums& v, const PackSpans& s) {
    using namespace pack;
    auto make = [&](bool small) {
        Packed p; Tones all; bool ok = true;
        p.T.push_back(PACK_SMALL); p.P.push_back(PACK_SMALL);
        if (!small || !packT(v, s.t0, s.t1, p.T, all)) { p.T.assign(1, PACK_RAW); p.T.insert(p.T.end(), v.begin() + (long)s.t0, v.begin() + (long)s.t1); all.clear(); }
        if (small) packP(v, s.p0, s.p1, p.P, all, ok);
        if (!small || !ok) { p.P.assign(1, PACK_RAW); p.P.insert(p.P.end(), v.begin() + (long)s.p0, v.begin() + (long)s.p1); }
        Nums L; ok = true;
        if (small) packL(v, s.p1, s.r1, L, ok);
        if (!small || !ok) L.assign(v.begin() + (long)s.p1, v.begin() + (long)s.r1);
        const double r0 = (double)s.t0, r1 = r0 + (double)(s.p0 - s.t1);
        p.R = {small && ok ? PACK_SMALL : PACK_RAW, r0, r1, r1, r1 + (double)L.size()};
        p.R.insert(p.R.end(), v.begin(), v.begin() + (long)s.t0);
        p.R.insert(p.R.end(), v.begin() + (long)s.t1, v.begin() + (long)s.p0);
        p.R.insert(p.R.end(), L.begin(), L.end());
        p.R.insert(p.R.end(), v.begin() + (long)s.r1, v.end());
        return p;
    };
    Packed p = make(true);
    Nums back;
    if (!unpackState(p, back) || back != v) p = make(false);   // (never save what does not come back)
    return p;
}

}  // namespace sh
