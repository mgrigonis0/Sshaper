// sshaper.rcol.js - the lanes' right end (build 12b, user 12-12: POS "where there's space", by FADE; mockup
// pos_by_fade_12c; jsui in the background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain
// ASCII). The box was 48 x 142 at the device's (519, 27) (12h: see below), right of the line view (sshaper.line ends at its x RX,
// this box's x 0), on the SEQUENCE page. It draws the wells' right ends and:
//   the lane in focus: POS (Drag lanes only) and, on TIMBRE, FADE under it: 12d (user 12-12: "make fade and pos both
//   knobs lined up In a column"; mockup lanes_page_v6) two equal knobs in one column under Reset, each its word and
//   value on one line above it;
//   a strip: the chevron (a click here opens the lane); no POS (user 12-12: "folded, it doesnt need to be seen").
// POS and FADE are real Live controls laid over this view, see-through, the size of what they cover, so they can be
// automated (user 12-11: right-click "Show Automation"): POS and FADE each a see-through live.dial on its knob (13b:
// the RULEBOOK knob standard; 12b to 13a a live.slider, whose click area spilled onto KEY). They move with the focus, so this view places them: [thispatcher] "script sendbox <name>
// presentation_rect ..." and "script show / hide <name>" whenever the focus, a mode or the page changes.
//
// in:  mode, mmode, amode <0..2>, tpos, mpos, apos <0..100>, fade <0..100>, page <0..2>, focus <lane>, hidden (the
//      show-case covers the middle: hide every control until the next page message)
// out 0: script ... (to [thispatcher]); out 1: focus <lane> (a strip clicked here: the line view and the lanes' column)
// 12h (user 12-13, mockup new_layout_v3): the box is 41 wide at the device's (526, 27) (the lanes run on to x 351). On the
// BODY page (0) the lanes TIMBRE, PITCH MOD, AMP (0 .. 2), on the SHAPE page (1) REVOICE, VOWEL, SIEVE (3 .. 5); each set
// its own lane in focus (focus <0..5>, as sshaper.lanes.js). FADE on TIMBRE only. On REVOICE, under POS, two menu boxes
// without labels (user 12-13 14:03: "just boxes containing menus for keys and scales"): KEY (C .. B) and SCALE (off ..
// chromatic), live.menus that draw themselves; this view places and shows them with the lane.
//   12h in: rvmode, vwmode, svmode <0..2>, rvpos, vwpos, svpos <0..100>, page <0..4>
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 2;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), text: hex("#efeeef"), label: hex("#b7b7b8"),
    second: hex("#d6d6d7"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates = line.h's minus RX; tools/build_device.py checks them against line.h)
var W = 41, H = 142, PANEL_H = 138;
var BOX_X = 526, BOX_Y = 27;                       // this box in the device (the Live controls' places are the device's)
var RX = 351;                                      // line.h RX: where this box starts in the line view's logic
var WELL_R = 37;                                   // the wells' right wall (line.h WX + WW - RX)
var FOCUS_H = 85, STRIP_H = 21, GAP = 3;           // line.h
// 12d: the knobs' column, POS's and FADE's centres from the lane's top, the radius (user 12-12: about 11 px, "not so
// big", only the free space by the lanes' ends); 12h: the column centred in the wells' end (new_layout_v3)
var POS_X = 18.5, POS_Y = 15.5, FADE_Y = 55.5, POS_R = 11.6;   // (13b: the knob standard, Live's Vertical ring)
// 12h: KEY and SCALE, two menu boxes under REVOICE's POS (new_layout_v3)
var MENU_W = 31, MENU_H = 12, KEY_Y = 44, SCALE_Y = 60;
var CHEV_X = 25;                                   // a strip's chevron (line.h WX + WW - 12 - RX)
// 13b (user 12-13 16:40, RULEBOOK "Knobs: the standard for every device"; mockup knobs_lanes_13b_v1): each knob a
// see-through live.dial (Vertical) exactly over it, its box 30 x 36 with the ring 0.75 under its top (centre 13.55 under
// it) and Live's number 17.3 under the centre: the word and value are drawn there (Live takes clicks on its ring and
// number only, so POS no longer covers KEY: user 16:15)
var DIAL_W = 30, DIAL_H = 36, DIAL_CY = 13.55, LABEL_DY = 19;
var POS_N = ["sh_tpos", "sh_mpos", "sh_apos", "sh_rvpos", "sh_vwpos", "sh_svpos"], FADE_N = "Inharm Fade";   // the Live controls' names
var KEY_N = "sh_skey", SCALE_N = "sh_sscale";
var MODE_M = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode"], POS_M = ["tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"];

var focus = 0, page = 0, hidden = 0;
var focusOf = [0, 0];                              // (12h) each set's lane in focus (0 .. 2)
var mode = [0, 0, 0, 0, 0, 0], pos = [0, 0, 0, 0, 0, 0], fadeV = 40;
function curSet() { return page === 1 ? 1 : 0; }   // (12h) the lanes shown: BODY (0) or SHAPE (1)
var shown = {}, placed = {};                       // what was last sent, so only changes go out

function height(l) { return l === focus ? FOCUS_H : STRIP_H; }
function top(l) { var y = 0; for (var i = 0; i < l; i++) y += height(i) + GAP; return y; }

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function rrect(x, y, w, h, r, c, a) { col(c, a); mgraphics.rectangle_rounded(x, y, w, h, r, r); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size); col(c);
    var w = mgraphics.text_measure(s)[0];
    mgraphics.move_to(align === 1 ? x - w / 2 : (align === 2 ? x - w : x), y); mgraphics.show_text(s);
}
// a knob as the line view drew it (draw.h knob): the track, the value's arc, the pointer
function knob(cx, cy, r, v) {
    var a0 = Math.PI * 0.75, a1 = Math.PI * 2.25, f = Math.max(0, Math.min(1, v / 100)), a = a0 + (a1 - a0) * f;
    col(C.track); mgraphics.set_line_width(r > 9 ? 2.2 : (r > 6 ? 2 : 1.6)); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a1); mgraphics.stroke();
    if (f > 0.002) { col(C.accent); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a); mgraphics.stroke(); }
    line(cx + Math.cos(a) * r * 0.25, cy + Math.sin(a) * r * 0.25, cx + Math.cos(a) * r * 0.95, cy + Math.sin(a) * r * 0.95, C.text, r > 9 ? 1.5 : 1.2);
}
// 12d: a knob with its word and value on one line, 14 over the knob's centre, the pair centred on the column
function knobUnit(name, v, cy) {
    var sv = String(Math.round(v));
    mgraphics.select_font_face(SANS); mgraphics.set_font_size(5.4); var wn = mgraphics.text_measure(name)[0];
    mgraphics.select_font_face(MONO); var wv = mgraphics.text_measure(sv)[0];
    var x0 = POS_X - (wn + 3 + wv) / 2;
    text(name, x0, cy + LABEL_DY, 5.4, C.label, SANS, 0);
    text(sv, x0 + wn + 3, cy + LABEL_DY, 5.4, C.second, MONO, 0);
    knob(POS_X, cy, POS_R, v);
}
function chevron(cy) {
    col(C.label); mgraphics.set_line_width(0.9); mgraphics.new_path();
    mgraphics.move_to(CHEV_X, cy - 1.5); mgraphics.line_to(CHEV_X + 3, cy + 1.5); mgraphics.line_to(CHEV_X + 6, cy - 1.5); mgraphics.stroke();
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);   // (the panel runs on from the line view and into TONE)
    for (var l = 0; l < 3; l++) {
        var y0 = top(l), h = height(l);
        rrect(-4, y0, WELL_R + 4, h, 1, C.well);   // (the well's right end; its left edge sits under the line view)
        var g = curSet() * 3 + l;
        if (l === focus) {
            if (mode[g] === 0) knobUnit("POS", pos[g], y0 + POS_Y);
            if (g === 0) knobUnit("FADE", fadeV, y0 + FADE_Y);
        } else {
            chevron(y0 + STRIP_H / 2);
        }
    }
}

