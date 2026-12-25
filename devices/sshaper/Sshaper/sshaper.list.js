// sshaper.list.js - the lanes' shelves and a lane's tools (jsui in the background layer; Max 8 / ES5: no let, const,
// arrows, classes or template strings; plain ASCII). 24a (user 12-23 .. 12-24, mockups pages_v4 and tools_v13): the box
// is 202 x 169 at the device's (26, 0) while a lane's page is open; on FILTER, AMP, EDIT and PAD the page script makes it
// NARROW_W wide, the shelves alone.
//   the shelves (x 0.6 .. 97.6), six, TIMBRE REVOICE VOWEL FM, a gap, VIBRATO AMP: the name, the M (mute; not TIMBRE; lit
//     amber while muted), the POS knob (a see-through Tiny live.dial over it; dim on Path / Seq, where it does
//     nothing), the mode's word (a click: the next of Drag, Path, Seq), the ORDER arrow (a click: the next of up, down,
//     random; dim on Drag, where it does nothing). A click anywhere else on a shelf opens the lane's page; its shelf has
//     the blue bar and runs on into its tools;
//   the tools (x 100.6 .. 200.6), three a lane: ADD, RE-BLEND (25b: as much as before, rolled anew; the amount: how much of
//     it changes) and the lane's take-away. Each is a cell with its word, its amount in its own unit and a picture that
//     redraws with the amount: exactly nine bars; RE-BLEND's is a ring of two arrows with a small mark in it. A press on
//     the picture sets the amount to that place (the picture's left edge the least, its right edge the most) and a drag
//     goes on from there; a press on the word's row only picks the tool; a double-click: its usual amount. The blue fill
//     and the white mark end at the amount's place. Blue: what the picked tool does; light grey: the same in the others;
//     dark grey: what it leaves alone. One tool is always picked (each lane keeps its own, and its amounts, until the
//     device is loaded again or Reset); a press on the SPECTRUM uses it.
//
// in:  page <0..4> (a lane, FILTER, AMP, EDIT, PAD), mode, mmode, amode, rvmode, vwmode, svmode <0..2>, order, morder,
//      aorder, rvorder, vworder, svorder <0..2>, tpos, mpos, apos, rvpos, vwpos, svpos <0..100>, mmute, amute, rvmute,
//      vwmute, svmute <0|1>, reset (Reset: the tools as at first), hover <lane> (24b: a row of the PAD under the mouse; -1 none); anything else is ignored
// out 0: focus <lane> (the points' view); out 1: tool <lane> <action> <amount> (the SPECTRUM); out 2: p page 0, p <x>mute
//        <0|1>, p <mode name> <0..2>, p <order name> <0..2> (to the hidden parameters, which echo back),
//        hover <lane> (24b: the shelf under the mouse, -1 none: the PAD lights the lane too)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 3;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var SANS = "Ableton Sans Medium", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), open: hex("#18191b"), over: hex("#242427"),
    text: hex("#efeeef"), label: hex("#b7b7b8"), mid: hex("#969698"), track: hex("#4b4c4e"), accent: hex("#469bc5"),
    mute: hex("#e2a83a"), offRing: hex("#303133"), offNeedle: hex("#545557"), offArrow: hex("#424346"),
    cell: hex("#1a1c1d"), same: hex("#767779"), does: hex("#b8b9bb")
};

