// Sshaper: offline display tests. The circles and the line draw through a recording Painter that writes SVG, so the
// drawings can be compared with the mockup (tools/ui/render_displays.py turns them into one PNG of the device), and
// the mouse is checked against what the views send.
//   g++ -std=c++17 -O2 -Wall -Wextra -o display_test devices/sshaper/tools/tests/display_test.cpp && ./display_test <dir>
#include "../../source/display/circle.h"
#include "../../source/display/line.h"
#include "../../source/display/eq.h"
#include "../../source/display/show.h"
#include "../../source/engine/synth.h"

#include <cstdio>
#include <sstream>

using namespace shd;
static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { fails++; std::printf("FAIL %s:%d: ", __FILE__, __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

// records the drawing as SVG (an approximation of jgraphics: text widths ~0.6 em)
struct SvgPainter : Painter {
    std::ostringstream o, path;
    std::string colour = "#000"; double alpha = 1, lw = 1, fontSize = 7, dashOn = 0, dashOff = 0;
    std::string face = "Inter";
    bool bold = false, mono = false;
    double cx = 0, cy = 0;
    void rgba(double r, double g, double b, double a) override {
        char buf[16]; std::snprintf(buf, sizeof buf, "#%02x%02x%02x", (int)std::lround(r * 255), (int)std::lround(g * 255), (int)std::lround(b * 255));
        colour = buf; alpha = a;
    }
    void rect(double x, double y, double w, double h) override { path << "M" << x << "," << y << " h" << w << " v" << h << " h" << -w << "Z "; }
    void rrect(double x, double y, double w, double h, double, double) override { rect(x, y, w, h); }
    void fill() override { o << "<path d=\"" << path.str() << "\" fill=\"" << colour << "\" fill-opacity=\"" << alpha << "\"/>\n"; path.str(""); }
    void stroke() override {
        o << "<path d=\"" << path.str() << "\" fill=\"none\" stroke=\"" << colour << "\" stroke-opacity=\"" << alpha << "\" stroke-width=\"" << lw << "\"";
        if (dashOn > 0) o << " stroke-dasharray=\"" << dashOn << " " << dashOff << "\"";
        o << "/>\n"; path.str("");
    }
    void moveTo(double x, double y) override { path << "M" << x << "," << y << " "; cx = x; cy = y; }
    void lineTo(double x, double y) override { path << "L" << x << "," << y << " "; }
    void curveTo(double a, double b, double c, double d, double e, double f) override { path << "C" << a << "," << b << " " << c << "," << d << " " << e << "," << f << " "; }
    void arc(double xc, double yc, double r, double a0, double a1) override {
        const int n = 48;
        for (int i = 0; i <= n; i++) {
            const double a = a0 + (a1 - a0) * i / n;
            path << (i == 0 ? "M" : "L") << xc + r * std::cos(a) << "," << yc + r * std::sin(a) << " ";
        }
    }
    void newPath() override { path.str(""); }
    void closePath() override { path << "Z "; }
    void lineWidth(double w) override { lw = w; }
    void dash(double on, double off) override { dashOn = on; dashOff = off; }
    void font(const char* f, double size) override { fontSize = size; mono = std::string(f) == "Menlo"; bold = std::string(f).find("Bold") != std::string::npos; }
    double measure(const char* s) override { int n = 0; for (const char* p = s; *p; p++) if ((*p & 0xC0) != 0x80) n++; return n * fontSize * (mono ? 0.6 : 0.62); }
    void show(const char* s) override {
        std::string t;
        for (const char* p = s; *p; p++) { if (*p == '<') t += "&lt;"; else if (*p == '&') t += "&amp;"; else t += *p; }
        o << "<text x=\"" << cx << "\" y=\"" << cy << "\" font-family=\"" << (mono ? "DejaVu Sans Mono" : "Inter") << "\" font-weight=\"" << (bold ? 700 : 500)
          << "\" font-size=\"" << fontSize << "\" fill=\"" << colour << "\" fill-opacity=\"" << alpha << "\">" << t << "</text>\n";
    }
};

struct CS : CircleSink {
    int arc = -1, releases = 0, redeals = 0; double along = -1, strength = -1;
    void redeal() override { redeals++; }
    void pull(int a, double al, double s) override { arc = a; along = al; strength = s; }
    void release() override { releases++; }
    std::string lastParam; double lastValue = 0;
    void param(const char* n, double v) override { lastParam = n; lastValue = v; }
    int sweeps = 0, sArc = -1; double f0 = -1, f1 = -1, sStr = -1;
    double sAlong = -1;
    void sweep(int a, double x0, double x1, double st, double al) override { sweeps++; sArc = a; f0 = x0; f1 = x1; sStr = st; sAlong = al; }
    int ssweeps = 0, ssWheel = -1, ssArc = -1; double ssStr = -1;   // (12h)
    void ssweep(int w, int a, double, double, double st, double) override { ssweeps++; ssWheel = w; ssArc = a; ssStr = st; }
};
struct LS : LineSink {
    double cur[6] = {-1, -1, -1, -1, -1, -1}; std::vector<int> marks[6], legs[6]; std::vector<Step> steps[6];   // (12h: six lanes)
    int m[6] = {-1, -1, -1, -1, -1, -1}, ord[6] = {-1, -1, -1, -1, -1, -1}, counts[6] = {-1, -1, -1, -1, -1, -1}; double fadeV = -1;
    void order(int l, int o) override { ord[l] = o; }
    void cursor(int l, double p) override { cur[l] = p; }
    void road(int l, const std::vector<int>& mk, const std::vector<int>& lg) override { marks[l] = mk; legs[l] = lg; }
    void seq(int l, const std::vector<Step>& s) override { steps[l] = s; }
    void mode(int l, int x) override { m[l] = x; }
    void fade(double v) override { fadeV = v; }
    double posV[6] = {-1, -1, -1, -1, -1, -1};
    void pos(int l, double v) override { posV[l] = v; }
    void count(int l, int n) override { counts[l] = n; }
    int clears = 0, clearLane = -1; std::vector<Step> clearedSteps; std::vector<int> clearedMarks;
    void cleared(int l) override { clears++; clearLane = l; clearedSteps = steps[l]; clearedMarks = marks[l]; }
};
struct ES : EqSink {
    std::string last; double val = 0; int n = 0;
    void param(const char* name, double v) override { last = name; val = v; n++; }
};

static void save(const std::string& path, const std::string& body, double w, double h) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%g\" height=\"%g\" viewBox=\"0 0 %g %g\">\n%s</svg>\n", w, h, w, h, body.c_str());
    std::fclose(f);
}

