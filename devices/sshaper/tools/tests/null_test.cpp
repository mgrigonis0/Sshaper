// The before / after null test (build 08c, the CPU work): renders fixed scenes with the engine as it is and either
// writes them (the reference, made with the engine before a change) or compares them against a reference: the
// difference must stay far under the sound (DIFF_MAX_DB below the scene's own level), so a change that should not
// change the sound did not. The one change made to move the sound a hair (the wobbling voices' targets every other
// block) is turned off here: a waveform null can't judge it (the phases part ways); engine_test's testHalveControl
// measures it tone by tone instead.
//   g++ -std=c++17 -O2 -o null_test null_test.cpp
//   ./null_test write ref.raw      (with the old engine)
//   ./null_test compare ref.raw    (with the new one)
#define main engine_test_main
#include "engine_test.cpp"
#undef main
#include <fstream>
#include <cstring>
#include <string>

static constexpr double DIFF_MAX_DB = -60;   // HAND-PICKED: the difference at least 60 dB under the scene (rms)

static void exact(Run& r) { r.c.engine.halveControl = false; r.c.engine.noteFree = false; r.c.engine.cutFollow = false; }   // (12c: the two sound changes off too)
static std::vector<float> both(const Run& r) { std::vector<float> x = r.out; x.insert(x.end(), r.outR.begin(), r.outR.end()); return x; }   // (15f: both sides)
static std::vector<float> scene(int k) {
    switch (k) {
    case 0: {   // the heaviest sound, 8 notes, every tone wobbling
        Run r(77); exact(r); richSound(r.c, true);
        for (int n = 0; n < 8; n++) r.c.engine.noteOn(36 + n * 5, 100);
        r.play(3.0); for (int n = 0; n < 8; n++) r.c.engine.noteOff(36 + n * 5); r.play(1.0); return both(r); }
    case 1: {   // EQ, filter and its envelope, movement, notes coming and going
        Run r(21); exact(r); Controller& c = r.c;
        for (int i = 0; i < 6; i++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
        c.pull(SOUND, ARC2, 1, 0.5); c.release();
        for (int i = 0; i < 3; i++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
        const auto eq = eq8({0, 3, 2, 4, 4, -5, 6, -4});
        c.setEq(eq.data()); c.setFilter(5, 0.3); c.setFilterEnv(-2, 0.01, 0.3, -1, 0.2);
        for (int n = 0; n < 6; n++) { c.engine.noteOn(40 + n * 4, 90); r.play(0.4); if (n % 2) c.engine.noteOff(40 + (n - 1) * 4); }
        r.play(1.0); for (int n = 0; n < 6; n++) c.engine.noteOff(40 + n * 4); r.play(1.0); return both(r); }
    case 2: {   // the AMP line's drift, glue, a road on the timbre line
        Run r(31); exact(r); Controller& c = r.c; rich(c);
        for (int i = 0; i < 2; i++) { c.pull(MOVE, ADD, 1, 1); c.release(); }
        c.pull(MOVE, ARC2, 1, 1); c.release();
        PlayData pd; LanePlay& lp = pd.lane[TIMBRE]; lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = 3; lp.roadBeats[0] = 4; lp.roadBeats[1] = 4;
        c.setPlay(pd);
        c.engine.noteOn(45, 100); c.engine.noteOn(52, 80); r.play(3.0); c.engine.noteOff(45); c.engine.noteOff(52); r.play(1.0); return both(r); }
    case 3: {   // a still sound (nothing wobbling)
        Run r(77); exact(r); richSound(r.c, false);
        for (int n = 0; n < 4; n++) r.c.engine.noteOn(40 + n * 7, 100);
        r.play(2.0); return both(r); }
    default: {   // (15f, the CPU work) SHIMMER / WIDTH / FM, alone and together, on the heaviest moving sound
        const int v = k - 4;   // 0: SHIMMER 30 at WIDTH 0, 1: SHIMMER 30 + WIDTH 0.7, 2: WIDTH 1, 3: FM, 4: FM + SHIMMER 20 + WIDTH 0.5
        Run r(55 + v); exact(r); Controller& c = r.c; richSound(c, true);
        if (v >= 3) { c.shapePull(0, FM, 0.1, 0, 1, 0.8); c.shapeRelease(); }
        const double shim[5] = {30, 30, 0, 0, 20}, wid[5] = {0, 0.7, 1, 0, 0.5};
        c.setShimmer(shim[v]); c.setWidth(wid[v]);
        for (int n = 0; n < 4; n++) c.engine.noteOn(38 + n * 7, 100);
        r.play(2.0); for (int n = 0; n < 4; n++) c.engine.noteOff(38 + n * 7); r.play(0.5); return both(r); }
    }
}
static constexpr int SCENES = 9;

int main(int argc, char** argv) {
    if (argc < 3) { std::printf("null_test write|compare <file>\n"); return 2; }
    const bool write = std::string(argv[1]) == "write";
    std::vector<std::vector<float>> s;
    for (int k = 0; k < SCENES; k++) s.push_back(scene(k));
    if (write) {
        std::ofstream f(argv[2], std::ios::binary);
        for (auto& x : s) { const uint64_t n = x.size(); f.write((const char*)&n, 8); f.write((const char*)x.data(), n * 4); }
        std::printf("null test: wrote %d scenes to %s\n", SCENES, argv[2]);
        return 0;
    }
    std::ifstream f(argv[2], std::ios::binary);
    int bad = 0;
    for (int k = 0; k < SCENES; k++) {
        uint64_t n = 0; f.read((char*)&n, 8);
        std::vector<float> ref(n); f.read((char*)ref.data(), n * 4);
        double e = 0, d = 0, pk = 0;
        const size_t m = std::min<size_t>(n, s[k].size());
        for (size_t i = 0; i < m; i++) { e += (double)ref[i] * ref[i]; const double q = (double)s[k][i] - ref[i]; d += q * q; pk = std::max(pk, std::fabs(q)); }
        const double db = 10 * std::log10((d + 1e-30) / (e + 1e-30));
        const bool ok = n == s[k].size() && db < DIFF_MAX_DB;
        if (!ok) bad++;
        const bool same = n == s[k].size() && std::memcmp(ref.data(), s[k].data(), n * 4) == 0;   // (15f: bit-identical?)
        std::printf("  [%s] scene %d: %s\n", ok ? " ok " : "FAIL", k, same ? "bit-identical" : ("difference " + std::to_string(-db) + " dB under the sound (peak " + std::to_string(pk) + ")").c_str());
    }
    std::printf(bad ? "null test: %d FAILED\n" : "null test: all passed\n", bad);
    return bad ? 1 : 0;
}
