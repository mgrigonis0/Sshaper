// sshaper.tone.js - the TONE column (build 11b, mockup sequence_page_11b_v2, agreed 12-11; 12d: mockup lanes_page_v6;
// 12f: tone_tidy_v7, user 12-12: the second titles spaced as the first, every number one decimal and ending on one
// line with the units in their own column, NOTE's note as a number, GAIN's 0 dB at the levels' two-thirds; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 148 x 142 at the
// device's (567, 27), right of the lines, on the SEQUENCE page. Two columns, one slider a row, the name inside on the
// left and the value on the right (user 12-11: "everything is a little too small"; no two sliders side by side in a
// row, 10 px apart: "the second column ... covered with first column hitboxes"):
//   TONE ------------            MOVEMENT --------       (12d: drawn by sshaper.header.js, on the wheels' title baseline)
//   [HARMONIC     0.0 dB]        [DEPTH      164 %]       (DEPTH: the Live parameter "Move Amount", 0 .. 200 %)
//   [INHARM.      0.0 dB]        [SPEED      1.00x]       (12d: the first row at this box's top = the lanes' wells, y 27)
//   [NOISE       -6.0 dB]        [SYNC        61 %]
//   FOLLOW ----------            VOICE -----------
//   [INHARM.      100 %]         [DRIFT     3.0 ct]
//   [NOISE         60 %]         [WIDTH       50 %]
//   [NOTE          A2 v]         [SHIMMER  8.0 ct]       (12d: the anchor a row of FOLLOW, a click opens the menu)
//   ---------------------------------------------
//   [PITCH        0.0 st]        [GAIN      0.0 dB]       (12d: the last row, ending on the lanes' bottom, y 160; 12h,
//                                                         user 12-13 14:01: PITCH -48 .. +48 st on the left, GAIN right)
// The EQ's FOLLOW stays on the FILTER page (user 12-11: "I dont want eq elements moved into the main page").
// A slider shows its place as a fill and a tick at its bottom edge; a slider with a normal value (the levels at 0 dB,
// DEPTH at 100 %, SPEED at 1.00x, GAIN at 0 dB) fills from there and draws a faint line there; the units are dimmed.
// Every slider is a real Live control laid over this view, see-through (tools/build_device.py places them from SLN, SLX,
// SLY, SLW and SH), so a click selects it for clip and arrangement automation (user 12-07); this view only draws them,
// from the values Live echoes.
//
// in:  harm, inh, noise <dB>, finh, fnoise <%>, anchor <midi>, mamt <%>, rate <x>, sync <%>, drift <ct>, width <%>, gain <dB>, shim <ct>,
//      pitch <st>
// out: none (the Live controls send their own values)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", LIGHT = "Ableton Sans Light", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), unit: hex("#8a8b8c"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; tools/build_device.py checks W, H and places the Live controls from these).
// 12d (RULEBOOK "Alignment across panels"): the first row at 0 (the lanes' wells' top, device y 27), three rows, the
// second titles, three rows, a divider, GAIN ending at 133 (the AMP lane's bottom, device y 160); the panel ends at 138.
// 12f: the second titles' bars 7 under the rows above and 6 over the rows below, as the header's titles (7 under the
// panel's top, 6 over the first rows); rows 14 (were 15).
var W = 148, H = 142;
var CX = [5, 78.5], CW = 64.5, FULL_W = 138;                       // the columns' x, their width, GAIN's width
var SH = 14, GAP = 1.5;
var HEAD_Y = [-8, 60];                                             // the titles' baselines (the first: sshaper.header.js, device y 19)
var ROW_Y = [0, 15.5, 31, 68, 83.5, 99, 119];                     // the rows (tops); GAIN's the last
// the sliders: their parameter, x, y, width (build_device.py reads SLN, SLX, SLY, SLW)
var SLN = ["harm", "inh", "noise", "finh", "fnoise", "mamt", "rate", "sync", "drift", "width", "shim", "gain", "pitch"];
var SLT = ["HARMONIC", "INHARM.", "NOISE", "INHARM.", "NOISE", "DEPTH", "SPEED", "SYNC", "DRIFT", "WIDTH", "SHIMMER", "GAIN", "PITCH"];
var SLX = [5, 5, 5, 5, 5, 78.5, 78.5, 78.5, 78.5, 78.5, 78.5, 78.5, 5];   // (12h: GAIN right, PITCH left)
var SLY = [0, 15.5, 31, 68, 83.5, 0, 15.5, 31, 68, 83.5, 99, 119, 119];
var SLW = [64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5];
// each one's range and its normal value (null: fills from the left)
var RANGE = { harm: [-24, 12, 0], inh: [-24, 12, 0], noise: [-24, 12, 0], finh: [5, 100, null], fnoise: [5, 100, null],
              mamt: [0, 200, 100], rate: [0.35, 2.8, 1], sync: [0, 100, null], drift: [0, 50, null], width: [0, 100, null],
              gain: [-70, 18, 0], shim: [0, 50, null], pitch: [-48, 48, 0] };
var ANCHOR_X = 5, ANCHOR_Y = 99, ANCHOR_W = 64.5, ANCHOR_H = 14;   // 12d: FOLLOW's NOTE row (the Live button over it)
var GAIN_LO = -70, GAIN_HI = 18, GAIN_EXP = 0.5656;  // (12f: 0 dB at 2/3, as HARMONIC's)                   // GAIN's Live parameter (-70 = off); the slider's taper
var DRIFT_EXP = 1.7565, SHIM_EXP = 2.3219;                         // (12h) DRIFT's and SHIMMER's tapers (tools/build_device.py)
var RATE_EXP = 1.914;                                              // SPEED's taper (08b; tools/build_device.py RATE_EXP)

