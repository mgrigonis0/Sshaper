// sshaper.tone.js - the TONE column on the right of the LINES page (jsui in the background layer; Max 8 / ES5: no let,
// const, arrows, classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v10. The
// box is 110 x 142 at the device's (555, 27), under the header; the section's panel ends at its y 138:
//   | TONE                FOLLOW
//   | (dial) INH          (o) 100 %  Live's own dials sit on the TONE dial cells; this view draws the panel, the
//   |        0.0 dB       |          dividers, the titles, the short names, the values, the FOLLOW knobs (06b: drawn
//   | (dial) NOISE        (o) 60 %   here, drag up / down, double-click: 100 %; their values beside them, mockup v11),
//   |        -6.0 dB                 the ANCHOR note box and the hint. It repaints only when a value changes.
//   | (dial) TILT         ANCHOR [A2 v]   drag the box up / down: a semitone per 4 px (double-click: back to A2)
//   | (dial) MOVE         where a layer leans
// FOLLOW (moved here from the EQ page in 05a, user 12-05): how far the inharmonic and the noise layer follow the note,
// right of the two layers they belong to; MOVE AMOUNT: how far the sound wobbles, 0 .. 200 % (04f).
//
// in:  inh <dB>, noise <dB>, tilt <dB/oct>, mamt <%>, finh <5..100>, fnoise <5..100>, anchor <midi note>
// out: "p anchor <midi note>", "p finh <%>", "p fnoise <%>" (to the hidden parameters, which echo back)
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
var W = 110, H = 142, PANEL_H = 138;
var DIAL_X = 16, DIAL_Y0 = 29, DIAL_DY = 30;   // the TONE dials' centres: (DIAL_X, DIAL_Y0 + k * DIAL_DY)
var LABEL_X = 31;
var FOL_X = 79, FOL_Y0 = 29, FOL_DY = 30;      // the FOLLOW knobs' centres (drawn here, 06b; the TONE rows' heights)
var FOL_R = 6.2, FOL_LO = 5, FOL_HI = 100;     // their radius (mockup v11) and range (agreed 12-04: 5 .. 100 %)
var FOL_PX = 1;                                // HAND-PICKED: 1 % a pixel of drag
var COL2_X = 70;                               // the FOLLOW column's left edge
var BOX_X = 70, BOX_Y = 89, BOX_W = 34, BOX_H = 13;   // the anchor note box
var PX_PER_NOTE = 4;                                  // HAND-PICKED: drag 4 px for a semitone
var ANCHOR_DEFAULT = 45;                              // agreed (12-04): A2