// layout (1x, this box's own coordinates = the device's minus (26, 0); tools/build_device.py checks W, H and places the
// Live controls from these)
var W = 202, H = 169, NARROW_W = 100;
var BOX_X = 26, BOX_Y = 0;
var Y0 = 6.4, Y1 = 162.6;                                          // the shelves' top and foot (the pages' too)
var LIST_X0 = 0.6, LIST_X1 = 97.6, TOOL_X0 = 100.6, TOOL_X1 = 200.6;
var RH = 24.2, RG = 1.5, GG = 5;                                   // a shelf, the gap, the gap between the two groups
var NAME_DX = 4, MUTE_S = 10.4, MUTE_H = 11, POS_DX = 61, MODE_DX = 71.8, ORDER_DX = 90.6;   // on a shelf, from its left edge (POS, ORDER: their centres)
var MODE_X0 = 69.8, MODE_X1 = 84.2;                                  // the mode word's room to click, then the arrow's
var POS_R = 7.5, POS_W = 15, POS_H = 15;                           // the POS knob and its Tiny live.dial (build_device.py)
// the rows top to bottom: the engine's lane numbers (0 TIMBRE, 1 VIBRATO, 2 AMP, 3 REVOICE, 4 VOWEL, 5 FM)
var ROW_LANE = [0, 3, 4, 5, 1, 2];
var NAME = ["TIMBRE", "VIBRATO", "AMP", "REVOICE", "VOWEL", "FM"];
var RE = "RE-BLEND";
var TOOLS = [["ADD", RE, "PRUNE"], ["ADD", RE, "CALM"], ["ADD", RE, "CALM"], ["ADD", RE, "RETURN"], ["ADD", RE, "FLATTEN"], ["ADD", RE, "LESS"]];
var USUAL = [[0.6, 0.5, 0.4], [0.6, 0.5, 0.5], [0.667, 0.5, 0.5], [0.55, 0.5, 0.5], [0.375, 0.5, 0.5], [0.226, 0.5, 0.5]];   // each tool's amount at first (mockup tools_v13)
var PIC_DX = 8.4, PIC_W = 83.2, WORD_H = 17;                       // a cell's picture, from its left edge: the whole amount over its width; the word's row
var MODE_M = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode"];
var ORDER_M = ["order", "morder", "aorder", "rvorder", "vworder", "svorder"];
var POS_M = ["tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"];
var MUTE_M = ["", "mmute", "amute", "rvmute", "vwmute", "svmute"];   // (21a; TIMBRE none: user 12-16)
var MODE_T = ["Drag", "Path", "Seq"];
var SOUND = 0, FILTER = 1, AMP = 2, EDIT = 3;

var page = 0, lane = 0;
var mode = [0, 0, 0, 0, 0, 0], order = [0, 0, 0, 0, 0, 0], pos = [0, 0, 0, 0, 0, 0], mute = [0, 0, 0, 0, 0, 0];
var pickd, amt;                                                    // each lane's picked tool, each tool's amount
function usual() { pickd = [0, 0, 0, 0, 0, 0]; amt = []; for (var l = 0; l < 6; l++) amt.push(USUAL[l].slice(0)); }
usual();
var hover = -1;                                                    // the shelf under the mouse
var drag = null;                                                   // a tool's amount being set by the mouse: {l, i}

function rowY(r) { return Y0 + r * (RH + RG) + (r >= 4 ? GG - RG : 0); }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { if (w <= 0 || h <= 0) return; col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function poly(pts, c, w) {
    col(c); mgraphics.set_line_width(w); mgraphics.new_path();
    for (var i = 0; i < pts.length; i++) { if (i) mgraphics.line_to(pts[i][0], pts[i][1]); else mgraphics.move_to(pts[i][0], pts[i][1]); }
    mgraphics.stroke();
}
function text(s, x, y, size, c, face, align, sp) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = align ? mgraphics.text_measure(s)[0] : 0, xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }

