// The Max wrapper itself (source/projects/sshaper_tilde/sshaper_tilde.cpp) with a stand-in for Max (fakemax/), a Live
// that keeps the parameters and the stores and has its own undo history: Undo of the hand's moves (hand.h), Reset, and
// Live's Cmd+Z on a save. g++ -std=c++17 -O2 -w -Itools/tests/fakemax -o /tmp/wt tools/tests/wrapper_test.cpp && /tmp/wt
#include "../../source/projects/sshaper_tilde/sshaper_tilde.cpp"

inline void* object_alloc(t_class*) { return std::calloc(1, sizeof(t_shaper)); }

static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; std::printf("  FAIL %s:%d ", __FILE__, __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

struct Live {
    t_shaper* x;
    std::map<std::string, double> par, dflt;
    std::vector<double> store[STORES];
    struct Step { std::string name; double was = 0; int k = -1; std::vector<double> chunk; };
    std::vector<Step> steps;   // Live's own undo history: one step for each parameter or store set
    int can = 0;

    Live() {
        ext_main(nullptr);
        x = (t_shaper*)sh_new(nullptr, 0, nullptr);
        fake::out = [this](int o, const std::string& s, const std::vector<t_atom>& a) { got(o, s, a); };
        for (const char* n : {"tpos", "mpos", "eqfr", "harm", "mem", "tturn", "padx", "pady", "gain", "sscale", "toff", "tlen", "mlen", "alen", "rvlen", "vwlen", "svlen"}) dflt[n] = 0;
        dflt["padx"] = dflt["pady"] = 50; dflt["vlev"] = 100;
        std::vector<t_atom> d;
        for (const auto& p : dflt) { t_atom t[2]; atom_setsym(t, gensym(p.first.c_str())); atom_setfloat(t + 1, p.second); d.push_back(t[0]); d.push_back(t[1]); }
        sh_anything(x, gensym("defaults"), (long)d.size(), d.data());
        par = dflt;
        for (const auto& p : par) say(p.first, {p.second});
        say("init", {});
    }
    ~Live() { fake::out = nullptr; sh_free(x); std::free(x); }
    void say(const std::string& n, std::vector<double> v) {
        std::vector<t_atom> a(v.size() + 1);
        for (size_t i = 0; i < v.size(); i++) atom_setfloat(&a[i], v[i]);
        sh_anything(x, gensym(n.c_str()), (long)v.size(), a.data());
    }
    void got(int o, const std::string& s, const std::vector<t_atom>& a) {
        if (o == 6) { steps.push_back({s, par[s], -1, {}}); par[s] = a[0].num; say(s, {par[s]}); }
        if (o == 3 && s == "canundo") can = (int)a[0].num;
        if (o == 2 && s == "raction") for (int l = 0; l < NLANES; l++) if ((int)a[0].num >> l & 1) { say("road", {(double)l, 0, 2, 1}); say("seq", {(double)l, 0, 1, 2}); }   // (the lines' answer)
        if (o == 5) {
            const int k = (int)a[0].num;
            if (s == "statelist") { steps.push_back({"", 0, k, store[k]}); store[k].clear(); for (size_t i = 1; i < a.size(); i++) store[k].push_back(a[i].num); }
            load(k);
        }
    }
    void load(int k) { std::vector<double> v = {(double)k}; v.insert(v.end(), store[k].begin(), store[k].end()); say("load", v); }
    void wait(double ms) { for (double t = 0; t < ms; t += 40) { fake::now += 40; sh_q(x); } }
    // a value from outside (automation), and by the mouse
    void set(const std::string& n, double v) { par[n] = v; say(n, {v}); }
    void turn(const std::string& n, double to, int moves = 5) {
        const double from = par[n];
        steps.push_back({n, from, -1, {}});
        say("mouse", {1});
        for (int i = 1; i <= moves; i++) { fake::now += 20; set(n, from + (to - from) * i / moves); }
        say("mouse", {0});
        wait(400);
    }
    void press(const std::string& button) { say("mouse", {1}); say(button, {}); say("mouse", {0}); wait(400); }
    void cmdZ() { const Step s = steps.back(); steps.pop_back(); if (s.k >= 0) { store[s.k] = s.chunk; load(s.k); } else set(s.name, s.was); wait(400); }
    void commit() { say("sweep", {0, 0, .2, .8, 1}); fake::now += 50; say("release", {0}); wait(100); }
    int points() { return x->c->brain.count(); }
};

static void testHand() {
    Live L;
    L.wait(2000);
    CHECK(L.can == 0, "nothing to undo at the start");
    // in order: a knob, a point, a knob, a drag on the points, two knobs in one move
    L.turn("harm", -20); L.commit(); L.turn("gain", -6);
    CHECK(L.can == 1 && L.points() == 2, "a point (%d)", L.points());
    L.say("mouse", {1}); for (double p : {.9, .7, .4}) { fake::now += 20; L.say("cursor", {0, p}); } L.say("mouse", {0}); L.wait(400);
    L.say("mouse", {1}); for (double p : {60., 80.}) { fake::now += 20; L.set("padx", p); L.set("pady", 100 - p); } L.say("mouse", {0}); L.wait(400);
    L.press("undo"); CHECK(L.par["padx"] == 50 && L.par["pady"] == 50 && L.par["gain"] == -6, "the PAD back in one Undo (%g %g)", L.par["padx"], L.par["pady"]);
    L.press("undo"); CHECK(L.x->c->brain.cursor() == 1 && L.points() == 2, "the place on the points back (%g)", L.x->c->brain.cursor());
    L.press("undo"); CHECK(L.par["gain"] == 0 && L.points() == 2, "GAIN back (%g)", L.par["gain"]);
    L.press("undo"); CHECK(L.points() == 1 && L.par["harm"] == -20, "the point gone");
    L.press("undo"); CHECK(L.par["harm"] == 0 && L.can == 0, "HARMONIC back, nothing left (%g, %d)", L.par["harm"], L.can);
    // RANDOM ACTION: every lane it gave a road and a step, in one Undo
    L.commit(); L.say("mouse", {1}); L.say("raction", {5, 3}); L.say("mouse", {0}); L.wait(400);
    CHECK(L.x->lanes[0].marks.size() == 2 && L.x->lanes[2].steps.size() == 3 && L.x->lanes[1].marks.empty(), "RANDOM ACTION on two lanes");
    L.press("undo"); CHECK(L.x->lanes[0].marks.empty() && L.x->lanes[2].steps.empty() && L.points() == 2, "back in one Undo");
    L.press("undo"); CHECK(L.points() == 1 && L.can == 0, "then the point");
    // automation is no hand: alone, and while the mouse holds another knob
    for (int i = 0; i < 30; i++) { fake::now += 40; L.set("eqfr", i / 40.); }
    CHECK(L.can == 0, "automation is not undone");
    L.say("mouse", {1}); for (int i = 0; i < 10; i++) { fake::now += 40; L.set("eqfr", i / 50.); L.set("harm", -i); } L.say("mouse", {0}); L.wait(400);
    const double r = L.par["eqfr"];
    L.press("undo"); CHECK(L.par["harm"] == 0 && L.par["eqfr"] == r && L.can == 0, "only the knob in the hand");
    // a click that changes nothing, and a turn back to where it was
    L.say("mouse", {1}); L.say("mouse", {0}); L.wait(400); CHECK(L.can == 0, "a click alone");
    L.say("mouse", {1}); L.set("harm", -5); L.set("harm", 0); L.say("mouse", {0}); L.wait(400); CHECK(L.can == 0, "turned and turned back");
    // the value told just before its press, and just after the release
    L.set("sscale", 3); fake::now += 30; L.say("mouse", {1}); L.say("mouse", {0}); L.wait(400); CHECK(L.can == 1, "a value told before its press");
    L.press("undo"); CHECK(L.par["sscale"] == 0 && L.can == 0, "and back (%g)", L.par["sscale"]);
    // a POS knob: the knob and the place
    L.commit(); L.commit();
    L.say("cursor", {0, 1.5}); L.wait(400);
    L.turn("tpos", 25); CHECK(std::fabs(L.x->c->brain.cursor() - .5) < 1e-6, "POS moves the place (%g)", L.x->c->brain.cursor());
    L.press("undo"); CHECK(L.par["tpos"] == 0 && std::fabs(L.x->c->brain.cursor() - 1.5) < 1e-6, "POS back, the place where it was (%g, %g)", L.par["tpos"], L.x->c->brain.cursor());
    // Live's own Cmd+Z on a knob: it leaves Sshaper's list
    L.press("undo"); L.press("undo"); L.press("undo"); CHECK(L.can == 0 && L.points() == 1, "all back (%d, %d)", L.can, L.points());
    L.turn("harm", -9); CHECK(L.can == 1, "a turn");
    L.cmdZ(); CHECK(L.par["harm"] == 0 && L.can == 0, "Cmd+Z took it: nothing left to undo (%d)", L.can);
}

static void testReset() {
    Live L;
    L.wait(2000);
    L.turn("harm", -20); L.commit();
    L.press("reset"); CHECK(L.par["harm"] == 0 && L.points() == 1 && L.can == 1, "Reset");
    L.turn("gain", -3);   // (a turn after a Reset: it goes first, then the Reset)
    L.press("undo"); CHECK(L.par["gain"] == 0 && L.points() == 1 && L.par["harm"] == 0, "the turn after the Reset first");
    L.press("undo"); CHECK(L.par["harm"] == -20 && L.points() == 2, "then the Reset (%g, %d)", L.par["harm"], L.points());
    L.press("undo"); L.press("undo"); CHECK(L.par["harm"] == 0 && L.points() == 1 && L.can == 0, "then what was before it (%g, %d, %d)", L.par["harm"], L.points(), L.can);
}

static void testCmdZ() {
    std::vector<double> kept[STORES];
    {
        Live L;
        L.wait(2000);
        L.commit(); L.wait(11000); const size_t one = L.steps.size();
        L.commit(); L.wait(11000); const size_t two = L.steps.size();
        CHECK(one >= 1 && two > one, "two saves (%d, %d steps)", (int)one, (int)two);
        CHECK(L.points() == 3, "three points");
        std::vector<double> newest[STORES];
        for (int k = 0; k < STORES; k++) newest[k] = L.store[k];
        std::vector<Live::Step> redo;
        while (L.steps.size() > one) L.cmdZ();
        CHECK(L.points() == 2 && !L.x->torn, "Cmd+Z on the save: the point before it (%d)", L.points());
        L.wait(30000); CHECK(L.steps.size() == one, "following a Cmd+Z writes nothing");
        for (int k = 0; k < STORES; k++) if (L.store[k] != newest[k]) { L.store[k] = newest[k]; L.load(k); }
        CHECK(L.points() == 3, "Redo: the point again (%d)", L.points());
        // half a save taken back and left there: the stores are written anew
        if (two - one > 1) {
            L.commit(); L.wait(11000);
            L.cmdZ(); CHECK(L.points() == 4, "half of it: nothing yet (%d)", L.points());
            L.wait(11000);
            for (int k = 0; k < STORES; k++) kept[k] = L.store[k];
        } else std::printf("  (a save is one store here)\n");
    }
    Live M;   // (a set saved after that)
    for (int k = 0; k < STORES; k++) { M.store[k] = kept[k]; }
    M.wait(1000);
    CHECK(M.points() == 4, "a set saved after half a Cmd+Z opens whole (%d)", M.points());
    CHECK(M.steps.empty(), "opening a set writes nothing");
    M.wait(12000); M.press("undo"); CHECK(M.points() == 3, "and its Undo goes on (%d)", M.points());
}

// 25b: RE-BLEND on every lane, by the messages the SPECTRUM sends: a point like any tool's, one Undo, and saved
static void testReblendTool() {
    Live L;
    L.wait(2000);
    for (int k = 0; k < 3; k++) L.commit();
    for (int l = 0; l < 6; l++) {
        auto at = [&](bool re, double strength) {
            if (l == 0) L.say("sweep", {0, re ? 3. : 0., 0, 1, strength, .5});
            else if (l < 3) L.say("msweep", {1, re ? 2. + l : l - 1., 0, 1, .5, strength, .5});
            else L.say("ssweep", {re ? 2. : 0., l - 3., 0, 1, strength, .5});
        };
        auto points = [&] { const Brain& b = L.x->c->brain; return l == 0 ? b.count() : l == 1 ? (int)b.moves().size() : l == 2 ? (int)b.amps().size() : b.scount(l - 3); };
        at(false, 1); fake::now += 50; L.say("release", {0}); L.wait(100);
        const int n = points();
        for (double s : {.1, .5, 1.}) { at(true, s); fake::now += 50; }
        CHECK(L.x->pulling == 1 << l, "RE-BLEND, lane %d: its own line shows the new point (%d)", l, L.x->pulling);
        L.say("release", {0}); L.wait(100);
        CHECK(points() == n + 1, "RE-BLEND, lane %d: a point (%d, %d)", l, n, points());
        L.press("undo"); CHECK(points() == n, "RE-BLEND, lane %d: gone in one Undo (%d, %d)", l, n, points());
        for (double s : {.3, 1.}) at(true, s);
        L.say("cancel", {}); L.wait(100); CHECK(points() == n, "RE-BLEND, lane %d: let go in the strip, nothing kept", l);
    }
}

// LENGTH (user 12-25): OFFSET stays on the step it was on while steps come and go, and an Undo puts both back
static void testLength() {
    Live L;
    L.wait(2000);
    auto seq = [&](std::vector<int> pts) {   // (a click on POINTS: what the lane was, then its steps)
        std::vector<double> v = {0};
        for (int p : pts) { v.push_back(p); v.push_back(-1); v.push_back(2); }
        L.say("mouse", {1}); L.say("mouse", {0}); L.say("cleared", {0}); L.say("seq", v); L.wait(400);
    };
    auto start = [&] { Engine& e = L.x->c->engine; return seqStart(e.laneOff[0].load(), L.x->play->lane[0].nsteps); };
    auto told = [&] { return std::fabs(L.par["toff"] / 100 - L.x->c->engine.laneOff[0].load()) < 1e-6; };
    L.commit(); L.commit(); L.commit();
    seq({0, 1, 2, 3});
    L.turn("toff", 50); CHECK(start() == 2, "OFFSET on step 3 of 4 (%d)", start());
    const size_t was = L.steps.size();
    seq({0, 1, 2, 3, 0, 1}); CHECK(start() == 2 && told(), "two more steps: still step 3 (%d, %g)", start(), L.par["toff"]);
    CHECK(L.steps.size() == was + 1, "Live's control told once (%d)", (int)(L.steps.size() - was));
    seq({1, 2, 3, 0, 1}); CHECK(start() == 1 && told(), "the first step out: the same step, now number 2 (%d)", start());
    L.press("undo"); CHECK(start() == 2 && L.x->play->lane[0].nsteps == 6 && told(), "Undo: the step and OFFSET back (%d of %d)", start(), L.x->play->lane[0].nsteps);
    L.press("undo"); CHECK(L.par["toff"] == 50 && L.x->play->lane[0].nsteps == 4 && told(), "Undo: 50 %% of 4 again (%g)", L.par["toff"]);
    // a point deleted: its steps go
    L.say("mouse", {1}); L.say("delpoint", {0, 0}); L.say("mouse", {0}); L.wait(400);
    CHECK(L.x->play->lane[0].nsteps == 3 && start() == 1 && told(), "a point before it deleted: the same step (%d of %d)", start(), L.x->play->lane[0].nsteps);
    L.press("undo"); CHECK(L.par["toff"] == 50 && L.x->play->lane[0].nsteps == 4 && start() == 2, "and back (%g)", L.par["toff"]);
    L.press("undo"); CHECK(L.par["toff"] == 0, "then OFFSET's own turn (%g)", L.par["toff"]);
    // GLOBAL's LENGTH: heard while it is dragged, one Undo for every lane
    const char* N[6] = {"tlen", "mlen", "alen", "rvlen", "vwlen", "svlen"};
    L.say("mouse", {1});
    for (int v = 1; v <= 4; v++) { fake::now += 20; for (const char* n : N) L.say(n, {(double)v}); }
    bool heard = true; for (int l = 0; l < 6; l++) heard = heard && L.x->c->engine.laneLen[l].load() == 4;
    CHECK(heard, "LENGTH 4 on every lane, before the mouse is let go");
    L.say("mouse", {0}); for (const char* n : N) L.set(n, 4); L.wait(400);
    L.press("undo");
    bool back = true; for (int l = 0; l < 6; l++) back = back && L.x->c->engine.laneLen[l].load() == 0 && L.par[N[l]] == 0;
    CHECK(back, "one Undo: all again on every lane");
    L.turn("tlen", 4); L.press("reset"); CHECK(L.par["tlen"] == 0, "Reset: all");
    L.press("undo"); CHECK(L.par["tlen"] == 4, "and back (%g)", L.par["tlen"]);
}

int main() {
    testLength();
    testReblendTool();
    testHand();
    testReset();
    testCmdZ();
    std::printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    return fails ? 1 : 0;
}
