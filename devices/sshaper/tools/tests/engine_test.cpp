// Sshaper: offline engine tests (the regression gate: run after every change to the sound or the model).
//   g++ -std=c++17 -O2 -Wall -Wextra -o engine_test devices/sshaper/tools/tests/engine_test.cpp && ./engine_test
#include "../../source/engine/controller.h"

#pragma GCC diagnostic ignored "-Wmismatched-new-delete"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <vector>

// counting allocations (the audio thread must make none)
static long g_allocs = 0;
static bool g_count = false;
void* operator new(std::size_t n) { if (g_count) g_allocs++; void* p = std::malloc(n ? n : 1); if (!p) throw std::bad_alloc(); return p; }
void* operator new[](std::size_t n) { if (g_count) g_allocs++; void* p = std::malloc(n ? n : 1); if (!p) throw std::bad_alloc(); return p; }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }

using namespace sh;

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; std::printf("FAIL %s:%d: ", __FILE__, __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

constexpr double SR = 48000;

struct Run {
    Controller c;
    std::vector<float> out;
    explicit Run(uint64_t seed) : c(seed) { c.engine.prepare(SR); }
    void play(double seconds) {
        const int n = (int)(seconds * SR);
        float L[256], R[256];
        for (int i = 0; i < n; i += 256) {
            const int m = std::min(256, n - i);
            g_count = true;
            c.engine.process(L, R, m);
            g_count = false;
            out.insert(out.end(), L, L + m);
            c.collect();
        }
    }
};

static double peakOf(const std::vector<float>& x, size_t a = 0, size_t b = (size_t)-1) {
    double p = 0; b = std::min(b, x.size());
    for (size_t i = a; i < b; i++) p = std::max(p, (double)std::fabs(x[i]));
    return p;
}
static bool finite(const std::vector<float>& x) { for (float v : x) if (!std::isfinite(v)) return false; return true; }

// the biggest jump of the second difference, against the signal's own typical second difference (a click shows as
// a lone spike). Valid on low tones only (RULEBOOK).
static double clickRatio(const std::vector<float>& x, size_t a, size_t b) {
    std::vector<double> d;
    for (size_t i = a + 2; i < b && i < x.size(); i++) d.push_back(std::fabs(x[i] - 2 * x[i - 1] + x[i - 2]));
    if (d.empty()) return 0;
    std::vector<double> s = d;
    std::nth_element(s.begin(), s.begin() + s.size() * 99 / 100, s.end());
    const double p99 = s[s.size() * 99 / 100];
    double mx = 0; for (double v : d) mx = std::max(mx, v);
    return mx / std::max(p99, 1e-9);
}

static void writeWav(const char* path, const std::vector<float>& x) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return;
    const uint32_t n = (uint32_t)x.size(), sr = (uint32_t)SR, bytes = n * 4;
    auto u32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
    auto u16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
    std::fwrite("RIFF", 1, 4, f); u32(36 + bytes); std::fwrite("WAVEfmt ", 1, 8, f);
    u32(16); u16(1); u16(2); u32(sr); u32(sr * 4); u16(4); u16(16);
    std::fwrite("data", 1, 4, f); u32(bytes);
    for (float v : x) { const int16_t s = (int16_t)std::lrint(std::max(-1.f, std::min(1.f, v)) * 32767); std::fwrite(&s, 2, 1, f); std::fwrite(&s, 2, 1, f); }
    std::fclose(f);
}

