// sshaper.list.js - the lane list and the tool column (build 15c, the redesign, user 12-15, mockup redesign_v4; jsui in
// the background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is
// 210 x 142 at the device's (0, 27) on the SOUND and RANDOM pages; 15d (mockup v5): on FILTER and AMP the page script
// makes it NARROW_W wide, the list alone, and a lane's click there opens its tools (the SOUND page). Every lane has two
// slot rows (REVOICE: KEY / SCALE, then CURVE); each Roll a count box ("x16": 1, 2, 4 .. 64) sent with it:
//   the lane list (x 8 .. 92): six rows, TIMBRE REVOICE VOWEL FM, a gap, PITCH MOD AMP; each its name, its mode and
//     points, a small POS and its POS knob (a see-through Tiny live.dial over it); a click on a row picks the lane (the
//     chosen row runs on into the tool column);
//   SOUND page, the tool column (x 96 .. 206): the lane's name, its tools (a word, a wedge from its low word to its high
//     word: a click arms the tool at that amount, a click on the armed one at its place disarms), a divider, the
//     lane's extra slot (TIMBRE INHARMONIC FADE, REVOICE KEY / SCALE, VOWEL and FM STRENGTH; PITCH MOD and AMP an empty
//     frame, so every lane's layout is the same), its mode (Drag / Road / Seq) and its ORDER (up / down / random);
//   RANDOM page, the tool column: RANDOM COMMIT's and RANDOM ACTION's Roll (to sshaper.random.js, which knows the
//     switches), Road / Seq under ACTION's Roll (13b: all six lanes' modes).
// The extra slot's controls, the mode and the ORDER are Live controls laid over this view (see-through, a lane's own
// set shown while it is picked): this view places nothing, it shows and hides them by [thispatcher] script.
//
// in:  page <0..3> (SOUND, FILTER, AMP, RANDOM), mode, mmode, amode, rvmode, vwmode, svmode <0..2>, order, morder,
//      aorder, rvorder, vworder, svorder <0..2>, tpos, mpos, apos, rvpos, vwpos, svpos <0..100>, fade <%>, fmamt <%>,
//      vowamt <%>, rvcurve <%> (15d), line <lane> <count> <cursor> (sshaper~; its other messages are ignored), reset (the header's Reset:
//      the tool disarmed)
// out 0: script show / hide <varname> (to [thispatcher]); out 1: focus <lane> (the line view); out 2: tool <lane>
//        <action> <amount> (the SPECTRUM strip; lane -1: none armed); out 3: roll <0|1> <n>, p <mode name> <1|2> (RANDOM),
//        p page 0 (15d: a lane's click on FILTER / AMP)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 4;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), sel: hex("#18191b"), divider: hex("#2e2e30"),
    rule: hex("#202123"), text: hex("#efeeef"), label: hex("#b7b7b8"), dim: hex("#6a6b6d"), track: hex("#4b4c4e"),
    accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates = the device's minus (0, 27); tools/build_device.py checks W, H and places
// the Live controls from these)
var W = 210, H = 142, PANEL_H = 138;
var BOX_X = 0, BOX_Y = 27;
var LIST_X0 = 8, LIST_X1 = 92, TOOL_X0 = 96, TOOL_X1 = 206;
var RH = 20.3, RG = 1.5, GG = 5;                                   // a row, the gap, the gap between the two groups
var POS_DX = 10.5, POS_R = 7.5;                                    // the POS knob: its centre LIST_X1 - POS_DX
var POS_W = 15, POS_H = 15;                                        // its Tiny live.dial (build_device.py)
var BOT = 133;                                                     // the columns' foot (device y 160)
var LY0 = 14, LY1 = 70;                                            // the tools' area (the same on every lane; 15d: ends at 70)
var SLOT_Y = 74, SLOT2_Y = 89, SLOT_H = 14, MODE_Y = 105, ORDER_Y = 119, SEG_H = 12;   // (15d: two slot rows on every lane)
var NARROW_W = 96;                                                 // (15d) FILTER / AMP: the box is the list only (build_device.py LISTN_R)
var IN_X = 100, IN_W = 102;                                        // the tool column's inner edges (TOOL_X0 + 4, TOOL_X1 - TOOL_X0 - 8: check_view.js)
var KEY_LW = 22;                                                   // KEY / SCALE: the word's room before the live.menu
// the rows top to bottom: the engine's lane numbers (0 TIMBRE, 1 PITCH MOD, 2 AMP, 3 REVOICE, 4 VOWEL, 5 FM)
var ROW_LANE = [0, 3, 4, 5, 1, 2];
var NAME = ["TIMBRE", "PITCH MOD", "AMP", "REVOICE", "VOWEL", "FM"];
var TOOLS = [[["ADD", "sparse", "thick"], ["BLEND", "simple", "rich"], ["PRUNE", "few", "all"]],
             [["ADD", "slow", "fast"], ["CALM", "few", "all"]],
             [["ADD", "slow", "fast"], ["CALM", "few", "all"]],
             [["ADD", "near", "octave"], ["RETURN", "few", "many"]],
             [["ADD", "broad", "comb"], ["FLATTEN", "a little", "flat"]],
             [["ADD", "h1", "h32"], ["LESS", "few", "all"]]];
