// sshaper.sound.js - the sound column (build 15c, the redesign, user 12-15, mockup redesign_v4; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 222 x 169 at the
// device's (648, 0), on every page: the left panel's right end (x 0 .. 4), the gap, the right panel (x 8 .. 218):
//   | TONE     | FOLLOW     | MOTION | VOICE   | OUT       |  L|R
//   HARMONIC    INHARMONIC   DEPTH    DRIFT     TRANSPOSE
//   INHARMONIC  NOISE        SPEED    WIDTH
//   NOISE       NOTE [A2 v]  SYNC     SHIMMER   GAIN
// Five columns of 38 (SX0 + SCW * i), three rows of 45.67 (SY0 + SCH * r), each knob centred in its cell; the titles
// centred on their column's knobs (user 12-15 14:30), the accent bars on the dividers; OUT TRANSPOSE, RATE (15d), GAIN.
// The output meter (L | R) after OUT, at the knob-to-divider gap; its clip mark between the titles and the columns.
// Every knob is the RULEBOOK knob standard: Live's Vertical dial (ring r 12.2, 0.75 under its 30 x 36 box's top, the
// number 17.3 under the centre), a see-through live.dial over each (tools/build_device.py places them from KN, KX, KY);
// this view draws the knob, its word and its value from what Live echoes. The two meters are live.meter~s over the
// wells drawn here (their box from MET_X, MET_Y0, MET_Y1). NOTE (FOLLOW's anchor) is a box: the Live button over it
// opens sshaper.anchor.js's menu.
//
// in:  harm, inh, noise <dB>, finh, fnoise <%>, anchor <midi>, mamt <%>, rate <x>, sync <%>, drift <ct>, width <%>,
//      shim <ct>, pitch <st>, gain <dB>, lrate <x> (15d)
// out: none (the Live controls send their own values)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#6a6b6d"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates = the device's minus 648; tools/build_device.py checks W, H and places the Live
// controls from these)
var W = 222, H = 169;
var BOX_X = 648, BOX_Y = 0;
var P2_X = 8, P2_W = 210, P_Y = 4, P_H = 161;                     // the right panel (device 656 .. 866, y 4 .. 165)
var SX0 = 13, SCW = 38, SY0 = 23, SCH = 137 / 3;                  // the grid (device x 661 + 38 i)
var TITLES = ["TONE", "FOLLOW", "MOTION", "VOICE", "OUT"];
var TITLE_Y = 18, BAR_Y = 9.5, BAR_H = 10, DIV_Y1 = 158;
// the knobs: parameter, column, row (15d, mockup v5: OUT TRANSPOSE, RATE, GAIN, one a row)
var KN = ["harm", "inh", "noise", "finh", "fnoise", "mamt", "rate", "sync", "drift", "width", "shim", "pitch", "lrate", "gain"];
var KT = ["HARMONIC", "INHARMONIC", "NOISE", "INHARMONIC", "NOISE", "DEPTH", "SPEED", "SYNC", "DRIFT", "WIDTH", "SHIMMER", "TRANSPOSE", "RATE", "GAIN"];
var KC = [0, 0, 0, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4];
var KR = [0, 1, 2, 0, 1, 0, 1, 2, 0, 1, 2, 0, 1, 2];
// Live's Vertical dial (RULEBOOK): the ring's centre 21 under the cell's top, r 12.2, 0.75 under the box's top
var RING_R = 12.2, RING_DY = 21, LABEL_DY = 6, VALUE_DY = 39.3;
var DIAL_W = 30, DIAL_H = 36, DIAL_TOP = 0.75;
var KX = [], KY = [];                                              // each dial's box (build_device.py reads them)
for (var i = 0; i < KN.length; i++) { KX.push(cx(KC[i]) - DIAL_W / 2); KY.push(cy(KR[i]) + RING_DY - RING_R - DIAL_TOP); }
// NOTE: FOLLOW's third cell, a menu box (the Live button over it: ANCHOR_X .. ANCHOR_H)
var ANCHOR_W = 30, ANCHOR_H = 12;
var ANCHOR_X = 55, ANCHOR_Y = 130.33;                             // (cx(1) - ANCHOR_W / 2, cy(2) + 16: check_view.js)
// the meter: two bars 4 wide, 1 apart, after OUT's knobs at the knob-to-divider gap (5); full height, 0 dB at the gap
// between the titles and the columns (the clip mark)
var MET_X = 202.6, MET_W = 4, MET_GAP = 1, MET_TOP = 9.5, MET_Y0 = 22, MET_Y1 = 158;   // (cx(4) + RING_R + 1.4 + 5; BAR_Y; SY0 - 1; DIV_Y1: check_view.js)
// each one's range, its normal value (the arc runs from there) and its taper (Live's: value = lo + (hi - lo) * place ^ EXP)
var RANGE = { harm: [-24, 12, 0], inh: [-24, 12, 0], noise: [-24, 12, 0], finh: [5, 100, 5], fnoise: [5, 100, 5],
              mamt: [0, 200, 0], rate: [0.35, 2.8, 0.35], sync: [0, 100, 0], drift: [0, 50, 0], width: [0, 100, 0],
              shim: [0, 50, 0], pitch: [-48, 48, 0], gain: [-70, 18, 0], lrate: [0.0625, 16, 1] };
