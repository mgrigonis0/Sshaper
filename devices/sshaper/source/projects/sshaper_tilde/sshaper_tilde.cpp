// sshaper~: the Max wrapper around the Sshaper engine (one object per device). Thin: everything that sounds or decides
// is in source/engine/ (controller.h) and tested offline.
//
// Argument: the device prefix ("sshaper~ ---shp"; Live turns "---" into a per-device number; only printed).
// Inlet 0 (messages):
//   note <pitch> <velocity>       MIDI (velocity 0 = off)
//   tempo <bpm>                   Live's tempo (roads and short roads are tempo-synced)
//   mode <0|1|2>, order <0|1|2>, fade <0..100>    the Live parameters
//   undo, reroll                  the Undo and Reroll buttons
//   redeal <circle>               a circle's re-deal button (sshaper.circle)
//   inh <dB>, noise <dB>, tilt <dB/oct>           the TONE dials
//   pull <circle> <arc> <along> <strength>, release <circle>    from the circles (sshaper.circle)
//   cursor <p>, road <i t i t ... i>, seq <a b t  a b t ...>      from the line (sshaper.line); t: time index 0..5
// Outlets: 0 left audio, 1 right audio, 2 the sound circle, 3 the movement circle, 4 the line, 5 the panel view
//   (circles: deal <m0 m1 m2>, info <text>; line: line <n> <cursor>, heads <p...>; view: count <n>)
// Threads: the audio thread runs Engine::process (never allocates, locks or frees); everything else runs on the
// main thread. A 40 ms clock sets a qelem that frees used plans and sends the notes' positions (only when they move).
// No state is saved in the set yet (2026-12-03a: a reopened set starts a new line; INSTALL.md says so).
#include "ext.h"
#include "ext_obex.h"
#include "z_dsp.h"

#include "../../engine/controller.h"
#include "../../engine/version.h"
#include "../../display/line.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace sh;

struct t_shaper {
    t_pxobject ob;
    Controller* c;
    void* out[4];          // sound circle, movement circle, line, view
    void* clock;
    void* q;
    float* bufL;
    float* bufR;
    long bufN;
    PlayData* play;        // the main thread's copy (sent as a new PlayData on every change)
    float lastHeads[VOICES];
    int lastOn[VOICES];
    int lastDeal[2][3];
    double tone[3];        // inharmonic dB, noise dB, tilt dB/oct
};

static t_class* s_class = nullptr;
constexpr double TICK_MS = 40;

static void sendInfo(t_shaper* x) {
    Controller& c = *x->c;
    for (int k = 0; k < 2; k++) {
        t_atom a[3];
        for (int i = 0; i < 3; i++) { atom_setlong(a + i, c.brain.dealSize(k, i)); x->lastDeal[k][i] = c.brain.dealSize(k, i); }
        outlet_anything(x->out[k], gensym("deal"), 3, a);
        const std::string s = k == 0 ? c.soundInfo() : c.moveInfo();
        t_atom t; atom_setsym(&t, gensym(s.c_str()));
        outlet_anything(x->out[k], gensym("info"), 1, &t);
    }
    t_atom l[2]; atom_setlong(l, c.brain.count()); atom_setfloat(l + 1, c.brain.cursor());
    outlet_anything(x->out[2], gensym("line"), 2, l);
    t_atom v; atom_setlong(&v, c.brain.count());
    outlet_anything(x->out[3], gensym("count"), 1, &v);
    atom_setlong(&v, c.brain.canUndo() && c.brain.count() == 1 ? 1 : 0);
    outlet_anything(x->out[3], gensym("back"), 1, &v);
}

static void sendPlay(t_shaper* x) { x->c->setPlay(*x->play); }

static void sh_q(t_shaper* x) {
    x->c->collect();
    bool changed = false;
    for (int i = 0; i < VOICES; i++) {
        const int on = x->c->engine.voiceOn[i].load();
        const float p = x->c->engine.voicePos[i].load();
        if (on != x->lastOn[i] || (on && std::fabs(p - x->lastHeads[i]) > 0.002f)) changed = true;
        x->lastOn[i] = on; x->lastHeads[i] = p;
    }
    if (!changed) return;
    t_atom a[VOICES];
    int n = 0;
    for (int i = 0; i < VOICES; i++) if (x->lastOn[i]) atom_setfloat(a + n++, x->lastHeads[i]);
    outlet_anything(x->out[2], gensym("heads"), n, a);
}
static void sh_tick(t_shaper* x) { qelem_set(x->q); clock_fdelay(x->clock, TICK_MS); }

