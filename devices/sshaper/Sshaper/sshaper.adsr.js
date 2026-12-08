// sshaper.adsr.js - the A / D / S / R strip under an envelope display (build 08a, mockup v21; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). Two boxes use it:
//   FILTER page  138 x 34 at the device's (527, 135), under the FILTER envelope (sshaper.eq kind 1): one envelope
//   AMP page     510 x 34 at (155, 135), under the four envelopes (sshaper.eq kind 2): HARMONIC, INHARMONIC, NOISE, AMP
// Which one it is comes from its width (mgraphics.size). Each envelope's well runs on from the display above (its last
// 26 px), with four boxes in two rows:   [A  5 ms ] [D 300 ms]
//                                        [S  0 dB ] [R  80 ms]
// Every box is a real Live number box (tools/build_device.py), so a click selects it for clip and arrangement automation
// (user 12-07). 08b: the number box draws its own value (so typing shows, user 12-08); this view draws the rest.
//
// in:  nothing (08b: the number boxes show their own values)
// out: none (the Live number boxes send their own values)

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; tools/build_device.py checks these and places the Live number boxes from them)
var H = 34, PANEL_H = 30, WELL_H = 26;               // the middle section's panel ends at 30; the wells at 26 (eq.h ENV_WH)
var FILTER_W = 138, AMP_W = 510;                     // the two boxes' widths
var FILTER_WX = [5], FILTER_WW = 128;                // the wells: eq.h FENV_X, FENV_WW
var AMP_WX = [5, 128, 251, 388], AMP_WW = 117;       // eq.h ampX(i), AMP_GW
var BOX_Y = [1, 13], BOX_H = 9.5, BOX_IN = 4, BOX_GAP = 3;   // the number boxes: rows, height, inset, gap

// each envelope's four parameters (attack, decay, sustain, release) and its sustain's kind (0 .. 1, or dB)
var FILTER_ENV = [["fea", "fed", "feh", "fer", 0]];
var AMP_ENV = [["ha", "hd", "hs", "hr", 1], ["ja", "jd", "js", "jr", 1], ["na", "nd", "ns", "nr", 1], ["aa", "ad", "as", "ar", 1]];
var LETTER = ["A", "D", "S", "R"];

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s;
    var w = mgraphics.text_measure(s)[0], xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c); mgraphics.move_to(xx, y); mgraphics.show_text(s);
}
// the strip's wells and envelopes, from its width
function amp() { var s = mgraphics.size; return s && s[0] > (FILTER_W + AMP_W) / 2; }
// a number box's place: k 0 A, 1 D, 2 S, 3 R
function boxW(ww) { return (ww - 2 * BOX_IN - BOX_GAP) / 2; }
function boxX(wx, ww, k) { return wx + BOX_IN + (k % 2) * (boxW(ww) + BOX_GAP); }

// 08b (user 12-08: what is typed must show in the box): the view leaves each box's inside unpainted, so the Live number
// box under it shows its own value (and what is being typed) on its own well-coloured ground; the view draws the frame
// and the letter over it. fillMinus: a rectangle filled around the holes, band by band.
function fillMinus(x, y, w, h, c, holes) {
    var ys = [y, y + h], i, j;
    for (i = 0; i < holes.length; i++) { var a = holes[i][1], b = holes[i][1] + holes[i][3]; if (a > y && a < y + h) ys.push(a); if (b > y && b < y + h) ys.push(b); }
    ys.sort(function (p, q) { return p - q; });
    for (j = 0; j + 1 < ys.length; j++) {
        var y0 = ys[j], y1 = ys[j + 1], xs = [];
        if (y1 - y0 < 1e-6) continue;
        for (i = 0; i < holes.length; i++) if (holes[i][1] <= y0 + 1e-6 && holes[i][1] + holes[i][3] >= y1 - 1e-6 && holes[i][0] < x + w && holes[i][0] + holes[i][2] > x) xs.push(holes[i]);
        xs.sort(function (p, q) { return p[0] - q[0]; });
        var cx = x;
        for (i = 0; i < xs.length; i++) { if (xs[i][0] > cx) rect(cx, y0, xs[i][0] - cx, y1 - y0, c); cx = Math.max(cx, xs[i][0] + xs[i][2]); }
        if (x + w > cx) rect(cx, y0, x + w - cx, y1 - y0, c);
    }
}
var HOLES = [];   // (the last paint's, for the view check)
function paint() {
    var a = amp(), W = a ? AMP_W : FILTER_W, WX = a ? AMP_WX : FILTER_WX, WW = a ? AMP_WW : FILTER_WW, E = a ? AMP_ENV : FILTER_ENV;
    var holes = [], e, k, bw = boxW(WW);
    for (e = 0; e < E.length; e++) for (k = 0; k < 4; k++) holes.push([boxX(WX[e], WW, k) + 0.6, BOX_Y[k >> 1] + 0.6, bw - 1.2, BOX_H - 1.2]);
    HOLES = holes;
    fillMinus(0, 0, W, H, C.bg, holes);
    fillMinus(0, 0, W, PANEL_H, C.panel, holes);
    if (!a) { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(0.4, 0); mgraphics.line_to(0.4, PANEL_H - 5); mgraphics.stroke(); }
    else { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(WX[3] - 10, 0); mgraphics.line_to(WX[3] - 10, PANEL_H - 5); mgraphics.stroke(); }
    for (e = 0; e < E.length; e++) {
        var wx = WX[e];
        fillMinus(wx, 0, WW, WELL_H, C.well, holes);
        for (k = 0; k < 4; k++) {
            var x = boxX(wx, WW, k), y = BOX_Y[k >> 1];
            frame(x, y, bw, BOX_H, C.track, 0.6);
            text(LETTER[k], x + 3, y + 7, 6, C.label, FONT, 0);
        }
    }
}

function onresize() { mgraphics.redraw(); }