// ---- a shelf's parts
function ring(x, y, v, live) {   // POS: blue from its start on a Drag lane; dim where it does nothing
    var a0 = Math.PI * 0.75, a1 = Math.PI * 2.25, a = a0 + (a1 - a0) * clamp(v, 0, 1);
    col(live ? C.track : C.offRing); mgraphics.set_line_width(1.4); mgraphics.new_path(); mgraphics.arc(x, y, POS_R, a0, a1); mgraphics.stroke();
    if (live && v > 0.002) { col(C.accent); mgraphics.new_path(); mgraphics.arc(x, y, POS_R, a0, a); mgraphics.stroke(); }
    poly([[x + Math.cos(a) * 1.3, y + Math.sin(a) * 1.3], [x + Math.cos(a) * POS_R, y + Math.sin(a) * POS_R]], live ? C.text : C.offNeedle, 1.1);
}
// 25a (user 12-25: every M as big as a 12 dB box, in line, the same room on both sides): where the M starts on a shelf,
function muteDx() {   // midway between the longest muted lane's name and the POS ring, in the font as drawn
    mgraphics.select_font_face(BOLD); mgraphics.set_font_size(6.2);
    var w = 0; for (var l = 1; l < 6; l++) { var q = 0, n = NAME[l]; for (var i = 0; i < n.length; i++) q += mgraphics.text_measure(n.charAt(i))[0]; w = Math.max(w, q + 0.25 * (n.length - 1)); }
    var a = NAME_DX + w, b = POS_DX - POS_R - 0.7;
    return (a + b - MUTE_S) / 2;
}
var mDx = 40;                                                      // (measured on every paint: a click only reads it)
function muteBox(x, y, on) {   // (21a) lit amber while muted, the letter a shape so it sits centred (user 12-16)
    if (on) rect(x, y, MUTE_S, MUTE_H, C.mute); else frame(x, y, MUTE_S, MUTE_H, C.track, 0.8);
    poly([[x + 2.9, y + 7.8], [x + 2.9, y + 3.2], [x + 5.2, y + 5.9], [x + 7.5, y + 3.2], [x + 7.5, y + 7.8]], on ? C.bg : C.label, 0.9);
}
function arrow(k, x, y, c) {   // ORDER: up, down, random (a shuffle, as EDIT's GLOBAL)
    if (k < 2) {
        var s = k === 0 ? 1 : -1;
        poly([[x, y + 4.7 * s], [x, y - 4.7 * s]], c, 1);
        poly([[x - 3, y - 1.7 * s], [x, y - 4.7 * s], [x + 3, y - 1.7 * s]], c, 1);
        return;
    }
    var q = 2.45, a = 3.4, t = 1.8;
    poly([[x - a, y + q], [x + a, y - q]], c, 1); poly([[x - a, y - q], [x - 0.8, y - 0.7]], c, 1); poly([[x + 0.8, y + 0.7], [x + a, y + q]], c, 1);
    poly([[x + a - t, y - q], [x + a, y - q], [x + a, y - q + t]], c, 1); poly([[x + a - t, y + q], [x + a, y + q], [x + a, y + q - t]], c, 1);
}
function drawShelves() {
    mDx = muteDx();
    for (var r = 0; r < 6; r++) {
        var l = ROW_LANE[r], y = rowY(r), m = y + RH / 2, op = l === lane && page === SOUND, hv = r === hover, live = mode[l] === 0;
        var c = op || hv ? C.label : C.mid;
        rect(LIST_X0, y, (op ? TOOL_X0 : LIST_X1) - LIST_X0, RH, op ? C.open : hv ? C.over : C.well);
        if (op) rect(LIST_X0, y, 1.6, RH, C.accent);
        text(NAME[l], LIST_X0 + NAME_DX, m + 2.2, 6.2, op || hv ? C.text : C.label, BOLD, 0, 0.25);
        if (l !== 0) muteBox(LIST_X0 + mDx, m - MUTE_H / 2, mute[l]);
        ring(LIST_X0 + POS_DX, m + 0.5, pos[l] / 100, live);
        text(MODE_T[mode[l]], LIST_X0 + MODE_DX, m + 2.1, 5.8, c, SANS, 0);
        arrow(order[l], LIST_X0 + ORDER_DX, m, live ? C.offArrow : c);
    }
}

