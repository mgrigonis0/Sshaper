// Sshaper: the sound model (RULES.md "Every block" .. "Groups"): a timbre is a list of blocks (harmonic sines,
// inharmonic sines, noise bands) plus movement groups, and the rolls that build it. Main thread only (allocates).
//
// Numbers: every rule is from shaper/timbre-test/RULES.md. "Agreed" ones are marked so; the rest are RULES.md's
// placeholders (hand-picked for the listening tests) or new hand-picked ones marked HAND-PICKED with a one-line why.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace sh {

constexpr double kPi = 3.14159265358979323846;

// ------------------------------------------------------------------------------------------------ random numbers
struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed = 0x9E3779B97F4A7C15ull) : s(seed ? seed : 1) {}
    uint64_t next() { s ^= s >> 12; s ^= s << 25; s ^= s >> 27; return s * 0x2545F4914F6CDD1Dull; }
    double uni() { return (next() >> 11) * (1.0 / 9007199254740992.0); }      // [0, 1)
    double range(double a, double b) { return a + (b - a) * uni(); }
    int irange(int a, int b) { return a + (int)(uni() * (b - a + 1)); }        // a..b inclusive
    double logRange(double a, double b) { return a * std::pow(b / a, uni()); }
};

inline double hash01(uint32_t a, uint32_t b) {   // a fixed number in [0, 1) for a pair (a block's own fade start)
    uint64_t x = ((uint64_t)a << 32) ^ b ^ 0x9E3779B97F4A7C15ull;
    x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33;
    return (x >> 11) * (1.0 / 9007199254740992.0);
}

// ------------------------------------------------------------------------------------------------ the data
enum Layer : uint8_t { HARM = 0, INH = 1, NOISE = 2 };

struct Member { uint32_t group; double strength; };   // a block follows a group by this much (0..1)

struct Block {
    uint32_t id = 0;
    Layer layer = HARM;
    int slot = 1;          // harmonic / noise: the slot n (ratio n); inharmonic: n of n^s
    double ratio = 1;      // the frequency over the note's (harmonic and noise: slot; inharmonic: n^s)
    double cents = 0;      // offset
    double db = 0;         // level; the fundamental is 0 dB
    double width = 0;      // noise only: the share (0..1) of the width guard at the band's centre
    std::vector<Member> mem;
    double strengthIn(uint32_t g) const { for (const Member& m : mem) if (m.group == g) return m.strength; return 0; }
};

struct Group {
    uint32_t id = 0;
    double cents = 20;     // pitch movement, +- cents (0: none)
    double db = 0;         // amplitude movement, +- dB (0: none)
    double turn = 0.2;     // seconds between changes of direction
    uint32_t seed = 1;     // its own fixed random curve
};

struct Timbre {
    std::vector<Block> blocks;   // blocks[0] is the fundamental, always
    std::vector<Group> groups;
    double s = 0;                // the inharmonic exponent new inharmonic rolls use (0 = not rolled yet)
    const Block* find(uint32_t id) const { for (const Block& b : blocks) if (b.id == id) return &b; return nullptr; }
    const Group* group(uint32_t id) const { for (const Group& g : groups) if (g.id == id) return &g; return nullptr; }
    int count() const { return (int)blocks.size(); }
};

// ------------------------------------------------------------------------------------------------ the rules' numbers
constexpr double REF_HZ = 110;              // RULES.md: the test note A2; guards in Hz are judged at this note
constexpr int HARM_SLOT_MAX = 128;          // agreed (12-03, round 3): slots up to 128 (was 16: nothing above 523 Hz on C1),
                                            // picked evenly per octave; slots above hearing are skipped when played