static void sh_anything(t_shaper* x, t_symbol* s, long argc, t_atom* argv) {
    Controller& c = *x->c;
    const char* n = s->s_name;
    auto f = [&](int i) { return i < argc ? atom_getfloat(argv + i) : 0.0; };
    if (!std::strcmp(n, "note")) {
        const int p = (int)f(0), v = (int)f(1);
        if (p < 0 || p > 127) return;
        if (v > 0) c.engine.noteOn(p, v); else c.engine.noteOff(p);
    } else if (!std::strcmp(n, "tempo")) {
        if (f(0) > 1) c.engine.bpm = (float)f(0);
    } else if (!std::strcmp(n, "mode")) {
        x->play->mode = std::max(0, std::min(2, (int)f(0))); sendPlay(x);
    } else if (!std::strcmp(n, "order")) {
        x->play->order = std::max(0, std::min(2, (int)f(0))); sendPlay(x);
    } else if (!std::strcmp(n, "fade")) {
        c.setFadeLen(std::max(0.0, std::min(100.0, f(0))) / 100.0);
    } else if (!std::strcmp(n, "undo")) {
        if (c.undo()) sendInfo(x);
    } else if (!std::strcmp(n, "reroll")) {
        c.reroll();
        sendInfo(x);
    } else if (!std::strcmp(n, "redeal")) {
        c.redeal((int)f(0) == 0 ? SOUND : MOVE);
        sendInfo(x);
    } else if (!std::strcmp(n, "inh") || !std::strcmp(n, "noise") || !std::strcmp(n, "tilt")) {
        const int w = n[0] == 'i' ? 0 : (n[0] == 'n' ? 1 : 2);
        x->tone[w] = f(0);
        c.setTone(x->tone[0], x->tone[1], x->tone[2]);
    } else if (!std::strcmp(n, "pull")) {
        c.pull((int)f(0), (int)f(1), f(2), f(3));
        const int k = (int)f(0) == 0 ? 0 : 1;
        bool dealt = false;   // a hold somewhere new deals again: the circles' sizes follow
        for (int i = 0; i < 3; i++) if (c.brain.dealSize(k, i) != x->lastDeal[k][i]) dealt = true;
        if (dealt) sendInfo(x);
    } else if (!std::strcmp(n, "release")) {
        c.release();
        sendInfo(x);
    } else if (!std::strcmp(n, "cursor")) {
        c.setCursor(f(0));
        t_atom l[2]; atom_setlong(l, c.brain.count()); atom_setfloat(l + 1, c.brain.cursor());
        outlet_anything(x->out[2], gensym("line"), 2, l);
    } else if (!std::strcmp(n, "road")) {   // i t i t ... i
        PlayData& p = *x->play;
        p.nroad = 0;
        for (long i = 0; i < argc && p.nroad < 32; i += 2) {
            p.road[p.nroad] = (float)f((int)i);
            const int ti = std::max(0, std::min(5, (int)f((int)i + 1)));
            p.roadBeats[p.nroad] = (float)shd::TIME_BEATS[ti];
            p.nroad++;
        }
        sendPlay(x);
    } else if (!std::strcmp(n, "seq")) {   // a b t ...
        PlayData& p = *x->play;
        p.nsteps = 0;
        for (long i = 0; i + 2 < argc + 0 && p.nsteps < 64; i += 3) {
            const int ti = std::max(0, std::min(5, (int)f((int)i + 2)));
            p.steps[p.nsteps++] = {(float)f((int)i), (float)f((int)i + 1), (float)shd::TIME_BEATS[ti]};
        }
        sendPlay(x);
    } else if (!std::strcmp(n, "hello")) {
        sendInfo(x);   // (the displays ask when they load)
    } else object_warn((t_object*)x, "doesn't understand \"%s\"", n);
}
static void sh_int(t_shaper*, long) {}
static void sh_float(t_shaper*, double) {}

