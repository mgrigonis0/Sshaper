// sshaper.follow.js - the FILTER page's left column (build 08a; 15d, mockup redesign_v5: KEY FOLLOW; jsui in the
// background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). 24a (mockup pages_v4): the box is
// 94 x 169 at the device's (122, 0), between the lanes' shelves and the EQ; its content from (0.6, 6.4) to y 162.6:
//   | KEY FOLLOW
//   [EQ         100.0 %]   EQ FOLLOW (05a: how far the EQ curve and the filter slide with the note): a value slider; the
//                          Live slider lies over it, see-through (a click selects it for automation; tools/build_device.py)
//   [INHARMONIC   100 %]   21a (user 12-16: "eq/inharm/noise follows and anchor sit together"): the inharmonic and noise
//   [NOISE        100 %]   layers' follow (5 .. 100 %, from the sound column), the same sliders
//   [ANCHOR         A2 v]  the note they follow toward (renamed from NOTE): a see-through Live button over it opens
//                          sshaper.anchor.js's menu, under the box
//   LOW-PASS SLOPE
//   [ 12 dB ][ 24 dB ]     the filter's 12 / 24 dB per octave (behind a hidden Live parameter)
//   HIGH-PASS SLOPE
//   [ 12 dB ][ 24 dB ]     (11a, user 12-10) the high-pass's (the HP dot in the EQ; hidden parameter hps)
// It repaints only when a value changes.
//
// in:  eqfol <0..100>, fslope <0|1|2>, hps <0|1|2> (12 / 24 / 48 dB), finh, fnoise <5..100>, anchor <midi>
// out: "p fslope <0|1|2>", "p hps <0|1|2>" (to the hidden parameters, which echo back)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates). tools/build_device.py places the Live slider from these (it checks them).
var W = 94, H = 169, PX0 = 0.6, PY0 = 6.4, PY1 = 162.6;             // (the page's content: its left edge, top and foot)
var LX = 5.6, TITLE_Y = 15.8;                                      // the title, as the lanes' names
var SX = 5.6, SY = 24.4, SW = 84, SH = 14;                             // the EQ FOLLOW slider
var FY = [43.4, 62.4], FP = ["finh", "fnoise"], FT = ["INHARMONIC", "NOISE"];   // (21a) the layers' follow sliders (SX, SW, SH)
var AX = 5.6, AY = 81.4, AW = 84, AH = 14;                             // (21a) ANCHOR (the Live button over it: build_device.py)
var SEG_X = 5.6, SEG_W = 84, SEG_H = 12, SEG_Y = [112.4, 142.4], SEG_LY = [108.4, 138.4];   // the 12 | 24 dB rows (LP, HP) and their words
var SLOPE_P = ["fslope", "hps"], SLOPE_T = ["LOW-PASS SLOPE", "HIGH-PASS SLOPE"];

var P = { eqfol: 100, fslope: 0, hps: 0, finh: 100, fnoise: 100, anchor: 45 };
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }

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

function segRect(k) { var w = (SEG_W - 2) / 3; return [SEG_X + k * (w + 1), w]; }   // (22a: 12 | 24 | 48)
function measure(s, size, face) { mgraphics.select_font_face(face); mgraphics.set_font_size(size); return mgraphics.text_measure("" + s)[0]; }
function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 4, W, 161, C.panel); rect(PX0, PY0, W - PX0, PY1 - PY0, C.well);   // (the page's dark field: on under the EQ)
    text("KEY FOLLOW", LX, TITLE_Y, 6.2, C.label, BOLD, 0, 0.25);
    slider("EQ", Math.max(0, Math.min(100, P.eqfol)), 0, SY, 1);
    for (var f = 0; f < 2; f++) slider(FT[f], Math.max(5, Math.min(100, P[FP[f]])), 5, FY[f], 0);
    rect(AX, AY, AW, AH, C.well); frame(AX, AY, AW, AH, C.track, 0.8);
    text("ANCHOR", AX + 4, AY + 9.5, 6.2, C.label, SANS, 0);
    text(noteName(P.anchor), AX + AW - 12, AY + 9.7, 6.5, C.text, MONO, 2);
    col(C.label); mgraphics.new_path(); mgraphics.move_to(AX + AW - 9, AY + 6); mgraphics.line_to(AX + AW - 4, AY + 6);
    mgraphics.line_to(AX + AW - 6.5, AY + 9); mgraphics.close_path(); mgraphics.fill();
    var T = ["12 dB", "24 dB", "48 dB"];
    for (var r = 0; r < 2; r++) {
        var on = Math.max(0, Math.min(2, Math.round(P[SLOPE_P[r]]))), y = SEG_Y[r];
        text(SLOPE_T[r], SEG_X, SEG_LY[r], 5.5, C.label, SANS, 0);
        for (var k = 0; k < 3; k++) {
            var q = segRect(k);
            if (k === on) rect(q[0], y, q[1], SEG_H, C.accent); else { rect(q[0], y, q[1], SEG_H, C.well); frame(q[0], y, q[1], SEG_H, C.track, 0.8); }
            text(T[k], q[0] + q[1] / 2, y + SEG_H / 2 + 2.1, 5.8, k === on ? C.text : C.label, FONT, 1);
        }
    }
}

function slider(word, v, lo, y, dec) {   // a value slider: its mark, its word, its value (the Live slider over it)
    var e = SX + 1 + (SW - 3) * (v - lo) / (100 - lo), uw = measure("%", 5, MONO);
    rect(SX, y, SW, SH, C.well);
    if (v > lo) { col(C.accent, 0.25); mgraphics.rectangle(SX + 1, y + 1, e - SX - 1, SH - 2); mgraphics.fill(); }   // (24b, user 12-23: its fill was missing)
    frame(SX, y, SW, SH, C.track, 0.8);
    rect(e, y + 11, 1.4, 2.4, C.text);
    text(word, SX + 4, y + 9.5, 6.2, C.label, SANS, 0);
    text(dec ? v.toFixed(1) : Math.round(v), SX + SW - 4 - uw - 2, y + 9.7, 6.5, C.text, MONO, 2);
    text("%", SX + SW - 3, y + 9.7, 5, C.dim, MONO, 2);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    for (var r = 0; r < 2; r++) for (var k = 0; k < 3; k++)
        if (x >= segRect(k)[0] && x < segRect(k)[0] + segRect(k)[1] && y >= SEG_Y[r] - 2 && y < SEG_Y[r] + SEG_H + 2) {
            if (Math.round(P[SLOPE_P[r]]) !== k) outlet(0, "p", SLOPE_P[r], k);
            return;
        }
}