var MODE_M = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode"];
var ORDER_M = ["order", "morder", "aorder", "rvorder", "vworder", "svorder"];
var POS_M = ["tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"];
// the Live controls' varnames (tools/build_device.py VARNAME)
var MODE_N = ["Mode", "sh_mmode", "sh_amode", "sh_rvmode", "sh_vwmode", "sh_svmode"];
var ORDER_N = ["Order", "sh_morder", "sh_aorder", "sh_rvorder", "sh_vworder", "sh_svorder"];
var SLOT_N = [["Inharm Fade"], [], [], ["sh_skey", "sh_sscale", "sh_rvcurve"], ["sh_vowamt"], ["sh_fmamt"]];
var MODE_T = ["Drag", "Road", "Seq"];
// RANDOM: the two Rolls in the tool column, Road / Seq under ACTION's
var RND_Y = [4, 69], ROLL_DY = 10, ROLL_H = [24, 18], MB_DY = 31, MB_H = 11;
var CNT_W = 30, CNT_GAP = 4;                                       // (15d, mockup v5) the count box ("x16") right of each Roll
var CNT_LIST = [1, 2, 4, 8, 16, 32, 64];
var RND_T = ["RANDOM COMMIT", "RANDOM ACTION"];
var RND_D = [["a picker stroke on", "each lane that is on"], ["a Road or Seq action on", "each lane that is on"]];
var SOUND = 0, FILTER = 1, AMP = 2, RANDOM = 3;

var page = 0, lane = 0;
var mode = [0, 0, 0, 0, 0, 0], order = [0, 0, 0, 0, 0, 0], pos = [0, 0, 0, 0, 0, 0], count = [1, 1, 1, 1, 1, 1];
var slotV = { fade: 40, vowamt: 100, fmamt: 100, rvcurve: 0 };
var rollN = [16, 1];                                               // (15d) how many each Roll does (the mockup's start)                 // the slot sliders' values (their Live sliders echo them)
var tool = null;                                                   // the armed tool: {i, amt}
var hover = null;                                                  // the tool under the mouse: {i, amt}
var pressed = -1;                                                  // (RANDOM) the Roll lit for a moment
var unlight = new Task(function () { pressed = -1; mgraphics.redraw(); }, this);
var shown = {};                                                    // what was last shown, so only changes go out

