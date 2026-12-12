// sshaper.rcol.js - the lanes' right end (build 12b, user 12-12: POS "where there's space", by FADE; mockup
// pos_by_fade_12c; jsui in the background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain
// ASCII). The box is 48 x 142 at the device's (519, 27), right of the line view (sshaper.line ends at its x RX = 344,
// this box's x 0), on the SEQUENCE page. It draws the wells' right ends and:
//   the lane in focus: POS (its word and value above a knob; Drag lanes only) and, on TIMBRE, FADE (a vertical slider,
//   its word and value above, as in mockup v22);
//   a strip: the chevron (a click here opens the lane); no POS (user 12-12: "folded, it doesnt need to be seen").
// POS and FADE are real Live controls laid over this view, see-through, the size of what they cover, so they can be
// automated (user 12-11: right-click "Show Automation"): the open lane's POS a live.slider (relative: dragged up / down like
// a knob; 12b: a live.dial with every colour at alpha 0 still drew its knob in Live), FADE a live.slider (a click sets
// it, as before). They move with the focus, so this view places them: [thispatcher] "script sendbox <name>
// presentation_rect ..." and "script show / hide <name>" whenever the focus, a mode or the page changes.
//
// in:  mode, mmode, amode <0..2>, tpos, mpos, apos <0..100>, fade <0..100>, page <0..2>, focus <lane>, hidden (the
//      show-case covers the middle: hide every control until the next page message)
// out 0: script ... (to [thispatcher]); out 1: focus <lane> (a strip clicked here: the line view and the lanes' column)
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
var W = 48, H = 142, PANEL_H = 138;
var BOX_X = 519, BOX_Y = 27;                       // this box in the device (the Live controls' places are the device's)
var RX = 344;                                      // line.h RX: where this box starts in the line view's logic
var WELL_R = 44;                                   // the wells' right wall (line.h WX + WW - RX)
var FOCUS_H = 85, STRIP_H = 21, GAP = 3;           // line.h
var FADE_X = 30, FADE_W = 11, FADE_Y0 = 19, FADE_Y1 = 82;   // line.h FADE_X - RX, FADE_W, FADE_Y0, FADE_Y1
var POS_X = 11, POS_Y = 27, POS_R = 6.2;           // line.h POS_X - RX, POS_Y, POS_R (the 11a knob's place)
var CHEV_X = 32;                                   // a strip's chevron (line.h WX + WW - 12 - RX)
var HIT = 14;                                      // a POS knob's Live slider: a square this wide on the knob
var POS_N = ["sh_tpos", "sh_mpos", "sh_apos"], FADE_N = "Inharm Fade";   // the Live controls' names

var focus = 0, page = 0, hidden = 0;
var mode = [0, 0, 0], pos = [0, 0, 0], fadeV = 40;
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
    col(C.track); mgraphics.set_line_width(r > 6 ? 2 : 1.6); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a1); mgraphics.stroke();
    if (f > 0.002) { col(C.accent); mgraphics.new_path(); mgraphics.arc(cx, cy, r, a0, a); mgraphics.stroke(); }
    line(cx + Math.cos(a) * r * 0.25, cy + Math.sin(a) * r * 0.25, cx + Math.cos(a) * r * 0.95, cy + Math.sin(a) * r * 0.95, C.text, 1.2);
}
function fadeSlider(y0) {
    var ya = y0 + FADE_Y0, yb = y0 + FADE_Y1, ey = yb - (yb - ya) * Math.max(0, Math.min(100, fadeV)) / 100;
    text("FADE", FADE_X + FADE_W, y0 + 9, 5.4, C.label, SANS, 2);
    text(String(Math.round(fadeV)), FADE_X + FADE_W, y0 + 16, 5.4, C.second, MONO, 2);
    rrect(FADE_X + 0.4, ya, FADE_W - 0.8, yb - ya, 1.2, C.well);
    col(C.track); mgraphics.set_line_width(0.8); mgraphics.rectangle_rounded(FADE_X + 0.8, ya + 0.4, FADE_W - 1.6, yb - ya - 0.8, 1.2, 1.2); mgraphics.stroke();
    if (yb - ey > 1) rect(FADE_X + 1.2, ey, FADE_W - 2.4, yb - ey - 0.8, C.accent, 0.45);
    line(FADE_X, ey, FADE_X + FADE_W, ey, C.text, 1.4);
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
        if (l === focus) {
            if (l === 0) fadeSlider(y0);
            if (mode[l] === 0) {
                text("POS", POS_X, y0 + 9, 5.4, C.label, SANS, 1);
                text(String(Math.round(pos[l])), POS_X, y0 + 16, 5.4, C.second, MONO, 1);
                knob(POS_X, y0 + POS_Y, POS_R, pos[l]);
            }
        } else {
            chevron(y0 + STRIP_H / 2);
        }
    }
}

// a click here (not on a Live control): a strip opens
function onclick(x, y) {
    for (var l = 0; l < 3; l++) {
        var y0 = top(l);
        if (l !== focus && y >= y0 && y < y0 + STRIP_H) { setFocus(l, true); return; }
    }
}
onclick.local = 1;

// the Live controls: where each one goes, and whether it shows
function rectOf(n) { return [BOX_X + n[0], BOX_Y + n[1], n[2], n[3]]; }
function posRect(l) { return [POS_X - HIT / 2, top(l) + POS_Y - HIT / 2, HIT, HIT]; }
function want() {
    var w = [], on = page === 0 && !hidden;
    for (var l = 0; l < 3; l++) w.push([POS_N[l], on && l === focus && mode[l] === 0, posRect(l)]);
    w.push([FADE_N, on && focus === 0, [FADE_X, top(0) + FADE_Y0, FADE_W, FADE_Y1 - FADE_Y0]]);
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
    var LANE = { mode: 0, mmode: 1, amode: 2, tpos: 0, mpos: 1, apos: 2 };
    if (m === "mode" || m === "mmode" || m === "amode") { mode[LANE[m]] = Math.max(0, Math.min(2, Math.round(v))); place(); }
    else if (m === "tpos" || m === "mpos" || m === "apos") pos[LANE[m]] = v;
    else if (m === "fade") fadeV = v;
    else if (m === "page") { page = Math.round(v); hidden = 0; shown = {}; place(); }
    else if (m === "hidden") { hidden = 1; place(); }
    else if (m === "focus") { setFocus(v, false); return; }
    else return;
    mgraphics.redraw();
}
