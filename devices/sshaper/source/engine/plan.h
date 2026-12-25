// Sshaper: a plan is the way from one timbre (A) to another (B), compiled once on the main thread so that the audio
// thread can play any point t (0 = A, 1 = B) without allocating. Two kinds:
//   ROAD    RULES.md "Roads": blocks with the same id glide (level in dB, cents, noise width); left-over harmonic and
//           noise blocks are paired within a slot by their order in cents and glide; the rest fade, amplitude
//           linear in t; left-over inharmonic sines fade equal-power (cos / sin), each over its own share of the
//           way ("Inharmonic fade length"), starting at a fixed random point.
//   LINEAR  the sound circle's prune and add: every block that is in only one side fades, amplitude linear in t (the
//           strength), the rest glide.
// A move plan is the same for movement (build 04d: movement has its own memory line): every tone's wobble glides
// from A to B (depths linear, turns on a log scale); a tone that starts or stops wobbling keeps its speed and swell
// and only its depth glides from or to still.
#pragma once
#include "model.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace sh {

enum EntryKind : uint8_t { BOTH = 0, A_LIN, B_LIN, A_EP, B_EP };
enum PlanKind : uint8_t { ROAD = 0, LINEAR = 1 };

struct Entry {
    uint8_t layer = HARM, kind = BOTH;
    uint32_t key = 0;               // the sounding block's identity for the oscillators (A's id where A has it)
    uint32_t idA = 0, idB = 0;
    float ratio = 1, lr = 0;        // the ratio and its log2 (the octaves above the note)
    float centsA = 0, centsB = 0, dbA = 0, dbB = 0, wA = 0, wB = 0;
    float u0 = 0, len = 0;          // equal-power fades: where on the way this block's fade starts, and its share
    bool keep = true;               // among the loudest a voice can play (keepLoudest); the rest are not played
    float ga = 1, gb = 1;           // 08b: the linear fades' amplitude at A and at B (A_LIN 1 -> 0, B_LIN 0 -> 1, BOTH 1 -> 1;
                                    // the sound circle sets a share in between: a tone partly added, pruned or blended)
};

struct Plan {
    std::vector<Entry> e;
    double sA = 0, sB = 0;          // the timbres' inharmonic exponents (for a commit made from the plan)
    bool harm[2][HARM_SLOT_MAX] = {};   // 25b: which harmonics play at A and at B (index n - 1): what REVOICE finds its stand-ins among
};

inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }

// the fade gain of an entry at t (0..1)
inline float entryGain(const Entry& en, float t) {
    switch (en.kind) {
    case A_LIN:
    case B_LIN: return en.ga + (en.gb - en.ga) * t;
    case A_EP:
    case B_EP: {
        float x;
        if (en.len > 1e-6f) x = std::min(1.f, std::max(0.f, (t - en.u0) / en.len));
        else x = t >= en.u0 ? 1.f : 0.f;   // 0 % fade length: a switch at its own point (agreed: allowed on purpose)
        return en.kind == A_EP ? std::cos(x * 1.5707963f) : std::sin(x * 1.5707963f);
    }
    default: return en.ga + (en.gb - en.ga) * t;
    }
}

// builds the plan from A to B. fadeLen: the inharmonic fade's share of the way (0..1); seed: the way's own random
// fade starts (the same way always fades the same)
// a voice plays at most MAX_SINES sines and MAX_BANDS noise bands (synth.h). Fix (05c): which ones is decided here,
// on the main thread, by their own level (the louder of their two ends): the loudest are kept. Until 05c the voice
// gave its oscillators first come, first served in the plan's order, so once a sound held more tones than that, new
// tones (the newest ids, last in the order) never sounded, even loud ones, and pruning only helped once the sound was
// back under the limit.
constexpr int MAX_SINES = 256;   // HAND-PICKED (04a): sines a voice plays at most
constexpr int MAX_BANDS = 48;    // HAND-PICKED (04a): noise bands a voice plays at most
inline void keepLoudest(Plan& p) {
    std::vector<std::pair<float, int>> sines, bands;
    for (int i = 0; i < (int)p.e.size(); i++) {
        const Entry& en = p.e[i];
        const float lv = en.key == 1 ? 1e9f : std::max(en.dbA, en.dbB);   // (the fundamental always plays)
        (en.layer == NOISE ? bands : sines).push_back({lv, i});
    }
    auto keep = [&](std::vector<std::pair<float, int>>& v, int n) {
        if ((int)v.size() <= n) return;
        std::nth_element(v.begin(), v.begin() + n, v.end(), [](const std::pair<float, int>& a, const std::pair<float, int>& b) { return a.first > b.first; });
        for (size_t j = (size_t)n; j < v.size(); j++) p.e[v[j].second].keep = false;
    };
    keep(sines, MAX_SINES);
    keep(bands, MAX_BANDS);
    for (const Entry& en : p.e) {
        const int n = en.layer == HARM && en.keep ? (int)std::lround(en.ratio) : 0;
        if (n < 1 || n > HARM_SLOT_MAX) continue;
        if (en.idA) p.harm[0][n - 1] = true;
        if (en.idB) p.harm[1][n - 1] = true;
    }
}

