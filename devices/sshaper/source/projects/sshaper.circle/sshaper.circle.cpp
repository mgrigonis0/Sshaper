// sshaper.circle: a shaping circle as a Max UI object (source/display/circle.h draws it and reads the mouse; this is
// only the Max side). Attribute "kind": 0 sound, 1 movement.
//   in:  deal <m0> <m1> <m2>, kmap <arc> <k0 .. k100>, info <text>, spread <octaves> (08a: the movement circle has no knob)
//   in (08b): smode <0|1> (SOUND's WHEEL | SWEEP switch)
//   out: pull <circle> <arc> <along> <strength>, sweep <circle> <arc> <from> <to> <strength> (08b), release <circle>,
//        redeal <circle>  (to sshaper~), p <name> <v> (the knob, the switch)
// The back (panel, well, ring) is a stored box layer, rebuilt only when it changes; each paint draws the top (the lit
// arc, the puck, the header) live. A circle repaints only while it is dragged or when its counts change.
#include "ext.h"
#include "ext_obex.h"
#include "jpatcher_api.h"
#include "jgraphics.h"

#include "../maxpainter.h"
#include "../../display/circle.h"
#include "../../engine/version.h"

#include <algorithm>
#include <cstring>
#include <string>

struct t_shcircle;
struct OutSink : shd::CircleSink {
    void* out = nullptr;
    long kind = 0;
    void pull(int arc, double along, double strength) override {
        t_atom a[4];
        atom_setlong(a, kind); atom_setlong(a + 1, arc); atom_setfloat(a + 2, along); atom_setfloat(a + 3, strength);
        outlet_anything(out, gensym("pull"), 4, a);
    }
    void sweep(int arc, double f0, double f1, double strength) override {   // 08b: a SWEEP pull
        t_atom a[5];
        atom_setlong(a, kind); atom_setlong(a + 1, arc); atom_setfloat(a + 2, f0); atom_setfloat(a + 3, f1); atom_setfloat(a + 4, strength);
        outlet_anything(out, gensym("sweep"), 5, a);
    }
    void release() override { t_atom a; atom_setlong(&a, kind); outlet_anything(out, gensym("release"), 1, &a); }
    void redeal() override { t_atom a; atom_setlong(&a, kind); outlet_anything(out, gensym("redeal"), 1, &a); }
    // the corner knob (06b): "p <name> <value>" to its hidden Live parameter
    void param(const char* name, double v) override {
        t_atom a[2]; atom_setsym(a, gensym(name)); atom_setfloat(a + 1, v);
        outlet_anything(out, gensym("p"), 2, a);
    }
};

struct t_shcircle {
    t_jbox box;
    void* out;
    OutSink* sink;
    shd::CircleView* view;
    long kind;
    unsigned backBuilt;
    void* flashClock;   // the re-deal arrow's 150 ms flash (05a)
};

static t_class* s_class = nullptr;
static t_symbol* s_back;

static void shc_paint(t_shcircle* x, t_object* pv) {
    t_jgraphics* g = (t_jgraphics*)patcherview_get_jgraphics(pv);
    if (x->view->backVersion != x->backBuilt) { jbox_invalidate_layer((t_object*)x, nullptr, s_back); x->backBuilt = x->view->backVersion; }
    if (t_jgraphics* lg = jbox_start_layer((t_object*)x, pv, s_back, shd::CircleView::W, shd::CircleView::H)) {
        MaxPainter p; p.g = lg; x->view->paintBack(p);
        jbox_end_layer((t_object*)x, pv, s_back);
    }
    jbox_paint_layer((t_object*)x, pv, s_back, 0, 0);
    MaxPainter p; p.g = g; x->view->paintTop(p);
}

static void redraw(t_shcircle* x, bool yes) { if (yes) jbox_redraw(&x->box); }
static void shc_mousedown(t_shcircle* x, t_object*, t_pt pt, long) {
    x->view->flash = false;
    redraw(x, x->view->mouseDown(pt.x, pt.y));
    if (x->view->flash) clock_delay(x->flashClock, 150);   // agreed (12-05): 150 ms
}
static void shc_flashoff(t_shcircle* x) { redraw(x, x->view->flashOff()); }
static void shc_mousedrag(t_shcircle* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDrag(pt.x, pt.y)); }
static void shc_mouseup(t_shcircle* x, t_object*, t_pt, long) { redraw(x, x->view->mouseUp()); }