var GAIN_LO = -70, GAIN_EXP = 0.5656, RATE_EXP = 1.914, DRIFT_EXP = 1.7565, SHIM_EXP = 2.3219;
var LRATE_EXP = 4.0875;   // (15d) RATE 1/16 .. 16 x (user 12-15 20:29), 1.00x at the middle: (1 - 1/16) / (16 - 1/16) = 0.5 ^ LRATE_EXP   // (tools/build_device.py)
var TAPER = { rate: RATE_EXP, gain: GAIN_EXP, drift: DRIFT_EXP, shim: SHIM_EXP, lrate: LRATE_EXP };

var P = { harm: 0, inh: 0, noise: 0, finh: 100, fnoise: 100, anchor: 45, mamt: 100, rate: 1, sync: 0, drift: 0, width: 0, shim: 0, pitch: 0, gain: 0, lrate: 1 };
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];

function cx(c) { return SX0 + SCW * (c + 0.5); }
function cy(r) { return SY0 + SCH * r; }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw, a) { col(c, a); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function measure(s, size, face) { mgraphics.select_font_face(face); mgraphics.set_font_size(size); return mgraphics.text_measure("" + s)[0]; }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s;
    var w = mgraphics.text_measure(s)[0];
    col(c); mgraphics.move_to(align === 1 ? x - w / 2 : (align === 2 ? x - w : x), y); mgraphics.show_text(s);
}
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }
function place(k, v) {
    var r = RANGE[k], f = (clamp(v, r[0], r[1]) - r[0]) / (r[1] - r[0]);
    return TAPER.hasOwnProperty(k) ? Math.pow(f, 1 / TAPER[k]) : f;
}
// a value as the mockup reads it
function fmt(k, v) {
    if (k === "harm" || k === "inh" || k === "noise") return v.toFixed(1) + " dB";
    if (k === "gain") return v <= GAIN_LO ? "-inf dB" : v.toFixed(1) + " dB";
    if (k === "rate" || k === "lrate") return v.toFixed(2) + " x";
    if (k === "drift" || k === "shim") return v.toFixed(1) + " ct";
    if (k === "pitch") return v.toFixed(1) + " st";
    return Math.round(v) + " %";
}
// one size for the titles: the longest fits its column, 11 px to spare (the bar and the margins)
function titleSize() {
    var s = 7.5, w = 0;
    for (;;) {
        w = 0;
        for (var i = 0; i < TITLES.length; i++) w = Math.max(w, measure(TITLES[i], s, BOLD));
        if (w <= SCW - 11 || s <= 5) return s;
        s -= 0.1;
    }
}
function ring(x, y, r, v, z) {
    var a0 = Math.PI * 0.75, a1 = Math.PI * 2.25, av = a0 + (a1 - a0) * v, az = a0 + (a1 - a0) * z;
    col(C.track); mgraphics.set_line_width(2.8); mgraphics.new_path(); mgraphics.arc(x, y, r, a0, a1); mgraphics.stroke();
    if (Math.abs(av - az) > 0.01) { col(C.accent); mgraphics.new_path(); mgraphics.arc(x, y, r, Math.min(av, az), Math.max(av, az)); mgraphics.stroke(); }
    line(x + Math.cos(av) * r * 0.3, y + Math.sin(av) * r * 0.3, x + Math.cos(av) * r, y + Math.sin(av) * r, C.text, 1.5);
}
function knob(i) {
    var k = KN[i], x = cx(KC[i]), t = cy(KR[i]), r = RANGE[k];
    text(KT[i], x, t + LABEL_DY, 4.8, C.label, FONT, 1);
    ring(x, t + RING_DY, RING_R, place(k, P[k]), place(k, r[2]));
    text(fmt(k, P[k]), x, t + VALUE_DY, 5.6, C.text, MONO, 1);
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, P_Y, 4, P_H, C.panel);            // (the left panel's right end: it runs on from the pages' views)
    rect(P2_X, P_Y, P2_W, P_H, C.panel);
    var ts = titleSize();
    for (var c = 0; c < TITLES.length; c++) {
        var dx = SX0 + SCW * c;
        rect(dx - 1.5, BAR_Y, 2, BAR_H, C.accent);
        text(TITLES[c], cx(c), TITLE_Y, ts, C.text, BOLD, 1);
        if (c > 0) line(dx - 0.5, SY0 + 2, dx - 0.5, DIV_Y1, C.divider, 0.8);
    }
    for (var i = 0; i < KN.length; i++) knob(i);
    // NOTE: the anchor, a menu box (its arrow at the right)
    text("NOTE", cx(1), cy(2) + 7, 4.8, C.label, FONT, 1);
    rect(ANCHOR_X, ANCHOR_Y, ANCHOR_W, ANCHOR_H, C.well); frame(ANCHOR_X, ANCHOR_Y, ANCHOR_W, ANCHOR_H, C.track, 0.8);
    text(noteName(P.anchor), ANCHOR_X + 3, ANCHOR_Y + 8.5, 6, C.label, MONO, 0);
    col(C.label); mgraphics.move_to(ANCHOR_X + ANCHOR_W - 7, ANCHOR_Y + 5); mgraphics.line_to(ANCHOR_X + ANCHOR_W - 3, ANCHOR_Y + 5);
    mgraphics.line_to(ANCHOR_X + ANCHOR_W - 5, ANCHOR_Y + 7.5); mgraphics.close_path(); mgraphics.fill();
    // the meter's wells (the live.meter~s cover them from MET_Y0 down) and the clip mark
    for (var m = 0; m < 2; m++) rect(MET_X + m * (MET_W + MET_GAP), MET_TOP, MET_W, MET_Y1 - MET_TOP, C.well);
    rect(MET_X - 1, MET_Y0 - 0.4, 2 * MET_W + MET_GAP + 2, 0.8, C.label);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