// ------------------------------------------------------------------------------------------------ the model
static void testModel() {
    for (uint64_t seed = 1; seed <= 40; seed++) {
        Brain b(seed);
        const Timbre& t = b.commit(0);
        CHECK(t.blocks[0].id == 1 && t.blocks[0].db == 0, "the fundamental leads (seed %llu)", (unsigned long long)seed);
        CHECK(t.count() >= 1 && t.count() <= 1 + START_HI, "a simple start: %d blocks", t.count());
        CHECK(!t.groups.empty() && (int)t.groups.size() <= GROUPS_HI, "1-7 groups: %d", (int)t.groups.size());
        for (size_t i = 1; i < t.blocks.size(); i++) {
            const Block& x = t.blocks[i];
            if (x.layer != NOISE) CHECK(x.db <= -DOMINANCE_DB + 1e-9, "a sine at %.1f dB reaches the fundamental", x.db);
            CHECK(std::fabs(x.cents) <= OFFSET_CENTS, "offset %.0f", x.cents);
        }
        // beat guard and same-cent rule over a big timbre
        Rng r(seed); Ids ids;
        Timbre big = rollTimbre(r, ids, 200);
        for (const Block& x : big.blocks) for (const Block& y : big.blocks) {
            if (&x == &y || x.layer != y.layer || x.slot != y.slot) continue;
            CHECK(std::fabs(x.cents - y.cents) >= 0.5, "two sines on one cent");
            CHECK(std::fabs(x.cents - y.cents) <= maxGapCents(x.ratio * REF_HZ) + 1e-9, "beat guard: %.0f cents apart in slot %d", std::fabs(x.cents - y.cents), x.slot);
        }
    }
}

// ------------------------------------------------------------------------------------------------ plans
static void testPlans() {
    Rng r(7); Ids ids;
    Timbre A = rollTimbre(r, ids, 30), B = rollTimbre(r, ids, 30);
    Plan p = buildPlan(A, B, ROAD, 0.4, 3);
    Timbre a = materialise(p, 0, A, B), b = materialise(p, 1, A, B);
    auto power = [](const Timbre& t) { double s = 0; for (const Block& x : t.blocks) s += std::pow(10.0, x.db / 10); return s; };
    CHECK(std::fabs(power(a) - power(A)) < 1e-3 * power(A), "a road at 0 is A (power %.4f vs %.4f)", power(a), power(A));
    CHECK(std::fabs(power(b) - power(B)) < 1e-3 * power(B), "a road at 1 is B (power %.4f vs %.4f)", power(b), power(B));
    // equal power: an A-only and a B-only inharmonic sine with the same start add up to 1 at every point
    Entry ea; ea.kind = A_EP; ea.u0 = 0.2f; ea.len = 0.4f;
    Entry eb = ea; eb.kind = B_EP;
    for (float t = 0; t <= 1; t += 0.05f) {
        const float ga = entryGain(ea, t), gb = entryGain(eb, t);
        CHECK(std::fabs(ga * ga + gb * gb - 1) < 1e-5, "equal power at %.2f", t);
    }
    // 0 % fade length is allowed (a switch)
    ea.len = 0; CHECK(entryGain(ea, 0.19f) == 1 && entryGain(ea, 0.21f) < 1e-6f, "0 %% fade switches at its point");
}

