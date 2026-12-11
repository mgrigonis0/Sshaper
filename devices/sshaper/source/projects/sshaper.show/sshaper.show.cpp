// sshaper.show (09a, user 12-08): the show-case as a Max UI object (source/display/show.h draws it; this is only the
// Max side). It sits over the whole middle section, hidden; while a wheel's sweep is held it says "on" (the patch hides
// the middle section's own views and shows this box: 09c, Live drew the line display in front of it) and draws what
// the pull does; on let-go "off".
//   in:  tones <f dB layer width flags ...> (sshaper~, at a sweep's press; the circles' other messages are ignored),
//        gesture <kind arc on aimed out lo hi strength speed> (from the held circle; 09b: also as a plain list, which is
//        how [route gesture] passes it on)
//   out: on, off (the patch's [route on off]: show / hide by [thispatcher])
// It takes no clicks (ignoreclick in the patch): the held wheel keeps the mouse.
#include "ext.h"
#include "ext_obex.h"
#include "jpatcher_api.h"
#include "jgraphics.h"

#include "../maxpainter.h"
#include "../../display/show.h"
#include "../../engine/version.h"

#include <cstring>
#include <vector>

struct t_shshow {
    t_jbox box;
    void* out;
    shd::ShowView* view;
    bool shown;
};

static t_class* s_class = nullptr;

static void shs_paint(t_shshow* x, t_object* pv) {
    t_jgraphics* g = (t_jgraphics*)patcherview_get_jgraphics(pv);
    MaxPainter p; p.g = g; x->view->paint(p);
}

// on / off (09c): the patch hides the middle section's own views and shows this box, and the other way round
static void script(t_shshow* x, bool show) {
    outlet_anything(x->out, gensym(show ? "on" : "off"), 0, nullptr);
    x->shown = show;
}

static void shs_anything(t_shshow* x, t_symbol* s, long argc, t_atom* argv) {
    const char* m = s->s_name;
    if (!std::strcmp(m, "tones")) {
        std::vector<double> v((size_t)argc);
        for (long i = 0; i < argc; i++) v[(size_t)i] = atom_getfloat(argv + i);
        x->view->setTones(v.data(), (int)argc);
        if (x->shown) jbox_redraw(&x->box);
    } else if (!std::strcmp(m, "gesture") && argc >= 9) {
        shd::Gesture& g = x->view->g;
        g.kind = (int)atom_getlong(argv); g.arc = (int)atom_getlong(argv + 1); g.on = atom_getlong(argv + 2) != 0;
        g.aimed = atom_getlong(argv + 3) != 0; g.out = atom_getlong(argv + 4) != 0;
        g.lo = atom_getfloat(argv + 5); g.hi = atom_getfloat(argv + 6); g.str = atom_getfloat(argv + 7); g.speed = atom_getfloat(argv + 8);
        if (g.on != x->shown) script(x, g.on);
        if (g.on) jbox_redraw(&x->box);
    }
}

// 09b (user 12-09: the show-case never showed): [route p gesture] passes "gesture ..." on without its word, as a
// plain list of numbers; the list is the gesture
static void shs_list(t_shshow* x, t_symbol*, long argc, t_atom* argv) { shs_anything(x, gensym("gesture"), argc, argv); }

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
    x->view = new shd::ShowView();
    x->shown = false;
    jbox_ready(&x->box);
    return x;
}

static void shs_free(t_shshow* x) { jbox_free(&x->box); delete x->view; }

static void shs_assist(t_shshow*, void*, long m, long, char* s) {
    std::snprintf(s, 256, "%s", m == ASSIST_INLET ? "tones <...> (sshaper~), gesture <...> (the circles)" : "on / off (the patch shows / hides it)");
}

void ext_main(void*) {
    t_class* c = class_new("sshaper.show", (method)shs_new, (method)shs_free, sizeof(t_shshow), 0L, A_GIMME, 0);
    c->c_flags |= CLASS_FLAG_NEWDICTIONARY;
    jbox_initclass(c, 0);
    class_addmethod(c, (method)shs_paint, "paint", A_CANT, 0);
    class_addmethod(c, (method)shs_anything, "anything", A_GIMME, 0);
    class_addmethod(c, (method)shs_list, "list", A_GIMME, 0);
    class_addmethod(c, (method)shs_assist, "assist", A_CANT, 0);
    CLASS_ATTR_DEFAULT(c, "patching_rect", 0, "0. 0. 560. 161.");
    class_register(CLASS_BOX, c);
    s_class = c;
    post("sshaper.show: %s ready", sh::VERSION);
}