inline Plan buildPlan(const Timbre& A, const Timbre& B, PlanKind kind, double fadeLen, uint32_t seed) {
    Plan p;
    p.sA = A.s; p.sB = B.s;
    auto make = [&](const Block* a, const Block* b, uint8_t k) {
        Entry en;
        const Block* any = a ? a : b;
        en.layer = any->layer; en.kind = k;
        if (k == A_LIN) en.gb = 0;
        if (k == B_LIN) en.ga = 0;
        en.idA = a ? a->id : 0; en.idB = b ? b->id : 0;
        en.key = a ? a->id : b->id;
        en.ratio = (float)any->ratio;
        en.lr = (float)std::log2(std::max(1e-6, any->ratio));
        en.centsA = (float)(a ? a->cents : b->cents); en.centsB = (float)(b ? b->cents : a->cents);
        en.dbA = (float)(a ? a->db : b->db); en.dbB = (float)(b ? b->db : a->db);
        en.wA = (float)(a ? a->width : b->width); en.wB = (float)(b ? b->width : a->width);
        if (k == A_EP || k == B_EP) {
            en.len = (float)fadeLen;
            en.u0 = (float)(hash01(en.key, seed) * (1 - fadeLen));
        }
        p.e.push_back(en);
    };
    std::vector<char> usedB(B.blocks.size(), 0);
    std::vector<const Block*> leftA;
    for (const Block& a : A.blocks) {
        bool found = false;
        for (size_t j = 0; j < B.blocks.size(); j++) if (!usedB[j] && B.blocks[j].id == a.id) {
            make(&a, &B.blocks[j], BOTH); usedB[j] = 1; found = true; break;
        }
        if (!found) leftA.push_back(&a);
    }
    std::vector<const Block*> leftB;
    for (size_t j = 0; j < B.blocks.size(); j++) if (!usedB[j]) leftB.push_back(&B.blocks[j]);
    if (kind == ROAD) {
        // harmonic and noise: paired within a slot by their order in cents
        for (int layer : {(int)HARM, (int)NOISE}) for (int slot = 1; slot <= HARM_SLOT_MAX; slot++) {
            std::vector<const Block*> a, b;
            for (const Block* x : leftA) if (x->layer == layer && x->slot == slot) a.push_back(x);
            for (const Block* x : leftB) if (x->layer == layer && x->slot == slot) b.push_back(x);
            if (a.empty() || b.empty()) continue;
            auto byCents = [](const Block* x, const Block* y) { return x->cents < y->cents; };
            std::sort(a.begin(), a.end(), byCents); std::sort(b.begin(), b.end(), byCents);
            const size_t n = std::min(a.size(), b.size());
            for (size_t i = 0; i < n; i++) {
                make(a[i], b[i], BOTH);
                leftA.erase(std::find(leftA.begin(), leftA.end(), a[i]));
                leftB.erase(std::find(leftB.begin(), leftB.end(), b[i]));
            }
        }
    }
    for (const Block* a : leftA) make(a, nullptr, kind == ROAD && a->layer == INH ? A_EP : A_LIN);
    for (const Block* b : leftB) make(nullptr, b, kind == ROAD && b->layer == INH ? B_EP : B_LIN);
    keepLoudest(p);
    return p;
}

// the timbre heard at t, made permanent (a commit). Blocks faded to (almost) nothing are dropped. A block keeps A's
// id where it has one, so the oscillators (and its wobble) carry on across the commit.
inline Timbre materialise(const Plan& p, double t, const Timbre& A, const Timbre& B) {
    Timbre out;
    out.s = t < 0.5 ? (A.s > 0 ? A.s : B.s) : (B.s > 0 ? B.s : A.s);
    const float tf = (float)t;
    for (const Entry& en : p.e) {
        const float gain = entryGain(en, tf);
        if (gain < 1e-3f) continue;   // HAND-PICKED: -60 dB of fade = gone
        Block b;
        b.id = en.key;
        const Block* src = en.idA ? A.find(en.idA) : B.find(en.idB);
        b.layer = (Layer)en.layer;
        b.slot = src ? src->slot : 1;
        b.ratio = src ? src->ratio : en.ratio;
        b.cents = lerpf(en.centsA, en.centsB, tf);
        b.db = lerpf(en.dbA, en.dbB, tf) + 20 * std::log10(gain);
        b.width = lerpf(en.wA, en.wB, tf);
        if (b.id == 1) out.blocks.insert(out.blocks.begin(), b); else out.blocks.push_back(b);
    }
    if (out.blocks.empty() || out.blocks[0].id != 1) out.blocks.insert(out.blocks.begin(), fundamental());
    return out;
}