var P = { harm: 0, inh: 0, noise: 0, finh: 100, fnoise: 100, anchor: 45, mamt: 100, rate: 1, sync: 0, drift: 0, width: 0, gain: 0, shim: 0, pitch: 0 };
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
    var one = (Math.round(v * 10) / 10).toFixed(1);   // (every number one decimal)
    if (k === "harm" || k === "inh" || k === "noise") return [one, "dB"];
    if (k === "gain") return v <= GAIN_LO ? ["-inf", "dB"] : [one, "dB"];
    if (k === "rate") return [one, "x"];   // (08b: a rate, right = faster)
    if (k === "drift" || k === "shim") return [one, "ct"];
    if (k === "pitch") return [one, "st"];
    return [one, "%"];
}
// a section's title, as the wheels' (draw.h title: a 2 x 10 bar, 7.5 bold, 1.2 spacing; y its baseline)
function head(name, x, y) {
    rect(x, y - 8, 2, 10, C.accent);
    text(name, x + 6, y, 7.5, C.text, BOLD, 0, 1.2);
    var w = measure(name, 7.5, BOLD) + 1.2 * (name.length - 1);
    line(x + 6 + w + 4, y - 3, x + CW, y - 3, C.divider, 0.8);
}
// a slider's place 0 .. 1 for a value (SPEED, GAIN, 12h DRIFT and SHIMMER: Live's taper, value = lo + (hi - lo) * place ^ EXP)
var TAPER = { rate: RATE_EXP, gain: GAIN_EXP, drift: DRIFT_EXP, shim: SHIM_EXP };
function place(k, v) {
    var r = RANGE[k], f = (clamp(v, r[0], r[1]) - r[0]) / (r[1] - r[0]);
    return TAPER.hasOwnProperty(k) ? Math.pow(f, 1 / TAPER[k]) : f;
}
// where a row's number ends: the units' own column at the right (as wide as the widest unit, "dB")
var UNIT_GAP = 1.2;
function numEnd(x, w) { return x + w - 2.6 - measure("dB", 4.8, MONO) - UNIT_GAP; }
function slider(i) {
    var k = SLN[i], x = SLX[i], y = SLY[i], w = SLW[i], r = RANGE[k], v = clamp(P[k], r[0], r[1]);
    var e = x + w * place(k, v), m = r[2] === null ? x : x + w * place(k, r[2]);
    rect(x, y, w, SH, C.well);
    frame(x, y, w, SH, C.track, 0.6);
    if (Math.abs(e - m) > 0.3) rect(Math.min(m, e), y + 0.5, Math.abs(e - m), SH - 1, C.accent, 0.38);
    if (r[2] !== null) { line(m, y + 0.6, m, y + 3, C.track, 0.8); line(m, y + SH - 3, m, y + SH - 0.6, C.track, 0.8); }   // the normal value: two small ticks, off the text
    rect(clamp(e - 0.7, x, x + w - 1.4), y + SH - 2.6, 1.4, 2.6, C.text);        // the place: a tick at the bottom edge
    text(SLT[i], x + 2.6, y + SH / 2 + 2.3, 6.4, C.label, LIGHT, 0);
    var t = fmt(k, v), nx = numEnd(x, w);
    text(t[0], nx, y + SH / 2 + 2.3, 6.4, C.text, MONO, 2);   // (the numbers end on one line, the units after it)
    text(t[1], nx + UNIT_GAP, y + SH / 2 + 2.3, 4.8, C.unit, MONO, 0);
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, H - 4, C.panel);   // (the middle section's panel: it ends 4 px above the device's bottom; it runs on
                                     // from the header's, whose TONE / MOVEMENT titles and dividers carry on here)
    line(0.4, 0, 0.4, ROW_Y[6] + SH, C.divider, 0.8);
    line((CX[0] + CW + CX[1]) / 2, 0, (CX[0] + CW + CX[1]) / 2, ROW_Y[5] + SH, C.divider, 0.8);
    line(CX[0], ROW_Y[6] - 2.5, CX[0] + FULL_W, ROW_Y[6] - 2.5, C.divider, 0.8);   // (PITCH's and GAIN's row under it)
    head("FOLLOW", CX[0], HEAD_Y[1]); head("VOICE", CX[1], HEAD_Y[1]);
    // the anchor (12d): FOLLOW's NOTE row, its note and arrow in the accent at the right; a click opens the menu (the Live
    // button over it)
    var ay = ANCHOR_Y + SH / 2 + 2.3, an = noteName(P.anchor), ax = ANCHOR_X + ANCHOR_W - 2.6;
    rect(ANCHOR_X, ANCHOR_Y, ANCHOR_W, SH, C.well); frame(ANCHOR_X, ANCHOR_Y, ANCHOR_W, SH, C.track, 0.6);
    text("NOTE", ANCHOR_X + 2.6, ay, 6.4, C.label, LIGHT, 0);
    var nx = numEnd(ANCHOR_X, ANCHOR_W), ux = nx + UNIT_GAP;
    text(an, nx, ay, 6.4, C.text, MONO, 2);   // (as the other rows' numbers; the menu's arrow in the units' column)
    col(C.unit);
    mgraphics.move_to(ux, ay - 3.6); mgraphics.line_to(ux + 4, ay - 3.6);
    mgraphics.line_to(ux + 2, ay - 1); mgraphics.close_path(); mgraphics.fill();
    for (var i = 0; i < SLN.length; i++) slider(i);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