function rowY(r) { return r * (RH + RG) + (r >= 4 ? GG - RG : 0); }
function rowOf(l) { for (var r = 0; r < 6; r++) if (ROW_LANE[r] === l) return r; return 0; }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function ln(x0, y0, x1, y1, c, lw, a) { col(c, a); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function measure(s, size, face) { mgraphics.select_font_face(face); mgraphics.set_font_size(size); return mgraphics.text_measure("" + s)[0]; }
function text(s, x, y, size, c, face, align, sp, a) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = mgraphics.text_measure(s)[0] + sp * Math.max(0, s.length - 1), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c, a);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }
// a section's title (draw.h title: a 2 x 10 bar, 7.5 bold)
function title(s, x, y) { rect(x, y - 7.5, 2, 10, C.accent); text(s, x + 6, y + 1, 7.5, C.text, BOLD, 0, 0.6); }
function ring(x, y, r, v) {
    var a0 = Math.PI * 0.75, a1 = Math.PI * 2.25, a = a0 + (a1 - a0) * clamp(v, 0, 1);
    col(C.track); mgraphics.set_line_width(1.4); mgraphics.new_path(); mgraphics.arc(x, y, r, a0, a1); mgraphics.stroke();
    if (v > 0.002) { col(C.accent); mgraphics.new_path(); mgraphics.arc(x, y, r, a0, a); mgraphics.stroke(); }
    ln(x + Math.cos(a) * 1.3, y + Math.sin(a) * 1.3, x + Math.cos(a) * r, y + Math.sin(a) * r, C.text, 1.1);
}
// a row of segments (mode, ORDER: the Live tab over it takes the click); icons: up, down, random
function seg(x, y, w, h, items, on, icons) {
    var n = items.length, cw = (w - (n - 1)) / n;
    for (var i = 0; i < n; i++) {
        var xa = x + i * (cw + 1), c = i === on ? C.text : C.label;
        if (i === on) rect(xa, y, cw, h, C.accent); else { rect(xa, y, cw, h, C.well); frame(xa, y, cw, h, C.track, 0.8); }
        if (!icons) { text(items[i], xa + cw / 2, y + h / 2 + 2.1, 5.8, c, FONT, 1); continue; }
        var mx = xa + cw / 2, my = y + h / 2;
        col(c); mgraphics.set_line_width(0.9); mgraphics.new_path();
        if (i === 0) { mgraphics.move_to(mx, my + 3); mgraphics.line_to(mx, my - 3); mgraphics.move_to(mx - 2.2, my - 0.8); mgraphics.line_to(mx, my - 3); mgraphics.line_to(mx + 2.2, my - 0.8); }
        else if (i === 1) { mgraphics.move_to(mx, my - 3); mgraphics.line_to(mx, my + 3); mgraphics.move_to(mx - 2.2, my + 0.8); mgraphics.line_to(mx, my + 3); mgraphics.line_to(mx + 2.2, my + 0.8); }
        else { mgraphics.move_to(mx - 3, my - 2.5); mgraphics.line_to(mx + 3, my + 2.5); mgraphics.move_to(mx - 3, my + 2.5); mgraphics.line_to(mx + 3, my - 2.5); }
        mgraphics.stroke();
    }
}
// a tool's row: its top, its height, the wedge's ends and middle line
function toolGeo(i) {
    var n = TOOLS[lane].length, P = (LY1 - LY0) / n, y0 = LY0 + i * P;
    return { y0: y0, P: P, th: Math.min(14, P * 0.42), lx: IN_X, tx: TOOL_X0 + 38, tx1: TOOL_X1 - 5, ty: y0 + P / 2 - 3 };
}
function toolAt(x, y) {
    if (page !== SOUND || x < TOOL_X0 || x > TOOL_X1) return null;
    for (var i = 0; i < TOOLS[lane].length; i++) {
        var g = toolGeo(i);
        if (y >= g.y0 && y < g.y0 + g.P && x >= g.lx && x <= g.tx1 + 3) return { i: i, amt: clamp((x - g.tx) / (g.tx1 - g.tx), 0, 1) };
    }
    return null;
}
function rowAt(x, y) {
    if (x < LIST_X0 || x > LIST_X1 - POS_DX - POS_R - 1) return -1;   // (the POS knob is the Live dial's)
    for (var r = 0; r < 6; r++) if (y >= rowY(r) && y < rowY(r) + RH) return r;
    return -1;
}

