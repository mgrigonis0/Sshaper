// Sshaper displays: what both displays share. Plain C++ (no Max): they draw through Painter (jgraphics in Max, a
// recorder in the offline tests), so they are tested on Linux like the engine. Pattern from Fshaper's graph.h.
#pragma once
#include <cmath>
#include <cstdio>
#include <string>

namespace shd {

constexpr double kPi = 3.14159265358979323846;

struct Painter {
    virtual ~Painter() {}
    virtual void rgba(double r, double g, double b, double a) = 0;
    virtual void rect(double x, double y, double w, double h) = 0;
    virtual void rrect(double x, double y, double w, double h, double ow, double oh) = 0;
    virtual void fill() = 0;
    virtual void stroke() = 0;
    virtual void moveTo(double x, double y) = 0;
    virtual void lineTo(double x, double y) = 0;
    virtual void curveTo(double x1, double y1, double x2, double y2, double x3, double y3) = 0;
    virtual void arc(double xc, double yc, double r, double a0, double a1) = 0;
    virtual void newPath() = 0;
    virtual void closePath() = 0;
    virtual void lineWidth(double w) = 0;
    virtual void dash(double on, double off) = 0;   // on <= 0: solid
    virtual void font(const char* face, double size) = 0;
    virtual double measure(const char* utf8) = 0;
    virtual void show(const char* utf8) = 0;
};

struct Col { double r, g, b; };
constexpr Col hex(unsigned v) { return {((v >> 16) & 255) / 255.0, ((v >> 8) & 255) / 255.0, (v & 255) / 255.0}; }
// Carbon v2 (mgrigonis0/Rshaper THEME.md); Sshaper's accent sky blue #469bc5 (the user, 2026-12-03; RULEBOOK "Look")
namespace C {
constexpr Col bg = hex(0x19181a), panel = hex(0x1f1f20), well = hex(0x100f11), grid = hex(0x1c1c1d), track = hex(0x4b4c4e),
              divider = hex(0x2e2e30), text = hex(0xefeeef), label = hex(0xb7b7b8), dim = hex(0x5e5f60), second = hex(0xcdcdcf),
              accent = hex(0x469bc5);
}
enum Face { SANS, BOLDF, MONOF };
static const char* FONT = "Ableton Sans Medium";
static const char* BOLD = "Ableton Sans Bold";
static const char* MONO = "Menlo";
static const char* MINUS = "\xE2\x88\x92";   // U+2212
static const char* MIDDOT = " \xC2\xB7 ";    // " U+00B7 "

// drawing helpers over a Painter
struct Draw {
    Painter* P = nullptr;
    void col(const Col& c, double a = 1) { P->rgba(c.r, c.g, c.b, a); }
    void box(double x, double y, double w, double h, double r, const Col& c, double a = 1) {
        col(c, a);
        if (r > 0) P->rrect(x, y, w, h, r * 2, r * 2); else P->rect(x, y, w, h);
        P->fill();
    }
    void frame(double x, double y, double w, double h, double r, const Col& c, double a, double lw) {
        col(c, a); P->lineWidth(lw);
        P->rrect(x + lw / 2, y + lw / 2, w - lw, h - lw, r * 2, r * 2);
        P->stroke();
    }
    void line(double x0, double y0, double x1, double y1, const Col& c, double w, double a = 1) {
        col(c, a); P->lineWidth(w); P->newPath(); P->moveTo(x0, y0); P->lineTo(x1, y1); P->stroke();
    }
    void disc(double cx, double cy, double r, const Col& c, double a = 1) { col(c, a); P->newPath(); P->arc(cx, cy, r, 0, 2 * kPi); P->fill(); }
    void ring(double cx, double cy, double r, const Col& c, double w, double a = 1) {
        col(c, a); P->lineWidth(w); P->newPath(); P->arc(cx, cy, r, 0, 2 * kPi); P->stroke();
    }
    void font(double size, Face f) { P->font(f == MONOF ? MONO : (f == BOLDF ? BOLD : FONT), size); }
    double tw(const std::string& s) { return P->measure(s.c_str()); }
    double spacedWidth(const std::string& s, double spacing) {
        double w = 0; int n = 0;
        for (size_t i = 0; i < s.size();) {
            size_t j = i + 1; while (j < s.size() && (static_cast<unsigned char>(s[j]) & 0xC0) == 0x80) j++;
            w += tw(s.substr(i, j - i)); n++; i = j;
        }
        return w + spacing * (n > 0 ? n - 1 : 0);
    }
    // align 0 left, 1 centre, 2 right; spacing > 0: letter by letter (THEME.md: titles 1.2)
    void text(const std::string& s, double x, double y, double size, const Col& c, Face f, int align, double a = 1, double spacing = 0) {
        font(size, f);
        const double w = align ? (spacing > 0 ? spacedWidth(s, spacing) : tw(s)) : 0;
        double xx = align == 1 ? x - w / 2 : (align == 2 ? x - w : x);
        col(c, a);
        if (spacing <= 0) { P->moveTo(xx, y); P->show(s.c_str()); return; }
        for (size_t i = 0; i < s.size();) {
            size_t j = i + 1; while (j < s.size() && (static_cast<unsigned char>(s[j]) & 0xC0) == 0x80) j++;
            const std::string ch = s.substr(i, j - i);
            P->moveTo(xx, y); P->show(ch.c_str());
            xx += tw(ch) + spacing; i = j;
        }
    }
    // a knob drawn by a view (06b, RULEBOOK: no Live control over a C++ display): a 270-degree track from the lower
    // left, the value in accent (from the bottom, or from the top when bipolar), a needle (mockup v11: r 6.2)
    void knob(double cx, double cy, double r, double frac, bool bipolar = false) {
        frac = frac < 0 ? 0 : (frac > 1 ? 1 : frac);
        const double a0 = 135, a1 = 405, av = a0 + (a1 - a0) * frac, am = bipolar ? 270 : a0;
        auto arcLine = [&](double f0, double f1, const Col& c) {
            if (f1 - f0 < 0.5) return;
            col(c); P->lineWidth(2); P->newPath();
            const int n = 24;
            for (int i = 0; i <= n; i++) {
                const double a = (f0 + (f1 - f0) * i / n) * kPi / 180, x = cx + r * std::cos(a), y = cy + r * std::sin(a);
                if (i == 0) P->moveTo(x, y); else P->lineTo(x, y);
            }
            P->stroke();
        };
        arcLine(a0, a1, C::track);
        arcLine(av < am ? av : am, av < am ? am : av, C::accent);
        const double a = av * kPi / 180;
        line(cx + r * 0.25 * std::cos(a), cy + r * 0.25 * std::sin(a), cx + r * 0.95 * std::cos(a), cy + r * 0.95 * std::sin(a), C::text, 1.2);
    }
    // a panel's title (THEME.md: the accent bar 2 x 10 at x+8, y+7; the title at x+14, baseline y+15)
    void title(double px, double py, const std::string& s) {
        box(px + 8, py + 7, 2, 10, 0, C::accent);
        text(s, px + 14, py + 15, 7.5, C::text, BOLDF, 0, 1, 1.2);
    }
};

inline std::string pct(double v) { char b[16]; std::snprintf(b, sizeof b, "%d %%", (int)std::lround(v * 100)); return b; }

}  // namespace shd