// ---- the tools
// how much of what is there a tool takes at an amount (brain.h thickShare for ADD and PRUNE on TIMBRE, shape.h takeShare)
function share(l, a) { var lo = l === 0 ? 0.1 : 0.15; return lo + (1 - lo) * a; }
var BARS = [[2, "2 bars"], [1, "1 bar"], [0.5, "1/2"], [0.25, "1/4"], [0.125, "1/8"], [0.0625, "1/16"], [0.03125, "1/32"]];
function amountT(l, i, a) {   // as show.h amountWord (tools/tests/display_test.cpp checks that one against the engine)
    if (l === 0 || i) return Math.round(share(l, a) * 100) + " %";
    if (l === 1) return (0.4 * Math.pow(0.125, a)).toFixed(2) + " s";
    if (l === 3) return (1 + Math.round(11 * a)) + " st";
    if (l === 4) return (2 + Math.round(8 * a)) + " peaks";
    if (l === 5) return "h" + (1 + Math.round(31 * a));
    var v = 2 * Math.pow(1 / 64, a), best = 0;   // AMP: the nearest note length
    for (var k = 1; k < BARS.length; k++) if (Math.abs(Math.log(BARS[k][0] / v)) < Math.abs(Math.log(BARS[best][0] / v))) best = k;
    return (Math.abs(Math.log(BARS[best][0] / v) / Math.LN2) < 0.06 ? "" : "~") + BARS[best][1];
}
function toolRect(l, i) {   // a tool's cell, level with the shelves beside it
    var r = 6 / TOOLS[l].length, y = rowY(r * i);
    return [TOOL_X0, y, TOOL_X1 - TOOL_X0, rowY(r * i + r - 1) + RH - y];
}
function lerp(a, b, t) { return a + (b - a) * t; }
function soft(t) { t = clamp(t, 0, 1); return t * t * (3 - 2 * t); }
var HILLS = [[0.15, 0.55, 1, 0.55, 0.15, 0.55, 1, 0.55, 0.15], [0.15, 1, 0.15, 0.15, 1, 0.15, 0.15, 1, 0.15], [0.15, 1, 0.15, 1, 0.15, 1, 0.15, 1, 0.15]];
var SWELL = [[0.12, 0.3, 0.56, 0.86, 1, 0.86, 0.56, 0.3, 0.12]].concat(HILLS);
var STUB = 0.07, BAR_W = 3.2;                                      // a tone that is not there: a stub, so there are always nine
var T_ADD = [1, 3, 0, 2], T_PRUNE = [0, 3, 6, 1, 4, 7, 2, 5, 0], FAN = [1, 0.72, 0.5, 0.32, 0.18];
// the picture: nine bars in x .. x + w, y .. y + h; what the tool changes it changes bar by bar, in the colour N
function nine(l, i, a, N, x, y, w, h) {
    if (i === 1) { reRing(l, share(l, a), N, x + w / 2, y + h / 2); return; }
    var S = C.same, turn = function (j, n) { return soft(share(l, a) * n - j); };
    var bar = function (cx, k, c, lift) { rect(cx - BAR_W / 2, y + h - (lift || 0) - h * k, BAR_W, h * k, c); };
    for (var k = 0; k < 9; k++) {
        var cx = x + 1.6 + k * (w - 3.2) / 8, odd = k % 2, j = k >> 1, g, t, b, e, z;
        if (l === 0 && i === 0) { g = odd ? turn(T_ADD[j], 4) : 1; bar(cx, lerp(STUB, 1 - 0.075 * k, g), odd && g > 0.02 ? N : S); }
        else if (l === 0) { g = k ? turn(T_PRUNE[k], 8) : 0; bar(cx, lerp(1 - 0.075 * k, STUB, g), g > 0.5 ? N : S); }
        else if (l === 3) {   // every other bar lifted by the semitones
            g = odd ? (i ? 1 - turn(j, 4) : 1) : 0; t = i ? 9 : 1 + Math.round(11 * a);
            bar(cx, 0.55, odd && !(i && g > 0.5) ? N : S, h * 0.45 * t / 12 * g);
        } else if (l === 4) {   // hills
            t = a * 2; b = Math.min(1, Math.floor(t)); e = i ? HILLS[0][k] : lerp(HILLS[b][k], HILLS[b + 1][k], soft(t - b)); g = i ? turn(k, 9) : 0;
            bar(cx, lerp(e, 0.5, g), i && g <= 0.5 ? S : N);
        } else if (l === 5) {   // a tone and the ones it makes, further and further out
            z = Math.abs(k - 4); g = i && z ? turn(4 - z, 4) : 0;
            bar(i ? cx : x + w / 2 + (k - 4) * lerp(4.6, 10, a), lerp(FAN[z], STUB, g), z === 0 || (i && g <= 0.5) ? S : N);
        } else if (l === 1) { g = i ? turn(k, 9) : 0; bend(cx, y, h, 2.3 * (1 - g), i ? 2 : lerp(1, 4, a), i && g <= 0.5 ? S : N); }
        else {   // AMP: loud and quiet, both ways from the middle
            t = a * 3; b = Math.min(2, Math.floor(t)); e = i ? SWELL[1][k] : lerp(SWELL[b][k], SWELL[b + 1][k], soft(t - b)); g = i ? turn(k, 9) : 0;
            z = h * lerp(e, 0.55, g); rect(cx - BAR_W / 2, y + (h - z) / 2, BAR_W, z, i && g <= 0.5 ? S : N);
        }
    }
}
function bend(cx, y, h, amp, n, c) {   // a bar bent n times to and fro
    if (amp < 0.02) { rect(cx - BAR_W / 2, y, BAR_W, h, c); return; }
    var m = 40, k, t;
    col(c); mgraphics.new_path();
    for (k = 0; k <= m; k++) { t = k / m; if (k) mgraphics.line_to(cx - BAR_W / 2 + amp * Math.sin(2 * Math.PI * n * t), y + h * t); else mgraphics.move_to(cx - BAR_W / 2, y); }
    for (k = m; k >= 0; k--) { t = k / m; mgraphics.line_to(cx + BAR_W / 2 + amp * Math.sin(2 * Math.PI * n * t), y + h * t); }
    mgraphics.close_path(); mgraphics.fill();
}
// RE-BLEND (user 12-25: mockup recast_v7), the middle tool of every lane: a ring of two arrows that makes half a turn and fills
// with the amount, and in it one small mark in the lane's own manner that goes from an old one to a new one; f: 0 .. 1
function reRing(l, f, N, cx, cy) {
    var r = 12.4, P = Math.PI, k, g, a0, a1;
    for (k = 0; k < 2; k++) {
        a0 = -P * 0.9 + (k + f) * P; a1 = a0 + P * 0.68; g = clamp(f * 2 - k, 0, 1);
        arcTo(cx, cy, r, a0, a1, C.same);
        if (g > 0.02) arcTo(cx, cy, r, a0, lerp(a0, a1, g), N);
        head(cx + r * Math.cos(a1), cy + r * Math.sin(a1), a1 + P / 2 + 0.1, 3.4, g > 0.97 ? N : C.same);
    }
    reMark(l, cx, cy, 14.4, 10.4, f, N);
}
function arcTo(cx, cy, r, a0, a1, c) { col(c); mgraphics.set_line_width(1.5); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a1); mgraphics.stroke(); }
function head(px, py, ang, z, c) {
    col(c); mgraphics.new_path(); mgraphics.move_to(px + z * Math.cos(ang), py + z * Math.sin(ang));
    mgraphics.line_to(px + z * 0.9 * Math.cos(ang + 2.3), py + z * 0.9 * Math.sin(ang + 2.3)); mgraphics.line_to(px + z * 0.9 * Math.cos(ang - 2.3), py + z * 0.9 * Math.sin(ang - 2.3)); mgraphics.close_path(); mgraphics.fill();
}
function mix(a, b, t) { return [lerp(a[0], b[0], t), lerp(a[1], b[1], t), lerp(a[2], b[2], t)]; }
var RE_MARK = [   // five parts each: the old one, the new one
    [[1, 0.72, 0.5, 0.34, 0.22], [0.36, 1, 0.5, 0.86, 0.62]], null,
    [[0.28, 0.64, 1, 0.64, 0.28], [1, 0.36, 0.72, 0.24, 0.86]],
    [[0, 0.25, 0.5, 0.75, 1], [0.75, 0.25, 1, 0, 0.5]]
];
// the mark in the ring: the change goes through it from left to right, white the old, N the new
function reMark(l, cx, cy, w, h, f, N) {
    var A = C.text, x0 = cx - w / 2, y1 = cy + h / 2, b = 2, k, q, u, v, g, z, py, px, ox, oy, ph = 0, m = 72;
    var at = function (u, wd) { return soft((f * (1 + wd) - u) / wd); };
    if (l === 1 || l === 4) {
        mgraphics.set_line_width(1.6);
        for (q = 0; q <= m; q++) {
            u = q / m; g = at(u, 0.3); px = x0 + w * u;
            if (l === 1) { py = cy - h * lerp(0.3, 0.46, g) * Math.sin(2 * Math.PI * ph); ph += lerp(1.5, 3.5, g) / m; }
            else {
                v = 0.45 * Math.exp(-Math.pow((u - 0.2) / 0.12, 2)) + Math.exp(-Math.pow((u - 0.7) / 0.15, 2));
                z = Math.exp(-Math.pow((u - 0.28) / 0.13, 2)) + 0.6 * Math.exp(-Math.pow((u - 0.82) / 0.1, 2));
                py = y1 - 0.8 - (h - 1.6) * Math.min(1, lerp(v, z, g));
            }
            if (q) { col(mix(A, N, g)); mgraphics.new_path(); mgraphics.move_to(ox, oy); mgraphics.line_to(px + 0.12, py); mgraphics.stroke(); }
            ox = px; oy = py;
        }
        return;
    }
    if (l === 5) {   // FM: the tone stays, its side tones go out, the outer pair first
        rect(cx - 1, y1 - h, 2, h, A);
        for (q = 1; q < 3; q++) {
            g = at((2 - q) * 0.45 + 0.2, 0.35); z = q === 1 ? lerp(2.6, 3.9, g) : lerp(5.2, w / 2 - 0.7, g); v = h * (q === 1 ? lerp(0.62, 0.3, g) : lerp(0.26, 0.72, g));
            for (k = -1; k < 2; k += 2) rect(cx + k * z - 0.75, y1 - v, 1.5, v, mix(A, N, g));
        }
        return;
    }
    for (k = 0; k < 5; k++) {
        g = at(k / 5 + 0.1, l === 3 ? 0.06 : 0.3); v = lerp(RE_MARK[l][0][k], RE_MARK[l][1][k], g); px = x0 + k * (w - b) / 4;
        if (l === 3) rect(px - 0.45, y1 - 2 - (h - 2) * v, b + 0.9, 2, mix(A, N, g));
        else if (l === 2) rect(px, cy - h * v / 2, b, h * v, mix(A, N, g));
        else rect(px, y1 - h * v, b, h * v, mix(A, N, g));
    }
}
// where the amount is (user 12-24: B of mockup tool_mark_v1): a blue fill behind the picture up to it, as the sliders on
// EDIT, and a white mark at the foot
function amountX(a) { return PIC_DX + PIC_W * clamp(a, 0, 1); }
function amountFill(q, a) { rect(q[0], q[1], amountX(a), q[3], C.accent, 0.16); }
function mark(q, a) { rect(clamp(q[0] + amountX(a) - 0.7, q[0] + PIC_DX, q[0] + PIC_DX + PIC_W - 1.4), q[1] + q[3] - 3, 1.4, 2.2, C.text); }
function drawTools() {
    for (var i = 0; i < TOOLS[lane].length; i++) {
        var q = toolRect(lane, i), on = pickd[lane] === i, h = q[3] < 60 ? 24 : 42;
        rect(q[0], q[1], q[2], q[3], on ? C.cell : C.well);
        amountFill(q, amt[lane][i]);
        if (on) rect(q[0], q[1], 1.6, q[3], C.accent);
        text(TOOLS[lane][i], q[0] + 6, q[1] + 12.6, 6.2, on ? C.text : C.label, BOLD, 0, 0.25);
        text(amountT(lane, i, amt[lane][i]), q[0] + q[2] - 6, q[1] + 12.6, 6, on ? C.text : C.mid, MONO, 2);
        nine(lane, i, amt[lane][i], on ? C.accent : C.does, q[0] + PIC_DX, q[1] + q[3] - 7.5 - h, PIC_W, h);
        mark(q, amt[lane][i]);
    }
}
function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 4, W, 161, C.panel);
    drawShelves();
    if (page === SOUND) drawTools();
}