function drawList() {
    for (var r = 0; r < 6; r++) {
        var l = ROW_LANE[r], y = rowY(r), on = l === lane && page === SOUND;
        rect(LIST_X0, y, LIST_X1 - LIST_X0, RH, on ? C.sel : C.well);
        if (on) { rect(LIST_X0, y, 1.6, RH, C.accent); rect(LIST_X1, y, TOOL_X0 - LIST_X1, RH, C.sel); }
        text(NAME[l], LIST_X0 + 5, y + 8.6, 6.2, on ? C.text : C.label, BOLD, 0, 0.25);
        text(MODE_T[mode[l]] + " \u00b7 " + count[l] + (count[l] === 1 ? " point" : " points"), LIST_X0 + 5, y + 16.2, 5.2, C.dim, SANS, 0);
        ring(LIST_X1 - POS_DX, y + RH / 2 + 0.5, POS_R, pos[l] / 100);
        text("POS", LIST_X1 - 21.5, y + RH / 2 + 1.8, 3.6, C.label, FONT, 2, 0, 0.5);
    }
}
function drawTools() {
    var T = TOOLS[lane];
    rect(TOOL_X0, 0, TOOL_X1 - TOOL_X0, BOT, C.sel);
    title(NAME[lane], IN_X, 9);
    for (var i = 0; i < T.length; i++) {
        var g = toolGeo(i), arm = tool && tool.i === i, hv = hover && hover.i === i, on = arm || hv;
        if (i > 0) ln(IN_X, g.y0, TOOL_X1 - 4, g.y0, C.rule, 0.6);
        text(T[i][0], g.lx, g.ty + 2.4, 6.5, on ? C.text : C.label, BOLD, 0);
        // the wedge: thin at the low word, tall at the high word
        var a0 = arm ? 0.3 : on ? 0.2 : 0.35, a1 = arm ? 1 : on ? 0.7 : 1, cw = arm || on ? C.accent : C.track;
        var N = 24;
        for (var k = 0; k < N; k++) {
            var u0 = k / N, u1 = (k + 1) / N, xa = g.tx + (g.tx1 - g.tx) * u0, xb = g.tx + (g.tx1 - g.tx) * u1;
            var ha = 0.8 + (g.th / 2 - 0.8) * u0, hb = 0.8 + (g.th / 2 - 0.8) * u1;
            col(cw, a0 + (a1 - a0) * (u0 + u1) / 2); mgraphics.new_path();
            mgraphics.move_to(xa, g.ty - ha); mgraphics.line_to(xb + 0.2, g.ty - hb); mgraphics.line_to(xb + 0.2, g.ty + hb); mgraphics.line_to(xa, g.ty + ha);
            mgraphics.close_path(); mgraphics.fill();
        }
        text(T[i][1], g.tx, g.ty + g.th / 2 + 6.5, 5.2, on ? C.label : C.dim, SANS, 0);
        text(T[i][2], g.tx1, g.ty + g.th / 2 + 6.5, 5.2, on ? C.label : C.dim, SANS, 2);
        var mk = arm ? tool.amt : hv ? hover.amt : -1;
        if (mk >= 0) {
            var mx = g.tx + mk * (g.tx1 - g.tx), h = 1.6 + (g.th - 1.6) * mk;
            ln(mx, g.ty - h / 2 - 2.5, mx, g.ty + h / 2 + 2.5, C.text, arm ? 1.2 : 0.8, arm ? 1 : 0.7);
        }
    }
    ln(IN_X, LY1 + 1.5, TOOL_X1 - 4, LY1 + 1.5, C.divider, 0.8);
    var empty = function (y) { frame(IN_X, y, IN_W, SLOT_H, C.divider, 0.8); };   // (an empty slot keeps the layout the same)
    // the extra slot: the Live controls over it draw nothing of their own but their number (sliders) or their menu;
    // this draws their box and word
    if (lane === 0) { slot("INHARMONIC FADE", slotV.fade, 0, 100, 0, SLOT_Y); empty(SLOT2_Y); }
    else if (lane === 4) { slot("STRENGTH", slotV.vowamt, -200, 200, 0, SLOT_Y); empty(SLOT2_Y); }   // (bipolar: the fill from 0)
    else if (lane === 5) { slot("STRENGTH", slotV.fmamt, 0, 200, 0, SLOT_Y); empty(SLOT2_Y); }
    else if (lane === 3) {
        menuBox(IN_X, IN_W / 2 - 1, "KEY"); menuBox(IN_X + IN_W / 2 + 1, IN_W / 2 - 1, "SCALE");
        slot("CURVE", slotV.rvcurve, -100, 100, 0, SLOT2_Y);   // (15d: REVOICE's CURVE, bipolar, with its picture)
        curvePic(IN_X + 44, SLOT2_Y + 2, 16, 10, slotV.rvcurve / 100);
    }
    else { empty(SLOT_Y); empty(SLOT2_Y); }
    seg(IN_X, MODE_Y, IN_W, SEG_H, MODE_T, mode[lane], false);
    seg(IN_X, ORDER_Y, IN_W, SEG_H, ["", "", ""], order[lane], true);
}
// the slot's slider: a well, its fill from z to the value, its word, its value and unit (Live's slider over it takes the
// mouse and typed numbers; its own number is see-through)
function slot(word, v, lo, hi, z, SY) {
    var f = function (u) { return IN_X + 1 + (IN_W - 2) * (clamp(u, lo, hi) - lo) / (hi - lo); };
    var a = f(Math.min(v, z)), b = f(Math.max(v, z));
    rect(IN_X, SY, IN_W, SLOT_H, C.well);
    if (b - a > 0.3) { rect(a, SY + 1, b - a, SLOT_H - 2, C.accent, 0.25); rect(a, SY + SLOT_H - 3, b - a, 2, C.accent, 0.8); }
    rect(clamp(f(v) - 0.7, IN_X, IN_X + IN_W - 1.4), SY + SLOT_H - 3, 1.4, 2, C.text);
    frame(IN_X, SY, IN_W, SLOT_H, C.track, 0.8);
    text(word, IN_X + 4, SY + 9.5, 6.2, C.label, SANS, 0);
    var uw = measure("%", 5, MONO);
    text(lo < 0 || word === "STRENGTH" ? String(Math.round(v)) : v.toFixed(1), IN_X + IN_W - 4 - uw - 2, SY + 9.7, 6.5, C.text, MONO, 2);
    text("%", IN_X + IN_W - 3, SY + 9.7, 5, C.dim, MONO, 2);
}
// (15d) the CURVE's picture: how a REVOICE move goes from the old pitch to the new (-1 a step at the start, +1 at the end)
function curveT(t, c) {
    if (c <= -0.999) return t > 0 ? 1 : 0;
    if (c >= 0.999) return t < 1 ? 0 : 1;
    return c < 0 ? 1 - Math.pow(1 - t, 1 / (1 + c)) : Math.pow(t, 1 / (1 - c));
}
function curvePic(x, y, w, h, c) {
    col(C.accent); mgraphics.set_line_width(0.9); mgraphics.new_path();
    for (var i = 0; i <= 24; i++) { var u = i / 24, px = x + u * w, py = y + h - curveT(u, c) * h; if (i) mgraphics.line_to(px, py); else mgraphics.move_to(px, py); }
    mgraphics.stroke();
}
// KEY / SCALE: a menu's box with its word on the left; the live.menu right of the word draws the value and arrow
function menuBox(x, w, word) {
    rect(x, SLOT_Y + 1, w, SLOT_H - 2, C.well); frame(x, SLOT_Y + 1, w, SLOT_H - 2, C.track, 0.8);
    text(word, x + 3, SLOT_Y + 9.2, 5.6, C.label, SANS, 0);
}
function drawRandom() {
    rect(TOOL_X0, 0, TOOL_X1 - TOOL_X0, BOT, C.sel);
    for (var k = 0; k < 2; k++) {
        var y = RND_Y[k];
        text(RND_T[k], IN_X, y + 6, 6.2, C.text, BOLD, 0, 0.4);
        var q = rollRect(k), n = cntRect(k);
        rect(q[0], q[1], q[2], q[3], pressed === k ? C.text : C.accent);
        text("Roll", q[0] + q[2] / 2, q[1] + q[3] / 2 + 2.7, 7.5, pressed === k ? C.accent : C.text, FONT, 1);
        rect(n[0], n[1], n[2], n[3], C.well); frame(n[0], n[1], n[2], n[3], C.track, 0.8);   // (15d: "x16", a click steps it)
        text("x" + rollN[k], n[0] + n[2] / 2, n[1] + n[3] / 2 + 2.8, 8, C.text, MONO, 1);
        var dy = k === 1 ? MB_DY + MB_H + 7 : ROLL_DY + ROLL_H[k] + 8;
        text(RND_D[k][0], IN_X, y + dy, 5.1, C.dim, SANS, 0);
        text(RND_D[k][1], IN_X, y + dy + 7, 5.1, C.dim, SANS, 0);
    }
    for (var m = 0; m < 2; m++) { var r = mbRect(m); frame(r[0], r[1], r[2], r[3], C.track, 0.8); text(m ? "Seq" : "Road", r[0] + r[2] / 2, r[1] + r[3] / 2 + 2.1, 5.8, C.label, FONT, 1); }
}
function rollRect(k) { return [IN_X, RND_Y[k] + ROLL_DY, IN_W - CNT_W - CNT_GAP, ROLL_H[k]]; }
function cntRect(k) { return [IN_X + IN_W - CNT_W, RND_Y[k] + ROLL_DY, CNT_W, ROLL_H[k]]; }
function mbRect(m) { var w = (IN_W - 4) / 2; return [IN_X + m * (w + 4), RND_Y[1] + MB_DY - 1, w, MB_H]; }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(4, 0, W - 4, PANEL_H, C.panel);   // (15d: on FILTER / AMP the box is NARROW_W wide, the list alone)
    drawList();
    if (page === SOUND) drawTools();
    else if (page === RANDOM) drawRandom();
}

