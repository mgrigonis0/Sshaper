// sshaper.eq: the FILTER and AMP pages' displays as a Max UI object (source/display/eq.h draws them and reads the mouse;
// this is only the Max side). Attribute "kind" (08a): 0 the EQ, 1 the FILTER envelope, 2 the AMP page's envelopes.
//   in:  <parameter name> <value> (eqlo eqlg eq1o eq1g eq2o eq2g eqho eqhg eq3o eq3g eq1q eq2q eq3q eqfo eqfr fes fea fed feh fer aa ad as ar,
//        eqfol anchor fslope; echoed by Live), note <midi>, partials <o dB ...>
//   out: p <name> <value> (to the hidden Live parameters)
// Nothing here moves on its own: the whole picture is one stored layer, rebuilt only when a value changes or a handle
// is dragged.
#include "ext.h"
#include "ext_obex.h"
#include "jpatcher_api.h"
#include "jgraphics.h"

#include "../maxpainter.h"
#include "../../display/eq.h"
#include "../../engine/version.h"

#include <algorithm>
#include <cstring>
#include <vector>

struct OutSink : shd::EqSink {
    void* out = nullptr;
    void param(const char* name, double v) override {
        t_atom a[2]; atom_setsym(a, gensym(name)); atom_setfloat(a + 1, v);
        outlet_anything(out, gensym("p"), 2, a);
    }
};

struct t_sheq {
    t_jbox box;
    void* out;
    OutSink* sink;
    shd::EqView* view;
    unsigned built;
    unsigned builtLive;   // (08b)
    long kind;
};

static t_class* s_class = nullptr;
static t_symbol* s_layer;
static t_symbol* s_live;   // (08b)
static t_symbol* s_top;    // (08b)

// three stored layers (08b, RULEBOOK "Layers"): the back and the top rebuilt when a setting changes, the partials (live,
// up to ~25 a second) on their own between them; the envelope kinds draw everything in the back layer
static void layer(t_sheq* x, t_object* pv, t_symbol* name, int part) {
    if (t_jgraphics* lg = jbox_start_layer((t_object*)x, pv, name, x->view->W(), x->view->H())) {
        MaxPainter p; p.g = lg; x->view->paintPart(p, part);
        jbox_end_layer((t_object*)x, pv, name);
    }
    jbox_paint_layer((t_object*)x, pv, name, 0, 0);
}
static void sheq_paint(t_sheq* x, t_object* pv) {
    if (x->view->backVersion != x->built) {
        jbox_invalidate_layer((t_object*)x, nullptr, s_layer); jbox_invalidate_layer((t_object*)x, nullptr, s_top);
        jbox_invalidate_layer((t_object*)x, nullptr, s_live);   // (the partials sit by the note: it may have moved)
        x->built = x->view->backVersion;
    }
    if (x->view->liveVersion != x->builtLive) { jbox_invalidate_layer((t_object*)x, nullptr, s_live); x->builtLive = x->view->liveVersion; }
    layer(x, pv, s_layer, 1);
    if (x->kind == 0) { layer(x, pv, s_live, 2); layer(x, pv, s_top, 4); }
}

static void redraw(t_sheq* x, bool yes) { if (yes) jbox_redraw(&x->box); }
static void sheq_mousedown(t_sheq* x, t_object*, t_pt pt, long mods) { redraw(x, x->view->mouseDown(pt.x, pt.y, (mods & eAltKey) != 0)); }   // (05a: alt on a bump = its Q)
static void sheq_mousedrag(t_sheq* x, t_object*, t_pt pt, long mods) { redraw(x, x->view->mouseDrag(pt.x, pt.y, (mods & eShiftKey) != 0)); }   // (08b: Shift = fine)
static void sheq_mouseup(t_sheq* x, t_object*, t_pt, long) { redraw(x, x->view->mouseUp()); }
static void sheq_mousedoubleclick(t_sheq* x, t_object*, t_pt pt, long) { redraw(x, x->view->doubleClick(pt.x, pt.y)); }

static void sheq_anything(t_sheq* x, t_symbol* s, long argc, t_atom* argv) {
    const char* m = s->s_name;
    if (!std::strcmp(m, "note") && argc >= 1) x->view->setNote((int)atom_getlong(argv));
    else if (!std::strcmp(m, "partials")) {
        std::vector<double> p;
        for (long i = 0; i < argc; i++) p.push_back(atom_getfloat(argv + i));
        x->view->setPartials(p);
    } else if (argc >= 1) {
        if (x->view->grabbed() >= 0) return;   // (a parameter's own echo while it is dragged: the drag leads)
        if (!x->view->set(m, atom_getfloat(argv))) return;
    } else return;
    jbox_redraw(&x->box);
}

static void* sheq_new(t_symbol*, long argc, t_atom* argv) {
    t_dictionary* d = object_dictionaryarg(argc, argv);
    if (!d) return nullptr;
    t_sheq* x = (t_sheq*)object_alloc(s_class);
    if (!x) return nullptr;
    const long flags = JBOX_DRAWFIRSTIN | JBOX_NODRAWBOX | JBOX_DRAWINLAST | JBOX_GROWBOTH;
    jbox_new(&x->box, flags, argc, argv);
    x->box.b_firstin = (t_object*)x;
    x->out = outlet_new((t_object*)x, nullptr);
    x->kind = 0;
    attr_dictionary_process(x, d);
    x->sink = new OutSink(); x->sink->out = x->out;
    x->view = new shd::EqView(x->sink, (int)std::max(0L, std::min(2L, x->kind)));
    x->built = 0;
    x->builtLive = 0;
    jbox_ready(&x->box);
    return x;
}

static void sheq_free(t_sheq* x) { jbox_free(&x->box); delete x->view; delete x->sink; }

static void sheq_assist(t_sheq*, void*, long m, long, char* s) {
    std::snprintf(s, 256, "%s", m == ASSIST_INLET ? "parameters, note <midi>, partials <o dB ...>" : "p <name> <value> (to the parameters)");
}

void ext_main(void*) {
    t_class* c = class_new("sshaper.eq", (method)sheq_new, (method)sheq_free, sizeof(t_sheq), 0L, A_GIMME, 0);
    c->c_flags |= CLASS_FLAG_NEWDICTIONARY;
    jbox_initclass(c, 0);
    class_addmethod(c, (method)sheq_paint, "paint", A_CANT, 0);
    class_addmethod(c, (method)sheq_mousedown, "mousedown", A_CANT, 0);
    class_addmethod(c, (method)sheq_mousedrag, "mousedrag", A_CANT, 0);
    class_addmethod(c, (method)sheq_mouseup, "mouseup", A_CANT, 0);
    class_addmethod(c, (method)sheq_mousedoubleclick, "mousedoubleclick", A_CANT, 0);
    class_addmethod(c, (method)sheq_anything, "anything", A_GIMME, 0);
    class_addmethod(c, (method)sheq_assist, "assist", A_CANT, 0);
    CLASS_ATTR_LONG(c, "kind", 0, t_sheq, kind);
    CLASS_ATTR_DEFAULT(c, "patching_rect", 0, "0. 0. 299. 142.");
    class_register(CLASS_BOX, c);
    s_class = c;
    s_layer = gensym("sshaper_eq_layer"); s_live = gensym("sshaper_eq_live"); s_top = gensym("sshaper_eq_top");
    post("sshaper.eq: %s ready", sh::VERSION);
}
