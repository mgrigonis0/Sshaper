// sshaper.tone.js - the TONE column (build 11a, mockup tone_panel_proposal_v3, agreed 12-11; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 118 x 142 at the
// device's (547, 27), right of the lines, on the SEQUENCE page:
//   TONE                LEVEL     FOLLOW A2 v                  one row a layer: its LEVEL, its FOLLOW (the anchor in the
//     HARM.             [ 0.0 dB] follows the note             caption; a click on it opens the menu, sshaper.anchor.js)
//     INHARM.           [ 0.0 dB] [100 %]
//     NOISE             [-6.0 dB] [ 60 %]
//   MOVEMENT
//     DEPTH  [   164 %   ]                                     (the Live parameter "Move Amount", 0 .. 200 %)
//     SPEED  [   1.00x   ]
//     SYNC   [    61 %   ]                                     (11a: global and live)
//   VOICE               DRIFT     WIDTH
//     SPREAD            [ 3 ct ]  [ 50 %]                      (11a, user 12-11)
//   GAIN                a vertical slider at the right; its word on TONE's line, its value on the captions' line, its
//                       track from the first row's top to the last row's bottom (RULEBOOK: the box is used, edges line up)
// The tilt is gone (user 12-10: "tilt just doesnt exist anymore"). A slider shows its place as a fill and a tick at its
// bottom edge, off the numbers; a slider with a normal value (the levels at 0 dB, DEPTH at 100 %, SPEED at 1.00x) fills
// from there and draws a faint line there; the units are dimmed.
// Every slider is a real Live control laid over this view, see-through (tools/build_device.py places them from SLN, SLX,
// SLY, SLW and SH), so a click selects it for clip and arrangement automation (user 12-07); this view only draws them,
// from the values Live echoes.
//
// in:  harm, inh, noise <dB>, finh, fnoise <%>, anchor <midi>, mamt <%>, rate <x>, sync <%>, drift <ct>, width <%>, gain <dB>
// out: none (the Live controls send their own values)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", LIGHT = "Ableton Sans Light", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), unit: hex("#8a8b8c"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; tools/build_device.py checks W, H and places the Live controls from these).
// The rows share the height from 4 to 134 (the panel ends at 138): three headers of 10, two caption lines of 6, gaps of 2
// between rows and groups, seven rows of 76 / 7.
var W = 118, H = 142;
var LX = 4, SX = 31, SXE = 93, COL2 = 63.5, HALF = 29.5, SH = 10.86;
var HEAD_Y = [4, 58.57, 107.14];                                  // TONE, MOVEMENT, VOICE (tops; 10 tall)
var CAP_Y = [14, 117.14];                                         // the caption lines (tops; 6 tall)
var ROW_Y = [20, 32.86, 45.71, 68.57, 81.43, 94.29, 123.14];      // HARM., INHARM., NOISE, DEPTH, SPEED, SYNC, SPREAD
// the sliders: their parameter, row, x, width (build_device.py reads SLN, SLX, SLY, SLW)
var SLN = ["harm", "inh", "finh", "noise", "fnoise", "mamt", "rate", "sync", "drift", "width"];
var SLX = [31, 31, 63.5, 31, 63.5, 31, 31, 31, 31, 63.5];
var SLY = [20, 32.86, 32.86, 45.71, 45.71, 68.57, 81.43, 94.29, 123.14, 123.14];
var SLW = [29.5, 29.5, 29.5, 29.5, 29.5, 62, 62, 62, 29.5, 29.5];
// each one's range and its normal value (null: fills from the left)
var RANGE = { harm: [-24, 12, 0], inh: [-24, 12, 0], noise: [-24, 12, 0], finh: [5, 100, null], fnoise: [5, 100, null],
              mamt: [0, 200, 100], rate: [0.35, 2.8, 1], sync: [0, 70, null], drift: [0, 10, null], width: [0, 100, null] };
