// CPU bench (build 12a): the audio thread's time per 128-sample buffer, the way Live calls it, on the user's case
// (12-11: "peaking sometimes at 70%"): chords of the heaviest moving sound (PITCH MOD and AMP drift, EQ, filter and its
// envelope) where each chord starts while the last still rings out (1 s release). Reports the mean and the worst
// buffers as % of the buffer's own time (128 / 48 kHz = 2.67 ms), the number Live's CPU meter shows.
//   g++ -std=c++17 -O2 -o cpu_bench tools/tests/cpu_bench.cpp && ./cpu_bench [reps] [scenes] [glide 0/1] [shimmer ct] [memory s]
// (12c: scene 2, the same chords of a still sound: what SHIMMER costs where nothing else moves)
#define main engine_test_main
#include "engine_test.cpp"
#undef main

static constexpr int BUF = 128;   // (Live's usual buffer at 48 kHz)

struct Stats { double mean = 0, p99 = 0, worst = 0; };

static bool g_glide = true;
static double g_shim = 0;   // (12c) SHIMMER, cents (argv 4)
static double g_mem = 0;    // (25a) MEMORY, seconds (argv 5; REVOICE on a road too, so tones leave their pitches)
static Stats bench(int scene) {
    Run run(77);
    Controller& c = run.c;
    c.engine.glideAll = g_glide;
    richSound(c, scene != 2);
    if (scene != 2) { c.pull(MOVE, ARC2, 1, 1); c.release(); }   // (an AMP drift on top of the PITCH MOD; 12c scene 2: a still sound)
    c.setShimmer(g_shim);
    const auto eq = eq8({0, 3, 2, 4, 4, -5, 6, -4});
    c.setEq(eq.data()); c.setFilter(5, 0.3); c.setFilterEnv(-2, 0.01, 0.3, -1, 0.2);
    c.engine.aR = 1.0f;   // (a 1 s release: the next chord starts while this one rings out)
    if (scene == 1) {     // a road on the TIMBRE line: every note's place moves all the time
        for (int k = 0; k < 2; k++) { c.pull(SOUND, ADD, 0.5, 1); c.release(); }
        PlayData pd; LanePlay& lp = pd.lane[TIMBRE]; lp.mode = ROADM; lp.nroad = 2; lp.road[0] = 0; lp.road[1] = c.brain.count() - 1;
        lp.roadBeats[0] = 4; lp.roadBeats[1] = 4;
        if (g_mem > 0) { c.shapePull(0, REVOICE, 0.3, 0, 1, 1); c.shapeRelease(); LanePlay& rv = pd.lane[3]; rv = lp; rv.road[1] = c.brain.countOf(3) - 1; c.setMemory(g_mem); }
        c.setPlay(pd);
    } else c.setMemory(g_mem);
    const int chords[3][4] = {{36, 43, 48, 52}, {41, 48, 53, 57}, {43, 50, 55, 59}};
    float L[BUF], R[BUF];
    std::vector<double> t;
    const int perChord = (int)(0.75 * SR / BUF);   // (a chord every 0.75 s, held 0.5 s)
    for (int k = 0; k < 12; k++) {
        const int* ch = chords[k % 3];
        for (int n = 0; n < 4; n++) c.engine.noteOn(ch[n], 100);
        for (int b = 0; b < perChord; b++) {
            if (b == (int)(0.5 * SR / BUF)) for (int n = 0; n < 4; n++) c.engine.noteOff(ch[n]);
            const auto t0 = std::chrono::steady_clock::now();
            c.engine.process(L, R, BUF);
            const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            if (k >= 2) t.push_back(100 * s / (BUF / SR));   // (the first two chords warm up)
            c.collect();
        }
    }
    Stats st;
    for (double x : t) st.mean += x;
    st.mean /= t.size();
    std::sort(t.begin(), t.end());
    st.p99 = t[(size_t)(0.99 * (t.size() - 1))];
    st.worst = t.back();
    return st;
}

int main(int argc, char** argv) {
    const int reps = argc > 1 ? std::atoi(argv[1]) : 5, scenes = argc > 2 ? std::atoi(argv[2]) : 2;   // (callgrind: 1 1)
    if (argc > 3) g_glide = std::atoi(argv[3]) != 0;   // (0: gliding voices every block, as before 12a)
    if (argc > 4) g_shim = std::atof(argv[4]);         // (12c: SHIMMER, cents)
    if (argc > 5) g_mem = std::atof(argv[5]);          // (25a: MEMORY, seconds)
    const char* names[3] = {"chords, every tone moving", "the same on a TIMBRE road", "chords, a still sound (12c)"};
    for (int scene = 0; scene < scenes; scene++) {
        Stats best; best.mean = best.p99 = best.worst = 1e9;
        for (int rep = 0; rep < reps; rep++) {   // (the least of five runs: the container's own noise only ever adds)
            const Stats s = bench(scene);
            best.mean = std::min(best.mean, s.mean); best.p99 = std::min(best.p99, s.p99); best.worst = std::min(best.worst, s.worst);
        }
        std::printf("%-28s mean %5.1f %%   1 %% worst %5.1f %%   worst %5.1f %%  of each 128-sample buffer\n", names[scene], best.mean, best.p99, best.worst);
    }
    return 0;
}
