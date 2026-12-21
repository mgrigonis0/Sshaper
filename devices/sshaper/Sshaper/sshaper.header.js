// sshaper.header.js - the header (jsui in the background layer; Max 8 / ES5: no let, const, arrows, classes or template
// strings; plain ASCII). 15c (the redesign, user 12-15, mockup redesign_v4): the box is 648 x 27 at the device's (0, 0),
// over the left panel (which starts at its y 4 and runs on under the pages):
//   | LANES        [ FILTER ][  AMP  ][ RANDOM ]                      (FILTER: note A2 - F 8.6 kHz ...) [ Undo ][ Reset ]
// On the grid below (user 12-15 14:36: "they just looked plopped down"): 15d (mockup v5) the LANES title over the lane
// list (8 .. 92; no SOUND tab: page 0 is reached by a lane's click), FILTER
// and AMP splitting the tool column (96 .. 206, 4 apart), RANDOM from the spectrum's left edge (210), Reset ending on its
// right edge (648). The page tabs sit behind the hidden Page parameter (it echoes back); Undo and Reset go to sshaper~.
// Reset (05a) needs a double-click: a first click arms it ("Again") for RESET_MS; a second click inside that resets.
// It repaints only when one of its values changes.
//
// in:  page <0..3> (SOUND, FILTER, AMP, RANDOM), canundo <0|1>, note <midi>, eqfo <oct> (10 = open), eqfr <0..1>, fslope <0|1|2>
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

// layout (1x, this box's own coordinates = the device's). tools/build_device.py checks W and H.
var W = 648, H = 27;
// 15d (mockup v5): no SOUND tab (a lane's click in the list is the way back to its tools); a LANES title over the list
// 21a (user 12-16, mockup edit_v4): the title reads SOUND; EDIT (the old RANDOM page) right of it, ending with the list
// (92); a gap, then FILTER | AMP
var NT = 3, TAB_X = [152, 208, 96], TAB_W = [52, 52, 52], TAB_P = [1, 2, 3];   // 22a (user 12-21, tabs v4): EDIT, FILTER, AMP from the page's left edge, one width
var TAB_T = ["FILTER", "AMP", "EDIT"];
var TITLE_X = 8, TITLE_Y = 18;
var SOUND = 0, FILTER = 1, AMP = 2, RANDOM = 3;
var BTN_Y = 8, BTN_H = 14;
var UNDO_X = 540, RESET_X = 596, BTN_W = 52;      // Reset ending on the spectrum's right edge (648)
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
function frame(x, y, w, h, c) { col(c); mgraphics.set_line_width(0.8); mgraphics.rectangle(x + 0.4, y + 0.4, w - 0.8, h - 0.8); mgraphics.stroke(); }

function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }
function filterText() {
    if (P.eqfo >= 10 - 1e-3) return "filter open";
    var hz = 440 * Math.pow(2, (P.note - 69) / 12) * Math.pow(2, P.eqfo);
    var f = hz >= 1000 ? (Math.round(hz / 100) / 10).toFixed(1) + " kHz" : Math.round(hz) + " Hz";
    return "F " + f + DOT + "res " + Math.round(P.eqfr * 100) + " %" + DOT + (P.fslope > 1.5 ? "48" : (P.fslope > 0.5 ? "24" : "12")) + " dB";
}
// a section's title (as the list's and the sound column's: a 2 x 10 accent bar, 7.5 bold)
function title(s, x, y) { rect(x, y - 7.5, 2, 10, C.accent); text(s, x + 6, y + 1, 7.5, C.text, 1, 0, 0.6); }
// a button as the mockup's: the open one filled, the others framed
function button(s, x, w, on, dim) {
    if (on) rect(x, BTN_Y, w, BTN_H, C.accent); else frame(x, BTN_Y, w, BTN_H, C.track);
    text(s, x + w / 2, BTN_Y + BTN_H / 2 + 2.4, 6.5, on ? C.text : (dim ? C.dim : C.label), 0, 1);
}

// 22a: a tab as the list's rows: a dark well; the open one runs down into its page (as a picked lane into its tools)
function tab(s, x, w, on) {
    if (on) { rect(x, BTN_Y, w, H - BTN_Y, C.well); rect(x, BTN_Y, w, 1.6, C.accent); }
    else rect(x, BTN_Y, w, BTN_H, C.well);
    text(s, x + w / 2, BTN_Y + BTN_H / 2 + 2.4, 6.5, on ? C.text : C.label, 1, 1);
}
function paint() {
    rect(0, 0, W, H, C.bg);
    rect(4, 4, W - 4, H - 4, C.panel);
    var page = Math.max(0, Math.min(3, Math.round(P.page)));   // (0 the lanes, no tab; 1 .. 3 TAB_P)
    title("SOUND", TITLE_X, TITLE_Y);
    for (var k = 0; k < NT; k++) tab(TAB_T[k], TAB_X[k], TAB_W[k], TAB_P[k] === page);
    if (page === FILTER) text("anchor " + noteName(P.note) + DOT + filterText(), UNDO_X - 8, BTN_Y + BTN_H / 2 + 2.4, 6.5, C.label, 0, 2);
    button("Undo", UNDO_X, BTN_W, false, !(P.canundo > 0));
    button(armed ? "Again" : "Reset", RESET_X, BTN_W, armed, false);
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
    for (var k = 0; k < NT; k++) if (inRect(x, y, [TAB_X[k] - 1, BTN_Y - 3, TAB_W[k] + 2, BTN_H + 6])) { outlet(0, "p", "page", TAB_P[k]); return; }
    if (inRect(x, y, [RESET_X - 1, BTN_Y - 3, BTN_W + 2, BTN_H + 6])) {
        disarm.cancel();
        if (armed) { armed = false; outlet(0, "reset"); }
        else { armed = true; disarm.schedule(RESET_MS); }
        mgraphics.redraw();
        return;
    }
    if (inRect(x, y, [UNDO_X - 1, BTN_Y - 3, BTN_W + 2, BTN_H + 6])) outlet(0, "undo");
}