// the Live controls: a lane's mode, ORDER and slot shown while it is picked on the SOUND page
function place() {
    for (var l = 0; l < 6; l++) {
        var on = page === SOUND && l === lane;
        show(MODE_N[l], on); show(ORDER_N[l], on);
        for (var k = 0; k < SLOT_N[l].length; k++) show(SLOT_N[l][k], on);
    }
}
function show(v, on) { if (shown[v] === on) return; shown[v] = on; outlet(0, "script", on ? "show" : "hide", v); }
function setTool(t) {
    tool = t;
    if (t) outlet(2, "tool", lane, t.i, t.amt); else outlet(2, "tool", -1, 0, 0);
}
function pick(l) {
    if (l === lane) return;
    lane = l;
    setTool(null);
    outlet(1, "focus", l);
    place();
    mgraphics.redraw();
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename, i;
    if (name === "page") { page = Math.round(a[0]); if (page !== SOUND) { hover = null; if (tool) setTool(null); } place(); mgraphics.redraw(); return; }
    if (name === "reset") { setTool(null); mgraphics.redraw(); return; }
    if (name === "line" && a.length >= 2) { i = Math.round(a[0]); if (i >= 0 && i < 6 && count[i] !== Math.round(a[1])) { count[i] = Math.round(a[1]); mgraphics.redraw(); } return; }
    if ((i = MODE_M.indexOf(name)) >= 0) { mode[i] = clamp(Math.round(a[0]), 0, 2); mgraphics.redraw(); return; }
    if ((i = ORDER_M.indexOf(name)) >= 0) { order[i] = clamp(Math.round(a[0]), 0, 2); mgraphics.redraw(); return; }
    if ((i = POS_M.indexOf(name)) >= 0) { pos[i] = a[0]; mgraphics.redraw(); return; }
    if (slotV.hasOwnProperty(name) && a.length > 0) { slotV[name] = a[0]; if (page === SOUND) mgraphics.redraw(); return; }
}

