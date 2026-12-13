// sshaper.header.js - the middle section's header (jsui in the background layer; Max 8 / ES5: no let, const, arrows,
// classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v21 (build 08a). The box is
// 560 x 27 at the device's (155, 0); the section's panel starts at its y 4 and runs on under the pages:
//   | [LANES][FILTER][AMP] |                         | [<- Undo][(o) Reset] | TONE ----   MOVEMENT --   (LANES page)
//   | [LANES][FILTER][AMP] |                         | [<- Undo][(o) Reset] | note A2 - F 8.6 kHz - res 30 % - 24 dB
// 12d (user 12-12, mockup lanes_page_v6): five equal buttons (LANES, a shorter word than SEQUENCE, user: "better word
// for sequence, so It's shorter"); Undo and Reset right-aligned on the lanes' right edge (device x 563, the wells'
// right wall), away from the tabs, so the TONE column below has the full height; on the LANES page this header draws
// the TONE column's two titles (TONE, MOVEMENT) on the wheels' title baseline (y 19, draw.h title) with the column's
// dividers, the TONE view's rows starting under them at the lanes' wells (y 27). The page tabs (08a: square corners,
// the open one filled) sit behind the hidden Page parameter (it echoes back); Undo and Reset (icons: a clean hook
// arrow, a round arrow, user 12-08) go to sshaper~. Reset (05a) needs a double-click: a first click
// arms it ("Again") for RESET_MS; a second click inside that resets. Each line's ORDER is on the line (08a).
// It repaints only when one of its values changes.
//
// in:  page <0..4> (BODY, SHAPE, FILTER, AMP, RANDOM), canundo <0|1>, note <midi>, eqfo <oct> (10 = open), eqfr <0..1>, fslope <0|1>
// out: "p page <i>" (to the hidden parameter), "undo", "reset"
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates). tools/build_device.py checks W and H.
var W = 560, H = 27;
// 12h (user 12-13 13:40 .. 13:50, option B of tabs_width_v1): BODY (was LANES), SHAPE, FILTER, AMP, a gap, RANDOM, and
// Undo / Reset, every button 52 wide like Drag (4 px apart, 5 px from the wall); Reset still ends on the wells' right wall
var NT = 5, TAB_X = [5, 61, 117, 173, 239], TAB_W = [52, 52, 52, 52, 52];
var TAB_T = ["BODY", "SHAPE", "FILTER", "AMP", "RANDOM"];
var BODY = 0, SHAPE = 1, FILTER = 2, AMP = 3, RANDOM = 4;
var BTN_Y = 9, BTN_H = 12;
var UNDO_X = 300, RESET_X = 356, BTN_W = 52;      // 12h: the tabs' size, Reset ending on the wells' right wall (x 408 = device 563)
// 12d: the TONE column's titles on the LANES page (sshaper.tone.js CX, CW: its box at this box's x TONE_X)
var TONE_X = 412, TCX = [5, 78.5], TCW = 64.5, TITLE_Y = 19;
var RESET_MS = 400;                               // HAND-PICKED (user 12-05: "a short amount of time"): the double-click window

var P = { page: 0, canundo: 0, note: 45, eqfo: 7.09, eqfr: 0, fslope: 0 };
var armed = false;                                // Reset clicked once: a second click inside RESET_MS resets
var disarm = new Task(function () { armed = false; mgraphics.redraw(); }, this);
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
var DOT = " \u00b7 ";

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c) { col(c); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function font(size, f) { mgraphics.select_font_face(f === 2 ? MONO : (f ? BOLD : FONT)); mgraphics.set_font_size(size); }
function tw(s) { return mgraphics.text_measure(s)[0]; }
function text(s, x, y, size, c, f, align, sp) {
    font(size, f);
    s = "" + s;
    sp = sp || 0;
    var w = tw(s) + sp * Math.max(0, s.length - 1), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += tw(ch) + sp; }
}
function frame(x, y, w, h, c) { col(c); mgraphics.set_line_width(1); mgraphics.rectangle(x + 0.5, y + 0.5, w - 1, h - 1); mgraphics.stroke(); }
function line(x0, y0, x1, y1) { mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); }