constexpr double OFFSET_CENTS = 20;         // agreed: +-20 cents
constexpr double BEAT_HZ = 6;               // agreed: sines in one slot at most 6 Hz apart
constexpr double HARM_SPAN_DB = 60;         // placeholder: harmonic levels 0 to -60 dB
constexpr double DOMINANCE_DB = 1;          // HAND-PICKED: "no other sine reaches the fundamental" as a 1 dB margin
constexpr double INH_BELOW_DB = 24, INH_SPAN_DB = 48;   // placeholder: ceiling 24 dB under the harmonic total, 48 dB span
constexpr double INH_SKIP_CENTS = 40;       // placeholder: inharmonic slots this close to a whole ratio are skipped
constexpr double INH_TOP_HZ = 20000;        // placeholder: slots up to 20 kHz
constexpr double NOISE_TOP_DB = -12, NOISE_SPAN_DB = 60;   // agreed-as-placeholder: noise levels -12 to -72 dB
constexpr double TENSION_GAIN = 10, TENSION_EASE = 0.05;   // placeholder: +10 x added power, -0.05 a roll
constexpr double FLOOR_TOP = 2, FLOOR_S = 0.3;             // placeholder: floor = 2 (1 - e^(-S/0.3))
constexpr double LAYER_ODDS[3] = {0.35, 0.45, 0.20};       // HAND-PICKED: the test counts' middles (27 : 60 : 20)
constexpr double PITCH_LO = 20, PITCH_HI = 100;  // agreed (user 12-03, round 2): pitch +-20..100 cents (was 15..40: unheard)
constexpr double AMP_LO = 3, AMP_HI = 12;        // agreed: amplitude groups +-3..12 dB
constexpr double TURN_LO = 0.05, TURN_HI = 0.4;  // agreed: direction changes every 0.05-0.4 s
constexpr int GROUPS_LO = 1, GROUPS_HI = 7;      // agreed: 1-7 groups
constexpr double UNGROUPED = 0.5;                // placeholder: a block is ungrouped with chance 1/2
constexpr double MEMBER_LO = 0.3, MEMBER_HI = 1; // placeholder (road demo): member strength 0.3-1
constexpr double WIDTH_LO = 0.15;                // HAND-PICKED: noise widths 15-100 % of the guard (no hairline bands)
constexpr int MAX_GROUPS = 48;                   // agreed (12-04, round 3): room for 48 groups (was 12: movement stopped growing)
// movement crowding (agreed 12-04): crowding = groups / MAX_GROUPS. A movement + item starts a new group with chance
// NEW_GROUP_ODDS x (1 - crowding); a block it pulls into an existing group widens that group: ranges x (1 + 0.3 x
// crowding), turns x (1 - 0.2 x crowding), up to the ceilings
constexpr double WIDEN_RANGE = 0.3, WIDEN_TURN = 0.2;          // agreed (12-04)
constexpr double PITCH_CEIL = 600, AMP_CEIL = 24, TURN_FLOOR = 0.02;   // agreed (12-04): +-600 cents, +-24 dB, 0.02 s

inline double noiseMaxWidth(double centreHz) { return std::min(25 + 0.108 * centreHz, 1000.0); }   // agreed guard
inline double maxGapCents(double slotHz) { return std::min(2 * OFFSET_CENTS, 1731.0 * BEAT_HZ / slotHz); }   // agreed

// ------------------------------------------------------------------------------------------------ ids
struct Ids { uint32_t next = 2; uint32_t take() { return next++; } };   // 1 is every timbre's fundamental

inline Block fundamental() { Block b; b.id = 1; b.layer = HARM; b.slot = 1; b.ratio = 1; b.cents = 0; b.db = 0; return b; }

// ------------------------------------------------------------------------------------------------ rolling
// Rolls new blocks onto a timbre, each roll seeing what the earlier ones left (RULES.md "Every block"): per-layer
// tension, levels rolled as a depth below the layer's ceiling with odds ~ depth^(1+T).
class Roller {
public:
    // tension = false (agreed 12-03 for the sound circle's add): every roll's level is rolled fresh in the layer's
    // range, no roll is pushed quieter by the ones before it
    Roller(Timbre& t, Rng& r, Ids& ids, bool tension = true) : t_(t), r_(r), ids_(ids), tension_(tension) {
        for (int l = 0; l < 3; l++) { S_[l] = 0; }
        for (size_t i = 1; i < t.blocks.size(); i++) S_[t.blocks[i].layer] += std::pow(10.0, t.blocks[i].db / 10);
        for (int l = 0; l < 3; l++) T_[l] = tension_ ? floorOf(S_[l]) : 0;
        if (t_.s <= 0) t_.s = rollS();
    }

    // one roll in a random layer; false when it found no room (the roll is dropped, as RULES.md says)
    bool roll() {
        const double u = r_.uni();
        const int layer = u < LAYER_ODDS[0] ? HARM : (u < LAYER_ODDS[0] + LAYER_ODDS[1] ? INH : NOISE);
        Block b;
        bool ok = layer == HARM ? harm(b) : (layer == INH ? inh(b) : noise(b));
        if (!ok) return false;
        b.id = ids_.take();
        joinMaybe(b);
        const double p = std::pow(10.0, b.db / 10);
        S_[layer] += p;
        if (tension_) T_[layer] = std::max(floorOf(S_[layer]), T_[layer] + TENSION_GAIN * p - TENSION_EASE);
        t_.blocks.push_back(b);
        return true;
    }

    // a new block joins one random group by chance (RULES.md: ungrouped with chance 1/2)
    void joinMaybe(Block& b) {
        if (t_.groups.empty() || r_.uni() < UNGROUPED) return;
        const Group& g = t_.groups[r_.irange(0, (int)t_.groups.size() - 1)];
        b.mem.push_back({g.id, r_.range(MEMBER_LO, MEMBER_HI)});
    }

