// sshaper.edit.js - the EDIT page (build 21a, user 12-16 .. 12-21, mockups edit_v1 .. v9 and queued_build; jsui in the
// background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). It replaces the
// RANDOM page (the old sshaper.random.js). 24a (mockup pages_v4): the box is 530 x 169 at the device's (122, 0), right of the lanes'
// shelves; one row per lane, level with its shelf; a thin line between separate settings (user 12-24):
//   [CURVE ~  +20] [RATE 1.00x] [OFFSET +2] [the lane's own slot          ] | [commit] [action] | RANDOM COMMIT
//                                                                                             | [Roll ][x16]
//   CURVE (how a Path / Seq move goes from point to point, -100 .. 100 %; dim in Drag), RATE (its Path / Seq times,
//   times the global RATE; dim in Drag), OFFSET (the Seq's start, a share of its steps: the box reads the step it lands
//   on; dim unless Seq), 22a: its RANGE (LO and HI, fixed Hz, each with a 12 | 24 | 48 slope; not TIMBRE), the lane's
//   slot (TIMBRE INHARMONIC FADE, REVOICE KEY / SCALE, VOWEL and FM STRENGTH, VIBRATO GLIDE; AMP none), and its RANDOM switches (commit: RANDOM COMMIT's Roll gives it a picker stroke; action: RANDOM
//   ACTION's a Path or Seq action). Every cell but the switches is a see-through Live control over this view
//   (tools/build_device.py places them from these constants); this view draws the cell, its word and its value.
// The right column: RANDOM COMMIT and RANDOM ACTION, each a Roll and its count (drag on it: x1 .. x64, a fill), then
// GLOBAL: Drag / Path / Seq and up / down / random set every lane at once (lit only when every lane is the same).
// The switches start all on, are not saved and are no Live parameters (user 12-13 14:12); the header's Reset turns
// them back on.
//
// in:  mode, mmode, amode, rvmode, vwmode, svmode <0..2>, order, morder, aorder, rvorder, vworder, svorder <0..2>,
//      tcurve, mcurve, acurve, rvcurve, vwcurve, svcurve <%>, tlr, mlr, alr, rvlr, vwlr, svlr <x>, toff, moff, aoff,
//      rvoff, vwoff, svoff <%>, fade, vowamt, fmamt <%>, (22a) glide <ms>, skey, sscale, mrlo .. svrhi <Hz>, mrlos .. svrhis
//      <0..2>, seq / setseq <lane> <a b t ...> (a lane's steps: their count),
//      reset (the header's Reset); anything else is ignored
// out: rcommit <bits> <n>, raction <bits> <n> (bit l = lane l: 0 TIMBRE, 1 VIBRATO, 2 AMP, 3 REVOICE, 4 VOWEL, 5 FM);
//      p <mode | order name> <k> (GLOBAL: to the hidden parameters, which echo back), p <x>rlos | <x>rhis <0..2> (22a),
//      keymenu open <0|1> (24b: a click on KEY or SCALE: sshaper.keymenu.js opens under it, or closes)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), sel: hex("#18191b"), divider: hex("#2e2e30"),
    text: hex("#efeeef"), label: hex("#b7b7b8"), dim: hex("#6a6b6d"), dimmer: hex("#3e3f41"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates = the device's minus (122, 0); tools/build_device.py checks W and H and places
// the Live controls from these)
var W = 530, H = 169, X0 = 0.6, X1 = 527.6, Y0 = 6.4, Y1 = 162.6;     // the page's content
var RH = 24.2, RG = 1.5, GG = 5;                                   // the list's rows (sshaper.list.js)
var ROW_LANE = [0, 3, 4, 5, 1, 2];
var CH = 15;                                                       // a cell's height, centred on its row
var CX = 5.6, CW = 60, RX = 74.6, RW = 43, OX = 126.6, OW = 43, LX = 271.6, LW = 85;   // CURVE, RATE, OFFSET, the slot (9 apart, a line between)
// 22a (user 12-21, mockup tabs_v4): RANGE, a LO and a HI box (as TONE's cuts: the Live number box over each, this view
// draws its value) each with its 12 | 24 | 48 slope box (a click: the next); TIMBRE has none
var GRX = 178.6, GRW = 30, GSW = 10, GRG = 2;                        // the LO box at GRX, its slope, GRG, the HI box, its slope
var DIV1 = 361.1, SX = 365.6, SW = 37, SGAP = 4, DIV2 = 448.6;           // the switches (commit, action)
var GX = 454.6, GW = 68;                                             // the right column
var ROLL_Y = [16.4, 54.4], ROLL_H = 16, CNT_W = 26;                   // each Roll's title line; the Roll and its count under it
var GLOBAL_Y = 98.4, GSEG_Y = [103.4, 119.4], GSEG_H = 13;                 // GLOBAL: its word, the mode and ORDER rows
var SEPS = [RX - 4.5, OX - 4.5, GRX - 4.5, LX - 4.5, DIV1];         // (24a) the lines; none inside LO + HI or KEY + SCALE, which work together
// 22a: KEY and SCALE, each box MENU_W wide (2 apart), the word's room MENU_LW, then the value and the arrow (SCALE wider:
// "chrom"). 24b (user 12-23: Live's own menus opened empty): a click opens this device's own menu, sshaper.keymenu.js
var MENU_W = [35, 48], MENU_LW = [16, 23];
var CNT_PX = 80;                                                   // a count's drag: the whole x1 .. x64 in 80 px (HAND-PICKED)

var NAME_CURVE = ["tcurve", "mcurve", "acurve", "rvcurve", "vwcurve", "svcurve"];
var NAME_RATE = ["tlr", "mlr", "alr", "rvlr", "vwlr", "svlr"];
var NAME_OFF = ["toff", "moff", "aoff", "rvoff", "vwoff", "svoff"];
var MODE_M = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode"];
var ORDER_M = ["order", "morder", "aorder", "rvorder", "vworder", "svorder"];
var RPRE = [null, "m", "a", "rv", "vw", "sv"];                     // (22a) RANGE's parameters: <pre>rlo, rhi, rlos, rhis
var KEYS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
var SCALES = ["off", "maj", "min", "dor", "mixo", "pent+", "pent-", "chrom"];   // (build_device.py SCALES)
var GLIDE_HI = 2000, GLIDE_EXP = 3.3219;                           // (22a) GLIDE 0 .. 2 s, 200 ms at the middle (build_device.py)
var MODE_T = ["Drag", "Path", "Seq"];
var MSG = ["rcommit", "raction"], RND_T = ["RANDOM COMMIT", "RANDOM ACTION"], SW_T = ["commit", "action"];

var mode = [0, 0, 0, 0, 0, 0], order = [0, 0, 0, 0, 0, 0];
var curve = [0, 0, 0, 0, 0, 0], rate = [1, 1, 1, 1, 1, 1], off = [0, 0, 0, 0, 0, 0], steps = [0, 0, 0, 0, 0, 0];
var slotV = { fade: 40, vowamt: 100, fmamt: 100, glide: 0, skey: 0, sscale: 0 };
var R = {};                                                        // (22a) RANGE: rlo .. rhis by name
for (var l0 = 1; l0 < 6; l0++) { R[RPRE[l0] + "rlo"] = 20; R[RPRE[l0] + "rhi"] = 20000; R[RPRE[l0] + "rlos"] = 0; R[RPRE[l0] + "rhis"] = 0; }
var on = [[1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 1, 1]];
var rollN = [16, 1];                                               // how many each Roll does (the mockup's start)
var drag = null;                                                   // a count being dragged: {k, y, x, f}
var pressed = -1;                                                  // the Roll lit for a moment
var unlight = new Task(function () { pressed = -1; mgraphics.redraw(); }, this);

function rowY(r) { return Y0 + r * (RH + RG) + (r >= 4 ? GG - RG : 0); }
function cellY(r) { return rowY(r) + (RH - CH) / 2; }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function ln(x0, y0, x1, y1, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align, sp) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = mgraphics.text_measure(s)[0] + sp * Math.max(0, s.length - 1), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }
function inR(x, y, q) { return x >= q[0] && x <= q[0] + q[2] && y >= q[1] && y <= q[1] + q[3]; }
// how a move goes between two points (synth.h curveT: -1 a step at the start, +1 at the end, 0 even)
function curveT(t, c) {
    if (c <= -0.999) return t > 0 ? 1 : 0;
    if (c >= 0.999) return t < 1 ? 0 : 1;
    return c < 0 ? 1 - Math.pow(1 - t, 1 / (1 + c)) : Math.pow(t, 1 / (1 - c));
}
function curvePic(x, y, w, h, c, cc) {
    col(cc); mgraphics.set_line_width(0.9); mgraphics.new_path();
    for (var i = 0; i <= 24; i++) { var u = i / 24, px = x + u * w, py = y + h - curveT(u, c) * h; if (i) mgraphics.line_to(px, py); else mgraphics.move_to(px, py); }
    mgraphics.stroke();
}
// the readings
function signed(v) { v = Math.round(v); return (v > 0 ? "+" : "") + v; }
function rateT(v) {
    if (v >= 1) return v.toFixed(v < 10 ? 2 : 1) + "x";
    var r = 1 / v;
    return Math.abs(r - Math.round(r)) < 0.02 ? "1/" + Math.round(r) + "x" : v.toFixed(2) + "x";
}
function offStep(l) {   // the step OFFSET lands on (synth.h: a share of the steps, floored)
    var n = steps[l];
    return n > 0 ? Math.min(n - 1, Math.floor(clamp(off[l], 0, 100) / 100 * n + 1e-4)) : 0;
}
function offT(l) { return mode[l] === 2 ? signed(offStep(l)) : "-"; }
function countF(n) { return Math.log(n) / Math.log(64); }