// ------------------------------------------------------------------------------------------------ circles, commits, undo
static void testCircles() {
    Brain b(11);
    const int n0 = b.count();
    const int blocks0 = b.commit(0).count();
    // add, all the way, full strength
    b.pull(SOUND, ADD, 1.0, 1.0);
    CHECK(b.pullK() == b.dealSize(SOUND, ADD), "the right end takes them all");
    CHECK(b.release(), "a release commits");
    CHECK(b.count() == n0 + 1 && b.cursor() == n0, "a commit goes at the end and the cursor follows");
    CHECK(b.commit(n0).count() > blocks0, "add adds (%d -> %d)", blocks0, b.commit(n0).count());
    // prune one at half strength: squared (round 3) = a quarter of the way, so the pruned block is 2.5 dB down
    const Timbre before = b.commit(b.count() - 1);
    b.pull(SOUND, PRUNE, 0.01, 0.5);
    CHECK(b.pullK() == 1, "the left end takes one");
    b.release();
    const Timbre after = b.commit(b.count() - 1);
    int down6 = 0;
    for (const Block& x : before.blocks) { const Block* y = after.find(x.id); if (y && std::fabs((x.db - y->db) - 2.499) < 0.05) down6++; }
    CHECK(down6 == 1 && after.count() == before.count(), "half-strength prune: one block 2.5 dB down (%d)", down6);
    // a release without strength does not commit
    const int n1 = b.count();
    b.pull(SOUND, ADD, 0.5, 0.0);
    CHECK(!b.release() && b.count() == n1, "no strength, no commit");
    // blend all the way: the commit is the rolled timbre
    b.pull(SOUND, ARC2, 1.0, 1.0);
    b.release();
    CHECK(b.commit(b.count() - 1).blocks[0].id == 1, "the fundamental stays first");
    // movement change at full strength: the groups' ranges are new
    const Timbre m0 = b.commit(b.count() - 1);
    if (!m0.groups.empty()) {
        b.pull(MOVE, ARC2, 1.0, 1.0); b.release();
        const Timbre m1 = b.commit(b.count() - 1);
        int changed = 0;
        for (const Group& g : m1.groups) { const Group* o = m0.group(g.id); if (o && std::fabs(o->cents - g.cents) + std::fabs(o->db - g.db) > 1e-6) changed++; }
        CHECK(changed >= 1, "change gives groups a new range");
    }
    // undo removes the last point
    const int n2 = b.count();
    CHECK(b.undo() && b.count() == n2 - 1, "undo removes the last point");
    while (b.undo()) {}
    CHECK(b.count() == 1, "undo stops at the first commit");
    // a commit made from an earlier place goes at the end
    b.pull(SOUND, ADD, 1, 1); b.release(); b.pull(SOUND, ADD, 1, 1); b.release();
    b.setCursor(0.5);
    b.pull(SOUND, ADD, 0.5, 1); b.release();
    CHECK(b.count() == 4 && b.cursor() == 3, "a commit from an earlier place goes at the end");
}

// ------------------------------------------------------------------------------------------------ round 2 (12-03)
static void testRound2() {
    // sound add: 15-60 new blocks a deal (about 35), blend: a far bigger timbre than before
    double adds = 0, blends = 0; int deals = 0;
    for (uint64_t seed = 1; seed <= 40; seed++) { Brain b(seed); adds += b.dealSize(SOUND, ADD); blends += b.dealSize(SOUND, ARC2); deals++; }
    adds /= deals; blends /= deals;
    std::printf("  deals: sound add %.1f blocks on average, blend timbre %.1f blocks\n", adds, blends);
    CHECK(adds > 25 && adds < 45, "sound add about 35 a deal (%.1f)", adds);
    CHECK(blends > 50, "the blend timbre is far bigger than the old 6-40 rolls (%.1f)", blends);
    // movement add: new groups move pitch and amplitude both; a block taken into a group leaves its old one
    {
        Brain b(3);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 1, 1); b.release(); }
        int both = 0, newer = 0, multi = 0;
        for (int k = 0; k < 6; k++) {
            const Timbre t0 = b.commit(b.count() - 1);
            b.pull(MOVE, ADD, 1, 1); b.release();
            const Timbre t1 = b.commit(b.count() - 1);
            for (const Group& g : t1.groups) if (!t0.group(g.id)) { newer++; if (g.cents >= PITCH_LO && g.db >= AMP_LO) both++; }
            for (const Block& x : t1.blocks) if (x.mem.size() > 1) {
                // more than one group only where both memberships carried over untouched from before
                const Block* o = t0.find(x.id);
                if (!o || o->mem.size() < x.mem.size()) multi++;
            }
        }
        CHECK(newer > 0 && both == newer, "every new movement group moves pitch and amplitude (%d of %d)", both, newer);
        CHECK(multi == 0, "a block taken into a group is not kept by its old one (%d)", multi);
    }
    // reroll: a new start sound at the end of the line, undo takes it back; re-deal touches one circle
    {
        Brain b(9);
        b.pull(SOUND, ADD, 1, 1); b.release();
        const int n = b.count(), was = b.commit(n - 1).count();
        b.reroll();
        CHECK(b.count() == 1 && b.cursor() == 0 && b.commit(0).count() <= START_HI + 1, "reroll: a new seed, the line starts over, no commit");
        CHECK(b.undo() && b.count() == n && b.commit(n - 1).count() == was, "undo straight after brings the old line back");
        b.reroll(); b.reroll();
        CHECK(b.count() == 1, "rerolling a lone seed swaps it");
        const int m0 = b.dealSize(MOVE, ADD), m1 = b.dealSize(MOVE, ARC2), m2 = b.dealSize(MOVE, PRUNE);
        const int nr = b.count();
        int soundChanged = 0;
        for (int k = 0; k < 5; k++) { const int s0 = b.dealSize(SOUND, ADD); b.redeal(SOUND); if (b.dealSize(SOUND, ADD) != s0) soundChanged++; }
        CHECK(soundChanged > 0, "re-deal deals the sound circle again");
        CHECK(b.dealSize(MOVE, ADD) == m0 && b.dealSize(MOVE, ARC2) == m1 && b.dealSize(MOVE, PRUNE) == m2, "and leaves the movement circle's deal");
        CHECK(b.count() == nr, "re-deal commits nothing");
    }
}

