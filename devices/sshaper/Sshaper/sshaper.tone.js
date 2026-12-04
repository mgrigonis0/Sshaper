// sshaper.tone.js - the TONE column on the right of the LINES page (jsui in the background layer; Max 8 / ES5: no let,
// const, arrows, classes or template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v08. The
// box is 76 x 142 at the device's (589, 27), under the header; the section's panel ends at its y 138:
//   | TONE
//   | (dial) INH        Live's own dials sit on the four dial cells; this view draws the panel, the divider, the title,
//   |        0.0 dB     the short names and the values beside each dial (THEME layout rule 3). It repaints only when a
//   | (dial) NOISE      value changes.
//   | (dial) TILT
//   | (dial) MOVE       (MOVE AMOUNT: how far the sound wobbles, 0 .. 200 %; build 04f, user 12-04)
//
// in:  inh <dB>, noise <dB>, tilt <dB/oct>, mamt <%>
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 0;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = { bg: hex("#19181a"), panel: hex("#1f1f20"), divider: hex("#2e2e30"), text: hex("#efeeef"), label: hex("#b7b7b8") };

// layout (1x, this box's own coordinates). tools/build_device.py places the Live dials to match (it checks these).
var W = 76, H = 142, PANEL_H = 138;
var DIAL_X = 16, DIAL_Y0 = 29, DIAL_DY = 30;   // the dials' centres: (DIAL_X, DIAL_Y0 + k * DIAL_DY)
var LABEL_X = 31;

var P = { inh: 0, noise: 0, tilt: 0, mamt: 100 };
var ROWS = [["INH", "inh", " dB", 1], ["NOISE", "noise", " dB", 1], ["TILT", "tilt", "dB/oct", 1], ["MOVE", "mamt", " %", 0]];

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
function fmt(v, d, sign) {
    var m = Math.pow(10, d), r = Math.round(v * m) / m;
    return (r < 0 ? "-" : (sign && r > 0 ? "+" : "")) + Math.abs(r).toFixed(d);
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    rect(0, 0, 0.8, PANEL_H - 5, C.divider);   // the divider from the lines (mockup v08: x 585 .. 586)
    text("TONE", 8, 8, 6.8, C.text, 0, 0.25);
    for (var k = 0; k < 4; k++) {
        var cy = DIAL_Y0 + k * DIAL_DY, r = ROWS[k];
        text(r[0], LABEL_X, cy - 3, 6.8, C.label, 0, 0.25);
        text(fmt(P[r[1]], r[3], false) + r[2], LABEL_X, cy + 8, 6.5, C.text, 2);   // (6.5: "-12.0dB/oct" fits the 76 px column)
    }
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