// a slider cell: word left, value right, a fill from z (the Live slider over it takes the mouse and typed numbers)
function slider(x, y, w, h, word, v, lo, hi, z, val, dimmed) {
    var f = function (u) { return x + 1 + (w - 2) * (clamp(u, lo, hi) - lo) / (hi - lo); };
    var a = f(Math.min(v, z)), b = f(Math.max(v, z));
    rect(x, y, w, h, C.well);
    if (!dimmed && b - a > 0.3) rect(a, y + 1, b - a, h - 2, C.accent, 0.25);
    if (!dimmed) rect(clamp(f(v) - 0.7, x, x + w - 1.4), y + h - 3, 1.4, 2, C.text);
    frame(x, y, w, h, dimmed ? C.divider : C.track, 0.8);
    text(word, x + 4, y + h / 2 + 2.2, 5.6, dimmed ? C.dimmer : C.label, SANS, 0);
    text(val, x + w - 4, y + h / 2 + 2.4, 6.3, dimmed ? C.dimmer : C.text, MONO, 2);
}
function numbox(x, y, w, h, word, val, dimmed) {   // (the Live number box over it: see-through)
    rect(x, y, w, h, C.well); frame(x, y, w, h, dimmed ? C.divider : C.track, 0.8);
    text(word, x + 4, y + h / 2 + 2.2, 5.6, dimmed ? C.dimmer : C.label, SANS, 0);
    text(val, x + w - 4, y + h / 2 + 2.4, 6.3, dimmed ? C.dimmer : C.text, MONO, 2);
}
// 22a (user 12-21: the KEY / SCALE value "isnt centered"): this view draws the value on the word's line and the arrow
function menuBox(x, y, w, h, word, val, lw) {
    rect(x, y, w, h, C.well); frame(x, y, w, h, C.track, 0.8);
    text(word, x + 4, y + h / 2 + 2.2, 5.6, C.label, SANS, 0);
    text(val, x + lw + 0.5, y + h / 2 + 2.3, 5.6, C.text, MONO, 0);
    col(C.label); mgraphics.new_path(); mgraphics.move_to(x + w - 6, y + h / 2 - 1); mgraphics.line_to(x + w - 2.5, y + h / 2 - 1);
    mgraphics.line_to(x + w - 4.25, y + h / 2 + 1.2); mgraphics.close_path(); mgraphics.fill();
}
// 22a: RANGE's boxes (k 0 LO, 1 HI) and their slope boxes
function hz(v) { return v >= 1000 ? (Math.round(v / 100) / 10) + "k" : "" + Math.round(v); }
function rboxX(k) { return GRX + k * (GRW + 1 + GSW + GRG); }
function slopeRect(k, r) { return [rboxX(k) + GRW + 1, cellY(r), GSW, CH]; }
function slopeBox(x, y, w, h, sl) {   // 12 dark, 24 the slider-fill blue, 48 blue (user 12-21)
    sl = clamp(Math.round(sl), 0, 2);
    if (sl === 2) rect(x, y, w, h, C.accent);
    else if (sl === 1) { rect(x, y, w, h, C.well); rect(x, y, w, h, C.accent, 0.25); }
    else { rect(x, y, w, h, C.well); frame(x, y, w, h, C.track, 0.8); }
    text(["12", "24", "48"][sl], x + w / 2, y + h / 2 + 2.2, 4.6, sl ? C.text : C.label, MONO, 1);
}
function rbox(l, r) {
    for (var k = 0; k < 2; k++) {
        var x = rboxX(k), y = cellY(r), n = RPRE[l] + (k ? "rhi" : "rlo");
        rect(x, y, GRW, CH, C.well); frame(x, y, GRW, CH, C.track, 0.8);
        text(k ? "HI" : "LO", x + 2.5, y + CH / 2 + 2.2, 4.8, C.label, FONT, 0);
        text(hz(R[n]), x + GRW - 2.5, y + CH / 2 + 2.4, 5.6, C.text, MONO, 2);
        var q = slopeRect(k, r);
        slopeBox(q[0], q[1], q[2], q[3], R[n + "s"]);
    }
}
function glideT(v) { return v < 1 ? "off" : (v < 1000 ? Math.round(v) + " ms" : (v / 1000).toFixed(2) + " s"); }
function chip(x, y, w, h, word, lit) {
    if (lit) rect(x, y, w, h, C.accent); else { rect(x, y, w, h, C.well); frame(x, y, w, h, C.track, 0.8); }
    text(word, x + w / 2, y + h / 2 + 2.2, 5.9, lit ? C.text : C.label, FONT, 1);
}
function swRect(k, r) { return [SX + k * (SW + SGAP), cellY(r), SW, CH]; }
function rollRect(k) { return [GX, ROLL_Y[k] + 3, GW - CNT_W - 2, ROLL_H]; }
function cntRect(k) { return [GX + GW - CNT_W, ROLL_Y[k] + 3, CNT_W, ROLL_H]; }
function gsegRect(row, i) { var cw = (GW - 2) / 3; return [GX + i * (cw + 1), GSEG_Y[row], cw, GSEG_H]; }
// one value for every lane, or -1 (they differ: none lit)
function common(a) { for (var l = 1; l < 6; l++) if (Math.round(a[l]) !== Math.round(a[0])) return -1; return Math.round(a[0]); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 4, W, 161, C.panel);
    rect(X0, Y0, DIV2 - X0, Y1 - Y0, C.well);
    rect(DIV2, Y0, X1 - DIV2, Y1 - Y0, C.sel);
    for (var r = 0; r < 6; r++) {
        var l = ROW_LANE[r], y = cellY(r), isDrag = mode[l] === 0, isSeq = mode[l] === 2;
        if (r) { var ly = rowY(r) - RG / 2 - (r === 4 ? GG / 2 - RG / 2 : 0); ln(X0 + 4, ly, DIV2 - 4, ly, C.panel, r === 4 ? 1.5 : 0.8); }
        slider(CX, y, CW, CH, "CURVE", curve[l], -100, 100, 0, signed(curve[l]), isDrag);
        curvePic(CX + 27, y + 3, 12, 8, curve[l] / 100, isDrag ? C.dimmer : C.accent);
        numbox(RX, y, RW, CH, "RATE", rateT(rate[l]), isDrag);
        numbox(OX, y, OW, CH, "OFFSET", offT(l), !isSeq);
        if (l > 0) rbox(l, r);
        if (l === 0) slider(LX, y, LW, CH, "INHARMONIC FADE", slotV.fade, 0, 100, 0, Math.round(slotV.fade) + " %", false);
        else if (l === 3) { menuBox(LX, y, MENU_W[0], CH, "KEY", KEYS[clamp(Math.round(slotV.skey), 0, 11)], MENU_LW[0]); menuBox(LX + MENU_W[0] + 2, y, MENU_W[1], CH, "SCALE", SCALES[clamp(Math.round(slotV.sscale), 0, 7)], MENU_LW[1]); }
        else if (l === 1) slider(LX, y, LW, CH, "GLIDE", Math.pow(clamp(slotV.glide, 0, GLIDE_HI) / GLIDE_HI, 1 / GLIDE_EXP), 0, 1, 0, glideT(slotV.glide), false);   // (22a: legato; the fill by the knob's travel)
        else if (l === 4) slider(LX, y, LW, CH, "STRENGTH", slotV.vowamt, -200, 200, 0, Math.round(slotV.vowamt) + " %", false);
        else if (l === 5) slider(LX, y, LW, CH, "STRENGTH", slotV.fmamt, 0, 200, 0, Math.round(slotV.fmamt) + " %", false);
        for (var k = 0; k < 2; k++) { var q = swRect(k, r); chip(q[0], q[1], q[2], q[3], SW_T[k], on[k][l]); }
    }
    for (var d = 0; d < SEPS.length; d++) ln(SEPS[d], Y0 + 3, SEPS[d], Y1 - 3, C.divider, 0.8);
    for (var j = 0; j < 2; j++) {
        text(RND_T[j], GX, ROLL_Y[j], 5.6, C.text, BOLD, 0, 0.3);
        var a = rollRect(j), c = cntRect(j), f = countF(rollN[j]);
        rect(a[0], a[1], a[2], a[3], pressed === j ? C.text : C.accent);
        text("Roll", a[0] + a[2] / 2, a[1] + 10.6, 7, pressed === j ? C.accent : C.text, FONT, 1);
        rect(c[0], c[1], c[2], c[3], C.well);
        if (f > 0) rect(c[0] + 1, c[1] + 1, (c[2] - 2) * f, c[3] - 2, C.accent, 0.25);
        rect(c[0] + 1 + (c[2] - 3) * f, c[1] + c[3] - 3, 1.4, 2, C.text);
        frame(c[0], c[1], c[2], c[3], C.track, 0.8);
        text("x" + rollN[j], c[0] + c[2] / 2, c[1] + 10.6, 6.8, C.text, MONO, 1);
    }
    text("GLOBAL", GX, GLOBAL_Y, 5.6, C.text, BOLD, 0, 0.3);
    var cm = common(mode), co = common(order);
    for (var i = 0; i < 3; i++) {
        var m = gsegRect(0, i), o = gsegRect(1, i);
        seg(m, i === cm, MODE_T[i], -1);
        seg(o, i === co, "", i);
    }
}
function seg(q, lit, word, icon) {
    var c = lit ? C.text : C.label;
    if (lit) rect(q[0], q[1], q[2], q[3], C.accent); else { rect(q[0], q[1], q[2], q[3], C.well); frame(q[0], q[1], q[2], q[3], C.track, 0.8); }
    if (icon < 0) { text(word, q[0] + q[2] / 2, q[1] + q[3] / 2 + 2.1, 5.8, c, FONT, 1); return; }
    var mx = q[0] + q[2] / 2, my = q[1] + q[3] / 2;
    col(c); mgraphics.set_line_width(0.9); mgraphics.new_path();
    if (icon === 0) { mgraphics.move_to(mx, my + 3); mgraphics.line_to(mx, my - 3); mgraphics.move_to(mx - 2.2, my - 0.8); mgraphics.line_to(mx, my - 3); mgraphics.line_to(mx + 2.2, my - 0.8); }
    else if (icon === 1) { mgraphics.move_to(mx, my - 3); mgraphics.line_to(mx, my + 3); mgraphics.move_to(mx - 2.2, my + 0.8); mgraphics.line_to(mx, my + 3); mgraphics.line_to(mx + 2.2, my + 0.8); }
    else {   // random: a shuffle, two crossing arrows with their heads on the right (user 12-16)
        mgraphics.move_to(mx - 3.5, my + 2.5); mgraphics.line_to(mx + 3.5, my - 2.5); mgraphics.move_to(mx + 1.5, my - 2.7); mgraphics.line_to(mx + 3.5, my - 2.5); mgraphics.line_to(mx + 3.1, my - 0.5);
        mgraphics.move_to(mx - 3.5, my - 2.5); mgraphics.line_to(mx + 3.5, my + 2.5); mgraphics.move_to(mx + 1.5, my + 2.7); mgraphics.line_to(mx + 3.5, my + 2.5); mgraphics.line_to(mx + 3.1, my + 0.5);
    }
    mgraphics.stroke();
}

