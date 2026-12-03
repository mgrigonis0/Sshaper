// Sshaper: a plan is the way from one timbre (A) to another (B), compiled once on the main thread so that the audio
// thread can play any point t (0 = A, 1 = B) without allocating. Two kinds:
//   ROAD    RULES.md "Roads": blocks with the same id glide (level in dB, cents, noise width); left-over harmonic and
//           noise blocks are paired within a slot by their order in cents and glide; the rest fade, amplitude
//           linear in t; left-over inharmonic sines fade equal-power (cos / sin), each over its own share of the
//           way ("Inharmonic fade length"), starting at a fixed random point.
//   LINEAR  the circles' prune and add (and the movement circle): every block that is in only one side fades,
//           amplitude linear in t (the strength), the rest glide.
// Groups: a group in both glides its range (linear) and turn time (on a log scale); a member's strength glides
// from its strength at A to the one at B (0 where it does not follow), so blocks ease in and out of groups.
#pragma once
#include "model.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace sh {

constexpr int PG = MAX_GROUPS * 2;   // groups a plan can hold (A's and B's together)

enum EntryKind : uint8_t { BOTH = 0, A_LIN, B_LIN, A_EP, B_EP };
enum PlanKind : uint8_t { ROAD = 0, LINEAR = 1 };

struct Entry {
    uint8_t layer = HARM, kind = BOTH;
    uint32_t key = 0;               // the sounding block's identity for the oscillators (A's id where A has it)
    uint32_t idA = 0, idB = 0;
    float ratio = 1;
    float centsA = 0, centsB = 0, dbA = 0, dbB = 0, wA = 0, wB = 0;
    float u0 = 0, len = 0;          // equal-power fades: where on the way this block's fade starts, and its share
    float mA[PG], mB[PG];           // strength in each plan group, at A and at B
};

struct PGroup {
    uint32_t id = 0;
    float centsA = 0, centsB = 0, dbA = 0, dbB = 0, turnA = 0.2f, turnB = 0.2f;   // movement ranges, +-
    uint32_t seed = 1;
};

struct Plan {
    std::vector<Entry> e;
    std::vector<PGroup> g;
    double sA = 0, sB = 0;          // the timbres' inharmonic exponents (for a commit made from the plan)
};

// what a plan sounds like at t, per block (no movement yet): the audio thread's view
struct Sounding {
    uint32_t key;
    uint8_t layer;
    float ratio, cents, db, gain, width;   // gain: the fade (0..1); db: the block's level
    const float *mA, *mB;                  // with t: the strengths
};

inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }

// the fade gain of an entry at t (0..1)
inline float entryGain(const Entry& en, float t) {
    switch (en.kind) {
    case A_LIN: return 1 - t;
    case B_LIN: return t;
    case A_EP:
    case B_EP: {
        float x;
        if (en.len > 1e-6f) x = std::min(1.f, std::max(0.f, (t - en.u0) / en.len));
        else x = t >= en.u0 ? 1.f : 0.f;   // 0 % fade length: a switch at its own point (agreed: allowed on purpose)
        return en.kind == A_EP ? std::cos(x * 1.5707963f) : std::sin(x * 1.5707963f);
    }
    default: return 1;
    }
}

