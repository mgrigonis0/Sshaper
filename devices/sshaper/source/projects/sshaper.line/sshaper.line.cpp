// sshaper.line: the three memory lines (08a) as a Max UI object (source/display/line.h draws them and reads the mouse; this is
// only the Max side).
//   in:  line <lane> <n> <cursor>, mode / mmode / amode <m> (timbre, movement, AMP lane), order / morder / aorder <o>,
//        toff .. svoff, goff <0..100>, tlen .. svlen <0..64> (LENGTH, 0: all: the steps that do not play are grey),
//        fade <0..100>, tpos / mpos / apos <0..100> (11a), pulling <lane mask>, heads <t m a  t m a ...>, setroad <lane> <i t ... i>, setseq <lane> <a b t ...>
//   out: cursor <lane> <p>, road <lane> <i t i t ... i>, seq <lane> <a b t ...>  (to sshaper~; b = -1 for a point),
//        cleared <lane> (05a: a double-click is about to clear the lane; sshaper~ keeps it for Undo),
//        delpoint <lane> <k> (15e: a point's x clicked; sshaper~ takes the point out, keeping the lane for Undo),
//        p mode|mmode|amode <m>, p order|morder|aorder <o>, p fade <v>, p tpos|mpos|apos <v> (11a) (to the hidden parameters), hdr tcount|mcount|acount <n>
// The back (panel, wells, dots, markers, the lanes' controls) is a stored box layer, rebuilt only when it changes; each
// paint draws the cursors and the notes' playheads live (they move at most 25 times a second, only while notes sound).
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
    void cursor(int lane, double p) override { t_atom a[2]; atom_setlong(a, lane); atom_setfloat(a + 1, p); outlet_anything(out, gensym("cursor"), 2, a); }
    void road(int lane, const std::vector<int>& marks, const std::vector<int>& legs) override {
        std::vector<t_atom> a(marks.size() * 2 + 2);
        long n = 0;
        atom_setlong(&a[n++], lane);
        for (size_t i = 0; i < marks.size(); i++) {
            atom_setlong(&a[n++], marks[i]);
            if (i + 1 < marks.size()) atom_setlong(&a[n++], i < legs.size() ? legs[i] : 0);
        }
        outlet_anything(out, gensym("road"), n, a.data());
    }
    void seq(int lane, const std::vector<shd::Step>& steps) override {
        std::vector<t_atom> a(steps.size() * 3 + 2);
        long n = 0;
        atom_setlong(&a[n++], lane);
        for (const shd::Step& s : steps) { atom_setlong(&a[n++], s.a); atom_setlong(&a[n++], s.b); atom_setlong(&a[n++], s.t); }
        outlet_anything(out, gensym("seq"), n, a.data());
    }
    void mode(int lane, int m) override {   // -> [route p] -> the hidden Mode / Move Mode parameter
        static const char* N[6] = {"mode", "mmode", "amode", "rvmode", "vwmode", "svmode"};   // (12h: the SHAPE lanes 3 .. 5)
        t_atom a[2]; atom_setsym(a, gensym(N[lane < 0 || lane > 5 ? 0 : lane])); atom_setlong(a + 1, m);
        outlet_anything(out, gensym("p"), 2, a);
    }
    void order(int lane, int o) override {   // 08a: each lane its own order
        static const char* N[6] = {"order", "morder", "aorder", "rvorder", "vworder", "svorder"};
        t_atom a[2]; atom_setsym(a, gensym(N[lane < 0 || lane > 5 ? 0 : lane])); atom_setlong(a + 1, o);
        outlet_anything(out, gensym("p"), 2, a);
    }
    void cleared(int lane) override { t_atom a; atom_setlong(&a, lane); outlet_anything(out, gensym("cleared"), 1, &a); }
    void delPoint(int lane, int k) override { t_atom a[2]; atom_setlong(a, lane); atom_setlong(a + 1, k); outlet_anything(out, gensym("delpoint"), 2, a); }   // (15e)
    void fade(double v) override { t_atom a[2]; atom_setsym(a, gensym("fade")); atom_setfloat(a + 1, v); outlet_anything(out, gensym("p"), 2, a); }
    void pos(int lane, double v) override {   // 11a: a POSITION knob -> its hidden Live parameter
        static const char* N[6] = {"tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"};
        t_atom a[2]; atom_setsym(a, gensym(N[lane < 0 ? 0 : (lane > 5 ? 5 : lane)])); atom_setfloat(a + 1, v); outlet_anything(out, gensym("p"), 2, a);
    }
    void focused(int lane) override { t_atom a; atom_setlong(&a, lane); outlet_anything(out, gensym("focus"), 1, &a); }   // (11b)
    void count(int lane, int n) override {   // -> [route hdr] -> the header's status
        static const char* N[6] = {"tcount", "mcount", "acount", "rvcount", "vwcount", "svcount"};
        t_atom a[2]; atom_setsym(a, gensym(N[lane < 0 || lane > 5 ? 0 : lane])); atom_setlong(a + 1, n);
        outlet_anything(out, gensym("hdr"), 2, a);
    }
};

