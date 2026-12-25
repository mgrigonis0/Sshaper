// Sshaper: movement as pulls (build 10a, agreed 12-09 with the user: "keep their count of tones, and if the information
// is missing, apply its strength to the closest contender").
//
// Until 10a a PITCH MOD / AMP point held each tone's summed movement, keyed by the tone's id, so on a TIMBRE point
// where those tones were not there the movement did nothing. Now every MOVEMENT commit is saved as a pull: its kind
// (PITCH MOD, AMP or CALM), its place (the band, octaves over the note), its strength and speed, and the tones it
// picked (each with its pitch, level and its own rolled curve). A movement point is a list of pulls. One rule plays
// them at every TIMBRE point:
//
//   A pull moves the same number of tones inside its place: its own tones where they are there, otherwise the
//   nearest ones (in pitch and level) inside its place.
//
//   - one to one, nearest pairs first: two missing tones never land on one tone, and a tone this pull already moves
//     is not a stand-in; when the place has fewer tones than are missing, the nearest pairs win and the rest rest
//   - sines stand in for sines and noise for noise; the other kind only when none of the same kind is left
//   - the fundamental may stand in when the place covers it (it sits at 0 octaves)
//   - a stand-in that already moves (from another pull) takes the borrowed movement on top (each pull picks its
//     stand-ins on its own, so a later pull never changes what an earlier one does)
//   - CALM is the same rule with "every moving tone in its place" as its count
//
// The stand-ins are worked out on the main thread for every TIMBRE point and every movement point when a line
// changes (brain.h); between two TIMBRE points a tone's movement glides from the one point's to the other's.
// Main thread only (allocates).
#pragma once
#include "model.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

