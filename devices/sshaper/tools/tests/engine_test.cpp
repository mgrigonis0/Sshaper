// Sshaper: offline engine tests (the regression gate: run after every change to the sound or the model).
//   g++ -std=c++17 -O2 -Wall -Wextra -o engine_test devices/sshaper/tools/tests/engine_test.cpp && ./engine_test
#include "../../source/engine/controller.h"
#include "../../source/engine/state.h"

#pragma GCC diagnostic ignored "-Wmismatched-new-delete"

#include <numeric>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <map>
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
    std::unique_ptr<Controller> own;   // (on the heap: a test with many of them would run out of stack)
    Controller& c;
    std::vector<float> out, outR;   // (11a: the right side too)
    explicit Run(uint64_t seed) : own(new Controller(seed)), c(*own) { c.engine.prepare(SR); }
    void play(double seconds) {
        const int n = (int)(seconds * SR);
        float L[256], R[256];
        for (int i = 0; i < n; i += 256) {
            const int m = std::min(256, n - i);
            g_count = true;
            c.engine.process(L, R, m);
            g_count = false;
            out.insert(out.end(), L, L + m);
            outR.insert(outR.end(), R, R + m);
            c.collect();
        }
    }
};

static double peakOf(const std::vector<float>& x, size_t a = 0, size_t b = (size_t)-1) {
    double p = 0; b = std::min(b, x.size());
    for (size_t i = a; i < b; i++) p = std::max(p, (double)std::fabs(x[i]));
    return p;
}
static double rmsOf(const std::vector<float>& x) { double e = 0; for (float v : x) e += (double)v * v; return std::sqrt(e / std::max<size_t>(1, x.size())); }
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

