// sshaper.line: the memory line as a Max UI object (source/display/line.h draws it and reads the mouse; this is only
// the Max side).
//   in:  line <n> <cursor>, mode <0|1|2>, heads <p...>
//   out: cursor <p>, road <i t i t ... i>, seq <a b t ...>  (to sshaper~; b = -1 for a point), p mode <m> (a tab)
// The back (panel, well, dots, markers) is a stored box layer, rebuilt only when it changes; each paint draws the
// cursor and the notes' playheads live (they move at most 25 times a second, only while notes sound).
#include "ext.h"
#include "ext_obex.h"
#include "jpatcher_api.h"
#include "jgraphics.h"

#include "../maxpainter.h"
#include "../../display/line.h"
#include "../../engine/version.h"

#include <cstring>
#include <vector>

struct OutSink : shd::LineSink {
    void* out = nullptr;
    void cursor(double p) override { t_atom a; atom_setfloat(&a, p); outlet_anything(out, gensym("cursor"), 1, &a); }
    void road(const std::vector<int>& marks, const std::vector<int>& legs) override {
        std::vector<t_atom> a(marks.size() * 2 + 1);
        long n = 0;
        for (size_t i = 0; i < marks.size(); i++) {
            atom_setlong(&a[n++], marks[i]);
            atom_setlong(&a[n++], i < legs.size() ? legs[i] : 0);
        }
        outlet_anything(out, gensym("road"), n, a.data());
    }
    void seq(const std::vector<shd::Step>& steps) override {
        std::vector<t_atom> a(steps.size() * 3 + 1);
        long n = 0;
        for (const shd::Step& s : steps) { atom_setlong(&a[n++], s.a); atom_setlong(&a[n++], s.b); atom_setlong(&a[n++], s.t); }
        outlet_anything(out, gensym("seq"), n, a.data());
    }
    void mode(int m) override {   // -> [route p] -> the hidden Mode parameter
        t_atom a[2]; atom_setsym(a, gensym("mode")); atom_setlong(a + 1, m);
        outlet_anything(out, gensym("p"), 2, a);
    }
};

struct t_shline {
    t_jbox box;
    void* out;
    OutSink* sink;
    shd::LineView* view;
    unsigned backBuilt;
};

static t_class* s_class = nullptr;
static t_symbol* s_back;

static void shl_paint(t_shline* x, t_object* pv) {
    t_jgraphics* g = (t_jgraphics*)patcherview_get_jgraphics(pv);
    if (x->view->backVersion != x->backBuilt) { jbox_invalidate_layer((t_object*)x, nullptr, s_back); x->backBuilt = x->view->backVersion; }
    if (t_jgraphics* lg = jbox_start_layer((t_object*)x, pv, s_back, shd::LineView::W, shd::LineView::H)) {
        MaxPainter p; p.g = lg; x->view->paintBack(p);
        jbox_end_layer((t_object*)x, pv, s_back);
    }
    jbox_paint_layer((t_object*)x, pv, s_back, 0, 0);
    MaxPainter p; p.g = g; x->view->paintTop(p);
}

static void redraw(t_shline* x, bool yes) { if (yes) jbox_redraw(&x->box); }
static void shl_mousedown(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDown(pt.x, pt.y)); }
static void shl_mousedrag(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDrag(pt.x, pt.y)); }
static void shl_mouseup(t_shline* x, t_object*, t_pt, long) { redraw(x, x->view->mouseUp()); }
static void shl_mousedoubleclick(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->doubleClick(pt.x, pt.y)); }

static void shl_anything(t_shline* x, t_symbol* s, long argc, t_atom* argv) {
    const char* m = s->s_name;
    if (!std::strcmp(m, "line") && argc >= 2) x->view->setLine((int)atom_getlong(argv), atom_getfloat(argv + 1));
    else if (!std::strcmp(m, "mode") && argc >= 1) x->view->setMode((int)atom_getlong(argv));
    else if (!std::strcmp(m, "heads")) {
        std::vector<double> h;
        for (long i = 0; i < argc; i++) h.push_back(atom_getfloat(argv + i));
        x->view->setHeads(h);
    } else return;
    jbox_redraw(&x->box);
}

static void* shl_new(t_symbol*, long argc, t_atom* argv) {
    t_dictionary* d = object_dictionaryarg(argc, argv);
    if (!d) return nullptr;
    t_shline* x = (t_shline*)object_alloc(s_class);
    if (!x) return nullptr;
    const long flags = JBOX_DRAWFIRSTIN | JBOX_NODRAWBOX | JBOX_DRAWINLAST | JBOX_GROWBOTH;
    jbox_new(&x->box, flags, argc, argv);
    x->box.b_firstin = (t_object*)x;
    x->out = outlet_new((t_object*)x, nullptr);
    x->sink = new OutSink(); x->sink->out = x->out;
    x->view = new shd::LineView(x->sink);
    x->backBuilt = 0;
    attr_dictionary_process(x, d);
    jbox_ready(&x->box);
    return x;
}

static void shl_free(t_shline* x) { jbox_free(&x->box); delete x->view; delete x->sink; }

static void shl_assist(t_shline*, void*, long m, long, char* s) {
    std::snprintf(s, 256, "%s", m == ASSIST_INLET ? "line <n cursor>, mode <m>, heads <p...>" : "cursor / road / seq (to sshaper~)");
}

void ext_main(void*) {
    t_class* c = class_new("sshaper.line", (method)shl_new, (method)shl_free, sizeof(t_shline), 0L, A_GIMME, 0);
    c->c_flags |= CLASS_FLAG_NEWDICTIONARY;
    jbox_initclass(c, 0);
    class_addmethod(c, (method)shl_paint, "paint", A_CANT, 0);
    class_addmethod(c, (method)shl_mousedown, "mousedown", A_CANT, 0);
    class_addmethod(c, (method)shl_mousedrag, "mousedrag", A_CANT, 0);
    class_addmethod(c, (method)shl_mouseup, "mouseup", A_CANT, 0);
    class_addmethod(c, (method)shl_mousedoubleclick, "mousedoubleclick", A_CANT, 0);
    class_addmethod(c, (method)shl_anything, "anything", A_GIMME, 0);
    class_addmethod(c, (method)shl_assist, "assist", A_CANT, 0);
    CLASS_ATTR_DEFAULT(c, "patching_rect", 0, "0. 0. 352. 114.");
    class_register(CLASS_BOX, c);
    s_class = c;
    s_back = gensym("sshaper_line_back");
    post("sshaper.line: %s ready", sh::VERSION);
}
