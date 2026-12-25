// sshaper.show (15c: the redesign's SPECTRUM strip; 09a's show-case before it): a Max UI object; source/display/show.h
// draws it and reads the mouse, this is only the Max side.
//   in:  shown <f dB layer width flags octaves ...> (sshaper~: the sound as played, and at a press with its candidates),
//        tool <lane> <action> <amount> (the tool column, sshaper.tool.js; lane -1: none armed)
//   out: sweep <circle> <arc> <from> <to> <strength> <along>, msweep <circle> <arc> <from> <to> <speed> <strength> <along>,
//        ssweep <wheel> <arc> <from> <to> <strength> <along>, release <circle>, cancel, redeal <circle> (to sshaper~)
// It repaints only while pressed or when it is told something new.
#include "ext.h"
#include "ext_obex.h"
#include "jpatcher_api.h"
#include "jgraphics.h"

#include "../maxpainter.h"
#include "../../display/show.h"
#include "../../engine/version.h"

#include <cstring>
#include <string>
#include <vector>

struct OutSink : shd::ShowSink {
    void* out = nullptr;
    void six(const char* m, int a, int b, double c, double d, double e, double f) {
        t_atom v[6];
        atom_setlong(v, a); atom_setlong(v + 1, b); atom_setfloat(v + 2, c); atom_setfloat(v + 3, d); atom_setfloat(v + 4, e); atom_setfloat(v + 5, f);
        outlet_anything(out, gensym(m), 6, v);
    }
    void sweep(int arc, double f0, double f1, double s, double along) override { six("sweep", 0, arc, f0, f1, s, along); }
    void msweep(int arc, double f0, double f1, double speed, double s, double along) override {   // (along: CALM's amount)
        t_atom v[7];
        atom_setlong(v, 1); atom_setlong(v + 1, arc); atom_setfloat(v + 2, f0); atom_setfloat(v + 3, f1);
        atom_setfloat(v + 4, speed); atom_setfloat(v + 5, s); atom_setfloat(v + 6, along);
        outlet_anything(out, gensym("msweep"), 7, v);
    }
    void ssweep(int wheel, int arc, double f0, double f1, double s, double along) override { six("ssweep", wheel, arc, f0, f1, s, along); }
    void release() override { t_atom a; atom_setlong(&a, 0); outlet_anything(out, gensym("release"), 1, &a); }
    void cancel() override { outlet_anything(out, gensym("cancel"), 0, nullptr); }
    void redeal(int circle) override { t_atom a; atom_setlong(&a, circle); outlet_anything(out, gensym("redeal"), 1, &a); }
};

struct t_shshow {
    t_jbox box;
    void* out;
    OutSink* sink;
    shd::ShowView* view;
    std::string* backText;   // (25b) what the stored layers were drawn for: the readout, the zone lit or not
    int zoneLit;
};

static t_class* s_class = nullptr;
static t_symbol* s_back;
static t_symbol* s_zone;

// the ground with its words and the zone at the foot are stored layers (25b): while notes play only the tones are drawn again
static void layer(t_shshow* x, t_object* pv, t_symbol* name, int part) {
    if (t_jgraphics* lg = jbox_start_layer((t_object*)x, pv, name, shd::ShowView::BOX_W, shd::ShowView::BOX_H)) {
        jgraphics_translate(lg, shd::ShowView::OX, shd::ShowView::OY);
        MaxPainter p; p.g = lg; x->view->paintPart(p, part);
        jbox_end_layer((t_object*)x, pv, name);
    }
    jbox_paint_layer((t_object*)x, pv, name, 0, 0);
}
static void shs_paint(t_shshow* x, t_object* pv) {
    t_jgraphics* g = (t_jgraphics*)patcherview_get_jgraphics(pv);
    const std::string words = x->view->readout();
    if (words != *x->backText) { jbox_invalidate_layer((t_object*)x, nullptr, s_back); *x->backText = words; }
    if (x->view->inZone() != (x->zoneLit != 0)) { jbox_invalidate_layer((t_object*)x, nullptr, s_zone); x->zoneLit = x->view->inZone(); }
    layer(x, pv, s_back, 1);
    jgraphics_save(g);
    jgraphics_translate(g, shd::ShowView::OX, shd::ShowView::OY);
    { MaxPainter p; p.g = g; x->view->paintPart(p, 2); }
    jgraphics_restore(g);
    layer(x, pv, s_zone, 4);
}
static void redraw(t_shshow* x, bool yes) { if (yes) jbox_redraw(&x->box); }
static void shs_mousedown(t_shshow* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDown(pt.x - shd::ShowView::OX, pt.y - shd::ShowView::OY)); }
static void shs_mousedrag(t_shshow* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDrag(pt.x - shd::ShowView::OX, pt.y - shd::ShowView::OY)); }
static void shs_mouseup(t_shshow* x, t_object*, t_pt, long) { redraw(x, x->view->mouseUp()); }

