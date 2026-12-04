// sshaper.follow.js - the FOLLOW column on the left of the EQ page (jsui in the background layer; Max 8 / ES5: no let,
// const, arrows, classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v08. The
// box is 88 x 142 at the device's (155, 27), under the header; the section's panel ends at its y 138:
//   | FOLLOW
//   | (dial) INH         Live's own dials sit on the two dial cells; this view draws the panel, the title, the names,
//   |        100 %       the values, the ANCHOR note box and the hints. It repaints only when a value changes.
//   | (dial) NOISE
//   | ANCHOR [A2 v]      drag the box up / down: a semitone per 4 px (double-click: back to A2)
//
// in:  finh <5..100>, fnoise <5..100>, anchor <midi note>
// out: "p anchor <midi note>" (to the hidden Anchor parameter, which echoes back)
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

// layout (1x, this box's own coordinates). tools/build_device.py places the Live dials to match (it checks these).
var W = 88, H = 142, PANEL_H = 138;
var DIAL_X = 24, DIAL_Y0 = 29, DIAL_DY = 32;   // the dials' centres: (DIAL_X, DIAL_Y0 + k * DIAL_DY)
var LABEL_X = 40;
var BOX_X = 12, BOX_Y = 93, BOX_W = 44, BOX_H = 13;   // the anchor note box
var PX_PER_NOTE = 4;                                  // HAND-PICKED: drag 4 px for a semitone
var ANCHOR_DEFAULT = 45;                              // agreed (12-04): A2

var P = { finh: 100, fnoise: 100, anchor: ANCHOR_DEFAULT };
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
var drag = null;   // [y at the click, the anchor then]

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c) { col(c); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function font(size, f) { mgraphics.select_font_face(f === 2 ? MONO : (f ? BOLD : FONT)); mgraphics.set_font_size(size); }
function tw(s) { return mgraphics.text_measure(s)[0]; }
function text(s, x, y, size, c, f, sp) {
    font(size, f);
    s = "" + s;
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(x, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(x, y); mgraphics.show_text(ch); x += tw(ch) + sp; }
}
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    rect(W - 0.8, 0, 0.8, PANEL_H - 5, C.divider);   // the divider from the EQ curve
    text("FOLLOW", 12, 8, 6.8, C.text, 0, 0.25);
    var rows = [["INH", P.finh], ["NOISE", P.fnoise]];
    for (var k = 0; k < 2; k++) {
        var cy = DIAL_Y0 + k * DIAL_DY;
        text(rows[k][0], LABEL_X, cy - 3, 6.8, C.label, 0, 0.25);
        text(Math.round(rows[k][1]) + " %", LABEL_X, cy + 8, 7, C.text, 2);
    }
    text("ANCHOR", BOX_X, BOX_Y - 5, 6.8, C.label, 0, 0.25);
    col(C.well); mgraphics.rectangle_rounded(BOX_X, BOX_Y, BOX_W, BOX_H, 2, 2); mgraphics.fill();
    col(drag ? C.accent : C.track); mgraphics.set_line_width(1);
    mgraphics.rectangle_rounded(BOX_X + 0.5, BOX_Y + 0.5, BOX_W - 1, BOX_H - 1, 2, 2); mgraphics.stroke();
    text(noteName(P.anchor), BOX_X + 5, BOX_Y + 9.3, 7, C.text, 2);
    col(C.label); mgraphics.set_line_width(1);   // up / down arrows: drag
    mgraphics.move_to(BOX_X + 35, BOX_Y + 5); mgraphics.line_to(BOX_X + 38, BOX_Y + 2.5); mgraphics.line_to(BOX_X + 41, BOX_Y + 5); mgraphics.stroke();
    mgraphics.move_to(BOX_X + 35, BOX_Y + 8); mgraphics.line_to(BOX_X + 38, BOX_Y + 10.5); mgraphics.line_to(BOX_X + 41, BOX_Y + 8); mgraphics.stroke();
    text("where a layer leans", BOX_X, 118, 6, C.dim, 0);
    text("below 100 % follow", BOX_X, 127, 6, C.dim, 0);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function inBox(x, y) { return x >= BOX_X - 2 && x < BOX_X + BOX_W + 2 && y >= BOX_Y - 3 && y < BOX_Y + BOX_H + 3; }

function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    drag = inBox(x, y) ? [y, P.anchor] : null;
    mgraphics.redraw();
}
function ondrag(x, y, but, cmd, shift, capslock, option, ctrl) {
    if (!drag) return;
    var n = Math.max(0, Math.min(127, Math.round(drag[1] + (drag[0] - y) / PX_PER_NOTE)));
    if (n !== Math.round(P.anchor)) { P.anchor = n; outlet(0, "p", "anchor", n); mgraphics.redraw(); }
    if (!but) { drag = null; mgraphics.redraw(); }
}
function ondblclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    if (inBox(x, y)) { P.anchor = ANCHOR_DEFAULT; outlet(0, "p", "anchor", ANCHOR_DEFAULT); mgraphics.redraw(); }
}
