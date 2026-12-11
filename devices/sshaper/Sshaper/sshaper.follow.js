// sshaper.follow.js - the FILTER page's narrow left column (build 08a, mockup v21; jsui in the background layer; Max 8 /
// ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 70 x 142 at the device's (155, 27),
// under the header, left of the EQ; the section's panel ends at its y 138:
//   | FOLLOW
//   | [EQ        60 %]   EQ FOLLOW (05a: how far the EQ curve and the filter slide with the note): a value slider; the
//   |                    Live slider lies over it, see-through (a click selects it for automation; tools/build_device.py)
//   | SLOPE
//   | LP [12][24]        the filter's 12 / 24 dB per octave (behind a hidden Live parameter)
//   | HP [12][24]        (11a, user 12-10) the high-pass's (the HP dot in the EQ; hidden parameter hps)
//   | dB / oct
// It repaints only when a value changes.
//
// in:  eqfol <0..100>, fslope <0|1>, hps <0|1>
// out: "p fslope <0|1>", "p hps <0|1>" (to the hidden parameters, which echo back)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", LIGHT = "Ableton Sans Light", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates). tools/build_device.py places the Live slider from these (it checks them).
var W = 67, H = 142, PANEL_H = 138;
var SX = 5, SY = 13, SW = 58, SH = 11;                             // the EQ FOLLOW slider
var SLOPE_X = [17, 41], SLOPE_Y = [49, 65], SLOPE_W = 22, SLOPE_H = 12;   // the 12 and 24 buttons; rows LP, HP (11a)
var SLOPE_P = ["fslope", "hps"], SLOPE_T = ["LP", "HP"];

var P = { eqfol: 100, fslope: 0, hps: 0 };

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align, sp) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = mgraphics.text_measure(s)[0] + sp * Math.max(0, s.length - 1), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    text("FOLLOW", SX, 8, 6.8, C.text, FONT, 0, 0.25);
    var v = Math.max(0, Math.min(100, P.eqfol)), e = SX + SW * v / 100;
    rect(SX, SY, SW, SH, C.well);
    frame(SX, SY, SW, SH, C.track, 0.6);
    if (e - SX > 0.3) rect(SX, SY + 0.5, e - SX, SH - 1, C.accent, 0.35);
    line(e, SY, e, SY + 2.5, C.text, 1.4); line(e, SY + SH, e, SY + SH - 2.5, C.text, 1.4);
    text("EQ", SX + 4, SY + SH / 2 + 2.4, 6.8, C.text, LIGHT, 0, 0.25);
    text(Math.round(v) + " %", SX + SW - 4, SY + SH / 2 + 2.4, 6.5, C.text, MONO, 2);
    line(SX, 33, SX + SW, 33, C.divider, 0.6);
    text("SLOPE", SX, 44, 6.8, C.text, FONT, 0, 0.25);
    var T = ["12", "24"];
    for (var r = 0; r < 2; r++) {
        var on = Math.round(P[SLOPE_P[r]]) === 1 ? 1 : 0, y = SLOPE_Y[r];
        text(SLOPE_T[r], SX, y + 8.4, 6, C.label, FONT, 0);
        for (var k = 0; k < 2; k++) {
            if (k === on) { rect(SLOPE_X[k], y, SLOPE_W, SLOPE_H, C.accent); text(T[k], SLOPE_X[k] + SLOPE_W / 2, y + 8.6, 7.5, C.bg, BOLD, 1); }
            else { frame(SLOPE_X[k], y, SLOPE_W, SLOPE_H, C.track, 1); text(T[k], SLOPE_X[k] + SLOPE_W / 2, y + 8.6, 7.5, C.label, FONT, 1); }
        }
    }
    text("dB / oct", SX, 86, 6, C.dim, FONT, 0);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    for (var r = 0; r < 2; r++) for (var k = 0; k < 2; k++)
        if (x >= SLOPE_X[k] - 1 && x < SLOPE_X[k] + SLOPE_W + 1 && y >= SLOPE_Y[r] - 2 && y < SLOPE_Y[r] + SLOPE_H + 2) {
            if (Math.round(P[SLOPE_P[r]]) !== k) outlet(0, "p", SLOPE_P[r], k);
            return;
        }
}
