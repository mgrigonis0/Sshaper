// sshaper.tone.js - the TONE column (build 11b, mockup sequence_page_11b_v2, agreed 12-11; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 148 x 142 at the
// device's (567, 27), right of the lines, on the SEQUENCE page. Two columns, one slider a row, the name inside on the
// left and the value on the right (user 12-11: "everything is a little too small"; no two sliders side by side in a
// row, 10 px apart: "the second column ... covered with first column hitboxes"):
//   TONE ------------            MOVEMENT --------
//   [HARMONIC     0.0 dB]        [DEPTH      164 %]       (DEPTH: the Live parameter "Move Amount", 0 .. 200 %)
//   [INHARM.      0.0 dB]        [SPEED      1.00x]
//   [NOISE       -6.0 dB]        [SYNC        61 %]
//   FOLLOW ------- A2 v          VOICE -----------       (the anchor in FOLLOW's line: a click opens the menu)
//   [INHARM.      100 %]         [DRIFT     3.0 ct]
//   [NOISE         60 %]         [WIDTH       50 %]
//   [GAIN                                  0.0 dB]       (the whole width, the last row)
// The EQ's FOLLOW stays on the FILTER page (user 12-11: "I dont want eq elements moved into the main page").
// A slider shows its place as a fill and a tick at its bottom edge; a slider with a normal value (the levels at 0 dB,
// DEPTH at 100 %, SPEED at 1.00x, GAIN at 0 dB) fills from there and draws a faint line there; the units are dimmed.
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
// From 3 to 132.4 (the panel ends at 138): two headers of 11.5 a column (2 more before the second), six rows of SH
// with GAP between them; the right column's rows on the left's.
var W = 148, H = 142;
var CX = [5, 78.5], CW = 64.5, FULL_W = 138;                       // the columns' x, their width, GAIN's width
var SH = 16.067, GAP = 1.6, HEAD_H = 11.5;
var HEAD_Y = [3, 69.5];                                            // each column's two headers (tops)
var ROW_Y = [14.5, 32.167, 49.833, 81, 98.667, 116.333];           // the rows (tops)
// the sliders: their parameter, x, y, width (build_device.py reads SLN, SLX, SLY, SLW)
var SLN = ["harm", "inh", "noise", "finh", "fnoise", "mamt", "rate", "sync", "drift", "width", "gain"];
var SLT = ["HARMONIC", "INHARM.", "NOISE", "INHARM.", "NOISE", "DEPTH", "SPEED", "SYNC", "DRIFT", "WIDTH", "GAIN"];
var SLX = [5, 5, 5, 5, 5, 78.5, 78.5, 78.5, 78.5, 78.5, 5];
var SLY = [14.5, 32.167, 49.833, 81, 98.667, 14.5, 32.167, 49.833, 81, 98.667, 116.333];
var SLW = [64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 64.5, 138];
// each one's range and its normal value (null: fills from the left)
var RANGE = { harm: [-24, 12, 0], inh: [-24, 12, 0], noise: [-24, 12, 0], finh: [5, 100, null], fnoise: [5, 100, null],
              mamt: [0, 200, 100], rate: [0.35, 2.8, 1], sync: [0, 100, null], drift: [0, 10, null], width: [0, 100, null],
              gain: [-70, 18, 0] };