// ------------------------------------------------------------------------------------------------ movement crowding
static void testCrowding() {
    // many full + commits: past 12 groups, then the ranges widen bit by bit, never past the ceilings
    Brain b(4);
    for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 1, 1); b.release(); }
    int most = 0; double wide0 = 0, wide1 = 0, maxC = 0, maxD = 0, minT = 1;
    auto meanRange = [](const Timbre& t) { double s = 0; int n = 0; for (const Group& g : t.groups) if (g.cents > 0) { s += g.cents; n++; } return n ? s / n : 0.0; };
    for (int k = 0; k < 120; k++) {
        b.pull(MOVE, ADD, 1, 1); b.release();
        const Timbre& t = b.commit(b.count() - 1);
        most = std::max(most, (int)t.groups.size());
        if (k == 20) wide0 = meanRange(t);
        if (k == 119) wide1 = meanRange(t);
        for (const Group& g : t.groups) { maxC = std::max(maxC, g.cents); maxD = std::max(maxD, g.db); minT = std::min(minT, g.turn); }
    }
    std::printf("  crowding: up to %d groups; mean pitch range %.0f -> %.0f cents; widest %.0f cents, %.1f dB, fastest turn %.3f s\n",
                most, wide0, wide1, maxC, maxD, minT);
    CHECK(most > 12 && most <= MAX_GROUPS, "movement grows past 12 groups, up to 48 (%d)", most);
    CHECK(wide1 > wide0 * 1.3, "the ranges widen with use (%.0f -> %.0f)", wide0, wide1);
    CHECK(maxC <= PITCH_CEIL + 1e-3 && maxD <= AMP_CEIL + 1e-4 && minT >= TURN_FLOOR - 1e-6, "never past the ceilings (float rounding aside)");
    // and it still plays: a chord on the crowded sound, finite, no allocation
    Run run(4);
    for (int k = 0; k < 3; k++) { run.c.pull(SOUND, ADD, 1, 1); run.c.release(); }
    for (int k = 0; k < 60; k++) { run.c.pull(MOVE, ADD, 1, 1); run.c.release(); }
    g_allocs = 0;
    for (int n : {36, 43, 48}) run.c.engine.noteOn(n, 100);
    run.play(1.0);
    CHECK(finite(run.out) && peakOf(run.out) <= LIMIT + 1e-4, "a crowded sound plays clean (peak %.3f)", peakOf(run.out));
    CHECK(g_allocs == 0, "the audio thread allocated %ld times", g_allocs);
}

