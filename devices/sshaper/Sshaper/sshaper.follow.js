// sshaper.follow.js - the left column of the SHAPE page (jsui in the background layer; Max 8 / ES5: no let, const,
// arrows, classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v10. The box is
// 88 x 142 at the device's (155, 27), under the header; the section's panel ends at its y 138:
//   | FOLLOW
//   | (dial) EQ          Live's own dial sits on the dial cell (EQ FOLLOW, 05a: how far the EQ curve and the filter
//   |        100 %       slide with the note, 0 .. 100 %); this view draws the panel, the titles, the value, the SLOPE
//   | SLOPE [12][24]     buttons (the filter's 12 / 24 dB per octave, behind a hidden Live parameter) and the hints.
// (Until 05a this column held the layers' FOLLOW dials and the anchor; they moved to the TONE column on the LINES page.)
// It repaints only when a value changes.
//
// in:  eqfol <0..100>, fslope <0|1>
// out: "p fslope <0|1>" (to the hidden Slope parameter, which echoes back)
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

// layout (1x, this box's own coordinates). tools/build_device.py places the Live dial to match (it checks these).
var W = 88, H = 142, PANEL_H = 138;
var DIAL_X = 24, DIAL_Y0 = 29, DIAL_DY = 32;   // the dial's centre: (DIAL_X, DIAL_Y0)
var LABEL_X = 39;
var SLOPE_X = [12, 35], SLOPE_Y = 86, SLOPE_W = 22, SLOPE_H = 12;   // the 12 and 24 buttons

var P = { eqfol: 100, fslope: 0 };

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

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    rect(W - 0.8, 0, 0.8, PANEL_H - 5, C.divider);   // the divider from the EQ curve
    text("FOLLOW", 12, 8, 6.8, C.text, 0, 0.25);
    text("EQ", LABEL_X, DIAL_Y0 - 3, 6.8, C.label, 0, 0.25);
    text(Math.round(P.eqfol) + " %", LABEL_X, DIAL_Y0 + 8, 7, C.text, 2);
    text("how far the curve", 12, 53, 6, C.dim, 0);
    text("slides with the note", 12, 61, 6, C.dim, 0);
    col(C.divider); mgraphics.set_line_width(0.6); mgraphics.move_to(12, 70); mgraphics.line_to(80, 70); mgraphics.stroke();   // (06b: between the groups)
    text("SLOPE", 12, 81, 6.8, C.text, 0, 0.25);
    var on = P.fslope > 0.5 ? 1 : 0, names = ["12", "24"];
    for (var k = 0; k < 2; k++) {
        var x = SLOPE_X[k];
        if (k === on) { col(C.accent); mgraphics.rectangle_rounded(x, SLOPE_Y, SLOPE_W, SLOPE_H, 2, 2); mgraphics.fill(); }
        else { col(C.track); mgraphics.set_line_width(1); mgraphics.rectangle_rounded(x + 0.5, SLOPE_Y + 0.5, SLOPE_W - 1, SLOPE_H - 1, 2, 2); mgraphics.stroke(); }
        text(names[k], x + SLOPE_W / 2, SLOPE_Y + 8.6, 7.5, k === on ? C.bg : C.label, k === on ? 1 : 0, 0, 1);
    }
    text("dB/oct", 60, 94.6, 6, C.dim, 0);
    text("the filter F's", 12, 113, 6, C.dim, 0);
    text("steepness", 12, 121, 6, C.dim, 0);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    for (var k = 0; k < 2; k++) {
        if (x >= SLOPE_X[k] - 1 && x < SLOPE_X[k] + SLOPE_W + 1 && y >= SLOPE_Y - 3 && y < SLOPE_Y + SLOPE_H + 3) {
            if (k !== (P.fslope > 0.5 ? 1 : 0)) { P.fslope = k; outlet(0, "p", "fslope", k); mgraphics.redraw(); }
            return;
        }
    }
}
