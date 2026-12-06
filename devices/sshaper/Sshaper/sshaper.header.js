// sshaper.header.js - the middle section's header (jsui in the background layer; Max 8 / ES5: no let, const, arrows,
// classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v10. The box is 510 x 27
// at the device's (155, 0); the section's panel starts at its y 4 and runs on under the line / SHAPE displays:
//   | [LINES][SHAPE] ORDER [Up|Dn|Rnd]     timbre: road of 4 - movement: 3 steps   [Reset] [Undo]
//   | [LINES][SHAPE]                                     note A2 - F 8.6 kHz - res 30 % - 24 dB
// The page tabs (05a: outlined boxes like the Order buttons, the open one filled) and the Order tabs are drawn here,
// each behind a hidden Live parameter (they echo back); Reset and Undo go to sshaper~. Reset (05a, user 12-05: it was
// Reroll; it resets everything) needs a double-click: a first click arms it ("Again") for RESET_MS; a second click
// inside that resets. It repaints only when one of its values changes.
//
// in:  page <0|1>, order <0|1|2>, mode <0|1|2> (timbre line), mmode <0|1|2> (movement line), tcount <n>, mcount <n>
//      (the lines' markers or steps), canundo <0|1>, note <midi>, eqfo <oct> (10 = open), eqfr <0..1>, fslope <0|1>
// out: "p page <i>", "p order <i>" (to the hidden parameters), "undo", "reset"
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
var W = 510, H = 27;
var TAB_X = [14, 58], TAB_W = 42;              // LINES, SHAPE (mockup v10)
var ORDER_X = 112, SEG_X = 142, SEG_W = 24;    // the ORDER label; its three tabs (each SEG_W - 2 wide)
var BTN_Y = 9, BTN_H = 12;
var RESET_X = 408, UNDO_X = 440, BTN_W = 28;   // over the TONE column (device x 555 .. 665, mockup v10)
var STATUS_R = 392;                            // the status text ends here (right-aligned)
var RESET_MS = 400;                            // HAND-PICKED (user 12-05: "a short amount of time"): the double-click window

var P = { page: 0, order: 0, mode: 0, mmode: 0, tcount: 0, mcount: 0, canundo: 0, note: 45, eqfo: 7.09, eqfr: 0, fslope: 0 };
var armed = false;                             // Reset clicked once: a second click inside RESET_MS resets
var disarm = new Task(function () { armed = false; mgraphics.redraw(); }, this);
var ORDER_T = ["Up", "Dn", "Rnd"];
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
function frame(x, y, w, h, c) { col(c); mgraphics.set_line_width(1); mgraphics.rectangle_rounded(x + 0.5, y + 0.5, w - 1, h - 1, 2, 2); mgraphics.stroke(); }
function fillr(x, y, w, h, c) { col(c); mgraphics.rectangle_rounded(x, y, w, h, 2, 2); mgraphics.fill(); }
function btn(x, w, s, dim, on) {
    if (on) { fillr(x, BTN_Y, w, BTN_H, C.accent); text(s, x + w / 2, BTN_Y + 8.6, 7.5, C.bg, 1, 1); return; }
    frame(x, BTN_Y, w, BTN_H, dim ? C.divider : C.track); text(s, x + w / 2, BTN_Y + 8.6, 7.5, dim ? C.dim : C.label, 0, 1);
}