struct t_shline {
    t_jbox box;
    void* out;
    OutSink* sink;
    shd::LineView* view;
    unsigned backBuilt;
    long solo;   // (15c, attribute) the redesign's SOUND page: one lane alone (LineView::setSolo), the box from its x 0
};

// 11b (user 12-11): the lanes' left column (modes, ORDER, the POS dials) is its own jsui with real Live controls
// (sshaper.lanes.js); this box shows the view from its x X0 on (its logic keeps its 392 px). 15c: solo from 0
static constexpr double X0_OLD = 42;
#define X0 (x->solo ? -shd::LineView::SOLO_OX : X0_OLD)   // 24a: solo, the lane's own field inside the box
#define Y0 (x->solo ? shd::LineView::SOLO_OY : 0.0)

static t_class* s_class = nullptr;
static t_symbol* s_back;

static void shl_paint(t_shline* x, t_object* pv) {
    t_jgraphics* g = (t_jgraphics*)patcherview_get_jgraphics(pv);
    if (x->view->backVersion != x->backBuilt) { jbox_invalidate_layer((t_object*)x, nullptr, s_back); x->backBuilt = x->view->backVersion; }
    if (t_jgraphics* lg = jbox_start_layer((t_object*)x, pv, s_back, x->solo ? shd::LineView::SOLO_BOX_W : x->view->RX - X0, x->solo ? shd::LineView::SOLO_BOX_H : x->view->H)) {   // (15c: solo, the foot under the well)
        jgraphics_translate(lg, -X0, Y0);
        MaxPainter p; p.g = lg; x->view->paintBack(p);
        jbox_end_layer((t_object*)x, pv, s_back);
    }
    jbox_paint_layer((t_object*)x, pv, s_back, 0, 0);
    jgraphics_translate(g, -X0, Y0);
    MaxPainter p; p.g = g; x->view->paintTop(p);
}

static void redraw(t_shline* x, bool yes) { if (yes) jbox_redraw(&x->box); }
static void shl_mousedown(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDown(pt.x + X0, pt.y - Y0)); }
static void shl_mousedrag(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseDrag(pt.x + X0, pt.y - Y0)); }
static void shl_mouseup(t_shline* x, t_object*, t_pt, long) { const bool r = x->view->mouseUp(); x->view->endGesture(); redraw(x, r); }   // (15d: a press, one Undo step)
static void shl_mousedoubleclick(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->doubleClick(pt.x + X0, pt.y - Y0)); }
// 08b: the leg under the mouse lights up, and the open list of times follows it (only the live layer is drawn again)
static void shl_mousemove(t_shline* x, t_object*, t_pt pt, long) { redraw(x, x->view->mouseMove(pt.x + X0, pt.y - Y0)); }
static void shl_mouseleave(t_shline* x, t_object*, t_pt, long) { redraw(x, x->view->mouseLeave()); }

// 12h: the six lanes' parameters by name
static const char* MODES[6] = {"mode", "mmode", "amode", "rvmode", "vwmode", "svmode"};
static const char* ORDERS[6] = {"order", "morder", "aorder", "rvorder", "vworder", "svorder"};
static const char* POSS[6] = {"tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"};
static const char* OFFS[6] = {"toff", "moff", "aoff", "rvoff", "vwoff", "svoff"};
static const char* LENS[6] = {"tlen", "mlen", "alen", "rvlen", "vwlen", "svlen"};
static int laneParam(const char* m, const char* const* names) { for (int i = 0; i < 6; i++) if (!std::strcmp(m, names[i])) return i; return -1; }

