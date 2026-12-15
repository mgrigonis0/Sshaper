// sshaper.adsr.js - the A / D / S / R strip under an envelope display (build 08a, mockup v21; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). Two boxes use it:
//   FILTER page  138 x 34 at the device's (527, 135), under the FILTER envelope (sshaper.eq kind 1): one envelope
//   AMP page     552 x 46 at (96, 123) (15d), under the four envelopes (08c: a row more, the layers' cuts) (sshaper.eq kind 2): HARMONIC, INHARMONIC, NOISE, AMP
// Which one it is comes from its width (mgraphics.size). Each envelope's well runs on from the display above (its last
// 26 px), with four boxes in two rows:   [A  5 ms ] [D 300 ms]
//                                        [S  0 dB ] [R  80 ms]
// Every box is a real Live number box (tools/build_device.py), so a click selects it for clip and arrangement automation
// (user 12-07). 08b: the number box draws its own value (so typing shows, user 12-08); this view draws the rest.
//
// in:  the layer cuts' values (08c): hlc hhc hlcs hhcs, jlc ..., nlc ... <value> (the number boxes show their own)
// out: "p <h|j|n><l|h>cs <0|1>" (a 12 | 24 button: to the hidden slope parameter, which echoes back)

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; tools/build_device.py checks these and places the Live number boxes from them)
var H = 34, PANEL_H = 30, WELL_H = 26;               // FILTER: the middle section's panel ends at 30; the wells at 26 (eq.h ENV_WH)
var AMP_H = 46, AMP_WELL_H = 38;                     // AMP (08c): a row more (the cuts); the display above 12 px shorter
var FILTER_W = 138, AMP_W = 552;                     // the two boxes' widths
var FILTER_WX = [5], FILTER_WW = 128;                // the wells: eq.h FENV_X, FENV_WW
var AMP_WX = [5, 138.5, 272, 419.5], AMP_WW = 127.5;     // eq.h ampX(i), AMP_GW
var BOX_Y = [1, 13], BOX_H = 9.5, BOX_IN = 4, BOX_GAP = 3;   // the number boxes: rows, height, inset, gap
var AMP_BOX_Y = [1, 13], MASTER_BOX_Y = [13, 25];    // (08c) the layers' rows; the master's, level with the layers' S / R and cuts
var CUT_Y = 25, BTN_W = 8.4, BTN_GAP = 1;            // (08c, mockup v23) the cut row: a box, then the 12 and 24 buttons
var CUT_BW = 34.2;                                   // the cut box's width: a column (53) less the two buttons and gaps

// each envelope's four parameters (attack, decay, sustain, release) and its sustain's kind (0 .. 1, or dB)
var FILTER_ENV = [["fea", "fed", "feh", "fer", 0]];
var AMP_ENV = [["ha", "hd", "hs", "hr", 1], ["ja", "jd", "js", "jr", 1], ["na", "nd", "ns", "nr", 1], ["aa", "ad", "as", "ar", 1]];
var LETTER = ["A", "D", "S", "R"];
// (08c) each layer's cuts: low Hz, high Hz, low slope, high slope (0 = 12, 1 = 24 dB per octave); off at 20 Hz / 20 kHz
var CUTS = ["hlc", "hhc", "hlcs", "hhcs", "jlc", "jhc", "jlcs", "jhcs", "nlc", "nhc", "nlcs", "nhcs"];
var CUT_LO_OFF = 20, CUT_HI_OFF = 20000;
var P = { hlc: 20, hhc: 20000, hlcs: 0, hhcs: 0, jlc: 20, jhc: 20000, jlcs: 0, jhcs: 0, nlc: 20, nhc: 20000, nlcs: 0, nhcs: 0 };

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
// (08c) a cut's 12 | 24 button: layer l, c 0 low 1 high, q 0 "12" 1 "24"; its x (the pair ends on the column's right edge)
function btnX(l, c, q) { return boxX(AMP_WX[l], AMP_WW, c) + boxW(AMP_WW) - BTN_W * (2 - q) - (1 - q) * BTN_GAP; }
function cutOn(l, c) { var v = P[CUTS[4 * l + c]]; return c === 0 ? v > CUT_LO_OFF + 0.5 : v < CUT_HI_OFF - 0.5; }