function sendTool() { outlet(1, "tool", lane, pickd[lane], amt[lane][pickd[lane]]); }
function pick(l) {
    if (l === lane) return;
    lane = l; drag = null;
    outlet(0, "focus", l);
    sendTool();
    mgraphics.redraw();
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename, i, v;
    if (name === "page") { page = Math.round(a[0]); drag = null; if (page === SOUND) sendTool(); mgraphics.redraw(); return; }
    if (name === "hover") { i = Math.round(a[0]) < 0 ? -1 : ROW_LANE.indexOf(Math.round(a[0])); if (i !== hover) { hover = i; mgraphics.redraw(); } return; }
    if (name === "reset") { usual(); drag = null; sendTool(); mgraphics.redraw(); return; }
    if ((i = MODE_M.indexOf(name)) >= 0) { v = clamp(Math.round(a[0]), 0, 2); if (v !== mode[i]) { mode[i] = v; mgraphics.redraw(); } return; }
    if ((i = ORDER_M.indexOf(name)) >= 0) { v = clamp(Math.round(a[0]), 0, 2); if (v !== order[i]) { order[i] = v; mgraphics.redraw(); } return; }
    if ((i = POS_M.indexOf(name)) >= 0) { if (a[0] !== pos[i]) { pos[i] = a[0]; mgraphics.redraw(); } return; }
    if (name !== "" && (i = MUTE_M.indexOf(name)) > 0) { v = Math.round(a[0]) ? 1 : 0; if (v !== mute[i]) { mute[i] = v; mgraphics.redraw(); } return; }
}