var P = { inh: 0, noise: 0, tilt: 0, mamt: 100, finh: 100, fnoise: 100, anchor: ANCHOR_DEFAULT };
var ROWS = [["INH", "inh", " dB", 1], ["NOISE", "noise", " dB", 1], ["TILT", "tilt", "dB/oct", 1], ["MOVE", "mamt", " %", 0]];
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
var drag = null;   // [y at the click, the value then, what: "anchor" / "finh" / "fnoise"]

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c) { col(c); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function font(size, f) { mgraphics.select_font_face(f === 2 ? MONO : (f ? BOLD : FONT)); mgraphics.set_font_size(size); }
function tw(s) { return mgraphics.text_measure(s)[0]; }
function text(s, x, y, size, c, f, sp, align) {
    font(size, f);
    s = "" + s;
    col(c);
    if (align === 1) x -= tw(s) / 2;
    if (!(sp > 0)) { mgraphics.move_to(x, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(x, y); mgraphics.show_text(ch); x += tw(ch) + sp; }
}
function fmt(v, d, sign) {
    var m = Math.pow(10, d), r = Math.round(v * m) / m;
    return (r < 0 ? "-" : (sign && r > 0 ? "+" : "")) + Math.abs(r).toFixed(d);
}
function noteName(n) { n = Math.round(n); return NOTE_N[((n % 12) + 12) % 12] + (Math.floor(n / 12) - 1); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    rect(0, 0, 0.8, PANEL_H - 5, C.divider);   // the divider from the lines
    text("TONE", 4, 8, 6.8, C.text, 0, 0.25);
    for (var k = 0; k < 4; k++) {
        var cy = DIAL_Y0 + k * DIAL_DY, r = ROWS[k], v = P[r[1]];
        text(r[0], LABEL_X, cy - 3, 6.8, C.label, 0, 0.25);
        // (the tilt's value must stay clear of the anchor box at x 70: no decimal from 10 dB/oct, a smaller size)
        var d = r[1] === "tilt" && Math.abs(v) >= 9.95 ? 0 : r[3];
        text(fmt(v, d, false) + r[2], LABEL_X, cy + 8, r[1] === "tilt" ? 6 : 6.5, C.text, 2);
    }
    // FOLLOW: right of the two layers it belongs to; dim lines set the groups apart (06b, mockup v11)
    text("FOLLOW", COL2_X, 8, 6.8, C.text, 0, 0.25);
    col(C.divider); mgraphics.set_line_width(0.6); mgraphics.move_to(COL2_X, 10.5); mgraphics.line_to(COL2_X + 33, 10.5); mgraphics.stroke();
    mgraphics.move_to(COL2_X - 4, 2); mgraphics.line_to(COL2_X - 4, 130); mgraphics.stroke();
    mgraphics.move_to(COL2_X, 74); mgraphics.line_to(COL2_X + 36, 74); mgraphics.stroke();
    var fol = [P.finh, P.fnoise];
    for (var j = 0; j < 2; j++) {
        var fy = FOL_Y0 + j * FOL_DY;
        knob(FOL_X, fy, FOL_R, (fol[j] - FOL_LO) / (FOL_HI - FOL_LO), drag && drag[2] === (j ? "fnoise" : "finh"));
        text(Math.round(fol[j]) + " %", FOL_X + 10, fy + 2.3, 6.5, C.text, 2);
    }
    text("ANCHOR", BOX_X, BOX_Y - 4, 6.8, C.label, 0, 0.25);
    col(C.well); mgraphics.rectangle_rounded(BOX_X, BOX_Y, BOX_W, BOX_H, 2, 2); mgraphics.fill();
    col(drag ? C.accent : C.track); mgraphics.set_line_width(1);
    mgraphics.rectangle_rounded(BOX_X + 0.5, BOX_Y + 0.5, BOX_W - 1, BOX_H - 1, 2, 2); mgraphics.stroke();
    text(noteName(P.anchor), BOX_X + 4, BOX_Y + 9, 7, C.text, 2);
    col(C.label); mgraphics.set_line_width(0.9);   // up / down arrows: drag
    mgraphics.move_to(BOX_X + 25, BOX_Y + 4.5); mgraphics.line_to(BOX_X + 27.5, BOX_Y + 2); mgraphics.line_to(BOX_X + 30, BOX_Y + 4.5); mgraphics.stroke();
    mgraphics.move_to(BOX_X + 25, BOX_Y + 7.5); mgraphics.line_to(BOX_X + 27.5, BOX_Y + 10); mgraphics.line_to(BOX_X + 30, BOX_Y + 7.5); mgraphics.stroke();
    text("where a", COL2_X, 115, 6, C.dim, 0);
    text("layer leans", COL2_X, 123, 6, C.dim, 0);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

// a knob (06b): a 270-degree track from the lower left, the value in accent, a needle (mockup v11; draw.h knob)
function knob(cx, cy, r, f, hot) {
    f = Math.max(0, Math.min(1, f));
    var a0 = 0.75 * Math.PI, a1 = 2.25 * Math.PI, av = a0 + (a1 - a0) * f;
    mgraphics.set_line_width(2);
    col(C.track); mgraphics.arc(cx, cy, r, a0, a1); mgraphics.stroke();
    if (f > 0.002) { col(C.accent); mgraphics.arc(cx, cy, r, a0, av); mgraphics.stroke(); }
    col(hot ? C.accent : C.text); mgraphics.set_line_width(1.2);
    mgraphics.move_to(cx + r * 0.25 * Math.cos(av), cy + r * 0.25 * Math.sin(av));
    mgraphics.line_to(cx + r * 0.95 * Math.cos(av), cy + r * 0.95 * Math.sin(av)); mgraphics.stroke();
}
function folAt(x, y) {
    for (var j = 0; j < 2; j++) if (Math.abs(x - FOL_X) <= FOL_R + 4 && Math.abs(y - (FOL_Y0 + j * FOL_DY)) <= FOL_R + 4) return j ? "fnoise" : "finh";
    return null;
}
function inBox(x, y) { return x >= BOX_X - 2 && x < BOX_X + BOX_W + 2 && y >= BOX_Y - 3 && y < BOX_Y + BOX_H + 3; }

function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    var f = folAt(x, y);
    drag = f ? [y, P[f], f] : (inBox(x, y) ? [y, P.anchor, "anchor"] : null);
    mgraphics.redraw();
}
function ondrag(x, y, but, cmd, shift, capslock, option, ctrl) {
    if (!drag) return;
    var n;
    if (drag[2] === "anchor") n = Math.max(0, Math.min(127, Math.round(drag[1] + (drag[0] - y) / PX_PER_NOTE)));
    else n = Math.max(FOL_LO, Math.min(FOL_HI, Math.round(drag[1] + (drag[0] - y) * FOL_PX)));
    if (n !== Math.round(P[drag[2]])) { P[drag[2]] = n; outlet(0, "p", drag[2], n); mgraphics.redraw(); }
    if (!but) { drag = null; mgraphics.redraw(); }
}
function ondblclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    var f = folAt(x, y);
    if (f) { P[f] = FOL_HI; outlet(0, "p", f, FOL_HI); mgraphics.redraw(); }
    else if (inBox(x, y)) { P.anchor = ANCHOR_DEFAULT; outlet(0, "p", "anchor", ANCHOR_DEFAULT); mgraphics.redraw(); }
}
