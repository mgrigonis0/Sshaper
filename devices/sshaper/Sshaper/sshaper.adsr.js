// sshaper.adsr.js - the A / D / S / R strip under an envelope display (build 08a, mockup v21; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). Two boxes use it:
//   FILTER page  139 x 34 at the device's (513, 135) (24a), under the FILTER envelope (sshaper.eq kind 1): one envelope
//   AMP page     530 x 34 at (122, 135) (24a), under the four envelopes (sshaper.eq kind 2): HARMONIC, INHARMONIC, NOISE, AMP
//                (21a, user 12-16: the layers' cuts moved to the sound column's TONE; every pair on the same two rows)
// Which one it is comes from its width (mgraphics.size). Each envelope's well runs on from the display above (its last
// 26 px), with four boxes in two rows:   [A  5 ms ] [D 300 ms]
//                                        [S  0 dB ] [R  80 ms]
// Every box is a real Live number box (tools/build_device.py), so a click selects it for clip and arrangement automation
// (user 12-07). 08b: the number box draws its own value (so typing shows, user 12-08); this view draws the rest.
//
// in:  nothing (the number boxes show their own values)
// out: nothing (the number boxes in front take every click)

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
var H = 34, PANEL_H = 30, WELL_H = 27.6;             // the panel ends at 30 (device y 165), the dark page at 27.6 (162.6)
var AMP_H = 34, AMP_WELL_H = 27.6;                   // AMP (21a): as FILTER's (the cuts went to TONE)
var FILTER_W = 139, AMP_W = 530, PAGE_R = 2.4;       // the two boxes' widths; the panel right of the page
var AMP_X0 = 0.6;                                    // AMP's page starts here (FILTER's runs on from the EQ)
var FILTER_WX = [5.6], FILTER_WW = 126;                // the wells: eq.h FENV_X, FENV_WW
var AMP_WX = [5.6, 132.85, 260.1, 401.35], AMP_WW = 121.25;     // eq.h ampX(i), AMP_GW
var BOX_Y = [1.4, 13.8], BOX_H = 10.5, BOX_IN = 4, BOX_GAP = 3;   // the number boxes: rows, height, inset, gap
var AMP_BOX_Y = [1.4, 13.8], MASTER_BOX_Y = [1.4, 13.8];     // (21a, user 12-16: "uniformly") every pair on the same rows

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

// 08b (user 12-08: what is typed must show): the Live number boxes draw their own values; 08c: Live draws them in front
// of this view, see-through but for the number, so this view draws each box (its well, frame and letter) under them.
var HOLES = [];   // (each box's inside, for the view check: no value is drawn there)
function paint() {
    var a = amp(), W = a ? AMP_W : FILTER_W, WX = a ? AMP_WX : FILTER_WX, WW = a ? AMP_WW : FILTER_WW, E = a ? AMP_ENV : FILTER_ENV;
    var HH = a ? AMP_H : H, PH = HH - 4, WH = a ? AMP_WELL_H : WELL_H;
    var e, k, bw = boxW(WW);
    HOLES = [];
    rect(0, 0, W, HH, C.bg);
    rect(0, 0, W, PH, C.panel); rect(a ? AMP_X0 : 0, 0, W - PAGE_R - (a ? AMP_X0 : 0), WH, C.well);   // (one dark page)
    if (!a) { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(0.35, 0); mgraphics.line_to(0.35, WH - 3); mgraphics.stroke(); }
    else { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(WX[3] - 10, 0); mgraphics.line_to(WX[3] - 10, WH - 3); mgraphics.stroke();
        for (var q = 1; q < 3; q++) { mgraphics.move_to(WX[q] - 3, 0); mgraphics.line_to(WX[q] - 3, WH - 3); mgraphics.stroke(); } }   // (22a: the layers apart)
    for (e = 0; e < E.length; e++) {
        var wx = WX[e], rows = !a ? BOX_Y : (e < 3 ? AMP_BOX_Y : MASTER_BOX_Y);
        rect(wx, 0, WW, WH, C.well);
        for (k = 0; k < 4; k++) {
            var x = boxX(wx, WW, k), y = rows[k >> 1];
            HOLES.push([x + 0.6, y + 0.6, bw - 1.2, BOX_H - 1.2]);
            frame(x, y, bw, BOX_H, C.track, 0.6);
            text(LETTER[k], x + 3, y + 7.6, 6, C.label, FONT, 0);
        }
    }
}

function anything() { }   // (nothing comes in; any message is ignored)
function onresize() { mgraphics.redraw(); }
