// sshaper.lanes.js - the lanes' left column (build 11b, mockup sequence_page_11b_v2, agreed 12-11; jsui in the
// background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 62 x 142
// at the device's (155, 27), left of the line view (sshaper.line shows its lanes from x 217 on), on the SEQUENCE page.
//   The lane in focus: Drag / Road / Seq stacked, under them ORDER (up, down, shuffle) and its word; a strip: one box with
//   its mode. (12b: the POSITION knobs moved to the lanes' right end, sshaper.rcol.js, by FADE: user 12-12; the column's
//   buttons now fill its width.)
// Every part is a real Live control laid over this view, see-through, so it can be automated (user 12-11: right-click
// "Show Automation", a click shows its curve): the focused lane's mode (a live.tab, 3 rows), its ORDER (a live.tab, 3
// columns) and the strips' buttons (an invisible live.text: a click brings that lane into
// focus). The lanes move with the focus, so this view places them: it sends [thispatcher] "script sendbox <name>
// presentation_rect ..." and "script show / hide <name>" whenever the focus, a mode or the page changes.
//
// 12h (user 12-13, mockup new_layout_v3): on the BODY page (0) the lanes TIMBRE, PITCH MOD, AMP (0 .. 2), on the SHAPE
// page (1) REVOICE, VOWEL, SIEVE (3 .. 5), each set its own lane in focus; lanes in and out are numbered 0 .. 5.
//
// in:  mode, mmode, amode, rvmode, vwmode, svmode <0..2>, order, morder, aorder, rvorder, vworder, svorder <0..2>,
//      page <0..4>, focus <lane> (the line view: a strip clicked there), pick <lane> (a strip's button here), hidden (the
//      show-case covers the middle: hide every control until the next page message)
// out 0: script ... (to [thispatcher]); out 1: focus <lane> (to the line view)
// 13b (user 12-13 16:40 .. 16:44, mockup knobs_lanes_13b_v1 option B: "it's hard to discern which buttons belong to the
// lane"): the folded lanes' buttons dimmed, the open lane's dark well under its own buttons.
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 2;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dimtext: hex("#6a6b6c"), second: hex("#d6d6d7"), track: hex("#4b4c4e"), arc: hex("#3a3a3c"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; the same lanes as source/display/line.h: tools/build_device.py checks them)
var W = 62, H = 142, PANEL_H = 138;
var BOX_X = 155, BOX_Y = 27;                       // this box in the device (the Live controls' places are the device's)
var COL_X = 5, COL_W = 52;                         // line.h COL_X (12b: the width its own, the POS dials gone: 5 px each side)
var FOCUS_H = 85, STRIP_H = 21, GAP = 3;           // line.h
var TAB_DY = 14.3, TAB_H = 13, ORD_Y = 57, ORD_H = 13;
var TABS = ["Drag", "Road", "Seq"], OW = ["up", "down", "random"];
var MODE_N = ["Mode", "sh_mmode", "sh_amode", "sh_rvmode", "sh_vwmode", "sh_svmode"];   // the Live controls' names (12h: six lanes)
var ORDER_N = ["Order", "sh_morder", "sh_aorder", "sh_rvorder", "sh_vworder", "sh_svorder"];
var PICK_N = ["sh_lpick0", "sh_lpick1", "sh_lpick2", "sh_lpick3", "sh_lpick4", "sh_lpick5"];
var MODE_M = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode"], ORDER_M = ["order", "morder", "aorder", "rvorder", "vworder", "svorder"];

var focus = 0, page = 0, hidden = 0;
var focusOf = [0, 0];                              // (12h) each set's lane in focus (0 .. 2)
var mode = [0, 0, 0, 0, 0, 0], order = [0, 0, 0, 0, 0, 0];
function curSet() { return page === 1 ? 1 : 0; }      // (12h) the lanes shown: BODY (0) or SHAPE (1)
var shown = {}, placed = {};                       // what was last sent, so only changes go out