// builds the plan from A to B. fadeLen: the inharmonic fade's share of the way (0..1); seed: the way's own random
// fade starts (the same way always fades the same)
inline Plan buildPlan(const Timbre& A, const Timbre& B, PlanKind kind, double fadeLen, uint32_t seed) {
    Plan p;
    p.sA = A.s; p.sB = B.s;
    // groups: the union by id
    auto addGroup = [&](const Group& g, bool inA) {
        for (PGroup& q : p.g) if (q.id == g.id) {
            if (inA) { q.centsA = (float)g.cents; q.dbA = (float)g.db; q.turnA = (float)g.turn; }
            else { q.centsB = (float)g.cents; q.dbB = (float)g.db; q.turnB = (float)g.turn; }
            return;
        }
        if ((int)p.g.size() >= PG) return;
        PGroup q; q.id = g.id; q.seed = g.seed;
        q.centsA = q.centsB = (float)g.cents; q.dbA = q.dbB = (float)g.db; q.turnA = q.turnB = (float)g.turn;
        p.g.push_back(q);
    };
    for (const Group& g : A.groups) addGroup(g, true);
    for (const Group& g : B.groups) addGroup(g, false);
    auto gi = [&](uint32_t id) { for (size_t i = 0; i < p.g.size(); i++) if (p.g[i].id == id) return (int)i; return -1; };
    auto fillMem = [&](float* m, const Block* b) {
        for (int i = 0; i < PG; i++) m[i] = 0;
        if (!b) return;
        for (const Member& mm : b->mem) { const int i = gi(mm.group); if (i >= 0) m[i] = (float)mm.strength; }
    };
    auto make = [&](const Block* a, const Block* b, uint8_t k) {
        Entry en;
        const Block* any = a ? a : b;
        en.layer = any->layer; en.kind = k;
        en.idA = a ? a->id : 0; en.idB = b ? b->id : 0;
        en.key = a ? a->id : b->id;
        en.ratio = (float)any->ratio;
        en.centsA = (float)(a ? a->cents : b->cents); en.centsB = (float)(b ? b->cents : a->cents);
        en.dbA = (float)(a ? a->db : b->db); en.dbB = (float)(b ? b->db : a->db);
        en.wA = (float)(a ? a->width : b->width); en.wB = (float)(b ? b->width : a->width);
        fillMem(en.mA, a); fillMem(en.mB, b);
        if (k == A_LIN || k == A_EP) for (int i = 0; i < PG; i++) en.mB[i] = en.mA[i];   // a fading block keeps its groups
        if (k == B_LIN || k == B_EP) for (int i = 0; i < PG; i++) en.mA[i] = en.mB[i];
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
        for (int layer : {(int)HARM, (int)NOISE}) for (int slot = 1; slot <= 64; slot++) {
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
    return p;
}

// the timbre heard at t, made permanent (a commit). Blocks faded to (almost) nothing are dropped, as are groups no
// block follows any more. A block keeps A's id where it has one, so the oscillators carry on across the commit.
inline Timbre materialise(const Plan& p, double t, const Timbre& A, const Timbre& B) {
    Timbre out;
    out.s = t < 0.5 ? (A.s > 0 ? A.s : B.s) : (B.s > 0 ? B.s : A.s);
    const float tf = (float)t;
    std::vector<char> groupUsed(p.g.size(), 0);
    for (const Entry& en : p.e) {
        const float gain = entryGain(en, tf);
        if (gain < 1e-3f) continue;   // HAND-PICKED: -60 dB of fade = gone
        Block b;
        b.id = en.key;
        const Block* src = en.idA ? A.find(en.idA) : B.find(en.idB);
        b.layer = (Layer)en.layer;
        b.slot = src ? src->slot : 1;
        b.ratio = en.ratio;
        b.cents = lerpf(en.centsA, en.centsB, tf);
        b.db = lerpf(en.dbA, en.dbB, tf) + 20 * std::log10(gain);
        b.width = lerpf(en.wA, en.wB, tf);
        for (size_t i = 0; i < p.g.size(); i++) {
            const float m = lerpf(en.mA[i], en.mB[i], tf);
            if (m >= 0.02f) { b.mem.push_back({p.g[i].id, m}); groupUsed[i] = 1; }   // HAND-PICKED: under 2 % = not following
        }
        if (b.id == 1) out.blocks.insert(out.blocks.begin(), b); else out.blocks.push_back(b);
    }
    if (out.blocks.empty() || out.blocks[0].id != 1) out.blocks.insert(out.blocks.begin(), fundamental());
    for (size_t i = 0; i < p.g.size(); i++) {
        if (!groupUsed[i]) continue;
        const PGroup& q = p.g[i];
        Group g;
        g.id = q.id; g.seed = q.seed;
        g.cents = lerpf(q.centsA, q.centsB, tf);
        g.db = lerpf(q.dbA, q.dbB, tf);
        g.turn = q.turnA * std::pow(q.turnB / q.turnA, tf);
        out.groups.push_back(g);
    }
    return out;
}

}  // namespace sh
