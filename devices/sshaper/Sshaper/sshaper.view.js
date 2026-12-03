// sshaper.view.js - the MEMORY panel's lower part (jsui in the background layer; Max 8 / ES5: no let, const, arrows,
// classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v05. The box is
// 352 x 55 at the device's (155, 114), under the line display (sshaper.line), never overlapping it:
//   ---------------------------------------------------------------
//   (FADE dial) INHARM FADE   ORDER              [Reroll] [ Undo ]
//               40 %          [Up][Down][Rnd]   new seed  removes commit 12
// Live's own dial sits on top of the fade cell; this view draws the panel, the divider, the labels, the value, the
// hints, the Order tabs and the Reroll and Undo buttons (Tshaper's pattern: a hidden Live parameter behind each drawn button).
// It repaints only when one of its values changes.
//
// in:  fade <0..100>, mode <0|1|2>, order <0|1|2>, count <n commits>, back <0|1> (an Undo brings back a rerolled line)
// out: "p order <0|1|2>" (to the hidden Order parameter, which echoes back), "undo", "reroll"
// Max calls a function named like an incoming message instead of anything(): none here is named fade, mode, order
// count or back.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), divider: hex("#2e2e30"), text: hex("#efeeef"), label: hex("#b7b7b8"),
    dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates). tools/build_device.py places the Live controls to match (it checks these).
var W = 352, H = 55;
var PANEL_BOTTOM = 51;              // the panel ends at the device's y 165
var FADE_X = 30, FADE_Y = 27;       // the fade dial's centre
var ORDER_X = 128, ORDER_Y = 22;    // the Order tabs' top-left (98 x 13)
var REROLL_X = 232, REROLL_Y = 22;  // the Reroll button's top-left (50 x 13)
var UNDO_X = 290, UNDO_Y = 22;      // the Undo button's top-left (54 x 13)

var P = { fade: 40, mode: 0, order: 0, count: 1, back: 0 };
var ORDER_T = ["Up", "Down", "Rnd"], TAB_W = 30, TAB_DX = 34, TAB_H = 13, UNDO_W = 54, REROLL_W = 50;

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c) { col(c); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function font(size, f) { mgraphics.select_font_face(f === 2 ? MONO : (f ? BOLD : FONT)); mgraphics.set_font_size(size); }
function tw(s) { return mgraphics.text_measure(s)[0]; }
function spacedW(s, sp) { var w = 0; for (var i = 0; i < s.length; i++) w += tw(s.charAt(i)); return w + sp * Math.max(0, s.length - 1); }
function text(s, x, y, size, c, f, align, sp) {
    font(size, f);
    s = "" + s;
    sp = sp || 0;
    var w = sp > 0 ? spacedW(s, sp) : tw(s), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += tw(ch) + sp; }
}

function frame(x, y, w, h, c) { col(c); mgraphics.set_line_width(1); mgraphics.rectangle_rounded(x + 0.5, y + 0.5, w - 1, h - 1, 2, 2); mgraphics.stroke(); }
function fillr(x, y, w, h, c) { col(c); mgraphics.rectangle_rounded(x, y, w, h, 2, 2); mgraphics.fill(); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_BOTTOM, C.panel);
    rect(8, 3, W - 16, 0.8, C.divider);
    // the fade dial's name and value beside it (THEME layout rule 3)
    text("INHARM FADE", FADE_X + 16, FADE_Y - 3, 6.8, C.label, 0, 0, 0.25);
    text(Math.round(P.fade) + " %", FADE_X + 16, FADE_Y + 8, 7.5, C.text, 2, 0);
    text("ORDER", ORDER_X, ORDER_Y - 5, 6.8, C.label, 0, 0, 0.25);
    var live = Math.round(P.mode) === 2;
    for (var i = 0; i < 3; i++) {   // On: filled in the accent; Off: a 1 px outline; outside Seq: all dim
        var x = ORDER_X + i * TAB_DX, on = Math.round(P.order) === i;
        if (on && live) { fillr(x, ORDER_Y, TAB_W, TAB_H, C.accent); text(ORDER_T[i], x + TAB_W / 2, ORDER_Y + 9.3, 7.5, C.bg, 1, 1); }
        else { frame(x, ORDER_Y, TAB_W, TAB_H, on ? (live ? C.accent : C.dim) : (live ? C.track : C.divider)); text(ORDER_T[i], x + TAB_W / 2, ORDER_Y + 9.3, 7.5, live ? C.label : C.dim, 0, 1); }
    }
    if (!live) text("sequence only", ORDER_X, ORDER_Y + 23, 6.5, C.dim, 0, 0);
    frame(REROLL_X, REROLL_Y, REROLL_W, TAB_H, C.track);
    text("Reroll", REROLL_X + REROLL_W / 2, REROLL_Y + 9.3, 7.5, C.label, 0, 1);
    text("new seed", REROLL_X + REROLL_W / 2, REROLL_Y + 23, 6.5, C.dim, 0, 1);
    var can = P.count > 1 || P.back > 0;
    frame(UNDO_X, UNDO_Y, UNDO_W, TAB_H, can ? C.track : C.divider);
    text("Undo", UNDO_X + UNDO_W / 2, UNDO_Y + 9.3, 7.5, can ? C.label : C.dim, 0, 1);
    text(P.count > 1 ? "removes commit " + P.count : (P.back > 0 ? "brings the line back" : "nothing to undo"), UNDO_X + UNDO_W / 2, UNDO_Y + 23, 6.5, C.dim, 0, 1);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function inRect(x, y, r) { return x >= r[0] && x < r[0] + r[2] && y >= r[1] && y < r[1] + r[3]; }

function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    for (var i = 0; i < 3; i++) if (inRect(x, y, [ORDER_X + i * TAB_DX - 2, ORDER_Y - 3, TAB_W + 4, TAB_H + 6])) { outlet(0, "p", "order", i); return; }
    if (inRect(x, y, [UNDO_X - 2, UNDO_Y - 3, UNDO_W + 4, TAB_H + 6])) { outlet(0, "undo"); return; }
    if (inRect(x, y, [REROLL_X - 2, REROLL_Y - 3, REROLL_W + 4, TAB_H + 6])) outlet(0, "reroll");
}
