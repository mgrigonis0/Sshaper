// sshaper.adsr.js - the A / D / S / R strip under an envelope display (build 08a, mockup v21; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). Two boxes use it:
//   FILTER page  138 x 34 at the device's (527, 135), under the FILTER envelope (sshaper.eq kind 1): one envelope
//   AMP page     510 x 34 at (155, 135), under the four envelopes (sshaper.eq kind 2): HARMONIC, INHARMONIC, NOISE, AMP
// Which one it is comes from its width (mgraphics.size). Each envelope's well runs on from the display above (its last
// 26 px), with four boxes in two rows:   [A  5 ms ] [D 300 ms]
//                                        [S  0 dB ] [R  80 ms]
// Every box is a real Live number box laid over this view, see-through (tools/build_device.py), so a click selects it
// for clip and arrangement automation (user 12-07); this view only draws them, from the values Live echoes.
//
// in:  fea, fed, feh, fer, aa, ad, as, ar, ha .. hr, ja .. jr, na .. nr (ms; dB; feh 0 .. 1)
// out: none (the Live number boxes send their own values)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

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

var P = { fea: 5, fed: 600, feh: 0.85, fer: 200, aa: 5, ad: 300, as: 0, ar: 80,
          ha: 0, hd: 300, hs: 0, hr: 2000, ja: 0, jd: 300, js: 0, jr: 2000, na: 0, nd: 300, ns: 0, nr: 2000 };   // (08b defaults)

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s;
    var w = mgraphics.text_measure(s)[0], xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c); mgraphics.move_to(xx, y); mgraphics.show_text(s);
}
function ms(v) { return v < 1000 ? Math.round(v) + " ms" : (Math.round(v / 10) / 100).toFixed(2) + " s"; }
function fmt(k, v, db) {
    if (k !== 2) return ms(v);
    if (!db) return Math.round(v * 100) + " %";
    return v <= -60 ? "off" : (Math.round(v * 10) / 10).toFixed(1) + " dB";
}
// the strip's wells and envelopes, from its width
function amp() { var s = mgraphics.size; return s && s[0] > (FILTER_W + AMP_W) / 2; }
// a number box's place: k 0 A, 1 D, 2 S, 3 R
function boxW(ww) { return (ww - 2 * BOX_IN - BOX_GAP) / 2; }
function boxX(wx, ww, k) { return wx + BOX_IN + (k % 2) * (boxW(ww) + BOX_GAP); }

function paint() {
    var a = amp(), W = a ? AMP_W : FILTER_W, WX = a ? AMP_WX : FILTER_WX, WW = a ? AMP_WW : FILTER_WW, E = a ? AMP_ENV : FILTER_ENV;
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    if (!a) { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(0.4, 0); mgraphics.line_to(0.4, PANEL_H - 5); mgraphics.stroke(); }
    else { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(WX[3] - 10, 0); mgraphics.line_to(WX[3] - 10, PANEL_H - 5); mgraphics.stroke(); }
    for (var e = 0; e < E.length; e++) {
        var wx = WX[e], bw = boxW(WW);
        rect(wx, 0, WW, WELL_H, C.well);
        for (var k = 0; k < 4; k++) {
            var x = boxX(wx, WW, k), y = BOX_Y[k >> 1], v = P[E[e][k]];
            frame(x, y, bw, BOX_H, C.track, 0.6);
            text(LETTER[k], x + 3, y + 7, 6, C.label, FONT, 0);
            text(fmt(k, v, E[e][4]), x + bw - 3, y + 7, 6, C.text, MONO, 2);
        }
    }
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function onresize() { mgraphics.redraw(); }