function hdiv(x) { col(C.divider); mgraphics.set_line_width(0.8); mgraphics.move_to(x, BTN_Y + 1); mgraphics.line_to(x, BTN_Y + BTN_H - 1); mgraphics.stroke(); }
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }
function laneText(name, m, n) {
    m = Math.round(m);
    if (m === 1) return name + ": " + (n > 1 ? "road of " + n : (n === 1 ? "1 mark" : "click commits"));
    if (m === 2) return name + ": " + (n > 0 ? n + (n === 1 ? " step" : " steps") : "click for steps");
    return "";
}
function statusText() {
    var a = laneText("timbre", P.mode, P.tcount), b = laneText("movement", P.mmode, P.mcount);
    if (a && b) return a + DOT + b;
    return a || b || "drag along the lines";
}
function filterText() {
    if (P.eqfo >= 10 - 1e-3) return "filter open";
    var hz = 440 * Math.pow(2, (P.note - 69) / 12) * Math.pow(2, P.eqfo);
    var f = hz >= 1000 ? (Math.round(hz / 100) / 10).toFixed(1) + " kHz" : Math.round(hz) + " Hz";
    return "F " + f + DOT + "res " + Math.round(P.eqfr * 100) + " %" + DOT + (P.fslope > 0.5 ? "24" : "12") + " dB";
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 4, W, H - 4, C.panel);
    rect(8, 10, 2, 10, C.accent);   // (06b: centred on the buttons' row, y 9 .. 21)
    var page = Math.round(P.page) === 1 ? 1 : 0;
    var names = ["LINES", "SHAPE"];
    for (var k = 0; k < 2; k++) {   // outlined like the Order buttons; the open one filled (user 12-05)
        // (06b, user 12-06: centred both ways: the same baseline as every other button, no sideways nudge)
        if (k === page) { fillr(TAB_X[k], BTN_Y, TAB_W, BTN_H, C.accent); text(names[k], TAB_X[k] + TAB_W / 2, BTN_Y + 8.6, 7.5, C.bg, 1, 1, 0.6); }
        else { frame(TAB_X[k], BTN_Y, TAB_W, BTN_H, C.track); text(names[k], TAB_X[k] + TAB_W / 2, BTN_Y + 8.6, 7.5, C.label, 1, 1, 0.6); }
    }
    hdiv(TAB_X[1] + TAB_W + 5);   // dim lines between the groups (06b, mockup v11)
    if (page === 1) {
        text("note " + noteName(P.note) + DOT + filterText(), W - 8, 19, 7, C.label, 0, 2);
        return;
    }
    // ORDER: which step a new note plays (Seq lanes only)
    var seq = Math.round(P.mode) === 2 || Math.round(P.mmode) === 2;
    text("ORDER", ORDER_X, 18.3, 6.8, seq ? C.label : C.dim, 0, 0, 0.25);
    for (var i = 0; i < 3; i++) {
        var x = SEG_X + i * SEG_W, on = Math.round(P.order) === i;
        if (on && seq) { fillr(x + 1, BTN_Y, SEG_W - 2, BTN_H, C.accent); text(ORDER_T[i], x + SEG_W / 2, BTN_Y + 8.6, 7.5, C.bg, 1, 1); }
        else { frame(x + 1, BTN_Y, SEG_W - 2, BTN_H, on ? (seq ? C.accent : C.dim) : (seq ? C.track : C.divider)); text(ORDER_T[i], x + SEG_W / 2, BTN_Y + 8.6, 7.5, seq ? C.label : C.dim, 0, 1); }
    }
    hdiv(SEG_X + 3 * SEG_W + 4); hdiv(RESET_X - 8);
    text(statusText(), STATUS_R, 19, 7, C.label, 0, 2);
    btn(RESET_X, BTN_W, armed ? "Again" : "Reset", false, armed);
    btn(UNDO_X, BTN_W, "Undo", !(P.canundo > 0));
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
    for (var k = 0; k < 2; k++) if (inRect(x, y, [TAB_X[k] - 1, BTN_Y - 3, TAB_W + 2, BTN_H + 6])) { outlet(0, "p", "page", k); return; }
    if (Math.round(P.page) === 1) return;
    for (var i = 0; i < 3; i++) if (inRect(x, y, [SEG_X + i * SEG_W, BTN_Y - 3, SEG_W, BTN_H + 6])) { outlet(0, "p", "order", i); return; }
    if (inRect(x, y, [RESET_X - 2, BTN_Y - 3, BTN_W + 4, BTN_H + 6])) {
        disarm.cancel();
        if (armed) { armed = false; outlet(0, "reset"); }
        else { armed = true; disarm.schedule(RESET_MS); }
        mgraphics.redraw();
        return;
    }
    if (inRect(x, y, [UNDO_X - 2, BTN_Y - 3, BTN_W + 4, BTN_H + 6])) outlet(0, "undo");
}