var ANCHOR_X = 51.5, ANCHOR_Y = 70.5, ANCHOR_W = 18, ANCHOR_H = 9;  // "A2 v" at the end of FOLLOW's line (the Live button over it)
var GAIN_LO = -70, GAIN_HI = 18, GAIN_EXP = 0.5;                   // GAIN's Live parameter (-70 = off); the slider's taper
var RATE_EXP = 1.914;                                              // SPEED's taper (08b; tools/build_device.py RATE_EXP)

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
    if (k === "gain") return v <= GAIN_LO ? ["-inf", " dB"] : [(Math.round(v * 10) / 10).toFixed(1), " dB"];
    if (k === "rate") return [(Math.round(v * 100) / 100).toFixed(2), "x"];   // (08b: a rate, right = faster)
    if (k === "drift") return [(Math.round(v * 10) / 10).toFixed(1), " ct"];
    return ["" + Math.round(v), " %"];
}
function head(name, x, top) {
    var y = top + 8.4;
    rect(x, y - 6.5, 1.6, 7, C.accent);
    text(name, x + 3.6, y, 6.8, C.text, FONT, 0, 0.25);
    var w = measure(name, 6.8, FONT) + 0.25 * (name.length - 1);
    line(x + 3.6 + w + 4, y - 2.5, x + CW - (name === "FOLLOW" ? ANCHOR_W + 2 : 0), y - 2.5, C.divider, 0.8);
}
// a slider's place 0 .. 1 for a value (SPEED and GAIN: Live's taper, value = lo + (hi - lo) * place ^ EXP)
function place(k, v) {
    var r = RANGE[k], f = (clamp(v, r[0], r[1]) - r[0]) / (r[1] - r[0]);
    return k === "rate" ? Math.pow(f, 1 / RATE_EXP) : (k === "gain" ? Math.pow(f, 1 / GAIN_EXP) : f);
}
function slider(i) {
    var k = SLN[i], x = SLX[i], y = SLY[i], w = SLW[i], r = RANGE[k], v = clamp(P[k], r[0], r[1]);
    var e = x + w * place(k, v), m = r[2] === null ? x : x + w * place(k, r[2]);
    rect(x, y, w, SH, C.well);
    frame(x, y, w, SH, C.track, 0.6);
    if (Math.abs(e - m) > 0.3) rect(Math.min(m, e), y + 0.5, Math.abs(e - m), SH - 1, C.accent, 0.38);
    if (r[2] !== null) { line(m, y + 0.6, m, y + 3, C.track, 0.8); line(m, y + SH - 3, m, y + SH - 0.6, C.track, 0.8); }   // the normal value: two small ticks, off the text
    rect(clamp(e - 0.7, x, x + w - 1.4), y + SH - 2.6, 1.4, 2.6, C.text);        // the place: a tick at the bottom edge
    text(SLT[i], x + 2.6, y + SH / 2 + 2.3, 6.4, C.label, LIGHT, 0);
    var t = fmt(k, v), wn = measure(t[0], 6.4, MONO), wu = measure(t[1], 4.8, MONO), x0 = x + w - 2.6 - wn - wu;
    text(t[0], x0, y + SH / 2 + 2.3, 6.4, C.text, MONO, 0);
    text(t[1], x0 + wn, y + SH / 2 + 2.3, 4.8, C.unit, MONO, 0);
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, H - 4, C.panel);   // (the middle section's panel: it ends 4 px above the device's bottom)
    line(0.4, 3, 0.4, 135, C.divider, 0.8);
    line((CX[0] + CW + CX[1]) / 2, 6, (CX[0] + CW + CX[1]) / 2, ROW_Y[5] - 4, C.divider, 0.8);
    head("TONE", CX[0], HEAD_Y[0]); head("FOLLOW", CX[0], HEAD_Y[1]);
    head("MOVEMENT", CX[1], HEAD_Y[0]); head("VOICE", CX[1], HEAD_Y[1]);
    // the anchor: "A2 v" in the accent at the end of FOLLOW's line, a click opens the menu (the Live button over it)
    var ay = HEAD_Y[1] + 8.4, an = noteName(P.anchor);
    text(an, ANCHOR_X + ANCHOR_W - 5.5, ay, 6.4, C.accent, MONO, 2);
    col(C.accent);
    mgraphics.move_to(ANCHOR_X + ANCHOR_W - 4.4, ay - 4.2); mgraphics.line_to(ANCHOR_X + ANCHOR_W, ay - 4.2);
    mgraphics.line_to(ANCHOR_X + ANCHOR_W - 2.2, ay - 1.4); mgraphics.close_path(); mgraphics.fill();
    for (var i = 0; i < SLN.length; i++) slider(i);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