namespace sh {

enum PullKind : uint8_t { PULL_PITCH = 0, PULL_AMP = 1, PULL_CALM = 2,
                         PULL_RE = 3, PULL_RE_AMP = 4 };   // 25b, RE-BLEND: tones that move, toward values rolled anew (PITCH MOD's, AMP's)
inline bool ampKind(uint8_t k) { return k == PULL_AMP || k == PULL_RE_AMP; }

struct PullTone {        // one tone a pull picked, as it was when picked
    uint32_t id = 0;
    float oct = 0, db = 0;   // where it sat (octaves over the note) and its level: what a stand-in is matched by
    bool noise = false;
    float a = 0, b = 0;      // PITCH MOD: cents and dB added; AMP: the drift's depth (b unused); RE-BLEND: the new cents and
                             // dB; on AMP the new depth, and the second drift's
    float turn = 0.2f;       // PITCH MOD: the turn it goes toward (s)
    float swell = 1;         // PITCH MOD: bars per swell of the depth; AMP: bars per rise and fall (the rate)
    uint32_t seed = 1;       // its own curve
};
struct Pull {
    uint8_t kind = PULL_PITCH;
    float o0 = 0, o1 = 1e9f;   // the place: octaves over the note
    float s = 1;               // CALM: how far toward still (1: still); PITCH MOD: how far a tone already moving turns
                               // toward the pull's speed
    std::vector<PullTone> t;   // the tones (CALM: none = every moving tone in its place; else only these, the amount's share)
};
// does a pull act through its own tones on this line (CALM: only when it holds a share of them)
inline bool usesTones(const Pull& p, bool amp) { return p.kind == PULL_CALM ? !p.t.empty() : ampKind(p.kind) == amp; }
// a movement point: the pulls it holds (indexes into the brain's pool), each at a share (1 = as committed; a point
// made between two points holds both sides' pulls at their shares), and its glue
struct MovePoint {
    std::vector<std::pair<uint32_t, float>> refs;   // (pull index, share), in the order the pulls were made
    double together = 0;
};

constexpr double DRIFT_TOP = 24;   // HAND-PICKED (08a): an AMP pull's full depth, dB (the 07a AMP DRIFT knob's top, AMP_CEIL)
constexpr double DRIFT_CEIL = 60;  // HAND-PICKED (08b, user 12-08: "more and more"): AMP pulls stack up to this deep a dip
constexpr double STANDIN_DB_PER_OCT = 12;   // HAND-PICKED (10a): in "nearest in pitch and level", 12 dB counts as far
                                            // as an octave

inline double octOf(const Block& b) { return std::log2(std::max(1.0, b.ratio)); }

// two points mixed (the merged list between point A and B at f): a pull in both keeps a mixed share
inline MovePoint mixPoints(const MovePoint& A, const MovePoint& B, double f) {
    MovePoint out;
    out.together = A.together + (B.together - A.together) * f;
    size_t i = 0, j = 0;
    while (i < A.refs.size() || j < B.refs.size()) {
        if (j >= B.refs.size() || (i < A.refs.size() && A.refs[i].first < B.refs[j].first)) {
            const float g = (float)(A.refs[i].second * (1 - f)); if (g > 1e-4f) out.refs.push_back({A.refs[i].first, g}); i++;
        } else if (i >= A.refs.size() || B.refs[j].first < A.refs[i].first) {
            const float g = (float)(B.refs[j].second * f); if (g > 1e-4f) out.refs.push_back({B.refs[j].first, g}); j++;
        } else {
            const float g = (float)(A.refs[i].second + (B.refs[j].second - A.refs[i].second) * f);
            if (g > 1e-4f) out.refs.push_back({A.refs[i].first, g});
            i++; j++;
        }
    }
    return out;
}

// a timbre made ready for matching (built once per timbre while a line is made): its tones by id and by octave, and each
// pull's matching on it, worked out once (a pull is matched the same on a timbre whichever point holds it)
struct TimbreView {
    const Timbre* T = nullptr;
    std::vector<std::pair<uint32_t, int>> byId;   // (id, block index), sorted
    std::vector<float> oct;                      // each block's octave over the note
    std::vector<int> byOct;                      // block indexes, low to high
    mutable std::vector<std::pair<uint32_t, std::vector<int>>> cache;   // (pull index, its matching)
    Timbre own;                                  // (a view kept from build to build holds its own copy)
    explicit TimbreView(const Timbre& t, bool copy = false) : T(&t) {
        if (copy) { own = t; T = &own; }
        const int n = t.count();
        byId.reserve(n); oct.resize(n); byOct.resize(n);
        for (int i = 0; i < n; i++) { byId.push_back({t.blocks[i].id, i}); oct[i] = (float)octOf(t.blocks[i]); byOct[i] = i; }
        std::sort(byId.begin(), byId.end());
        std::sort(byOct.begin(), byOct.end(), [&](int x, int y) { return oct[x] != oct[y] ? oct[x] < oct[y] : x < y; });
    }
    int find(uint32_t id) const {
        auto it = std::lower_bound(byId.begin(), byId.end(), std::make_pair(id, -1));
        return it != byId.end() && it->first == id ? it->second : -1;
    }
    bool in(int i, const Pull& p) const { return oct[i] >= p.o0 - 1e-6f && oct[i] <= p.o1 + 1e-6f; }
};

constexpr int STANDIN_NEAR = 24;   // HAND-PICKED (10a, CPU): a missing tone weighs the 24 tones nearest in pitch first;
                                   // one left without a stand-in then takes the nearest still free

// which block of the timbre plays each of the pull's tones (-1: none, it rests): its own where it is there, else the
// nearest free one inside the place (one to one, nearest pairs first)
inline std::vector<int> matchIdx(const Pull& p, const TimbreView& V) {
    const size_t n = p.t.size();
    std::vector<int> out(n, -1);
    std::vector<size_t> missing;
    std::vector<char> taken(V.oct.size(), 0);
    for (size_t i = 0; i < n; i++) {
        const int b = V.find(p.t[i].id);
        if (b >= 0) { out[i] = b; taken[b] = 1; } else missing.push_back(i);
    }
    if (missing.empty()) return out;
    std::vector<int> free;   // the place's tones not its own, low to high
    {
        auto lo = std::lower_bound(V.byOct.begin(), V.byOct.end(), p.o0 - 1e-6f, [&](int i, float o) { return V.oct[i] < o; });
        for (auto it = lo; it != V.byOct.end() && V.oct[*it] <= p.o1 + 1e-6f; ++it) if (!taken[*it]) free.push_back(*it);
    }
    if (free.empty()) return out;
    const Timbre& T = *V.T;
    auto dist = [&](const PullTone& pt, int b) {
        double d = std::fabs(V.oct[b] - pt.oct) + std::fabs(T.blocks[b].db - pt.db) / STANDIN_DB_PER_OCT;
        if ((T.blocks[b].layer == NOISE) != pt.noise) d += 1e6;   // (the other kind only when none of the same is left)
        return d;
    };
    struct Pair { double d; uint32_t m, c; };   // (c: a place in free)
    std::vector<Pair> pairs;
    const int near = (int)free.size() <= 2 * STANDIN_NEAR ? (int)free.size() : STANDIN_NEAR;
    for (size_t mi = 0; mi < missing.size(); mi++) {
        const PullTone& pt = p.t[missing[mi]];
        int a = 0, e = (int)free.size();
        if (near < e) {   // the `near` tones nearest in pitch: a window around where it would sit
            const int at = (int)(std::lower_bound(free.begin(), free.end(), pt.oct, [&](int i, float o) { return V.oct[i] < o; }) - free.begin());
            a = std::max(0, std::min(at - near / 2, e - near)); e = a + near;
        }
        for (int ci = a; ci < e; ci++) pairs.push_back({dist(pt, free[ci]), (uint32_t)mi, (uint32_t)ci});
    }
    std::sort(pairs.begin(), pairs.end(), [](const Pair& x, const Pair& y) {
        return x.d != y.d ? x.d < y.d : (x.m != y.m ? x.m < y.m : x.c < y.c); });
    std::vector<char> mUsed(missing.size(), 0), cUsed(free.size(), 0);
    size_t left = std::min(missing.size(), free.size());
    for (const Pair& q : pairs) {
        if (!left) break;
        if (mUsed[q.m] || cUsed[q.c]) continue;
        mUsed[q.m] = cUsed[q.c] = 1; left--;
        out[missing[q.m]] = free[q.c];
    }
    for (size_t mi = 0; mi < missing.size() && left; mi++) {   // (its window all taken: the nearest still free)
        if (mUsed[mi]) continue;
        int best = -1; double bd = 1e300;
        for (size_t ci = 0; ci < free.size(); ci++) if (!cUsed[ci]) { const double d = dist(p.t[missing[mi]], free[ci]); if (d < bd) { bd = d; best = (int)ci; } }
        if (best < 0) break;
        cUsed[best] = 1; mUsed[mi] = 1; left--;
        out[missing[mi]] = free[best];
    }
    return out;
}
// the same by tone id (0: none)
inline std::vector<uint32_t> matchPull(const Pull& p, const Timbre& T) {
    const TimbreView V(T);
    const std::vector<int> m = matchIdx(p, V);
    std::vector<uint32_t> out(m.size(), 0);
    for (size_t i = 0; i < m.size(); i++) if (m[i] >= 0) out[i] = T.blocks[m[i]].id;
    return out;
}

// a line's movement on one timbre while it is worked out: each block's Wob (by block index) and whether it moves
struct MoveDense {
    std::vector<Wob> d;
    std::vector<char> on;
    explicit MoveDense(int n = 0) : d(n), on(n, 0) {}
};
// a pull's matching on a view, kept on it (not for the pull being held: noCache, it changes)
inline const std::vector<int>& matchOn(uint32_t k, const Pull& p, const TimbreView& V, std::vector<int>& fresh, uint32_t noCache) {
    if (k == noCache) { fresh = matchIdx(p, V); return fresh; }
    for (const auto& c : V.cache) if (c.first == k) return c.second;
    V.cache.push_back({k, matchIdx(p, V)});
    return V.cache.back().second;
}
// 25b (user 12-25: the stand-in rule "all throughout"): a pull that acts on moving tones (CALM's share, RE-BLEND) on a state: its
// own tones that move here, and for each that does not the nearest free moving one inside its place
inline std::vector<int> movers(const MoveDense& D, const Pull& p, const TimbreView& V, const std::vector<int>& who) {
    std::vector<int> m = who;
    std::vector<char> taken(V.oct.size(), 0);
    bool miss = false;
    for (int& i : m) { if (i >= 0 && D.on[i] && D.d[i].moving() && V.in(i, p) && !taken[i]) taken[i] = 1; else { i = -1; miss = true; } }
    if (!miss) return m;
    std::vector<int> free;
    for (int i : V.byOct) if (D.on[i] && D.d[i].moving() && V.in(i, p) && !taken[i]) free.push_back(i);
    for (size_t k = 0; k < m.size() && k < p.t.size() && !free.empty(); k++) {
        if (m[k] >= 0) continue;
        size_t b = 0; double bd = 1e300;
        for (size_t c = 0; c < free.size(); c++) {
            const Block& x = V.T->blocks[free[c]];
            const double d = std::fabs(V.oct[free[c]] - p.t[k].oct) + std::fabs(x.db - p.t[k].db) / STANDIN_DB_PER_OCT + ((x.layer == NOISE) != p.t[k].noise ? 1e6 : 0);
            if (d < bd) { bd = d; b = c; }
        }
        m[k] = free[b]; free.erase(free.begin() + (long)b);
    }
    return m;
}
// one pull played on top (at share g): amp, the AMP line's drift; else PITCH MOD's wobble (pitch and level)
inline void applyPull(MoveDense& D, const Pull& p, double g, const TimbreView& V, bool amp, const std::vector<int>* who) {
    const int n = (int)V.oct.size();
    if (p.kind == PULL_CALM) {   // the moving tones in its place (all of them, or the share it picked), toward still
        const double k = std::max(0.0, 1 - p.s * g);
        auto calm = [&](int i) {
            if (i < 0 || !D.on[i] || !V.in(i, p)) return;
            Wob& w = D.d[i];
            if (amp) { w.db *= k; w.db2 *= k; } else { w.cents *= k; w.db *= k; }
        };
        if (p.t.empty()) for (int i = 0; i < n; i++) calm(i);
        else if (who) for (int i : movers(D, p, V, *who)) calm(i);
        return;
    }
    if (ampKind(p.kind) != amp || !who) return;
    if (p.kind == PULL_RE || p.kind == PULL_RE_AMP) {   // 25b: from what is there toward the new, as far as the pull went
        const double k = std::max(0.0, std::min(1.0, p.s * g));
        const std::vector<int> m = movers(D, p, V, *who);
        for (size_t i = 0; i < m.size(); i++) {
            if (m[i] < 0) continue;
            const PullTone& pt = p.t[i];
            Wob& w = D.d[m[i]];
            auto to = [&](double x, double y) { return x + (y - x) * k; };
            if (!amp) { w.cents = to(w.cents, pt.a); w.db = to(w.db, pt.b); w.turn = w.turn * std::pow(pt.turn / w.turn, k); continue; }
            // (AMP: a tone on one rate goes over to a new one, the old drift down as the new comes up; on two, both depths are new)
            if (w.db > 1e-6 && w.db2 > 1e-6) { w.db = to(w.db, pt.a); w.db2 = to(w.db2, pt.b); }
            else if (w.db > 1e-6) { w.db *= 1 - k; w.db2 = pt.a * k; w.swell2 = pt.swell; w.seed2 = pt.seed; }
            else { w.db2 *= 1 - k; w.db = pt.a * k; w.swell = pt.swell; w.seed = pt.seed; }
        }
        return;
    }
    for (size_t i = 0; i < who->size(); i++) {
        const int b = (*who)[i];
        if (b < 0) continue;
        const PullTone& pt = p.t[i];
        Wob& w = D.d[b];
        D.on[b] = 1;
        if (!amp) {
            if (!w.moving()) { w.seed = pt.seed; w.swell = pt.swell; w.turn = pt.turn; }
            else w.turn = w.turn * std::pow(pt.turn / w.turn, p.s * g);   // (a tone already moving goes toward the speed)
            w.cents = std::min(PITCH_CEIL, w.cents + pt.a * g);
            w.db = std::min(AMP_CEIL, w.db + pt.b * g);
        } else {
            const double dep = pt.a * g, sw = pt.swell;
            auto same = [&](double x) { return std::fabs(std::log2(x / sw)) < 0.05; };   // HAND-PICKED (09a): ~3.5 %: one rate
            if (w.db <= 1e-6) { w.db = dep; w.swell = sw; w.seed = pt.seed; }
            else if (same(w.swell)) w.db = std::min(DRIFT_CEIL, w.db + dep);
            else if (w.db2 > 1e-6 && same(w.swell2)) w.db2 = std::min(DRIFT_CEIL, w.db2 + dep);
            else { w.db2 = dep; w.swell2 = sw; w.seed2 = pt.seed; }   // (a third rate takes the second's place)
            w.cents = 0;
        }
    }
}
inline MoveState finishDense(const MoveDense& D, const TimbreView& V, bool amp, double together) {
    MoveState st;
    st.together = together;
    for (const auto& x : V.byId) {   // (sorted by id)
        if (!D.on[x.second]) continue;
        Wob w = D.d[x.second];
        w.id = x.first;
        if (w.db2 < 0.01) w.db2 = 0;
        if (amp ? (w.db < 0.01 && w.db2 < 0.01) : (w.cents < 0.05 && w.db < 0.01)) continue;   // HAND-PICKED: still
        st.w.push_back(w);
    }
    return st;
}
// one line's movement at a TIMBRE point: the point's pulls played on the timbre in order. get(k): pull k
template <typename GetPull>
inline MoveDense densePoint(const MovePoint& P, const TimbreView& V, bool amp, GetPull get, uint32_t noCache = 0xffffffffu) {
    MoveDense D((int)V.oct.size());
    std::vector<int> fresh;
    for (const auto& r : P.refs) {
        const Pull* p = get(r.first);
        if (!p) continue;
        const bool matched = usesTones(*p, amp);
        applyPull(D, *p, r.second, V, amp, matched ? &matchOn(r.first, *p, V, fresh, noCache) : nullptr);
    }
    return D;
}
template <typename GetPull>
inline MoveState resolvePoint(const MovePoint& P, const TimbreView& V, bool amp, GetPull get, uint32_t noCache = 0xffffffffu) {
    return finishDense(densePoint(P, V, amp, get, noCache), V, amp, P.together);
}

}  // namespace sh