// ------------------------------------------------------------------------------------------------ the fundamental ducks
static void testDuck() {
    // a simple start: no ducking; a rich sound: the fundamental is turned down, at most 12 dB
    Run a(2);
    a.c.engine.noteOn(45, 100); a.play(0.3);
    const float d0 = a.c.engine.voice(0).duck;
    Run b(2);
    for (int k = 0; k < 4; k++) { b.c.pull(SOUND, ADD, 1, 1); b.c.release(); }
    b.c.pull(SOUND, ARC2, 1, 1); b.c.release();
    b.c.setTone(12, 12, 0);
    b.c.engine.noteOn(45, 100); b.play(0.3);
    const float d1 = b.c.engine.voice(0).duck;
    std::printf("  fundamental ducking: simple start %.1f dB, rich sound %.1f dB\n", d0, d1);
    CHECK(d0 > -1.0f, "a simple sound leaves the fundamental (%.1f dB)", d0);
    CHECK(d1 < -3.0f && d1 >= -12.001f, "a rich sound ducks it, at most 12 dB (%.1f dB)", d1);
    CHECK(finite(b.out) && peakOf(b.out) <= LIMIT + 1e-4, "and plays clean");
}

// ------------------------------------------------------------------------------------------------ the TONE dials
static void testTone() {
    // each layer's power against the fundamental's, in a sounding voice (the level keeper scales them all together)
    struct Pw { double inh, top, noise; };
    auto power = [](double inh, double noise, double tilt) {
        Run run(21);
        Controller& c = run.c;
        for (int k = 0; k < 3; k++) { c.pull(SOUND, ADD, 1, 1); c.release(); }
        c.setTone(inh, noise, tilt);
        c.engine.noteOn(45, 100);
        run.play(0.3);
        const Voice& v = c.engine.voice(0);
        const Timbre t = c.brain.at(c.brain.cursor());
        double f = 0, h = 0, hi = 0, n = 0, in = 0;
        for (int i = 0; i < v.ns; i++) {
            const Block* b = t.find(v.skey[i]);
            const double p = (double)v.sampT[i] * v.sampT[i];
            if (v.skey[i] == 1) f = p;
            else if (b && b->layer == HARM) { h += p; if (b->slot >= 8) hi += p; }
            else if (b && b->layer == INH) in += p;
        }
        for (int i = 0; i < v.nn; i++) n += (double)v.nampT[i] * v.nampT[i];
        (void)h;
        return Pw{10 * std::log10(in / f), 10 * std::log10(hi / f), 10 * std::log10(n / f)};
    };
    const Pw p0 = power(0, 0, 0), ph = power(-12, 0, 0), pt = power(0, 0, -3), pn = power(0, -12, 0);
    std::printf("  tone (dB against the fundamental): inharmonic %.1f -> %.1f at -12 dB; slots 8+ %.1f -> %.1f at -3 dB/oct;"
                " noise %.1f -> %.1f at -12 dB\n", p0.inh, ph.inh, p0.top, pt.top, p0.noise, pn.noise);
    CHECK(std::fabs((p0.inh - ph.inh) - 12) < 0.5, "inharmonic -12 dB moves the inharmonic layer 12 dB");
    CHECK(std::fabs(p0.top - ph.top) < 0.05, "and leaves the harmonics");
    CHECK(p0.top - pt.top >= 9 - 0.5, "tilt -3 dB/oct takes slots 8 and up 9 dB or more down");
    CHECK(std::fabs((p0.noise - pn.noise) - 12) < 0.5, "noise -12 dB moves the noise layer 12 dB");
}