function onclick(x, y) {
    var r = rowAt(x, y);
    if (r >= 0) {   // (15d, mockup v5: a lane's click on FILTER / AMP goes straight to its tools; RANDOM keeps its page)
        if (page === FILTER || page === AMP) { pick(ROW_LANE[r]); outlet(3, "p", "page", SOUND); }
        else if (page === SOUND) pick(ROW_LANE[r]);
        return;
    }
    if (page === SOUND) {
        var t = toolAt(x, y);
        if (!t) return;
        if (tool && tool.i === t.i && Math.abs(tool.amt - t.amt) < 0.04) setTool(null); else setTool(t);
        mgraphics.redraw();
        return;
    }
    if (page === RANDOM) {
        for (var k = 0; k < 2; k++) {
            var q = rollRect(k);
            if (x >= q[0] && x <= q[0] + q[2] && y >= q[1] && y <= q[1] + q[3]) {
                outlet(3, "roll", k, rollN[k]);
                pressed = k; unlight.cancel(); unlight.schedule(150); mgraphics.redraw();
                return;
            }
        }
        for (var j = 0; j < 2; j++) {
            var c = cntRect(j);
            if (x >= c[0] && x <= c[0] + c[2] && y >= c[1] && y <= c[1] + c[3]) {
                rollN[j] = CNT_LIST[(CNT_LIST.indexOf(rollN[j]) + 1) % CNT_LIST.length];
                mgraphics.redraw();
                return;
            }
        }
        for (var m = 0; m < 2; m++) {
            var b = mbRect(m);
            if (x >= b[0] && x <= b[0] + b[2] && y >= b[1] && y <= b[1] + b[3]) { for (var l = 0; l < 6; l++) outlet(3, "p", MODE_M[l], m + 1); return; }
        }
    }
}
// the mouse over a tool: its amount marked (as the mockup's hover)
function onidle(x, y) {
    var t = toolAt(x, y);
    if ((t === null) !== (hover === null) || (t && (t.i !== hover.i || Math.abs(t.amt - hover.amt) > 0.005))) { hover = t; mgraphics.redraw(); }
}
function onidleout() { if (hover) { hover = null; mgraphics.redraw(); } }
