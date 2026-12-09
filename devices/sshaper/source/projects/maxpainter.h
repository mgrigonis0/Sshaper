// Sshaper displays in Max: jgraphics as the displays' Painter (source/display/draw.h). Shared by sshaper.circle and
// sshaper.line. Pattern from Fshaper's fshaper.graph.cpp.
#pragma once
#include "jgraphics.h"
#include "../display/draw.h"

struct MaxPainter : shd::Painter {
    t_jgraphics* g = nullptr;
    void rgba(double r, double gg, double b, double a) override { jgraphics_set_source_rgba(g, r, gg, b, a); }
    void rect(double x, double y, double w, double h) override { jgraphics_rectangle(g, x, y, w, h); }
    void rrect(double x, double y, double w, double h, double ow, double oh) override { jgraphics_rectangle_rounded(g, x, y, w, h, ow, oh); }
    void fill() override { jgraphics_fill(g); }
    void stroke() override { jgraphics_stroke(g); }
    void moveTo(double x, double y) override { jgraphics_move_to(g, x, y); }
    void lineTo(double x, double y) override { jgraphics_line_to(g, x, y); }
    void curveTo(double a, double b, double c, double d, double e, double f) override { jgraphics_curve_to(g, a, b, c, d, e, f); }
    void arc(double xc, double yc, double r, double a0, double a1) override { jgraphics_arc(g, xc, yc, r, a0, a1); }
    void newPath() override { jgraphics_new_path(g); }
    void closePath() override { jgraphics_close_path(g); }
    void lineWidth(double w) override { jgraphics_set_line_width(g, w); }
    void dash(double on, double off) override {
        if (on <= 0) { jgraphics_set_dash(g, nullptr, 0, 0); return; }
        double d[2] = {on, off};
        jgraphics_set_dash(g, d, 2, 0);
    }
    void font(const char* face, double size) override {
        if (face != lastFace) { jgraphics_select_font_face(g, face, JGRAPHICS_FONT_SLANT_NORMAL, JGRAPHICS_FONT_WEIGHT_NORMAL); lastFace = face; }
        if (size != lastSize) { jgraphics_set_font_size(g, size); lastSize = size; }
    }
    double measure(const char* s) override { double w = 0, h = 0; jgraphics_text_measure(g, s, &w, &h); return w; }
    void show(const char* s) override { jgraphics_show_text(g, s); }
    const char* lastFace = nullptr;
    double lastSize = -1;
};