    static Group rollGroup(Rng& r, uint32_t id) {
        Group g;
        g.id = id;
        if (r.uni() < 0.5) g.cents = r.range(PITCH_LO, PITCH_HI), g.db = 0;   // placeholder: pitch or amplitude 50/50
        else g.cents = 0, g.db = r.range(AMP_LO, AMP_HI);
        g.turn = r.logRange(TURN_LO, TURN_HI);
        g.seed = (uint32_t)(r.next() >> 32) | 1u;
        return g;
    }
    // a group that moves both pitch and amplitude (agreed 12-03: the movement circle's + makes these)
    static Group rollBoth(Rng& r, uint32_t id) {
        Group g = rollGroup(r, id);
        g.cents = r.range(PITCH_LO, PITCH_HI);
        g.db = r.range(AMP_LO, AMP_HI);
        return g;
    }

private:
    Timbre& t_;
    Rng& r_;
    Ids& ids_;
    bool tension_;
    double S_[3], T_[3];

    // a slot from lo..hi with every octave equally likely (agreed 12-03, round 3: highs don't take over)
    int slotPick(int lo, int hi) {
        const double a = std::log2((double)lo), b = std::log2((double)hi + 1);
        return std::max(lo, std::min(hi, (int)std::floor(std::pow(2.0, a + (b - a) * r_.uni()))));
    }
    static double floorOf(double S) { return FLOOR_TOP * (1 - std::exp(-S / FLOOR_S)); }
    double rollS() { return r_.uni() < 0.2 ? r_.range(0.7, 0.9) : r_.range(1.1, 2.2); }   // placeholder ranges;
    // HAND-PICKED 0.2: the two ranges in proportion to their widths (0.2 : 1.1)
    double depth(int layer, double span) { return span * std::pow(r_.uni(), 1.0 / (2.0 + T_[layer])); }   // pdf ~ d^(1+T)

    // whole-cent offset with the same-cent and beat guards against the sines already in this slot
    bool offset(Layer layer, int slot, double ratio, double& cents) {
        const double gap = maxGapCents(ratio * REF_HZ);
        for (int tries = 0; tries < 8; tries++) {
            const double c = (double)r_.irange(-(int)OFFSET_CENTS, (int)OFFSET_CENTS);
            double lo = c, hi = c;
            bool clash = false;
            for (const Block& o : t_.blocks) {
                if (o.layer != layer || o.slot != slot) continue;
                if (std::fabs(o.cents - c) < 0.5) { clash = true; break; }
                lo = std::min(lo, o.cents); hi = std::max(hi, o.cents);
            }
            if (!clash && hi - lo <= gap) { cents = c; return true; }
        }
        return false;
    }
    bool harm(Block& b) {
        b.layer = HARM;
        b.slot = slotPick(2, HARM_SLOT_MAX);
        b.ratio = b.slot;
        if (!offset(HARM, b.slot, b.ratio, b.cents)) return false;
        b.db = std::min(-DOMINANCE_DB, -depth(HARM, HARM_SPAN_DB));
        return true;
    }
    bool inh(Block& b) {
        b.layer = INH;
        std::vector<int> ok;
        for (int n = 2; n < 400; n++) {
            const double ratio = std::pow((double)n, t_.s);
            if (ratio * REF_HZ > INH_TOP_HZ) break;
            const double toWhole = 1200 * std::fabs(std::log2(ratio / std::round(ratio)));
            if (toWhole >= INH_SKIP_CENTS) ok.push_back(n);
        }
        if (ok.empty()) return false;
        b.slot = ok[r_.irange(0, (int)ok.size() - 1)];
        b.ratio = std::pow((double)b.slot, t_.s);
        if (!offset(INH, b.slot, b.ratio, b.cents)) return false;
        double harmPower = 0;
        for (const Block& o : t_.blocks) if (o.layer == HARM) harmPower += std::pow(10.0, o.db / 10);
        const double ceiling = 10 * std::log10(std::max(harmPower, 1e-12)) - INH_BELOW_DB;   // agreed: follows the harmonic total
        b.db = std::min(-DOMINANCE_DB, ceiling - depth(INH, INH_SPAN_DB));
        return true;
    }
    bool noise(Block& b) {
        b.layer = NOISE;
        b.slot = slotPick(1, HARM_SLOT_MAX);   // agreed: centred on harmonic slots (1-128 from round 3, evenly per octave)
        b.ratio = b.slot;
        if (!offset(NOISE, b.slot, b.ratio, b.cents)) return false;
        b.width = r_.range(WIDTH_LO, 1.0);
        b.db = NOISE_TOP_DB - depth(NOISE, NOISE_SPAN_DB);
        return true;
    }
};

// a fresh timbre: the fundamental, 1-7 groups, then `rolls` rolls in order (blocks keep their roll order)
inline Timbre rollTimbre(Rng& r, Ids& ids, int rolls) {
    Timbre t;
    t.blocks.push_back(fundamental());
    const int ng = r.irange(GROUPS_LO, GROUPS_HI);
    for (int i = 0; i < ng; i++) t.groups.push_back(Roller::rollGroup(r, ids.take()));
    Roller ro(t, r, ids);
    ro.joinMaybe(t.blocks[0]);   // any block, the fundamental included, may join a group
    for (int i = 0; i < rolls; i++) ro.roll();
    return t;
}

}  // namespace sh