static void shc_anything(t_shcircle* x, t_symbol* s, long argc, t_atom* argv) {
    const char* m = s->s_name;
    if (!std::strcmp(m, "deal")) {
        for (int i = 0; i < 3 && i < argc; i++) x->view->m[i] = (int)atom_getlong(argv + i);
        jbox_redraw(&x->box);
    } else if (!std::strcmp(m, "kmap") && argc >= 2) {
        int k[shd::CircleView::KN + 1];
        const int n = (int)std::min<long>(argc - 1, shd::CircleView::KN + 1);
        for (int i = 0; i < n; i++) k[i] = (int)atom_getlong(argv + 1 + i);
        x->view->setKmap((int)atom_getlong(argv), k, n);
    } else if ((!std::strcmp(m, "spread") || !std::strcmp(m, "sync")) && argc >= 1) {   // 06b: the corner knob's parameter
        if (x->view->kind == 0 && m[1] == 'p') { x->view->knobV = atom_getfloat(argv); jbox_redraw(&x->box); }
    } else if (!std::strcmp(m, "smode") && argc >= 1) {   // 08b: WHEEL | SWEEP (its Live parameter)
        if (x->view->kind == 0) { x->view->setSweepMode(atom_getlong(argv) != 0); jbox_redraw(&x->box); }
    } else if (!std::strcmp(m, "adrift") && argc >= 1) {   // (07a's AMP DRIFT: unused since 08a)
    } else if (!std::strcmp(m, "info")) {
        std::string t;
        for (long i = 0; i < argc; i++) {
            if (i) t += " ";
            if (atom_gettype(argv + i) == A_SYM) t += atom_getsym(argv + i)->s_name;
            else { char b[32]; std::snprintf(b, sizeof b, "%g", atom_getfloat(argv + i)); t += b; }
        }
        x->view->info = t;
        jbox_redraw(&x->box);
    }
}

static void* shc_new(t_symbol*, long argc, t_atom* argv) {
    t_dictionary* d = object_dictionaryarg(argc, argv);
    if (!d) return nullptr;
    t_shcircle* x = (t_shcircle*)object_alloc(s_class);
    if (!x) return nullptr;
    const long flags = JBOX_DRAWFIRSTIN | JBOX_NODRAWBOX | JBOX_DRAWINLAST | JBOX_GROWBOTH;
    jbox_new(&x->box, flags, argc, argv);
    x->box.b_firstin = (t_object*)x;
    x->out = outlet_new((t_object*)x, nullptr);
    x->kind = 0;
    attr_dictionary_process(x, d);
    x->sink = new OutSink(); x->sink->out = x->out; x->sink->kind = x->kind;
    x->view = new shd::CircleView(x->sink, (int)x->kind);
    x->backBuilt = 0;
    x->flashClock = clock_new(x, (method)shc_flashoff);
    jbox_ready(&x->box);
    return x;
}

static void shc_free(t_shcircle* x) { jbox_free(&x->box); object_free(x->flashClock); delete x->view; delete x->sink; }

static void shc_assist(t_shcircle*, void*, long m, long, char* s) {
    std::snprintf(s, 256, "%s", m == ASSIST_INLET ? "deal <m0 m1 m2>, kmap <arc k...>, info <text>, spread <oct>" : "pull / release / redeal (to sshaper~), p <name> <v> (the knob)");
}

void ext_main(void*) {
    t_class* c = class_new("sshaper.circle", (method)shc_new, (method)shc_free, sizeof(t_shcircle), 0L, A_GIMME, 0);
    c->c_flags |= CLASS_FLAG_NEWDICTIONARY;
    jbox_initclass(c, 0);
    class_addmethod(c, (method)shc_paint, "paint", A_CANT, 0);
    class_addmethod(c, (method)shc_mousedown, "mousedown", A_CANT, 0);
    class_addmethod(c, (method)shc_mousedrag, "mousedrag", A_CANT, 0);
    class_addmethod(c, (method)shc_mouseup, "mouseup", A_CANT, 0);
    class_addmethod(c, (method)shc_anything, "anything", A_GIMME, 0);
    class_addmethod(c, (method)shc_assist, "assist", A_CANT, 0);
    CLASS_ATTR_LONG(c, "kind", 0, t_shcircle, kind);
    CLASS_ATTR_DEFAULT(c, "patching_rect", 0, "0. 0. 155. 169.");
    class_register(CLASS_BOX, c);
    s_class = c;
    s_back = gensym("sshaper_circle_back");
    post("sshaper.circle: %s ready", sh::VERSION);
}
