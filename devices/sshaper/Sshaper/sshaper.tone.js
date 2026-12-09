// sshaper.tone.js - the TONE column (build 08a, mockup v21 "A"; jsui in the background layer; Max 8 / ES5: no let,
// const, arrows, classes or template strings; plain ASCII). The box is 118 x 142 at the device's (547, 27), right of the
// lines, on the SEQUENCE page:
//   TONE      INHARMONIC, NOISE, TILT                           value sliders with full words
//   MOVEMENT  MOVE, SPEED, SYNC                                 (08a: off the MOVEMENT wheel; 09a, user 12-08: MOVE
//                                                               belongs here, the same Live parameter)
//   FOLLOW    [ANCHOR]  INHARMONIC, NOISE
//   GAIN      a vertical slider at the right, a little apart, marked in the accent (user 12-08)
// Every slider is a real Live control laid over this view, see-through (tools/build_device.py), so a click selects it
// for clip and arrangement automation (user 12-07); this view only draws them, from the values Live echoes. 08b: a click
// on ANCHOR opens its menu (sshaper.anchor.js, user 12-08).
// Group headers: a 1.6 px accent tick and a dim rule after the word (option A, user 12-08); the sliders' words in the
// lighter weight (user 12-08). 08b (user 12-08): GAIN's word on TONE's line, its value under it, the slider shorter.
//
// in:  inh, noise <dB>, tilt <dB/oct>, mamt <%>, rate <x>, sync <%>, finh, fnoise <%>, anchor <midi>, gain <dB>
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
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; tools/build_device.py checks W, H and places the Live controls from these)
var W = 118, H = 142;
var SX = 6, SW = 86, SH = 10;                                    // the sliders
var SY = [11, 23.5, 36, 60.25, 72.75, 85.25, 110.5, 123];        // INHARMONIC, NOISE, TILT, MOVE, SPEED, SYNC, FOLLOW x2
var HEAD_Y = [7, 56.25, 105.5];                                  // TONE, MOVEMENT, FOLLOW (baselines; 09a: MOVE moved)
var ANCHOR_X = 70, ANCHOR_Y = 98, ANCHOR_W = 22, ANCHOR_H = 10;  // the anchor box (its right edge on the sliders')
var GX = 100, GW = 13, GY0 = 17, GY1 = 133;                      // GAIN's track (08b: from under its word and value)
var GAIN_LO = -70, GAIN_HI = 6, GAIN_EXP = 0.5;                  // its Live parameter (-70 = off); the slider's taper
var RATE_EXP = 1.914;                                            // SPEED's taper (08b; tools/build_device.py RATE_EXP)