// 08b (user 12-08: what is typed must show): the Live number boxes draw their own values; 08c: Live draws them in front
// of this view, see-through but for the number, so this view draws each box (its well, frame and letter) under them.
// 08c (mockup v23): under each layer's S and R its LO and HI cut (a Live number box in Hz, framed in the accent while
// the cut is on) and two buttons, 12 and 24 dB per octave, the chosen one filled (dimmer while the cut is off)
var HOLES = [];   // (each box's inside, for the view check: no value is drawn there)
function paint() {
    var a = amp(), W = a ? AMP_W : FILTER_W, WX = a ? AMP_WX : FILTER_WX, WW = a ? AMP_WW : FILTER_WW, E = a ? AMP_ENV : FILTER_ENV;
    var HH = a ? AMP_H : H, PH = HH - 4, WH = a ? AMP_WELL_H : WELL_H;
    var e, k, bw = boxW(WW);
    HOLES = [];
    rect(0, 0, W, HH, C.bg);
    rect(0, 0, W, PH, C.panel);
    if (!a) { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(0.4, 0); mgraphics.line_to(0.4, PH - 5); mgraphics.stroke(); }
    else { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(WX[3] - 10, 0); mgraphics.line_to(WX[3] - 10, PH - 5); mgraphics.stroke(); }
    for (e = 0; e < E.length; e++) {
        var wx = WX[e], rows = !a ? BOX_Y : (e < 3 ? AMP_BOX_Y : MASTER_BOX_Y);
        rect(wx, 0, WW, WH, C.well);
        for (k = 0; k < 4; k++) {
            var x = boxX(wx, WW, k), y = rows[k >> 1];
            HOLES.push([x + 0.6, y + 0.6, bw - 1.2, BOX_H - 1.2]);
            frame(x, y, bw, BOX_H, C.track, 0.6);
            text(LETTER[k], x + 3, y + 7, 6, C.label, FONT, 0);
        }
        if (!a || e > 2) continue;
        for (var c = 0; c < 2; c++) {
            var cx = boxX(wx, WW, c), on = cutOn(e, c), sel = Math.round(P[CUTS[4 * e + 2 + c]]) === 1 ? 1 : 0;
            HOLES.push([cx + 0.6, CUT_Y + 0.6, CUT_BW - 1.2, BOX_H - 1.2]);
            frame(cx, CUT_Y, CUT_BW, BOX_H, on ? C.accent : C.track, 0.6);
            text(c ? "HI" : "LO", cx + 3, CUT_Y + 7, 6, C.label, FONT, 0);
            for (var q = 0; q < 2; q++) {
                var bx = btnX(e, c, q);
                if (q === sel) { rect(bx, CUT_Y, BTN_W, BOX_H, C.accent, on ? 1 : 0.55); text(q ? "24" : "12", bx + BTN_W / 2, CUT_Y + 6.8, 5, C.bg, BOLD, 1); }
                else { frame(bx, CUT_Y, BTN_W, BOX_H, C.track, 0.6); text(q ? "24" : "12", bx + BTN_W / 2, CUT_Y + 6.8, 5, C.label, BOLD, 1); }
            }
        }
    }
}

// in: the cuts' values (08c): <name> <value>
function anything() {
    var v = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && v.length > 0 && P[name] !== v[0]) { P[name] = v[0]; mgraphics.redraw(); }
}

// a click on a 12 | 24 button (the AMP strip only; the number boxes in front take the other clicks)
function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    if (!amp() || y < CUT_Y - 1 || y > CUT_Y + BOX_H + 1) return;
    for (var l = 0; l < 3; l++) for (var c = 0; c < 2; c++) for (var q = 0; q < 2; q++) {
        var bx = btnX(l, c, q);
        if (x >= bx - 0.5 && x < bx + BTN_W + 0.5) {
            var n = CUTS[4 * l + 2 + c];
            if (Math.round(P[n]) !== q) outlet(0, "p", n, q);
            return;
        }
    }
}

function onresize() { mgraphics.redraw(); }