static const shd::LineView LV0(nullptr);   // (15c: the default geometry, now per view)
int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : ".";
    // ---- the circle: angles and distances to arcs, along and strength
    CS cs;
    CircleView c(&cs, 0);
    c.sweepMode = false;   // (11a: the old WHEEL is off in the UI; its code is kept, tested here)
    c.m[0] = 22; c.m[1] = 30; c.m[2] = 9; c.info = "23 blocks";
    const double R = CircleView::R, CX = CircleView::CX, CY = CircleView::CY;
    c.mouseDown(CX, CY - R);   // straight up: add, the middle, full strength
    CHECK(cs.arc == 0 && std::fabs(cs.along - 0.5) < 1e-6 && std::fabs(cs.strength - 1) < 1e-6, "up: add, middle, full (%d %.2f %.2f)", cs.arc, cs.along, cs.strength);
    c.mouseDrag(CX + R * 0.5 * std::cos(-90.0 / 180 * kPi - 54.0 / 180 * kPi), CY + R * 0.5 * std::sin(-90.0 / 180 * kPi - 54.0 / 180 * kPi));
    const double half = (0.5 * R - CircleView::SAFE) / (R - CircleView::SAFE);   // strength counts from the safe ring
    CHECK(cs.arc == 0 && cs.along < 1e-6 && std::fabs(cs.strength - half) < 1e-6, "add's left end at half the radius (%.3f %.3f)", cs.along, cs.strength);
    c.mouseDrag(CX + CircleView::SAFE * 0.8, CY);
    CHECK(c.safe && cs.strength == 0 && c.header() == "safe", "inside the safe ring: strength 0, header \"safe\" (%.3f %s)", cs.strength, c.header().c_str());
    c.mouseDrag(CX + CircleView::SAFE * 1.2, CY);
    CHECK(!c.safe && cs.strength > 0 && cs.strength < 0.05, "just outside it: a little strength (%.3f)", cs.strength);
    c.mouseDrag(CX + R * std::cos(30.0 / 180 * kPi), CY + R * std::sin(30.0 / 180 * kPi));
    CHECK(cs.arc == 1, "lower right: blend (%d)", cs.arc);
    c.mouseDrag(CX + R * std::cos(150.0 / 180 * kPi), CY + R * std::sin(150.0 / 180 * kPi));
    CHECK(cs.arc == 2, "lower left: prune (%d)", cs.arc);
    c.mouseUp();
    CHECK(cs.releases == 1 && !c.held, "release");
    CHECK(!c.mouseDown(2, 2), "outside the well: nothing");
    c.mouseDown(CircleView::RDX, CircleView::RDY); c.mouseUp();
    CHECK(cs.redeals == 0 && !c.flash, "11b: the round arrow is gone: its corner deals nothing (%d)", cs.redeals);
    CHECK(!CircleView::REDEAL_ARROW, "11b: the arrow is not drawn");
    {   // 05a: the header's K is the brain's (its K map), not a share of the count
        int k[101]; for (int i = 0; i <= 100; i++) k[i] = i < 50 ? 1 : 7;   // (06b: on the movement -; sound - says where)
        CS ms; CircleView c(&ms, 1);
        c.m[2] = 40; c.setKmap(2, k, 101);
        c.held = true; c.arc = 2; c.along = 0.6; c.safe = false; c.strength = 0.5;
        CHECK(c.header().find("calm 7") == 0, "the K map sets the header (%s)", c.header().c_str());
        c.kind = 0; c.arc = 0; c.along = 0.1;   // 06a: the sound + arc says where its tones aim
        const std::string lo = c.header(); c.along = 0.5; const std::string mid = c.header(); c.along = 0.9;
        CHECK(lo.find("add low") == 0 && mid.find("add mids") == 0 && c.header().find("add high") == 0, "add low / mids / high (%s)", c.header().c_str());
        c.held = false;
    }
    {   // 06b: the sound wheel draws its SPREAD knob once it has a value, clear of the arcs, and a drag on it sends its
        // parameter; the arcs' end words and the knob's text stay inside the well, off the ring. 08a: the movement
        // wheel has no knob (SYNC is a TONE slider); the pull reads out in a tag by the puck, inside the well
        SvgPainter a; c.paint(a);
        CHECK(a.o.str().find("oct") == std::string::npos, "no SPREAD value before one arrives");
        c.knobV = 1; SvgPainter b; c.paint(b);
        CHECK(b.o.str().find("1.0 oct") != std::string::npos, "the SPREAD value is drawn");
        const double R = CircleView::R, cx = CircleView::CX, cy = CircleView::CY;
        CHECK(std::hypot(CircleView::KX - cx, CircleView::KY - cy) - CircleView::KR > R + 6, "the knob sits clear of the arcs");
        // the knob's two text lines (right-aligned at WX + S - 3, up to ~32 px wide, 7 px tall): every corner off the ring
        const double tr = CircleView::WX + CircleView::S - 3, tb = CircleView::WY + CircleView::SH - 2.5;
        for (double x : {tr - 28, tr}) for (double y : {tb - 12, tb})
            CHECK(std::hypot(x - cx, y - cy) > R + 4, "the knob's text clears the ring (%.0f, %.0f: %.1f)", x, y, std::hypot(x - cx, y - cy));
        for (int k = 0; k < 2; k++) for (int ar = 0; ar < 3; ar++) for (int e = 0; e < 2; e++) {
            CS s0; CircleView w(&s0, k);
            double x, y; w.endWordAt(ar, e, x, y);
            CHECK(std::hypot(x - cx, y - cy) < R - 6, "wheel %d arc %d's end word sits inside the ring", k, ar);
        }
        CS ks; CircleView k(&ks, 0); k.knobV = 1; k.sweepMode = false;
        CHECK(k.mouseDown(CircleView::KX, CircleView::KY) && !k.held, "a click on the knob grabs it, no pull");
        k.mouseDrag(CircleView::KX, CircleView::KY - 40); k.mouseUp();
        CHECK(std::fabs(k.knobV - 2) < 1e-9 && ks.lastParam == "spread" && std::fabs(ks.lastValue - 2) < 1e-9, "40 px up doubles SPREAD (%.2f)", k.knobV);
        CS m2; CircleView mv(&m2, 1); mv.knobV = 40; SvgPainter d; mv.paint(d);
        CHECK(d.o.str().find("40 %") == std::string::npos, "08a: the movement wheel draws no knob");
        c.held = true; c.safe = false; c.arc = 2; c.strength = 1;
        CHECK(std::fabs(c.sliceAlpha() - CircleView::SLICE_HI) < 1e-9, "the held slice lights up with the strength");
        c.strength = 0; CHECK(std::fabs(c.sliceAlpha() - CircleView::SLICE_LO) < 1e-9, "faintly at no strength");
        c.along = 0.9; CHECK(c.header().find("prune high") == 0, "prune reads where it aims (%s)", c.header().c_str());
        c.arc = 1; c.along = 0.1; CHECK(c.header().find("blend low") == 0, "08b: blend reads where it aims (%s)", c.header().c_str());
        c.arc = 2;
        mv.held = true; mv.safe = false; mv.arc = 1; mv.along = 0.1; mv.strength = 0.5;
        CHECK(mv.header().find("amp ") == 0, "the AMP arc reads out (%s)", mv.header().c_str());
        for (int ar = 0; ar < 3; ar++) for (double al : {0.0, 0.5, 1.0}) for (double st : {0.05, 0.5, 1.0}) {
            mv.arc = ar; mv.along = al; mv.strength = st;
            double x, y, w, h; mv.tagBox(x, y, w, h);
            CHECK(x >= CircleView::WX && x + w <= CircleView::WX + CircleView::S && y >= CircleView::WY && y + h <= CircleView::WY + CircleView::SH,
                  "the tag stays in the well (arc %d, %.1f, %.2f)", ar, al, st);
        }
        SvgPainter t; mv.paint(t);
        CHECK(t.o.str().find(mv.readout()) != std::string::npos, "the tag shows the read-out (%s)", mv.readout().c_str());
        c.held = false; c.knobV = -1;
    }

    // ---- 08b: the SWEEP gesture (11a: SOUND is SWEEP only; the switch is gone)
    {
        CS ss; CircleView v(&ss, 0); v.knobV = 1;
        v.mouseDown(CircleView::SWX + CircleView::SWW * 0.25, CircleView::SWY + 5);
        CHECK(ss.lastParam.empty() && v.sweepMode && !v.sweeping, "11a: SOUND starts in SWEEP; the switch's place is no switch");
        v.setSweepMode(false);
        CHECK(v.sweepMode, "11a: an old set's WHEEL setting leaves it in SWEEP");
        const double cx = CircleView::CX, cy = CircleView::CY, R = CircleView::R;
        CHECK(!v.mouseDown(cx, cy) && ss.sweeps == 0, "SWEEP: a press in the middle is no slice");
        const double px = cx, py = cy - 0.55 * R;   // on ADD
        CHECK(v.mouseDown(px, py) && v.sweeping && ss.sweeps == 1 && ss.sArc == 0 && ss.sStr == 0, "a press on ADD opens its circle at once (the deal), nothing heard yet");
        CHECK(std::fabs(ss.sAlong - v.along) < 1e-9 && ss.sAlong > 0.3 && ss.sAlong < 0.7, "11b: the press sends its place along the arc (%.2f)", ss.sAlong);
        v.mouseDrag(px - 2, py + 1);
        CHECK(ss.sStr == 0, "still in the middle: nothing");
        // 08c: the aim ring. Inside it the start follows the mouse (a quiet thin slice); crossing it locks the start
        const double rs = CircleView::RS, k = 0.7071;
        v.mouseDrag(px - 15 * k, py + 15 * k);   // inside the ring, toward the lower left (low)
        CHECK(v.aiming() && std::fabs(ss.sStr - CircleView::AIM_STR) < 1e-9 && ss.f0 < 0.05 && ss.f1 < 0.15,
              "inside the aim ring: aiming low, a quiet thin slice (%.2f .. %.2f, %.2f)", ss.f0, ss.f1, ss.sStr);
        v.mouseDrag(px + 15 * k, py + 15 * k);   // still inside, toward the lower right: the aim follows (high)
        CHECK(v.aiming() && ss.f0 > 0.85, "the aim follows the mouse round (%.2f .. %.2f)", ss.f0, ss.f1);
        v.mouseDrag(px - 15 * k, py + 15 * k);   // back to low
        v.mouseDrag(px - 0.6 * rs, py + 0.6 * rs);   // out past the ring: the start locks, the strength grows outward
        const double lo0 = ss.f0, hi0 = ss.f1, s0 = ss.sStr;
        CHECK(!v.aiming() && s0 > 0.4 && lo0 < 0.05 && hi0 < 0.15, "past the ring: locked low, stronger outward (%.2f .. %.2f, %.2f)", lo0, hi0, s0);
        v.mouseDrag(px - 0.9 * rs, py + 0.9 * rs);
        CHECK(ss.sStr > s0, "further out: stronger (%.2f > %.2f)", ss.sStr, s0);
        v.mouseDrag(px - 0.85 * rs, py); v.mouseDrag(px - 0.6 * rs, py - 0.6 * rs); v.mouseDrag(px, py - 0.85 * rs);
        CHECK(ss.f0 < 0.05 && ss.f1 > 0.45 && ss.f1 < 0.6, "swing round to the top: low .. mids (%.2f .. %.2f)", ss.f0, ss.f1);
        { SvgPainter pp; v.paint(pp); save(dir + "/display_sweep.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H);
          CHECK(pp.o.str().find("SPREAD") == std::string::npos && pp.o.str().find(v.readout()) == std::string::npos && pp.o.str().find("75 %") != std::string::npos,
                "SWEEP: no SPREAD; 09a: no tag on the wheel, the header reads how far (%s)", v.readout().c_str()); }
        v.mouseDrag(px + 15 * k, py + 15 * k);   // back inside: aim again (high now)
        CHECK(v.aiming() && ss.f0 > 0.85 && std::fabs(ss.sStr - CircleView::AIM_STR) < 1e-9, "back inside: re-aims (%.2f .. %.2f)", ss.f0, ss.f1);
        CHECK(ss.redeals == 1 && v.flash && v.sweeping && v.held, "11b: back inside while held: dealt again once, it flashes, the press goes on (%d)", ss.redeals);
        v.mouseDrag(px + 12 * k, py + 12 * k); v.mouseDrag(px + 5, py);
        CHECK(ss.redeals == 1, "11b: moving about inside deals nothing more (%d)", ss.redeals);
        CHECK(v.flashOff() && !v.flash, "11b: the clock clears the flash");
        { SvgPainter pp; v.paint(pp); save(dir + "/display_sweep_aim.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H); }
        v.mouseDrag(px + 0.8 * rs, py + 0.8 * rs);
        CHECK(!v.aiming() && ss.f0 > 0.85 && ss.sStr > 0.4, "out again: locked high (%.2f .. %.2f, %.2f)", ss.f0, ss.f1, ss.sStr);
        v.mouseUp();
        CHECK(ss.releases == 1 && !v.sweeping && !v.held && ss.redeals == 1, "let go: released, the wheel is back (no deal)");
        v.mouseDown(px, py); v.mouseDrag(px + 10, py); v.mouseUp();
        CHECK(ss.sStr == 0 && ss.releases == 2 && ss.redeals == 1, "let go inside the aim ring: strength 0 (nothing kept, no deal: never out)");
        v.mouseDown(px, py); v.mouseDrag(px + 0.8 * rs, py); v.mouseDrag(px + 5, py); v.mouseDrag(px + 0.8 * rs, py); v.mouseDrag(px, py + 3);
        CHECK(ss.redeals == 3, "11b: out and back in twice: two deals (%d)", ss.redeals);
        v.mouseUp();
        CHECK(ss.sStr == 0 && ss.releases == 3, "11b: let go in the middle after a deal: nothing kept");
    }
    // ---- 09a: MOVEMENT's sweep: the press sets the speed, the wheel turns into the sweep view, the dot in the middle;
    // the band widens equally on both sides of the aim; the tones fade with their level; the header hints at rest
    {
        CS ms; CircleView v(&ms, 1);
        struct GS : CS {
            int ms = 0, gs = 0, arc = -1; double f0 = -1, f1 = -1, sp = -1, st = -1; Gesture g;
            void msweep(int a, double x0, double x1, double s, double t) override { ms++; arc = a; f0 = x0; f1 = x1; sp = s; st = t; }
            void gesture(const Gesture& x) override { gs++; g = x; }
        } gs;
        CircleView w(&gs, 1);
        const double cx = CircleView::CX, cy = CircleView::CY, R = CircleView::R;
        auto at = [&](double deg, double r, double& x, double& y) { x = cx + r * std::cos(deg * kPi / 180); y = cy + r * std::sin(deg * kPi / 180); };
        double hx, hy; at(CircleView::midOf(1) + 54 * 0.5, 0.8 * R, hx, hy);   // AMP, past the middle of the arc
        CHECK(w.mouseMove(hx, hy) && w.hovArc == 1 && w.hint().find("amp") != std::string::npos, "hover over AMP: the header hints (%s)", w.hint().c_str());
        { SvgPainter pp; w.paint(pp); save(dir + "/display_move_hover.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H);
          CHECK(pp.o.str().find("1/16") != std::string::npos && pp.o.str().find(w.hint()) != std::string::npos, "hover: AMP's marks are named, the hint in the header"); }
        CHECK(w.mouseLeave() && w.hint().empty(), "the mouse gone: no hint");
        // 12g (mockup blend_hover_v2): SOUND's BLEND gets the same guide: unnamed ticks, the ghost tick, simple .. rich at
        // its ends (where ADD and PRUNE say low .. high), the header names the complexity a press there would roll
        {
            CS bs; CircleView sv(&bs, 0);
            const char* want[3] = {"simple", "medium", "rich"};
            for (int k = 0; k < 3; k++) {
                double bx, by; at(CircleView::midOf(1) - 54 + 108 * (0.15 + 0.35 * k), 0.8 * R, bx, by);
                CHECK(sv.mouseMove(bx, by) && sv.hovArc == 1 && sv.hint() == std::string("\xE2\x86\x92 blend ") + want[k], "hover over BLEND: the header reads its complexity (%s)", sv.hint().c_str());
            }
            SvgPainter pp; sv.paint(pp); save(dir + "/display_blend_hover.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H);
            const std::string o = pp.o.str();
            CHECK(o.find(">simple<") != std::string::npos && o.find(">rich<") != std::string::npos && o.find(">medium<") == std::string::npos,
                  "BLEND's ends read simple .. rich, the ticks unnamed");
        }
        double px, py; at(CircleView::midOf(1) - 54, 0.7 * R, px, py);   // AMP's start: slow
        CHECK(w.mouseDown(px, py) && w.sweeping && gs.ms == 1 && gs.arc == 1 && gs.st == 0 && std::fabs(gs.sp - AMP_SLOW) < 1e-6,
              "a press at AMP's start: the sweep opens at the slowest rate (%.3f bars)", gs.sp);
        w.mouseUp();
        at(CircleView::midOf(1) + 54 * 0.5, 0.7 * R, px, py);
        w.mouseDown(px, py);
        CHECK(std::fabs(gs.sp - speedAt(1, 0.75)) < 1e-9 && gs.g.on && !gs.g.aimed, "three quarters along: a faster rate, free (%.4f bars, %s)", gs.sp, speedWord(1, gs.sp).c_str());
        // the tones: a low sine, a high-mid sine (where it aims), a high noise band
        const double tn[] = {0.1, -6, 0, 0, 8, 0.65, -12, 0, 0, 2, 0.9, -18, 2, 0.6, 0};
        w.setTones(tn, 15);
        CHECK(w.tones.size() == 3 && w.tones[2].noise() && w.tones[1].wob() && w.tones[0].fund(), "the press's tones arrive");
        const double k = 0.7071;
        w.mouseDrag(px + 15 * k, py - 15 * k);   // aim: up and right in the middle ring (mids .. high)
        w.mouseDrag(px + 0, py - 0.8 * R);       // out at the top: locked there (mids), strong
        const double c0 = (gs.f0 + gs.f1) / 2;
        CHECK(gs.st > 0.5 && gs.f1 - gs.f0 < 0.1, "out: locked, stronger outward (%.2f .. %.2f, %.2f)", gs.f0, gs.f1, gs.st);
        w.mouseDrag(px + 0.8 * R * std::cos(-60 * kPi / 180), py + 0.8 * R * std::sin(-60 * kPi / 180));   // swing 30 degrees one way
        const double lo1 = gs.f0, hi1 = gs.f1;
        CHECK(std::fabs((lo1 + hi1) / 2 - c0) < 0.02 && hi1 - lo1 > 0.15, "swing one way: the band widens on both sides of the aim (%.2f .. %.2f)", lo1, hi1);
        w.mouseDrag(px + 0.8 * R * std::cos(-90 * kPi / 180), py + 0.8 * R * std::sin(-90 * kPi / 180));
        w.mouseDrag(px + 0.8 * R * std::cos(-120 * kPi / 180), py + 0.8 * R * std::sin(-120 * kPi / 180));   // the other way
        CHECK(std::fabs(gs.f0 - lo1) < 0.02 && std::fabs(gs.f1 - hi1) < 0.02, "the other way: the same band (%.2f .. %.2f)", gs.f0, gs.f1);
        CHECK(gs.g.out && gs.g.picks(w.tones[1]) && !gs.g.picks(w.tones[0]), "the show-case gets the gesture: the mid tone picked, the low one not (%.2f .. %.2f, out %d)", gs.g.lo, gs.g.hi, (int)gs.g.out);
        { SvgPainter pp; w.paint(pp); save(dir + "/display_move_sweep.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H);
          CHECK(pp.o.str().find("24 dB") != std::string::npos, "the sweep view: the arc's word, its depth in dB"); }
        w.mouseUp();
        CHECK(!w.sweeping && !gs.g.on && gs.g.out, "let go: the show-case is told it is over");
        // SOUND PRUNE: a tone's dot fades with the pull (no jump at the end)
        Gesture g; g.kind = 0; g.arc = 2; g.aimed = g.out = true; g.lo = 0.3; g.hi = 0.6;
        ToneDot t; t.f = 0.45f;
        g.str = 0.5; const double h = g.share(t); g.str = 0.99; const double n = g.share(t); g.str = 1; const double z = g.share(t);
        CHECK(std::fabs(h - 0.5) < 1e-9 && n < 0.02 && z == 0, "PRUNE: the dot fades with the pull (%.2f, %.2f, %.2f)", h, n, z);
        CHECK(std::fabs(speedAt(0, 0) - 0.4) < 1e-9 && std::fabs(speedAt(0, 1) - 0.05) < 1e-9 && std::fabs(speedAt(1, 1) - 1.0 / 32) < 1e-9, "the speed ranges");
        CHECK(speedWord(1, 0.125) == "1/8" && speedWord(1, 0.1) == "~1/8", "AMP's words (%s, %s)", speedWord(1, 0.125).c_str(), speedWord(1, 0.1).c_str());
    }
    // ---- the lines (08a): three lanes, one in focus, the others strips; each its own cursor, mode, order, road, steps
    LS ls;
    LineView l(&ls);
    l.setLine(0, 12, 11); l.setLine(1, 7, 6); l.setLine(2, 5, 4);
    CHECK(l.focus == 0 && l.top(1) == LV0.FOCUS_H + LineView::GAP && l.LY(0) == LV0.LYF, "the timbre lane in focus, the others strips under it");
    l.mouseDown(l.xOf(0, 4.5), l.LY(0));
    CHECK(std::fabs(ls.cur[0] - 4.5) < 1e-6 && ls.cur[1] < 0, "drag on the timbre lane: its cursor follows (%.2f)", ls.cur[0]);
    l.mouseUp();
    l.mouseDown(200, l.top(1) + 5); l.mouseUp();
    CHECK(l.focus == 1 && ls.cur[1] < 0, "a click on a strip brings it into focus, nothing else");
    CHECK(l.top(0) == 0 && l.top(1) == LineView::STRIP_H + LineView::GAP && l.top(2) == l.top(1) + LV0.FOCUS_H + LineView::GAP &&
          l.top(2) + LineView::STRIP_H <= LV0.PANEL_H, "08b: MOVEMENT opens in the middle, TIMBRE stays on top, AMP at the bottom (%.0f %.0f %.0f)", l.top(0), l.top(1), l.top(2));
    l.mouseDown(l.xOf(1, 2), l.LY(1));
    CHECK(std::fabs(ls.cur[1] - 2) < 1e-6, "drag on the movement lane: its own cursor (%.2f)", ls.cur[1]);
    l.mouseUp();
    l.mouseDown(LV0.COL_X + 5, l.tabY(1) + 5);
    CHECK(ls.m[1] == 1 && ls.m[0] < 0, "the movement lane's Road tab asks for its mode 1 (%d)", ls.m[1]);
    l.mouseDown(LV0.ordX(2) + 3, l.ordY() + 5);
    CHECK(ls.ord[1] == 2 && ls.ord[0] < 0, "its ORDER: shuffle, its own (%d)", ls.ord[1]);
    l.setOrder(1, 2);
    l.mouseDown(200, l.top(2) + 5); l.mouseUp();
    CHECK(l.focus == 2 && l.top(2) == 2 * (LineView::STRIP_H + LineView::GAP) && l.top(2) + LV0.FOCUS_H <= LV0.PANEL_H, "the AMP lane in focus, at the bottom");
    l.mouseDown(LV0.ordX(1) + 3, l.ordY() + 5);
    CHECK(ls.ord[2] == 1 && ls.ord[1] == 2, "the AMP lane's ORDER, apart from the movement's");
    l.mouseDown(200, l.top(0) + 5); l.mouseUp();
    l.mouseDown(LV0.COL_X + 5, l.tabY(2) + 5);
    CHECK(l.focus == 0 && ls.m[0] == 2, "the timbre lane's Seq tab (%d)", ls.m[0]);
    l.setMode(0, 1);
    const double LY0 = l.LY(0);
    for (int i : {1, 4, 8, 10}) { l.mouseDown(l.xOf(0, i), LY0); l.mouseUp(); }
    CHECK(ls.marks[0].size() == 4 && ls.legs[0].size() == 3 && ls.legs[0][0] == LineView::ROAD_DEFAULT && ls.counts[0] == 4, "road: 4 markers, 3 legs");
    {   // 08b (user 12-08): click a tag, the list opens (1/32 .. 4 bars, shortest first); click a time; else it closes
        double px = 0, py = 0; l.tagPos(0, 1, px, py);
        l.mouseDown(px, py); l.mouseUp();
        double lx = 0, ly = 0;
        CHECK(l.popOpen() && ls.legs[0][1] == LineView::ROAD_DEFAULT, "a click on a tag opens the list, nothing changes yet");
        double y32 = 0, y16 = 0, y2 = 0, y4 = 0;
        l.popItem(6, lx, y32); l.popItem(0, lx, y16); l.popItem(5, lx, y2); l.popItem(7, lx, y4);
        CHECK(y32 < y16 && y2 < y4 && y16 < y2, "the list: 1/32 first, 4 bars last (%.0f %.0f %.0f %.0f)", y32, y16, y2, y4);
        l.mouseDown(20, 120); l.mouseUp();
        CHECK(!l.popOpen() && ls.legs[0][1] == LineView::ROAD_DEFAULT, "a click elsewhere closes it, nothing changes");
        l.mouseDown(px, py); l.mouseUp();
        CHECK(l.popItem(5, lx, ly), "the list is open again");
        l.mouseMove(lx, ly);
        { SvgPainter pp; l.paint(pp); save(dir + "/display_popup.svg", "<g>" + pp.o.str() + "</g>", LV0.W, LV0.H); }
        l.mouseDown(lx, ly); l.mouseUp();
        CHECK(ls.legs[0][1] == 5 && !l.popOpen(), "click 2 bars: the leg is 2 bars, the list closes (%d)", ls.legs[0][1]);
        l.mouseDown(px, py); l.mouseUp(); l.popItem(7, lx, ly); l.mouseDown(lx, ly); l.mouseUp();
        CHECK(ls.legs[0][1] == 7 && std::string(TIME_T[7]) == "4 bars" && TIME_BEATS[7] == 16 && TIME_BEATS[6] == 0.125, "and 4 bars (%d)", ls.legs[0][1]);
        l.mouseDown(px, py); l.mouseUp(); l.popItem(5, lx, ly); l.mouseDown(lx, ly); l.mouseUp();
    }
    // the shift bar: drag it sideways, one commit per step, never off the line
    {
        double xa, xb, by; CHECK(l.bar(xa, xb, by), "a road has a shift bar");
        const double st = l.step(0), mx = (xa + xb) / 2;
        l.mouseDown(mx, by + 2); l.mouseDrag(mx + st, by + 2);
        CHECK(ls.marks[0] == std::vector<int>({2, 5, 9, 11}), "shift right: every marker one on");
        l.mouseDrag(mx + 4 * st, by + 2); l.mouseUp();
        CHECK(ls.marks[0] == std::vector<int>({2, 5, 9, 11}), "shift right at the end: nothing moves off the line");
        l.bar(xa, xb, by);
        l.mouseDown((xa + xb) / 2, by + 2); l.mouseDrag((xa + xb) / 2 - st, by + 2); l.mouseUp();
        CHECK(ls.marks[0] == std::vector<int>({1, 4, 8, 10}), "shift left");
    }
    // stretch: the right handle around the leftmost point, snapped; no further than the line's end; double-click: 1x
    {
        double xa, xb, by; l.bar(xa, xb, by);
        const double hx = xb + 2.5, hy = by + 2;
        l.mouseDown(hx, hy); l.mouseDrag(l.xOf(0, 11), hy); l.mouseUp();
        CHECK(l.lane[0].stretch == 4 && ls.marks[0] == std::vector<int>({1, 4, 8, 10}), "04f: no stretch past the line's end (1..10 on 12 commits stays 1x)");
        {   // 04f (user): the most is the line's own length: 0..3 on 40 commits stretches to 13x (0 -> 39)
            LS s9; LineView q(&s9); q.setLine(0, 40, 0); q.setMode(0, 1); q.setRoad(0, {0, 3}, {2});
            double qa, qb, qy; q.bar(qa, qb, qy);
            q.mouseDown(qb + 2.5, qy + 2); q.mouseDrag(LV0.X1 + 40, qy + 2); q.mouseUp();
            CHECK(q.lane[0].stretch == 52 && s9.marks[0] == std::vector<int>({0, 39}), "a short road on a long line stretches to the end (%d quarters)", q.lane[0].stretch);
            // 08a (user 12-07): the left handle stretches around the rightmost point
            LS s8; LineView r(&s8); r.setLine(0, 12, 0); r.setMode(0, 1); r.setRoad(0, {6, 10}, {2});
            r.bar(qa, qb, qy);
            r.mouseDown(qa - 2.5, qy + 2); r.mouseDrag(r.xOf(0, 2), qy + 2); r.mouseUp();
            CHECK(r.lane[0].fromRight && r.lane[0].stretch == 8 && s8.marks[0] == std::vector<int>({2, 10}), "the left handle: 2x around the right end (%d)", r.lane[0].stretch);
        }
        l.mouseDown(hx, hy); l.mouseDrag(l.xOf(0, 5.5), hy); l.mouseUp();
        CHECK(l.lane[0].stretch == 2 && ls.marks[0] == std::vector<int>({1, 3, 5, 6}), "and down to 1/2x (%d)", l.lane[0].stretch);
        l.bar(xa, xb, by);
        l.doubleClick(xb + 2.5, by + 2);
        CHECK(l.lane[0].stretch == 4 && ls.marks[0] == std::vector<int>({1, 4, 8, 10}), "double-click a handle: back to 1x, nothing lost");
        l.bar(xa, xb, by);
        l.mouseDown(xb + 2.5, by + 2); l.mouseDrag(l.xOf(0, 5.5), by + 2); l.mouseUp();   // 1/2x: 1, 3, 5, 6
        l.mouseDown(l.xOf(0, 9), LY0); l.mouseUp();
        CHECK(l.lane[0].stretch == 4 && ls.marks[0] == std::vector<int>({1, 3, 5, 6, 9}), "an edit keeps the stretched marks and goes back to 1x");
    }
    // 12b (user 12-12): FADE, POS and the strips' chevrons are drawn right of RX by sshaper.rcol.js (under Live sliders);
    // this view stops at RX: nothing it draws or takes reaches past it
    {
        CHECK(!LineView::FADE_HERE && l.rightWall(0) == LV0.RX, "12b: no FADE in the view; its things stay left of RX");
        l.setPulling(7);
        CHECK(l.ghostX(0) + 3.6 < LV0.RX && l.ghostX(1) + 3 < LV0.RX && l.ghostX(2) + 3 < LV0.RX, "the ghost points fit before RX (%.1f)", l.ghostX(0));
        l.setPulling(0);
        SvgPainter sp; l.paint(sp);
        CHECK(sp.o.str().find(">FADE<") == std::string::npos, "12b: no FADE drawn in the view");
    }
    // seq on the movement lane, with the timbre lane's road kept
    l.mouseDown(200, l.top(1) + 5); l.mouseUp();
    l.setMode(1, 2);
    const double LY1 = l.LY(1);
    l.mouseDown(l.xOf(1, 1), LY1); l.mouseUp();
    l.mouseDown(l.xOf(1, 2) + 6, LY1 + 12); l.mouseDrag(l.xOf(1, 4) - 6, LY1 - 20); l.mouseUp();
    CHECK(ls.steps[1].size() == 2 && ls.steps[1][1].a == 2 && ls.steps[1][1].b == 4 && ls.marks[0].size() == 5, "seq on the movement lane: a point and a short road; the road above stays");
    { double rt, rb; l.legRow(1, 1, rt, rb);
      l.mouseDown((l.xOf(1, 2) + l.xOf(1, 4)) / 2, rb - 2); l.mouseUp();
      CHECK(ls.steps[1].size() == 3, "11b: a click under a short road's bar is a new step, not the road (%d steps)", (int)ls.steps[1].size());
      l.setSeq(1, {ls.steps[1][0], ls.steps[1][1]}); l.legRow(1, 1, rt, rb);
      l.mouseDown(l.xOf(1, 4), rt + 6 + 2); l.mouseUp(); }
    CHECK(ls.steps[1].size() == 1, "a click on a short road's line takes it out (%d steps)", (int)ls.steps[1].size());
    l.mouseDown(l.xOf(1, 2), LY1); l.mouseDrag(l.xOf(1, 5), LY1); l.mouseUp();
    l.setLine(1, 4, 3);
    CHECK(ls.steps[1].size() == 1 && ls.steps[1][0].a == 1, "undo past a step trims it (%d steps)", (int)ls.steps[1].size());
    l.setLine(1, 7, 6);
    // 04e (user): the whole lane height picks up a step; a double-click anywhere in the lane clears (no stray step)
    {
        const size_t before = ls.steps[1].size();
        l.mouseDown(l.xOf(1, 5) + 5, l.fy() + LV0.FOCUS_H - 1); l.mouseUp();
        CHECK(ls.steps[1].size() == before + 1 && ls.steps[1].back().a == 5, "Seq: a click at the lane's bottom edge adds a step at the nearest commit");
        l.mouseDown(l.xOf(1, 3) + 5, l.fy() + 4); l.mouseUp();
        CHECK(ls.steps[1].size() == before + 2 && ls.steps[1].back().a == 3, "Seq: and at its top edge");
        const std::vector<Step> had = ls.steps[1];
        const double dx = l.xOf(1, 6), dy = l.fy() + 50;   // Max: down, up, down, double-click, up
        ls.clears = 0;
        l.mouseDown(dx, dy); l.mouseUp(); l.endGesture(); l.mouseDown(dx, dy); l.doubleClick(dx, dy); l.mouseUp(); l.endGesture();
        CHECK(ls.steps[1].empty(), "a double-click in the lane clears every step, the clicks' own too (%d left)", (int)ls.steps[1].size());
        // (15d: every press that edits is an Undo step: the first click's, then the clear's, both keeping what was there
        // before the first click; the wrapper keeps that once)
        bool kept = ls.clears == 2 && ls.clearLane == 1 && ls.clearedSteps.size() == had.size();
        for (size_t i = 0; kept && i < had.size(); i++) kept = ls.clearedSteps[i].a == had[i].a && ls.clearedSteps[i].b == had[i].b;
        CHECK(kept, "05a: the clear tells the wrapper first, with the steps from before the double-click (%d, %d of %d)", ls.clears, (int)ls.clearedSteps.size(), (int)had.size());
    }
    // 15d (user 12-15 20:28: "at least the last 5 actions undoable"): each press that edits a lane tells the wrapper
    // once, before its first change; a press that changes nothing, and a change from outside, tell it nothing
    {
        const int c0 = ls.clears;
        l.mouseDown(l.xOf(1, 2) + 5, l.fy() + 30); l.mouseUp(); l.endGesture();
        CHECK(ls.clears == c0 + 1 && ls.clearedSteps.empty(), "a new step: one Undo step, with the lane from before (%d)", ls.clears - c0);
        l.setSeq(1, {{1, -1, 2}, {2, 5, 4}});
        l.randomAction(1 << 1);
        CHECK(ls.clears == c0 + 1, "set from outside or by RANDOM ACTION: no Undo step of its own");
    }
    // a saved set put back
    {
        LS s4; LineView q(&s4); q.setLine(0, 12, 0); q.setLine(1, 7, 0); q.setLine(2, 5, 0);
        q.setRoad(0, {2, 7}, {3}); q.setSeq(1, {{1, -1, 2}, {2, 5, 4}}); q.setRoad(2, {0, 4}, {1});
        q.setMode(0, 1); q.setMode(1, 2); q.setMode(2, 1);
        CHECK(q.marksOut(0) == std::vector<int>({2, 7}) && q.stepsOut(1).size() == 2 && q.marksOut(2) == std::vector<int>({0, 4}), "setroad / setseq put the marks back");
    }
    // a road that goes back over itself: no tag on top of another
    {
        LS s2; LineView r(&s2);
        r.setLine(0, 12, 11); r.setMode(0, 1);
        r.setRoad(0, {1, 8, 4, 10}, {4, 3, 5});
        double x[3], y[3], w[3];
        for (int i = 0; i < 3; i++) { r.tagPos(0, i, x[i], y[i]); w[i] = LineView::tagW(TIME_T[r.lane[0].legs[i]]); }
        bool apart = true;
        for (int i = 0; i < 3; i++) for (int j = 0; j < i; j++)
            if (std::fabs(x[i] - x[j]) < (w[i] + w[j]) / 2 && std::fabs(y[i] - y[j]) < 10) apart = false;
        CHECK(apart, "backward legs: no tag on top of another (y %.1f %.1f %.1f)", y[0], y[1], y[2]);
        CHECK(y[0] > r.topF() - 6 && y[1] > r.topF() - 6 && y[2] > r.topF() - 6, "and the tags stay inside the lane");
    }
    // 08b (user 12-08): legs that overlap share the height equally; a lone leg has it all; hover lights one up, a click
    // in its bracket takes it out
    {
        LS s7; LineView r(&s7);
        r.setLine(0, 16, 0); r.setMode(0, 2);
        r.setSeq(0, {{0, 3, 3}, {2, 6, 4}, {10, 13, 5}});
        double t0, b0, t1, b1, t2, b2;
        r.legRow(0, 0, t0, b0); r.legRow(0, 1, t1, b1); r.legRow(0, 2, t2, b2);
        const double full = LineView::LEG_ROW, ly = r.LY(0) - 5;
        CHECK(std::fabs((b0 - t0) - full) < 1e-9 && std::fabs((b1 - t1) - full) < 1e-9 && std::fabs(t0 - b1) < 1e-9 && std::fabs(b0 - ly) < 1e-9,
              "11b: two overlapping legs: two rows of LEG_ROW from the line up (%.1f %.1f)", b0 - t0, b1 - t1);
        CHECK(std::fabs((b2 - t2) - full) < 1e-9 && std::fabs(b2 - ly) < 1e-9, "11b: a lone leg sits low: one row from the line (%.1f)", b2 - t2);
        { LS s8; LineView z(&s8); z.setLine(0, 16, 0); z.setMode(0, 2);
          z.setSeq(0, {{0, 9, 3}, {1, 9, 3}, {2, 9, 3}, {3, 9, 3}, {4, 9, 3}});
          double zt, zb; z.legRow(0, 4, zt, zb);
          CHECK(zt >= LineView::BAND_TOP + z.fy() - 1e-9 && zb - zt < LineView::LEG_ROW, "11b: rows that don't fit squeeze into the height (%.1f)", zb - zt); }
        const double mx = (r.xOf(0, 2) + r.xOf(0, 3)) / 2;   // where both legs run
        r.mouseMove(mx, t1 + 6 + 2);
        CHECK(r.hovered() == 1, "hover in the upper row: the upper leg lights up (%d)", r.hovered());
        { SvgPainter pp; r.paint(pp); save(dir + "/display_hover.svg", "<g>" + pp.o.str() + "</g>", LV0.W, LV0.H); }
        r.mouseMove(mx, t0 + 6 + 2);
        CHECK(r.hovered() == 0, "in the lower row: the lower one (%d)", r.hovered());
        r.mouseMove(mx, b1 - 1);
        CHECK(r.hovered() < 0, "11b: in a row under its bar: no leg (%d)", r.hovered());
        r.mouseDown(mx, t1 + 6 + 2); r.mouseUp();
        CHECK(s7.steps[0].size() == 2 && s7.steps[0][0].b == 3 && s7.steps[0][1].a == 10, "a click in the upper row takes out the upper leg only");
        r.legRow(0, 0, t0, b0);
        CHECK(std::fabs((b0 - t0) - full) < 1e-9 && std::fabs(b0 - ly) < 1e-9, "and the one left alone sits low");
        r.mouseLeave();
        CHECK(r.hovered() < 0, "the mouse gone: nothing lit");
        // a Road leg goes with its end marker; the first one with its start marker
        LS s6; LineView q(&s6); q.setLine(0, 12, 0); q.setMode(0, 1); q.setRoad(0, {1, 4, 8, 10}, {4, 3, 5});
        double qt, qb; q.legRow(0, 1, qt, qb);
        q.mouseDown((q.xOf(0, 4) + q.xOf(0, 8)) / 2 + 12, qt + 6); q.mouseUp();
        CHECK(s6.marks[0] == std::vector<int>({1, 4, 10}) && s6.legs[0] == std::vector<int>({4, 5}), "a middle leg: its end marker goes");
        q.legRow(0, 0, qt, qb);
        q.mouseDown((q.xOf(0, 1) + q.xOf(0, 4)) / 2 + 18, qt + 6); q.mouseUp();
        CHECK(s6.marks[0] == std::vector<int>({4, 10}) && s6.legs[0] == std::vector<int>({5}), "the first leg: its start marker goes");
        // two quick clicks taking out legs are not a clear
        q.setRoad(0, {1, 4, 8}, {4, 3});
        q.legRow(0, 1, qt, qb); const double cx = (q.xOf(0, 4) + q.xOf(0, 8)) / 2 + 12;
        q.mouseDown(cx, qt + 6); q.mouseUp(); q.mouseDown(cx, qt + 6); q.doubleClick(cx, qt + 6); q.mouseUp();
        CHECK(!s6.marks[0].empty(), "a double-click on legs does not clear the road (%d markers)", (int)s6.marks[0].size());
    }
    // 08a: while a wheel is pulled, a dashed ghost point waits at the end of the lane it will commit to
    {
        LS s3; LineView g(&s3); g.setLine(0, 6, 5); g.setLine(1, 3, 2); g.setLine(2, 2, 1);
        auto dashes = [&]() { SvgPainter p; g.paint(p); const std::string t = p.o.str(); int n = 0; for (size_t i = 0; (i = t.find("stroke-dasharray", i)) != std::string::npos; i++) n++; return n; };
        const int none = dashes();
        g.setPulling(1); const int one = dashes();
        g.setPulling(6); const int two = dashes();
        CHECK(one == none + 1 && two == none + 2, "a ghost per pulled lane (%d, %d, %d)", none, one, two);
        g.setPulling(1);
        CHECK(g.ghostX(0) <= LV0.RX - 6 && g.ghostX(0) == LV0.X1 && g.xOf(0, 5) < LV0.X1 - 20, "12h: the ghost at the line's end, the line making room for it");
    }

    // ---- 11b (user 12-11): the POSITION knobs are real Live dials beside the view; the view draws none and a press
    // where the 11a knob was is the lane's own (no POS parameter sent)
    {
        LS ps; LineView v(&ps);
        v.setLine(0, 12, 0); v.setLine(1, 7, 0);
        const double kx = LV0.POS_X, ky = v.fy() + LineView::POS_Y;
        v.mouseDown(kx, ky); v.mouseDrag(kx, ky - 30); v.mouseUp();
        CHECK(!LineView::POS_KNOB && ps.posV[0] < 0, "11b: no drawn knob to drag (%.1f)", ps.posV[0]);
        SvgPainter sp; v.setPos(1, 42); v.focus = 1; v.paint(sp);
        CHECK(sp.o.str().find(">POS<") == std::string::npos, "11b: no POS drawn in the view");
    }

    // ---- the EQ page
    {
        ES es; EqView e(&es);
        const double p[13] = {0.5, 3, 2, 4, 3.8, -5, 5, -4, 6.5, 7, 0.4, 2.5, 1.1};
        bool same = true;
        for (double o = -2; o <= 10; o += 0.37) {
            if (std::fabs(eqCurve(o, p) - sh::Engine::eqDb(o, p)) > 1e-4) same = false;
            if (std::fabs(filterCurve(o - 4, 0.3) - sh::Engine::filterDb((float)(o - 4), 0.3f)) > 1e-3) same = false;
            if (std::fabs(filterCurve(o - 4, 0.3, 24) - sh::Engine::filterDb((float)(o - 4), 0.3f, 24)) > 1e-3) same = false;
            if (std::fabs(hpCurve(o - 4) - sh::Engine::hpDb((float)(o - 4))) > 1e-3) same = false;            // (11a)
            if (std::fabs(hpCurve(o - 4, 24) - sh::Engine::hpDb((float)(o - 4), 24)) > 1e-3) same = false;
        }
        CHECK(EqView::HOFF == sh::HP_OFF && EqView::HOFF == EqView::O_LO, "11a: the high-pass is off at the axis' left end, as the engine");
        {   // 11a: the HP dot sits on the curve at the left end; dragged sideways it sends hpo (only)
            ES hs; EqView h(&hs);
            double hx, hy; h.handle(6, hx, hy);
            CHECK(std::fabs(hx - e.xOfO(EqView::HOFF)) < 1e-9, "11a: HP starts at the left end (off)");
            h.mouseDown(hx, hy); h.mouseDrag(hx + 60, hy - 30); h.mouseUp();
            CHECK(hs.last == "hpo" && h.v[EqView::HPO] > EqView::HOFF + 1 && std::fabs(h.curve(-1)) > 3, "11a: dragged right, HP cuts the low end (%s %.2f)", hs.last.c_str(), h.v[EqView::HPO]);
        }
        CHECK(same, "the drawn curve is the engine's");
        // the note's Hz: A2 = 110 Hz sits where 110 Hz is
        CHECK(std::fabs(e.xOfO(0) - e.xOfHz(110)) < 1e-9 && std::fabs(e.oOfX(e.xOfHz(880)) - 3) < 1e-9, "the axis is in Hz around the note");
        {   // 04e (user): pinned to the note: another note moves the Hz under the curve, never the handles
            e.set("eqfo", EqView::FOFF);
            double ax, ay, bx, by; e.handle(4, ax, ay);
            const double h1k = e.xOfHz(1000);
            e.setNote(57); e.handle(4, bx, by);
            CHECK(ax == bx && ay == by && e.xOfHz(1000) < h1k - 10 && std::fabs(e.xOfHz(220) - e.xOfO(0)) < 1e-9,
                  "a note an octave up: the handles stay, 1 kHz moves left by an octave (%.1f -> %.1f px)", h1k, e.xOfHz(1000));
            double fx, fy; e.handle(5, fx, fy);
            CHECK(fx > EqView::GX + 4 && fx < EqView::GX + EqView::GW - 4 && ax < EqView::GX + EqView::GW - 4, "every handle on screen, the open filter at the right edge");
            e.setNote(45);
        }
        double hx, hy; e.handle(1, hx, hy);   // bump 1 at 2 octaves, 0 dB
        const double DB6 = 6 * (EqView::GH / 2 - 16) / EqView::DBR, OCT20 = 20 * (EqView::O_HI - EqView::O_LO) / (EqView::GW - 12);   // (6 dB, 20 px in octaves)
        e.mouseDown(hx, hy); e.mouseDrag(hx + 20, hy - DB6); e.mouseUp();
        CHECK(std::fabs(e.v[EqView::B1G] - 6) < 0.05 && std::fabs(e.v[EqView::B1O] - 2 - OCT20) < 0.03, "drag bump 1: up 6 dB, right 20 px (%.2f dB, %.2f oct)", e.v[EqView::B1G], e.v[EqView::B1O]);
        CHECK(es.n > 0 && (es.last == "eq1o" || es.last == "eq1g"), "the parameters go out (%s)", es.last.c_str());
        e.doubleClick(e.xOfO(e.v[EqView::B1O]), EqView::yOfDb(6));
        CHECK(e.v[EqView::B1G] == 0, "double-click: flat again");
        e.handle(5, hx, hy);   // F, open at 10 octaves: drag it down to ~3 octaves and up for resonance
        e.mouseDown(hx, hy); e.mouseDrag(hx - 7 / ((EqView::O_HI - EqView::O_LO) / (EqView::GW - 12)), hy - 30); e.mouseUp();
        CHECK(std::fabs(e.v[EqView::FO] - 3) < 0.05 && std::fabs(e.v[EqView::FR] - 0.5) < 0.01, "drag F: the cutoff 3 octaves up, resonance 50 %% (%.2f, %.2f)", e.v[EqView::FO], e.v[EqView::FR]);
        {   // 05a: the filter's default, bump 3, a bump's Q (alt-drag), EQ FOLLOW
            ES s5; EqView q(&s5);
            CHECK(std::fabs(110 * std::pow(2.0, q.v[EqView::FO]) - 15000) < 100, "F starts at 15 kHz at A2");
            double fx, fy; q.handle(5, fx, fy);
            q.mouseDown(fx, fy); q.mouseDrag(fx - 30, fy); q.mouseUp(); q.handle(5, fx, fy);
            q.doubleClick(fx, fy);
            CHECK(q.v[EqView::FO] == EqView::FDEF && q.v[EqView::FR] == 0, "double-click F: its default (%.3f %.3f at %.1f)", q.v[EqView::FO], q.v[EqView::FR], fx);
            double bx, by; q.handle(3, bx, by);
            CHECK(std::fabs(bx - q.xOfO(5)) < 1e-9 && std::fabs(by - EqView::yOfDb(0)) < 1e-9, "bump 3 at 5 octaves, flat");
            q.mouseDown(bx, by); q.mouseDrag(bx, by - DB6); q.mouseUp();
            CHECK(std::fabs(q.v[EqView::B3G] - 6) < 0.05 && s5.last == "eq3g", "drag bump 3 up 6 dB (%.1f)", q.v[EqView::B3G]);
            q.handle(3, bx, by);
            q.mouseDown(bx, by, true); q.mouseDrag(bx + 25, by - 30); q.mouseUp();
            CHECK(std::fabs(q.v[EqView::Q3] - 2 * EqView::Q0) < 0.01 && std::fabs(q.v[EqView::B3G] - 6) < 0.05 && q.v[EqView::B3O] == 5 && s5.last == "eq3q",
                  "alt-drag a bump up 30 px: Q doubles, nothing else moves (%.2f)", q.v[EqView::Q3]);
            q.handle(3, bx, by); q.doubleClick(bx, by);
            CHECK(q.v[EqView::B3G] == 0 && q.v[EqView::Q3] == EqView::Q0, "double-click: flat, Q back");
            double ex0, ey0, ex1, ey1; q.handle(1, ex0, ey0);
            q.set("eqfol", 0); q.setNote(57); q.handle(1, ex1, ey1);
            CHECK(std::fabs(ex1 - ex0) < 1e-9 && std::fabs(q.xOfO(q.shift()) - q.xOfO(1)) < 1e-9, "EQ FOLLOW 0 (08b): an octave up, the bump stays and the note's marker moves an octave right");
            q.set("eqfol", 100); q.handle(1, ex1, ey1);
            CHECK(std::fabs(ex1 - ex0) < 1e-9, "EQ FOLLOW 100 %%: pinned to the note");
        }
        e.set("eq2g", -6); e.set("eqhg", -4); e.set("eqfo", 4.5); e.set("eqfr", 0.35);
        e.setNote(45);
        std::vector<double> parts; for (int h = 1; h <= 64; h++) { parts.push_back(std::log2(h)); parts.push_back(-6 * std::log2(h)); }
        e.setPartials(parts);
        SvgPainter pe; e.paint(pe);
        save(dir + "/display_eq.svg", "<g>" + pe.o.str() + "</g>", e.W(), e.H());
    }
    // ---- the envelopes (08a): the FILTER envelope (kind 1) and the AMP page (kind 2: three layers and the master)
    {
        ES ef; EqView f(&ef, 1);
        ES ea; EqView a(&ea, 2);
        {   // 08b: at EQ FOLLOW 0 the handles stay still from note to note; the note's marker moves instead
            ES e0; EqView q(&e0);
            q.set("eqfol", 0); q.set("anchor", 45);
            double hx[2][6], hy[2][6];
            int k = 0;
            for (int n : {45, 69}) { q.setNote(n); for (int h = 0; h < 6; h++) q.handle(h, hx[k][h], hy[k][h]); k++; }
            double moved = 0; for (int h = 0; h < 6; h++) moved = std::max(moved, std::fabs(hx[1][h] - hx[0][h]) + std::fabs(hy[1][h] - hy[0][h]));
            CHECK(moved < 1e-9, "EQ FOLLOW 0: no handle moves when the note changes (%.2g px)", moved);
            q.set("eqfol", 100); q.setNote(45); double a0, b0; q.handle(1, a0, b0); q.setNote(69); double a1, b1; q.handle(1, a1, b1);
            CHECK(a0 == a1, "EQ FOLLOW 100: the handles stay too (the picture follows the note)");
        }
        CHECK(f.W() == 139 && f.H() == 135 && a.W() == 530 && a.H() == 135 && EqView::EQ_W == 297 && EqView::EQ_H == 169 && f.envs() == 1 && a.envs() == 4, "the boxes' sizes");
        for (int i = 0; i < 4; i++) CHECK(a.env(i).x >= 4 && a.env(i).x + a.env(i).w <= a.W() - 1 && (i == 0 || a.env(i).x > a.env(i - 1).x + a.env(i - 1).w), "AMP well %d inside, apart", i);
        CHECK(a.env(3).master && !a.env(2).master && a.env(3).x - (a.env(2).x + a.env(2).w) > 15, "the master set apart");
        // the master's release dragged right gets longer; its sustain down; its initial up; its decay bend
        double px, py; a.point(3, 4, px, py);
        const double r0 = a.v[EqView::AR];
        a.mouseDown(px, py); a.mouseDrag(px + 5, py); a.mouseUp();
        {   // 21a (user 12-16: "follow my exact mouse position"): the node lands under the mouse (the master's well is
            // narrow: a unit (10 s) is about 24 px, so 5 px)
            double nx, ny; a.point(3, 4, nx, ny);
            CHECK(std::fabs(nx - (px + 5)) < 1 && a.v[EqView::AR] > r0 && ea.last == "ar", "AMP release: 5 px right, the node under the mouse (%.1f of %.1f; %.0f -> %.0f ms)", nx, px + 5, r0, a.v[EqView::AR]);
        }
        {   // 08b: Shift is 10x finer, and it may come and go mid-drag; the drawing holds still while a point is held
            a.point(3, 4, px, py); const double r1 = a.v[EqView::AR];
            double ex, ey; a.point(3, 1, ex, ey);
            a.mouseDown(px, py); a.mouseDrag(px + 25, py, true);
            const double fine = a.v[EqView::AR] / r1;
            double ex2, ey2; a.point(3, 1, ex2, ey2);
            a.mouseDrag(px + 4, py, false);
            const double both = a.v[EqView::AR] / r1;
            a.mouseUp();
            const double k = std::log(10000.0 / 3) / EqView::DRAG_PX;
            double nx, ny; a.point(3, 4, nx, ny);
            CHECK(std::fabs(fine - std::exp(2.5 * k)) < 0.01 && both > fine && std::fabs(nx - (px + 4)) < 1, "Shift-drag 10x finer by steps; let go of Shift: under the mouse again (%.3f, %.1f)", fine, nx - px);
            CHECK(ex2 == ex, "while a point is held the rest of its envelope stays still");
            a.set("ar", r0);
        }
        {   // 08c (user 12-08: "make them static"): a fixed scale; a longer release moves its end only, nothing rescales
            a.set("ar", 80); double s0x, s0y, r0x, r0y; a.point(3, 3, s0x, s0y); a.point(3, 4, r0x, r0y);
            a.set("ar", 3000); double s1x, s1y, r1x, r1y; a.point(3, 3, s1x, s1y); a.point(3, 4, r1x, r1y);
            CHECK(s1x == s0x && r1x > r0x, "a longer release: only its end moves (%.1f -> %.1f), the rest stays", r0x, r1x);
            a.set("aa", 10000); a.set("ad", 10000); a.set("ar", 10000);
            double x0, y0, x4, y4; a.point(3, 0, x0, y0); a.point(3, 4, x4, y4);
            CHECK(std::fabs((x4 - x0) - (a.env(3).w - 16)) < 1e-9, "10 s, 10 s and 10 s fill the well exactly");
            a.set("aa", 5); a.set("ad", 300); a.set("ar", r0);
        }
        a.point(3, 2, px, py);
        const double HALF = (a.yBot(3) - a.yTop(3)) / 2;   // (half the level: -6 dB)
        (void)HALF;
        a.mouseDown(px, py); a.mouseDrag(px, py + 12); a.mouseUp();
        { double nx, ny; a.point(3, 2, nx, ny); CHECK(std::fabs(ny - (py + 12)) < 0.5 && a.v[EqView::AS] < 0, "AMP sustain: 12 px down, the node under the mouse (%.1f dB, %.2f px off)", a.v[EqView::AS], ny - py - 12); }
        a.point(3, 0, px, py);
        a.mouseDown(px, py); a.mouseDrag(px, py - 60); a.mouseUp();
        { double nx, ny; a.point(3, 0, nx, ny); CHECK(std::fabs(ny - (py - 60)) < 0.5, "AMP initial: 60 px up from silence, under the mouse (%.1f dB)", a.v[EqView::AI]); }
        a.set("ai", -60);
        a.bendPoint(3, 1, px, py);
        a.mouseDown(px, py); a.mouseDrag(px, py + 20); a.mouseUp();
        CHECK(std::fabs(a.v[EqView::ACD]) > 0.4, "AMP decay bend dragged (%.2f)", a.v[EqView::ACD]);
        a.bendPoint(3, 1, px, py);
        a.doubleClick(px, py);
        CHECK(a.v[EqView::ACD] == 0, "double-click a bend: even again");
        // a layer (08b): starts as an amp shape (from silence in 0 ms, full, 2 s back to silence); its sustain dragged
        // down goes to its own parameter
        double x0, y0, x1, y1, x4, y4; a.point(0, 0, x0, y0); a.point(0, 1, x1, y1); a.point(0, 4, x4, y4);
        CHECK(y0 == y4 && y1 < y0 && x1 - x0 < 0.15 * (x4 - x0) && a.v[EqView::LAY0 + 5] == 2000, "a layer starts as an amp shape that leaves the sound alone");
        a.point(1, 2, px, py);
        a.mouseDown(px, py); a.mouseDrag(px, py + 12); a.mouseUp();
        { const double as = a.v[EqView::AS]; (void)as; }
        CHECK(a.v[EqView::LAY0 + 10 + 4] < 0 && ea.last == "js", "INHARMONIC's sustain down, its own (%.1f dB)", a.v[EqView::LAY0 + 14]);
        // the FILTER envelope (22a, user 12-21: no AMOUNT): drawn from the middle line, each node's level (-1 .. 1) its own
        // height (the box's half = 100 %); the nodes under the mouse, up and down
        CHECK(f.v[EqView::FED] == 600 && f.v[EqView::FEH] == 0.85, "the FILTER envelope starts as the user's picture");
        const double half = (f.yBot(0) - f.yTop(0)) / 2;
        {   double x1n, y1n; f.point(0, 1, x1n, y1n);
            CHECK(std::fabs((f.yBase(0) - y1n) - f.v[EqView::FEP] * half) < 1e-6, "the peak's height: its level (no AMOUNT)"); }
        {   const double fx = f.env(0).x + f.env(0).w - 6, fy = f.yTop(0) + 4;
            const std::string was = ef.last;
            f.mouseDown(fx, fy); f.mouseDrag(fx, fy + 10); f.mouseUp();
            CHECK(ef.last == was && f.v[EqView::FEAMT] == 0, "an empty spot of the well: nothing (no AMOUNT drag)"); }
        f.point(0, 0, px, py);   // (the start sits at 0)
        f.mouseDown(px, py); f.mouseDrag(px, py - 21); f.mouseUp();
        CHECK(std::fabs(f.v[EqView::FES] - 21 / half) < 0.002 && ef.last == "fes", "the filter's start: under the mouse (%.3f)", f.v[EqView::FES]);
        f.point(0, 0, px, py);
        f.mouseDown(px, py); f.mouseDrag(px, f.yBase(0) + half / 2); f.mouseUp();
        {   double x0n, y0n; f.point(0, 0, x0n, y0n);
            CHECK(std::fabs(f.v[EqView::FES] + 0.5) < 0.01 && y0n > f.yBase(0), "a node dragged under the middle line: a move down (%.3f)", f.v[EqView::FES]); }
        f.set("fep", 0.5); f.point(0, 1, px, py);
        f.mouseDown(px, py); f.mouseDrag(px, py - 10); f.mouseUp();
        { double nx, ny; f.point(0, 1, nx, ny); CHECK(std::fabs(ny - (py - 10)) < 0.1, "FILTER peak up 10 px: under the mouse (%.2f)", f.v[EqView::FEP]); }
        for (int k = 0; k < 5; k++) { double x, y; f.point(0, k, x, y); a.point(3, k, px, py);
            CHECK(x <= f.env(0).x + f.env(0).w && px <= a.env(3).x + a.env(3).w && y <= f.H() && py <= a.H(), "every node inside its well (%d)", k); }
        // 04f: the display bends the segments as the engine does
        double worst = 0;
        for (int i = 0; i <= 20; i++) for (int j = -4; j <= 4; j++)
            worst = std::max(worst, std::fabs(shd::envShape(i / 20.0, j / 4.0) - (double)sh::envShape((float)(i / 20.0), (float)(j / 4.0))));
        CHECK(worst < 1e-5, "envShape: the display's equals the engine's (worst %.2g)", worst);
        // the drawings (the mockup v21's values)
        f.set("fes", 0); f.set("fea", 5); f.set("fep", 1); f.set("fed", 300); f.set("feh", 0.4); f.set("fer", 200); f.set("fee", 0);
        f.set("fca", 0.6); f.set("fee", -0.3);
        a.set("as", -6); a.set("acr", -0.5);
        a.set("hd", 600); a.set("hs", -4); a.set("ja", 40); a.set("jp", -3); a.set("jd", 120); a.set("js", -60); a.set("na", 1); a.set("nd", 60); a.set("ns", -60);
        SvgPainter pf, pa; f.paint(pf); a.paint(pa);
        save(dir + "/display_fenv.svg", "<g>" + pf.o.str() + "</g>", f.W(), f.H());
        save(dir + "/display_amp.svg", "<g>" + pa.o.str() + "</g>", a.W(), a.H());
    }

    // ---- drawings for the comparison with the mockup (the SEQUENCE page: sound | lines | movement)
    for (int mode = 0; mode < 3; mode++) {
        SvgPainter ps, pl, pm;
        CS c2; CircleView snd(&c2, 0), mov(&c2, 1);
        snd.m[0] = 22; snd.m[1] = 30; snd.m[2] = 9; snd.info = "+9 \xC2\xB7 60 %";
        mov.info = "14 wobbling"; mov.m[0] = 23; mov.m[1] = 14; mov.m[2] = 14;
        snd.held = true; snd.arc = 0; snd.along = 0.28; snd.strength = 0.72; snd.knobV = 1;
        if (mode == 2) { mov.held = true; mov.arc = 1; mov.along = 0.6; mov.strength = 0.55; }
        snd.paint(ps); mov.paint(pm);
        LS s5; LineView v(&s5);
        v.setLine(0, 12, 6.6); v.setLine(1, 7, 3.3); v.setLine(2, 5, 2.2);
        v.setFade(40);
        if (mode == 0) { v.setHeads({}); v.setPulling(1); }
        else if (mode == 1) { v.setMode(0, 1); v.setRoad(0, {1, 4, 8, 10}, {4, 3, 5}); v.setMode(2, 1); v.setRoad(2, {0, 3}, {4}); v.setHeads({4 + 4 * 0.35, 3.3, 1.5}); v.setOrder(0, 1); }
        else {
            v.setMode(0, 2); v.setMode(1, 2);
            v.setSeq(0, {{2, -1, 2}, {5, 7, 2}, {9, -1, 2}, {3, -1, 2}});
            v.setSeq(1, {{1, -1, 2}, {4, -1, 2}, {2, 5, 2}, {6, -1, 2}});
            v.focus = 1; v.lane[1].stretch = 6;
            v.setHeads({6, 4, 2.2}); v.setPulling(4);
        }
        v.paint(pl);
        std::ostringstream all;
        all << "<g>" << ps.o.str() << "</g>\n<g transform=\"translate(155,27)\">" << pl.o.str() << "</g>\n<g transform=\"translate(665,0)\">" << pm.o.str() << "</g>\n";
        save(dir + "/display_mode" + std::to_string(mode) + ".svg", all.str(), 820, 169);
        { std::ostringstream o; o << "<g>" << pl.o.str() << "</g>"; save(dir + "/display_line" + std::to_string(mode) + ".svg", o.str(), LV0.W, LV0.H); }
        { std::ostringstream o; o << "<g>" << ps.o.str() << "</g>"; save(dir + "/display_sound" + std::to_string(mode) + ".svg", o.str(), 155, 169); }
        { std::ostringstream o; o << "<g>" << pm.o.str() << "</g>"; save(dir + "/display_move" + std::to_string(mode) + ".svg", o.str(), 155, 169); }
    }
    // ---- 12h (user 12-13): the SHAPE page: the line view's second set of lanes, RANDOM ACTION, the SHAPE wheels
    {
        LS s6; LineView v(&s6);
        for (int g = 0; g < 6; g++) v.setLine(g, 6, 0);
        v.setRoad(4, {1, 3}, {2});   // (a SHAPE lane, set while BODY shows)
        CHECK(v.lane[1].marks.empty() && v.lanes_[4].marks == std::vector<int>({1, 3}), "12h: a SHAPE lane's road kept while BODY shows");
        v.setSet(1);
        CHECK(v.lane[1].marks == std::vector<int>({1, 3}) && std::string(v.laneName(0)) == "REVOICE", "the SHAPE set shows REVOICE / VOWEL / FM");
        SvgPainter sp; v.paint(sp);
        v.setSet(0); SvgPainter sb; v.paint(sb); v.setSet(1);
        CHECK(sp.o.str() != sb.o.str() && sp.o.str().find(">V<") != std::string::npos, "and draws them");
        v.mouseDown(v.xOf(0, 2), v.LY(0)); v.mouseUp();
        CHECK(std::fabs(s6.cur[3] - 2) < 0.05, "a drag on REVOICE moves lane 3's cursor (%.2f)", s6.cur[3]);
        v.setMode(4, 1); v.setMode(5, 2); v.setMode(3, 0);
        v.randomAction(0x38);
        CHECK(s6.marks[4].size() == 3 && s6.legs[4].size() == 2, "RANDOM ACTION: a Road lane gets one more leg (%d marks)", (int)s6.marks[4].size());
        CHECK(s6.steps[5].size() == 1 && s6.steps[4].size() == 1 && s6.marks[5].size() == 2,
              "13b: every lane gets a road leg and a step, whatever its mode (Seq lane: %d marks)", (int)s6.marks[5].size());
        CHECK(s6.marks[3].size() == 2 && s6.steps[3].size() == 1, "13b (user 16:40): a Drag lane too (%d marks, %d steps)", (int)s6.marks[3].size(), (int)s6.steps[3].size());
        v.setMode(1, 1); v.randomAction(0x02);
        CHECK(s6.marks[1].size() == 2, "a Road lane with no road gets its first leg (two markers)");
        v.setSet(0);
        CHECK(std::string(v.laneName(0)) == "TIMBRE" && v.lanes_[4].marks.size() == 3, "back on BODY: TIMBRE; the SHAPE lanes keep theirs");
        CS cs; CircleView c(&cs, 0), r(&cs, 1);
        c.setSet(1); r.setSet(1);
        CHECK(c.kind == 2 && r.kind == 3 && std::string(c.LW(c.kind, 0)) == "revoice" && std::string(r.LW(r.kind, 2)) == "less", "12h: on SHAPE the wheels swap: SHAPE (revoice ..) and TAKE AWAY (.. less, 15b)");
        { SvgPainter pp; c.paint(pp); save(dir + "/display_shape_add.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H); }
        { SvgPainter pp; r.paint(pp); save(dir + "/display_shape_take.svg", "<g>" + pp.o.str() + "</g>", CircleView::W, CircleView::H); }
        CHECK(c.shapeWord(0, 2.0 / 11) == "3 st" && c.shapeWord(1, 0.5) == "6 peaks" && c.shapeWord(2, 0.9) == "h29 mod" && r.shapeWord(1, 0.1) == "few",
              "the hover words: 3 st, 6 peaks, h29 mod (15b: FM), few");
        {   // a press on VOWEL and a pull out: a SHAPE sweep, not a sound one
            const double cx = CircleView::CX, cy = CircleView::CY, R = CircleView::R;
            const double a = CircleView::midOf(1) * kPi / 180;
            r.mouseDown(cx + 0.8 * R * std::cos(a), cy + 0.8 * R * std::sin(a));
            r.mouseDrag(cx + 0.95 * R * std::cos(a + 0.2), cy + 0.95 * R * std::sin(a + 0.2));
            r.mouseDrag(cx + 0.95 * R * std::cos(a), cy + 0.95 * R * std::sin(a));
            r.mouseUp();
            CHECK(cs.ssweeps > 0 && cs.ssWheel == 1 && cs.ssArc == 1 && cs.sweeps == 0 && cs.releases == 1, "a TAKE AWAY press on FLATTEN sends SHAPE sweeps (wheel 1, arc 1) and a release");
        }
        c.setSet(0);
        CHECK(c.kind == 0, "and back on BODY");
    }
    {   // 15c: the redesign's one lane alone (setSolo): the lane the list picks, Road marks by a click, the cursor by Drag
        struct LS : LineSink { int orders = 0; void order(int, int) override { orders++; } int cur = 0, delL = -1, delK = -1, dels = 0; void delPoint(int l, int k) override { dels++; delL = l; delK = k; }
            void cursor(int, double) override { cur++; } void road(int, const std::vector<int>&, const std::vector<int>&) override {}
            void seq(int, const std::vector<Step>&) override {} void mode(int, int) override {} void fade(double) override {} void count(int, int) override {} } ls;
        LineView q(&ls);
        q.setSolo(LineView::SOLO_W, LineView::SOLO_H);
        for (int l = 0; l < 6; l++) q.setLine(l, 5, 0);
        q.setFocusG(4);
        CHECK(q.set == 1 && q.focus == 1 && q.top(q.focus) == 0 && q.height(q.focus) == LineView::SOLO_H, "solo: VOWEL alone, the whole box");
        q.mouseDown(q.xOf(1, 3), q.LY(1)); q.mouseDrag(q.xOf(1, 2), q.LY(1)); q.mouseUp();
        CHECK(ls.cur > 0, "a drag on the line moves the cursor");
        {
            LS lo; LineView z(&lo); z.setSolo(LineView::SOLO_W, LineView::SOLO_H); z.setLine(0, 5, 0);
            for (double yy = 4; yy < 97; yy += 3) for (double xx = 2; xx < 60; xx += 4) { z.mouseDown(xx, yy); z.mouseUp(); z.endGesture(); }
            CHECK(lo.orders == 0, "24a: alone, a press anywhere by the line's start leaves the lane's ORDER (%d changes)", lo.orders);
        }
        for (int l = 0; l < 6; l++) {   // 24a: an empty Path's words start clear of POINTS, whatever the lane's name
            LineView h(&ls); h.setSolo(LineView::SOLO_W, LineView::SOLO_H); h.setLine(l, 5, 0); h.setMode(l, 1); h.setFocusG(l);
            SvgPainter pp; h.paint(pp);
            const std::string o = pp.o.str(); const size_t at = o.find("click commits");
            const size_t tx = o.rfind("x=\"", at);
            CHECK(at != std::string::npos && tx != std::string::npos && std::atof(o.c_str() + tx + 3) >= 44, "lane %d: the empty Path's words clear of the title", l);
        }
        q.setMode(4, 1); q.mouseDown(q.xOf(1, 1), q.LY(1)); q.mouseUp(); q.mouseDown(q.xOf(1, 3), q.LY(1)); q.mouseUp();
        CHECK(q.lane[1].marks.size() == 2, "Road: two clicks, two marks (%d)", (int)q.lane[1].marks.size());
        q.mouseDown(q.xOf(1, 0), q.LY(1)); q.mouseUp(); q.mouseDown(q.xOf(1, 4), q.LY(1)); q.mouseUp();
        { SvgPainter pp; q.paint(pp); save(dir + "/display_solo_road.svg", "<g transform=\"translate(0.6,0.8)\">" + pp.o.str() + "</g>", LineView::SOLO_BOX_W, LineView::SOLO_BOX_H); }   // (a Road, its stretch bar: for mockups)
        {   // 15e (mockup v6): a point's x row between the points and the stretch bar; a click on one: delPoint
            CHECK(std::fabs(q.LYF - 69.8) < 1e-9 && q.BAR_DY == 17, "solo: the line at 69.8, the bar 17 under it (%.0f, %.0f)", q.LYF, q.BAR_DY);
            double xa, xb, by; const bool hb = q.bar(xa, xb, by);
            const double yx = q.LY(1) + LineView::DEL_DY;
            CHECK(hb && yx + LineView::DEL_S < by - LineView::HANDLE_H / 4, "the x row ends above the handles' top (%.1f .. %.1f)", yx + LineView::DEL_S, by - 2.5);
            CHECK(yx > q.LY(1) + 4.5, "the x row starts below the markers (%.1f)", yx);
            CHECK(q.mouseMove(q.xOf(1, 2), yx + 3) && q.delHovered() == 2, "hover over point 2's x: it lights (%d)", q.delHovered());
            { SvgPainter pp; q.paint(pp); save(dir + "/display_solo_road_del.svg", "<g transform=\"translate(0.6,0.8)\">" + pp.o.str() + "</g>", LineView::SOLO_BOX_W, LineView::SOLO_BOX_H); }
            const size_t mk = q.lane[1].marks.size(); const int st = q.lane[1].stretch;
            q.mouseDown(q.xOf(1, 2), yx + 3); q.mouseUp(); q.endGesture();
            CHECK(ls.dels == 1 && ls.delL == 4 && ls.delK == 2, "a click on point 2's x of VOWEL: delPoint 4 2 (%d: %d %d)", ls.dels, ls.delL, ls.delK);
            CHECK(q.lane[1].marks.size() == mk && q.lane[1].stretch == st, "the view leaves the lane to the wrapper's answer");
            CHECK(!q.doubleClick(q.xOf(1, 2), yx + 3) && q.lane[1].marks.size() == mk, "a double-click on the x row is not a clear");
            q.mouseDown(xb + 2.5, by + 2); q.mouseUp(); q.endGesture();
            q.mouseDown(xa - 2.5, by + 2); q.mouseUp(); q.endGesture();
            CHECK(ls.dels == 1, "the stretch handles: no delete");
            q.mouseDown(q.xOf(1, 2) + 8, yx + 3); q.mouseUp(); q.endGesture();
            CHECK(ls.dels == 1, "between two x: no delete");
            q.mouseMove(q.xOf(1, 1), yx + 3);
            CHECK(q.delHovered() == 1 && q.mouseLeave() && q.delHovered() == -1, "the mouse out: nothing lit");
            LineView r(&ls); r.setSolo(LineView::SOLO_W, LineView::SOLO_H); r.setLine(0, 1, 0);
            r.mouseDown(r.xOf(0, 0), r.LY(0) + LineView::DEL_DY + 3); r.mouseUp(); r.endGesture();
            CHECK(ls.dels == 1 && !r.delRow(), "one point: no x row");
        }
        q.setFocusG(0);
        CHECK(q.set == 0 && q.focus == 0, "TIMBRE picked: back on its set");
        { SvgPainter pp; q.paint(pp); save(dir + "/display_solo.svg", "<g transform=\"translate(0.6,0.8)\">" + pp.o.str() + "</g>", LineView::SOLO_BOX_W, LineView::SOLO_BOX_H); }
    }
    {   // LENGTH (mockup length_v1): the steps that play blue, the others grey
        LS s9; LineView v(&s9); v.setSolo(LineView::SOLO_W, LineView::SOLO_H); v.setLine(0, 16, 0); v.setMode(0, 2); v.setFocusG(0);
        std::vector<Step> st; for (int i = 0; i < 16; i++) st.push_back({i, i == 5 || i == 11 ? i + 2 : -1, 2});
        v.setSeq(0, st);
        auto which = [&] { std::string r; for (int i = 0; i < 16; i++) r += v.plays(0, i) ? '1' : '0'; return r; };
        CHECK(which() == "1111111111111111", "no LENGTH: every step (%s)", which().c_str());
        SvgPainter p0; v.paint(p0); const std::string all = p0.o.str();
        const unsigned back = v.backVersion;
        v.setOffset(0, .25); v.setLength(0, 4);
        CHECK(which() == "0000111100000000" && v.backVersion > back, "OFFSET +4, LENGTH 4: steps 5 to 8 (%s)", which().c_str());
        SvgPainter p1; v.paint(p1); const std::string some = p1.o.str();
        auto count = [](const std::string& o, const char* what) { int n = 0; for (size_t at = o.find(what); at != std::string::npos; at = o.find(what, at + 1)) n++; return n; };
        const char* ring = "stroke=\"#469bc5\" stroke-opacity=\"1\" stroke-width=\"1.3\"";
        CHECK(count(all, ring) == 18 && count(some, ring) == 5, "blue rings: 18, then the 5 of the steps that play (%d, %d)", count(all, ring), count(some, ring));
        v.setOffsetAll(.625); CHECK(which() == "1000000000000111" || which() == "1100000000000011", "the global OFFSET on top, round the end (%s)", which().c_str());
        v.setLength(0, 40); CHECK(which() == "1111111111111111", "more than there are: all");
    }
    {   // 25a (mockup next_v5): the markers on every mode: a hollow box the lane's own place, a solid one what plays, the line between
        LS s8;
        auto view = [&](LineView& v, int mode) {
            v.setSolo(LineView::SOLO_W, LineView::SOLO_H); v.setLine(0, 6, 1.5); v.setMode(0, mode); v.setFocusG(0);
            if (mode == 1) v.setRoad(0, {0, 3, 5}, {4, 4});
        };
        auto count = [](const std::string& o, const char* what) { int n = 0; for (size_t at = o.find(what); at != std::string::npos; at = o.find(what, at + 1)) n++; return n; };
        const char* DIR[4] = {"drag", "path", "loop", "same"};
        for (int k = 0; k < 4; k++) {
            LineView v(&s8); view(v, k == 1 ? 1 : 0);
            const double own = 1.5 / 5, out = k == 3 ? own : k == 2 ? 0.1 : 0.8;
            const double a[18] = {own, out, k == 2 ? 1. : 0.};
            CHECK(v.setPlaces(a, 18) && !v.setPlaces(a, 18), "a lane's place told: painted once");
            v.setHeads({out * 5, 0, 0, 0, 0, 0, out * 5, 0, 0, 0, 0, 0});   // (two voices in one place)
            CHECK(!v.setHeads({out * 5, 1, 0, 0, 0, 0, out * 5, 1, 0, 0, 0, 0}), "25b: notes moving on another lane repaint nothing");
            CHECK(v.setHeads({out * 5 + 0.5, 1, 0, 0, 0, 0, out * 5, 1, 0, 0, 0, 0}) && v.setHeads({}) && !v.setHeads({}), "25b: on the lane shown they do, and when they go");
            v.setHeads({out * 5, 0, 0, 0, 0, 0, out * 5, 0, 0, 0, 0, 0});
            SvgPainter pp; v.paint(pp);
            const std::string o = pp.o.str();
            char box[48]; std::snprintf(box, sizeof box, "M%g,7 h5.4 v11", v.xOf(0, out * 5) - 2.7);
            CHECK(count(o, box) == 1, "%s: one solid marker where it plays (%d)", DIR[k], count(o, box));
            std::snprintf(box, sizeof box, "M%g,7 h5.4 v11", v.xOf(0, 1.5) - 2.7);
            CHECK(k == 3 || count(o, box) == 1, "%s: a hollow one at its own place (%d)", DIR[k], count(o, box));
            save(dir + "/display_solo_" + DIR[k] + ".svg", "<g transform=\"translate(0.6,0.8)\">" + o + "</g>", LineView::SOLO_BOX_W, LineView::SOLO_BOX_H);
            const double b[18] = {own, out, k == 2 ? 1. : 0., 0.4};
            CHECK(!v.setPlaces(b, 18), "another lane's place: this one is not painted again");
        }
    }
    {   // 15c: the SPECTRUM strip (show.h): a tool armed, a press, wider, stronger, into the zone and out, let go
        struct S : shd::ShowSink {
            std::vector<std::string> log;
            void sweep(int arc, double f0, double f1, double s, double along) override { char b[96]; std::snprintf(b, sizeof b, "sweep %d %.2f %.2f %.2f %.2f", arc, f0, f1, s, along); log.push_back(b); }
            void msweep(int arc, double f0, double f1, double sp, double s, double al) override { char b[96]; std::snprintf(b, sizeof b, "msweep %d %.2f %.2f %.3f %.2f %.2f", arc, f0, f1, sp, s, al); log.push_back(b); }
            void ssweep(int w, int arc, double f0, double f1, double s, double along) override { char b[96]; std::snprintf(b, sizeof b, "ssweep %d %d %.2f %.2f %.2f %.2f", w, arc, f0, f1, s, along); log.push_back(b); }
            void release() override { log.push_back("release"); }
            void cancel() override { log.push_back("cancel"); }
            void redeal(int c) override { log.push_back("redeal " + std::to_string(c)); }
        } sk;
        shd::ShowView v(&sk);
        const double W = shd::ShowView::W, ZT = shd::ShowView::ZT;
        CHECK(!v.mouseDown(100, 20), "no tool armed: a press does nothing");
        {   // 24a: a tool's amount in words is what the engine does with it
            bool ok = true;
            for (int k = 0; k <= 40; k++) {
                const double u = k / 40.0;
                auto pc = [](double x) { return std::to_string((int)std::lround(x * 100)) + " %"; };
                ok = ok && shd::amountWord(0, 0, u) == pc(sh::thickShare(u)) && shd::amountWord(0, 2, u) == pc(sh::thickShare(u)) && shd::amountWord(0, 1, u) == pc(sh::thickShare(u));
                for (int l = 1; l < 6; l++) for (int a : {1, 2}) ok = ok && shd::amountWord(l, a, u) == pc(sh::takeShare(u));
                ok = ok && shd::amountWord(3, 0, u) == std::to_string(sh::revoiceSt(u)) + " st" && shd::amountWord(4, 0, u) == std::to_string(sh::vowelPeaks(u)) + " peaks" && shd::amountWord(5, 0, u) == "h" + std::to_string(sh::fmMod(u));
            }
            CHECK(ok, "24a: every tool's amount reads what the engine takes");
            CHECK(shd::amountWord(1, 0, 0) == "0.40 s" && shd::amountWord(1, 0, 1) == "0.05 s" && shd::amountWord(2, 0, 0) == "2 bars" && shd::amountWord(2, 0, 1) == "1/32" && shd::amountWord(2, 0, 0.667) == "1/8", "VIBRATO .4 .. .05 s, AMP 2 bars .. 1/32");
            shd::ShowView r(&sk); r.setTool(1, 0, 0.6);
            CHECK(r.readout() == "vibrato \xC2\xB7 add 0.11 s", "the readout: the lane's new name, the amount's own unit (%s)", r.readout().c_str());
        }
        v.setTool(0, 0, 0.7);
        CHECK(v.mouseDown(v.xOf(0.5), 20) && sk.log.back().rfind("sweep 0 0.50 0.50", 0) == 0, "TIMBRE ADD: a sweep aimed where pressed (%s)", sk.log.back().c_str());
        v.mouseDrag(v.xOf(0.7), 13);
        CHECK(sk.log.back().rfind("sweep 0 0.30 0.70", 0) == 0 && v.str > 0.9, "sideways widens both ways, up is stronger (%s)", sk.log.back().c_str());
        v.mouseDrag(v.xOf(0.5) + 2 * W, 20);
        CHECK(v.lo() >= 0 && v.hi() <= 1, "the band stays inside the strip");
        v.mouseDrag(200, ZT + 4);
        CHECK(sk.log.back() == "cancel" && v.below, "into the zone: the pull goes");
        v.mouseDrag(200, 20);
        CHECK(sk.log[sk.log.size() - 2] == "redeal 0" && sk.log.back().rfind("sweep", 0) == 0 && v.roll == 2, "back up: rolled again, on it goes");
        v.mouseUp();
        CHECK(sk.log.back() == "release", "let go above: kept");
        v.mouseDown(200, 20); v.mouseDrag(200, ZT + 3); v.mouseUp();
        CHECK(sk.log.back() == "cancel", "let go in the zone: nothing kept");
        v.setTool(2, 0, 0.5); v.mouseDown(200, 20); v.mouseUp();
        CHECK(sk.log[sk.log.size() - 2].rfind("msweep 1 ", 0) == 0, "AMP: a movement sweep at the amount's speed (%s)", sk.log[sk.log.size() - 2].c_str());
        for (int l : {1, 2}) {   // CALM: its amount goes along (few .. all)
            v.setTool(l, 2, 0.3); v.mouseDown(200, 20); v.mouseUp();
            const std::string& m = sk.log[sk.log.size() - 2];
            CHECK(m.rfind("msweep 2 ", 0) == 0 && m.size() > 5 && m.substr(m.size() - 5) == " 0.30", "CALM: a movement sweep with its amount (%s)", m.c_str());
        }
        for (int l = 0; l < 6; l++) {   // 25b: RE-BLEND, the middle tool of every lane
            v.setTool(l, 1, 0.3); v.mouseDown(200, 20); v.mouseUp();
            const std::string& m = sk.log[sk.log.size() - 2];
            const char* want[] = {"sweep 3 ", "msweep 3 ", "msweep 4 ", "ssweep 2 0 ", "ssweep 2 1 ", "ssweep 2 2 "};
            CHECK(m.rfind(want[l], 0) == 0 && m.substr(m.size() - 5) == " 0.30" && v.readout().find("re-blend") != std::string::npos, "RE-BLEND on lane %d: its own sweep with its amount (%s; %s)", l, m.c_str(), v.readout().c_str());
        }
        v.setTool(5, 2, 0.5); v.mouseDown(200, 20); v.mouseUp();
        CHECK(sk.log[sk.log.size() - 2].rfind("ssweep 1 2 ", 0) == 0, "FM LESS: a SHAPE take-away sweep (%s)", sk.log[sk.log.size() - 2].c_str());
        const double tn[] = {0.0, 0, 0, 0, 8, 0, 1.0 / 7, -6, 0, 0, 2, 1.4, 0.4, -20, 2, 0.3, 4, 2.8, -1, -12, 0, 0, 16, -1.2};
        v.setTones(tn, 24);
        CHECK(v.tones.size() == 4 && std::fabs(v.xOfOct(v.tones[1].o) - v.xOf(0.2)) < 1e-3 && v.tones[3].o < 0 && v.xOfOct(-2) == shd::ShowView::PAD && std::fabs(v.xOf(1) - (W - shd::ShowView::PAD)) < 1e-9, "25a: tones stand where they sound, with room under the note");
        CHECK(v.fOf(20) == 0 && std::fabs(v.fOf(v.xOf(0.37)) - 0.37) < 1e-9, "a tool aims from the note up");
        { shd::Gesture q; q.on = q.aimed = q.out = true; q.lo = 0; q.hi = 1; q.str = 1; CHECK(q.picks(v.tones[1]) == false && (q.arc = 2, q.picks(v.tones[1])) && !q.picks(v.tones[3]), "an FM side tone is nothing to pick"); }
        v.setTool(0, 2, 0.4); v.mouseDown(v.xOf(0.3), 15);
        { SvgPainter all, parts; v.paint(all); for (int k : {1, 2, 4}) v.paintPart(parts, k); CHECK(all.o.str() == parts.o.str() && !v.inZone(), "25b: the stored layers and the live part make the whole picture"); }
        { SvgPainter pp; v.paint(pp); save(dir + "/display_spectrum.svg", "<g transform=\"translate(0.6,6.4)\">" + pp.o.str() + "</g>", shd::ShowView::BOX_W, shd::ShowView::BOX_H); }
        v.mouseUp();
    }
    std::printf(fails ? "%d FAILED\n" : "displays: all passed\n", fails);
    return fails ? 1 : 0;
}