var P = { inh: 0, noise: 0, tilt: 0, mamt: 100, rate: 1, sync: 0, finh: 100, fnoise: 100, anchor: 45, gain: 0 };
// each slider: its parameter, word, range, bipolar (the fill from 0), value text
var S = [["inh", "INHARMONIC", -24, 12, 0], ["noise", "NOISE", -24, 12, 0], ["tilt", "TILT", -12, 6, 1], ["mamt", "MOVE", 0, 200, 0],
         ["rate", "SPEED", 0.35, 2.8, 0], ["sync", "SYNC", 0, 70, 0], ["finh", "INHARMONIC", 5, 100, 0], ["fnoise", "NOISE", 5, 100, 0]];
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw, a) { col(c, a); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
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
function fmt(k, v) {
    if (k === "inh" || k === "noise") return (Math.round(v * 10) / 10).toFixed(1) + " dB";
    if (k === "tilt") return (Math.round(v * 2) / 2) + " dB/oct";
    if (k === "rate") return (Math.round(v * 100) / 100).toFixed(2) + "x";   // (08b: a rate, right = faster)
    return Math.round(v) + " %";
}
function head(name, y, rule) {
    rect(4, y - 6.5, 1.6, 7, C.accent);
    text(name, 7.6, y, 6.8, C.text, FONT, 0, 0.25);
    if (rule) { var w = name.length * 4.8 + 8; line(8 + w, y - 2.5, SX + SW, y - 2.5, C.divider, 0.8); }
}
function slider(i) {
    var s = S[i], v = clamp(P[s[0]], s[2], s[3]), y = SY[i], f = (v - s[2]) / (s[3] - s[2]);
    if (s[0] === "rate") f = Math.pow(f, 1 / RATE_EXP);   // (Live's taper: value = lo + (hi - lo) * place ^ RATE_EXP)
    var m = s[4] ? SX + SW * (0 - s[2]) / (s[3] - s[2]) : SX, e = SX + SW * f;
    rect(SX, y, SW, SH, C.well);
    frame(SX, y, SW, SH, C.track, 0.6);
    if (Math.abs(e - m) > 0.3) rect(Math.min(m, e), y + 0.5, Math.abs(e - m), SH - 1, C.accent, 0.35);
    line(e, y, e, y + 2.5, C.text, 1.4); line(e, y + SH, e, y + SH - 2.5, C.text, 1.4);
    text(s[1], SX + 4, y + SH / 2 + 2.4, 6.8, C.text, LIGHT, 0, 0.25);
    text(fmt(s[0], v), SX + SW - 4, y + SH / 2 + 2.4, 6.5, C.text, MONO, 2);
}
// GAIN: the slider's place for a value (Live's taper: value = lo + (hi - lo) * place ^ GAIN_EXP)
function gainPlace(db) { return Math.pow(clamp((db - GAIN_LO) / (GAIN_HI - GAIN_LO), 0, 1), 1 / GAIN_EXP); }
function gainY(db) { return GY1 - (GY1 - GY0) * gainPlace(db); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, H - 4, C.panel);   // (the middle section's panel: it ends 4 px above the device's bottom)
    line(0.4, 0, 0.4, 133, C.divider, 0.8);
    head("TONE", HEAD_Y[0], true);
    for (var i = 0; i < 3; i++) slider(i);
    head("MOVEMENT", HEAD_Y[1], true);
    slider(3); slider(4); slider(5);   // (09a: MOVE, SPEED, SYNC)
    head("FOLLOW", HEAD_Y[2], false);
    text("ANCHOR", ANCHOR_X - 2, 105.1, 5.4, C.label, FONT, 2);
    rect(ANCHOR_X, ANCHOR_Y, ANCHOR_W, ANCHOR_H, C.well);
    frame(ANCHOR_X, ANCHOR_Y, ANCHOR_W, ANCHOR_H, C.track, 0.6);
    text(noteName(P.anchor), ANCHOR_X + 4, ANCHOR_Y + 7.4, 6, C.text, MONO, 0);
    col(C.label); mgraphics.set_line_width(0.7);   // (08b: a click opens the menu, sshaper.anchor.js)
    mgraphics.move_to(ANCHOR_X + 15, ANCHOR_Y + 4); mgraphics.line_to(ANCHOR_X + 16.8, ANCHOR_Y + 5.8); mgraphics.line_to(ANCHOR_X + 18.6, ANCHOR_Y + 4);
    mgraphics.stroke();
    slider(6); slider(7);
    // GAIN: apart, behind a dim line, in the accent
    line(GX - 4, 2, GX - 4, 133, C.divider, 0.8);
    text("GAIN", GX + GW / 2, HEAD_Y[0], 5.6, C.accent, FONT, 1, 0.2);   // (08b: on TONE's line, user 12-08)
    var g = clamp(P.gain, GAIN_LO, GAIN_HI), ey = gainY(g);
    rect(GX, GY0, GW, GY1 - GY0, C.well);
    col(C.accent); mgraphics.set_line_width(0.8); mgraphics.rectangle(GX + 0.4, GY0, GW - 0.8, GY1 - GY0); mgraphics.stroke();
    if (GY1 - ey > 1) rect(GX + 1.2, ey, GW - 2.4, GY1 - ey - 0.8, C.accent, 0.55);
    var T = [0, -12, -24];
    for (var t = 0; t < 3; t++) line(GX + GW - 3, gainY(T[t]), GX + GW - 1, gainY(T[t]), C.text, 0.6, 0.6);
    line(GX, ey, GX + GW, ey, C.text, 1.6);
    text(g <= GAIN_LO ? "-inf" : (Math.round(g * 10) / 10).toFixed(1), GX + GW / 2, 14.2, 5.6, C.text, MONO, 1);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