// ------------------------------------------------------------------------------------------------ movement
struct MEntry {
    uint32_t id = 0, seed = 1;
    float cA = 0, cB = 0, dA = 0, dB = 0, tA = 0.2f, tB = 0.2f, swell = 1;
    float d2A = 0, d2B = 0, swell2 = 1;   // 09a: the AMP line's second drift (its depth glides; rate and curve of its moving side)
    uint32_t seed2 = 1;
    // (CPU, 25b) made with the plan, on the main thread, so a note's first block need not: its swell's own offset (turns; its
    // cos and sin), the second drift's, and which of the four shared swells it runs on (4: its own rate)
    float off = 0, co = 1, so = 0, off2 = 0;
    int si = 4;
    void prepare() {
        const double o = hash01(seed, 77);
        off = (float)o; co = (float)std::cos(2 * 3.14159265358979323846 * o); so = (float)std::sin(2 * 3.14159265358979323846 * o);
        off2 = (float)hash01(seed2, 77);
        si = 4;
        for (int i = 0; i < 4; i++) if (swell == (float)SWELLS[i]) si = i;
    }
};
struct MovePlan { std::vector<MEntry> e; float gA = 0, gB = 0; };   // sorted by id; gA, gB: "together" (glue, 05a)

// (two different curves for one tone: keep A's; a wave keeps the seed, so this is rare)
inline uint32_t t0Seed(const Wob* a, const Wob*) { return a->seed; }

inline MovePlan buildMovePlan(const MoveState& A, const MoveState& B) {
    MovePlan p;
    p.gA = (float)A.together; p.gB = (float)B.together;
    size_t i = 0, j = 0;
    while (i < A.w.size() || j < B.w.size()) {
        const Wob* a = i < A.w.size() ? &A.w[i] : nullptr;
        const Wob* b = j < B.w.size() ? &B.w[j] : nullptr;
        if (a && b && a->id != b->id) { if (a->id < b->id) b = nullptr; else a = nullptr; }
        MEntry m;
        const Wob* any = a ? a : b;
        // a tone that starts (stops) wobbling has the speed and the curve of its moving side: only its depth glides
        // (25b: of the side its first drift is on: after a RE-BLEND a tone may drift on the second alone)
        auto first = [](const Wob* w) { return w && (w->cents > 1e-6 || w->db > 1e-6); };
        const Wob* look = first(a) || !b || !a ? (a ? a : b) : (first(b) ? b : a);
        m.id = any->id; m.seed = look->seed; m.swell = (float)look->swell;
        m.cA = a ? (float)a->cents : 0; m.dA = a ? (float)a->db : 0;
        m.cB = b ? (float)b->cents : 0; m.dB = b ? (float)b->db : 0;
        m.tA = (float)((a && a->moving()) ? a->turn : look->turn);
        m.tB = (float)((b && b->moving()) ? b->turn : look->turn);
        if (first(a) && first(b) && a->seed != b->seed) m.seed = t0Seed(a, b);
        {   // 09a: the second drift, the same way (the rate and curve of the side where it drifts)
            const Wob* l2 = (a && a->db2 > 1e-6) || !b || b->db2 <= 1e-6 ? (a ? a : b) : b;
            m.d2A = a ? (float)a->db2 : 0; m.d2B = b ? (float)b->db2 : 0;
            m.swell2 = (float)l2->swell2; m.seed2 = l2->seed2;
        }
        m.prepare();
        p.e.push_back(m);
        if (a) i++;
        if (b) j++;
    }
    return p;
}
inline const MEntry* findMove(const MovePlan& p, uint32_t id) {
    size_t lo = 0, hi = p.e.size();
    while (lo < hi) { const size_t m = (lo + hi) / 2; if (p.e[m].id < id) lo = m + 1; else hi = m; }
    return lo < p.e.size() && p.e[lo].id == id ? &p.e[lo] : nullptr;
}

inline MoveState materialiseMove(const MovePlan& p, double t) {
    MoveState out;
    const float tf = (float)t;
    out.together = lerpf(p.gA, p.gB, tf);
    for (const MEntry& m : p.e) {
        Wob w;
        w.id = m.id; w.seed = m.seed; w.swell = m.swell;
        w.cents = lerpf(m.cA, m.cB, tf); w.db = lerpf(m.dA, m.dB, tf);
        w.turn = m.tA * std::pow(m.tB / m.tA, tf);
        w.db2 = lerpf(m.d2A, m.d2B, tf); w.swell2 = m.swell2; w.seed2 = m.seed2;
        if (w.db2 < 0.01) w.db2 = 0;
        if (w.cents < 0.05 && w.db < 0.01 && w.db2 < 0.01) continue;   // HAND-PICKED: under 0.05 cents and 0.01 dB = still
        out.w.push_back(w);
    }
    return out;
}

}  // namespace sh