static void sh_perform64(t_shaper* x, t_object*, double**, long, double** outs, long numouts, long n, long, void*) {
    if (numouts < 2 || n > x->bufN) return;
    x->c->engine.process(x->bufL, x->bufR, (int)n);
    for (long i = 0; i < n; i++) { outs[0][i] = x->bufL[i]; outs[1][i] = x->bufR[i]; }
}

static void sh_dsp64(t_shaper* x, t_object* dsp64, short*, double samplerate, long maxvectorsize, long) {
    x->c->engine.prepare(samplerate);
    if (maxvectorsize > x->bufN) {   // (main thread: dsp is off while this runs)
        delete[] x->bufL; delete[] x->bufR;
        x->bufN = maxvectorsize;
        x->bufL = new float[x->bufN]; x->bufR = new float[x->bufN];
    }
    object_method(dsp64, gensym("dsp_add64"), x, sh_perform64, 0, NULL);
}

static void sh_assist(t_shaper*, void*, long m, long a, char* s) {
    if (m == ASSIST_INLET) { std::snprintf(s, 256, "notes, the parameters, the circles and the line"); return; }
    const char* t[6] = {"(signal) Left out", "(signal) Right out", "To the sound circle", "To the movement circle", "To the line", "To the panel view"};
    std::snprintf(s, 256, "%s", t[a < 0 ? 0 : (a > 5 ? 5 : a)]);
}

static void* sh_new(t_symbol*, long argc, t_atom* argv) {
    t_shaper* x = (t_shaper*)object_alloc(s_class);
    if (!x) return nullptr;
    dsp_setup((t_pxobject*)x, 1);
    for (int i = 3; i >= 0; i--) x->out[i] = outlet_new((t_object*)x, NULL);
    outlet_new((t_object*)x, "signal");
    outlet_new((t_object*)x, "signal");
    x->ob.z_misc |= Z_NO_INPLACE;
    const uint64_t seed = (uint64_t)std::chrono::steady_clock::now().time_since_epoch().count() ^ (uint64_t)(uintptr_t)x;
    x->c = new Controller(seed);
    x->c->engine.prepare(sys_getsr());
    x->bufN = 4096; x->bufL = new float[x->bufN]; x->bufR = new float[x->bufN];
    x->play = new PlayData();
    for (int i = 0; i < VOICES; i++) { x->lastHeads[i] = -1; x->lastOn[i] = 0; }
    for (int k = 0; k < 2; k++) for (int i = 0; i < 3; i++) x->lastDeal[k][i] = -1;
    for (int i = 0; i < 3; i++) x->tone[i] = 0;
    x->q = qelem_new(x, (method)sh_q);
    x->clock = clock_new(x, (method)sh_tick);
    clock_fdelay(x->clock, 50.);
    const char* pre = argc > 0 && atom_gettype(argv) == A_SYM ? atom_getsym(argv)->s_name : "";
    post("sshaper~ %s (engine) ready, device %s", VERSION, pre);
    return x;
}

static void sh_free(t_shaper* x) {
    dsp_free((t_pxobject*)x);
    clock_unset(x->clock); object_free(x->clock);
    qelem_unset(x->q); qelem_free(x->q);
    delete x->c;
    delete x->play;
    delete[] x->bufL; delete[] x->bufR;
}

void ext_main(void*) {
    t_class* c = class_new("sshaper~", (method)sh_new, (method)sh_free, (long)sizeof(t_shaper), 0L, A_GIMME, 0);
    class_addmethod(c, (method)sh_dsp64, "dsp64", A_CANT, 0);
    class_addmethod(c, (method)sh_assist, "assist", A_CANT, 0);
    class_addmethod(c, (method)sh_int, "int", A_LONG, 0);
    class_addmethod(c, (method)sh_float, "float", A_FLOAT, 0);
    class_addmethod(c, (method)sh_anything, "anything", A_GIMME, 0);
    class_dspinit(c);
    class_register(CLASS_BOX, c);
    s_class = c;
}