// a click here (not on a Live control): a strip opens
function onclick(x, y) {
    for (var l = 0; l < 3; l++) {
        var y0 = top(l);
        if (l !== focus && y >= y0 && y < y0 + STRIP_H) { setFocus(curSet() * 3 + l, true); return; }
    }
}
onclick.local = 1;

// the Live controls: where each one goes, and whether it shows
function rectOf(n) { return [BOX_X + n[0], BOX_Y + n[1], n[2], n[3]]; }
function posRect(l) { return [POS_X - DIAL_W / 2, top(l) + POS_Y - DIAL_CY, DIAL_W, DIAL_H]; }
function fadeRect() { return [POS_X - DIAL_W / 2, top(0) + FADE_Y - DIAL_CY, DIAL_W, DIAL_H]; }
function menuRect(y) { return [POS_X - MENU_W / 2, top(0) + y, MENU_W, MENU_H]; }
function want() {
    var w = [], on = (page === 0 || page === 1) && !hidden, s = curSet();
    for (var g = 0; g < 6; g++) {
        var l = g % 3;
        w.push([POS_N[g], on && Math.floor(g / 3) === s && l === focus && mode[g] === 0, posRect(l)]);
    }
    w.push([FADE_N, on && s === 0 && focus === 0, fadeRect()]);
    w.push([KEY_N, on && s === 1 && focus === 0, menuRect(KEY_Y)]);
    w.push([SCALE_N, on && s === 1 && focus === 0, menuRect(SCALE_Y)]);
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
    var mi = MODE_M.indexOf(m), pi = POS_M.indexOf(m);
    if (mi >= 0) { mode[mi] = Math.max(0, Math.min(2, Math.round(v))); place(); }
    else if (pi >= 0) pos[pi] = v;
    else if (m === "fade") fadeV = v;
    else if (m === "page") { page = Math.round(v); focus = focusOf[curSet()]; hidden = 0; shown = {}; place(); }
    else if (m === "hidden") { hidden = 1; place(); }
    else if (m === "focus") { setFocus(v, false); return; }
    else return;
    mgraphics.redraw();
}
