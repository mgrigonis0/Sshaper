// Sshaper: offline display tests. The circles and the line draw through a recording Painter that writes SVG, so the
// drawings can be compared with the mockup (tools/ui/render_displays.py turns them into one PNG of the device), and
// the mouse is checked against what the views send.
//   g++ -std=c++17 -O2 -Wall -Wextra -o display_test devices/sshaper/tools/tests/display_test.cpp && ./display_test <dir>
#include "../../source/display/circle.h"
#include "../../source/display/line.h"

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
};
struct LS : LineSink {
    double cur = -1; std::vector<int> marks, legs; std::vector<Step> steps;
    void cursor(double p) override { cur = p; }
    void road(const std::vector<int>& m, const std::vector<int>& l) override { marks = m; legs = l; }
    void seq(const std::vector<Step>& s) override { steps = s; }
    int m = -1;
    void mode(int x) override { m = x; }
};

static void save(const std::string& path, const std::string& body, double w, double h) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%g\" height=\"%g\" viewBox=\"0 0 %g %g\">\n%s</svg>\n", w, h, w, h, body.c_str());
    std::fclose(f);
}

int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : ".";
    // ---- the circle: angles and distances to arcs, along and strength
    CS cs;
    CircleView c(&cs, 0);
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
    c.mouseDown(CircleView::RDX, CircleView::RDY);
    CHECK(cs.redeals == 1 && !c.held, "the round arrow deals again, no hold (%d)", cs.redeals);

    // ---- the line: cursor, road markers and their times, sequence steps
    LS ls;
    LineView l(&ls);
    l.setLine(12, 11);
    l.mouseDown(l.xOf(4.5), LineView::LY);
    CHECK(std::fabs(ls.cur - 4.5) < 1e-6, "drag: the cursor follows (%.2f)", ls.cur);
    l.mouseUp();
    l.mouseDown(LineView::TAB_X + LineView::TAB_DX + 5, LineView::TAB_Y + 5);
    CHECK(ls.m == 1, "the Road tab asks for mode 1 (%d)", ls.m);
    l.setMode(1);
    for (int i : {1, 4, 8, 10}) { l.mouseDown(l.xOf(i), LineView::LY); l.mouseUp(); }
    CHECK(ls.marks.size() == 4 && ls.legs.size() == 3 && ls.legs[0] == LineView::ROAD_DEFAULT, "road: 4 markers, 3 legs");
    const double tx = (l.xOf(4) + l.xOf(8)) / 2;
    {   // press a tag: the list opens; a release on the same spot changes nothing; drag to "2 bars" and let go
        double px, py; l.tagPos(1, px, py);
        l.mouseDown(tx, py); l.mouseUp();
        CHECK(ls.legs[1] == LineView::ROAD_DEFAULT, "a click on a tag without moving changes nothing (%d)", ls.legs[1]);
        l.mouseDown(tx, py);
        double lx = 0, ly = 0; CHECK(l.popItem(5, lx, ly), "the list is open");
        l.mouseDrag(lx, ly);
        { SvgPainter pp; l.paint(pp); save(dir + "/display_popup.svg", "<g>" + pp.o.str() + "</g>", 352, 114); }
        l.mouseUp();
        CHECK(ls.legs[1] == 5, "let go on 2 bars: the leg is 2 bars (%d)", ls.legs[1]);
        l.mouseDown(tx, py); l.mouseDrag(tx + 120, py); l.mouseUp();
        CHECK(ls.legs[1] == 5, "let go outside the list: no change (%d)", ls.legs[1]);
    }
    l.mouseDown(l.xOf(10), LineView::LY); l.mouseUp();
    CHECK(ls.marks.size() == 3 && ls.legs.size() == 2, "a marker clicked again goes");
    l.setMode(2);
    l.mouseDown(l.xOf(2), LineView::LY); l.mouseUp();
    l.mouseDown(l.xOf(5), LineView::LY); l.mouseDrag(l.xOf(7), LineView::LY); l.mouseUp();
    l.mouseDown(l.xOf(9), LineView::LY); l.mouseUp();
    l.mouseDown(l.xOf(3), LineView::LY); l.mouseUp();
    CHECK(ls.steps.size() == 4 && ls.steps[1].a == 5 && ls.steps[1].b == 7 && ls.steps[0].b < 0, "seq: a point, a short road, two points");
    l.mouseDown(l.xOf(6), LineView::LY - 12); l.mouseUp();
    CHECK(ls.steps.size() == 3 && ls.steps[1].b < 0, "a click on a short road's line takes it out (%d steps)", (int)ls.steps.size());
    {   // forgiving drawing (12-04): a press and a release a few px off the commits still draw 5 -> 7
        LS s3; LineView q(&s3); q.setLine(12, 11); q.setMode(2);
        q.mouseDown(q.xOf(5) + 11, LineView::LY + 14); q.mouseDrag(q.xOf(7) - 12, LineView::LY - 30); q.mouseUp();
        CHECK(s3.steps.size() == 1 && s3.steps[0].a == 5 && s3.steps[0].b == 7, "a sloppy drag still draws 5 -> 7");
    }
    l.mouseDown(l.xOf(5), LineView::LY); l.mouseDrag(l.xOf(7), LineView::LY); l.mouseUp();
    { Step s7 = ls.steps.back(); ls.steps.pop_back(); ls.steps.insert(ls.steps.begin() + 1, s7); l.steps = ls.steps; }
    l.setLine(8, 7);
    CHECK(ls.steps.size() == 3 && ls.marks.size() == 2, "undo past a step or marker trims it (%d steps, %d marks)", (int)ls.steps.size(), (int)ls.marks.size());
    l.setLine(12, 11);
    l.mouseDown(l.xOf(9), LineView::LY); l.mouseUp();
    // a road that goes back over itself (user, 12-03: 2 -> 9 -> 5 put the tags on top of each other)
    {
        LS s2; LineView r(&s2);
        r.setLine(12, 11); r.setMode(1);
        r.marks = {1, 8, 4, 10}; r.legs = {4, 3, 5};
        double x[3], y[3], w[3];
        for (int i = 0; i < 3; i++) { r.tagPos(i, x[i], y[i]); w[i] = LineView::tagW(TIME_T[r.legs[i]]); }
        bool apart = true;
        for (int i = 0; i < 3; i++) for (int j = 0; j < i; j++)
            if (std::fabs(x[i] - x[j]) < (w[i] + w[j]) / 2 && std::fabs(y[i] - y[j]) < 10) apart = false;
        CHECK(apart, "backward legs: no tag on top of another (y %.1f %.1f %.1f)", y[0], y[1], y[2]);
        double tx2, ty2, lx = 0, ly = 0; r.tagPos(1, tx2, ty2);
        r.mouseDown(tx2, ty2 - 1); r.popItem(4, lx, ly); r.mouseDrag(lx, ly); r.mouseUp();
        CHECK(s2.legs.size() == 3 && s2.legs[1] == 4, "the raised tag is the one pressed (%d)", s2.legs.size() == 3 ? s2.legs[1] : -1);
        SvgPainter pr; r.paint(pr);
        save(dir + "/display_road_back.svg", "<g>" + pr.o.str() + "</g>", 352, 114);
    }

    // ---- drawings for the comparison with the mockup (the device: sound | memory | movement)
    for (int mode = 0; mode < 3; mode++) {
        SvgPainter ps, pl, pm;
        CS c2; CircleView snd(&c2, 0), mov(&c2, 1);
        snd.m[0] = 22; snd.m[1] = 30; snd.m[2] = 9; snd.info = "23 blocks";
        mov.info = "3 groups"; mov.m[0] = 6; mov.m[1] = 3; mov.m[2] = 4;
        snd.held = true; snd.arc = 0; snd.along = 0.28; snd.strength = 0.72;
        snd.paint(ps); mov.paint(pm);
        l.setMode(mode);
        if (mode == 1) {   // the mockup's road: 2, 5, 9, 11 (1 bar, 1/2, 2 bars)
            l.marks = {1, 4, 8, 10}; l.legs = {4, 3, 5};
            l.setHeads({4 + 4 * 0.35});
        } else if (mode == 2) l.setHeads({6});
        else l.setHeads({});
        l.paint(pl);
        std::ostringstream all;
        all << "<g>" << ps.o.str() << "</g>\n<g transform=\"translate(155,0)\">" << pl.o.str() << "</g>\n<g transform=\"translate(507,0)\">" << pm.o.str() << "</g>\n";
        save(dir + "/display_mode" + std::to_string(mode) + ".svg", all.str(), 662, 169);
    }
    std::printf(fails ? "%d FAILED\n" : "displays: all passed\n", fails);
    return fails ? 1 : 0;
}
