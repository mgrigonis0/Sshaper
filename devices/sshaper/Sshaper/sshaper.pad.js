// sshaper.pad.js - the PAD page (24b, user 12-23 .. 12-24, mockup pages_v4/page_pad.png; jsui in the background layer; Max 8
// / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 530 x 169 at the device's (126, 0),
// right of the lanes' shelves. One dot pushes all six lanes, each from wherever its own Drag / Path / Seq has it:
//   | per lane, level with its shelf:       |     the pad      | per lane:
//   | a bar: its own place (a grey outline) |   a line a lane, | [TURN 60] [FOLLOW 100 %] [CURVE ~ +20]
//   | and where the push puts it (blue)     |   [X] [Y] [Stop|Loop] [Reset lines]
//   TURN: which way the lane's line points (0 .. 359 degrees, 0 right, 90 up); FOLLOW: how much of the push it takes;
//   CURVE: how the push grows from the middle to the line's end (-100 .. 100, 0 even; the engine's curveT). The dot's place
//   along a line, square on (the thin blue line to the small square), is the push: toward the lane's end on the line's own
//   side, toward its start on the other (dashed); at the line's end half the lane (synth.h padPush). In the middle no push.
//   Stop: a lane pushed past its last (or first) point stands there; Loop (25a): it goes on into its other end.
//   TURN is endless (25a, user 12-25): this view's own drag, round past 359 to 0; a double-click: as at first.
//   The lane under the mouse is white: its line with a mark at each quarter of the push, its row and its shelf.
//   A press on the pad puts the dot there, a drag moves it, a double-click puts it back in the middle. Reset lines: every
//   TURN as at first (30 degrees apart).
// X, Y and every cell are see-through Live controls over this view (tools/build_device.py places them from these constants).
//
// in:  padx, pady <0..100>, tturn, mturn, aturn, rvturn, vwturn, svturn <0..359>, tfol .. svfol <0..100>, tpcv .. svpcv <-100..100>,
//      page <k>, padloop <0|1>, padpos <own 0..1> <pushed 0..1> <round an end: -1, 0, 1> x 6 (sshaper~, the engine's lanes), hover <lane | -1> (the shelf under the mouse)
// out: p padx <v>, p pady <v>, p <x>turn <v>, p padloop <0|1> (to the parameters, which echo back), live <x>turn <v> (a TURN while it is dragged: straight
//      to sshaper~; the parameter once, at the end: one step in Live's undo), hover <lane | -1> (to the shelves)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var SANS = "Ableton Sans Medium", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), over: hex("#242427"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#6a6b6d"), line: hex("#808084"), track: hex("#4b4c4e"), accent: hex("#469bc5"),
    back: hex("#323235"), backOn: hex("#5c5c5f"), drop: hex("#2b566c"), fill: hex("#1f323d")
};

// layout (1x, this box's own coordinates = the device's minus (126, 0); tools/build_device.py checks these and places the
// Live controls from them)
var W = 530, H = 169, X0 = 0.6, X1 = 527.6, Y0 = 6.4, Y1 = 162.6;
var RH = 24.2, RG = 1.5, GG = 5, CH = 15;                          // the rows, as the shelves (sshaper.list.js); a cell's height
var ROW_LANE = [0, 3, 4, 5, 1, 2];
var BX = 4.6, BW = 137.8;                                          // the bars
var PX0 = 146.9, PX1 = 321.1;                                      // the pad's part, between two lines
var PCX = 234, PCY = 80.5, PR = 53, LAB = 8.5;                     // its middle, the lines' length (the dot's reach each way), the names' distance past them
var TX = 325.6, TW = 45, FX = 379.6, FW = 64, VX = 452.6, VW = 71;   // TURN, FOLLOW, CURVE (9 apart, a line between)
var XX = 152, YX = 190, XW = 34, BY = 144.6, BH = 14, RX = 274, RW = 42, LPX = 228, LPW = 21;   // X, Y, Stop | Loop, Reset lines under the pad
var DOT_R = 7;
var NAME = ["TIMBRE", "VIBRATO", "AMP", "REVOICE", "VOWEL", "FM"];
var TURN_M = ["tturn", "mturn", "aturn", "rvturn", "vwturn", "svturn"];
var FOL_M = ["tfol", "mfol", "afol", "rvfol", "vwfol", "svfol"];
var CUR_M = ["tpcv", "mpcv", "apcv", "rvpcv", "vwpcv", "svpcv"];
var TURN0 = [0, 120, 150, 30, 60, 90];                             // the lines at first: 30 degrees apart, down the shelves