static void shs_anything(t_shshow* x, t_symbol* s, long argc, t_atom* argv) {
    const char* m = s->s_name;
    if (!std::strcmp(m, "shown")) {
        std::vector<double> v((size_t)argc);
        for (long i = 0; i < argc; i++) v[(size_t)i] = atom_getfloat(argv + i);
        x->view->setTones(v.data(), (int)argc);
        jbox_redraw(&x->box);
    } else if (!std::strcmp(m, "tool") && argc >= 3) {
        x->view->setTool((int)atom_getlong(argv), (int)atom_getlong(argv + 1), atom_getfloat(argv + 2));
        jbox_redraw(&x->box);
    }
}

static void* shs_new(t_symbol*, long argc, t_atom* argv) {
    t_dictionary* d = object_dictionaryarg(argc, argv);
    if (!d) return nullptr;
    t_shshow* x = (t_shshow*)object_alloc(s_class);
    if (!x) return nullptr;
    const long flags = JBOX_DRAWFIRSTIN | JBOX_NODRAWBOX | JBOX_DRAWINLAST | JBOX_GROWBOTH;
    jbox_new(&x->box, flags, argc, argv);
    x->box.b_firstin = (t_object*)x;
    x->out = outlet_new((t_object*)x, nullptr);
    attr_dictionary_process(x, d);
    x->sink = new OutSink(); x->sink->out = x->out;
    x->view = new shd::ShowView(x->sink);
    x->backText = new std::string(); x->zoneLit = 0;
    jbox_ready(&x->box);
    return x;
}

static void shs_free(t_shshow* x) { jbox_free(&x->box); delete x->view; delete x->sink; delete x->backText; }

static void shs_assist(t_shshow*, void*, long m, long, char* s) {
    std::snprintf(s, 256, "%s", m == ASSIST_INLET ? "shown <...> (sshaper~), tool <lane action amount> (the tool column)" : "sweep / msweep / ssweep / release / cancel / redeal (to sshaper~)");
}

void ext_main(void*) {
    t_class* c = class_new("sshaper.show", (method)shs_new, (method)shs_free, sizeof(t_shshow), 0L, A_GIMME, 0);
    c->c_flags |= CLASS_FLAG_NEWDICTIONARY;
    jbox_initclass(c, 0);
    class_addmethod(c, (method)shs_paint, "paint", A_CANT, 0);
    class_addmethod(c, (method)shs_mousedown, "mousedown", A_CANT, 0);
    class_addmethod(c, (method)shs_mousedrag, "mousedrag", A_CANT, 0);
    class_addmethod(c, (method)shs_mouseup, "mouseup", A_CANT, 0);
    class_addmethod(c, (method)shs_anything, "anything", A_GIMME, 0);
    class_addmethod(c, (method)shs_assist, "assist", A_CANT, 0);
    CLASS_ATTR_DEFAULT(c, "patching_rect", 0, "0. 0. 428. 64.");
    class_register(CLASS_BOX, c);
    s_class = c;
    s_back = gensym("sshaper_show_back"); s_zone = gensym("sshaper_show_zone");
    post("sshaper.show: %s ready", sh::VERSION);
}