static void shl_anything(t_shline* x, t_symbol* s, long argc, t_atom* argv) {
    const char* m = s->s_name;
    auto L = [&](long i) { return i < argc ? (int)atom_getlong(argv + i) : 0; };
    if (!std::strcmp(m, "line") && argc >= 3) x->view->setLine(L(0), L(1), atom_getfloat(argv + 2));
    else if (laneParam(m, MODES) >= 0 && argc >= 1) x->view->setMode(laneParam(m, MODES), L(0));
    else if (laneParam(m, ORDERS) >= 0 && argc >= 1) x->view->setOrder(laneParam(m, ORDERS), L(0));
    else if (laneParam(m, OFFS) >= 0 && argc >= 1) x->view->setOffset(laneParam(m, OFFS), atom_getfloat(argv) / 100);
    else if (laneParam(m, LENS) >= 0 && argc >= 1) x->view->setLength(laneParam(m, LENS), L(0));
    else if (!std::strcmp(m, "goff") && argc >= 1) x->view->setOffsetAll(atom_getfloat(argv) / 100);
    else if (!std::strcmp(m, "pulling") && argc >= 1) x->view->setPulling(L(0));
    else if (!std::strcmp(m, "focus") && argc >= 1) x->view->setFocusG(L(0));   // (11b: from the lanes' column; 12h: 0 .. 5)
    else if (!std::strcmp(m, "page") && argc >= 1) x->view->setSet(L(0) == 1 ? 1 : 0);   // (12h: SHAPE shows lanes 3 .. 5)
    else if (!std::strcmp(m, "raction") && argc >= 1) { for (int k = std::max(1, std::min(64, argc >= 2 ? L(1) : 1)); k-- > 0;) x->view->randomAction(L(0)); }   // (12h; 15d: xN)
    else if (!std::strcmp(m, "fade") && argc >= 1) x->view->setFade(atom_getfloat(argv));
    else if (laneParam(m, POSS) >= 0 && argc >= 1) x->view->setPos(laneParam(m, POSS), atom_getfloat(argv));   // (11a)
    else if (!std::strcmp(m, "padpos")) {   // (25a: each lane's own place, what plays, round an end)
        double v[18]; const int n = (int)std::min(18L, argc);
        for (int i = 0; i < n; i++) v[i] = atom_getfloat(argv + i);
        if (!x->view->setPlaces(v, n)) return;
    } else if (!std::strcmp(m, "heads")) {
        std::vector<double> h;
        for (long i = 0; i < argc; i++) h.push_back(atom_getfloat(argv + i));
        if (!x->view->setHeads(h)) return;   // (25b: another lane's notes move: nothing here to draw again)
    } else if (!std::strcmp(m, "setroad") && argc >= 1) {   // lane, i t i t ... i
        std::vector<int> marks, legs;
        for (long i = 1; i < argc; i += 2) { marks.push_back(L(i)); if (i + 1 < argc) legs.push_back(L(i + 1)); }
        x->view->setRoad(L(0), marks, legs);
    } else if (!std::strcmp(m, "setseq") && argc >= 1) {    // lane, a b t ...
        std::vector<shd::Step> st;
        for (long i = 1; i + 2 < argc; i += 3) st.push_back({L(i), L(i + 1), L(i + 2)});
        x->view->setSeq(L(0), st);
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
    x->solo = 0;
    attr_dictionary_process(x, d);
    if (x->solo) x->view->setSolo(shd::LineView::SOLO_W, shd::LineView::SOLO_H);
    jbox_ready(&x->box);
    return x;
}

static void shl_free(t_shline* x) { jbox_free(&x->box); delete x->view; delete x->sink; }

static void shl_assist(t_shline*, void*, long m, long, char* s) {
    std::snprintf(s, 256, "%s", m == ASSIST_INLET ? "line <lane n cursor>, mode, mmode, amode, order, morder, aorder, fade, pulling, heads, setroad, setseq" : "cursor / road / seq (to sshaper~), p, hdr");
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
    class_addmethod(c, (method)shl_mousemove, "mousemove", A_CANT, 0);
    class_addmethod(c, (method)shl_mouseleave, "mouseleave", A_CANT, 0);
    class_addmethod(c, (method)shl_anything, "anything", A_GIMME, 0);
    class_addmethod(c, (method)shl_assist, "assist", A_CANT, 0);
    CLASS_ATTR_LONG(c, "solo", 0, t_shline, solo);
    CLASS_ATTR_DEFAULT(c, "patching_rect", 0, "0. 0. 350. 142.");
    class_register(CLASS_BOX, c);
    s_class = c;
    s_back = gensym("sshaper_line_back");
    post("sshaper.line: %s ready", sh::VERSION);
}