var pad = [50, 50], turn = TURN0.slice(0), fol = [100, 100, 100, 100, 100, 100], cur = [0, 0, 0, 0, 0, 0];
var own = [0, 0, 0, 0, 0, 0], out = [0, 0, 0, 0, 0, 0];
var PAD = 4, shown = true;                                         // (its page: hidden, the lanes moving repaint nothing)
var loop = 0, wrap = [0, 0, 0, 0, 0, 0];                            // (25a) Loop, and which lanes it carried round an end (1 past the last point, -1 past the first)
var grab = null;                                                   // (25a) a TURN being dragged: {l, v, x, y}
var hover = -1, drag = false, lit = false;                         // hover: a lane; lit: Reset lines pressed just now
var unlight = new Task(function () { lit = false; mgraphics.redraw(); }, this);

function rowY(r) { return Y0 + r * (RH + RG) + (r >= 4 ? GG - RG : 0); }
function cellY(r) { return rowY(r) + (RH - CH) / 2; }
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { if (w <= 0 || h <= 0) return; col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function ln(x0, y0, x1, y1, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.new_path(); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
// A pad line that lies exactly flat or upright: off a pixel's edge, or Max smears it over two pixels at a quarter strength each
// (user 12-25: TIMBRE's line dimmer than the slanted ones). For 2 pixels a unit (a Retina screen at 100 %): an odd width's
// middle goes to the middle of a pixel, an even one's to an edge; under a pixel wide, the width that looks as strong as slanted.
function onPixel(v, lw) { return Math.max(1, Math.round(lw * 2)) % 2 ? Math.floor(v * 2 + 1e-6) / 2 + 0.25 : Math.round(v * 2) / 2; }
function thin(x0, y0, x1, y1, c, lw) {
    var up = Math.abs(x1 - x0) < 1e-6, flat = Math.abs(y1 - y0) < 1e-6;
    if (up && flat) return;
    if (up) x0 = x1 = onPixel(x0, lw);
    if (flat) y0 = y1 = onPixel(y0, lw);
    if ((up || flat) && lw < 0.5) lw = Math.sqrt(lw / 2);
    ln(x0, y0, x1, y1, c, lw);
}
function disc(x, y, r, c) { col(c); mgraphics.new_path(); mgraphics.arc(x, y, r, 0, Math.PI * 2); mgraphics.fill(); }
function measure(s, size, face) { mgraphics.select_font_face(face); mgraphics.set_font_size(size); return mgraphics.text_measure("" + s)[0]; }
function text(s, x, y, size, c, face, align) {
    var w = measure(s, size, face), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c); mgraphics.move_to(xx, y); mgraphics.show_text("" + s);
}
// how the push grows along a line (synth.h curveT), and back: how far out a share of it is reached
function curveT(t, c) {
    if (c <= -0.999) return t > 0 ? 1 : 0;
    if (c >= 0.999) return t < 1 ? 0 : 1;
    return c < 0 ? 1 - Math.pow(1 - t, 1 / (1 + c)) : Math.pow(t, 1 / (1 - c));
}
function curveBack(v, c) { c = clamp(c, -0.999, 0.999); return c < 0 ? 1 - Math.pow(1 - v, 1 + c) : Math.pow(v, 1 - c); }

// ---- the cells
function cell(x, y, w, h, word, val, f0, f1, mark) {
    rect(x, y, w, h, C.well);
    if (f1 - f0 > 0.003) rect(x + 1 + (w - 2) * f0, y + 1, (w - 2) * (f1 - f0), h - 2, C.accent, 0.25);
    if (mark >= 0) rect(clamp(x + 1 + (w - 2) * mark - 0.7, x, x + w - 1.4), y + h - 3, 1.4, 2, C.text);
    frame(x, y, w, h, C.track, 0.8);
    text(word, x + 4, y + h / 2 + 2.2, 5.6, C.label, SANS, 0);
    text(val, x + w - 4, y + h / 2 + 2.4, 6.3, C.text, MONO, 2);
}
function signed(v) { v = Math.round(v); return (v > 0 ? "+" : "") + v; }
function turnT(v) { return Math.round(v) + "\u00b0"; }
function drawRow(r) {
    var l = ROW_LANE[r], y = cellY(r), on = l === hover, m = y + CH / 2, k;
    if (on) { rect(X0, rowY(r), PX0 - X0 - 2, RH, C.over); rect(PX1 + 2, rowY(r), X1 - PX1 - 2, RH, C.over); }
    // the bar: its own place, the push, where that puts it
    var a = BX + 4 + (BW - 8) * clamp(own[l], 0, 1), b = BX + 4 + (BW - 8) * clamp(out[l], 0, 1);
    rect(BX, y, BW, CH, C.well); frame(BX, y, BW, CH, C.track, 0.8);
    if (loop && wrap[l]) { var e0 = BX + 1, e1 = BX + BW - 1; ln(a, m, wrap[l] > 0 ? e1 : e0, m, C.dim, 0.6); ln(wrap[l] > 0 ? e0 : e1, m, b, m, C.dim, 0.6); }
    else if (Math.abs(a - b) > 0.3) ln(a, m, b, m, C.dim, 0.6);
    rect(a - 1.8, y + 3, 3.6, 9, C.well); frame(a - 1.8, y + 3, 3.6, 9, on ? C.label : C.dim, 0.6);
    rect(b - 1.8, y + 2.5, 3.6, 10, C.accent);
    cell(TX, y, TW, CH, "TURN", turnT(turn[l]), 0, 0, -1);
    cell(FX, y, FW, CH, "FOLLOW", Math.round(fol[l]) + " %", 0, fol[l] / 100, fol[l] / 100);
    var u = (cur[l] + 100) / 200;
    cell(VX, y, VW, CH, "CURVE", signed(cur[l]), Math.min(u, 0.5), Math.max(u, 0.5), u);
    col(C.accent); mgraphics.set_line_width(0.9); mgraphics.new_path();
    for (k = 0; k <= 24; k++) { var t = k / 24, qx = VX + 29.5 + 13 * t, qy = y + 11.5 - 8 * curveT(t, cur[l] / 100); if (k) mgraphics.line_to(qx, qy); else mgraphics.move_to(qx, qy); }
    mgraphics.stroke();
}

// ---- the pad
function dirOf(l) { var a = turn[l] * Math.PI / 180; return [Math.cos(a), -Math.sin(a)]; }
function dotXY() { return [PCX + (clamp(pad[0], 0, 100) / 50 - 1) * PR, PCY - (clamp(pad[1], 0, 100) / 50 - 1) * PR]; }
function onLine(l) {   // the dot's place along a lane's line, px from the middle (below 0: on its dashed half)
    var d = dirOf(l), p = dotXY();
    return clamp((p[0] - PCX) * d[0] + (p[1] - PCY) * d[1], -PR, PR);
}
// where each lane's name goes: past its line's end; lines at (nearly) the same TURN: the later names move up or down, clear
// of the others
var NAME_W = [0, 0, 0, 0, 0, 0], measured = false;                  // the names' widths, measured while painting: Max has no text_measure outside paint() (the hover asks too)
function labels() {
    var L = [], TRY = [0, -6.5, 6.5, -13, 13, -19.5, 19.5, -26, 26, -32.5, 32.5, -39, 39, -45.5, 45.5];
    for (var r = 0; r < 6; r++) {
        var l = ROW_LANE[r], d = dirOf(l), w = NAME_W[l], x = PCX + d[0] * (PR + LAB), y = PCY + d[1] * (PR + LAB) + (Math.abs(d[0]) > 0.3 ? 1.7 : d[1] > 0 ? 3.4 : 0);
        x = d[0] > 0.3 ? x : (d[0] < -0.3 ? x - w : x - w / 2);
        for (var t = 0; t < TRY.length; t++) {
            var yy = y + TRY[t], ok = yy >= Y0 + 7 && yy <= BY - 3;
            for (var i = 0; ok && i < L.length; i++) if (x < L[i][1] + L[i][3] + 2 && L[i][1] < x + w + 2 && Math.abs(yy - L[i][2]) < 6) ok = false;
            if (ok) { y = yy; break; }
        }
        L.push([l, x, y, w]);
    }
    return L;
}
function mix(a, b, u) { return [a[0] + (b[0] - a[0]) * u, a[1] + (b[1] - a[1]) * u, a[2] + (b[2] - a[2]) * u]; }
function drawLine(l) {
    var d = dirOf(l), hot = l === hover, c = hot ? C.text : mix(C.dim, C.line, clamp(fol[l] / 100, 0, 1)), s, k;
    for (s = 0; s < 20; s += 2) thin(PCX - d[0] * PR * s / 20, PCY - d[1] * PR * s / 20, PCX - d[0] * PR * (s + 1) / 20, PCY - d[1] * PR * (s + 1) / 20, hot ? C.backOn : C.back, 0.35);
    thin(PCX, PCY, PCX + d[0] * PR, PCY + d[1] * PR, c, hot ? 1 : 0.6);
    if (!hot) { disc(PCX + d[0] * PR, PCY + d[1] * PR, 1.2, c); return; }
    for (k = 1; k < 5; k++) {   // a mark at each quarter of the push
        var t = curveBack(k / 4, cur[l] / 100) * PR;
        for (s = 1; s >= -1; s -= 2) {
            var x = PCX + s * d[0] * t, y = PCY + s * d[1] * t;
            ln(x - d[1] * 2.2, y + d[0] * 2.2, x + d[1] * 2.2, y - d[0] * 2.2, s > 0 ? c : C.backOn, 0.8);
        }
    }
}
function order() { var a = []; for (var l = 0; l < 6; l++) if (l !== hover) a.push(l); if (hover >= 0) a.push(hover); return a; }   // (the lane under the mouse on top)
function drawPad() {
    var O = order(), L = labels(), p = dotXY(), i, l, d, t, q;
    for (i = 0; i < 6; i++) drawLine(O[i]);
    for (i = 0; i < 6; i++) text(NAME[L[i][0]], L[i][1], L[i][2], 4.8, L[i][0] === hover ? C.text : C.label, SANS, 0);
    for (i = 0; i < 6; i++) { l = O[i]; d = dirOf(l); t = onLine(l); thin(p[0], p[1], PCX + d[0] * t, PCY + d[1] * t, l === hover ? C.accent : C.drop, l === hover ? 0.7 : 0.5); }
    disc(p[0], p[1], DOT_R + 1, C.well);   // (the thin lines stop short of the dot)
    for (i = 0; i < 6; i++) {
        l = O[i]; d = dirOf(l); t = onLine(l); q = l === hover ? 1.9 : 1.5;
        rect(PCX + d[0] * t - q, PCY + d[1] * t - q, 2 * q, 2 * q, C.well); frame(PCX + d[0] * t - q, PCY + d[1] * t - q, 2 * q, 2 * q, C.accent, 0.7);
    }
    // the dot (user 12-24: F3 of mockup dot_v3): the sliders' dark blue, a white point, four white arcs round it
    disc(p[0], p[1], 5, C.fill); disc(p[0], p[1], 1.7, C.text);
    col(C.text); mgraphics.set_line_width(0.9);
    for (i = 0; i < 4; i++) { t = Math.PI * (0.25 + i / 2); mgraphics.new_path(); mgraphics.arc(p[0], p[1], 6.7, t - 0.47, t + 0.47); mgraphics.stroke(); }
    cell(XX, BY, XW, BH, "X", Math.round(pad[0]), 0, pad[0] / 100, pad[0] / 100);
    cell(YX, BY, XW, BH, "Y", Math.round(pad[1]), 0, pad[1] / 100, pad[1] / 100);
    rect(RX, BY, RW, BH, lit ? C.accent : C.well); frame(RX, BY, RW, BH, lit ? C.accent : C.track, 0.8);
    for (i = 0; i < 2; i++) {   // (25a) past a lane's end: Stop there, or Loop on into its other end
        q = LPX + i * LPW;
        rect(q, BY, LPW, BH, i === loop ? C.accent : C.well);
        if (i !== loop) frame(q, BY, LPW, BH, C.track, 0.8);
        text(i ? "Loop" : "Stop", q + LPW / 2, BY + BH / 2 + 2.1, 5.8, i === loop ? C.text : C.label, SANS, 1);
    }
    text("Reset lines", RX + RW / 2, BY + BH / 2 + 2.1, 5.8, lit ? C.text : C.label, SANS, 1);
}
function paint() {
    var r, y;
    for (r = 0; r < 6; r++) NAME_W[r] = measure(NAME[r], 4.8, SANS);
    measured = true;
    rect(0, 0, W, H, C.bg);
    rect(0, 4, W, 161, C.panel);
    rect(X0, Y0, X1 - X0, Y1 - Y0, C.well);
    for (r = 1; r < 6; r++) {   // as on EDIT: a line between the rows, a thicker one before VIBRATO
        y = rowY(r) - (r === 4 ? GG : RG) / 2;
        ln(X0 + 4, y, PX0 - 4.5, y, C.panel, r === 4 ? 1.5 : 0.8); ln(PX1 + 4.5, y, X1 - 4, y, C.panel, r === 4 ? 1.5 : 0.8);
    }
    for (r = 0; r < 6; r++) drawRow(r);
    var S = [PX0, PX1, FX - 4.5, VX - 4.5];
    for (r = 0; r < 4; r++) ln(S[r], Y0 + 3, S[r], Y1 - 3, C.divider, 0.8);
    drawPad();
}

// ---- the mouse
function inPad(x, y) { return Math.abs(x - PCX) <= PR + DOT_R && y >= Y0 && y <= PCY + PR + DOT_R; }
function put(x, y) {   // the dot under the mouse (the pad's own square)
    var v = [clamp((x - PCX) / PR, -1, 1) * 50 + 50, clamp((PCY - y) / PR, -1, 1) * 50 + 50], N = ["padx", "pady"];
    for (var k = 0; k < 2; k++) if (Math.abs(v[k] - pad[k]) > 1e-4) { pad[k] = v[k]; outlet(0, "p", N[k], v[k]); }
    mgraphics.redraw();
}
function onclick(x, y) {
    drag = false; grab = null;
    if (x >= RX && x <= RX + RW && y >= BY && y <= BY + BH) {
        for (var l = 0; l < 6; l++) if (Math.abs(turn[l] - TURN0[l]) > 1e-4) outlet(0, "p", TURN_M[l], TURN0[l]);
        lit = true; unlight.cancel(); unlight.schedule(150); mgraphics.redraw();
        return;
    }
    if (x >= LPX && x < LPX + 2 * LPW && y >= BY && y <= BY + BH) { outlet(0, "p", "padloop", x < LPX + LPW ? 0 : 1); return; }
    var t = turnAt(x, y);
    if (t >= 0) { grab = { l: t, v: turn[t], x: x, y: y, moved: false }; return; }
    if (inPad(x, y)) { drag = true; put(x, y); }
}
function turnAt(x, y) {   // a TURN cell
    if (x < TX || x > TX + TW) return -1;
    for (var r = 0; r < 6; r++) if (y >= cellY(r) && y <= cellY(r) + CH) return ROW_LANE[r];
    return -1;
}
function round360(v) { v = Math.round(v) % 360; return v < 0 ? v + 360 : v; }
function turnDrag(x, y, but, fine) {   // up or right: on round; shift: finer
    var g = grab, k = fine ? 0.2 : 1;
    g.v += ((x - g.x) - (y - g.y)) * k; g.x = x; g.y = y;
    var v = round360(g.v);
    if (but && v !== turn[g.l]) { turn[g.l] = v; g.moved = true; outlet(0, "live", TURN_M[g.l], v); mgraphics.redraw(); }
    if (!but) { grab = null; if (g.moved) outlet(0, "p", TURN_M[g.l], turn[g.l]); }
}
onclick.local = 1;
function ondrag(x, y, but, cmd, shift) {
    if (grab) { turnDrag(x, y, but, shift); return; }
    if (!drag) return;
    if (!but) { drag = false; return; }
    put(x, y);
}
ondrag.local = 1;
function ondblclick(x, y) {
    var t = turnAt(x, y);
    grab = null;
    if (t >= 0) { outlet(0, "p", TURN_M[t], TURN0[t]); return; }
    if (inPad(x, y)) { drag = false; put(PCX, PCY); }
}
ondblclick.local = 1;
function laneAt(x, y) {   // a row (its bar or its cells), or on the pad the line or name under the mouse
    var r, l, i, best = -1, near = 4;
    if (x < PX0 || x > PX1) { for (r = 0; r < 6; r++) if (y >= rowY(r) && y < rowY(r) + RH) return ROW_LANE[r]; return -1; }
    if (!measured) return -1;
    var L = labels();
    for (i = 0; i < 6; i++) if (x >= L[i][1] - 1 && x <= L[i][1] + L[i][3] + 1 && y >= L[i][2] - 5 && y <= L[i][2] + 1.5) return L[i][0];
    for (l = 0; l < 6; l++) {
        var d = dirOf(l), u = (x - PCX) * d[0] + (y - PCY) * d[1], v = Math.abs((y - PCY) * d[0] - (x - PCX) * d[1]);
        if (u > 6 && u < PR + 4 && v < near) { near = v; best = l; }
    }
    return best;
}
function over(l) { if (l === hover) return; hover = l; outlet(0, "hover", l); mgraphics.redraw(); }
function onidle(x, y) { over(laneAt(x, y)); }
onidle.local = 1;
function onidleout(x, y) {   // (onto a Live control over this view: still on that row)
    if (x > 1 && x < W - 1 && y > 1 && y < H - 1) { over(laneAt(x, y)); return; }
    over(-1);
}
onidleout.local = 1;

function anything() {
    var a = arrayfromargs(arguments), name = messagename, i;
    if (a.length < 1) return;
    if (name === "padpos") {
        var moved = false;
        for (i = 0; i < 6 && 3 * i + 2 < a.length; i++) {
            if (own[i] !== a[3 * i] || out[i] !== a[3 * i + 1] || wrap[i] !== a[3 * i + 2]) moved = true;
            own[i] = a[3 * i]; out[i] = a[3 * i + 1]; wrap[i] = a[3 * i + 2];
        }
        if (moved && shown) mgraphics.redraw();
        return;
    }
    if (name === "page") { shown = Math.round(a[0]) === PAD; drag = false; grab = null; if (shown) mgraphics.redraw(); return; }
    if (name === "hover") { i = Math.round(a[0]); if (i !== hover) { hover = i; mgraphics.redraw(); } return; }
    if (name === "padx" || name === "pady") { i = name === "pady" ? 1 : 0; if (pad[i] === a[0]) return; pad[i] = a[0]; }
    else if (name === "padloop") loop = Math.round(a[0]) ? 1 : 0;
    else if ((i = TURN_M.indexOf(name)) >= 0) { if (grab && grab.l === i) return; turn[i] = a[0]; }
    else if ((i = FOL_M.indexOf(name)) >= 0) fol[i] = a[0];
    else if ((i = CUR_M.indexOf(name)) >= 0) cur[i] = a[0];
    else return;
    mgraphics.redraw();
}