var ANCHOR_X = 83, ANCHOR_Y = 13.5, ANCHOR_W = 10, ANCHOR_H = 7;  // "A2 v" in FOLLOW's caption (the Live button over it)
var GX = 100, GW = 13, GY0 = 20, GY1 = 134;                       // GAIN's track: the first row's top to the last row's bottom
var GAIN_LO = -70, GAIN_HI = 18, GAIN_EXP = 0.5;                  // its Live parameter (-70 = off); the slider's taper
var RATE_EXP = 1.914;                                             // SPEED's taper (08b; tools/build_device.py RATE_EXP)

var P = { harm: 0, inh: 0, noise: 0, finh: 100, fnoise: 100, anchor: 45, mamt: 100, rate: 1, sync: 0, drift: 0, width: 0, gain: 0 };
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw, a) { col(c, a); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function measure(s, size, face) { mgraphics.select_font_face(face); mgraphics.set_font_size(size); return mgraphics.text_measure("" + s)[0]; }
function text(s, x, y, size, c, face, align, sp) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = mgraphics.text_measure(s)[0] + sp * Math.max(0, s.length - 1), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }
// a value's number and its unit (drawn dimmer)
function fmt(k, v) {
    if (k === "harm" || k === "inh" || k === "noise") return [(Math.round(v * 10) / 10).toFixed(1), " dB"];
    if (k === "rate") return [(Math.round(v * 100) / 100).toFixed(2), "x"];   // (08b: a rate, right = faster)
    if (k === "drift") return [(Math.round(v * 10) / 10).toFixed(1), " ct"];
    return ["" + Math.round(v), " %"];
}
function head(name, top) {
    var y = top + 7.6;
    rect(4, y - 6.5, 1.6, 7, C.accent);
    text(name, 7.6, y, 6.8, C.text, FONT, 0, 0.25);
    var w = measure(name, 6.8, FONT) + 0.25 * (name.length - 1);
    line(7.6 + w + 4, y - 2.5, SXE, y - 2.5, C.divider, 0.8);
}
function caption(s, x, w, top, c) { text(s, x + w / 2, top + 5, 4.2, c || C.dim, FONT, 1); }
function rowName(s, top) { text(s, LX, top + SH / 2 + 2.1, 5.6, C.label, LIGHT, 0, 0.1); }
// a slider's place 0 .. 1 for a value (SPEED: Live's taper, value = lo + (hi - lo) * place ^ RATE_EXP)
function place(k, v) {
    var r = RANGE[k], f = (clamp(v, r[0], r[1]) - r[0]) / (r[1] - r[0]);
    return k === "rate" ? Math.pow(f, 1 / RATE_EXP) : f;
}
function slider(i) {
    var k = SLN[i], x = SLX[i], y = SLY[i], w = SLW[i], r = RANGE[k], v = clamp(P[k], r[0], r[1]);
    var e = x + w * place(k, v), m = r[2] === null ? x : x + w * place(k, r[2]);
    rect(x, y, w, SH, C.well);
    frame(x, y, w, SH, C.track, 0.6);
    if (Math.abs(e - m) > 0.3) rect(Math.min(m, e), y + 0.5, Math.abs(e - m), SH - 1, C.accent, 0.38);
    if (r[2] !== null) line(m, y + 0.6, m, y + SH - 0.6, C.track, 0.6);          // the normal value, faintly
    rect(clamp(e - 0.7, x, x + w - 1.4), y + SH - 2.2, 1.4, 2.2, C.text);        // the place: a tick at the bottom edge
    var t = fmt(k, v), size = 5.8, wn = measure(t[0], size, MONO), wu = measure(t[1], 4.6, MONO), x0 = x + w / 2 - (wn + wu) / 2;
    text(t[0], x0, y + SH / 2 + 2, size, C.text, MONO, 0);
    text(t[1], x0 + wn, y + SH / 2 + 2, 4.6, C.unit, MONO, 0);
}
// GAIN: the slider's place for a value (Live's taper: value = lo + (hi - lo) * place ^ GAIN_EXP)
function gainPlace(db) { return Math.pow(clamp((db - GAIN_LO) / (GAIN_HI - GAIN_LO), 0, 1), 1 / GAIN_EXP); }
function gainY(db) { return GY1 - (GY1 - GY0) * gainPlace(db); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, H - 4, C.panel);   // (the middle section's panel: it ends 4 px above the device's bottom)
    line(0.4, 0, 0.4, 133, C.divider, 0.8);
    head("TONE", HEAD_Y[0]);
    caption("LEVEL", SX, HALF, CAP_Y[0]);
    text("FOLLOW", COL2 + 0.5, CAP_Y[0] + 5, 4.2, C.dim, FONT, 0);
    // the anchor: "A2 v" in the accent, a click opens the menu (08b; the Live button lies over ANCHOR_X .. its W)
    text(noteName(P.anchor), ANCHOR_X + 0.3, CAP_Y[0] + 5, 4.8, C.accent, MONO, 0);
    col(C.accent); mgraphics.set_line_width(0.6);
    mgraphics.move_to(ANCHOR_X + ANCHOR_W - 3.6, CAP_Y[0] + 2.4); mgraphics.line_to(ANCHOR_X + ANCHOR_W - 2.3, CAP_Y[0] + 3.8);
    mgraphics.line_to(ANCHOR_X + ANCHOR_W - 1, CAP_Y[0] + 2.4); mgraphics.stroke();
    rowName("HARM.", ROW_Y[0]); rowName("INHARM.", ROW_Y[1]); rowName("NOISE", ROW_Y[2]);
    text("follows", COL2 + HALF / 2, ROW_Y[0] + 4.6, 4.2, C.dim, FONT, 1);   // (the harmonics always follow the note)
    text("the note", COL2 + HALF / 2, ROW_Y[0] + 9.2, 4.2, C.dim, FONT, 1);
    head("MOVEMENT", HEAD_Y[1]);
    rowName("DEPTH", ROW_Y[3]); rowName("SPEED", ROW_Y[4]); rowName("SYNC", ROW_Y[5]);
    head("VOICE", HEAD_Y[2]);
    caption("DRIFT", SX, HALF, CAP_Y[1]); caption("WIDTH", COL2, HALF, CAP_Y[1]);
    rowName("SPREAD", ROW_Y[6]);
    for (var i = 0; i < SLN.length; i++) slider(i);
    // GAIN: apart, behind a dim line, in the accent
    line(GX - 4, 2, GX - 4, 133, C.divider, 0.8);
    text("GAIN", GX + GW / 2, HEAD_Y[0] + 7.6, 5.6, C.accent, FONT, 1, 0.2);   // (on TONE's line)
    var g = clamp(P.gain, GAIN_LO, GAIN_HI), ey = gainY(g);
    text(g <= GAIN_LO ? "-inf" : (Math.round(g * 10) / 10).toFixed(1), GX + GW / 2, CAP_Y[0] + 5, 5.4, C.text, MONO, 1);   // (on the captions' line)
    rect(GX, GY0, GW, GY1 - GY0, C.well);
    col(C.accent); mgraphics.set_line_width(0.8); mgraphics.rectangle(GX + 0.4, GY0, GW - 0.8, GY1 - GY0); mgraphics.stroke();
    if (GY1 - ey > 1) rect(GX + 1.2, ey, GW - 2.4, GY1 - ey - 0.8, C.accent, 0.55);
    var T = [0, -12, -24];
    for (var t = 0; t < 3; t++) line(GX + GW - 3, gainY(T[t]), GX + GW - 1, gainY(T[t]), C.text, 0.6, 0.6);
    line(GX, ey, GX + GW, ey, C.text, 1.6);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