function bits(k) { var b = 0; for (var l = 0; l < 6; l++) if (on[k][l]) b |= 1 << l; return b; }
function roll(k) {
    var b = bits(k);
    if (b) outlet(0, MSG[k], b, rollN[k]);
    pressed = k; unlight.cancel(); unlight.schedule(150); mgraphics.redraw();
}
function setAll(names, v) { for (var l = 0; l < 6; l++) outlet(0, "p", names[l], v); }

function onclick(x, y) {
    var k, r;
    drag = null;
    for (r = 0; r < 6; r++) for (k = 0; k < 2; k++) if (inR(x, y, swRect(k, r))) { var l = ROW_LANE[r]; on[k][l] = on[k][l] ? 0 : 1; mgraphics.redraw(); return; }
    for (r = 0; r < 6; r++) for (k = 0; k < 2; k++) if (ROW_LANE[r] > 0 && inR(x, y, slopeRect(k, r))) {   // (22a) a RANGE slope: the next
        var n = RPRE[ROW_LANE[r]] + (k ? "rhis" : "rlos");
        outlet(0, "p", n, (clamp(Math.round(R[n]), 0, 2) + 1) % 3);
        return;
    }
    r = ROW_LANE.indexOf(3);
    for (k = 0; k < 2; k++) if (inR(x, y, [LX + k * (MENU_W[0] + 2), cellY(r), MENU_W[k], CH])) { outlet(0, "keymenu", "open", k); return; }   // (24b)
    for (k = 0; k < 2; k++) {
        if (inR(x, y, rollRect(k))) { roll(k); return; }
        if (inR(x, y, cntRect(k))) { drag = { k: k, x: x, y: y, f: countF(rollN[k]) }; return; }
    }
    for (var i = 0; i < 3; i++) {
        if (inR(x, y, gsegRect(0, i))) { setAll(MODE_M, i); return; }
        if (inR(x, y, gsegRect(1, i))) { setAll(ORDER_M, i); return; }
    }
}
onclick.local = 1;
// a count dragged: right or up for more (x1 .. x64 over CNT_PX px)
function ondrag(x, y, but) {
    if (!drag) return;
    if (!but) { drag = null; return; }
    var f = clamp(drag.f + ((x - drag.x) - (y - drag.y)) / CNT_PX, 0, 1), n = Math.max(1, Math.min(64, Math.round(Math.pow(64, f))));
    if (n !== rollN[drag.k]) { rollN[drag.k] = n; mgraphics.redraw(); }
}
ondrag.local = 1;

function anything() {
    var a = arrayfromargs(arguments), name = messagename, i;
    if (name === "reset") { on = [[1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 1, 1]]; mgraphics.redraw(); return; }
    if ((name === "seq" || name === "setseq") && a.length >= 1) {
        i = Math.round(a[0]);
        if (i >= 0 && i < 6) { steps[i] = Math.floor((a.length - 1) / 3); mgraphics.redraw(); }
        return;
    }
    if (a.length < 1) return;
    if ((i = MODE_M.indexOf(name)) >= 0) mode[i] = clamp(Math.round(a[0]), 0, 2);
    else if ((i = ORDER_M.indexOf(name)) >= 0) order[i] = clamp(Math.round(a[0]), 0, 2);
    else if ((i = NAME_CURVE.indexOf(name)) >= 0) curve[i] = a[0];
    else if ((i = NAME_RATE.indexOf(name)) >= 0) rate[i] = a[0];
    else if ((i = NAME_OFF.indexOf(name)) >= 0) off[i] = a[0];
    else if (slotV.hasOwnProperty(name)) slotV[name] = a[0];
    else if (R.hasOwnProperty(name)) R[name] = a[0];
    else return;
    mgraphics.redraw();
}