function height(l) { return l === focus ? FOCUS_H : STRIP_H; }
function top(l) { var y = 0; for (var i = 0; i < l; i++) y += height(i) + GAP; return y; }

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size); col(c);
    var w = mgraphics.text_measure(s)[0];
    mgraphics.move_to(align === 1 ? x - w / 2 : (align === 2 ? x - w : x), y); mgraphics.show_text(s);
}
function button(x, y, w, h, t, on) {
    if (on) { rect(x, y, w, h, C.accent); text(t, x + w / 2, y + h / 2 + 2.6, 7.5, C.bg, FONT, 1); return; }
    frame(x, y, w, h, C.track, 1);
    text(t, x + w / 2, y + h / 2 + 2.6, 7.5, C.label, SANS, 1);
}
function orderControl(y0, o) {
    var ox = COL_X, oy = y0 + ORD_Y, ow = COL_W, oh = ORD_H, sw = ow / 3, k;
    line(ox + 3, y0 + 45.5, ox + ow - 3, y0 + 45.5, C.divider, 0.8);
    text("ORDER", ox + ow / 2, y0 + 53, 6, C.label, SANS, 1);
    rect(ox, oy, ow, oh, C.well);
    frame(ox, oy, ow, oh, C.track, 0.8);
    for (k = 1; k < 3; k++) line(ox + k * sw, oy + 2.5, ox + k * sw, oy + oh - 2.5, C.divider, 0.8);
    rect(ox + o * sw + 1, oy + 1.5, sw - 2, oh - 3, C.accent, 0.22);
    for (k = 0; k < 3; k++) {
        var cx = ox + k * sw + sw / 2, cy = oy + oh / 2, s = k ? -1 : 1;
        col(k === o ? C.accent : C.label); mgraphics.set_line_width(1);
        if (k < 2) {
            mgraphics.move_to(cx, cy + 3 * s); mgraphics.line_to(cx, cy - 3 * s);
            mgraphics.move_to(cx - 2.2, cy - 0.8 * s); mgraphics.line_to(cx, cy - 3.2 * s); mgraphics.line_to(cx + 2.2, cy - 0.8 * s);
        } else {   // shuffle: two crossing lines with heads
            mgraphics.set_line_width(0.9);
            mgraphics.move_to(cx - 2.6, cy - 1.8); mgraphics.line_to(cx + 2.6, cy + 1.8);
            mgraphics.move_to(cx - 2.6, cy + 1.8); mgraphics.line_to(cx + 2.6, cy - 1.8);
            mgraphics.move_to(cx + 1.4, cy - 2.9); mgraphics.line_to(cx + 2.7, cy - 1.8); mgraphics.line_to(cx + 1.4, cy - 0.7);
            mgraphics.move_to(cx + 1.4, cy + 0.7); mgraphics.line_to(cx + 2.7, cy + 1.8); mgraphics.line_to(cx + 1.4, cy + 2.9);
        }
        mgraphics.stroke();
    }
    text(OW[o], ox + ow / 2, oy + oh + 8, 6, C.label, SANS, 1);
}
function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);   // (the panel runs on into the line view)
    for (var l = 0; l < 3; l++) {
        var y0 = top(l);
        var g = curSet() * 3 + l;
        if (l === focus) {
            rect(0, y0, W, FOCUS_H, C.well);   // (13b, option B: the open lane's well runs on under its own buttons)
            for (var i = 0; i < 3; i++) button(COL_X, y0 + i * TAB_DY, COL_W, TAB_H, TABS[i], i === mode[g]);
            orderControl(y0, order[g]);
        } else {
            frame(COL_X, y0, COL_W, STRIP_H, C.divider, 1);   // (13b: a folded lane's button dimmed)
            text(TABS[mode[g]], COL_X + COL_W / 2, y0 + STRIP_H / 2 + 2.6, 7.5, C.dimtext, SANS, 1);
        }
    }
}

// the Live controls: where each one goes, and whether it shows
function rectOf(n) { return [BOX_X + n[0], BOX_Y + n[1], n[2], n[3]]; }
function want() {
    var w = [], on = (page === 0 || page === 1) && !hidden;
    for (var g = 0; g < 6; g++) {
        var l = g % 3, mine = Math.floor(g / 3) === curSet();
        var y0 = top(l), f = l === focus;
        w.push([MODE_N[g], on && mine && f, [COL_X, y0, COL_W, 2 * TAB_DY + TAB_H]]);
        w.push([ORDER_N[g], on && mine && f, [COL_X, y0 + ORD_Y, COL_W, ORD_H]]);
        w.push([PICK_N[g], on && mine && !f, [COL_X, y0, COL_W, STRIP_H]]);
    }
    return w;
}
function place() {
    var w = want();
    for (var i = 0; i < w.length; i++) {
        var n = w[i][0], r = rectOf(w[i][2]), key = r.join(" ");
        if (w[i][1] && placed[n] !== key) { outlet(0, "script", "sendbox", n, "presentation_rect", r[0], r[1], r[2], r[3]); placed[n] = key; }
        if (shown[n] !== w[i][1]) { outlet(0, "script", w[i][1] ? "show" : "hide", n); shown[n] = w[i][1]; }
    }
}
function setFocus(g, tell) {   // (12h: g 0 .. 5; a lane of the set not shown is its set's focus for when it shows)
    g = Math.max(0, Math.min(5, Math.round(g)));
    var s = Math.floor(g / 3), l = g % 3;
    focusOf[s] = l;
    if (s !== curSet() || l === focus) return;
    focus = l;
    if (tell) outlet(1, "focus", g);
    place();
    mgraphics.redraw();
}

function anything() {
    var a = arrayfromargs(arguments), v = a.length ? a[0] : 0, m = messagename;
    var mi = MODE_M.indexOf(m), oi = ORDER_M.indexOf(m);
    if (mi >= 0) { mode[mi] = Math.max(0, Math.min(2, Math.round(v))); place(); }
    else if (oi >= 0) order[oi] = Math.max(0, Math.min(2, Math.round(v)));
    else if (m === "page") { page = Math.round(v); focus = focusOf[curSet()]; hidden = 0; shown = {}; place(); }
    else if (m === "hidden") { hidden = 1; place(); }
    else if (m === "focus") { setFocus(v, false); return; }
    else if (m === "pick") { setFocus(v, true); return; }
    else return;
    mgraphics.redraw();
}