// ------------------------------------------------------------------------------------------------ the sound
static void testSound() {
    // a chord through shaping and commits: finite, under full scale, no allocation on the audio thread
    Run run(5);
    Controller& c = run.c;
    for (int k = 0; k < 4; k++) { c.pull(SOUND, ADD, 1, 1); c.release(); }
    g_allocs = 0;
    c.engine.noteOn(48, 100); c.engine.noteOn(55, 100); c.engine.noteOn(60, 100); c.engine.noteOn(63, 100);
    run.play(1.0);
    for (int i = 0; i <= 20; i++) { c.pull(SOUND, ARC2, 0.5, i / 20.0); run.play(0.05); }
    c.release();
    run.play(0.5);
    c.engine.noteOff(48); c.engine.noteOff(55); c.engine.noteOff(60); c.engine.noteOff(63);
    run.play(0.5);
    CHECK(finite(run.out), "finite output");
    CHECK(peakOf(run.out) <= LIMIT + 1e-4, "under the ceiling (peak %.3f)", peakOf(run.out));
    CHECK(peakOf(run.out, 0, (size_t)(0.5 * SR)) > 0.01, "sound while held");
    CHECK(peakOf(run.out, run.out.size() - 2400) < 1e-4, "silence after the release");
    CHECK(g_allocs == 0, "the audio thread allocated %ld times", g_allocs);
    CHECK(c.engine.leaked() == 0, "a plan was not handed back");

    // no sine above the fundamental's undimmed level (the cap); the fundamental itself may be ducked (12-04)
    for (int vi = 0; vi < VOICES; vi++) {
        const Voice& v = c.engine.voice(vi);
        float f = 0; for (int i = 0; i < v.ns; i++) if (v.skey[i] == 1) f = v.sampT[i] / std::pow(10.f, v.duck / 20.f);
        for (int i = 0; i < v.ns; i++) if (v.skey[i] != 1) CHECK(v.sampT[i] <= f * 1.0001f, "a sine above the fundamental's undimmed level");
    }

    // clicks: a low note on and off, a commit while it sounds, a road through the line
    Run low(9);
    Controller& d = low.c;
    for (int k = 0; k < 3; k++) { d.pull(SOUND, ADD, 1, 1); d.release(); }
    d.engine.noteOn(33, 110);   // A1
    low.play(0.6);
    d.pull(SOUND, PRUNE, 1, 1); low.play(0.2); d.release();
    low.play(0.6);
    for (int i = 0; i <= 10; i++) { d.pull(SOUND, ARC2, 0.6, i / 10.0 * 0.7); low.play(0.05); }   // a blend commit part-way
    d.release();
    low.play(0.6);
    d.engine.noteOff(33);
    low.play(0.3);
    // the probe first: a clean low sine reads low, the same sine with a 1 % step reads high
    {
        std::vector<float> x(48000);
        for (size_t i = 0; i < x.size(); i++) x[i] = 0.3f * (float)std::sin(2 * kPi * 55 * i / SR);
        const double clean = clickRatio(x, 0, x.size());
        for (size_t i = 24000; i < x.size(); i++) x[i] += 0.01f;
        const double stepped = clickRatio(x, 0, x.size());
        CHECK(clean < 4 && stepped > 12, "the click probe: clean %.1f, with a step %.1f", clean, stepped);
    }
    const double cr = clickRatio(low.out, 0, low.out.size());
    CHECK(cr < 12, "a click (second difference %.1f x its 99th percentile)", cr);   // HAND-PICKED: a clean low tone stays under ~4
    std::printf("  click ratio, low note through a commit: %.2f\n", cr);

    // road: a held note travels from commit 0 to the last over 1 bar at 120 bpm
    Run rd(13);
    Controller& e = rd.c;
    for (int k = 0; k < 3; k++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
    PlayData pd; pd.mode = ROADM; pd.nroad = 2; pd.road[0] = 0; pd.road[1] = 3; pd.roadBeats[0] = 4; pd.roadBeats[1] = 4;
    e.setPlay(pd);
    e.engine.noteOn(45, 100);
    rd.play(1.0);
    const float mid = e.engine.voicePos[0];
    rd.play(1.2);
    const float end = e.engine.voicePos[0];
    CHECK(std::fabs(mid - 1.5f) < 0.05f && std::fabs(end - 3) < 1e-3f, "the road: at 1 s %.2f (1.5), at 2.2 s %.2f (3)", mid, end);
    CHECK(finite(rd.out), "finite road");

    // sequence: each new note one step on; a chord is one step
    Run sq(17);
    Controller& s = sq.c;
    for (int k = 0; k < 2; k++) { s.pull(SOUND, ADD, 1, 1); s.release(); }
    PlayData ps; ps.mode = SEQ; ps.nsteps = 3; ps.steps[0] = {0, -1, 1}; ps.steps[1] = {2, -1, 1}; ps.steps[2] = {1, -1, 1};
    s.setPlay(ps);
    s.engine.noteOn(50, 100); s.engine.noteOn(54, 100); sq.play(0.1);
    CHECK(s.engine.voicePos[0] == 0 && s.engine.voicePos[1] == 0, "chord on step 1");
    s.engine.noteOff(50); s.engine.noteOff(54); sq.play(0.2);
    s.engine.noteOn(52, 100); sq.play(0.1);
    float p2 = -1; for (int i = 0; i < VOICES; i++) if (s.engine.voice(i).held) p2 = s.engine.voicePos[i];
    CHECK(p2 == 2, "the next note on step 2 (%.2f)", p2);
}

// ------------------------------------------------------------------------------------------------ CPU
static void testCpu() {
    Run run(21);
    Controller& c = run.c;
    for (int k = 0; k < 6; k++) { c.pull(SOUND, ADD, 1, 1); c.release(); }
    c.pull(SOUND, ARC2, 1, 0.5); c.release();
    const int blocks = c.brain.commit(c.brain.count() - 1).count();
    for (int n = 0; n < VOICES; n++) c.engine.noteOn(40 + n * 3, 100);
    run.play(0.2);
    const auto t0 = std::chrono::steady_clock::now();
    run.play(4.0);
    const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::printf("  CPU: 8 voices, %d blocks each: %.1f %% of one core\n", blocks, 100 * s / 4.0);
}

// ------------------------------------------------------------------------------------------------ a render to listen to
static void render(const char* path) {
    Run run(1203);
    Controller& c = run.c;
    auto chord = [&](bool on) { for (int n : {45, 52, 57, 60}) on ? c.engine.noteOn(n, 96) : c.engine.noteOff(n); };
    chord(true); run.play(1.5);                                                         // the start
    for (int i = 0; i <= 30; i++) { c.pull(SOUND, ADD, 0.6, i / 30.0); run.play(0.05); } c.release(); run.play(1.0);
    for (int i = 0; i <= 30; i++) { c.pull(SOUND, ARC2, 0.4, i / 30.0 * 0.7); run.play(0.05); } c.release(); run.play(1.0);
    for (int i = 0; i <= 30; i++) { c.pull(MOVE, ARC2, 1.0, i / 30.0); run.play(0.05); } c.release(); run.play(1.5);
    for (int i = 0; i <= 30; i++) { c.pull(SOUND, PRUNE, 0.5, i / 30.0); run.play(0.05); } c.release(); run.play(1.0);
    chord(false); run.play(0.5);
    PlayData pd; pd.mode = ROADM; pd.nroad = 3; pd.road[0] = 0; pd.road[1] = 4; pd.road[2] = 2; pd.roadBeats[0] = 8; pd.roadBeats[1] = 4;
    c.setPlay(pd);
    chord(true); run.play(7.0); chord(false); run.play(0.6);                             // the road 1 -> 5 -> 3
    writeWav(path, run.out);
    std::printf("  wrote %s (%.1f s, %d commits)\n", path, run.out.size() / SR, c.brain.count());
}

int main(int argc, char** argv) {
    testModel();
    testPlans();
    testCircles();
    testRound2();
    testCrowding();
    testDuck();
    testTone();
    testSound();
    testCpu();
    if (argc > 1) render(argv[1]);
    std::printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    return fails ? 1 : 0;
}