function shelfAt(x, y) {
    if (x < LIST_X0 || x > LIST_X1) return -1;
    for (var r = 0; r < 6; r++) if (y >= rowY(r) && y < rowY(r) + RH) return r;
    return -1;
}
function toolAt(x, y) {
    if (page !== SOUND) return -1;
    for (var i = 0; i < TOOLS[lane].length; i++) { var q = toolRect(lane, i); if (x >= q[0] && x <= q[0] + q[2] && y >= q[1] && y < q[1] + q[3]) return i; }
    return -1;
}
function onclick(x, y) {
    drag = null;
    var r = shelfAt(x, y);
    if (r >= 0) {
        var l = ROW_LANE[r], dx = x - LIST_X0;
        // (22a: the M is this view's, a hidden parameter behind it: a Live toggle flipped at load; the mode and ORDER as it)
        if (l !== 0 && dx >= mDx - 1.5 && dx <= mDx + MUTE_S + 1.5) { outlet(2, "p", MUTE_M[l], mute[l] ? 0 : 1); return; }
        if (Math.abs(dx - POS_DX) <= POS_R + 1) return;   // (the POS knob is the Live dial's)
        if (dx >= MODE_X0 && dx < MODE_X1) { outlet(2, "p", MODE_M[l], (mode[l] + 1) % 3); return; }
        if (dx >= MODE_X1) { outlet(2, "p", ORDER_M[l], (order[l] + 1) % 3); return; }
        pick(l);
        if (page !== SOUND) outlet(2, "p", "page", SOUND);
        return;
    }
    var i = toolAt(x, y);
    if (i < 0) return;
    pickd[lane] = i;
    sendTool();
    mgraphics.redraw();
    if (y < toolRect(lane, i)[1] + WORD_H) return;   // (the word's row: picked, its amount as it was)
    drag = { l: lane, i: i };
    setAmount(lane, i, amountAt(x));
}
function amountAt(x) { return clamp((x - TOOL_X0 - PIC_DX) / PIC_W, 0, 1); }
onclick.local = 1;
function setAmount(l, i, a) {
    a = clamp(a, 0, 1);
    if (a === amt[l][i]) return;
    amt[l][i] = a;
    sendTool();
    mgraphics.redraw();
}
function ondrag(x, y, but) {
    if (!drag) return;
    if (drag.l === lane) setAmount(drag.l, drag.i, amountAt(x));
    if (!but) drag = null;
}
ondrag.local = 1;
function ondblclick(x, y) {   // a tool: its usual amount again
    var i = toolAt(x, y);
    drag = null;
    if (i >= 0) setAmount(lane, i, USUAL[lane][i]);
}
ondblclick.local = 1;
function over(r) { if (r === hover) return; hover = r; outlet(2, "hover", r < 0 ? -1 : ROW_LANE[r]); mgraphics.redraw(); }
function onidle(x, y) { over(shelfAt(x, y)); }
onidle.local = 1;
function onidleout() { over(-1); }
onidleout.local = 1;
