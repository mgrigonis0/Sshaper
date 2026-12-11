// sshaper.lanes.js - the lanes' left column (build 11b, mockup sequence_page_11b_v2, agreed 12-11; jsui in the
// background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 62 x 142
// at the device's (155, 27), left of the line view (sshaper.line shows its lanes from x 217 on), on the SEQUENCE page.
//   The lane in focus: Drag / Road / Seq stacked, under them ORDER (up, down, shuffle) and its word; a strip: one box with
//   its mode. Right of each lane's Drag button, the same place on every lane, its POSITION dial and value: only while the
//   lane is in Drag (user 12-11: "the position knobs are only meant for the drag sections").
// Every part is a real Live control laid over this view, see-through, so it can be automated (user 12-11: right-click
// "Show Automation", a click shows its curve): the focused lane's mode (a live.tab, 3 rows), its ORDER (a live.tab, 3
// columns), the POS dials (live.dial) and the strips' buttons (an invisible live.text: a click brings that lane into
// focus). The lanes move with the focus, so this view places them: it sends [thispatcher] "script sendbox <name>
// presentation_rect ..." and "script show / hide <name>" whenever the focus, a mode or the page changes.
//
// in:  mode, mmode, amode <0..2>, order, morder, aorder <0..2>, tpos, mpos, apos <0..100>, page <0..2>,
//      focus <lane> (the line view: a strip clicked there), pick <lane> (a strip's button here), hidden (the show-case
//      covers the middle: hide every control until the next page message)
// out 0: script ... (to [thispatcher]); out 1: focus <lane> (to the line view)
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
    label: hex("#b7b7b8"), second: hex("#d6d6d7"), track: hex("#4b4c4e"), arc: hex("#3a3a3c"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; the same lanes as source/display/line.h: tools/build_device.py checks them)
var W = 62, H = 142, PANEL_H = 138;
var BOX_X = 155, BOX_Y = 27;                       // this box in the device (the Live controls' places are the device's)
var COL_X = 5, COL_W = 34;                         // line.h COL_X, COL_W
var FOCUS_H = 85, STRIP_H = 21, GAP = 3;           // line.h
var TAB_DY = 14.3, TAB_H = 13, ORD_Y = 57, ORD_H = 13;
var DIAL_X = 50.5, DIAL_DY = 7, DIAL_R = 5.6;      // a POS dial: its centre (x, and down from its lane's top), radius
var DIAL_W = 14, DIAL_H = 21;                      // its Live dial (the dial and its value under it)
var VAL_DY = 18;                                   // the value's baseline, down from the lane's top
var TABS = ["Drag", "Road", "Seq"], OW = ["up", "down", "random"];
var MODE_N = ["Mode", "sh_mmode", "sh_amode"], ORDER_N = ["Order", "sh_morder", "sh_aorder"];   // the Live controls' names
var POS_N = ["sh_tpos", "sh_mpos", "sh_apos"], PICK_N = ["sh_lpick0", "sh_lpick1", "sh_lpick2"];

var focus = 0, page = 0, hidden = 0;
var mode = [0, 0, 0], order = [0, 0, 0], pos = [0, 0, 0];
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
// a POS dial (Live's own dial is see-through over it): the track, the value's arc, the pointer, the value under it
function dial(y0, v) {
    var cx = DIAL_X, cy = y0 + DIAL_DY, r = DIAL_R, a0 = Math.PI * 0.75, a1 = Math.PI * 2.25, f = Math.max(0, Math.min(1, v / 100));
    var a = a0 + (a1 - a0) * f;
    col(C.arc); mgraphics.set_line_width(1.4); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a1); mgraphics.stroke();
    if (f > 0.002) { col(C.accent); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a); mgraphics.stroke(); }
    line(cx + Math.cos(a) * r * 0.2, cy + Math.sin(a) * r * 0.2, cx + Math.cos(a) * r, cy + Math.sin(a) * r, C.text, 1.1);
    text(Math.round(v) + " %", cx, y0 + VAL_DY, 4.8, C.second, MONO, 1);
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);   // (the panel runs on into the line view)
    for (var l = 0; l < 3; l++) {
        var y0 = top(l);
        if (l === focus) {
            for (var i = 0; i < 3; i++) button(COL_X, y0 + i * TAB_DY, COL_W, TAB_H, TABS[i], i === mode[l]);
            orderControl(y0, order[l]);
        } else {
            frame(COL_X, y0, COL_W, STRIP_H, C.track, 1);
            text(TABS[mode[l]], COL_X + COL_W / 2, y0 + STRIP_H / 2 + 2.6, 7.5, C.label, SANS, 1);
        }
        if (mode[l] === 0) dial(y0, pos[l]);
    }
}

// the Live controls: where each one goes, and whether it shows
function rectOf(n) { return [BOX_X + n[0], BOX_Y + n[1], n[2], n[3]]; }
function want() {
    var w = [], on = page === 0 && !hidden;
    for (var l = 0; l < 3; l++) {
        var y0 = top(l), f = l === focus;
        w.push([MODE_N[l], on && f, [COL_X, y0, COL_W, 2 * TAB_DY + TAB_H]]);
        w.push([ORDER_N[l], on && f, [COL_X, y0 + ORD_Y, COL_W, ORD_H]]);
        w.push([POS_N[l], on && mode[l] === 0, [DIAL_X - DIAL_W / 2, y0, DIAL_W, DIAL_H]]);
        w.push([PICK_N[l], on && !f, [COL_X, y0, COL_W, STRIP_H]]);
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
function setFocus(l, tell) {
    l = Math.max(0, Math.min(2, Math.round(l)));
    if (l === focus) return;
    focus = l;
    if (tell) outlet(1, "focus", l);
    place();
    mgraphics.redraw();
}

function anything() {
    var a = arrayfromargs(arguments), v = a.length ? a[0] : 0, m = messagename;
    var LANE = { mode: 0, mmode: 1, amode: 2, order: 0, morder: 1, aorder: 2, tpos: 0, mpos: 1, apos: 2 };
    if (m === "mode" || m === "mmode" || m === "amode") { mode[LANE[m]] = Math.max(0, Math.min(2, Math.round(v))); place(); }
    else if (m === "order" || m === "morder" || m === "aorder") order[LANE[m]] = Math.max(0, Math.min(2, Math.round(v)));
    else if (m === "tpos" || m === "mpos" || m === "apos") pos[LANE[m]] = v;
    else if (m === "page") { page = Math.round(v); hidden = 0; shown = {}; place(); }
    else if (m === "hidden") { hidden = 1; place(); }
    else if (m === "focus") { setFocus(v, false); return; }
    else if (m === "pick") { setFocus(v, true); return; }
    else return;
    mgraphics.redraw();
}