function hdiv(x) { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(x, BTN_Y + 1); mgraphics.line_to(x, BTN_Y + BTN_H - 1); mgraphics.stroke(); }
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }
function filterText() {
    if (P.eqfo >= 10 - 1e-3) return "filter open";
    var hz = 440 * Math.pow(2, (P.note - 69) / 12) * Math.pow(2, P.eqfo);
    var f = hz >= 1000 ? (Math.round(hz / 100) / 10).toFixed(1) + " kHz" : Math.round(hz) + " Hz";
    return "F " + f + DOT + "res " + Math.round(P.eqfr * 100) + " %" + DOT + (P.fslope > 0.5 ? "24" : "12") + " dB";
}
// Undo / Reset: a word and its icon, centred together (mockup v21)
function iconBtn(x, s, icon, dim, on) {
    var y = BTN_Y, c = on ? C.bg : (dim ? C.dim : C.label);
    if (on) rect(x, y, BTN_W, BTN_H, C.accent); else frame(x, y, BTN_W, BTN_H, dim ? C.divider : C.track);
    text(s, x + BTN_W / 2 + 4, y + 8.6, 7.5, c, 0, 1);
    var ix = x + BTN_W / 2 - s.length * 2.1 - (icon === "undo" ? 4.2 : 3), iy = y + 6;
    col(c); mgraphics.set_line_width(1); mgraphics.new_path();
    if (icon === "undo") {   // a clean hook arrow: no overlap (user 12-08)
        line(ix - 3.4, iy - 1.6, ix + 1, iy - 1.6);
        mgraphics.arc(ix + 1, iy + 0.95, 2.55, -Math.PI / 2, Math.PI / 2);
        mgraphics.line_to(ix - 1.2, iy + 3.5);
        line(ix - 1.6, iy - 3.4, ix - 3.4, iy - 1.6); mgraphics.line_to(ix - 1.6, iy + 0.2);
        mgraphics.stroke();
    } else {
        mgraphics.arc(ix, iy, 2.8, -40 * Math.PI / 180, 250 * Math.PI / 180); mgraphics.stroke();
        mgraphics.move_to(ix + 1.2, iy - 3.8); mgraphics.line_to(ix + 3.4, iy - 1.9); mgraphics.line_to(ix + 0.6, iy - 0.9); mgraphics.close_path(); mgraphics.fill();
    }
}

// 12d: the TONE column's two titles as the wheels' (draw.h title: a 2 x 10 bar, 7.5 bold, 1.2 spacing) and the column's
// left edge and middle divider, which the TONE view carries on below y 27
function toneTitles() {
    var names = ["TONE", "MOVEMENT"];
    col(C.divider); mgraphics.set_line_width(0.8);
    line(TONE_X + 0.4, 7, TONE_X + 0.4, H); line(TONE_X + (TCX[0] + TCW + TCX[1]) / 2, 11, TONE_X + (TCX[0] + TCW + TCX[1]) / 2, H);
    mgraphics.stroke();
    for (var i = 0; i < 2; i++) {
        var x = TONE_X + TCX[i];
        rect(x, TITLE_Y - 8, 2, 10, C.accent);
        text(names[i], x + 6, TITLE_Y, 7.5, C.text, 1, 0, 1.2);
        font(7.5, 1);
        var w = tw(names[i]) + 1.2 * (names[i].length - 1);
        col(C.divider); mgraphics.set_line_width(0.8); line(x + 6 + w + 4, TITLE_Y - 3, x + TCW, TITLE_Y - 3); mgraphics.stroke();
    }
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 4, W, H - 4, C.panel);
    var page = Math.max(0, Math.min(NT - 1, Math.round(P.page)));
    for (var k = 0; k < NT; k++) {
        if (k === page) { rect(TAB_X[k], BTN_Y, TAB_W[k], BTN_H, C.accent); text(TAB_T[k], TAB_X[k] + TAB_W[k] / 2, BTN_Y + 8.6, 7.5, C.bg, 1, 1, 1.2); }
        else { frame(TAB_X[k], BTN_Y, TAB_W[k], BTN_H, C.track); text(TAB_T[k], TAB_X[k] + TAB_W[k] / 2, BTN_Y + 8.6, 7.5, C.label, 1, 1, 1.2); }
    }
    hdiv(TAB_X[AMP] + TAB_W[AMP] + 7);
    hdiv(TAB_X[RANDOM] + TAB_W[RANDOM] + 5);
    hdiv(UNDO_X - 6);
    if (page === FILTER) text("note " + noteName(P.note) + DOT + filterText(), W - 6, 19, 7, C.label, 0, 2);
    if (page === BODY || page === SHAPE || page === RANDOM) toneTitles();
    iconBtn(UNDO_X, "Undo", "undo", !(P.canundo > 0), false);
    iconBtn(RESET_X, armed ? "Again" : "Reset", "reset", false, armed);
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
    for (var k = 0; k < NT; k++) if (inRect(x, y, [TAB_X[k] - 1, BTN_Y - 3, TAB_W[k] + 2, BTN_H + 6])) { outlet(0, "p", "page", k); return; }
    if (inRect(x, y, [RESET_X - 1, BTN_Y - 3, BTN_W + 2, BTN_H + 6])) {
        disarm.cancel();
        if (armed) { armed = false; outlet(0, "reset"); }
        else { armed = true; disarm.schedule(RESET_MS); }
        mgraphics.redraw();
        return;
    }
    if (inRect(x, y, [UNDO_X - 1, BTN_Y - 3, BTN_W + 2, BTN_H + 6])) outlet(0, "undo");
}