// layer powers in a sounding voice, against the fundamental's (dB), by what the block is
struct Pw { double inh, harmLo, harmHi, harm8, noise; };
static Pw layerPowers(Controller& c, const Voice& v) {
    const Timbre t = c.brain.at(c.brain.cursor());
    double f = 0, lo = 0, hi = 0, h8 = 0, n = 0, in = 0;
    for (int i = 0; i < v.ns; i++) {
        const Block* b = t.find(v.skey[i]);
        const double p = (double)v.sampT[i] * v.sampT[i];
        if (v.skey[i] == 1) f = p / std::pow(10.0, v.duck / 10.0);   // (the fundamental's undimmed level: ducking aside)
        else if (b && b->layer == HARM) { if (b->slot <= 16) lo += p; if (b->slot >= 64) hi += p; if (b->slot >= 8) h8 += p; }
        else if (b && b->layer == INH) in += p;
    }
    for (int i = 0; i < v.nn; i++) n += (double)v.nampT[i] * v.nampT[i];
    auto db = [&](double x) { return 10 * std::log10(std::max(x, 1e-30) / f); };
    return Pw{db(in), db(lo), db(hi), db(h8), db(n)};
}
// the EQ's first eight numbers (low shelf, bumps 1 and 2, high shelf: place, gain); bump 3 flat at 5, every Q default
static std::array<double, EQ_P> eq8(std::initializer_list<double> l) {
    std::array<double, EQ_P> e{0, 0, 2, 0, 4, 0, 6, 0, 5, 0, EQ_Q0, EQ_Q0, EQ_Q0};
    int i = 0; for (double x : l) e[i++] = x;
    return e;
}
// a rich sound (seeded, repeatable; 06a: the + pulls aim at the mids, around the 11th harmonic)
static void rich(Controller& c) {
    for (int k = 0; k < 4; k++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    c.pull(SOUND, ARC2, 1, 0.9); c.release();
}

// ------------------------------------------------------------------------------------------------ the model
static void testModel() {
    for (uint64_t seed = 1; seed <= 40; seed++) {
        Brain b(seed);
        const Timbre& t = b.commit(0);
        CHECK(t.blocks[0].id == 1 && t.blocks[0].db == 0, "the fundamental leads (seed %llu)", (unsigned long long)seed);
        CHECK(t.count() >= 1 && t.count() <= 1 + START_HI, "a simple start: %d blocks", t.count());
        CHECK(b.mcount() == 1 && b.move(0).w.empty(), "movement starts still (agreed 12-04)");
        for (size_t i = 1; i < t.blocks.size(); i++) {
            const Block& x = t.blocks[i];
            if (x.layer != NOISE) CHECK(x.db <= -DOMINANCE_DB + 1e-9, "a sine at %.1f dB reaches the fundamental", x.db);
            CHECK(std::fabs(x.cents) <= OFFSET_CENTS, "offset %.0f", x.cents);
        }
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
    Entry ea; ea.kind = A_EP; ea.u0 = 0.2f; ea.len = 0.4f;
    Entry eb = ea; eb.kind = B_EP;
    for (float t = 0; t <= 1; t += 0.05f) {
        const float ga = entryGain(ea, t), gb = entryGain(eb, t);
        CHECK(std::fabs(ga * ga + gb * gb - 1) < 1e-5, "equal power at %.2f", t);
    }
    ea.len = 0; CHECK(entryGain(ea, 0.19f) == 1 && entryGain(ea, 0.21f) < 1e-6f, "0 %% fade switches at its point");
    // move plans: a tone that starts wobbling keeps its speed; depths glide linearly; materialise at 0 / 1 is A / B
    MoveState MA, MB;
    Wob w = Roller::rollWob(r, 5); MB.w.push_back(w);
    Wob w2 = Roller::rollWob(r, 9); MA.w.push_back(w2); Wob w3 = w2; w3.turn = w2.turn * 2; MB.w.push_back(w3);
    std::sort(MB.w.begin(), MB.w.end(), [](const Wob& x, const Wob& y) { return x.id < y.id; });
    const MovePlan mp = buildMovePlan(MA, MB);
    const MEntry* m5 = findMove(mp, 5);
    CHECK(m5 && m5->cA == 0 && std::fabs(m5->cB - w.cents) < 1e-3 && m5->tA == m5->tB, "a new wobble: only its depth glides");
    const MoveState half = materialiseMove(mp, 0.5);
    const Wob* h5 = half.find(5); const Wob* h9 = half.find(9);
    CHECK(h5 && std::fabs(h5->cents - w.cents / 2) < 1e-3, "half way: half the depth");
    CHECK(h9 && std::fabs(h9->turn - w2.turn * std::sqrt(2.0)) < 1e-4, "turns glide on a log scale");
    CHECK(materialiseMove(mp, 0).find(5) == nullptr, "at 0 the new one is still (dropped)");
}

// ------------------------------------------------------------------------------------------------ circles, two lines, undo
static void testCircles() {
    Brain b(11);
    const int blocks0 = b.commit(0).count();
    b.pull(SOUND, ADD, 0.5, 1.0);
    CHECK(b.pullK() > 0, "a full + takes tones (%d)", b.pullK());
    CHECK(b.release(), "a release commits");
    CHECK(b.count() == 2 && b.cursor() == 1 && b.mcount() == 1, "a sound commit goes on the timbre line only");
    CHECK(b.commit(1).count() > blocks0, "add adds (%d -> %d)", blocks0, b.commit(1).count());
    // prune at half strength: squared = a quarter of the way, so each pick taken whole is 2.5 dB down, one taken in
    // part less (08b: the tones around where it aims take shares)
    const Timbre before = b.commit(b.count() - 1);
    b.pull(SOUND, PRUNE, 0.5, 0.5);
    const int pk = b.pullK();
    CHECK(pk > 0, "- takes tones (%d)", pk);
    b.release();
    const Timbre after = b.commit(b.count() - 1);
    int down = 0, whole = 0; bool within = true;
    for (const Block& x : before.blocks) {
        const Block* y = after.find(x.id);
        if (!y) { within = false; continue; }
        const double dd = x.db - y->db;
        if (dd > 1e-4) down++;
        if (std::fabs(dd - 2.499) < 0.05) whole++;
        if (dd < -1e-4 || dd > 2.55) within = false;
    }
    CHECK(down == pk && whole > 0 && within && after.count() == before.count(), "half-strength prune: each pick at most 2.5 dB down (%d down, %d whole, of %d)", down, whole, pk);
    const int n1 = b.count();
    b.pull(SOUND, ADD, 0.5, 0.0);
    CHECK(!b.release() && b.count() == n1, "no strength, no commit");
    // movement: + on every tone at full strength goes on the movement line
    const int tones = b.commit(b.count() - 1).count();
    CHECK(b.dealSize(MOVE, ADD) == tones, "movement + deals every tone (%d of %d)", b.dealSize(MOVE, ADD), tones);
    CHECK(b.dealSize(MOVE, ARC2) == tones && b.dealSize(MOVE, PRUNE) == 0, "nothing wobbles or drifts yet: nothing to calm; AMP deals every tone");
    b.pull(MOVE, ADD, 1, 1); b.release();
    CHECK(b.mcount() == 2 && b.count() == n1, "a movement commit goes on the movement line only");
    int moving = 0;
    for (const Wob& w : b.move(1).w) if (w.cents >= PITCH_LO - 1e-6 && w.db >= AMP_LO - 1e-6) moving++;
    CHECK(moving == tones, "every tone wobbles in pitch and level (%d of %d)", moving, tones);
    CHECK(b.movingAt(b.cursor(), b.mcursor()) == tones, "the header count");
    // + again: on top, up to the ceilings
    for (int k = 0; k < 12; k++) { b.pull(MOVE, ADD, 1, 1); b.release(); }
    double mc = 0, md = 0;
    for (const Wob& w : b.move(b.mcount() - 1).w) { mc = std::max(mc, w.cents); md = std::max(md, w.db); }
    CHECK(mc > 300 && mc <= PITCH_CEIL + 1e-9 && md <= AMP_CEIL + 1e-9, "wobbles grow on top, up to the ceilings (%.0f cents, %.1f dB)", mc, md);
    // AMP (08a): every tone drifts, full depth at full strength, on the AMP line only
    const int mBefore = b.mcount();
    CHECK(b.dealSize(MOVE, ARC2) == tones, "AMP deals every tone (%d of %d)", b.dealSize(MOVE, ARC2), tones);
    b.pull(MOVE, ARC2, 1, 1); b.release();
    int deep = 0;
    for (const Wob& w : b.amp(b.acount() - 1).w) if (std::fabs(w.db - DRIFT_TOP) < 1e-6 && w.cents == 0) deep++;
    CHECK(b.acount() == 2 && b.mcount() == mBefore && deep == tones, "AMP goes on the AMP line only, every tone %.0f dB deep (%d)", DRIFT_TOP, deep);
    CHECK(b.lastLine() == AMPL, "and says so");
    // CALM at full strength: still and steady, one point on each line
    const int a1 = b.acount();
    b.pull(MOVE, PRUNE, 1, 1); b.release();
    int drifting = 0; for (const Wob& w : b.atA(b.acursor()).w) if (w.moving()) drifting++;
    CHECK(b.movingAt(b.cursor(), b.mcursor()) == 0 && drifting == 0, "full calm: every tone still and steady (%d, %d)",
          b.movingAt(b.cursor(), b.mcursor()), drifting);
    CHECK(b.mcount() == mBefore + 1 && b.acount() == a1 + 1 && b.lastLine() == HIST_CALM, "CALM: a point on both lines");
    CHECK(b.undo() && b.mcount() == mBefore && b.acount() == a1 && b.lastLine() == HIST_CALM, "one Undo takes both back");
    CHECK(b.undo() && b.acount() == a1 - 1 && b.lastLine() == AMPL, "then the AMP commit");
    // undo goes back through the lines in commit order
    const int t0 = b.count(), mm0 = b.mcount();
    CHECK(b.undo() && b.mcount() == mm0 - 1 && b.count() == t0, "undo takes the last commit (a movement one) back");
    b.pull(SOUND, ADD, 0.5, 1); b.release();
    CHECK(b.undo() && b.count() == t0, "then the sound one");
    while (b.undo()) {}
    CHECK(b.count() == 1 && b.mcount() == 1 && b.acount() == 1, "undo stops at the first commits");
    // a commit made from an earlier place goes at the end
    b.pull(SOUND, ADD, 0.5, 1); b.release(); b.pull(SOUND, ADD, 0.5, 1); b.release();
    b.setCursor(0.5);
    b.pull(SOUND, ADD, 0.5, 1); b.release();
    CHECK(b.count() == 4 && b.cursor() == 3, "a commit from an earlier place goes at the end");
}

// ------------------------------------------------------------------------------------------------ deals, reroll, re-deal
static void testDeals() {
    double adds = 0, blends = 0; int deals = 0;
    for (uint64_t seed = 1; seed <= 40; seed++) { Brain b(seed); adds += b.dealSize(SOUND, ADD); blends += b.dealSize(SOUND, ARC2); deals++; }
    adds /= deals; blends /= deals;
    std::printf("  deals: sound add %.1f blocks on average, blend timbre %.1f blocks\n", adds, blends);
    CHECK(adds > 100, "08b: the sound + deal holds rolls across the spectrum (%.1f)", adds);
    CHECK(blends > 50, "the blend timbre is far bigger than the old 6-40 rolls (%.1f)", blends);
    Brain b(9);
    b.pull(SOUND, ADD, 0.5, 1); b.release(); b.pull(MOVE, ADD, 1, 1); b.release();
    const int n = b.count(), was = b.commit(n - 1).count();
    b.reroll();
    CHECK(b.count() == 1 && b.mcount() == 1 && b.cursor() == 0 && b.commit(0).count() <= START_HI + 1, "reroll: both lines start over, no commit");
    CHECK(b.undo() && b.count() == n && b.mcount() == 2 && b.commit(n - 1).count() == was, "undo straight after brings the old lines back");
    b.reroll(); b.reroll();
    CHECK(b.count() == 1, "rerolling a lone seed swaps it");
    const int m0 = b.dealSize(MOVE, ADD), m1 = b.dealSize(MOVE, ARC2), m2 = b.dealSize(MOVE, PRUNE);
    int soundChanged = 0;
    for (int k = 0; k < 5; k++) { const uint32_t s0 = b.addDeal()[0].id; b.redeal(SOUND); if (b.addDeal()[0].id != s0) soundChanged++; }
    CHECK(soundChanged > 0, "re-deal deals the sound circle again");
    CHECK(b.dealSize(MOVE, ADD) == m0 && b.dealSize(MOVE, ARC2) == m1 && b.dealSize(MOVE, PRUNE) == m2, "and leaves the movement circle's deal");
    CHECK(b.count() == 1, "re-deal commits nothing");
}

// ------------------------------------------------------------------------------------------------ movement in the sound
static void testMovement() {
    // a wobbling sound moves: the sines' frequencies change over time; a still one does not
    Run run(4);
    Controller& c = run.c;
    for (int k = 0; k < 2; k++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    c.engine.noteOn(45, 100);
    run.play(0.3);
    // each sine's ratio by its key (oscillators may change places when some fade out)
    auto snap = [&]() { std::vector<float> r(4096, 0.f); const Voice& v = c.engine.voice(0); for (int i = 0; i < v.ns; i++) if (v.skey[i] < 4096) r[v.skey[i]] = v.scur[i]; return r; };
    const std::vector<float> s0 = snap(); run.play(0.3); const std::vector<float> s1 = snap();
    double still = 0; for (size_t i = 0; i < s0.size(); i++) if (s0[i] > 0 && s1[i] > 0) still = std::max(still, (double)std::fabs(s1[i] / s0[i] - 1));
    for (int k = 0; k < 3; k++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
    run.play(0.3);
    const std::vector<float> s2 = snap(); run.play(0.25); const std::vector<float> s3 = snap();
    double moved = 0; for (size_t i = 0; i < s2.size(); i++) if (s2[i] > 0 && s3[i] > 0) moved = std::max(moved, 1200.0 * std::fabs(std::log2((double)s3[i] / s2[i])));
    std::printf("  movement: still %.4f %% pitch drift; wobbling up to %.0f cents in 0.25 s\n", 100 * still, moved);
    CHECK(still < 1e-4, "a still sound does not drift");
    CHECK(moved > 30, "a wobbling sound moves (%.0f cents)", moved);
    // many + and a chord: clean, no allocation
    for (int k = 0; k < 20; k++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
    g_allocs = 0;
    for (int n : {36, 43, 48}) c.engine.noteOn(n, 100);
    run.play(1.0);
    CHECK(finite(run.out) && peakOf(run.out) <= LIMIT + 1e-4, "a deep-wobbling chord plays clean (peak %.3f)", peakOf(run.out));
    CHECK(g_allocs == 0, "the audio thread allocated %ld times", g_allocs);
    // the movement line plays by its own position: Drag at 0 = still, even while the last commit wobbles
    c.setCursor(MOTION, 0);
    run.play(0.4);
    const std::vector<float> s4 = snap(); run.play(0.2); const std::vector<float> s5 = snap();
    double back = 0; for (size_t i = 0; i < s4.size(); i++) if (s4[i] > 0 && s5[i] > 0) back = std::max(back, (double)std::fabs(s5[i] / s4[i] - 1.f));
    CHECK(back < 1e-4, "the movement cursor at the first commit: still again (%.5f)", back);
}

// ------------------------------------------------------------------------------------------------ the missing fundamental
static void testDuck() {
    Run a(2);
    a.c.engine.noteOn(45, 100); a.play(0.3);
    const float d0 = a.c.engine.voice(0).duck;
    // a rich sound with harmonics 2..4 lifted (a wide +18 dB bump at 1.6 octaves): they imply the fundamental
    Run b(2);
    rich(b.c);
    b.c.pull(SOUND, ADD, 0, 1); b.c.release();   // (06a: + at the arc's left end adds the low harmonics)
    const auto lift = eq8({0, 0, 1.6, 18, 4, 0, 6, 0});
    std::array<double, EQ_P> l = lift; l[10] = 0.3;
    b.c.setEq(l.data());
    b.c.engine.noteOn(45, 100); b.play(0.3);
    const Voice& v = b.c.engine.voice(0);
    const double r = 10 * std::log10(v.h234 / ((double)v.fundRaw * v.fundRaw));
    const double want = r > MF_FROM ? -std::min(MF_MAX, (r - MF_FROM) * MF_PER) : 0;
    std::printf("  missing fundamental: simple start %.1f dB; harmonics 2-4 at %.1f dB -> the fundamental %.1f dB (rule %.1f)\n", d0, r, v.duck, want);
    CHECK(d0 > -1.0f, "a simple sound leaves the fundamental (%.1f dB)", d0);
    CHECK(v.duck < -1.0f && v.duck >= -12.001f && std::fabs(v.duck - want) < 0.5, "strong harmonics 2-4 step it back by the rule, at most 12 dB (%.1f, %.1f)", v.duck, want);
    CHECK(finite(b.out) && peakOf(b.out) <= LIMIT + 1e-4, "and plays clean");
}

// ------------------------------------------------------------------------------------------------ build 05a
static double pitchTogether(Run& run, double& depth) {   // the tones' pitch motion: how much it is shared, and its size
    const Voice& v = run.c.engine.voice(0);
    std::vector<std::vector<double>> tr;   // per tone: log2 ratio over time
    std::vector<uint32_t> keys;
    for (int i = 0; i < v.ns; i++) if (v.skey[i] != 1 && v.sampT[i] > 0) keys.push_back(v.skey[i]);
    tr.assign(keys.size(), {});
    for (int f = 0; f < 80; f++) {
        run.play(0.025);
        for (size_t k = 0; k < keys.size(); k++)
            for (int i = 0; i < v.ns; i++) if (v.skey[i] == keys[k]) { tr[k].push_back(std::log2((double)v.scur[i])); break; }
    }
    double corr = 0, dep = 0; int pairs = 0, n = 0;
    std::vector<std::vector<double>> d;
    for (auto& t : tr) {
        if (t.size() != 80) continue;
        double m = 0; for (double x : t) m += x; m /= t.size();
        std::vector<double> e; double ss = 0; for (double x : t) { e.push_back(x - m); ss += (x - m) * (x - m); }
        if (ss < 1e-12) continue;
        dep += std::sqrt(ss / t.size()) * 1200; n++;
        d.push_back(e);
    }
    for (size_t i = 0; i < d.size(); i++) for (size_t j = i + 1; j < d.size(); j++) {
        double xy = 0, xx = 0, yy = 0;
        for (size_t k = 0; k < d[i].size(); k++) { xy += d[i][k] * d[j][k]; xx += d[i][k] * d[i][k]; yy += d[j][k] * d[j][k]; }
        corr += xy / std::sqrt(xx * yy); pairs++;
    }
    depth = n ? dep / n : 0;
    return pairs ? corr / pairs : 0;
}
// 05c (the user's 05b report: "at some point it stopped adding", and pruning did not help): a voice plays the
// loudest MAX_SINES sines of a big sound, so a loud new tone always sounds
static void testBigSound() {
    Run run(7);
    Controller& c = run.c;
    for (int k = 0; k < 12; k++) { c.pull(SOUND, ADD, k % 3 * 0.5, 1); c.release(); }
    c.engine.noteOn(45, 100);
    auto check = [&](const char* what) {
        run.play(0.4);
        const Timbre t = c.brain.at(c.brain.cursor());
        std::vector<std::pair<double, uint32_t>> s;
        for (const Block& b : t.blocks) if (b.layer != NOISE) s.push_back({b.db, b.id});
        std::sort(s.begin(), s.end(), [](const std::pair<double, uint32_t>& a, const std::pair<double, uint32_t>& b) { return a.first > b.first; });
        const Voice& v = c.engine.voice(0);
        int top = std::min((int)s.size(), MAX_SINES - 16), missing = 0;
        for (int i = 0; i < top; i++) { bool has = false; for (int j = 0; j < v.ns; j++) if (v.skey[j] == s[i].second) has = true; if (!has) missing++; }
        std::printf("  big sound, %s: %d sines in the sound, %d playing; %d of the loudest %d without an oscillator\n", what, (int)s.size(), v.ns, missing, top);
        CHECK(missing == 0, "%s: every one of the loudest sines plays (%d missing)", what, missing);
    };
    check("12 adds");
    for (int k = 0; k < 3; k++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    check("3 more adds, the note held");
    for (int k = 0; k < 4; k++) { c.pull(SOUND, PRUNE, 0.5, 1); c.release(); }
    for (int k = 0; k < 2; k++) { c.pull(SOUND, ADD, 1, 1); c.release(); }
    check("pruned, then added high");
    c.engine.noteOff(45); run.play(1.5);
    CHECK(finite(run.out) && peakOf(run.out) <= LIMIT + 1e-4, "a big sound plays clean");
}

static void test05a() {
    // strength as audible change: any + pull takes its whole deal, EAR_TOP of audible change. 06a (agreed 12-06): along
    // is where the new tones aim (LEAN_LO .. LEAN_HI octaves over the note), SPREAD how far around it they land
    double change[3] = {0, 0, 0}, mean[3] = {0, 0, 0}, near[3] = {0, 0, 0}; int seeds = 0;
    auto newOct = [](const Brain& x, std::vector<double>& o) {
        o.clear();
        for (const Block& b : x.commit(1).blocks) if (!x.commit(0).find(b.id)) o.push_back(std::log2(std::max(1.0, (double)b.ratio)));
    };
    std::vector<double> o;
    for (uint64_t seed = 1; seed <= 20; seed++) {
        for (int w = 0; w < 3; w++) {
            Brain x(seed);
            x.pull(SOUND, ADD, w * 0.5, 1);
            CHECK(x.pullK() > 0, "+ takes tones (seed %llu)", (unsigned long long)seed);
            x.release();
            change[w] += earDistance(x.commit(0), x.commit(1));
            newOct(x, o);
            const double aim = LEAN_LO + (LEAN_HI - LEAN_LO) * w * 0.5;
            double m = 0; int nr = 0;
            for (double v : o) { m += v; if (std::fabs(v - aim) <= 1.5) nr++; }
            mean[w] += o.empty() ? 0 : m / o.size(); near[w] += o.empty() ? 0 : (double)nr / o.size();
        }
        Brain y(seed);   // going back to a place brings back its tones
        y.pull(SOUND, ADD, 0.1, 1); const int a = y.dealSize(SOUND, ADD); y.pull(SOUND, ADD, 0.9, 1); y.pull(SOUND, ADD, 0.1, 1);
        CHECK(y.dealSize(SOUND, ADD) == a, "a place keeps its deal while held (seed %llu)", (unsigned long long)seed);
        seeds++;
        int mm[KMAP_N + 1]; y.kmap(MOVE, PRUNE, mm);
        CHECK(mm[0] == 0 && mm[KMAP_N / 2] == 0, "movement -: no tone calmed over the first half (seed %llu)", (unsigned long long)seed);
    }
    for (int w = 0; w < 3; w++) { change[w] /= seeds; mean[w] /= seeds; near[w] /= seeds; }
    std::printf("  sound + (spread 1 oct): audible change left %.2f, middle %.2f, right %.2f (EAR_TOP %.1f); new tones' mean "
                "octave %.1f / %.1f / %.1f, within 1.5 oct of the aim %.0f / %.0f / %.0f %%\n", change[0], change[1], change[2],
                EAR_TOP, mean[0], mean[1], mean[2], 100 * near[0], 100 * near[1], 100 * near[2]);
    CHECK(change[1] > 0.8 * EAR_TOP && change[1] < 1.6 * EAR_TOP, "a full + pull changes the sound by about EAR_TOP (%.2f)", change[1]);
    CHECK(mean[0] < 1.5 && std::fabs(mean[1] - 3.5) < 0.8 && mean[2] > 5, "left aims low, the middle the mids, right high");
    CHECK(near[0] > 0.8 && near[1] > 0.8 && near[2] > 0.8, "the new tones land around the aim");
    {   // SPREAD: tight keeps the new tones close to the aim, wide lets them land far; a change deals the + again
        double sd[2] = {0, 0}; int n = 0;
        for (uint64_t seed = 1; seed <= 10; seed++, n++)
            for (int k = 0; k < 2; k++) {
                Brain x(seed);
                x.setSpread(k ? SPREAD_HI : SPREAD_LO);
                x.pull(SOUND, ADD, 0.5, 1); x.release();
                newOct(x, o);
                double s2 = 0; for (double v : o) s2 += (v - 3.5) * (v - 3.5);
                sd[k] += o.empty() ? 0 : std::sqrt(s2 / o.size());
            }
        sd[0] /= n; sd[1] /= n;
        std::printf("  SPREAD %.1f: new tones %.2f oct from the aim (rms); SPREAD %.0f: %.2f\n", SPREAD_LO, sd[0], SPREAD_HI, sd[1]);
        CHECK(sd[0] < 0.5 && sd[1] > 1.2, "tight spread stays near the aim, wide spreads out");
        Brain y(3);
        y.pull(SOUND, ADD, 0.5, 1); const int before = y.dealSize(SOUND, ADD); y.release();
        Brain z(3); z.setSpread(SPREAD_LO); z.pull(SOUND, ADD, 0.5, 1); z.release();
        CHECK(z.commit(1).blocks.size() != y.commit(1).blocks.size() || before != z.dealSize(SOUND, ADD) ||
              earDistance(y.commit(1), z.commit(1)) > 0.01, "a new SPREAD gives other tones");
    }
    {   // 06b: - aims like +: the tones taken away sit around the aim (left low, right high)
        double m[2] = {0, 0}; int n = 0;
        for (uint64_t seed = 1; seed <= 10; seed++, n++) {
            for (int w = 0; w < 2; w++) {
                Brain x(seed);
                x.setSpread(SPREAD_HI);   // (a wide sound first, tones in every octave)
                for (int k = 0; k < 3; k++) { x.pull(SOUND, ADD, 0.5, 1); x.release(); }
                x.setSpread(SPREAD_DEF);
                const Timbre was = x.commit(x.count() - 1);
                x.pull(SOUND, PRUNE, w, 1); x.release();
                const Timbre now = x.commit(x.count() - 1);
                double sum = 0; int c = 0;
                for (const Block& b : was.blocks) if (!now.find(b.id)) { sum += std::log2(std::max(1.0, (double)b.ratio)); c++; }
                m[w] += c ? sum / c : 0;
            }
        }
        m[0] /= n; m[1] /= n;
        std::printf("  sound -: the tones taken away sit at octave %.1f (left) / %.1f (right) on average\n", m[0], m[1]);
        CHECK(m[0] < 2 && m[1] > 4.5, "- left takes low tones, right high ones");
    }

    // glue (06b; 11a: SYNC is global and live, the engine plays it at every point; pulls leave the points' glue alone)
    {
        Brain g(5);
        for (int k = 0; k < 2; k++) { g.pull(SOUND, ADD, 0.5, 1); g.release(); }   // (12-09: the start is one sine; give it tones)
        for (int k = 0; k < 3; k++) { g.pull(MOVE, ADD, 1, 1); g.release(); }
        CHECK(g.move(g.mcount() - 1).together == 0, "a new line starts apart (together 0, SYNC 0)");
        const int moving = g.movingAt(g.cursor(), g.mcursor());
        g.setSync(TOGETHER_MAX);
        int k0[KMAP_N + 1]; g.kmap(MOVE, PRUNE, k0);
        CHECK(k0[0] <= 1 && k0[KMAP_N] == g.dealSize(MOVE, PRUNE) && k0[KMAP_N] > 2, "- along: few at its left end, all at its right");
        // (10a: CALM calms every moving tone of its place; 11a: a place with no tone in it changes nothing, so nothing commits)
        g.msweep(PRUNE, 0.999, 0.999, 0, 1);
        CHECK(!g.release() && g.movingAt(g.cursor(), g.mcursor()) == moving, "11a: a - pull on an empty place commits nothing");
        g.pull(MOVE, ADD, 0.5, std::sqrt(0.5)); g.release();
        CHECK(g.move(g.mcount() - 1).together == 0, "11a: a pull leaves the point's glue alone with SYNC up (%.2f)", g.move(g.mcount() - 1).together);
        g.pull(MOVE, PRUNE, 1, 1); g.release();
        CHECK(g.movingAt(g.cursor(), g.mcursor()) == 0, "- at its right end, full strength: every tone still");
    }
    // the AMP arc (08a): along = how many tones (by how much the ear hears them), the strength = how deep
    {
        auto grown = [](Brain& b) { for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); } };
        Brain g(6); grown(g);
        auto drifts = [&](double along, double strength, double& depth) {
            Brain h(6); grown(h);
            h.pull(MOVE, ARC2, along, strength); h.release();
            int n = 0; depth = 0;
            for (const Wob& w : h.amp(h.acount() - 1).w) if (w.moving()) { n++; depth = std::max(depth, w.db); }
            return n;
        };
        double dAll, dFew, dHalf;
        const int nAll = drifts(1, 1, dAll), nFew = drifts(0.3, 1, dFew);
        drifts(1, 0.5, dHalf);
        std::printf("  AMP arc: along 100 %% %d tones, 30 %% %d; full pull %.1f dB, half (08b: straight) %.1f dB\n", nAll, nFew, dAll, dHalf);
        CHECK(nAll == g.dealSize(MOVE, ARC2) && nFew > 0 && nFew < nAll, "along says how many drift (%d of %d)", nFew, nAll);
        CHECK(std::fabs(dAll - DRIFT_TOP) < 1e-6 && std::fabs(dHalf - DRIFT_TOP / 2) < 1e-4, "the pull says how deep");
        // 08b (user 12-08: "more and more"): AMP pulls stack, up to DRIFT_CEIL
        Brain st(6); grown(st);
        double deepest = 0;
        for (int k = 0; k < 4; k++) { st.pull(MOVE, ARC2, 1, 1); st.release(); }
        for (const Wob& w : st.amp(st.acount() - 1).w) deepest = std::max(deepest, w.db);
        std::printf("  AMP stacks: 4 full pulls %.1f dB deep (ceiling %.0f)\n", deepest, DRIFT_CEIL);
        CHECK(std::fabs(deepest - DRIFT_CEIL) < 1e-6, "AMP pulls stack up to the ceiling (%.1f dB)", deepest);
    }
    {
        auto make = [](bool glue) {
            Run* r = new Run(9);
            rich(r->c);
            for (int k = 0; k < 3; k++) { r->c.pull(MOVE, ADD, 1, 1); r->c.release(); }
            if (glue) r->c.setSync(TOGETHER_MAX);   // (11a: live, at every point)
            r->c.engine.noteOn(45, 100); r->play(0.3);
            return r;
        };
        Run* apart = make(false); Run* glued = make(true);
        double d0, d1;
        const double c0 = pitchTogether(*apart, d0), c1 = pitchTogether(*glued, d1);
        std::printf("  glue: tones' pitch motion shared %.2f -> %.2f (together %.1f); its size %.0f -> %.0f cents\n", c0, c1, TOGETHER_MAX, d0, d1);
        CHECK(c1 > c0 + 0.2, "glue makes the tones move more together (%.2f -> %.2f)", c0, c1);
        CHECK(d1 > 0.4 * d0, "and keeps most of the motion (%.0f -> %.0f cents)", d0, d1);
        CHECK(finite(glued->out) && peakOf(glued->out) <= LIMIT + 1e-4, "glued plays clean");
        delete apart; delete glued;
    }

    // Random order: each note of a chord its own step; Up keeps a chord on one step
    for (int order : {RANDOM, UP}) {
        Run sq(17);
        Controller& s = sq.c;
        for (int k = 0; k < 3; k++) { s.pull(SOUND, ADD, 0.5, 1); s.release(); }
        PlayData ps; ps.lane[TIMBRE].order = order;
        ps.lane[TIMBRE].mode = SEQ; ps.lane[TIMBRE].nsteps = 4;
        for (int i = 0; i < 4; i++) ps.lane[TIMBRE].steps[i] = {(float)i, -1, 1};
        s.setPlay(ps);
        for (int n : {48, 52, 55}) s.engine.noteOn(n, 100);
        sq.play(0.05);
        float p[3]; int h = 0; for (int i = 0; i < VOICES && h < 3; i++) if (s.engine.voice(i).held) p[h++] = s.engine.voicePos[i];
        const bool same = h == 3 && p[0] == p[1] && p[1] == p[2];
        if (order == RANDOM) CHECK(h == 3 && !same, "Random: a chord's notes on their own steps (%.0f %.0f %.0f)", p[0], p[1], p[2]);
        else CHECK(same, "Up: a chord on one step");
    }

    // the filter's slope switch, the default cutoff
    {   // 08a: a real low-pass: 12 / 24 dB an octave well above the cutoff, flat well below, -3 / -6 dB at it with no resonance
        const double s12 = Engine::filterDb(4, 0, 12) - Engine::filterDb(3, 0, 12), s24 = Engine::filterDb(4, 0, 24) - Engine::filterDb(3, 0, 24);
        CHECK(std::fabs(s12 + 12) < 0.1 && std::fabs(s24 + 24) < 0.2 && std::fabs(Engine::filterDb(-4, 0, 12)) < 0.01 &&
              std::fabs(Engine::filterDb(0, 0, 12) + 3.01) < 0.05 && std::fabs(Engine::filterDb(0, 0, 24) + 6.02) < 0.1,
              "12 / 24 dB per octave (%.2f, %.2f)", s12, s24);
    }
    { Controller c(1); c.setSlope(48); CHECK(c.engine.filterSlope.load() == 48, "22a: 48 is offered"); c.setSlope(30); CHECK(c.engine.filterSlope.load() == 24, "and 30 reads 24"); }
    CHECK(std::fabs(110 * std::exp2(FILTER_DEFAULT) - 15000) < 100, "the filter starts near 15 kHz at A2 (%.0f Hz)", 110 * std::exp2(FILTER_DEFAULT));

    // EQ FOLLOW: at 0 the filter stays where it sits for the anchor note (an octave up, it cuts one more octave)
    {
        auto top = [](double follow, int note) {
            Run r(21); rich(r.c);
            r.c.setFilter(3, 0); r.c.setEqFollow(follow);
            r.c.engine.noteOn(note, 100); r.play(0.3);
            return layerPowers(r.c, r.c.engine.voice(0)).harm8;
        };
        const double a1 = top(1, 45), a0 = top(0, 45), u1 = top(1, 57), u0 = top(0, 57);
        std::printf("  EQ FOLLOW: harmonics 8+ at A2 %.1f / %.1f dB, an octave up %.1f (follow 100 %%) / %.1f (0 %%)\n", a1, a0, u1, u0);
        CHECK(std::fabs(a1 - a0) < 0.5, "at the anchor note EQ FOLLOW changes nothing");
        CHECK(u1 - u0 > 6, "an octave up, EQ FOLLOW 0 keeps the cutoff in place (%.1f dB less)", u1 - u0);
    }
    // bump 3 and Q: a third bump lifts; a narrow Q lifts a narrower band
    {
        auto lift = [](double q) {
            std::array<double, EQ_P> e = eq8({}); e[8] = 3.5; e[9] = 12; e[12] = q;
            Run r(21); rich(r.c); r.c.setEq(e.data()); r.c.engine.noteOn(33, 100); r.play(0.3);
            return layerPowers(r.c, r.c.engine.voice(0)).harm8;
        };
        const double flat = [] { Run r(21); rich(r.c); r.c.engine.noteOn(33, 100); r.play(0.3); return layerPowers(r.c, r.c.engine.voice(0)).harm8; }();
        const double wide = lift(0.3), mid = lift(EQ_Q0), narrow = lift(6);
        std::printf("  bump 3 (+12 at 11x): harmonics 8+ %.1f -> Q 0.3 %.1f, Q %.2f %.1f, Q 6 %.1f dB\n", flat, wide, EQ_Q0, mid, narrow);
        CHECK(mid - flat > 4 && wide > mid && mid > narrow, "bump 3 lifts, and its Q sets how wide");
        const auto p = eq8({});
        CHECK(std::fabs(Engine::eqDb(5, p.data())) < 1e-9, "bump 3 starts flat");
    }

    // saving: "together" comes back (format 2); a lane clear is not saved
    {
        Brain b(77);
        for (int k = 0; k < 2; k++) { b.pull(MOVE, ADD, 1, 1); b.release(); }
        b.pull(MOVE, PRUNE, 0.4, 1); b.release();
        b.markClear();
        LaneMarks L[NLANES];
        const std::vector<double> v = encodeState(b, L);
        Brain c(1); LaneMarks M[NLANES];
        CHECK(decodeState(v, c, M), "format 3 reads back");
        CHECK(c.mcount() == b.mcount() && std::fabs(c.move(c.mcount() - 1).together - b.move(b.mcount() - 1).together) < 1e-6, "together comes back (%.3f)", c.move(c.mcount() - 1).together);
        bool noClear = true; for (int h : c.history()) noClear = noClear && h != HIST_CLEAR;
        CHECK(noClear && c.history().size() + 1 == b.history().size(), "a lane clear is not saved");
    }
    // undo: a lane clear in its place in the order; Reset always undoable
    {
        Brain b(3);
        b.pull(SOUND, ADD, 0.5, 1); b.release();
        b.markClear();
        CHECK(b.undoWhat() == HIST_CLEAR && b.undo() && b.lastLine() == CLEARED && b.count() == 2, "undo after a clear: the lane comes back first");
        CHECK(b.undo() && b.lastLine() == TIMBRE && b.count() == 1, "then the commit before it");
        b.pull(SOUND, ADD, 0.5, 1); b.release();
        b.reroll();
        const uint32_t first = b.commit(0).blocks.back().id;
        b.reroll();
        CHECK(b.undoWhat() == UNDO_RESET && b.undo() && b.count() == 1 && b.commit(0).blocks.back().id == first, "Reset twice, undo: the first Reset's lines");
    }
}

// ------------------------------------------------------------------------------------------------ TONE, FOLLOW, stretch
static void testTone() {
    // 12d (user 12-12): HARMONIC is an output level on harmonics 2 and up; the fundamental, the other layers and the inner
    // workings (cap, keeper, missing fundamental) are untouched. Out[k]: as heard (target times cut): fundamental, harmonics, inharmonic
    struct Out { double f, h, in, duck, h234; } out[3] = {};
    auto power = [&](double inh, double noise, double harm, int k = -1) {
        Run run(21);
        rich(run.c);
        run.c.setTone(inh, noise, harm, 0);
        run.c.engine.noteOn(33, 100);
        run.play(0.3);
        const Voice& v = run.c.engine.voice(0);
        if (k >= 0) {
            const Timbre t = run.c.brain.at(run.c.brain.cursor());
            Out o{0, 0, 0, v.duck, v.h234};
            for (int i = 0; i < v.ns; i++) {
                const Block* b = t.find(v.skey[i]);
                const double a = (double)v.sampT[i] * v.scut[i] * v.norm, p = a * a;
                if (v.skey[i] == 1) o.f += p; else if (b && b->layer == HARM) o.h += p; else if (b && b->layer == INH) o.in += p;
            }
            out[k] = o;
        }
        return layerPowers(run.c, v);
    };
    const Pw p0 = power(0, 0, 0, 0), ph = power(-12, 0, 0), pn = power(0, -12, 0);
    power(0, 0, -12, 1); power(0, 0, 6, 2);
    auto dB = [](double a, double b) { return 10 * std::log10(std::max(a, 1e-30) / std::max(b, 1e-30)); };
    std::printf("  tone: inharmonic %.1f -> %.1f at -12 dB; noise %.1f -> %.1f at -12 dB\n", p0.inh, ph.inh, p0.noise, pn.noise);
    std::printf("  HARMONIC (12d): harmonics 2+ %+.2f (-12) / %+.2f (+6) dB; the fundamental %+.3f / %+.3f dB; inharmonic %+.3f / %+.3f dB\n",
                dB(out[1].h, out[0].h), dB(out[2].h, out[0].h), dB(out[1].f, out[0].f), dB(out[2].f, out[0].f), dB(out[1].in, out[0].in), dB(out[2].in, out[0].in));
    CHECK(std::fabs((p0.inh - ph.inh) - 12) < 0.5, "inharmonic -12 dB moves the inharmonic layer 12 dB");
    CHECK(std::fabs(p0.harm8 - ph.harm8) < 0.05, "and leaves the harmonics");
    CHECK(std::fabs((p0.noise - pn.noise) - 12) < 0.5, "noise -12 dB moves the noise layer 12 dB");
    CHECK(std::fabs(dB(out[1].h, out[0].h) + 12) < 0.05 && std::fabs(dB(out[2].h, out[0].h) - 6) < 0.05, "HARMONIC moves harmonics 2 and up by itself (-12, +6 dB)");
    CHECK(std::fabs(dB(out[1].f, out[0].f)) < 0.01 && std::fabs(dB(out[2].f, out[0].f)) < 0.01, "and leaves the fundamental where it is");
    CHECK(std::fabs(dB(out[1].in, out[0].in)) < 0.01 && std::fabs(dB(out[2].in, out[0].in)) < 0.01, "and the inharmonic layer");
    CHECK(out[1].duck == out[0].duck && out[2].duck == out[0].duck && out[1].h234 == out[0].h234, "the inner workings do not see it (the missing fundamental, the keeper)");

    // follow: noise at 5 % on a note 2 octaves above the anchor stays near the anchor; harmonics follow fully
    Run run(31);
    rich(run.c);
    run.c.setFollow(0.05, 0.05, 45);
    run.c.engine.noteOn(69, 100);   // A4, 2 octaves above A2
    run.play(0.3);
    const Voice& v = run.c.engine.voice(0);
    const Timbre t = run.c.brain.at(run.c.brain.cursor());
    double worstH = 0, worstN = 0;
    for (int i = 0; i < v.ns; i++) {
        const Block* b = t.find(v.skey[i]);
        if (!b) continue;
        const double want = b->layer == HARM ? b->ratio : b->ratio * std::pow(2.0, -2 * 0.95);
        const double err = std::fabs(1200 * std::log2(v.scur[i] / want) - b->cents);
        if (b->layer == HARM) worstH = std::max(worstH, err); else worstN = std::max(worstN, err);
    }
    for (int i = 0; i < v.nn; i++) {
        const Block* b = t.find(v.nkey[i]);
        if (!b) continue;
        worstN = std::max(worstN, std::fabs(1200 * std::log2(v.ncur[i] / (b->ratio * std::pow(2.0, -2 * 0.95))) - b->cents));
    }
    CHECK(worstH < 1 && worstN < 1, "follow 5 %%: the harmonics on the note, the rest at 5 %% of the way from A2 (%.2f, %.2f cents off)", worstH, worstN);

    // harmonic stretch: +2 semitones at the 8th harmonic
    Run st(33);
    rich(st.c);
    st.c.setTone(0, 0, 0, 2);
    st.c.engine.noteOn(45, 100);
    st.play(0.3);
    const Voice& w = st.c.engine.voice(0);
    const Timbre ts = st.c.brain.at(st.c.brain.cursor());
    int checked = 0; double worst = 0;
    for (int i = 0; i < w.ns; i++) {
        const Block* b = ts.find(w.skey[i]);
        if (!b || b->layer != HARM) continue;
        const double want = std::pow((double)b->slot, 1 + 2.0 / 36);
        worst = std::max(worst, std::fabs(1200 * std::log2(w.scur[i] / want) - b->cents)); checked++;
    }
    CHECK(checked > 5 && worst < 1, "stretch +2: n -> n^(1 + 2/36), the 8th 2 semitones up (%d checked, %.2f cents off)", checked, worst);
}

// ------------------------------------------------------------------------------------------------ EQ, filter, envelopes
static void testEq() {
    auto run = [](const double* eq, double fOct, double res, double fStart, double playS) {
        Run r(21);
        rich(r.c);
        r.c.setEq(eq);
        r.c.setFilter(fOct, res);
        r.c.setFilterEnv(fStart, 0.05, 0.05, 0, 0.2);
        r.c.engine.noteOn(33, 100);
        r.play(playS);
        return layerPowers(r.c, r.c.engine.voice(0));
    };
    const auto flat = eq8({0, 0, 2, 0, 4, 0, 6, 0}), bump = eq8({0, 0, 3.5, 12, 4, 0, 9, 0}), hs = eq8({0, 0, 2, 0, 4, 0, 4, -12});
    const Pw p0 = run(flat.data(), FILTER_OFF, 0, 0, 0.3), pb = run(bump.data(), FILTER_OFF, 0, 0, 0.3), ph = run(hs.data(), FILTER_OFF, 0, 0, 0.3);
    const Pw pf = run(flat.data(), 3, 0, 0, 0.3);
    const Pw early = run(flat.data(), 5, 0, -4, 0.02), late = run(flat.data(), 5, 0, -4, 0.3);
    std::printf("  EQ: harmonics 8+ %.1f -> %.1f dB (bump +12 at 11x); 64+ %.1f -> %.1f dB (high shelf -12); filter at 8x: 64+ %.1f dB\n",
                p0.harm8, pb.harm8, p0.harmHi, ph.harmHi, pf.harmHi);
    std::printf("  filter envelope from 4 octaves under: 64+ %.1f dB at 20 ms, %.1f dB later\n", early.harmHi, late.harmHi);
    CHECK(pb.harm8 - p0.harm8 > 4, "a +12 dB bump lifts the harmonics there (%.1f dB)", pb.harm8 - p0.harm8);
    CHECK(p0.harmHi - ph.harmHi > 9, "a -12 dB high shelf takes the top down (%.1f dB)", p0.harmHi - ph.harmHi);
    CHECK(p0.harmHi - pf.harmHi > 30, "the filter at 3 octaves takes the 64th harmonic and up away (%.1f dB)", p0.harmHi - pf.harmHi);
    CHECK(late.harmHi - early.harmHi > 12, "the filter envelope opens the top as the note goes on (%.1f dB)", late.harmHi - early.harmHi);
    {   // 08a: full resonance peaks about +12 dB near the cutoff, both slopes
        double p12 = -99, p24 = -99;
        for (int i = -40; i <= 10; i++) { p12 = std::max(p12, (double)Engine::filterDb(i / 40.f, 1, 12)); p24 = std::max(p24, (double)Engine::filterDb(i / 40.f, 1, 24)); }
        CHECK(p12 > 10 && p12 < 14 && p24 > 10 && p24 < 14 && std::fabs(Engine::filterDb(-3, 1)) < 0.3, "the filter's resonance (%.1f, %.1f dB)", p12, p24);
    }

    // AMP: sustain -12 dB holds a quarter of the peak; the release takes its time, then silence
    Run a(5);
    a.c.setAmpEnv(0.01, 0.1, -12, 0.3);
    a.c.engine.noteOn(45, 100);
    a.play(0.012);
    const float peak = a.c.engine.voice(0).amp.val;
    a.play(0.3);
    const float hold = a.c.engine.voice(0).amp.val;
    a.c.engine.noteOff(45);
    a.play(0.15);
    const bool mid = a.c.engine.voice(0).sounding;
    a.play(0.25);
    std::printf("  AMP: peak %.2f, sustain %.3f (-12 dB = 0.251), sounding half-way through the release: %d\n", peak, hold, (int)mid);
    CHECK(peak > 0.95f && std::fabs(hold - 0.251f) < 0.01f, "attack to 1, decay to the sustain");
    CHECK(mid && !a.c.engine.voice(0).sounding, "the release ends after its time");
    CHECK(peakOf(a.out, a.out.size() - 2400) < 1e-5, "silence after it");
    const double cr = clickRatio(a.out, 0, a.out.size());
    CHECK(cr < 12, "the envelope clicks (%.1f)", cr);
}

// ------------------------------------------------------------------------------------------------ saving in the set
static void testState() {
    Brain b(77);
    for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
    for (int k = 0; k < 2; k++) { b.pull(MOVE, ADD, 1, 1); b.release(); }
    b.pull(SOUND, ARC2, 0.7, 0.8); b.release();
    for (int k = 0; k < 2; k++) { b.pull(MOVE, ARC2, 0.8, 0.9); b.release(); }
    b.pull(MOVE, PRUNE, 0.5, 0.7); b.release();
    b.setCursor(1.5); b.setMCursor(1); b.setACursor(1.25);
    LaneMarks L[NLANES];
    L[0].marks = {0, 3, 1}; L[0].legs = {4, 2}; L[1].steps = {0, -1, 2, 1, 2, 3}; L[2].marks = {0, 2}; L[2].legs = {3}; L[2].steps = {1, -1, 0};
    std::vector<double> v = encodeState(b, L);
    for (double& x : v) x = (float)x;   // Live may hand back 32-bit floats
    const auto chunks = splitState(v, 41);
    Gather g; std::vector<double> whole; bool got = false;
    for (int k = (int)chunks.size() - 1; k >= 0; k--) got = g.take(k, chunks[k], whole);
    CHECK(got && whole == v, "the stores put back together (%d store(s), %d numbers)", (int)chunks.size(), (int)v.size());
    Brain c(1);
    LaneMarks M[NLANES];
    CHECK(decodeState(whole, c, M), "a saved state reads back");
    bool same = c.count() == b.count() && c.mcount() == b.mcount() && std::fabs(c.cursor() - 1.5) < 1e-6 && c.mcursor() == 1;
    for (int i = 0; same && i < b.count(); i++) {
        const Timbre &x = b.commit(i), &y = c.commit(i);
        same = x.count() == y.count();
        for (int j = 0; same && j < x.count(); j++)
            same = x.blocks[j].id == y.blocks[j].id && std::fabs(x.blocks[j].db - y.blocks[j].db) < 1e-4 && std::fabs(x.blocks[j].ratio / y.blocks[j].ratio - 1) < 1e-6;
    }
    for (int i = 0; same && i < b.mcount(); i++) {
        const MoveState &x = b.move(i), &y = c.move(i);
        same = x.w.size() == y.w.size();
        for (size_t j = 0; same && j < x.w.size(); j++) same = x.w[j].id == y.w[j].id && x.w[j].seed == (y.w[j].seed) && std::fabs(x.w[j].cents - y.w[j].cents) < 1e-3;
    }
    CHECK(same, "the lines, cursors and wobbles come back");
    bool sameA = c.acount() == b.acount() && std::fabs(c.acursor() - 1.25) < 1e-6;
    for (int i = 0; sameA && i < b.acount(); i++) {
        const MoveState &x = b.amp(i), &y = c.amp(i);
        sameA = x.w.size() == y.w.size();
        for (size_t j = 0; sameA && j < x.w.size(); j++)
            sameA = x.w[j].id == y.w[j].id && x.w[j].seed == y.w[j].seed && x.w[j].swell == y.w[j].swell && std::fabs(x.w[j].db - y.w[j].db) < 1e-4;
    }
    CHECK(sameA && b.acount() == 4, "the AMP line and its cursor come back (%d points)", c.acount());
    CHECK(M[0].marks == L[0].marks && M[0].legs == L[0].legs && M[1].steps == L[1].steps && M[2].marks == L[2].marks &&
          M[2].legs == L[2].legs && M[2].steps == L[2].steps, "the road and steps come back (all three lanes)");
    CHECK(c.history() == b.history(), "the undo order comes back (CALM and AMP too)");
    CHECK(c.undo() && c.lastLine() == HIST_CALM && c.undo() && c.lastLine() == AMPL && c.undo() && c.undo() &&
          c.lastLine() == TIMBRE && c.count() == b.count() - 1, "and undoes in order");
    // a new commit after a restore never reuses an id
    c.setCursor(c.count() - 1);
    c.pull(SOUND, ADD, 0.5, 1); c.release();
    uint32_t most = 0; for (int i = 0; i < b.count(); i++) for (const Block& x : b.commit(i).blocks) most = std::max(most, x.id);
    bool fresh = true; for (const Block& x : c.commit(c.count() - 1).blocks) if (!c.commit(c.count() - 2).find(x.id) && x.id <= most) fresh = false;
    CHECK(fresh, "new ids after a restore");
    std::vector<double> bad = v; bad[0] = 1;
    Brain d(5); const int dn = d.count();
    CHECK(!decodeState(bad, d, M) && d.count() == dn, "a wrong list changes nothing");
    // a long line: many stores, still under the limits
    Brain e(3);
    for (int k = 0; k < 40; k++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
    const std::vector<double> ve = encodeState(e, L);
    const auto ce = splitState(ve, 1);
    size_t mostItems = 0; for (const auto& x : ce) mostItems = std::max(mostItems, x.size());
    std::printf("  saving: %d numbers in %d store(s) for 41 commits of ~100 blocks\n", (int)ve.size(), (int)ce.size());
    CHECK(!ce.empty() && mostItems <= (size_t)STORE_MAX, "each store under 30000 numbers");
    // 12h (user 12-13: each store written is a step in Live's undo history): the timbres from store 0 up, the rest from
    // the last store down; a commit rewrites two stores at most; an old save (splitState) still reads back
    {
        auto split2 = [&](const Brain& br, std::vector<std::vector<double>>& out) {
            size_t sp[2];
            std::vector<double> w = encodeState(br, L, sp);
            out = splitState2(w, sp[0], sp[1], 9);
            return w;
        };
        std::vector<std::vector<double>> s0, s1;
        const std::vector<double> w0 = split2(e, s0);
        auto back = [&](const std::vector<std::vector<double>>& st, const std::vector<std::vector<double>>* stale) {
            Gather g2; std::vector<double> wh; bool ok2 = false;
            for (int k = 0; k < STORES_25A; k++) {
                const std::vector<double>& c2 = !st[k].empty() ? st[k] : stale ? (*stale)[k] : st[k];
                if (!c2.empty()) ok2 = g2.take(k, c2, wh) || ok2;
            }
            return ok2 ? wh : std::vector<double>();
        };
        int used = 0; size_t big = 0; for (const auto& x : s0) if (!x.empty()) { used++; big = std::max(big, x.size()); }
        CHECK(back(s0, nullptr) == w0 && big <= (size_t)STORE_MAX, "12h: the new split reads back (%d stores)", used);
        int most2 = 0, over = 0;
        for (int k = 0; k < 6; k++) {
            e.pull(k == 1 ? MOVE : SOUND, ADD, 0.6, 1); e.release();
            const std::vector<double> w1 = split2(e, s1);
            int changed = 0; for (int j = 0; j < STORES_25A; j++) if (!s1[j].empty() && s1[j] != s0[j]) changed++;
            most2 = std::max(most2, changed);
            if (changed > 2) over++;   // (only where the timbres fill a store and start the next)
            // the stores a save leaves alone still hold the last save's parts: they must not get in the way
            CHECK(back(s1, &s0) == w1, "12h: after a commit the stores read back (the untouched ones kept)");
            s0 = s1;
        }
        std::printf("  saving (12h): a commit rewrites at most %d stores (%d of 6 commits more than 2: a store filled)\n", most2, over);
        CHECK(most2 <= 3 && over <= 1, "12h: a commit rewrites two stores at most, three where a store fills (%d, %d)", most2, over);
        e.undo(); const std::vector<double> wu = split2(e, s1);
        CHECK(back(s1, &s0) == wu, "12h: after an undo too");
        Brain f(1); LaneMarks N[NLANES];
        CHECK(decodeState(back(s1, &s0), f, N) && f.count() == e.count(), "12h: and decodes");
        const auto old = splitState(v, 41);
        Gather g3; std::vector<double> wo; bool okO = false;
        for (int k = 0; k < (int)old.size(); k++) okO = g3.take(k, old[k], wo);
        CHECK(okO && wo == v, "12h: a save from before 12h still reads back");
    }
}

// ------------------------------------------------------------------------------------------------ the sound
static void testSound() {
    Run run(5);
    Controller& c = run.c;
    for (int k = 0; k < 4; k++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    c.pull(MOVE, ADD, 0.6, 0.8); c.release();
    g_allocs = 0;
    c.engine.noteOn(48, 100); c.engine.noteOn(55, 100); c.engine.noteOn(60, 100); c.engine.noteOn(63, 100);
    run.play(1.0);
    for (int i = 0; i <= 20; i++) { c.pull(SOUND, ARC2, 0.5, i / 20.0); run.play(0.05); }
    c.release();
    for (int i = 0; i <= 20; i++) { c.pull(MOVE, ADD, 0.5, i / 20.0); run.play(0.05); }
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
    for (int vi = 0; vi < VOICES; vi++) {
        const Voice& v = c.engine.voice(vi);
        float f = 0; for (int i = 0; i < v.ns; i++) if (v.skey[i] == 1) f = v.sampT[i] / std::pow(10.f, v.duck / 20.f);
        for (int i = 0; i < v.ns; i++) if (v.skey[i] != 1) CHECK(v.sampT[i] <= f * 1.0001f, "a sine above the fundamental's undimmed level");
    }

    // clicks: a low note on and off, commits on both lines while it sounds
    Run low(9);
    Controller& d = low.c;
    for (int k = 0; k < 3; k++) { d.pull(SOUND, ADD, 0.5, 1); d.release(); }
    d.engine.noteOn(33, 110);
    low.play(0.6);
    d.pull(SOUND, PRUNE, 1, 1); low.play(0.2); d.release();
    low.play(0.6);
    for (int i = 0; i <= 10; i++) { d.pull(SOUND, ARC2, 0.6, i / 10.0 * 0.7); low.play(0.05); }
    d.release();
    low.play(0.6);
    for (int i = 0; i <= 10; i++) { d.pull(MOVE, ADD, 0.3, i / 10.0 * 0.5); low.play(0.05); }
    d.release();
    low.play(0.6);
    d.engine.noteOff(33);
    low.play(0.3);
    {
        std::vector<float> x(48000);
        for (size_t i = 0; i < x.size(); i++) x[i] = 0.3f * (float)std::sin(2 * kPi * 55 * i / SR);
        const double clean = clickRatio(x, 0, x.size());
        for (size_t i = 24000; i < x.size(); i++) x[i] += 0.01f;
        const double stepped = clickRatio(x, 0, x.size());
        CHECK(clean < 4 && stepped > 12, "the click probe: clean %.1f, with a step %.1f", clean, stepped);
    }
    const double cr = clickRatio(low.out, 0, low.out.size());
    CHECK(cr < 12, "a click (second difference %.1f x its 99th percentile)", cr);
    std::printf("  click ratio, low note through commits on both lines: %.2f\n", cr);

    // road on the timbre line: a held note travels from commit 0 to the last over 1 bar at 120 bpm
    Run rd(13);
    Controller& e = rd.c;
    for (int k = 0; k < 3; k++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
    PlayData pd; LanePlay& lp = pd.lane[TIMBRE]; lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 3; lp.roadBeats[0] = 4; lp.roadBeats[1] = 4;
    e.setPlay(pd);
    e.engine.noteOn(45, 100);
    rd.play(1.0);
    const float mid = e.engine.voicePos[0];
    rd.play(1.2);
    const float end = e.engine.voicePos[0];
    CHECK(std::fabs(mid - 1.5f) < 0.05f && std::fabs(end - 3) < 1e-3f, "the road: at 1 s %.2f (1.5), at 2.2 s %.2f (3)", mid, end);
    CHECK(finite(rd.out), "finite road");

    // sequence on both lines: each new note one step on, on each line; a chord is one step
    Run sq(17);
    Controller& s = sq.c;
    for (int k = 0; k < 2; k++) { s.pull(SOUND, ADD, 0.5, 1); s.release(); }
    for (int k = 0; k < 2; k++) { s.pull(MOVE, ADD, 1, 1); s.release(); }
    PlayData ps;
    ps.lane[TIMBRE].mode = SEQ; ps.lane[TIMBRE].nsteps = 3; ps.lane[TIMBRE].steps[0] = {0, -1, 1}; ps.lane[TIMBRE].steps[1] = {2, -1, 1}; ps.lane[TIMBRE].steps[2] = {1, -1, 1};
    ps.lane[MOTION].mode = SEQ; ps.lane[MOTION].nsteps = 2; ps.lane[MOTION].steps[0] = {2, -1, 1}; ps.lane[MOTION].steps[1] = {0, -1, 1};
    s.setPlay(ps);
    s.engine.noteOn(50, 100); s.engine.noteOn(54, 100); sq.play(0.1);
    CHECK(s.engine.voicePos[0] == 0 && s.engine.voicePos[1] == 0 && s.engine.voiceMPos[0] == 2 && s.engine.voiceMPos[1] == 2, "chord on step 1 of each line");
    s.engine.noteOff(50); s.engine.noteOff(54); sq.play(0.2);
    s.engine.noteOn(52, 100); sq.play(0.1);
    float p2 = -1, m2 = -1; for (int i = 0; i < VOICES; i++) if (s.engine.voice(i).held) { p2 = s.engine.voicePos[i]; m2 = s.engine.voiceMPos[i]; }
    CHECK(p2 == 2 && m2 == 0, "the next note on step 2 of both lines (%.2f, %.2f)", p2, m2);
}

// ------------------------------------------------------------------------------------------------ CPU
static void testCpu() {
    Run run(21);
    Controller& c = run.c;
    for (int k = 0; k < 6; k++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    c.pull(SOUND, ARC2, 1, 0.5); c.release();
    for (int k = 0; k < 3; k++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
    const auto eq = eq8({0, 3, 2, 4, 4, -5, 6, -4});
    c.setEq(eq.data()); c.setFilter(5, 0.3); c.setFilterEnv(-2, 0.01, 0.3, -1, 0.2);
    const int blocks = c.brain.commit(c.brain.count() - 1).count();
    for (int n = 0; n < VOICES; n++) c.engine.noteOn(40 + n * 3, 100);
    run.play(0.2);
    const auto t0 = std::chrono::steady_clock::now();
    run.play(4.0);
    const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::printf("  CPU: 8 voices, %d blocks each, every tone wobbling, EQ and filter on: %.1f %% of one core\n", blocks, 100 * s / 4.0);
}

// the heaviest sound (04f, the user's 70 % in Live): as many tones as a voice plays (256 sines, 48 noise bands)
static void richSound(Controller& c, bool move) {
    for (int k = 0; k < 14; k++) { c.pull(SOUND, ADD, (k % 4) / 3.0, 1); c.release(); }   // (06a: low .. high)
    c.pull(SOUND, ARC2, 1, 1); c.release();
    for (int k = 0; k < 6; k++) { c.pull(SOUND, ADD, (k % 4) / 3.0, 1); c.release(); }
    if (move) for (int k = 0; k < 4; k++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
}
static void testCpuHeavy() {
    for (int pass = 0; pass < 3; pass++) {
        const bool move = pass < 2;
        const int notes = pass == 1 ? 8 : 4;
        Run run(77);
        Controller& c = run.c;
        richSound(c, move);
        const auto eq = eq8({0, 3, 2, 4, 4, -5, 6, -4});
        c.setEq(eq.data()); c.setFilter(5, 0.3); c.setFilterEnv(-2, 0.01, 0.3, -1, 0.2);
        for (int n = 0; n < notes; n++) c.engine.noteOn(36 + n * 5, 100);
        run.play(0.3);
        const auto t0 = std::chrono::steady_clock::now();
        run.play(4.0);
        const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        int ns = 0, nn = 0;
        for (int i = 0; i < VOICES; i++) { ns = std::max(ns, c.engine.voice(i).ns); nn = std::max(nn, c.engine.voice(i).nn); }
        std::printf("  CPU, the heaviest sound (%d sines + %d noise bands a note), %d notes, %s: %.1f %% of one core\n", ns, nn, notes,
                    move ? "every tone wobbling" : "still", 100 * s / 4.0);
    }
}
// Operator-style envelopes and MOVE AMOUNT (04f)
static void testEnv04f() {
    CHECK(std::fabs(envShape(0.5f, 0) - 0.5f) < 1e-6 && envShape(0.5f, 1) > 0.8f && envShape(0.5f, -1) < 0.2f,
          "a bend moves the change early (+) or late (-): mid-way %.2f / %.2f / %.2f", envShape(0.5f, -1), envShape(0.5f, 0), envShape(0.5f, 1));
    bool sEnds = true;
    for (float c : {-1.f, -0.5f, 0.f, 0.5f, 1.f}) if (envShape(0.002f, c) / 0.002f > 0.2f || (1 - envShape(0.998f, c)) / 0.002f > 0.2f) sEnds = false;
    CHECK(sEnds, "every bend still starts and ends flat (RULEBOOK: no corner)");
    EnvP p; p.a = 100; p.d = 100; p.r = 100; p.init = 0.5f; p.peak = 1; p.sus = 0.25f; p.end = 0.1f; p.tail = 50;
    Env e; e.on();
    const float first = e.step(1, p, 0.01f);
    float top = 0; for (int i = 0; i < 99; i++) top = std::max(top, e.step(1, p, 0.01f));
    for (int i = 0; i < 300; i++) e.step(1, p, 0.01f);
    const float sus = e.val;
    e.off(); for (int i = 0; i < 100; i++) e.step(1, p, 0.01f);
    const float end = e.val;
    for (int i = 0; i < 60; i++) e.step(1, p, 0.01f);
    CHECK(std::fabs(first - 0.5f) < 0.01f && std::fabs(top - 1) < 1e-6 && std::fabs(sus - 0.25f) < 1e-3 && std::fabs(end - 0.1f) < 1e-3 && e.stage == 4 && e.val == 0,
          "AMP from its initial level (%.2f) to the peak (%.2f), the sustain (%.2f), the end (%.2f), then out to silence", first, top, sus, end);
    // MOVE AMOUNT at 0: the movement line plays as if nothing moved
    std::vector<float> out[2];
    for (int k = 0; k < 2; k++) {
        Run run(79);
        richSound(run.c, k == 0);
        run.c.setMoveAmount(0);
        for (int n : {40, 47}) run.c.engine.noteOn(n, 100);
        run.play(2.0);
        out[k] = run.out;
    }
    double se = 0, sd = 0;
    for (size_t i = 0; i < out[0].size(); i++) { const double d = out[0][i] - out[1][i]; se += (double)out[1][i] * out[1][i]; sd += d * d; }
    CHECK(10 * std::log10(sd / se + 1e-30) < -100, "MOVE AMOUNT 0: every tone still (%.0f dB from a sound without movement)", 10 * std::log10(sd / se + 1e-30));
}
// the quiet tones' skipping (04f): the same sound with and without it must differ by nothing anyone can hear
static void testQuiet() {
    std::vector<float> out[2];
    for (int k = 0; k < 2; k++) {
        Run run(78);
        Controller& c = run.c;
        c.engine.quietSkip = k == 1;
        richSound(c, true);
        const auto eq = eq8({0, 0, 2, 0, 4, -12, 6, -18});
        c.setEq(eq.data()); c.setFilter(2, 0.4); c.setTone(0, -6, -12, 0);   // a closed filter, harmonics 12 dB down: many tones far down
        for (int n : {33, 45, 52}) c.engine.noteOn(n, 100);
        run.play(3.0);
        c.engine.noteOff(45); run.play(1.0);
        out[k] = run.out;
    }
    double se = 0, sd = 0, pk = 0, pd = 0;
    for (size_t i = 0; i < out[0].size(); i++) {
        const double d = out[0][i] - out[1][i];
        se += (double)out[0][i] * out[0][i]; sd += d * d; pk = std::max(pk, (double)std::fabs(out[0][i])); pd = std::max(pd, std::fabs(d));
    }
    const double rms = 10 * std::log10(sd / std::max(1e-30, se) + 1e-30), peak = 20 * std::log10(pd / std::max(1e-30, pk) + 1e-30);
    CHECK(rms < -90 && peak < -80, "skipping tones 100 dB down (must stay 90 dB under): the difference is %.0f dB under the sound (rms), its peak %.0f dB under its peak", -rms, -peak);
}

// ------------------------------------------------------------------------------------------------ a render to listen to
static void render(const char* path) {
    Run run(1203);
    Controller& c = run.c;
    auto chord = [&](bool on) { for (int n : {45, 52, 57, 60}) on ? c.engine.noteOn(n, 96) : c.engine.noteOff(n); };
    chord(true); run.play(1.5);                                                         // the start
    for (int i = 0; i <= 30; i++) { c.pull(SOUND, ADD, 0.6, i / 30.0); run.play(0.05); } c.release(); run.play(1.0);
    for (int i = 0; i <= 30; i++) { c.pull(SOUND, ARC2, 0.4, i / 30.0 * 0.7); run.play(0.05); } c.release(); run.play(1.0);
    for (int i = 0; i <= 30; i++) { c.pull(MOVE, ADD, 0.5, i / 30.0 * 0.8); run.play(0.05); } c.release(); run.play(3.0);   // movement
    for (int i = 0; i <= 30; i++) { c.pull(SOUND, PRUNE, 0.5, i / 30.0); run.play(0.05); } c.release(); run.play(1.0);
    c.setTone(0, 0, -4, 0); run.play(1.5);                                              // the harmonics 4 dB down (11a)
    c.setTone(0, 0, -4, 1.5); run.play(1.5);                                            // harmonic stretch
    const auto eq = eq8({0, 2, 2, 6, 4, -6, 6, -3});
    c.setEq(eq.data()); c.setFilter(4, 0.5); c.setFilterEnv(-3, 0.02, 0.4, -1, 0.3); c.setAmpEnv(0.01, 0.5, -6, 0.4);
    chord(false); run.play(0.6);
    for (int k = 0; k < 3; k++) { chord(true); run.play(1.0); chord(false); run.play(0.6); }   // the filter envelope per note
    PlayData pd; LanePlay& lp = pd.lane[TIMBRE]; lp.mode = ROADM; lp.nroad = 3; lp.road[0] = 0; lp.road[1] = 4; lp.road[2] = 2; lp.roadBeats[0] = 8; lp.roadBeats[1] = 4;
    c.setPlay(pd);
    chord(true); run.play(7.0); chord(false); run.play(0.8);                             // the road 1 -> 5 -> 3
    writeWav(path, run.out);
    std::printf("  wrote %s (%.1f s, %d + %d commits)\n", path, run.out.size() / SR, c.brain.count(), c.brain.mcount());
}

// AMP DRIFT (06c, user 12-07: "there isnt enough over time tone amplitude movement"): a moving tone's loudness dips over
// its slow swell by up to the knob (synth.h swellDb); 0 is the old behaviour. Measured as the slow part: each tone's mean
// level over 1 s windows, its range over 8 s (4 bars at 120 bpm), averaged over 12 moving tones
static void testSwell() {
    double range[2] = {0, 0};
    for (int k = 0; k < 2; k++) {
        Run r(31);
        rich(r.c);
        for (int i = 0; i < 2; i++) { r.c.pull(MOVE, ADD, 1, 1); r.c.release(); }
        if (k) { r.c.pull(MOVE, ARC2, 1, 1); r.c.release(); }
        r.c.engine.noteOn(45, 100);
        r.play(0.3);
        const Voice& v = r.c.engine.voice(0);
        std::vector<uint32_t> keys;
        for (int i = 0; i < v.ns && keys.size() < 12; i++) if (v.skey[i] != 1 && v.sampT[i] > 0) keys.push_back(v.skey[i]);
        std::vector<std::vector<double>> means(keys.size());
        for (int w = 0; w < 8; w++) {
            std::vector<double> sum(keys.size(), 0);
            for (int t = 0; t < 20; t++) {
                r.play(0.05);
                for (size_t j = 0; j < keys.size(); j++)
                    for (int i = 0; i < v.ns; i++) if (v.skey[i] == keys[j]) sum[j] += 20 * std::log10(std::max(1e-9f, v.sampT[i]));
            }
            for (size_t j = 0; j < keys.size(); j++) means[j].push_back(sum[j] / 20);
        }
        for (auto& m : means) range[k] += (*std::max_element(m.begin(), m.end()) - *std::min_element(m.begin(), m.end())) / means.size();
        CHECK(finite(r.out) && peakOf(r.out) <= LIMIT + 1e-4, "AMP line %d plays clean", k);
    }
    std::printf("  AMP line: moving tones' slow loudness (1 s means) over 4 bars spans %.1f dB still, %.1f dB after a full AMP pull (%.0f dB)\n", range[0], range[1], DRIFT_TOP);
    CHECK(range[1] > range[0] + 6, "the AMP line widens the tones' loudness over time");   // (08b: another test sound, +7.7 dB)
}


// ------------------------------------------------------------------------------------------------ the limiter (07b)
// The audit (project files shaper/audit/AUDIT.md item 1): the old limiter cut in one sample on the sample peak. Now:
// a true-peak look-ahead safety limiter (limiter.h); voice levels unchanged (user 12-08: no turn-down by note count).
// ------------------------------------------------------------------------------------------------ build 08a
// SPEED scales every wobble's rate; layer envelopes shape their own layer; each line its own Seq order; CALM steadies
// the AMP drift in the sound; GAIN before the limiter.
static double wobbleRate(double speed) {   // how far the tones' wobble phases travel in 1 s
    Run r(41);
    rich(r.c);
    r.c.pull(MOVE, ADD, 1, 1); r.c.release();
    r.c.setSpeed(speed);
    r.c.engine.noteOn(45, 100);
    r.play(0.2);
    const Voice& v = r.c.engine.voice(0);
    std::vector<std::pair<uint32_t, double>> p0;
    for (int i = 0; i < v.ns; i++) p0.push_back({v.skey[i], v.sph[i]});
    r.play(1.0);
    double sum = 0; int n = 0;
    for (auto& x : p0) for (int i = 0; i < v.ns; i++) if (v.skey[i] == x.first) { sum += v.sph[i] - x.second; n++; }
    return n ? sum / n : 0;
}
// 08b (user 12-08: "seamless blendy when I'm choosing the area"; "spread to also govern the blend")
static void test08b() {
    // what a full pull at `along` sounds like (the plan at t = 1, as an ear profile)
    auto heard = [](Brain& b, int arc, double along) {
        b.pull(SOUND, arc, along, 1);
        const Plan& p = b.previewPlan();
        EarProfile e;
        for (const Entry& en : p.e) {
            const double g = entryGain(en, 1);
            if (g <= 0) continue;
            Block x; x.ratio = en.ratio; x.cents = en.centsB; x.db = en.dbB + 20 * std::log10(g);
            e.add(x);
        }
        return e;
    };
    const char* AN[3] = {"+", "blend", "-"};
    for (int arc = 0; arc < 3; arc++) {
        double small = 0, big = 0, worst = 0; int n = 0;
        for (uint64_t seed = 1; seed <= 6; seed++, n++) {
            Brain b(seed);
            for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, k * 0.5, 1); b.release(); }
            b.pull(SOUND, arc, 0.3, 1);
            EarProfile prev = heard(b, arc, 0.3);
            for (int i = 1; i <= 40; i++) {   // the dot slid in 0.5 % steps: each step a small change
                const EarProfile e = heard(b, arc, 0.3 + i * 0.005);
                const double d = e.dist(prev);
                small += d; worst = std::max(worst, d);
                prev = e;
            }
            big += heard(b, arc, 0.3).dist(heard(b, arc, 0.7));
            b.release();
        }
        small /= n * 40; big /= n;
        std::printf("  08b %s: a 0.5 %% slide changes the sound %.3f on average (worst %.3f); 30 %% -> 70 %% %.2f\n", AN[arc], small, worst, big);
        CHECK(worst < 0.1 * big && small < 0.05 * big, "%s glides: a small slide is a small change (worst %.3f of %.2f)", AN[arc], worst, big);
    }
    {   // blend keeps to SPREAD around its aim: tones far from it keep their level
        Brain b(4);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, k * 0.5, 1); b.release(); }
        b.setSpread(SPREAD_LO);
        const Timbre before = b.commit(b.count() - 1);
        b.pull(SOUND, ARC2, 0.5, 1); b.release();   // aim: 3.5 octaves over the note
        const Timbre after = b.commit(b.count() - 1);
        int farKept = 0, far = 0, nearNew = 0, farNew = 0;
        for (const Block& x : before.blocks) {
            const double o = std::log2(std::max(1.0, x.ratio));
            if (std::fabs(o - 3.5) < 1.5) continue;
            far++;
            const Block* y = after.find(x.id);
            if (y && std::fabs(y->db - x.db) < 1e-3) farKept++;
        }
        for (const Block& y : after.blocks) if (!before.find(y.id)) (std::fabs(std::log2(std::max(1.0, y.ratio)) - 3.5) < 1.5 ? nearNew : farNew)++;
        std::printf("  08b blend in the middle, SPREAD %.1f: %d of %d tones 1.5 oct or more off the aim kept; new tones %d near, %d far\n", SPREAD_LO, farKept, far, nearNew, farNew);
        CHECK(far > 0 && farKept == far && nearNew > 0 && farNew == 0, "blend changes only around its aim");
    }
}

static void test08a() {
    // SPEED
    const double r0 = wobbleRate(GLUE_TURN), r1 = wobbleRate(GLUE_TURN / 2), r2 = wobbleRate(SPEED_HI);
    std::printf("  SPEED: wobble turns a second %.2f at %.2f s, %.2f at %.2f s, %.2f at %.2f s\n", r0, GLUE_TURN, r1, GLUE_TURN / 2, r2, SPEED_HI);
    CHECK(r0 > 0 && std::fabs(r1 / r0 - 2) < 0.02 && std::fabs(r2 / r0 - GLUE_TURN / SPEED_HI) < 0.02, "SPEED scales every wobble's rate");
    // layer envelopes: flat at the start (no change); the noise layer's sustain at -60 dB takes the noise away
    {
        auto noisePow = [](bool shaped, double& harm) {
            Run r(43);
            rich(r.c);
            if (shaped) r.c.setLayerEnv(NOISE, 0, 0.005, 0, 0.05, -60, 0.08, -60, 0, 0, 0);
            r.c.engine.noteOn(45, 100);
            r.play(0.5);
            const Voice& v = r.c.engine.voice(0);
            double n = 0; harm = 0;
            for (int i = 0; i < v.nn; i++) n += (double)v.namp[i] * v.namp[i];
            for (int i = 0; i < v.ns; i++) harm += (double)v.samp[i] * v.samp[i];
            CHECK(finite(r.out), "layer envelope run is clean");
            return n;
        };
        double h0, h1;
        const double n0 = noisePow(false, h0), n1 = noisePow(true, h1);
        std::printf("  layer envelopes: the noise layer %.1f dB -> %.1f dB at a -60 dB sustain; the sines %.2f dB\n",
                    10 * std::log10(n0 + 1e-30), 10 * std::log10(n1 + 1e-30), 10 * std::log10(h1 / h0));
        CHECK(n0 > 0 && n1 < n0 * 1e-5 && std::fabs(10 * std::log10(h1 / h0)) < 0.01, "a layer envelope shapes its own layer only");
        Run a(43), b(43);
        rich(a.c); rich(b.c);
        b.c.setLayerEnv(HARM, 0, 0.005, 0, 0.3, 0, 0.08, 0, 0, 0, 0);   // (flat: the start)
        a.c.engine.noteOn(45, 100); b.c.engine.noteOn(45, 100);
        a.play(0.3); b.play(0.3);
        double diff = 0; for (size_t i = 0; i < a.out.size(); i++) diff = std::max(diff, (double)std::fabs(a.out[i] - b.out[i]));
        CHECK(diff < 1e-6, "the default layer envelopes (08b: 0 ms up, 2 s down) change nothing against flat ones (%.1e)", diff);
    }
    // 08b: the live partials (the EQ display's grey lines) are what the newest note plays now
    {
        Run r(44);
        rich(r.c);
        std::vector<double> lv; int ln = 0;
        CHECK(r.c.engine.readLive(lv, ln) && ln == -1 && lv.empty(), "live partials: nothing sounds, none");
        r.c.engine.noteOn(45, 100); r.play(0.2);
        r.c.engine.noteOn(57, 100); r.play(0.2);
        CHECK(r.c.engine.readLive(lv, ln) && ln == 57 && lv.size() >= 8, "live partials: the newest note's (%d, %d tones)", ln, (int)lv.size() / 2);
        double top = -1e9, fund = -1e9;
        for (size_t i = 0; i + 1 < lv.size(); i += 2) { top = std::max(top, lv[i + 1]); if (std::fabs(lv[i]) < 0.02) fund = std::max(fund, lv[i + 1]); }
        CHECK(top <= 1e-6 && top > -1 && fund > -60, "live partials: the loudest at 0 dB, the fundamental there (%.1f dB)", fund);
        // a layer envelope shows at once: the harmonic layer held at silence takes its tones off the picture
        const int all = (int)lv.size() / 2;
        r.c.setLayerEnv(HARM, 0, 0, -60, 0, -60, 0.08, -60, 0, 0, 0);
        r.play(0.15);
        CHECK(r.c.engine.readLive(lv, ln) && (int)lv.size() / 2 < all, "live partials: the harmonic layer's envelope at silence takes its tones away (%d -> %d)", all, (int)lv.size() / 2);
        r.c.engine.noteOff(45); r.c.engine.noteOff(57); r.play(3);
        CHECK(r.c.engine.readLive(lv, ln) && ln == -1, "live partials: none once the notes have ended");
    }
    // each line its own order: timbre Up, AMP Down, both stepping on one note
    {
        Run sq(17);
        Controller& s = sq.c;
        for (int k = 0; k < 3; k++) { s.pull(SOUND, ADD, 0.5, 1); s.release(); }
        for (int k = 0; k < 3; k++) { s.pull(MOVE, ARC2, 1, 0.5 + 0.1 * k); s.release(); }
        PlayData ps;
        ps.lane[TIMBRE].mode = SEQ; ps.lane[TIMBRE].nsteps = 4; ps.lane[TIMBRE].order = UP;
        ps.lane[AMPL].mode = SEQ; ps.lane[AMPL].nsteps = 4; ps.lane[AMPL].order = DOWN;
        for (int i = 0; i < 4; i++) { ps.lane[TIMBRE].steps[i] = {(float)i, -1, 1}; ps.lane[AMPL].steps[i] = {(float)i, -1, 1}; }
        s.setPlay(ps);
        std::vector<float> t, a;
        for (int k = 0; k < 3; k++) {
            s.engine.noteOn(48, 100); sq.play(0.05);
            for (int i = 0; i < VOICES; i++) if (s.engine.voice(i).held) { t.push_back(s.engine.voicePos[i]); a.push_back(s.engine.voiceAPos[i]); }
            s.engine.noteOff(48); sq.play(0.05);
        }
        CHECK(t == std::vector<float>({0, 1, 2}) && a == std::vector<float>({3, 2, 1}), "each line its own order (timbre %.0f %.0f %.0f, AMP %.0f %.0f %.0f)",
              t.size() > 2 ? t[0] : -1.f, t.size() > 2 ? t[1] : -1.f, t.size() > 2 ? t[2] : -1.f, a.size() > 2 ? a[0] : -1.f, a.size() > 2 ? a[1] : -1.f, a.size() > 2 ? a[2] : -1.f);
    }
    // CALM steadies the drift in the sound: a tone's 1 s loudness means spread less after a full CALM
    {
        auto spread = [](bool calm) {
            Run r(31);
            rich(r.c);
            r.c.pull(MOVE, ARC2, 1, 1); r.c.release();
            if (calm) { r.c.pull(MOVE, PRUNE, 1, 1); r.c.release(); }
            r.c.engine.noteOn(45, 100);
            r.play(0.3);
            const Voice& v = r.c.engine.voice(0);
            std::vector<uint32_t> keys;
            for (int i = 0; i < v.ns && keys.size() < 12; i++) if (v.skey[i] != 1 && v.sampT[i] > 0) keys.push_back(v.skey[i]);
            double range = 0;
            std::vector<std::vector<double>> means(keys.size());
            for (int w = 0; w < 8; w++) {
                std::vector<double> sum(keys.size(), 0);
                for (int t = 0; t < 20; t++) {
                    r.play(0.05);
                    for (size_t j = 0; j < keys.size(); j++)
                        for (int i = 0; i < v.ns; i++) if (v.skey[i] == keys[j]) sum[j] += 20 * std::log10(std::max(1e-9f, v.sampT[i]));
                }
                for (size_t j = 0; j < keys.size(); j++) means[j].push_back(sum[j] / 20);
            }
            for (auto& m : means) range += (*std::max_element(m.begin(), m.end()) - *std::min_element(m.begin(), m.end())) / means.size();
            return range;
        };
        const double d0 = spread(false), d1 = spread(true);
        std::printf("  CALM: drifting tones' slow loudness spans %.1f dB, after a full CALM %.1f dB\n", d0, d1);
        CHECK(d0 > 8 && d1 < 1, "a full CALM makes the drift steady");
    }
    // GAIN: -inf is silence, +6 dB is twice as loud (under the limiter)
    {
        auto peak = [](double db) {
            Run r(5);
            r.c.setGain(db);
            r.c.setAmpEnv(0.005, 0.3, -12, 0.08);
            r.c.engine.noteOn(45, 60);
            r.play(0.5);
            return peakOf(r.out, (size_t)(0.3 * SR));
        };
        const double p0 = peak(0), p6 = peak(6), pOff = peak(-100);
        std::printf("  GAIN: 0 dB peak %.3f, +6 dB %.3f, off %.6f\n", p0, p6, pOff);
        CHECK(std::fabs(p6 / p0 - 2) < 0.05 && pOff < 1e-6, "GAIN: +6 dB doubles, off is silence");
    }
}

static double truePeak8(const std::vector<float>& x, size_t a, size_t b) {   // 8x windowed-sinc check (not the limiter's own 4x)
    double tp = 0;
    for (size_t i = std::max<size_t>(a, 32); i + 32 < b && i + 32 < x.size(); i++) {
        tp = std::max(tp, (double)std::fabs(x[i]));
        for (int k = 1; k < 8; k++) {
            const double t = k / 8.0; double s = 0;
            for (int j = -16; j <= 16; j++) { const double u = j - t; s += x[i + j] * std::sin(kPi * u) / (kPi * u) * (0.5 + 0.5 * std::cos(kPi * u / 17)); }
            tp = std::max(tp, std::fabs(s));
        }
    }
    return tp;
}
static void testLimiter() {
    {   // 1. below the ceiling it is a pure delay of exactly LIMIT_LATENCY samples
        TruePeakLimiter lim; lim.prepare(SR, LIMIT, LIMIT_REL_S);
        std::vector<float> y;
        for (int i = 0; i < 400; i++) y.push_back(lim.process(i == 10 ? 0.5f : 0.f));
        int at = -1; for (int i = 0; i < 400; i++) if (y[i] != 0) { CHECK(at < 0, "one sample out"); at = i; }
        CHECK(at == 10 + LIMIT_LATENCY && y[at] == 0.5f, "below the ceiling: the same sample %d samples later (got %d, %.3f)", LIMIT_LATENCY, at - 10, at >= 0 ? y[at] : 0.f);
    }
    {   // 2. hard material: bursts of a high, peaky tone up to +9 dBFS (inter-sample peaks over the samples)
        TruePeakLimiter lim; lim.prepare(SR, LIMIT, LIMIT_REL_S);
        std::vector<float> y, g;
        for (int i = 0; i < (int)SR; i++) {
            const double t = i / SR, env = (i / 4800) % 2 ? 2.8 : 0.3;
            const float x = (float)(env * (0.6 * std::sin(2 * kPi * 11025.3 * t + 0.4) + 0.4 * std::sin(2 * kPi * 5512.7 * t)));
            y.push_back(lim.process(x)); g.push_back(lim.gain());
        }
        const double tp = truePeak8(y, 0, y.size());
        double bend = 0; for (size_t i = 2; i < g.size(); i++) bend = std::max(bend, (double)std::fabs(g[i] - 2 * g[i - 1] + g[i - 2]));
        CHECK(20 * std::log10(tp / LIMIT) < 0.3, "true peak at most 0.3 dB over the ceiling on +9 dBFS bursts (%+.2f dB)", 20 * std::log10(tp / LIMIT));
        CHECK(bend < 2e-3, "the gain bends smoothly (largest second difference %.5f)", bend);
        std::printf("  limiter on +9 dBFS bursts: true peak %+.2f dB re the ceiling, gain's largest bend %.5f\n", 20 * std::log10(tp / LIMIT), bend);
    }
    {   // 3. the heaviest sound as an 8-note chord (the limiter works here: chords add up, user 12-08), no allocation
        Run run(3);
        Controller& c = run.c;
        richSound(c, true);
        for (int n : {40, 47, 52, 56, 59, 64, 68, 71}) c.engine.noteOn(n, 100);
        g_allocs = 0;
        run.play(4.0);
        const double tp = truePeak8(run.out, (size_t)(0.1 * SR), run.out.size());
        CHECK(g_allocs == 0, "no allocation with the limiter (%ld)", g_allocs);
        CHECK(20 * std::log10(tp / LIMIT) < 0.3, "8 heavy notes: true peak under the ceiling (%+.2f dB re it)", 20 * std::log10(tp / LIMIT));
        std::printf("  8 notes of the heaviest sound: true peak %+.2f dB re the ceiling\n", 20 * std::log10(tp / LIMIT));
    }
}

// ------------------------------------------------------------------------------------------------ 08b: SWEEP
// CPU (08c): a voice that only wobbles works its targets out every other block; in the block between, each tone's
// ratio and level carry on by their last step. What that changes, tone by tone, against the same run worked out every
// block, block by block (the heaviest moving sound; the EQ / filter scene): HAND-PICKED limits under hearing, pitch
// within 1 cent and level within 0.3 dB of the old run at every block (tones 60 dB under the loudest left out), the
// sound's level within 0.05 dB. 08d: the level limit 0.4 dB, HAND-PICKED (08d's arcs deal a different heaviest sound,
// measured 0.34 dB on one tone in one block; 08c's sound measured under 0.3)
static void testHalveControl() {
    // 12a: gliding voices too (scene 1's filter envelope moves every block; scene 2 plays on a TIMBRE road with an AMP drift)
    for (int scene = 0; scene < 4; scene++) {
        Run r[2] = {Run(scene == 1 ? 21 : 77), Run(scene == 1 ? 21 : 77)};
        for (int k = 0; k < 2; k++) {
            Controller& c = r[k].c;
            c.engine.halveControl = k == 1;
            c.engine.noteFree = false;   // (12c: a note's own place is a fixed phase, which halving does not touch: the
                                         // scenes as measured at 12a; testNoteFree checks the places)
            if (scene == 0) richSound(c, true);
            else if (scene >= 2) {
                richSound(c, scene == 2);
                if (scene == 2) { c.pull(MOVE, ARC2, 1, 1); c.release(); }
                PlayData pd; LanePlay& lp = pd.lane[TIMBRE]; lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = c.brain.count() - 1;
                lp.roadBeats[0] = 4; lp.roadBeats[1] = 4;   // (2 s: the place glides for the whole run)
                c.setPlay(pd);
            } else {
                for (int i = 0; i < 6; i++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
                for (int i = 0; i < 3; i++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
                const auto eq = eq8({0, 3, 2, 4, 4, -5, 6, -4});
                c.setEq(eq.data()); c.setFilter(5, 0.3); c.setFilterEnv(-2, 0.01, 0.3, -1, 0.2);
            }
            c.engine.noteOn(45, 100);
        }
        std::map<uint32_t, std::vector<std::pair<double, double>>> hist;   // the full run's tones: cents, dB, the last blocks
        std::map<uint32_t, std::pair<int, int>> bornA, bornH;   // (12a) each tone's first and last block in each run
        constexpr int YOUNG = 20;
        std::map<uint32_t, std::pair<std::pair<double, double>, int>> histH;   // (12a) the halved run's tones, last block
        std::map<uint32_t, std::tuple<double, int, double>> phA;   // (12a) the full run's wobble places: last, its block, fastest rate
        double slip = 0;
        double outC = 0, outD = 0, errC = 0, errD = 0; int n = 0;
        for (int b = 0; b < 3000; b++) {
            r[0].play(BLOCK / SR); r[1].play(BLOCK / SR);
            const Voice& a = r[0].c.engine.voice(0);
            const Voice& h = r[1].c.engine.voice(0);
            float top = 0; for (int i = 0; i < a.ns; i++) top = std::max(top, a.samp[i]);
            // 12a: a tone that starts (or comes back) on a road starts on the next worked-out block, up to one block (0.7 ms)
            // late, and its first glide in from silence is then a block behind: tones are compared once they have sounded
            // YOUNG blocks in both runs (HAND-PICKED 20: 14 ms, three of the 5 ms glides)
            auto age = [&](std::map<uint32_t, std::pair<int, int>>& m, uint32_t key) {
                auto& e = m[key]; if (e.second == b && b > 0) return; if (e.second != b - 1 || b == 0) e.first = b; e.second = b; };
            for (int i = 0; i < a.ns; i++) age(bornA, a.skey[i]);
            for (int j = 0; j < h.ns; j++) age(bornH, h.skey[j]);
            for (int i = 0; i < a.ns; i++) {
                if (b - bornA[a.skey[i]].first < YOUNG || !bornH.count(a.skey[i]) || bornH[a.skey[i]].second != b || b - bornH[a.skey[i]].first < YOUNG) continue;
                auto& q = hist[a.skey[i]];
                q.push_back({1200 * std::log2((double)a.scur[i]), 20 * std::log10(std::max(1e-9f, a.samp[i]))});
                if (q.size() > 4) q.erase(q.begin());
                if (a.samp[i] < top * 1e-3f || q.size() < 4) continue;   // (60 dB under the loudest: not heard against it)
                double c0 = 1e9, c1 = -1e9, d0 = 1e9, d1 = -1e9;
                for (auto& e : q) { c0 = std::min(c0, e.first); c1 = std::max(c1, e.first); d0 = std::min(d0, e.second); d1 = std::max(d1, e.second); }
                for (int j = 0; j < h.ns; j++) if (h.skey[j] == a.skey[i]) {
                    // (12a: a tone fading out after its plan left it keeps the pitch it last had, which on a road can be a
                    // block's glide apart between the runs: judged while it is played)
                    if (!a.sseen[i] || !h.sseen[j]) continue;
                    const double ch = 1200 * std::log2((double)h.scur[j]), dh = 20 * std::log10(std::max(1e-9f, h.samp[j]));
                    // (12a) the halved run's last block against the full run's last four: a block early to two late
                    auto& hp = histH[a.skey[i]];
                    if (hp.second == b - 1) {
                        outC = std::max(outC, std::max(c0 - hp.first.first, hp.first.first - c1));
                        outD = std::max(outD, std::max(d0 - hp.first.second, hp.first.second - d1));
                    }
                    hp = {{ch, dh}, b};
                    {   // (12a) how far apart the two runs' wobbles are in time: their places on the curve, in blocks of its rate
                        // (a glide's two curves run at its weights, t and 1 - t: measured against the fastest it has run)
                        auto& pa = phA[a.skey[i]];
                        if (std::get<1>(pa) == b - 1) std::get<2>(pa) = std::max(std::get<2>(pa), a.sph[i] - std::get<0>(pa));
                        if (std::get<2>(pa) > 1e-6) slip = std::max(slip, std::fabs(a.sph[i] - h.sph[j]) / std::get<2>(pa));
                        std::get<0>(pa) = a.sph[i]; std::get<1>(pa) = b;
                    }
                    errC = std::max(errC, std::fabs(ch - q.back().first)); errD = std::max(errD, std::fabs(dh - q.back().second));
                    n++;
                }
            }
        }
        const double lvl = 20 * std::log10(rmsOf(r[1].out) / rmsOf(r[0].out));
        std::printf("  CPU: targets every other block (scene %d): each tone's pitch within %.2f cents and level within %.2f dB of every block's"
                    " (%.2f cents, %.2f dB outside it a block early to two late; wobbles within %.2f blocks); the sound's level %+.3f dB (%d checks)\n", scene, errC, errD, outC, outD, slip, lvl, n);
        // 12a: on a road (scene 2) a tone that starts between two worked-out blocks starts one block (0.7 ms) late, and a
        // wobble whose rate glides with the place is summed over two blocks at the newer rate: its random curve runs a little
        // behind or ahead of the every-block run's (a fast wobble moves ~3 cents a block, so the cents differ by that much
        // though nothing new is heard). Judged there by how far apart the wobbles are in time: under 4 blocks (2.7 ms, about
        // 5 % of the quickest turn, 50 ms; HAND-PICKED; measured 3.0 at 12a), and the sound's level; scene 3 (the same road,
        // no movement) block by block like the others
        // 13d (user 12-14 13:13: the control block 32 -> 64 samples, so a moving voice works out every 128): a block's
        // step is twice as long, so the halved run sits up to about twice as far from the every-block run (measured 1.35
        // cents, 0.68 dB at its worst block; under the 5 ms glides, the sound's level and spectrum as before):
        // HAND-PICKED 2 cents, 1 dB (were 1 and 0.4)
        const bool ok = scene == 2 ? slip < 4 : errC < 2 && errD < 1;
        CHECK(n > 10000 && ok && std::fabs(lvl) < 0.05, "every other block: the tones' pitch and level as before (scene %d)", scene);
        CHECK(finite(r[1].out), "finite");
    }
}

// LAYER CUTS (08c, agreed 12-08, mockup v23): a low and a high cut per layer in fixed Hz, 12 or 24 dB per octave; a tone's
// level times the cut's curve at its pitch; the dominance cap and the level keeper do not see it
static void testCuts() {
    CHECK(std::fabs(20 * std::log10(cutGain(300, 300, 12, CUT_HI_OFF, 12)) + 3.01) < 0.02 &&
          std::fabs(20 * std::log10(cutGain(150, 300, 12, CUT_HI_OFF, 12)) + 12.3) < 0.1 &&
          std::fabs(20 * std::log10(cutGain(150, 300, 24, CUT_HI_OFF, 12)) + 24.1) < 0.1 &&
          std::fabs(20 * std::log10(cutGain(8000, CUT_LO_OFF, 12, 4000, 24)) + 24.1) < 0.1 && cutGain(1000, CUT_LO_OFF, 12, CUT_HI_OFF, 24) == 1,
          "the cuts' curves: -3 dB at the cut, an octave past it -12 / -24 dB, off = 1");
    double noiseLow[2] = {0, 0}, noiseHigh[2] = {0, 0}, harm[2] = {0, 0};
    for (int k = 0; k < 2; k++) {
        Run r(77);
        richSound(r.c, false);
        if (k) { r.c.setCut(NOISE, false, 600, 24); r.c.setCut(HARM, false, 400, 24); }
        r.c.engine.noteOn(45, 100);   // A2, 110 Hz
        r.play(1.0);
        const Voice& v = r.c.engine.voice(0);
        for (int i = 0; i < v.nn; i++) { const double hz = 110 * v.nratio[i], p = (double)v.namp[i] * v.namp[i]; if (hz < 250) noiseLow[k] += p; else if (hz > 2400) noiseHigh[k] += p; }
        for (int i = 0; i < v.ns; i++) if (v.slay[i] == HARM && 110 * v.sratio[i] > 1600) harm[k] += (double)v.samp[i] * v.samp[i];
        CHECK(finite(r.out), "cuts %d: finite", k);
    }
    const double dLow = 10 * std::log10(noiseLow[1] / noiseLow[0]), dHigh = 10 * std::log10(noiseHigh[1] / noiseHigh[0]), dH = 10 * std::log10(harm[1] / harm[0]);
    std::printf("  cuts: noise under 250 Hz %.1f dB, over 2.4 kHz %.1f dB; harmonics over 1.6 kHz %.1f dB (the fundamental cut)\n", dLow, dHigh, dH);
    CHECK(dLow < -24 && std::fabs(dHigh) < 0.5, "the noise layer's low cut at 600 Hz: the low bands down, the high ones as they were");
    CHECK(std::fabs(dH) < 0.5, "a low cut on the harmonics leaves the high harmonics (the cap does not follow the cut fundamental)");
}

// ROAD ORDER (08c, agreed 12-08): up = first marker to last; down = last to first, each leg keeping its time; random =
// each note from a random marker, on to the last
static void testRoadOrder() {
    Run rd(41);
    Controller& e = rd.c;
    for (int k = 0; k < 4; k++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
    PlayData pd; LanePlay& lp = pd.lane[TIMBRE];
    lp.mode = ROADM; lp.nroad = 3; lp.road[0] = 0; lp.road[1] = 3; lp.road[2] = 1; lp.roadBeats[0] = 4; lp.roadBeats[1] = 2;   // 2 s, 1 s
    lp.order = DOWN;
    e.setPlay(pd);
    e.engine.noteOn(45, 100);
    rd.play(0.5); const float a = e.engine.voicePos[0];
    rd.play(1.5); const float b = e.engine.voicePos[0];
    rd.play(1.5); const float c = e.engine.voicePos[0];
    CHECK(std::fabs(a - 2) < 0.06f && std::fabs(b - 1.5f) < 0.06f && std::fabs(c) < 1e-3f,
          "road down: 1 -> 3 in 1 s, 3 -> 0 in 2 s (0.5 s %.2f (2), 2 s %.2f (1.5), 3.5 s %.2f (0))", a, b, c);
    e.engine.noteOff(45); rd.play(1.0);
    lp.order = RANDOM; e.setPlay(pd);
    int seen[3] = {0, 0, 0}, repeats = 0, last = -1;
    bool onRoad = true;
    for (int n = 0; n < 24; n++) {
        e.engine.noteOn(45 + (n % 5), 100); rd.play(0.02);
        float p = -1; for (int i = 0; i < VOICES; i++) if (e.engine.voice(i).held) p = e.engine.voicePos[i];
        int k = -1; for (int m = 0; m < 3; m++) if (std::fabs(p - lp.road[m]) < 0.1f) k = m;
        if (k < 0) onRoad = false; else { seen[k]++; if (k == last) repeats++; last = k; }
        e.engine.noteOff(45 + (n % 5)); rd.play(0.3);
    }
    CHECK(onRoad && seen[0] && seen[1] && seen[2] && repeats == 0, "road random: every note starts on a marker, each one met, never the same twice running (%d %d %d)", seen[0], seen[1], seen[2]);
    lp.order = UP; e.setPlay(pd);
    e.engine.noteOn(45, 100); rd.play(1.0);
    float p = -1; for (int i = 0; i < VOICES; i++) if (e.engine.voice(i).held) p = e.engine.voicePos[i];
    CHECK(std::fabs(p - 1.5f) < 0.06f, "road up as before: at 1 s %.2f (1.5)", p);
    CHECK(finite(rd.out), "finite road orders");
}

static void testSweep() {
    auto oct = [](const Block& x) { return std::log2(std::max(1.0, (double)x.ratio)); };
    {   // ADD: the band picks among candidates dealt once at the press
        Brain b(21);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        const Timbre base = b.commit(b.count() - 1);
        b.sweep(ADD, 0.5, 0.5, 0);
        const int pool = b.sweepPoolSize();
        CHECK(pool >= 100, "ADD: the press deals a pool of candidates (%d)", pool);
        b.sweep(ADD, 0.2, 0.4, 1);
        std::vector<uint32_t> narrow;
        for (const Block& x : b.previewTarget().blocks) if (!base.find(x.id)) narrow.push_back(x.id);
        bool inside = !narrow.empty();
        for (const Block& x : b.previewTarget().blocks) if (!base.find(x.id)) inside = inside && oct(x) >= 0.2 * SWEEP_TOP - 1e-9 && oct(x) <= 0.4 * SWEEP_TOP + 1e-9;
        CHECK(inside, "ADD: only tones inside the band come in (%d)", (int)narrow.size());
        b.sweep(ADD, 0.1, 0.6, 1);
        int kept = 0; for (uint32_t id : narrow) if (b.previewTarget().find(id)) kept++;
        CHECK(kept == (int)narrow.size() && b.sweepPoolSize() == pool, "ADD: widening keeps the same tones (nothing reshuffles, %d of %d)", kept, (int)narrow.size());
        b.sweep(ADD, 0.2, 0.4, 1);
        int same = 0; for (const Block& x : b.previewTarget().blocks) if (!base.find(x.id)) same++;
        CHECK(same == (int)narrow.size(), "ADD: and narrowing back brings back the same set");
        b.sweep(ADD, 0.2, 0.4, 0);
        CHECK(!b.release() && b.count() == 4, "let go in the middle: nothing committed");
        b.sweep(ADD, 0.2, 0.4, 0.8);
        CHECK(b.release() && b.count() == 5 && b.commit(4).count() > base.count(), "let go out: a commit with the band's tones");
    }
    {   // PRUNE: only the band's tones go, more of them further out
        Brain b(22);
        for (int k = 0; k < 4; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        const Timbre base = b.commit(b.count() - 1);
        b.sweep(PRUNE, 0.5, 0.5, 0);
        b.sweep(PRUNE, 0.3, 0.7, 0.5); const int half = b.pullK();
        b.sweep(PRUNE, 0.3, 0.7, 1.0); const int full = b.pullK();
        int inBand = 0, outGone = 0;
        for (size_t i = 1; i < base.blocks.size(); i++) {
            const Block& x = base.blocks[i];
            const bool in = oct(x) >= 0.3 * SWEEP_TOP && oct(x) <= 0.7 * SWEEP_TOP;
            if (in) inBand++;
            if (!in && !b.previewTarget().find(x.id)) outGone++;
        }
        CHECK(full == inBand && half == full && outGone == 0, "PRUNE: the band's %d tones go, none outside (%d)", full, outGone);
        b.sweep(PRUNE, 0.3, 0.7, 0.5);
        CHECK(std::fabs(b.strength() - 0.5) < 1e-9, "09a PRUNE: half way out the band's tones are half as loud (all together: %.2f)", b.strength());
        b.sweep(PRUNE, 0.3, 0.7, 1.0);
        CHECK(b.release() && b.commit(b.count() - 1).count() == base.count() - full, "PRUNE: all the way commits without them");
    }
    {   // BLEND: outside the band nothing changes
        Brain b(23);
        for (int k = 0; k < 4; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        const Timbre base = b.commit(b.count() - 1);
        b.sweep(ARC2, 0.5, 0.5, 0);
        b.sweep(ARC2, 0.4, 0.8, 1);
        bool outside = true;
        for (const Block& x : base.blocks) {
            const bool in = x.id != base.blocks[0].id && oct(x) >= 0.4 * SWEEP_TOP && oct(x) <= 0.8 * SWEEP_TOP;
            if (!in && !b.previewTarget().find(x.id)) outside = false;
            if (in && b.previewTarget().find(x.id)) outside = false;
        }
        CHECK(outside && b.pullK() > 0, "BLEND: the band's tones go toward the new sound, the rest stays (%d)", b.pullK());
        CHECK(b.release(), "BLEND: commits");
    }
    {   // heard while held: the controller previews it
        Controller c(24);
        c.sweep(ADD, 0.5, 0.5, 0); c.sweep(ADD, 0.3, 0.6, 1);
        CHECK(c.engine.previewT > 0.99f && c.brain.holding(), "the preview plays while held (%.2f)", (double)c.engine.previewT.load());
        CHECK(c.release(), "and a release commits");
    }
}

// ------------------------------------------------------------------------------------------------ 09a: MOVEMENT sweep
static void testMoveSweep() {
    auto oct = [](const Block& x) { return std::log2(std::max(1.0, (double)x.ratio)); };
    {   // WOBBLE: the band's tones wobble at the press's speed, further out deeper; outside it nothing moves
        Brain b(31);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        const Timbre base = b.commit(b.count() - 1);
        b.msweep(ADD, 0.5, 0.5, 0.1, 0);
        CHECK(!b.release() && b.mcount() == 1, "WOBBLE: let go in the middle, nothing kept");
        b.msweep(ADD, 0.3, 0.6, 0.1, 0.5);
        b.msweep(ADD, 0.3, 0.6, 0.1, 1.0);
        const int k = b.pullK();
        CHECK(b.release() && b.mcount() == 2, "WOBBLE: a commit on the movement line (%d tones)", k);
        const MoveState& m = b.move(1);
        bool inside = k > 0, speed = true;
        for (const Wob& w : m.w) {
            const Block* x = base.find(w.id);
            if (x && (oct(*x) < 0.3 * SWEEP_TOP - 1e-9 || oct(*x) > 0.6 * SWEEP_TOP + 1e-9)) inside = false;
            if (std::fabs(w.turn - 0.1) > 1e-6) speed = false;
        }
        CHECK(inside && (int)m.w.size() == k, "WOBBLE: only the band's tones move (%d)", (int)m.w.size());
        CHECK(speed, "WOBBLE: at the speed the press set");
    }
    {   // AMP: a drift at the press's rate; a second pull at another rate stacks a second drift; the same rate deepens
        Brain b(32);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        b.msweep(ARC2, 0, 1, 0.5, 0.5); CHECK(b.release() && b.acount() == 2, "AMP: a commit on the AMP line");
        const Wob w1 = b.amp(1).w[0];
        CHECK(std::fabs(w1.swell - 0.5) < 1e-6 && std::fabs(w1.db - 0.5 * DRIFT_TOP) < 1e-3 && w1.db2 == 0, "AMP: at 1/2 bar, half deep (%.2f, %.1f dB)", w1.swell, w1.db);
        b.msweep(ARC2, 0, 1, 0.125, 1); b.release();
        const Wob w2 = *b.amp(2).find(w1.id);
        CHECK(std::fabs(w2.swell - 0.5) < 1e-6 && std::fabs(w2.swell2 - 0.125) < 1e-6 && w2.db2 > 0.9 * DRIFT_TOP, "AMP: another rate stacks a second drift (%.3f + %.3f)", w2.swell, w2.swell2);
        b.msweep(ARC2, 0, 1, 0.5, 0.5); b.release();
        const Wob w3 = *b.amp(3).find(w1.id);
        CHECK(w3.db > w2.db + 1 && std::fabs(w3.db2 - w2.db2) < 1e-3, "AMP: the same rate deepens its own drift (%.1f -> %.1f dB)", w2.db, w3.db);
        // saved and opened again: the second drifts come back
        LaneMarks L[NLANES];
        const std::vector<double> v = encodeState(b, L);
        Brain c(99);
        CHECK(decodeState(v, c, L) && c.acount() == b.acount(), "AMP: the stacked line saves");
        const MoveState c3 = c.amp(3);   // (15d leak check: amp() gives a copy; a pointer into the temporary dangled)
        const Wob* r = c3.find(w1.id);
        CHECK(r && std::fabs(r->db2 - w3.db2) < 1e-3 && std::fabs(r->swell2 - 0.125) < 1e-6 && r->seed2 == w3.seed2, "AMP: its second drift opens again");
        // heard: the drift at 1/32 moves the level many times a bar
        Controller e(33);
        for (int k = 0; k < 2; k++) { e.pull(SOUND, ADD, 0.5, 1); e.release(); }
        e.msweep(ARC2, 0, 1, SWELL_MIN, 1);
        CHECK(e.engine.previewT > 0.99f && e.release(), "AMP: heard while held, kept on let-go");
    }
    {   // CALM: the band's moving tones toward still on both lines
        Brain b(34);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        b.msweep(ADD, 0, 1, 0.2, 1); b.release();
        b.msweep(ARC2, 0, 1, 1, 1); b.release();
        const int mc = b.mcount(), ac = b.acount();
        b.msweep(PRUNE, 0, 1, 0, 0.5);
        CHECK(b.release() && b.mcount() == mc + 1 && b.acount() == ac + 1, "CALM: a point on both lines");
        double m0 = 0, m1 = 0;
        for (const Wob& w : b.move(mc - 1).w) m0 += w.cents;
        for (const Wob& w : b.move(mc).w) m1 += w.cents;
        CHECK(std::fabs(m1 - 0.5 * m0) < 0.01 * m0, "CALM: half way, half the wobble (%.0f -> %.0f cents in all)", m0, m1);
        b.msweep(PRUNE, 0, 1, 0, 1); b.release();
        CHECK(b.move(b.mcount() - 1).w.empty() && b.amp(b.acount() - 1).w.empty(), "CALM: all the way, still");
        CHECK(b.undo() && b.mcount() == mc + 1 && b.acount() == ac + 1, "CALM: one Undo takes both back");
    }
    {   // CALM's amount (few .. all): a share of the band's moving tones goes still, the others move on as they did
        Brain b(34);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        b.msweep(ADD, 0, 1, 0.2, 1); b.release();
        b.msweep(ARC2, 0, 1, 1, 1); b.release();
        const MoveState m0 = b.move(b.mcount() - 1), a0 = b.amp(b.acount() - 1);
        size_t all = 0;
        for (const Block& x : b.commit(b.count() - 1).blocks) if (m0.find(x.id) || a0.find(x.id)) all++;
        size_t last = 0; bool more = true, share = true, same = true, both = true;
        std::printf("  CALM of %d moving tones, still at few .. all:", (int)all);
        for (double u : {0.0, 0.25, 0.5, 0.75, 1.0}) {
            b.msweep(PRUNE, 0, 1, 0, 1, u); CHECK(b.release(), "CALM at an amount commits");
            const MoveState m1 = b.move(b.mcount() - 1), a1 = b.amp(b.acount() - 1);
            size_t still = 0;
            for (const Block& x : b.commit(b.count() - 1).blocks) {
                const Wob *p = m0.find(x.id), *q = a0.find(x.id), *p1 = m1.find(x.id), *q1 = a1.find(x.id);
                if (!p && !q) continue;
                if (!p1 && !q1) { still++; continue; }
                if ((p && !p1) || (q && !q1)) both = false;
                if (p && p1 && std::fabs(p->cents - p1->cents) > 1e-6) same = false;
                if (q && q1 && std::fabs(q->db - q1->db) > 1e-6) same = false;
            }
            std::printf(" %d", (int)still);
            if (still <= last) more = false;
            if (still != (size_t)std::max(1, (int)std::lround(takeShare(u) * all))) share = false;
            last = still;
            // saved and opened again: the same tones are still
            LaneMarks L[NLANES];
            std::vector<double> v = encodeState(b, L);
            for (double& x : v) x = (float)x;
            Brain c(5);
            CHECK(decodeState(v, c, L) && c.move(c.mcount() - 1).w.size() == m1.w.size() && c.amp(c.acount() - 1).w.size() == a1.w.size(), "CALM's share saves and opens");
            b.undo();
        }
        std::printf("\n");
        CHECK(more && share && last == all, "CALM: more tones the higher the amount, all at the top (%d of %d)", (int)last, (int)all);
        CHECK(same && both, "CALM: a tone goes still on both lines or stays as it was");
        // while held: the amount kept, wider strength: the same tones; a re-roll picks others
        auto picked = [&] { std::vector<uint32_t> o; for (const PullTone& t : b.pulls().back().t) o.push_back(t.id); std::sort(o.begin(), o.end()); return o; };
        b.msweep(PRUNE, 0, 1, 0, 0.5, 0.3); b.msweep(PRUNE, 0, 1, 0, 1, 0.3); b.release();
        const std::vector<uint32_t> p1 = picked(); b.undo();
        bool other = false;
        for (int k = 0; k < 4 && !other; k++) {
            b.msweep(PRUNE, 0, 1, 0, 1, 0.3); b.rerollHold(); b.msweep(PRUNE, 0, 1, 0, 1, 0.3); b.release();
            const std::vector<uint32_t> p2 = picked(); b.undo();
            CHECK(p2.size() == p1.size(), "CALM: a re-roll keeps the count");
            other = p2 != p1;
        }
        CHECK(!p1.empty() && other, "CALM: a re-roll picks other tones");
    }
}

// 10a (user 12-09: "keep their count of tones, and if the information is missing, apply its strength to the closest
// contender"): movement is saved as pulls; on a TIMBRE point without a pull's tones, the nearest tones of its place
// stand in, one to one, the same count
static void testStandIns() {
    auto oct = [](const Block& x) { return std::log2(std::max(1.0, (double)x.ratio)); };
    auto inBand = [&](const Block& x, double f0, double f1) { return oct(x) >= f0 * SWEEP_TOP - 1e-9 && oct(x) <= f1 * SWEEP_TOP + 1e-9; };
    {   // the user's case: AMP on a place, then BLEND swaps the place's tones: the new ones drift the same
        Brain b(41);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        const Timbre before = b.commit(b.count() - 1);
        int n = 0; for (const Block& x : before.blocks) if (inBand(x, 0.3, 0.6)) n++;
        b.msweep(ARC2, 0.3, 0.6, 0.5, 1); CHECK(b.release(), "stand-ins: an AMP pull commits");
        b.sweep(ARC2, 0.3, 0.6, 1); CHECK(b.release(), "stand-ins: a BLEND on the same place commits");
        const Timbre after = b.commit(b.count() - 1);
        int own = 0, m = 0;
        for (const Block& x : after.blocks) if (inBand(x, 0.3, 0.6)) { m++; if (before.find(x.id)) own++; }
        const MoveState a = b.amp(1);   // (played on the TIMBRE cursor: the new point)
        int moving = 0; bool inside = true, rate = true, depth = true;
        for (const Wob& w : a.w) {
            const Block* x = after.find(w.id);
            if (!x) continue;
            moving++;
            if (!inBand(*x, 0.3, 0.6)) inside = false;
            if (std::fabs(w.swell - 0.5) > 1e-6) rate = false;
            if (std::fabs(w.db - DRIFT_TOP) > 1e-4) depth = false;
        }
        std::printf("  stand-ins: AMP on %d tones; BLEND left %d of them and %d new in the place; on the new point %d drift\n", n, own, m - own, moving);
        CHECK(n > 3 && own < n && moving == std::min(n, m), "the same count drifts on the new point (%d of %d, %d in the place)", moving, n, m);
        CHECK(inside && rate && depth, "only inside the place, at the pull's rate and depth");
        b.setCursor(b.count() - 2);
        const MoveState o = b.amp(1);
        bool exact = (int)o.w.size() == n;
        for (const Wob& w : o.w) if (!before.find(w.id) || !inBand(*before.find(w.id), 0.3, 0.6)) exact = false;
        CHECK(exact, "on the point it was made on, exactly its own tones (%d)", (int)o.w.size());
        // saved and opened again (format 5): the pulls come back, and so do the stand-ins
        LaneMarks L[NLANES];
        std::vector<double> v = encodeState(b, L);
        for (double& x : v) x = (float)x;
        Brain c(5);
        bool same = decodeState(v, c, L);
        for (int t = 0; same && t < 2; t++) {
            b.setCursor(b.count() - 1 - t); c.setCursor(c.count() - 1 - t);
            const MoveState x = b.amp(1), y = c.amp(1);
            same = x.w.size() == y.w.size();
            for (size_t j = 0; same && j < x.w.size(); j++) same = x.w[j].id == y.w[j].id && x.w[j].seed == y.w[j].seed && std::fabs(x.w[j].db - y.w[j].db) < 1e-3;
        }
        CHECK(same, "pulls save and open again, stand-ins and all");
        // CALM on the same place at the new point stills the place on the old point too (each tone by its own pitch)
        b.setCursor(b.count() - 1);
        b.msweep(ADD, 0, 1, 0.2, 1); b.release();
        b.msweep(PRUNE, 0.3, 0.6, 0, 1); CHECK(b.release(), "a CALM commits");
        b.setCursor(b.count() - 2);
        bool calm = true; int outside = 0;
        for (const Wob& w : b.amp(b.acount() - 1).w) { const Block* x = before.find(w.id); if (x && inBand(*x, 0.3, 0.6)) calm = false; }
        for (const Wob& w : b.move(b.mcount() - 1).w) { const Block* x = before.find(w.id); if (x && inBand(*x, 0.3, 0.6)) calm = false; else if (x) outside++; }
        CHECK(calm && outside > 0, "CALM stills its place on another TIMBRE point, the rest keeps moving (%d)", outside);
    }
    {   // the rules, one by one
        auto blk = [](uint32_t id, double o, double db, Layer l = HARM) { Block x; x.id = id; x.layer = l; x.ratio = std::pow(2.0, o); x.db = db; return x; };
        auto tone = [](uint32_t id, double o, double db, bool noise = false) { PullTone t; t.id = id; t.oct = (float)o; t.db = (float)db; t.noise = noise; t.a = 10; return t; };
        Pull p; p.kind = PULL_AMP; p.o0 = 2; p.o1 = 4;
        p.t = {tone(10, 3.0, -20), tone(11, 3.05, -20), tone(12, 2.5, -30)};
        Timbre T; T.blocks = {fundamental(), blk(12, 2.5, -30), blk(20, 3.02, -20), blk(21, 3.6, -20), blk(22, 4.5, -20)};
        std::vector<uint32_t> w = matchPull(p, T);
        CHECK(w[2] == 12, "a tone that is there is its own");
        CHECK(w[0] && w[1] && w[0] != w[1] && (w[0] == 20 || w[1] == 20) && (w[0] == 21 || w[1] == 21),
              "one to one, nearest first: two missing tones never share one (%u, %u)", w[0], w[1]);
        Timbre few; few.blocks = {fundamental(), blk(20, 3.02, -20), blk(22, 4.5, -20)};
        w = matchPull(p, few);
        CHECK((w[0] != 0) + (w[1] != 0) + (w[2] != 0) == 1 && w[0] + w[1] + w[2] == 20, "fewer tones in the place: the nearest pair wins, the rest rest");
        Timbre loud; loud.blocks = {fundamental(), blk(30, 3.1, -60), blk(31, 3.4, -20)};
        Pull q = p; q.t = {tone(10, 3.0, -20)};
        CHECK(matchPull(q, loud)[0] == 31, "nearest in pitch and level: the tone as loud, a little further, over a quiet one");
        Timbre noisy; noisy.blocks = {fundamental(), blk(40, 3.0, -20, NOISE), blk(41, 3.7, -20)};
        CHECK(matchPull(q, noisy)[0] == 41, "a sine for a sine first");
        noisy.blocks = {fundamental(), blk(40, 3.0, -20, NOISE)};
        CHECK(matchPull(q, noisy)[0] == 40, "the other kind when no sine is in the place");
        Pull low = q; low.o0 = 0; low.o1 = 1; low.t = {tone(10, 0.5, -10)};
        Timbre sine; sine.blocks = {fundamental()};
        CHECK(matchPull(low, sine)[0] == 1, "the fundamental stands in when the place covers it");
        Pull high = low; high.o0 = 0.2;
        CHECK(matchPull(high, sine)[0] == 0, "and not when it does not");
    }
    {   // heard: the user's case played (AMP at 1/8 bar on a place, BLEND swaps the place; the new tones pulse)
        double span[2] = {0, 0};
        for (int k = 0; k < 2; k++) {
            Run r(42);
            rich(r.c);
            if (k) { r.c.msweep(ARC2, 0.3, 0.6, 0.125, 1); r.c.release(); }
            const Timbre before = r.c.brain.commit(r.c.brain.count() - 1);
            r.c.sweep(ARC2, 0.3, 0.6, 1); r.c.release();
            const Timbre after = r.c.brain.commit(r.c.brain.count() - 1);
            r.c.engine.noteOn(45, 100);
            r.play(0.3);
            const Voice& v = r.c.engine.voice(0);
            std::vector<uint32_t> keys;
            for (const Block& x : after.blocks) if (!before.find(x.id) && inBand(x, 0.3, 0.6) && keys.size() < 12) keys.push_back(x.id);
            std::vector<double> lo(keys.size(), 1e9), hi(keys.size(), -1e9);
            for (int t = 0; t < 40; t++) {
                r.play(0.025);
                for (size_t j = 0; j < keys.size(); j++)
                    for (int i = 0; i < v.ns; i++) if (v.skey[i] == keys[j] && v.sampT[i] > 0) {
                        const double d = 20 * std::log10(v.sampT[i]); lo[j] = std::min(lo[j], d); hi[j] = std::max(hi[j], d); }
            }
            int c = 0;
            for (size_t j = 0; j < keys.size(); j++) if (hi[j] > lo[j]) { span[k] += hi[j] - lo[j]; c++; }
            span[k] /= std::max(1, c);
            CHECK(finite(r.out) && peakOf(r.out) <= LIMIT + 1e-4, "stand-ins %d play clean", k);
            if (!k) continue;
            // the note glides from the point before (the pull's own tones) to this one (the stand-ins): no jump
            r.c.setCursor(TIMBRE, r.c.brain.count() - 2);
            r.play(0.3);
            double worst = 0;
            std::vector<std::pair<uint32_t, float>> was;
            for (int step = 0; step <= 200; step++) {
                r.c.setCursor(TIMBRE, r.c.brain.count() - 2 + step / 200.0);
                r.play(0.005);
                std::vector<std::pair<uint32_t, float>> now;
                for (int i = 0; i < v.ns; i++) now.push_back({v.skey[i], v.sampT[i]});
                for (const auto& x : now) for (const auto& y : was)
                    if (x.first == y.first && std::max(x.second, y.second) > 3e-3f)
                        worst = std::max(worst, (double)std::fabs(20 * std::log10(std::max(1e-6f, x.second) / std::max(1e-6f, y.second))));
                was = now;
            }
            std::printf("  stand-ins: a note gliding from the pull's own point to the stand-ins' moves a tone at most %.1f dB in 5 ms\n", worst);
            CHECK(worst < 6, "the glide to the stand-ins does not jump (%.1f dB in 5 ms)", worst);
        }
        std::printf("  stand-ins heard: the new tones' level over 1 s spans %.1f dB without the AMP pull, %.1f dB with it\n", span[0], span[1]);
        CHECK(span[1] > span[0] + 6, "the tones that took the place pulse (%.1f -> %.1f dB)", span[0], span[1]);
    }
    {   // a set from before 10a: each tone's movement becomes its own pull; where its tones are, it sounds as it did
        Brain b(43);
        for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
        b.msweep(ADD, 0, 1, 0.15, 1); b.release();
        b.msweep(ARC2, 0.2, 0.7, 0.25, 1); b.release();
        b.msweep(ARC2, 0.2, 0.7, 1, 0.5); b.release();
        std::vector<MoveState> ms, as;
        for (int i = 0; i < b.mcount(); i++) ms.push_back(b.move(i));
        for (int i = 0; i < b.acount(); i++) as.push_back(b.amp(i));
        std::vector<Pull> pl; std::vector<MovePoint> mp, ap;
        Brain::fromTones(b.timbres(), ms, as, pl, mp, ap);
        Brain c(1);
        c.restore(b.timbres(), pl, mp, ap, b.history(), b.idsNext(), b.cursor(), b.mcount() - 1, b.acount() - 1);
        bool same = true;
        for (int i = 0; same && i < b.acount(); i++) {
            const MoveState x = b.amp(i), y = c.amp(i);
            same = x.w.size() == y.w.size();
            for (size_t j = 0; same && j < x.w.size(); j++)
                same = x.w[j].id == y.w[j].id && std::fabs(x.w[j].db + x.w[j].db2 - y.w[j].db - y.w[j].db2) < 1e-3;
        }
        for (int i = 0; same && i < b.mcount(); i++) {
            const MoveState x = b.move(i), y = c.move(i);
            same = x.w.size() == y.w.size();
            for (size_t j = 0; same && j < x.w.size(); j++) same = x.w[j].id == y.w[j].id && x.w[j].seed == y.w[j].seed && std::fabs(x.w[j].cents - y.w[j].cents) < 1e-3;
        }
        CHECK(same, "an old set's movement, made into pulls, is the same where its tones are");
    }
}

// 10b (user 12-10: "wouldn't it make sense for amp to adhere to MOVE as well? Speed should also scale the amp"): MOVE
// scales the AMP drift's depth 0 .. 2x like PITCH MOD's, SPEED its rate
static void testAmpScales() {
    // one drifting tone's level over 2 s (1/4 bar a rise and fall at 120 bpm: 4 cycles at 1x)
    auto trace = [](double move, double rate, double& span) {
        Run r(51);
        rich(r.c);
        r.c.msweep(ARC2, 0, 1, 0.25, 1); r.c.release();
        r.c.setMoveAmount(move);
        r.c.setSpeed(GLUE_TURN / rate);
        r.c.engine.noteOn(45, 100);
        r.play(0.2);
        const Voice& v = r.c.engine.voice(0);
        uint32_t key = 0; float best = 0;
        for (int i = 0; i < v.ns; i++) if (v.skey[i] != 1 && v.sampT[i] > best) { best = v.sampT[i]; key = v.skey[i]; }
        std::vector<double> db;
        for (int t = 0; t < 400; t++) {
            r.play(0.005);
            for (int i = 0; i < v.ns; i++) if (v.skey[i] == key) db.push_back(20 * std::log10(std::max(1e-9f, v.sampT[i])));
        }
        span = *std::max_element(db.begin(), db.end()) - *std::min_element(db.begin(), db.end());
        const double mid = (*std::max_element(db.begin(), db.end()) + *std::min_element(db.begin(), db.end())) / 2;
        int cross = 0;
        for (size_t i = 1; i < db.size(); i++) if ((db[i] > mid) != (db[i - 1] > mid)) cross++;
        return cross / 2;
    };
    double s05, s1, s2, sx;
    trace(0.5, 1, s05); const int c1 = trace(1, 1, s1); trace(2, 1, s2);
    const int c2 = trace(1, 2, sx);
    std::printf("  10b: AMP drift span %.1f / %.1f / %.1f dB at MOVE 50 / 100 / 200 %%; %d / %d cycles in 2 s at SPEED 1x / 2x\n", s05, s1, s2, c1, c2);
    CHECK(s05 < s1 - 3 && s2 > s1 + 3, "MOVE scales the AMP drift both ways (%.1f / %.1f / %.1f dB)", s05, s1, s2);
    CHECK(c1 >= 3 && c1 <= 5 && c2 >= 2 * c1 - 2 && c2 <= 2 * c1 + 2, "SPEED scales the AMP rate (%d -> %d cycles)", c1, c2);
    // SYNC (user 12-10: "add"): the shared part keeps each drift's speed and only lines the tones' timing up
    auto together = [](bool sync, int& cycles) {
        Run r(52);
        rich(r.c);
        r.c.msweep(ARC2, 0, 1, 0.25, 1); r.c.release();
        if (sync) r.c.setSync(TOGETHER_MAX);   // (11a: live, at every point)
        r.c.engine.noteOn(45, 100);
        r.play(0.2);
        const Voice& v = r.c.engine.voice(0);
        std::vector<uint32_t> keys;
        for (int i = 0; i < v.ns && keys.size() < 12; i++) if (v.skey[i] != 1 && v.sampT[i] > 1e-3f) keys.push_back(v.skey[i]);
        std::vector<std::vector<double>> db(keys.size());
        for (int t = 0; t < 400; t++) {
            r.play(0.005);
            for (size_t j = 0; j < keys.size(); j++) for (int i = 0; i < v.ns; i++) if (v.skey[i] == keys[j]) db[j].push_back(20 * std::log10(std::max(1e-9f, v.sampT[i])));
        }
        double corr = 0; int n = 0;
        for (auto& x : db) { const double m = std::accumulate(x.begin(), x.end(), 0.0) / x.size(); for (double& y : x) y -= m; }
        for (size_t a = 0; a < db.size(); a++) for (size_t b = a + 1; b < db.size(); b++) {
            if (db[a].size() != db[b].size()) continue;
            double xy = 0, xx = 0, yy = 0;
            for (size_t i = 0; i < db[a].size(); i++) { xy += db[a][i] * db[b][i]; xx += db[a][i] * db[a][i]; yy += db[b][i] * db[b][i]; }
            corr += xy / std::sqrt(xx * yy + 1e-30); n++;
        }
        cycles = 0;
        for (size_t i = 1; i < db[0].size(); i++) if ((db[0][i] > 0) != (db[0][i - 1] > 0)) cycles++;
        cycles /= 2;
        return corr / std::max(1, n);
    };
    int ca, cs;
    const double apart = together(false, ca), synced = together(true, cs);
    std::printf("  10b: AMP tones in step %.2f apart, %.2f with SYNC 70 %%; %d / %d cycles in 2 s (1/4 bar)\n", apart, synced, ca, cs);
    CHECK(synced > apart + 0.3 && cs == ca, "SYNC lines the AMP tones up and keeps their speed (%.2f -> %.2f, %d / %d cycles)", apart, synced, ca, cs);
}

// 12c (user 12-12: "random place per note"; SYNC at 100 % "would sync them up as well"): the same tone in two notes,
// started 0.37 s apart, follows its AMP drift at its own place per note; SYNC 100 % puts the notes back on one timing
static double noteCorr(bool free, double sync) {
    Run r(52);
    rich(r.c);
    r.c.msweep(ARC2, 0, 1, 0.25, 1); r.c.release();
    r.c.setSync(sync);
    r.c.engine.noteFree = free;
    r.c.engine.noteOn(45, 100); r.play(0.37); r.c.engine.noteOn(52, 100); r.play(0.2);
    const Voice& a = r.c.engine.voice(0);
    const Voice& b = r.c.engine.voice(1);
    std::vector<uint32_t> keys;   // tones both notes play
    for (int i = 0; i < a.ns && keys.size() < 12; i++) if (a.skey[i] != 1 && a.sampT[i] > 1e-3f)
        for (int j = 0; j < b.ns; j++) if (b.skey[j] == a.skey[i] && b.sampT[j] > 1e-3f) { keys.push_back(a.skey[i]); break; }
    std::vector<std::vector<double>> da(keys.size()), db(keys.size());
    for (int t = 0; t < 400; t++) {
        r.play(0.005);
        for (size_t k = 0; k < keys.size(); k++) {
            for (int i = 0; i < a.ns; i++) if (a.skey[i] == keys[k]) da[k].push_back(20 * std::log10(std::max(1e-9f, a.sampT[i])));
            for (int j = 0; j < b.ns; j++) if (b.skey[j] == keys[k]) db[k].push_back(20 * std::log10(std::max(1e-9f, b.sampT[j])));
        }
    }
    double corr = 0; int n = 0;
    for (size_t k = 0; k < keys.size(); k++) {
        if (da[k].size() != db[k].size() || da[k].size() < 100) continue;
        auto& x = da[k]; auto& y = db[k];
        const double mx = std::accumulate(x.begin(), x.end(), 0.0) / x.size(), my = std::accumulate(y.begin(), y.end(), 0.0) / y.size();
        double xy = 0, xx = 0, yy = 0;
        for (size_t i = 0; i < x.size(); i++) { xy += (x[i] - mx) * (y[i] - my); xx += (x[i] - mx) * (x[i] - mx); yy += (y[i] - my) * (y[i] - my); }
        if (xx < 1e-6 || yy < 1e-6) continue;
        corr += xy / std::sqrt(xx * yy); n++;
    }
    CHECK(n >= 3, "12c: tones both notes play (%d)", n);
    return corr / std::max(1, n);
}
static void testNoteFree() {
    const double before = noteCorr(false, 0), free0 = noteCorr(true, 0), free70 = noteCorr(true, TOGETHER_MAX), lock = noteCorr(true, SYNC_MAX);
    std::printf("  12c: the same tones in two notes move in step %.2f (synced as before), %.2f free at SYNC 0, %.2f at 70 %%, %.2f at 100 %%\n",
                before, free0, free70, lock);
    CHECK(before > 0.95 && free0 < 0.9 && free70 < 0.9 && lock > 0.95,
          "each note its own place on the AMP drift; SYNC 100 %% locks the notes again (%.2f / %.2f / %.2f / %.2f)", before, free0, free70, lock);
}
// 25a (user 12-25 00:35, "hi lo - good"): a layer cut stands at its own Hz, whatever the note and EQ FOLLOW (12c moved it with the note)
static float cutOf2(double eqFol, int note) {
    Run r(52);
    rich(r.c);
    r.c.setCut(HARM, false, 400, 24);
    r.c.setEqFollow(eqFol);
    r.c.engine.noteOn(note, 100); r.play(0.1);
    const Voice& v = r.c.engine.voice(0);
    for (int i = 0; i < v.ns; i++) if (v.sseen[i] && v.skey[i] == 1) return v.scut[i];
    return -1;
}
static void testCutHz() {
    const double want2 = cutGain(110, 400, 24, 20000, 12), want3 = cutGain(220, 400, 24, 20000, 12);
    const float a2 = cutOf2(1, 45), a3 = cutOf2(1, 57), a3f = cutOf2(0, 57);
    std::printf("  25a: a 400 Hz low cut on the fundamental: A2 %.4f, A3 %.4f (EQ FOLLOW 0: %.4f)\n", a2, a3, a3f);
    CHECK(std::fabs(a2 - want2) < 1e-4 && std::fabs(a3 - want3) < 1e-4 && a3 == a3f, "the layer cuts stand at their Hz (%.4f / %.4f, %.4f / %.4f)", a2, want2, a3, want3);
}

// 09c (user 12-09: "not hit instantly, even though attack is 0"): a new note's tones start at their levels, the AMP
// envelope's 3 ms is the onset
static void testOnset() {
    for (int pre : {512, 500}) {   // (the note on a control block's edge, and inside one)
        Controller c(5); c.engine.prepare(48000);
        c.setAmpEnv(0, 0, 0, 0.3, 0, 0.08, -60, 0, 0, 0);
        std::vector<float> L(24000), R(24000);
        c.engine.process(L.data(), R.data(), pre);
        c.engine.noteOn(45, 127);
        c.engine.process(L.data(), R.data(), 24000);
        auto rms = [&](int a, int b) { double e = 0; for (int i = a; i < b; i++) e += (double)L[i] * L[i]; return std::sqrt(e / (b - a)); };
        const int lat = LIMIT_LATENCY;
        const double steady = rms(lat + 4800, lat + 9600), early = rms(lat + 240, lat + 240 + 437);   // (5 .. 14 ms: two periods of A2)
        CHECK(20 * std::log10(early / steady) > -1, "onset (note %d samples in): full level 5 ms after the note (%.2f dB)", pre, 20 * std::log10(early / steady));
    }
    {   // 09d: attack 0 is instant: the first period is already at full level
        Controller c(5); c.engine.prepare(48000);
        c.setAmpEnv(0, 0, 0, 0.3, 0, 0.08, -60, 0, 0, 0);
        std::vector<float> L(24000), R(24000);
        c.engine.process(L.data(), R.data(), 512);
        c.engine.noteOn(45, 127);
        c.engine.process(L.data(), R.data(), 24000);
        const int lat = LIMIT_LATENCY;
        float p0 = 0, p1 = 0;
        for (int i = lat; i < lat + 437; i++) p0 = std::max(p0, std::fabs(L[i]));          // (the first period of A2)
        for (int i = lat + 4800; i < lat + 9600; i++) p1 = std::max(p1, std::fabs(L[i]));
        CHECK(p0 > 0.97f * p1, "09d: attack 0 is instant (the first period at %.1f %% of the steady peak)", 100.0 * p0 / p1);
    }
}

// 11a (user 12-10 / 12-11): DRIFT, WIDTH, the high-pass, the two-sided limiter
// 11b (user 12-11): the re-deal arrow is gone; a held sweep that comes back into the middle ring re-deals (the circle
// sends "redeal", then the sweep goes on): new candidates for the same hold, nothing committed, let go out commits them
static void test11b() {
    Brain b(23);
    for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, 0.5, 1); b.release(); }
    const int n0 = b.count();
    b.sweep(ADD, 0.5, 0.5, 0);
    std::vector<uint32_t> first; for (const Block& x : *b.sweepCandidates()) first.push_back(x.id);
    b.sweep(ADD, 0.2, 0.6, 0.8);
    b.redeal(SOUND);   // (back in the middle)
    b.sweep(ADD, 0.2, 0.6, 0.35);
    int same = 0; for (const Block& x : *b.sweepCandidates()) for (uint32_t id : first) if (x.id == id) same++;
    CHECK(b.holding() && same == 0 && !b.sweepCandidates()->empty(), "11b: back in the middle: a new pool for the same hold (%d shared)", same);
    std::vector<uint32_t> second; for (const Block& x : *b.sweepCandidates()) second.push_back(x.id);
    b.sweep(ADD, 0.2, 0.6, 0.8);
    bool fromNew = false; for (const Block& x : b.previewTarget().blocks) for (uint32_t id : second) if (x.id == id) fromNew = true;
    CHECK(fromNew && b.count() == n0, "11b: out again: the new candidates come in, nothing committed yet");
    CHECK(b.release() && b.count() == n0 + 1, "11b: let go out: one commit");
    b.sweep(ADD, 0.5, 0.5, 0); b.sweep(ADD, 0.2, 0.6, 0.8); b.redeal(SOUND); b.sweep(ADD, 0.5, 0.5, 0);
    CHECK(!b.release() && b.count() == n0 + 1, "11b: let go in the middle after a deal: nothing committed");
    {   // BLEND: where the press sits along the arc says how complex its new sound is
        int nLo = 0, nMid = 0, nHi = 0;
        for (int seed = 1; seed <= 6; seed++) {
            for (double al : {0.0, 0.5, 1.0}) {
                Brain c(seed);
                c.sweep(ARC2, 0.5, 0.5, 0, al);
                const int n = (int)c.sweepCandidates()->size();
                (al == 0 ? nLo : al == 0.5 ? nMid : nHi) += n;
                c.release();
            }
        }
        CHECK(nLo < nMid && nMid < nHi && nHi > 2 * nLo, "11b: BLEND's press place sets the complexity: left %d < middle %d < right %d tones (6 seeds)", nLo / 6, nMid / 6, nHi / 6);
        CHECK(blendRolls(0) == (int)BLEND_C_LO && blendRolls(1) == (int)BLEND_C_HI, "11b: the arc's ends roll %d .. %d", blendRolls(0), blendRolls(1));
    }
}

// 12h (user 12-12 15:23 / 12-13 10:10-10:11): SHIMMER, two whole copies of the note, each its own wander, panned apart,
// the noise copied too; just above 0 the sound as at 0; at 0 no copies (null test)
static void test12c() {
    auto play = [](double shim, double width, int seed, double secs) {
        Run* r = new Run(seed); rich(r->c); r->c.setShimmer(shim); r->c.setWidth(width);
        r->c.engine.noteOn(45, 100); r->play(secs); return r;
    };
    auto db = [](const std::vector<float>& a, const std::vector<float>& b, size_t from) {   // a - b against a, dB
        double e = 0, d = 0; for (size_t i = from; i < a.size(); i++) { e += (double)a[i] * a[i]; d += (double)(a[i] - b[i]) * (a[i] - b[i]); }
        return 10 * std::log10(std::max(1e-30, d) / std::max(1e-30, e));
    };
    Run* m0 = play(0, 0, 51, 2.0); Run* tiny = play(0.001, 0, 51, 2.0); Run* full = play(SHIMMER_MAX, 0, 51, 2.0);
    const size_t from = (size_t)(0.2 * SR);
    const double dTinyL = db(m0->out, tiny->out, from), dTinyR = db(m0->out, tiny->outR, from);
    double el = 0, er = 0, side = 0, e0 = 0;
    for (size_t i = from; i < m0->out.size(); i++) {
        el += (double)full->out[i] * full->out[i]; er += (double)full->outR[i] * full->outR[i];
        side += (double)(full->out[i] - full->outR[i]) * (full->out[i] - full->outR[i]); e0 += (double)m0->out[i] * m0->out[i];
    }
    const double sideDb = 10 * std::log10(side / (el + er)), lvl = 10 * std::log10((el + er) / 2 / e0), bal = 10 * std::log10(el / er);
    const Voice& v = full->c.engine.voice(0);
    std::printf("  12h SHIMMER: at 0.001 ct each side %.0f / %.0f dB off the sound at 0; at %.0f ct the side signal %.1f dB under the sound, "
                "level %+.1f dB, balance %.1f dB; the copies at %.1f / %.1f ct now\n", dTinyL, dTinyR, SHIMMER_MAX, -sideDb, lvl, bal, v.shA, v.shB);
    CHECK(dTinyL < -50 && dTinyR < -50, "SHIMMER just above 0: both sides sound as at 0 (the copies in step, their level coherent)");
    CHECK(sideDb > -20 && std::fabs(lvl) < 2 && std::fabs(bal) < 2, "SHIMMER full: wide, about as loud, balanced");
    CHECK(std::fabs(v.shA) <= SHIMMER_MAX && std::fabs(v.shB) <= SHIMMER_MAX && v.shA != v.shB && v.shOn, "the copies wander apart, within the knob");
    // the paths: each copy its own, new each note, within -1 .. 1
    double most = 0, apart = 0;
    for (double t = 0; t < 8; t += 0.01) {
        const float a = Engine::shimmerPath(77, 0, t), b = Engine::shimmerPath(77, 1, t);
        most = std::max(most, (double)std::max(std::fabs(a), std::fabs(b))); apart = std::max(apart, (double)std::fabs(a - b));
    }
    CHECK(most <= 1.0001 && apart > 0.8 && Engine::shimmerPath(77, 0, 1.3) != Engine::shimmerPath(78, 0, 1.3), "the paths: -1 .. 1, the copies apart, new each note");
    CHECK(std::fabs(Engine::shimLevel(0) * 1.0f - 0.561f) < 0.01f && std::fabs(Engine::shimLevel((float)SHIM_EQ_CT) - 0.7071f) < 0.001f, "the copies' level: coherent at 0, equal power from SHIM_EQ_CT");
    // the noise is copied: a noise-only sound is wide too
    {
        Run r(53); Controller& c = r.c;
        for (int k = 0; k < 4; k++) { c.pull(SOUND, ADD, (k % 4) / 3.0, 1); c.release(); }
        c.setTone(-24, 12, -24); c.setShimmer(SHIMMER_MAX); c.engine.noteOn(45, 100); r.play(1.0);
        double a = 0, d = 0; for (size_t i = from; i < r.out.size(); i++) { a += (double)r.out[i] * r.out[i]; d += (double)(r.out[i] - r.outR[i]) * (r.out[i] - r.outR[i]); }
        CHECK(a > 0 && d / a > 0.2, "the noise is copied too: its two sides differ (%.2f)", d / a);
    }
    delete m0; delete tiny; delete full;
    {   // 12h (user 12-13): DRIFT up to 50 ct
        Run r(54); r.c.setDrift(80);
        CHECK(r.c.engine.driftCt.load() == (float)DRIFT_MAX && DRIFT_MAX == 50, "DRIFT reaches 50 ct (and no further)");
    }
}

static void test11a() {
    {   // DRIFT (11b): the whole note one random amount, -DRIFT .. +DRIFT, fixed while it sounds; a new note, a new one
        auto cents = [](double drift, int notes, std::vector<double>* atEnd) {
            Run run(41); rich(run.c);
            run.c.setDrift(drift);
            std::vector<std::vector<double>> got;
            for (int k = 0; k < notes; k++) {
                run.c.engine.noteOn(45, 100); run.play(0.2);
                int nv = 0; for (int i = 1; i < VOICES; i++) if (run.c.engine.voice(i).age > run.c.engine.voice(nv).age) nv = i;   // (the newest note)
                const Voice& v = run.c.engine.voice(nv);
                std::vector<double> c;
                for (int i = 0; i < v.ns; i++) c.push_back(1200 * std::log2(v.scur[i]));
                got.push_back(c);
                if (atEnd && k == 0) { run.play(0.4); atEnd->clear(); for (int i = 0; i < v.ns; i++) atEnd->push_back(1200 * std::log2(v.scur[i])); }
                run.c.engine.noteOff(45); run.play(0.6);
            }
            return got;
        };
        std::vector<double> later;
        const int N = 12;
        const auto d0 = cents(0, 1, nullptr), d10 = cents(10, N, &later);
        double spread = 0, held = 0, sum = 0, most = 0; std::vector<double> off;
        for (int k = 0; k < N; k++) {
            double lo = 1e9, hi = -1e9;
            for (size_t i = 0; i < d0[0].size() && i < d10[k].size(); i++) { const double d = d10[k][i] - d0[0][i]; lo = std::min(lo, d); hi = std::max(hi, d); }
            spread = std::max(spread, hi - lo); off.push_back((lo + hi) / 2); sum += std::fabs((lo + hi) / 2); most = std::max(most, std::fabs((lo + hi) / 2));
        }
        for (size_t i = 0; i < later.size() && i < d10[0].size(); i++) held = std::max(held, std::fabs(later[i] - d10[0][i]));
        double step = 0; for (int k = 1; k < N; k++) step += std::fabs(off[k] - off[k - 1]);
        std::printf("  11b DRIFT 10: the whole note off by %.1f cents on average, %.1f at most (tones within %.3f of each other); %.3f later in the note; note to note %.1f apart\n",
                    sum / N, most, spread, held, step / (N - 1));
        CHECK(spread < 0.05 && most <= 10.01 && sum / N > 3, "DRIFT: the whole note moves by one amount, at most the knob's");
        CHECK(held < 0.01, "DRIFT: fixed while the note sounds (%.3f cents)", held);
        CHECK(step / (N - 1) > 3, "DRIFT: a new note, a new amount");
    }
    {   // WIDTH: 0 = both sides the same; 100 % = the high tones spread, the low ones stay in the middle
        auto play = [](double w, int seed) { Run* r = new Run(seed); rich(r->c); r->c.setWidth(w); r->c.engine.noteOn(45, 100); r->play(1.0); return r; };
        Run* m = play(0, 42); Run* st = play(1, 42);
        double dm = 0, el = 0, er = 0, ed = 0, lm = 0;
        for (size_t i = 0; i < m->out.size(); i++) {
            dm = std::max(dm, (double)std::fabs(m->out[i] - m->outR[i]));
            el += (double)st->out[i] * st->out[i]; er += (double)st->outR[i] * st->outR[i];
            ed += (double)(st->out[i] - st->outR[i]) * (st->out[i] - st->outR[i]);
            lm += (double)m->out[i] * m->out[i];
        }
        const double side = 10 * std::log10(ed / (el + er)), bal = 10 * std::log10(el / er), lvl = 10 * std::log10((el + er) / 2 / lm);
        std::printf("  11a WIDTH: at 0 the sides differ by %.0g; at 100 %% the side signal %.1f dB under the sound, balance %.1f dB, level %+.1f dB\n",
                    dm, -side, bal, lvl);
        CHECK(dm == 0, "WIDTH 0: left and right exactly the same");
        CHECK(side > -30 && std::fabs(bal) < 3 && std::fabs(lvl) < 1.5, "WIDTH 100 %%: wide, balanced, about as loud");
        Run one(43); one.c.setWidth(1); one.c.engine.noteOn(45, 100); one.play(0.5);   // (the start: one sine, the fundamental)
        double d1 = 0; for (size_t i = 0; i < one.out.size(); i++) d1 = std::max(d1, (double)std::fabs(one.out[i] - one.outR[i]));
        CHECK(d1 < 1e-6, "WIDTH 100 %%: the fundamental stays in the middle (%.1g)", d1);
        CHECK(Engine::panOf(7, 0.5f) == 0 && Engine::panOf(7, 1.0f) == 0 && std::fabs(Engine::panOf(7, 5)) > 0, "the low tones never move, the high ones do");
        delete m; delete st;
    }
    {   // the high-pass (11a): Butterworth, 12 or 24 dB per octave under its cutoff; open above
        const double s12 = Engine::hpDb(-3, 12) - Engine::hpDb(-4, 12), s24 = Engine::hpDb(-3, 24) - Engine::hpDb(-4, 24);
        CHECK(std::fabs(s12 - 12) < 0.1 && std::fabs(s24 - 24) < 0.2 && std::fabs(Engine::hpDb(0, 12) + 3.01) < 0.05 &&
              std::fabs(Engine::hpDb(0, 24) + 6.02) < 0.1 && std::fabs(Engine::hpDb(4, 12)) < 0.01, "the high-pass's shape (%.1f, %.1f dB an octave)", s12, s24);
        auto fund = [](double hp, double slope) {
            Run r(44); rich(r.c); r.c.setHighpass(hp, slope); r.c.engine.noteOn(45, 100); r.play(0.3);
            const Voice& v = r.c.engine.voice(0);
            for (int i = 0; i < v.ns; i++) if (v.skey[i] == 1) return 20 * std::log10(std::max(1e-9, (double)v.sampT[i]));
            return -200.0;
        };
        const double f0 = fund(HP_OFF, 12), f2 = fund(2, 12), f2b = fund(2, 24), fo = fund(HP_OFF - 1, 12);
        std::printf("  11a high-pass 2 octaves over the note: the fundamental %.1f -> %.1f (12) / %.1f (24) dB\n", f0, f2, f2b);
        CHECK(f0 - f2 > 20 && f0 - f2b > 40 && fo == f0, "the high-pass cuts under it, off at its left end");
    }
    {   // the limiter's two sides: equal sides = the one-sided limiter; one side loud: both turned down together
        TruePeakLimiter a, b; a.prepare(48000, LIMIT, LIMIT_REL_S); b.prepare(48000, LIMIT, LIMIT_REL_S);
        double same = 0, hi = 0;
        for (int i = 0; i < 48000; i++) {
            const float x = (float)(1.6 * std::sin(i * 0.05) * (i > 10000 ? 1 : 0.3));
            float yr; const float y = b.process2(x, x, yr);
            same = std::max(same, (double)std::fabs(a.process(x) - y) + std::fabs(y - yr));
        }
        TruePeakLimiter c2; c2.prepare(48000, LIMIT, LIMIT_REL_S);
        for (int i = 0; i < 48000; i++) { float yr; const float y = c2.process2((float)(0.2 * std::sin(i * 0.05)), (float)(1.6 * std::sin(i * 0.05)), yr); if (i > 2000) hi = std::max(hi, (double)std::max(std::fabs(y), std::fabs(yr))); }
        CHECK(same < 1e-6 && hi < 0.9, "the limiter: equal sides as before (%.1g), a loud right side held under the ceiling (%.2f)", same, hi);
    }
}

// 12h (user 12-13): the SHAPE lines (REVOICE, VOWEL, SIEVE; 15b: FM in SIEVE's place, test15bFm), their two wheels, KEY / SCALE, PITCH, RANDOM COMMIT, saving
static void test12h() {
    Run run(77);
    rich(run.c);
    Controller& c = run.c;
    c.engine.noteOn(45, 100);
    run.play(0.3);
    const double noteHz = 110;
    // each harmonic sine's slot and its pitch (st over its own harmonic), and its level
    struct T { int n; double st, amp; };
    auto tones = [&]() {
        std::vector<T> r;
        const Timbre tb = c.brain.at(c.brain.cursor());
        const Voice& v = c.engine.voice(0);
        for (int i = 0; i < v.ns; i++) {
            const Block* b = tb.find(v.skey[i]);
            if (!b || b->layer != HARM) continue;
            const double hz = noteHz * v.sratio[i], own = noteHz * b->ratio * std::exp2(b->cents / 1200);
            r.push_back({b->slot, 12 * std::log2(hz / own), (double)v.sampT[i]});
        }
        return r;
    };
    auto moved = [&](double st) {   // (the harmonics moved: slots, each may hold several tones)
        std::vector<int> ns;
        for (const T& t : tones()) if (std::fabs(std::fabs(t.st) - st) < 0.05 && std::find(ns.begin(), ns.end(), t.n) == ns.end()) ns.push_back(t.n);
        return (int)ns.size();
    };
    const std::vector<T> t0 = tones();
    int present = 0;
    { std::vector<int> ns; for (const T& t : t0) if (t.n >= 2 && std::find(ns.begin(), ns.end(), t.n) == ns.end()) ns.push_back(t.n); present = (int)ns.size(); }
    CHECK(moved(3) == 0, "SHAPE: at first nothing is revoiced");
    // REVOICE: along 2/11 = 3 st, the whole band, a full pull: REV_PICK_MAX tones (or all there are)
    c.shapePull(0, REVOICE, 2.0 / 11, 0, 1, 1);
    run.play(0.1);
    const int mPrev = moved(3);
    CHECK(mPrev == std::min(REV_PICK_MAX, present), "REVOICE preview: %d tones moved 3 st (want %d)", mPrev, std::min(REV_PICK_MAX, present));
    CHECK(c.shapeRelease() && c.brain.scount(REVOICE) == 2, "REVOICE commits a point");
    run.play(0.1);
    CHECK(moved(3) == mPrev, "and plays it (%d)", moved(3));
    bool fundStill = true;
    for (const T& t : tones()) if (t.n == 1 && std::fabs(t.st) > 1e-3) fundStill = false;
    CHECK(fundStill, "the fundamental never moves");
    // KEY / SCALE: C major; every moved tone lands on a note of it
    c.setKey(0); c.setScale(1);
    run.play(0.1);
    int inKey = 0, out = 0;
    {
        const Timbre tb = c.brain.at(c.brain.cursor());
        const Voice& v = c.engine.voice(0);
        for (int i = 0; i < v.ns; i++) {
            const Block* b = tb.find(v.skey[i]);
            if (!b || b->layer != HARM || b->slot < 2 || c.brain.shapes(REVOICE).back().v[b->slot - 1] == 0) continue;
            const double m = 69 + 12 * std::log2(noteHz * v.sratio[i] / 440);
            const double own = 69 + 12 * std::log2(noteHz * b->ratio * std::exp2(b->cents / 1200) / 440);
            const int pc = ((int)std::lround(m) % 12 + 12) % 12;
            if (std::fabs(m - std::round(m)) < 0.02 && inScale(pc, 1) && std::fabs(m - own) > 0.5) inKey++; else out++;
        }
    }
    CHECK(inKey > 0 && out == 0, "SCALE major: %d moved tones on C major notes, %d off", inKey, out);
    c.setScale(0);
    // RETURN (take away, all of them, full): every moved tone goes home
    c.shapePull(1, REVOICE, 1, 0, 1, 1);
    run.play(0.1);
    CHECK(moved(3) == 0, "RETURN, many, full: the moved tones go home (%d left)", moved(3));
    CHECK(c.shapeRelease() && c.brain.scount(REVOICE) == 3, "and commits");
    CHECK(c.undo() && c.brain.scount(REVOICE) == 2, "Undo takes the RETURN back");
    run.play(0.1);
    CHECK(moved(3) == mPrev, "the moved tones again (%d)", moved(3));
    // VOWEL: some tones lower, none higher; FLATTEN over the whole band at full flattens it
    c.shapePull(0, VOWEL, 0.5, 0.4, 0.6, 1); c.shapeRelease();
    const ShapeTable& vw = c.brain.shapes(VOWEL).back();
    float lo = 0, hi = -1e9f; for (float x : vw.v) { lo = std::min(lo, x); hi = std::max(hi, x); }
    CHECK(lo < -10 && hi <= 1e-4f, "VOWEL: valleys down to %.1f dB, peaks at %.2f", lo, hi);
    auto bandMean = [&]() { double m = 0; int k = 0; for (int i = 0; i < SH_N; i++) if (vowelHz(i) >= VOW_PEAK_LO && vowelHz(i) <= VOW_PEAK_HI) { m += c.brain.shapes(VOWEL).back().v[i]; k++; } return m / k; };
    const double vm0 = bandMean();
    c.shapePull(1, VOWEL, 1, 0, 1, 1); c.shapeRelease();
    const double vm1 = bandMean();
    CHECK(vm1 > vm0 + 2, "FLATTEN softens it (the band's mean %.1f -> %.1f dB)", vm0, vm1);
    // PITCH (a plain sine): +12 st doubles the note
    auto hzOf = [](double pitch) {
        Run r(3);
        r.c.setPitch(pitch);
        r.c.engine.noteOn(57, 100);
        r.play(0.5);
        int zc = 0;
        for (size_t i = r.out.size() / 2 + 1; i < r.out.size(); i++) if (r.out[i - 1] < 0 && r.out[i] >= 0) zc++;
        return zc / ((r.out.size() / 2) / (double)SR);
    };
    const double hz0 = hzOf(0), hz12 = hzOf(12), hzm = hzOf(-24);
    std::printf("  12h PITCH: %.1f Hz at 0, %.1f at +12, %.2f at -24\n", hz0, hz12, hzm);
    CHECK(std::fabs(hz0 - 220) < 2 && std::fabs(hz12 - 440) < 3 && std::fabs(hzm - 55) < 5, "PITCH: +12 st an octave up, -24 two down");
    // saving: the SHAPE lines, cursors and lanes come back
    LaneMarks L[NLANES];
    L[4].marks = {0, 2}; L[4].legs = {3};
    const std::vector<double> st = encodeState(c.brain, L);
    Brain b2(5); LaneMarks M[NLANES];
    bool same = decodeState(st, b2, M);
    for (int l = 0; l < NSHAPE && same; l++) {
        same = b2.scount(l) == c.brain.scount(l) && b2.scursor(l) == c.brain.scursor(l);
        for (int k = 0; same && k < b2.scount(l); k++) for (int i = 0; i < SH_N; i++) if (std::fabs(b2.shapes(l)[k].v[i] - c.brain.shapes(l)[k].v[i]) > 1e-4f) same = false;
    }
    CHECK(same && M[4].marks == L[4].marks && M[4].legs == L[4].legs && b2.history() == c.brain.history(), "saving: the SHAPE lines, cursors, lanes and undo order come back");
    // RANDOM COMMIT: each lane gets a point
    int got = 0;
    for (int l = 0; l < NLANES; l++) {
        const int n0 = l < 3 ? c.brain.countOf(l) : c.brain.scount(l - 3);
        for (int tries = 0; tries < 5; tries++) if (c.randomCommit(l)) break;
        const int n1 = l < 3 ? c.brain.countOf(l) : c.brain.scount(l - 3);
        if (n1 == n0 + 1) got++;
    }
    CHECK(got == NLANES, "RANDOM COMMIT: a new point on each of the %d lanes (%d)", NLANES, got);
    // Reset clears them, Undo brings them back
    const int keep = c.brain.scount(VOWEL);
    c.reroll();
    CHECK(c.brain.scount(VOWEL) == 1, "Reset: the SHAPE lines start over");
    c.undo();
    CHECK(c.brain.scount(VOWEL) == keep, "and Undo brings them back");
    CHECK(finite(run.out), "SHAPE: the output stays finite");
}

// 13d (user 12-15 04:24: "vowel really quiets down the overall level"; 04:25: make-up gain): a full VOWEL changes the
// colour, not the loudness: the note's level within 1.5 dB of the same note without it (it was many dB down)
static void test13dVowel() {
    // (a full-strength vowel of 2 and of 10 peaks, its main peak low, middle and high; two notes)
    double worst = 0;
    for (int note : {33, 57}) {
        double lv0 = 0;
        for (int k = 0; k < 7; k++) {
            Run r(77);
            Controller& c = r.c;
            richSound(c, false);
            if (k) { const double f = 0.1 + 0.4 * ((k - 1) % 3); c.shapePull(0, VOWEL, k <= 3 ? 0 : 1, f, f + 0.1, 1); c.shapeRelease(); }
            c.engine.noteOn(note, 100); r.play(0.5);
            r.out.clear(); r.play(1.0);
            const double lv = 20 * std::log10(rmsOf(r.out));
            if (!k) lv0 = lv; else worst = std::max(worst, std::fabs(lv - lv0));
        }
    }
    std::printf("  13d VOWEL: a full vowel moves the note's level by at most %.1f dB\n", worst);
    CHECK(worst < 1.5, "VOWEL keeps the note's loudness (make-up gain)");
}

// 15b (user 12-15: "FM replaces sieve"): the FM line. Its pulls (stacking at most 2 a carrier, LESS), then the sound:
// two runs alike but for an FM commit: FM STRENGTH 0 plays exactly as without; at 100 % the sound changes, its level
// stays near; LESS at full takes FM off again
static void test15bFm() {
    {   // the pulls
        ShapeDeal d; Rng r(5); d.deal(r);
        ShapeTable a, b, c2, e;
        CHECK(shapeTarget(0, FM, 0, 0, 1, 1, d, a, b) == FM_CARRIERS, "a full FM pull: %d carriers", FM_CARRIERS);
        int car = 0; float dmax = 0;
        for (int n = 1; n <= SH_N; n++) if (b.fm[n - 1][0]) { car++; dmax = std::max(dmax, b.fd[n - 1][0]); CHECK(b.fm[n - 1][0] == 1 && n >= 2, "modulator h1, never on the fundamental"); }
        CHECK(car == FM_CARRIERS && std::fabs(dmax - FM_DEPTH_MAX) < 1e-4, "%d carriers at depth %.2f", car, dmax);
        shapeTarget(0, FM, 0, 0, 1, 0.5, d, b, c2);   // the same modulator again: depth adds, up to the top
        bool capped = true; for (int n = 1; n <= SH_N; n++) if (c2.fd[n - 1][0] > FM_DEPTH_MAX + 1e-4) capped = false;
        CHECK(capped, "stacking the same modulator stays within depth %.0f", FM_DEPTH_MAX);
        ShapeTable x = b;
        for (int k = 0; k < 4; k++) { ShapeTable y; shapeTarget(0, FM, 0.2 + 0.25 * k, 0, 1, 1, d, x, y); x = y; }
        int most = 0; for (int n = 1; n <= SH_N; n++) { int k = 0; for (int q = 0; q < FM_GLIDE; q++) k += x.fm[n - 1][q] != 0; most = std::max(most, k); }
        CHECK(most == FM_SLOTS, "five modulators on the same carriers: at most %d a carrier (%d)", FM_SLOTS, most);
        shapeTarget(1, FM, 1, 0, 1, 1, d, x, e);
        CHECK(!fmAny(e), "LESS, all, full: no FM left");
        std::vector<ShapeTable> L = {b, ShapeTable()};
        ShapeTable h; shapeAt(L, 0.5f, h);
        CHECK(std::fabs(h.fd[d.order[0] - 1][0] - 0.5f * b.fd[d.order[0] - 1][0]) < 1e-4 || !b.fm[d.order[0] - 1][0], "between two points the depth glides");
    }
    auto make = [](Run& r, bool fm) {
        Controller& c = r.c;
        richSound(c, true);
        if (fm) { c.shapePull(0, FM, 0.1, 0, 1, 0.8); c.shapeRelease(); }
        c.engine.noteOn(45, 100);
    };
    Run A(31), B(31);
    make(A, true); make(B, false);
    A.c.setFmAmt(0);
    A.play(0.4); B.play(0.4);
    double diff0 = 0; for (size_t i = 0; i < A.out.size(); i++) diff0 = std::max(diff0, (double)std::fabs(A.out[i] - B.out[i]));
    CHECK(diff0 < 1e-6, "FM STRENGTH 0 plays exactly as without FM (%.2g)", diff0);
    A.c.setFmAmt(1);
    A.out.clear(); B.out.clear(); A.outR.clear(); B.outR.clear();
    A.play(0.6); B.play(0.6);
    double dd = 0, ee = 0;
    for (size_t i = 4800; i < A.out.size(); i++) { const double x = A.out[i] - B.out[i]; dd += x * x; ee += (double)B.out[i] * B.out[i]; }
    const double lvA = 20 * std::log10(rmsOf(A.out)), lvB = 20 * std::log10(rmsOf(B.out));
    std::printf("  15b FM: the change %.1f dB under the sound; level %+.1f dB against without\n", 10 * std::log10(dd / ee), lvA - lvB);
    CHECK(finite(A.out) && dd > 0.001 * ee, "FM at 100 %% changes the sound");
    CHECK(std::fabs(lvA - lvB) < 6, "and keeps its level near (%+.1f dB)", lvA - lvB);
    A.c.shapePull(1, FM, 1, 0, 1, 1); A.c.shapeRelease();
    A.out.clear(); B.out.clear();
    A.play(0.3); B.play(0.3);
    {   // CONVENTIONS' stand-in rule: TIMBRE pruned under the FM commit, FM keeps its count of carriers on the tones there
        Run C(31);
        make(C, true);
        C.play(0.3);
        const int had = C.c.engine.voice(0).nfc;
        for (int k = 0; k < 8; k++) { C.c.pull(SOUND, PRUNE, (k % 4) / 3.0, 1); C.c.release(); }
        C.play(0.3);
        const ShapeTable& T = C.c.brain.shapes(FM).back();
        bool present[SH_N + 1] = {};
        for (const Block& x : C.c.brain.at(C.c.brain.cursor()).blocks) if (x.layer == HARM && x.slot >= 1 && x.slot <= SH_N) present[x.slot] = true;
        int car = 0, there = 0;
        for (int n = 2; n <= SH_N; n++) if (T.fm[n - 1][0]) { car++; there += present[n]; }
        std::printf("  15b FM stand-ins: %d carriers, %d still in the pruned timbre, %d played (%d before)\n", car, there, C.c.engine.voice(0).nfc, had);
        CHECK(there < car && C.c.engine.voice(0).nfc == car, "every carrier played, the missing ones by stand-ins");
    }
    {   // saving (format 7): the FM points come back as they were
        LaneMarks L[NLANES];
        const std::vector<double> v = encodeState(A.c.brain, L);
        Brain b2(9);
        LaneMarks L2[NLANES];
        CHECK(decodeState(v, b2, L2), "an FM set reads back");
        bool same = b2.scount(FM) == A.c.brain.scount(FM);
        for (int i = 0; same && i < b2.scount(FM); i++)
            for (int n = 0; n < SH_N; n++) for (int q = 0; q < FM_GLIDE; q++)
                same &= b2.shapes(FM)[i].fm[n][q] == A.c.brain.shapes(FM)[i].fm[n][q] && std::fabs(b2.shapes(FM)[i].fd[n][q] - A.c.brain.shapes(FM)[i].fd[n][q]) < 1e-5f;
        CHECK(same, "with every FM pair and depth");
    }
    double d1 = 0, e1 = 0;
    for (size_t i = 4800; i < A.out.size(); i++) { const double x = A.out[i] - B.out[i]; d1 += x * x; e1 += (double)B.out[i] * B.out[i]; }
    // (not exact: the carriers' rotations were turned outside the packed loop meanwhile, a rounding apart)
    CHECK(d1 < 1e-4 * e1, "LESS, all, full: as without FM again (%.1f dB under the sound)", 10 * std::log10(d1 / e1 + 1e-30));
}

// 15c (the redesign's engine side): TIMBRE ADD / PRUNE take an amount by the press place; a held pull rolls again or
// drops; VOWEL STRENGTH (bipolar) keeps the level
static void test15c() {
    {
        Controller c(7);
        richSound(c, false);
        c.sweep(ADD, 0, 1, 1, 0); const int a0 = c.brain.pullK(); c.cancelHold();
        c.sweep(ADD, 0, 1, 1, 1); const int a1 = c.brain.pullK(); c.cancelHold();
        c.sweep(PRUNE, 0, 1, 1, 0); const int p0 = c.brain.pullK(); c.cancelHold();
        c.sweep(PRUNE, 0, 1, 1, 1); const int p1 = c.brain.pullK(); c.cancelHold();
        std::printf("  15c ADD sparse %d .. thick %d tones, PRUNE few %d .. all %d\n", a0, a1, p0, p1);
        CHECK(a0 >= 1 && a0 * 4 < a1 && p0 >= 1 && p0 * 4 < p1, "the press place sets how many come in / go");
        const int n0 = c.brain.count();
        c.sweep(ADD, 0.2, 0.6, 0.8, 0.5);
        const Timbre t1 = c.brain.previewTarget();
        CHECK(c.rerollHold(), "a held pull rolls again");
        c.sweep(ADD, 0.2, 0.6, 0.8, 0.5);
        const Timbre t2 = c.brain.previewTarget();
        bool differ = t1.count() != t2.count();
        for (int i = 0; !differ && i < t1.count(); i++) differ = t1.blocks[i].id != t2.blocks[i].id;
        CHECK(differ && c.brain.holding(), "with other tones, still held");
        c.cancelHold();
        CHECK(!c.release() && c.brain.count() == n0, "a cancel keeps nothing");
        c.shapePull(0, FM, 0.3, 0.2, 0.8, 1);
        const ShapeTable s1 = c.brain.shapeHeld();
        c.rerollHold(); c.shapePull(0, FM, 0.3, 0.2, 0.8, 1);
        CHECK(std::memcmp(&s1, &c.brain.shapeHeld(), sizeof(ShapeTable)) != 0 && c.brain.shapeHolding(), "a SHAPE pull rolls again too");
        c.cancelHold();
        CHECK(!c.shapeRelease() && c.brain.scount(FM) == 1, "and cancels");
    }
    double worst = 0;
    for (double k : {1.0, 2.0, -1.0, -2.0, 0.0}) {
        Run r(77);
        richSound(r.c, false);
        r.c.shapePull(0, VOWEL, 0.4, 0.3, 0.4, 1); r.c.shapeRelease();
        r.c.setVowAmt(k);
        r.c.engine.noteOn(45, 100); r.play(0.4);
        r.out.clear(); r.play(0.6);
        static double lv1 = 0;
        const double lv = 20 * std::log10(rmsOf(r.out));
        if (k == 1.0) lv1 = lv; else worst = std::max(worst, std::fabs(lv - lv1));
    }
    std::printf("  15c VOWEL STRENGTH -200 .. 200 %%: the level within %.1f dB of 100 %%\n", worst);
    CHECK(worst < 2.5, "VOWEL STRENGTH keeps the note's loudness");
}

// 15d: RATE (every Road / Seq interval), REVOICE CURVE, RANDOM xN with retries and one Undo
static void test15d() {
    float pos[2];
    for (int k = 0; k < 2; k++) {
        Run rd(41);
        Controller& e = rd.c;
        for (int i = 0; i < 4; i++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
        PlayData pd; LanePlay& lp = pd.lane[TIMBRE];
        lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 3; lp.roadBeats[0] = 8;   // 4 s at 120
        e.setPlay(pd);
        e.setRate(k == 0 ? 1.0 : 2.0);
        e.engine.noteOn(45, 100);
        rd.play(1.0); pos[k] = e.engine.voicePos[0];
    }
    std::printf("  15d RATE: after 1 s the road is at %.2f (1x) and %.2f (2x)\n", pos[0], pos[1]);
    CHECK(std::fabs(pos[0] - 0.75f) < 0.05f && std::fabs(pos[1] - 1.5f) < 0.05f, "RATE 2x: the road goes twice as fast");
    CHECK(curveT(0.5f, 0) == 0.5f && curveT(0.01f, -1) == 1 && curveT(0.99f, 1) == 0 && curveT(1, 1) == 1 && curveT(0, -1) == 0,
          "CURVE: 0 even, -100 a step at the start, +100 a step at the end");
    CHECK(curveT(0.5f, -0.5f) > 0.5f && curveT(0.5f, 0.5f) < 0.5f && curveT(0.3f, 0.4f) < curveT(0.6f, 0.4f), "CURVE: curves between, rising");
    Controller c(9);
    richSound(c, false);
    int n0[NLANES];
    for (int l = 0; l < NLANES; l++) n0[l] = c.brain.countOf(l);
    const auto hist0 = c.brain.history();
    CHECK(c.randomCommits(63, 4), "RANDOM COMMIT x4 makes points");
    int got = 0;
    for (int l = 0; l < NLANES; l++) if (c.brain.countOf(l) >= n0[l] + 4) got++;   // (a CALM on PITCH MOD puts a point on AMP too)
    std::printf("  15d RANDOM COMMIT x4: %d of %d lanes got all 4 points (", got, NLANES);
    for (int l = 0; l < NLANES; l++) std::printf(" %d", c.brain.countOf(l) - n0[l]);
    std::printf(" )\n");
    CHECK(got == NLANES, "RANDOM COMMIT retries: every lane gets each of its points");
    c.undo();
    bool back = c.brain.history() == hist0;
    for (int l = 0; l < NLANES; l++) back = back && c.brain.countOf(l) == n0[l];
    CHECK(back, "one Undo takes the whole batch back");
    c.randomCommits(1, 1); c.randomCommits(1, 1);
    c.undo();
    CHECK(c.brain.countOf(TIMBRE) == n0[TIMBRE] + 1, "a single roll is an ordinary Undo step");
}

// 15e (mockup v6, user 12-15: "1. yes. 2. yes"): a point deleted on POINTS, on every lane; a lane's last point stays;
// the cursor keeps its point; Undo puts it back; the markers / steps on it go, the others stay on their points
static void test15e() {
    Controller c(9);
    richSound(c, false);
    c.randomCommits(63, 3);
    for (int l = 0; l < NLANES; l++) {
        const int n = c.brain.countOf(l);
        CHECK(n >= 3, "lane %d has points to delete (%d)", l, n);
        if (n < 3) continue;
        const auto hist0 = c.brain.history();
        const double cur0 = c.brain.cursorOf(l);
        const bool ok = c.deletePoint(l, 1);
        CHECK(ok && c.brain.countOf(l) == n - 1, "lane %d: point 1 deleted", l);
        CHECK(c.brain.lastDeletedLane() == l, "lane %d: the delete is remembered", l);
        if (cur0 > 1.5) CHECK(std::fabs(c.brain.cursorOf(l) - (cur0 - 1)) < 1e-9, "lane %d: the cursor keeps its point", l);
        c.undo();
        CHECK(c.brain.countOf(l) == n && c.brain.history() == hist0, "lane %d: Undo puts the point back", l);
        CHECK(std::fabs(c.brain.cursorOf(l) - cur0) < 1e-9, "lane %d: Undo puts the cursor back", l);
    }
    {   // the point comes back in its place (TIMBRE: the same blocks)
        const Timbre t1 = c.brain.commit(1);
        c.deletePoint(TIMBRE, 1); c.undo();
        const Timbre& u = c.brain.commit(1);
        bool same = u.blocks.size() == t1.blocks.size();
        for (size_t i = 0; same && i < u.blocks.size(); i++) same = u.blocks[i].id == t1.blocks[i].id;
        CHECK(same, "Undo puts the same commit back in its place");
    }
    Controller d(3);   // a lane's last point stays
    CHECK(d.brain.countOf(TIMBRE) == 1 && !d.deletePoint(TIMBRE, 0) && d.brain.countOf(TIMBRE) == 1, "a lane's last point can't be deleted");
    CHECK(!c.deletePoint(TIMBRE, 99) && !c.deletePoint(9, 0), "a point that isn't there: nothing");
    // the lane's road and steps
    LaneMarks L; L.marks = {0, 2, 4}; L.legs = {4, 6}; L.steps = {1, 3, 2, 2, -1, 4, 3, -1, 5};
    LaneMarks o = laneWithout(L, 2);
    CHECK((o.marks == std::vector<int>{0, 3} && o.legs == std::vector<int>{4}), "a road's marker goes, its legs become one (the first's time)");
    CHECK((o.steps == std::vector<int>{1, 2, 2, 2, -1, 5}), "steps on the point go, the others move down with their points");
    o = laneWithout(L, 4);
    CHECK((o.marks == std::vector<int>{0, 2} && o.legs == std::vector<int>{4}), "the last marker goes with the last leg");
    o = laneWithout(L, 1);
    CHECK((o.marks == std::vector<int>{0, 1, 3} && o.legs == std::vector<int>{4, 6}), "a marker past the point moves down");
    L.marks = {1, 2, 1}; L.legs = {4, 6};
    o = laneWithout(L, 2);
    CHECK(o.marks.empty() && o.legs.empty(), "a road left on one point is cleared");
    L.marks = {0, 3}; L.legs = {4};
    o = laneWithout(L, 0);
    CHECK(o.marks.empty() && o.legs.empty(), "a road left with one marker is cleared");
}

// 21a (EDIT page, agreed 12-16 .. 12-21): each lane's CURVE (times the global CURVE AMT), RATE (times the global),
// Seq OFFSET (a share of its steps, plus the global), MUTE (the sound only: the lane still moves), and play restarting Seq
static void test21a() {
    auto roadAt = [](double lrate, double grate, double curve, double amt) {
        Run rd(41);
        Controller& e = rd.c;
        for (int i = 0; i < 4; i++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
        PlayData pd; LanePlay& lp = pd.lane[TIMBRE];
        lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 3; lp.roadBeats[0] = 8;   // 4 s at 120
        e.setPlay(pd);
        e.setRate(grate); e.setLaneRate(TIMBRE, lrate); e.setLaneCurve(TIMBRE, curve); e.setCurveAmt(amt);
        e.engine.noteOn(45, 100);
        rd.play(1.0);
        return (double)e.engine.voicePos[0];
    };
    const double p1 = roadAt(1, 1, 0, 1), p2 = roadAt(2, 1, 0, 1), p3 = roadAt(0.5, 2, 0, 1);
    std::printf("  21a lane RATE: after 1 s at %.2f (1x), %.2f (lane 2x), %.2f (lane 0.5x, global 2x)\n", p1, p2, p3);
    CHECK(std::fabs(p1 - 0.75) < 0.05 && std::fabs(p2 - 1.5) < 0.05 && std::fabs(p3 - 0.75) < 0.05, "a lane's RATE times the global");
    const double c1 = roadAt(1, 1, 0.5, 1), c0 = roadAt(1, 1, 0.5, 0), cm = roadAt(1, 1, 0.5, -1);
    std::printf("  21a lane CURVE +50: %.3f (even 0.750); CURVE AMT 0: %.3f; -100: %.3f\n", c1, c0, cm);
    CHECK(std::fabs(c1 - curveT(0.75f, 0.5f)) < 0.03 && c1 < 0.72, "a lane's CURVE eases its way between points");
    CHECK(std::fabs(c0 - 0.75) < 0.03 && cm > 0.78, "CURVE AMT scales every curve (0: even; -100: turned over)");
    // Seq: OFFSET and play restarting
    auto seq = [](double off, double all, bool restart) {
        Run rd(41);
        Controller& e = rd.c;
        for (int i = 0; i < 4; i++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
        PlayData pd; LanePlay& lp = pd.lane[TIMBRE];
        lp.mode = SEQ; lp.order = UP; lp.nsteps = 4;
        for (int i = 0; i < 4; i++) lp.steps[i] = {(float)i, -1, 1};
        e.setPlay(pd); e.setLaneOffset(TIMBRE, off); e.setOffsetAll(all);
        std::vector<int> got;
        for (int k = 0; k < 3; k++) {
            if (k == 2 && restart) { e.restart(); rd.play(0.01); }
            e.engine.noteOn(45, 100); rd.play(0.2); got.push_back((int)std::lround(e.engine.voicePos[0])); e.engine.noteOff(45); rd.play(0.2);
        }
        return got;
    };
    const auto s0 = seq(0, 0, false), s1 = seq(0.5, 0, false), s2 = seq(0.5, 0.75, false), s3 = seq(0, 0, true);
    std::printf("  21a Seq steps: %d %d %d; OFFSET 50 %%: %d %d %d; and global 75 %%: %d %d %d; play again: %d %d %d\n",
                s0[0], s0[1], s0[2], s1[0], s1[1], s1[2], s2[0], s2[1], s2[2], s3[0], s3[1], s3[2]);
    CHECK((s0 == std::vector<int>{0, 1, 2} && s1 == std::vector<int>{2, 3, 0} && s2 == std::vector<int>{1, 2, 3}), "OFFSET: the Seq starts that share of its steps on (the lane's plus the global, around)");
    CHECK((s3 == std::vector<int>{0, 1, 0}), "play restarts the Seq");
    // LENGTH (user 12-25): the same few steps repeat, from OFFSET's, on every ORDER; past the lane's end they go round; 0 or too many: all
    auto len = [](int order, double off, int length, int n, int notes) {
        Run rd(41);
        Controller& e = rd.c;
        for (int i = 1; i < 8; i++) { e.pull(SOUND, ARC2, 1, 1); e.release(); }
        PlayData pd; LanePlay& lp = pd.lane[TIMBRE];
        lp.mode = SEQ; lp.order = order; lp.nsteps = n;
        for (int i = 0; i < n; i++) lp.steps[i] = {(float)i, -1, 1};
        e.setPlay(pd); e.setLaneOffset(TIMBRE, off); e.setLaneLength(TIMBRE, length);
        std::vector<int> got;
        for (int k = 0; k < notes; k++) { e.engine.noteOn(45, 100); rd.play(0.1); got.push_back((int)std::lround(e.engine.voicePos[0])); e.engine.noteOff(45); rd.play(0.2); }
        return got;
    };
    typedef std::vector<int> VI;
    CHECK((len(UP, 0.25, 3, 8, 7) == VI{2, 3, 4, 2, 3, 4, 2}), "LENGTH 3 from step 3, up");
    CHECK((len(DOWN, 0.25, 3, 8, 5) == VI{4, 3, 2, 4, 3}), "down: the same three, backwards");
    CHECK((len(UP, 0.75, 4, 8, 5) == VI{6, 7, 0, 1, 6}), "round the lane's end");
    CHECK((len(UP, 0, 1, 8, 3) == VI{0, 0, 0}), "LENGTH 1: one step");
    CHECK((len(UP, 0.5, 0, 4, 5) == VI{2, 3, 0, 1, 2}) && len(UP, 0.5, 9, 4, 5) == len(UP, 0.5, 0, 4, 5), "all, and more than there are: as before");
    { VI r = len(RANDOM, 0.25, 3, 8, 24); std::sort(r.begin(), r.end()); r.erase(std::unique(r.begin(), r.end()), r.end()); CHECK((r == VI{2, 3, 4}), "random stays inside them"); }
    for (int n = 1; n <= SEQ_MAX; n++) for (int k = 0; k < n; k++) for (int m = 1; m <= SEQ_MAX; m++) {   // OFFSET stays on its step (as Live keeps it: %, 32-bit)
        const float pc = (float)(100 * seqKeep((double)k / n, n, m));
        if (seqStart((float)(pc / 100.0), m) != std::min(k, m - 1)) { CHECK(false, "OFFSET on step %d of %d, then %d steps: %d", k, n, m, seqStart((float)(pc / 100.0), m)); n = k = m = 99; }
    }
    CHECK(seqKeep(0.3, 4, 4) == 0.3 && seqKeep(0.3, 0, 4) == 0.3 && seqKeep(0.3, 4, 0) == 0.3 && seqKeep(1, 4, 8) == 3 / 8., "OFFSET left as it is where its step stays");
    // MUTE: the AMP lane's movement is gone from the sound; its place still moves
    auto amp = [](bool mute, float& pos) {
        Run rd(9);
        Controller& c = rd.c;
        richSound(c, false);
        c.randomCommits(63, 3);
        PlayData pd; LanePlay& lp = pd.lane[AMPL];
        lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 3; lp.roadBeats[0] = 4;
        c.setPlay(pd); c.setMute(AMPL, mute);
        c.engine.noteOn(45, 100); rd.play(1.0);
        pos = c.engine.voiceAPos[0];
        return rd.out;
    };
    float pa, pb;
    const auto oa = amp(false, pa), ob = amp(true, pb);
    double diff = 0; for (size_t i = 0; i < oa.size(); i++) diff = std::max(diff, (double)std::fabs(oa[i] - ob[i]));
    std::printf("  21a MUTE AMP: the lane at %.2f (unmuted %.2f); the sound differs by up to %.3f\n", pb, pa, diff);
    CHECK(std::fabs(pa - pb) < 1e-6 && pb > 0.5, "a muted lane still moves");
    CHECK(diff > 1e-3, "a muted lane's movement is out of the sound");
    Controller d(3);
    d.setMute(TIMBRE, true);
    CHECK(d.engine.muteBits.load() == 0, "TIMBRE has no mute");
}

// 22a (user 12-21): 48 dB slopes everywhere; each lane's RANGE; GLIDE (legato, chords note to note); a note inside a
// control block sounds from its first sample
static void test22a() {
    {   // slopes
        const double s48 = Engine::filterDb(5, 0, 48) - Engine::filterDb(4, 0, 48), h48 = Engine::hpDb(-5, 48) - Engine::hpDb(-4, 48);
        const double c48 = 20 * std::log10(cutGain(1000, 20, 12, 500, 48)), c24 = 20 * std::log10(cutGain(1000, 20, 12, 500, 24));
        double pk = -99; for (double x = -1; x <= 1; x += 0.01) pk = std::max(pk, (double)Engine::filterDb((float)x, 1, 48));
        std::printf("  22a 48 dB: filter %.1f, high-pass %.1f dB an octave; a cut an octave over HI %.1f (24: %.1f); full resonance %+.1f dB\n", s48, h48, c48, c24, pk);
        CHECK(std::fabs(s48 + 48) < 0.5 && std::fabs(h48 + 48) < 0.5 && std::fabs(c48 + 48.2) < 0.3 && std::fabs(c24 + 24.1) < 0.3, "48 dB per octave: filter, high-pass, cuts");
        CHECK(pk > 9 && pk < 15, "48 dB with full resonance: about +12 dB at the cutoff");
    }
    {   // RANGE: AMP's movement only within its band; out of it the sound is as muted
        auto amp = [](bool mute, double lo, double hi) {
            Run rd(9);
            Controller& c = rd.c;
            richSound(c, false);
            c.randomCommits(63, 3);
            PlayData pd; LanePlay& lp = pd.lane[AMPL];
            lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 3; lp.roadBeats[0] = 4;
            c.setPlay(pd); c.setMute(AMPL, mute); c.setRange(AMPL, lo, hi, 12, 12);
            c.engine.noteOn(45, 100); rd.play(1.0);
            return rd.out;
        };
        const auto muted = amp(true, 20, 20000), full = amp(false, 20, 20000), none = amp(false, 19000, 20000);
        double dFull = 0, dNone = 0;
        for (size_t i = 0; i < muted.size(); i++) { dFull = std::max(dFull, (double)std::fabs(full[i] - muted[i])); dNone = std::max(dNone, (double)std::fabs(none[i] - muted[i])); }
        std::printf("  22a AMP RANGE: from muted by %.3f (full range), %.4f (19 .. 20 kHz)\n", dFull, dNone);
        CHECK(dFull > 1e-2 && dNone < dFull * 0.1, "a lane's RANGE: tones outside it are not moved");
        Controller d(1); d.setRange(TIMBRE, 500, 1000, 12, 12);
        CHECK(d.engine.rangeLo[TIMBRE].load() == (float)CUT_LO_OFF, "TIMBRE has no RANGE");
    }
    {   // GLIDE (25a: polyphonic portamento): the new key is a voice of its own that slides in; the held one sounds on; let go first: no slide
        Run rd(5);
        Controller& c = rd.c;
        c.pull(SOUND, ARC2, 1, 1); c.release();
        c.setGlide(0.2);
        auto glideOf = [&](int note) { for (int i = 0; i < VOICES; i++) if (c.engine.voiceHeld(i) && c.engine.voiceNote(i) == note) return c.engine.voiceGlide(i); return 99.f; };
        c.engine.noteOn(45, 100); rd.play(0.1);
        const float first = glideOf(45);
        c.engine.noteOn(57, 100); rd.play(0.1);
        const float mid = glideOf(57), kept = glideOf(45);
        rd.play(0.15);
        const float end = glideOf(57);
        c.engine.noteOn(50, 100); rd.play(0.1);
        const float third = glideOf(50);   // (from the A3 played last, not from the A2)
        c.engine.noteOn(62, 100); rd.play(0.005);
        const float mids = glideOf(62);    // (from where the third note is on its way: 53.5)
        for (int n : {45, 57, 50, 62}) c.engine.noteOff(n);
        rd.play(0.5);
        c.engine.noteOn(50, 100); rd.play(0.05);
        const float fresh = glideOf(50);
        std::printf("  25a GLIDE 200 ms, A2 -> A3 -> D3 -> D4 held over: first %.2f, second %.2f st halfway, %.2f at the end, the held one %.2f; third %.2f; fourth from %.2f; a note alone %.2f\n", first, mid, end, kept, third, mids, fresh);
        CHECK(first == 0 && kept == 0 && std::fabs(mid + 6) < 0.6 && end == 0 && std::fabs(third - 3.5) < 0.5 && std::fabs(mids + 8.5) < 0.7, "GLIDE: each key its own voice, sliding in from the note before; held notes stay");
        CHECK(fresh == 0, "GLIDE is legato only");
        CHECK(clickRatio(rd.out, 0, rd.out.size()) < 6 && finite(rd.out), "no clicks (%.1f)", clickRatio(rd.out, 0, rd.out.size()));
    }
    {   // a chord over a held chord: each new note from the nearest of the last chord; all of them sound
        Run rd(5);
        Controller& c = rd.c;
        c.pull(SOUND, ARC2, 1, 1); c.release();
        c.setGlide(0.5);
        c.engine.noteOn(48, 100); c.engine.noteOn(55, 100); rd.play(0.1);
        c.engine.noteOn(62, 100); c.engine.noteOn(50, 100); c.engine.noteOn(53, 100); rd.play(0.05);   // (out of order)
        float g[5] = {99, 99, 99, 99, 99}; int n = 0;
        const int want[5] = {50, 53, 62, 48, 55};
        for (int i = 0; i < VOICES; i++) if (c.engine.voiceHeld(i)) {
            for (int k = 0; k < 5; k++) if (c.engine.voiceNote(i) == want[k]) g[k] = c.engine.voiceGlide(i) / 0.95f;   // (a block or two into the slide)
            n++;
        }
        std::printf("  25a chord 48 55 + 50 53 62: %d held, slides %+.1f %+.1f %+.1f st, the held ones %.1f %.1f\n", n, g[0], g[1], g[2], g[3], g[4]);
        CHECK(n == 5 && std::fabs(g[0] + 2) < 0.4 && std::fabs(g[1] - 2) < 0.4 && std::fabs(g[2] + 7) < 0.7 && g[3] == 0 && g[4] == 0, "a chord slides in from the chord before, each note from the nearest");
    }
    {   // a note inside a control block sounds from the block's next sample
        Controller c(5); c.engine.prepare(48000);
        c.pull(SOUND, ARC2, 1, 1); c.release();
        c.setAmpEnv(0, 0, 0, 0.3, 0, 0.08, -60, 0, 0, 0);
        std::vector<float> L(4096), R(4096);
        c.engine.process(L.data(), R.data(), 520);   // (8 samples into a block)
        c.engine.noteOn(45, 127);
        c.engine.process(L.data(), R.data(), 4096);
        int first = -1; for (int i = 0; i < 4096; i++) if (std::fabs(L[i]) > 1e-4f) { first = i; break; }
        std::printf("  22a a note 8 samples into a block: sound from sample %d (the limiter's look-ahead %d)\n", first, LIMIT_LATENCY);
        CHECK(first >= 0 && first <= LIMIT_LATENCY + 2, "a true instant start");
    }
}

// 24b (user 12-23, 12-24): the PAD: one dot pushes every lane from its own place; in the middle nothing changes
static void test24b() {
    CHECK(padPush(0, 0, 77, 1, 0.5f) == 0, "the dot in the middle: no push");
    CHECK(std::fabs(padPush(1, 0, 0, 1, 0) - 0.5) < 1e-6 && std::fabs(padPush(0, 1, 90, 1, 0) - 0.5) < 1e-6 && std::fabs(padPush(1, 0, 180, 1, 0) + 0.5) < 1e-6
          && std::fabs(padPush(1, 0, 90, 1, 0)) < 1e-6, "at a line's end half the lane, on its other half the other way, square on to it nothing");
    CHECK(std::fabs(padPush(1, 0, 0, 0.4f, 0) - 0.2) < 1e-6 && padPush(1, 1, 30, 0, 0) == 0, "FOLLOW scales it; 0: the lane stays");
    CHECK(std::fabs(padPush(0.5f, 0, 0, 1, 0.5f) - 0.125) < 1e-5 && std::fabs(padPush(-0.5f, 0, 0, 1, -0.5f) + 0.375) < 1e-5, "CURVE: slow then fast, or fast then slow, the same both ways");
    {   // no jump where a line's end is passed (the square's corners)
        double worst = 0; float last = 0;
        for (int i = 0; i <= 2000; i++) { const float u = i / 2000.f, p = padPush(u, u, 45, 1, 0.6f); worst = std::max(worst, (double)std::fabs(p - last)); last = p; }
        CHECK(worst < 0.004 && last > 0.7, "even up to the corners (biggest step %.4f, corner %.2f)", worst, last);
    }
    // each lane where it goes, in Drag and on a Path; the dot back in the middle: exactly the sound without the PAD
    auto play = [](int how, float* at, float* own) {   // 0 never touched, 1 the dot in the middle with lines turned, 2 pushed, 3 pushed then back, 4 far past the end
        Run rd(9);
        Controller& c = rd.c;
        richSound(c, false);
        c.randomCommits(63, 4);
        PlayData pd; LanePlay& lp = pd.lane[AMPL];
        lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 2; lp.roadBeats[0] = 4;
        c.setPlay(pd);
        c.setCursor(TIMBRE, 1); c.setCursor(3, 1);
        if (how == 1) { for (int l = 0; l < NLANES; l++) c.setPadLane(l, 40 * l, 0.7, 0.3); c.setPad(0, 0); }
        if (how >= 2) { for (int l = 0; l < NLANES; l++) c.setPadLane(l, l == 3 ? 180 : 0, l == 4 ? 0 : 1, 0); c.setPad(how == 4 ? 1 : 0.4, how == 4 ? 1 : 0); }
        if (how == 4) for (int l = 0; l < NLANES; l++) c.setPadLane(l, 45, 1, 0);
        rd.play(0.3);
        if (how == 3) { c.setPad(0, 0); rd.play(0.3); }
        rd.out.clear();
        c.engine.noteOn(45, 100); rd.play(1.0);
        const Engine& e = c.engine;
        const float p[NLANES] = {e.voicePos[0], e.voiceMPos[0], e.voiceAPos[0], e.voiceSPos[0][0], e.voiceSPos[1][0], e.voiceSPos[2][0]};
        for (int l = 0; l < NLANES; l++) { const int n = c.brain.countOf(l); at[l] = n > 1 ? p[l] / (n - 1) : 0; own[l] = e.ownPos[l]; if (std::fabs(e.outPos[l] - at[l]) > 1e-4) at[l] = -9; }
        return rd.out;
    };
    float a0[NLANES], o0[NLANES], a1[NLANES], o1[NLANES], a2[NLANES], o2[NLANES], a3[NLANES], o3[NLANES], a4[NLANES], o4[NLANES];
    const auto s0 = play(0, a0, o0), s1 = play(1, a1, o1), s2 = play(2, a2, o2), s4 = play(4, a4, o4);
    play(3, a3, o3);
    std::printf("  24b PAD: TIMBRE %.3f -> %.3f, AMP on its Path %.3f -> %.3f, REVOICE (turned over) %.3f -> %.3f, VOWEL (FOLLOW 0) %.3f -> %.3f\n", o2[0], a2[0], o2[2], a2[2], o2[3], a2[3], o2[4], a2[4]);
    CHECK(s0 == s1, "the dot in the middle: bit for bit the sound without the PAD, however the lines stand");
    bool same = true, back = true, own = true, in = true;
    for (int l = 0; l < NLANES; l++) {
        const float want = std::max(0.f, std::min(1.f, o0[l] + (l == 4 ? 0.f : l == 3 ? -0.2f : 0.2f)));
        if (std::fabs(a2[l] - want) > 1e-3) same = false;
        if (std::fabs(a3[l] - a0[l]) > 1e-3) back = false;
        if (std::fabs(o2[l] - o0[l]) > 1e-3) own = false;
        if (!(a4[l] >= 0 && a4[l] <= 1)) in = false;
    }
    CHECK(same, "every lane pushed 0.2 of itself from its own place, and it stops at the lane's ends");
    CHECK(own && o2[2] > 0.1, "the lanes' own movement runs on under the push");
    CHECK(back, "the dot back in the middle: every lane where it was");
    CHECK(in && finite(s4) && peakOf(s4) <= 1.0, "the dot in the corner: every lane inside its ends, the sound in range");
    CHECK(s2 != s0, "the push is heard");
    {   // held: the dot swept across in jumps of a mouse's or automation's size: no click (as the Drag cursor glides)
        Run rd(9);
        Controller& c = rd.c;
        for (int i = 0; i < 4; i++) { c.pull(SOUND, ARC2, 1, 1); c.release(); }
        c.setCursor(TIMBRE, 1); c.setPadLane(TIMBRE, 0, 1, 0);
        c.engine.noteOn(33, 100); rd.play(0.5);
        const size_t from = rd.out.size();
        for (int k = 0; k < 40; k++) { c.setPad(std::sin(k * 0.4), 0); rd.play(0.02); }
        const size_t to = rd.out.size();
        const double still = clickRatio(rd.out, from / 2, from), moving = clickRatio(rd.out, from, to);
        std::printf("  24b PAD swept on a held note: spikes %.1f (still %.1f)\n", moving, still);
        CHECK(moving < std::max(12.0, 3 * still), "no clicks as the dot moves");
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// 25a (user 12-25): layer levels to silence, FUND's mute, FM through the cuts, CURVE on Drag, the PAD's Loop, VELOCITY, MEMORY
static double toneAt(const std::vector<float>& x, double hz, double t0, double t1) {   // the level of one frequency (Hann window)
    const size_t a = (size_t)(t0 * SR), b = std::min(x.size(), (size_t)(t1 * SR));
    double re = 0, im = 0, w = 0;
    for (size_t i = a; i < b; i++) { const double h = 0.5 - 0.5 * std::cos(2 * M_PI * (i - a) / (b - a)), p = 2 * M_PI * hz * i / SR; re += h * x[i] * std::cos(p); im += h * x[i] * std::sin(p); w += h; }
    return 2 * std::sqrt(re * re + im * im) / w;
}
static double dB(double a) { return 20 * std::log10(std::max(1e-12, a)); }
static void test25aLevels() {
    auto levels = [](double harm, double inh, double noise, bool fund, int layer) {
        Run r(77); richSound(r.c, false);
        r.c.engine.harmDb = (float)harm; r.c.engine.inhDb = (float)inh; r.c.engine.noiseDb = (float)noise; r.c.setFundMute(fund);
        r.c.engine.noteOn(45, 100); r.play(0.4);
        const Voice& v = r.c.engine.voice(0);
        double e = 0;
        if (layer == NOISE) { for (int i = 0; i < v.nn; i++) e += v.namp[i]; return e; }
        for (int i = 0; i < v.ns; i++) if ((layer < 0) ? v.skey[i] == 1 : (v.slay[i] == layer && v.skey[i] != 1)) e += v.samp[i];
        return e;
    };
    CHECK(levels(0, 0, 0, false, HARM) > 0 && levels(0, 0, 0, false, INH) > 0 && levels(0, 0, 0, false, NOISE) > 0, "the scene has every layer");
    CHECK(levels(-70, 0, 0, false, HARM) < 1e-6 && levels(-70, 0, 0, false, -1) > 0.01, "HARMONIC at its bottom: the overtones silent, the fundamental stays");
    CHECK(levels(0, -70, 0, false, INH) < 1e-6 && levels(0, 0, -70, false, NOISE) < 1e-6, "INHARMONIC and NOISE at their bottoms are silent");
    CHECK(levels(0, 0, 0, true, -1) < 1e-6 && std::fabs(levels(0, 0, 0, true, HARM) / levels(0, 0, 0, false, HARM) - 1) < 1e-3, "FUND's mute: the fundamental alone");
    // everything off: silence
    Run r(77); richSound(r.c, true);
    r.c.engine.harmDb = r.c.engine.inhDb = r.c.engine.noiseDb = -70; r.c.setFundMute(true);
    r.c.engine.noteOn(45, 100); r.play(0.5);
    CHECK(peakOf(r.out) < 1e-5, "all of them off: silence (%.2g)", peakOf(r.out));
}
// FM: the fundamental and a few overtones, side tones all over; HARMONIC's cuts act on them as on any tone
static std::vector<float> fmCutRun(double lo, double hi, double slope, bool fund = false) {
    Run r(12); Controller& c = r.c;
    for (int i = 0; i < 3; i++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    c.shapePull(0, FM, 0.1, 0, 1, 0.8); c.shapeRelease();
    c.engine.inhDb = c.engine.noiseDb = -70;
    c.setCut(HARM, false, lo, slope); c.setCut(HARM, true, hi, slope); c.setFundMute(fund);
    c.engine.noteOn(45, 100); r.play(1.0);
    return r.out;
}
static void test25aFmCuts() {
    const auto open = fmCutRun(20, 20000, 24), cut = fmCutRun(20, 1000, 24), low = fmCutRun(1000, 20000, 24);
    double above0 = 0, above1 = 0, below0 = 0, below1 = 0;
    for (int k = 30; k <= 60; k++) { above0 += std::pow(toneAt(open, 110.0 * k, 0.4, 0.9), 2); above1 += std::pow(toneAt(cut, 110.0 * k, 0.4, 0.9), 2); }
    for (int k = 1; k <= 3; k++) { below0 += std::pow(toneAt(open, 110.0 * k, 0.4, 0.9), 2); below1 += std::pow(toneAt(low, 110.0 * k, 0.4, 0.9), 2); }
    std::printf("  25a FM through HARMONIC's cuts: HI 1 kHz: 3.3 .. 6.6 kHz %.1f -> %.1f dB; LO 1 kHz: 110 .. 330 Hz %.1f -> %.1f dB\n", dB(std::sqrt(above0)), dB(std::sqrt(above1)), dB(std::sqrt(below0)), dB(std::sqrt(below1)));
    CHECK(above0 > 1e-9 && dB(std::sqrt(above1 / above0)) < -38 && dB(std::sqrt(below1 / below0)) < -38, "FM's side tones are cut too");
    // the cut switched on and swept while it sounds: no click, no blow-up
    Run r(12); Controller& c = r.c;
    for (int i = 0; i < 3; i++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
    c.shapePull(0, FM, 0.1, 0, 1, 0.3); c.shapeRelease();
    c.engine.noteOn(33, 100); r.play(0.3);
    const double before = clickRatio(r.out, SR / 10, r.out.size());
    c.setCut(HARM, true, 15000, 48); r.play(0.1);
    for (int i = 0; i < 60; i++) { c.setCut(HARM, true, 15000 * std::pow(0.93, i), 48); r.play(0.01); }
    c.setCut(HARM, true, 20000, 48); r.play(0.2);
    CHECK(finite(r.out) && peakOf(r.out) < 1.01 && clickRatio(r.out, SR / 10, r.out.size()) < std::max(6.0, 3 * before), "a cut moved under FM: no click (%.1f, before %.1f)", clickRatio(r.out, SR / 10, r.out.size()), before);
}
static void test25aPad() {
    // CURVE on Drag: the place on its way between two points is eased, the points themselves stay
    auto at = [](double cur, double curve) {
        Run r(9); Controller& c = r.c; richSound(c, false); c.randomCommits(63, 4);
        c.setLaneCurve(TIMBRE, curve); c.setCurveAmt(1); c.setCursor(TIMBRE, cur);
        c.engine.noteOn(45, 100); r.play(0.3);
        return std::make_pair(c.engine.voicePos[0].load(), c.engine.ownPos[0].load());
    };
    CHECK(std::fabs(at(1.5, 0.6).first - (1 + curveT(0.5f, 0.6f))) < 0.01 && std::fabs(at(2, 0.6).first - 2) < 1e-4 && std::fabs(at(1.5, 0).first - 1.5) < 1e-4, "CURVE eases a Drag lane between its points (%.3f)", at(1.5, 0.6).first);
    // Loop: past the last point it glides on into the first; Stop: it stands at the end
    auto loop = [](bool on, float push, int wantWrap) {
        Run r(9); Controller& c = r.c; richSound(c, true); c.randomCommits(63, 4);
        const int n = c.brain.countOf(TIMBRE);
        c.setPadLoop(on);
        for (int l = 0; l < NLANES; l++) c.setPadLane(l, 0, 1, 0);
        c.setCursor(TIMBRE, n - 1); c.setPad(push, 0);
        c.engine.noteOn(45, 100); r.play(0.3);
        const Voice& v = c.engine.voice(0);
        CHECK(!on || c.engine.wrapPos[0].load() == wantWrap, "the way past an end is told (%d)", c.engine.wrapPos[0].load());
        CHECK(finite(r.out) && peakOf(r.out) > 1e-3, "it sounds");
        return std::make_pair(v.pos[0], (float)n);
    };
    const auto stop = loop(false, 0.5f, 0), in = loop(true, 0.5f, 1);
    float want = in.second - 1 + 0.25f * in.second; want -= in.second * std::floor(want / in.second);
    CHECK(stop.first == stop.second - 1, "Stop: the lane stands at its end (%.2f)", stop.first);
    CHECK(std::fabs(in.first - want) < 0.02, "Loop: on around into the first point (%.2f, want %.2f)", in.first, want);
    // the seam: from the last point into the first with no jump, every lane, and the ring's end is the first point's sound
    Run r(9); Controller& c = r.c; richSound(c, false); c.randomCommits(63, 4); c.setPadLoop(true);
    for (int l = 0; l < NLANES; l++) { c.setPadLane(l, 0, 1, 0); c.setCursor(l, 0); }
    c.engine.noteOn(33, 100); r.play(0.4);
    const size_t from = r.out.size();
    for (int i = 0; i <= 200; i++) { c.setPad(i / 100.0 - 1, 0); r.play(0.02); }
    CHECK(finite(r.out) && peakOf(r.out, from) < 1.01, "around the ring and back: sound");
    { const auto l = c.brain.makeLine(); CHECK((int)l->segs.size() == l->n, "the timbre line has its closing way"); }
    { const auto m = c.brain.makeMoveLine(); CHECK(m->n < 2 || m->nsegs == m->n, "the movement line has its closing way"); }
    c.setPadLoop(false);
    { const auto l = c.brain.makeLine(); CHECK((int)l->segs.size() == std::max(1, l->n - 1), "Stop: without it again"); }
    // the dot back in the middle: exactly the sound without the PAD, in Loop too
    auto mid = [](bool on) { Run q(9); richSound(q.c, true); q.c.randomCommits(63, 4); q.c.setPadLoop(on); q.c.setCursor(TIMBRE, 1); q.c.engine.noteOn(45, 100); q.play(0.5); return q.out; };
    const auto a = mid(false), b = mid(true);
    double d = 0; for (size_t i = 0; i < a.size(); i++) d = std::max(d, (double)std::fabs(a[i] - b[i]));
    CHECK(d < 1e-6, "Loop alone changes nothing (%.2g)", d);
}
static void test25aVelocity() {
    auto level = [](double lev, int vel) { Run r(5); Controller& c = r.c; c.pull(SOUND, ARC2, 1, 1); c.release(); c.setVelocity(lev, 0, 0); c.engine.noteOn(45, vel); r.play(0.5); return rmsOf(r.out); };
    CHECK(std::fabs(level(1, 64) / level(1, 127) - 64 / 127.0) < 0.01 && std::fabs(level(0, 20) / level(0, 127) - 1) < 1e-3 && std::fabs(level(0.5, 1) / level(0.5, 127) - (0.5 + 0.5 / 127)) < 0.01, "LEVEL: how much of the level velocity sets");
    auto cutoff = [](double amt, int vel) { Run r(5); Controller& c = r.c; rich(c); c.setVelocity(0, amt, 0); c.setFilter(1, 0); c.setFilterEnv(3, 0.001, 0.1, 3, 0.3); c.engine.noteOn(45, vel); r.play(0.5);
        const Voice& v = c.engine.voice(0); double e = 0; for (int i = 0; i < v.ns; i++) e += v.samp[i]; return e; };
    const double hard = cutoff(1, 127), soft = cutoff(1, 10), none = cutoff(0, 10), nsoft = cutoff(-1, 1), nhard = cutoff(-1, 127);
    std::printf("  25a VELOCITY on the filter envelope: hard %.3f, soft %.3f, off %.3f; turned over: soft %.3f, hard %.3f\n", hard, soft, none, nsoft, nhard);
    CHECK(std::fabs(hard / none - 1) < 1e-3 && soft < 0.8 * hard && std::fabs(nsoft / none - 1) < 0.05 && nhard < 0.8 * nsoft, "FILTER ENV: velocity scales the envelope, below 0 turned over");
    auto fm = [](double amt, int vel) { Run r(5); Controller& c = r.c; rich(c); c.shapePull(0, FM, 0.1, 0, 1, 0.8); c.shapeRelease(); c.setVelocity(0, 0, amt); c.engine.noteOn(45, vel); r.play(0.2);
        const Voice& v = c.engine.voice(0); double e = 0; for (int i = 0; i < v.nfc; i++) for (int q = 0; q < v.fmc[i].k; q++) e += v.fmc[i].I[q]; return e; };
    CHECK(fm(0, 127) > 0 && std::fabs(fm(1, 64) / fm(0, 64) - 64 / 127.0) < 0.01 && std::fabs(fm(-1, 64) / fm(0, 64) - 63 / 127.0) < 0.01, "FM: velocity scales its depth");
}
// MEMORY: a Seq over the lanes; the tones a step takes away ring on
static void test25aMemory() {
    auto seq = [](double mem, int lane, std::vector<int>* rings) {
        Run r(9); Controller& c = r.c; richSound(c, false); c.randomCommits(63, 4);
        PlayData pd; LanePlay& lp = pd.lane[lane]; lp.mode = SEQ; lp.order = UP; lp.nsteps = 4; for (int i = 0; i < 4; i++) lp.steps[i] = {(float)(i % 3), -1, 1};
        c.setPlay(pd); c.setMemory(mem);
        for (int k = 0; k < 4; k++) { c.setCursor(lane, k % 3); if (k == 0) c.engine.noteOn(45, 100); r.play(0.25); if (rings) rings->push_back(c.engine.voice(0).nringing); }
        c.engine.noteOff(45); r.play(1.0);
        CHECK(finite(r.out) && peakOf(r.out) <= 1.0, "it holds (%.2f)", peakOf(r.out));
        return r.out;
    };
    for (int lane = 0; lane < NLANES; lane++) { const auto a = seq(0, lane, nullptr), b = seq(0.04, lane, nullptr); CHECK(a == b, "MEMORY off is off (lane %d)", lane); }
    // one tone taken away by a timbre step: it falls by 60 dB in the time set, or holds until the key is let go
    auto fall = [](double mem) {
        Run r(4); Controller& c = r.c;
        for (int i = 0; i < 4; i++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
        c.setCursor(TIMBRE, 0); c.setMemory(mem);
        std::vector<double> e;
        c.setCursor(TIMBRE, std::min(4, c.brain.countOf(TIMBRE) - 1)); c.engine.noteOn(45, 127); r.play(0.5);
        auto total = [&] { const Voice& v = c.engine.voice(0); double s = 0; for (int i = 0; i < v.ns; i++) if (v.skey[i] != 1) s += v.samp[i]; return s; };
        e.push_back(total());
        c.setCursor(TIMBRE, 0); r.play(0.1); e.push_back(total()); r.play(0.4); e.push_back(total()); r.play(0.6); e.push_back(total());
        c.engine.noteOff(45); r.play(2);
        int left = 0; for (int i = 0; i < VOICES; i++) left += c.engine.voice(i).sounding;
        CHECK(left == 0, "the key let go: the note ends");
        c.engine.noteOn(45, 127); r.play(0.2); e.push_back(total());
        return e;
    };
    const auto f0 = fall(0), f1 = fall(1), fh = fall(21);
    std::printf("  25a MEMORY: the overtones' level before a step, then 0.1, 0.5, 1.1 s after: off %.4f %.4f %.4f; 1 s %.4f %.4f %.4f; hold %.4f %.4f %.4f; a new note %.4f\n", f0[0], f0[1], f0[2], f1[0], f1[1], f1[2], fh[0], fh[1], fh[3], fh[4]);
    CHECK(f0[1] < 0.02 * f0[0] && std::fabs(dB(f1[2] / f1[1]) + 24) < 4 && std::fabs(f1[1] / f1[0] - 0.5) < 0.1, "a taken-away tone rings on over the time set");
    CHECK(std::fabs(fh[3] / fh[0] - 1) < 0.02 && std::fabs(fh[4] - f0[4]) < 1e-3 + 0.02 * f0[4], "hold: it stays until the key is let go; a new note starts fresh");
    // REVOICE moves tones: the old pitch stays where it was (no slide), the new one is there too
    {
        Run r(4); Controller& c = r.c;
        for (int i = 0; i < 4; i++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
        c.setMemory(2); c.engine.noteOn(45, 127); r.play(0.4);
        std::vector<float> old; { const Voice& w = c.engine.voice(0); old.assign(w.scur, w.scur + w.ns); }
        c.shapePull(0, REVOICE, 0.3, 0, 1, 1); c.shapeRelease(); r.play(0.3);
        const Voice& v = c.engine.voice(0);
        int ghosts = 0, off = 0; for (int i = 0; i < v.ns; i++) if (!v.sseen[i] && v.sM[i] > 0 && v.samp[i] > 1e-4f) { ghosts++; bool was = false; for (float x : old) was |= std::fabs(v.scur[i] / x - 1) < 0.002f; if (!was) off++; }
        std::printf("  25a MEMORY with REVOICE: %d tones ring on at their old pitches, %d of them elsewhere\n", ghosts, off);
        CHECK(off == 0, "a tone REVOICE moved rings on where it was");
        CHECK(clickRatio(r.out, SR / 5, r.out.size()) < 12, "without a click (%.1f)", clickRatio(r.out, SR / 5, r.out.size()));
    }
    // the worst case: the biggest sounds, every lane stepping fast, long MEMORY, eight notes: the lists hold
    Run r(77); Controller& c = r.c; richSound(c, true); c.randomCommits(63, 6); c.setMemory(8);
    for (int n = 0; n < 8; n++) c.engine.noteOn(33 + 4 * n, 100);
    int most = 0, slots = 0; g_allocs = 0;
    for (int k = 0; k < 60; k++) { for (int l = 0; l < NLANES; l++) c.setCursor(l, (k * (l + 1)) % 4); r.play(0.04); for (int i = 0; i < 8; i++) { most = std::max(most, (int)c.engine.voice(i).nringing); slots = std::max(slots, c.engine.voice(i).ns); } }
    std::printf("  25a MEMORY at its heaviest: %d tones ringing on in a voice, %d slots of %d\n", most, slots, MAXS);
    CHECK(finite(r.out) && peakOf(r.out) <= 1.0 && most <= RING_MAX && slots <= MAXS && g_allocs == 0, "MEMORY holds");
}
// the SPECTRUM's picture of the sound (Controller::soundNow) against what the engine plays (readLive)
static void test25aShown() {
    double worst = 0; int missing = 0, all = 0;
    for (int how = 0; how < 9; how++) {
        Run r(40 + how); Controller& c = r.c; richSound(c, false);
        c.engine.lSus[0] = c.engine.lSus[1] = c.engine.lSus[2] = 1; c.setAmpEnv(0, 0, 0, 0.1);
        if (how == 1 || how == 8) { c.shapePull(0, REVOICE, 0.5, 0, 1, 1); c.shapeRelease(); c.setKey(3); c.setScale(2); }
        if (how == 2 || how == 8) { c.shapePull(0, VOWEL, 0.5, 0, 1, 1); c.shapeRelease(); c.setVowAmt(how == 8 ? -0.5 : 1.3); }
        if (how == 3) { c.setTone(-6, -70, -12); c.setFundMute(true); }
        if (how == 4 || how == 8) { c.setCut(HARM, true, 900, 24); c.setCut(INH, false, 700, 48); }
        if (how == 5 || how == 8) { const auto eq = eq8({0, 3, 2, 4, 4, -5, 6, -4}); c.setEq(eq.data()); c.setFilter(2, 0.5); c.setFilterEnv(1, 0, 1, 0, 0.5, 0.1, 0, 0, 0, 0); c.setEqFollow(0.3); c.setHighpass(-0.5, 24); }
        if (how == 6) { c.setPitch(5); c.setFollow(0.4, 0.7, 45); }
        if (how == 7) { c.shapePull(0, FM, 0.1, 0, 1, 0.5); c.shapeRelease(); }
        c.setVelocity(1, 0.5, -0.5);
        c.engine.noteOn(52, 100); r.play(0.8);
        std::vector<double> live, still, info; int note = -1;
        CHECK(c.engine.readLive(live, note, &info) && note == 52, "the live tones");
        c.soundNow(52, still);
        double e = 0;
        // every tone the note plays over -40 dB is in the picture, at its place and level
        for (size_t i = 0; i + 1 < live.size(); i += 2) {
            if (live[i + 1] < -40) continue;
            all++;
            double best = 99;
            for (size_t j = 0; j + 5 < still.size(); j += 6) if (std::fabs(still[j + 5] - live[i]) < 0.02) best = std::min(best, std::fabs(still[j + 1] - live[i + 1]));
            if (best > 3) missing++; else e = std::max(e, best);
        }
        worst = std::max(worst, e);
        std::printf("  25a the SPECTRUM, scene %d: %d tones shown, %d played; levels within %.1f dB; %d not matched\n", how, (int)still.size() / 6, (int)live.size() / 2, e, missing);
    }
    CHECK(missing * 500 <= all && worst < 1.5, "the SPECTRUM shows what is played (%d of %d not matched)", missing, all);
    Run r(9); richSound(r.c, true); r.c.randomCommits(63, 6);
    const auto t0 = std::chrono::steady_clock::now(); std::vector<double> v; for (int i = 0; i < 50; i++) r.c.soundNow(45, v);
    std::printf("  25a the picture takes %.2f ms\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() * 1000 / 50);
}
static void test25aState() {   // format 8: the sum, a batch's marks, a set of the build before
    Controller c(77);
    c.randomCommits(1, 5);
    c.brain.markHand();
    LaneMarks L[NLANES], M[NLANES];
    size_t sp[2] = {0, 0};
    std::vector<double> v = encodeState(c.brain, L, sp);
    CHECK(stateIntact(v), "a whole save is known as one");
    std::vector<double> w = v; w[w.size() / 2] += 1; CHECK(!stateIntact(w), "a changed one is not");
    CHECK(v[sp[0] - 1] == c.brain.count(), "the span starts at the first TIMBRE commit");
    const std::vector<std::vector<double>> parts = splitState2(v, sp[0], sp[1], 9);
    Gather g; std::vector<double> back; bool whole = false;
    for (int k = 0; k < STORES_25A; k++) whole = g.take(k, parts[(size_t)k], back);
    CHECK(whole && stateIntact(back), "and after the stores");
    const int n = c.brain.count();
    Brain b(5);
    CHECK(decodeState(v, b, M) && b.count() == n && b.undo() && b.count() == 1, "a batch undone at once after a reload too (%d -> %d)", n, b.count());
    std::vector<double> old = v; old.erase(old.begin() + 2, old.begin() + 4); old[1] = 7;
    Brain o(6); CHECK(decodeState(old, o, M) && o.count() == n && !stateIntact(old), "a format 7 set opens");
    CHECK(c.brain.undoWhat() == HIST_PARAM && c.brain.undo() && c.brain.count() == n && c.brain.undo() && c.brain.count() == 1 && !c.brain.canUndo(), "a hand's move, then the batch");
}
// after 25a (user 12-25: "the memory lines are too long to save (1107297 numbers)"): the list packed over the stores
static void testPacked() {
    LaneMarks L[NLANES];
    L[0].marks = {0, 3, 1}; L[0].legs = {4, 2}; L[1].steps = {0, -1, 2, 1, 2, 3}; L[4].steps = {1, -1, 0};
    typedef std::vector<std::vector<double>> Parts;
    auto save = [&](Controller& c, Nums& v, Packed& p) { PackSpans s; v = encodeState(c.brain, L, nullptr, &s); p = packState(v, s); return splitState3(p, 9); };
    auto put = [](const Parts& a, Parts& st) { int n = 0; for (int k = 0; k < STORES; k++) if (!a[(size_t)k].empty() && a[(size_t)k] != st[(size_t)k]) { st[(size_t)k] = a[(size_t)k]; n++; } return n; };
    auto open = [](const Parts& st) { Gather g; Nums w, got; for (int k = 0; k < STORES; k++) { Nums f; for (double x : st[(size_t)k]) f.push_back((float)x); if (!f.empty() && g.take(k, f, w)) got = w; } return got; };
    Controller c(78); Nums v; Packed p; Parts st((size_t)STORES);
    put(save(c, v, p), st); CHECK(open(st) == v && p.T[0] == PACK_SMALL && p.P[0] == PACK_SMALL && p.R[0] == PACK_SMALL, "a new device packs and reads back");
    int most = 0, big = 0;
    for (int k = 0; k < 18; k++) {   // every kind of commit, one at a time: few stores rewritten, the stale ones never in the way
        c.randomCommits(1 << (k % 6), 1);
        const Parts a = save(c, v, p); const int n = put(a, st);
        most = std::max(most, n); if (n > 2) big++;
        CHECK(!a.empty() && open(st) == v, "commit %d reads back exactly", k);
    }
    CHECK(most <= 3 && big <= 1, "a commit rewrites two stores at most, three where one fills (%d, %d)", most, big);
    c.brain.undo(); put(save(c, v, p), st); CHECK(open(st) == v, "after an undo too");
    // more than any build before could save
    for (int k = 0; k < 4; k++) c.randomCommits(63, 16);
    const Parts a = save(c, v, p); put(a, st);
    int used = 0; size_t longest = 0; for (const Nums& x : a) { if (!x.empty()) used++; longest = std::max(longest, x.size()); }
    std::printf("  saving: %d numbers packed to %d + %d + %d, in %d of %d stores\n", (int)v.size(), (int)p.T.size(), (int)p.P.size(), (int)p.R.size(), used, STORES);
    CHECK(v.size() > 700000 && used > 0 && used <= STORES / 2 && longest <= (size_t)STORE_MAX, "a very long line saves (%d numbers, %d stores)", (int)v.size(), used);
    CHECK(open(st) == v && stateIntact(v), "and comes back number for number");
    bool exact = true; for (const Nums& x : a) for (double y : x) exact = exact && (double)(float)y == y; CHECK(exact, "every number is one a 32-bit float holds");
    Brain b(5); LaneMarks M[NLANES]; CHECK(decodeState(open(st), b, M) && b.count() == c.brain.count() && b.pulls().size() > 0, "and opens");
    Parts half = st; for (int k = 0; k < STORES; k++) if (!a[(size_t)k].empty() && k != STORES - 1) { half[(size_t)k][1] += 1; break; }
    CHECK(open(half).empty(), "parts of two saves are not taken for one");
    // a 25a set opened, then saved this way over it; and a list no commit makes is kept as it is
    { Controller o(79); o.randomCommits(63, 2); size_t sp[2]; const Nums w = encodeState(o.brain, L, sp); const Parts q = splitState2(w, sp[0], sp[1], 9);
      Parts s2((size_t)STORES); for (int k = 0; k < STORES_25A; k++) s2[(size_t)k] = q[(size_t)k];
      CHECK(open(s2) == w, "a 25a set opens"); o.randomCommits(63, 1); Nums w2; Packed p2; put(save(o, w2, p2), s2); CHECK(open(s2) == w2, "and is saved the new way over it"); }
    { Nums odd = {1, 2, 3, 9, 9, 9, 7, 7, 5, 5, 5, 8}; PackSpans s; s.t0 = 2; s.t1 = 6; s.p0 = 7; s.p1 = 9; s.r1 = 11; const Packed q = packState(odd, s); Nums back; CHECK(unpackState(q, back) && back == odd, "a list it does not know stays as it is"); }
}
static void test25a() { testPacked(); test25aState(); test25aShown(); test25aLevels(); test25aFmCuts(); test25aPad(); test25aVelocity(); test25aMemory(); }

// 25b (user 12-25): with a SCALE every overtone in key; REVOICE follows the stand-in rule; RE-BLEND on the six lanes
static void testReblendKey() {
    int seen = 0, off = 0, bent = 0; double wide = 0;
    auto look = [&](Run& r, int note, int key, int scale, double frac, const char* what) {   // (frac: how far the whole note sits off its keys)
        const Timbre tb = r.c.brain.at(r.c.brain.cursor());
        const int off0 = off;
        const Voice* v = nullptr;
        for (int i = 0; i < VOICES; i++) if (r.c.engine.voice(i).note == note && r.c.engine.voice(i).ns > 1) v = &r.c.engine.voice(i);
        if (!v) { off++; return; }
        for (int i = 0; i < v->ns; i++) {
            const Block* b = tb.find(v->skey[i]);
            if (!b || b->layer != HARM || !v->sseen[i]) continue;
            const double m = note + 12 * std::log2((double)v->sratio[i]) - frac;
            if (b->slot == 1) { if (std::fabs(m - std::round(m)) > 1e-3) bent++; continue; }
            double d = 9; for (int p = (int)m - 8; p < m + 9; p++) if (inScale(p - key, scale)) d = std::min(d, std::fabs(m - p));
            seen++; wide = std::max(wide, d); if (d > OFFSET_CENTS / 100 + 0.01) off++;
        }
        CHECK(off == off0, "25b: %s: every overtone on a note of the scale (%d off)", what, off - off0);
    };
    Run r(77); Controller& c = r.c; richSound(c, false);
    c.setKey(9); c.setScale(2);
    c.engine.noteOn(45, 100); r.play(0.3);
    look(r, 45, 9, 2, 0, "REVOICE empty");
    c.shapePull(0, REVOICE, 0.5, 0, 1, 1); c.shapeRelease(); r.play(0.1);
    look(r, 45, 9, 2, 0, "REVOICE moved");
    c.setRange(3, 400, 1500, 12, 12); r.play(0.1); look(r, 45, 9, 2, 0, "REVOICE's RANGE");
    c.setMute(3, true); r.play(0.1); look(r, 45, 9, 2, 0, "REVOICE muted"); c.setMute(3, false);
    c.setPitch(3); r.play(0.6); look(r, 45, 9, 2, 0, "PITCH +3");
    c.setPitch(3.3); r.play(0.6); look(r, 45, 9, 2, 0.3, "PITCH +3.3: the note 30 cents up as a whole");
    c.setPitch(0); r.play(0.6);
    for (int s = 1; s < NSCALES; s++) { c.setKey(s); c.setScale(s); r.play(0.05); look(r, 45, s, s, 0, scaleName(s)); }
    CHECK(seen > 500 && bent == 0, "25b: the fundamental stays (%d overtones looked at)", seen);
    std::printf("  25b SCALE: %d overtones looked at, at most %.1f cents off their note (a tone's own detune is up to %d)\n", seen, wide * 100, (int)OFFSET_CENTS);
    CHECK(g_allocs == 0 && finite(r.out), "25b: nothing allocated while playing");
    // off again: as before
    Run a(77), b(77); richSound(a.c, false); richSound(b.c, false);
    b.c.setScale(3); b.c.engine.noteOn(45, 100); b.play(0.2); b.c.setScale(0); b.play(0.2); a.c.engine.noteOn(45, 100); a.play(0.4);
    const Voice &va = a.c.engine.voice(0), &vb = b.c.engine.voice(0);
    bool same = true; for (int i = 0; i < va.ns; i++) for (int j = 0; j < vb.ns; j++) if (va.skey[i] == vb.skey[j] && va.sseen[i] && vb.sseen[j] && std::fabs(va.sratio[i] / vb.sratio[j] - 1) > 1e-5f) same = false;
    CHECK(same, "25b: SCALE off: the natural overtones again");
}
static void test25bStandIns() {
    {   // the rule itself
        float v[SH_N] = {}, o[SH_N]; bool p[SH_N] = {};
        for (int n : {1, 2, 3, 4, 7, 8, 12, 40}) p[n - 1] = true;
        v[2] = 5; v[4] = 7; v[5] = -3; v[99] = 2;   // h3 there; h5, h6, h100 not
        standIns(v, p, o);
        CHECK(o[2] == 5 && o[3] == 7 && o[6] == -3 && o[7] == 0 && o[0] == 0, "25b: h5's move on h4, h6's on h7, h3 its own");
        int k = 0; for (float x : o) if (x != 0) k++;
        CHECK(k == 3, "25b: h100 has nothing within an octave: it rests (%d)", k);
    }
    // played: TIMBRE's next point is PRUNEd of every tone REVOICE moved; as many tones are still moved there
    int none = 0, runs = 0;
    for (int seed = 1; seed <= 6; seed++) {
        Run r(seed); Controller& c = r.c; richSound(c, false);
        c.shapePull(0, REVOICE, 0.5, 0.1, 0.6, 0.6); c.shapeRelease();
        const ShapeTable T = c.brain.shapes(REVOICE).back();
        std::vector<Timbre> ts = c.brain.timbres();
        Timbre cut = ts.back(); int want = 0;
        for (float x : T.v) if (x != 0) want++;
        cut.blocks.erase(std::remove_if(cut.blocks.begin(), cut.blocks.end(), [&](const Block& b) { return b.layer == HARM && b.slot > 1 && b.slot <= SH_N && T.v[b.slot - 1] != 0; }), cut.blocks.end());
        bool has[SH_N] = {}; { const Plan pl = buildPlan(ts.back(), cut, ROAD, 0.4, 1); std::copy(pl.harm[1], pl.harm[1] + SH_N, has); }   // (those that play)
        float on[SH_N]; standIns(T.v, has, on);
        int can = 0; for (float x : on) if (x != 0) can++;
        ts.push_back(cut);
        std::vector<ShapeTable> L[NSHAPE]; for (int l = 0; l < NSHAPE; l++) L[l] = c.brain.shapes(l);
        const double cs[NSHAPE] = {1, 0, 0};
        c.brain.restore(ts, c.brain.pulls(), c.brain.moves(), c.brain.amps(), c.brain.history(), c.brain.idsNext(), (double)ts.size() - 1, 0, 0);
        c.brain.restoreShapes(L, cs); c.restored();
        auto moved = [&]() {
            std::set<int> s; const Voice& v = c.engine.voice(0);
            const Timbre tb = c.brain.at(c.brain.cursor());
            for (int i = 0; i < v.ns; i++) if (v.sseen[i]) if (const Block* b = tb.find(v.skey[i])) if (b->layer == HARM && std::fabs(1200 * std::log2(v.sratio[i] / b->ratio) - b->cents) > 50) s.insert(b->slot);
            return (int)s.size();
        };
        c.engine.noteOn(45, 100); r.play(0.2);
        const int m = moved(); runs++;
        CHECK(m == can, "25b: REVOICE on a point without its tones: %d moved (want %d of %d)", m, can, want);
        if (!m) none++;
        // the way between the two TIMBRE points: no tone jumps
        double jump = 0; std::map<uint32_t, float> last;
        for (int k = 0; k <= 100; k++) {
            c.setCursor(TIMBRE, (double)ts.size() - 1 - k / 100.0); r.play(0.02);
            const Voice& v = c.engine.voice(0);
            for (int i = 0; i < v.ns; i++) if (v.sseen[i]) { auto it = last.find(v.skey[i]); if (it != last.end()) jump = std::max(jump, std::fabs(12 * std::log2((double)v.sratio[i] / it->second))); last[v.skey[i]] = v.sratio[i]; }
        }
        CHECK(jump < 0.6, "25b: between two TIMBRE points the stand-ins glide (%.2f st in a hundredth of the way)", jump);
    }
    CHECK(none == 0 && runs == 6 && g_allocs == 0, "25b: REVOICE never goes silent on a pruned point");
}
static void test25bReblend() {
    // TIMBRE: as many tones as before, the share it says new; Undo; the pull slides
    for (int seed = 1; seed <= 5; seed++) for (double u : {0.0, 0.5, 1.0}) {
        Brain b(seed); for (int k = 0; k < 3; k++) { b.pull(SOUND, ADD, k / 2.0, 1); b.release(); }
        const Timbre t0 = b.at(b.cursor()); const int n0 = t0.count(), c0 = b.count();
        b.sweep(REBLEND, 0, 1, 0, u); b.sweep(REBLEND, 0, 1, 1, u);
        const Timbre t1 = b.previewTarget(); int fresh = 0, kinds[2][3] = {};
        for (const Block& x : t1.blocks) { if (!t0.find(x.id)) fresh++; kinds[1][x.layer]++; }
        for (const Block& x : t0.blocks) kinds[0][x.layer]++;
        int in = 0; for (size_t i = 1; i < t0.blocks.size(); i++) if (std::log2(std::max(1.0, t0.blocks[i].ratio)) <= SWEEP_TOP) in++;
        const int want = std::max(1, (int)std::lround(thickShare(u) * in));
        CHECK(t1.count() == n0 && std::abs(fresh - want) <= 0, "25b: TIMBRE RE-BLEND %.1f: %d tones, %d before; %d new (want %d)", u, t1.count(), n0, fresh, want);
        CHECK((int)b.sweepCandidates()->size() == fresh && b.sweepLeaving() && (int)b.sweepLeaving()->size() == fresh, "25b: the SPECTRUM is told which");
        if (u < 1) CHECK(kinds[0][0] == kinds[1][0] && kinds[0][2] == kinds[1][2], "25b: harmonics for harmonics, noise for noise (%d to %d, %d to %d; %d tones)", kinds[0][0], kinds[1][0], kinds[0][2], kinds[1][2], n0);
        CHECK(b.release() && b.count() == c0 + 1 && b.undo() && b.count() == c0, "25b: one commit, one Undo");
    }
    { Brain b(3); b.sweep(REBLEND, 0, 1, 1, 1); CHECK(!b.release(), "25b: a plain sine has nothing to re-blend"); }
    // VIBRATO and AMP
    for (int amp = 0; amp < 2; amp++) {
        Brain b(11 + amp); for (int k = 0; k < 4; k++) { b.pull(SOUND, ADD, k / 3.0, 1); b.release(); }
        const int arc = amp ? REBLEND_AMP : REBLEND;
        b.msweep(arc, 0, 1, 0, 1, 1); CHECK(!b.release(), "25b: nothing moves: nothing to re-blend");
        b.msweep(amp ? ARC2 : ADD, 0.1, 0.7, amp ? 0.5 : 0.2, 0.8); b.release();
        auto st = [&]() { return amp ? b.amp(b.acount() - 1) : b.move(b.mcount() - 1); };
        auto depth = [&](const Wob& w) { return amp ? w.db + w.db2 : w.cents; };
        const MoveState s0 = st(); const int other = amp ? b.mcount() : b.acount();
        double mean0 = 0; for (const Wob& w : s0.w) mean0 += depth(w);
        for (double u : {0.0, 1.0}) {
            b.msweep(arc, 0, 1, 0, 0.5, u); b.msweep(arc, 0, 1, 0, 1, u); CHECK(b.release(), "25b: movement RE-BLEND commits");
            const MoveState s1 = st(); int ch = 0; double mean1 = 0;
            for (const Wob& w : s0.w) { const Wob* q = s1.find(w.id); if (!q || !q->moving() || std::fabs(depth(*q) - depth(w)) > 1e-3 * depth(w) || (amp && q->db < 1e-6)) ch++; }
            for (const Wob& w : s1.w) mean1 += depth(w);
            const int want = std::max(1, (int)std::lround(takeShare(u) * s0.w.size()));
            CHECK(s1.w.size() == s0.w.size() && std::abs(ch - want) <= 1, "25b: %s RE-BLEND %.0f: %d moving (%d before), %d changed (want %d)", amp ? "AMP" : "VIBRATO", u, (int)s1.w.size(), (int)s0.w.size(), ch, want);
            CHECK(mean1 > 0.6 * mean0 && mean1 < 1.6 * mean0, "25b: about as deep (%.2f of before)", mean1 / mean0);
            CHECK((amp ? b.mcount() : b.acount()) == other, "25b: only its own line gets a point");
            if (amp && u == 1) {   // (the plan plays the new rate, also after a second RE-BLEND)
                b.msweep(arc, 0, 1, 0, 1, 1); b.release();
                const MoveState s2 = st(); const auto L = b.makeAmpLine(); const MovePlan& P = L->base.back(); int bad = 0;
                for (const Wob& w : s2.w) { const MEntry* e = findMove(P, w.id); if (!e || (w.db > 1e-6 && (std::fabs(e->swell - w.swell) > 1e-5 || e->seed != w.seed)) || (w.db2 > 1e-6 && (std::fabs(e->swell2 - w.swell2) > 1e-5 || e->seed2 != w.seed2))) bad++; }
                CHECK(bad == 0 && P.e.size() >= s2.w.size(), "25b: AMP's new rhythm is what plays (%d not)", bad);
                b.undo();
            }
            CHECK(b.undo(), "25b: Undo"); const MoveState s3 = st();
            bool back = s3.w.size() == s0.w.size(); for (size_t i = 0; back && i < s0.w.size(); i++) back = s3.w[i].cents == s0.w[i].cents && s3.w[i].db == s0.w[i].db && s3.w[i].db2 == s0.w[i].db2;
            CHECK(back, "25b: and all is as it was");
        }
        // on another TIMBRE point (other tones) as many are changed; and saving keeps it
        b.msweep(arc, 0, 1, 0, 1, 0.3); b.release();
        const size_t was = b.pulls().back().t.size();
        b.sweep(REBLEND, 0, 1, 1, 1); b.release();
        const Timbre T = b.commit(b.count() - 1); const std::vector<MovePoint>& P = amp ? b.amps() : b.moves();
        const MoveState x0 = b.res(P[P.size() - 2], T, amp), x1 = b.res(P.back(), T, amp); size_t ch = 0;
        for (const Wob& w : x1.w) { const Wob* q = x0.find(w.id); if (!q || q->cents != w.cents || q->db != w.db || q->db2 != w.db2) ch++; }
        CHECK(x0.w.size() == x1.w.size() && ch == std::min(was, x0.w.size()), "25b: on other tones: %d of %d changed (the pull picked %d)", (int)ch, (int)x0.w.size(), (int)was);
        LaneMarks L[NLANES], M[NLANES]; Brain d(5);
        CHECK(decodeState(encodeState(b, L), d, M) && d.pulls().back().kind == (amp ? PULL_RE_AMP : PULL_RE), "25b: saved and back");
        const std::vector<double> e0 = encodeState(b, L), e1 = encodeState(d, M); size_t df = 6;   // (after the next free ids and random state: a deal took some)
         while (df < e0.size() && df < e1.size() && e0[df] == e1[df]) df++; CHECK(df == e0.size() && e0.size() == e1.size(), "25b: the same again (from %d of %d)", (int)df, (int)e0.size());
    }
    // REVOICE: as many moved as before, one by one as the pull goes; with a SCALE each jump is heard
    for (int scale : {0, 2}) for (int seed = 1; seed <= 6; seed++) {
        Controller c(seed); for (int k = 0; k < 5; k++) { c.pull(SOUND, ADD, k / 4.0, 1); c.release(); }
        c.setKey(9); c.setScale(scale);
        c.shapePull(0, REVOICE, 0.6, 0, 1, 0.75); c.shapeRelease();
        const ShapeTable o = c.brain.shapes(REVOICE).back(); int n0 = 0; for (float x : o.v) if (x != 0) n0++;
        ShapeTable prev = o; int steps = 0; bool one = true, count = true;
        for (int k = 0; k <= 100; k++) {
            c.shapePull(2, REVOICE, 1, 0, 1, k / 100.0, 45); const ShapeTable& t = c.brain.shapeHeld();
            int d = 0, n = 0; for (int i = 0; i < SH_N; i++) { if (t.v[i] != prev.v[i]) d++; if (t.v[i] != 0) n++; }
            if (d) steps++;
            if (d > 2) one = false;
            if (n != n0) count = false;
            prev = t;
        }
        int kept = 0; for (int i = 0; i < SH_N; i++) if (o.v[i] != 0 && prev.v[i] == o.v[i]) kept++;
        CHECK(one && count && steps == n0 && kept == 0, "25b: REVOICE RE-BLEND: %d jumps for %d tones, %d as they were, %s, %s", steps, n0, kept, one ? "one at a time" : "TOGETHER", count ? "as many" : "NOT AS MANY");
        if (scale) for (int i = 1; i < SH_N; i++) if (prev.v[i] != 0) { const double h = 45 + 12 * std::log2(i + 1.0); CHECK(std::fabs(revoiceTo(h, h, prev.v[i], 9, 2) - snapHome(h, 9, 2)) > 0.5, "25b: a jump to the note it is on"); }
        CHECK(c.shapeRelease() && c.brain.scount(REVOICE) == 3 && c.undo() && c.brain.scount(REVOICE) == 2, "25b: REVOICE: one commit, one Undo");
    }
    // VOWEL: as deep, slides; FM: never more than two modulators, no jump on the way, the carriers the same
    for (int seed = 1; seed <= 8; seed++) {
        Controller c(seed); for (int k = 0; k < 5; k++) { c.pull(SOUND, ADD, k / 4.0, 1); c.release(); }
        c.shapePull(2, VOWEL, 1, 0, 1, 1); CHECK(!c.shapeRelease(), "25b: no vowel: nothing to re-blend");
        c.shapePull(0, VOWEL, 0.3, 0.4, 0.5, 0.8); c.shapeRelease();
        const ShapeTable o = c.brain.shapes(VOWEL).back(); ShapeTable prev = o; double jump = 0, lo0 = 0, lo1 = 0, dif = 0, hi = -99;
        for (int k = 0; k <= 50; k++) { c.shapePull(2, VOWEL, 1, 0, 1, k / 50.0); const ShapeTable& t = c.brain.shapeHeld(); for (int i = 0; i < SH_N; i++) jump = std::max(jump, (double)std::fabs(t.v[i] - prev.v[i])); prev = t; }
        for (int i = 0; i < SH_N; i++) { lo0 = std::min(lo0, (double)o.v[i]); lo1 = std::min(lo1, (double)prev.v[i]); hi = std::max(hi, (double)prev.v[i]); dif = std::max(dif, (double)std::fabs(o.v[i] - prev.v[i])); }
        CHECK(jump < 1.5 && std::fabs(lo0 - lo1) < 4 && hi <= 1e-3 && dif > 6, "25b: VOWEL RE-BLEND: %.1f dB deep, %.1f before; %.1f apart; %.2f a step", lo1, lo0, dif, jump);
        CHECK(c.shapeRelease() && c.undo(), "25b: VOWEL: one commit, one Undo");
        for (int k = 0; k < 3; k++) { c.shapePull(0, FM, 0.2 + 0.3 * k, 0, 1, 0.8); c.shapeRelease(); }
        const ShapeTable f = c.brain.shapes(FM).back(); prev = f; double fj = 0; int over = 0, cars = 0, same = 0;
        auto dep = [](const ShapeTable& t, int i, int m) { for (int q = 0; q < FM_GLIDE; q++) if (t.fm[i][q] == m) return (double)t.fd[i][q]; return 0.0; };
        for (int k = 0; k <= 400; k++) {
            c.shapePull(2, FM, 1, 0, 1, k / 400.0); const ShapeTable& t = c.brain.shapeHeld();
            for (int i = 0; i < SH_N; i++) { int n = 0; for (int q = 0; q < FM_GLIDE; q++) if (t.fm[i][q]) n++; if (n > FM_SLOTS) over++; for (int m = 1; m <= FM_MOD_MAX; m++) fj = std::max(fj, std::fabs(dep(t, i, m) - dep(prev, i, m))); }
            prev = t;
        }
        for (int i = 0; i < SH_N; i++) { if ((f.fm[i][0] != 0) != (prev.fm[i][0] != 0)) over++; if (f.fm[i][0]) { cars++; for (int m = 1; m <= FM_MOD_MAX; m++) if (dep(f, i, m) > 0 && dep(prev, i, m) > 0) same++; } }
        CHECK(over == 0 && cars > 0 && same == 0 && fj < 0.6, "25b: FM RE-BLEND: %d carriers, %d old modulators left, %.2f a step", cars, same, fj);
        CHECK(c.shapeRelease() && c.undo(), "25b: FM: one commit, one Undo");
    }
    // held and let go while a note sounds, every lane at once: no clicks to infinity, nothing allocated by the audio
    Run r(9); richSound(r.c, true); Controller& c = r.c; c.setScale(2); c.randomCommits(63, 3); c.engine.noteOn(40, 100); r.play(0.2); g_allocs = 0;
    for (int l = 0; l < 6; l++) {
        for (int k = 0; k <= 20; k++) { if (l == 0) c.sweep(REBLEND, 0.1, 0.8, k / 20.0, 0.6); else if (l < 3) c.msweep(l + 2, 0.1, 0.8, 0, k / 20.0, 0.6); else c.shapePull(2, l - 3, 0.6, 0.1, 0.8, k / 20.0, 40); r.play(0.02); }
        if (l < 3) c.release(); else c.shapeRelease();
        r.play(0.1);
    }
    CHECK(finite(r.out) && peakOf(r.out) <= 1.0 && g_allocs == 0, "25b: RE-BLEND while a note sounds (peak %.2f)", peakOf(r.out));
}
int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "26") { testReblendKey(); test25bStandIns(); test25bReblend(); std::printf(fails ? "%d FAILED\n" : "all passed\n", fails); return fails ? 1 : 0; }   // (engine_test 26: the newest)
    if (argc > 1 && std::string(argv[1]) == "save") { testPacked(); std::printf(fails ? "%d FAILED\n" : "all passed\n", fails); return fails ? 1 : 0; }
    if (argc > 1 && std::string(argv[1]) == "shown") { test25aShown(); return fails ? 1 : 0; }
    if (argc > 1 && std::string(argv[1]) == "25") { testCutHz(); test22a(); test24b(); test25a(); std::printf(fails ? "%d FAILED\n" : "all passed\n", fails); return fails ? 1 : 0; }   // (engine_test 25: the newest)
    if (argc > 1 && std::string(argv[1]) == "fm") { test15bFm(); test15c(); test15d(); test15e(); test21a(); test22a(); test24b(); std::printf(fails ? "%d FAILED\n" : "all passed\n", fails); return fails ? 1 : 0; }   // (one test: engine_test fm)
    testModel();
    testPlans();
    testCircles();
    testDeals();
    testMovement();
    testDuck();
    test05a();
    testBigSound();
    testTone();
    testEq();
    testState();
    testSound();
    testCpu();
    testCpuHeavy();
    testQuiet();
    testEnv04f();
    testSwell();
    testLimiter();
    test08a();
    testSweep();
    testMoveSweep();
    testStandIns();
    testAmpScales();
    testOnset();
    testRoadOrder();
    testCuts();
    testNoteFree();
    testCutHz();
    testHalveControl();
    test11a();
    test12c();
    test11b();
    test08b();
    test12h();
    test13dVowel();
    test15bFm();
    test15c();
    test15d();
    test15e();
    test21a();
    test22a();
    test24b();
    test25a();
    testReblendKey(); test25bStandIns(); test25bReblend();
    if (argc > 1) render(argv[1]);
    std::printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    return fails ? 1 : 0;
}
