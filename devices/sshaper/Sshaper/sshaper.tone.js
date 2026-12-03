// sshaper.tone.js - the TONE panel (jsui in the background layer; Max 8 / ES5: no let, const, arrows, classes or
// template strings; plain ASCII). Carbon v2, Sshaper's accent; drawn after mockup v05. The box is 96 x 169 at the
// device's (662, 0); the panel is (0, 4, 92, 161) in it, 4 px from the MOVEMENT panel like the others:
//   | TONE
//   (dial) HARMONICS     Live's own dials sit on top of the three dial cells; this view draws the panel, the title,
//          0.0 dB        the names and the values beside each dial (THEME layout rule 3). It repaints only when a
//   (dial) NOISE         value changes.
//   (dial) TILT
//
// in:  harm <dB>, noise <dB>, tilt <dB/oct>
// Max calls a function named like an incoming message instead of anything(): none here is named harm, noise or tilt.

inlets = 1;
outlets = 0;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), text: hex("#efeeef"), label: hex("#b7b7b8"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates). tools/build_device.py places the Live dials to match (it checks these).
var W = 96, H = 169;
var DIAL_X = 20, DIAL_Y0 = 50, DIAL_DY = 42;   // the dials' centres: (DIAL_X, DIAL_Y0 + k * DIAL_DY)

var P = { harm: 0, noise: 0, tilt: 0 };
var ROWS = [["HARMONICS", "harm", " dB"], ["NOISE", "noise", " dB"], ["TILT", "tilt", " dB/oct"]];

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
function fmt(v) { var r = Math.round(v * 10) / 10; return (r < 0 ? "-" : "") + Math.abs(r).toFixed(1); }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 4, 92, 161, C.panel);
    rect(8, 11, 2, 10, C.accent);
    text("TONE", 14, 19, 7.5, C.text, 1, 1.2);
    for (var k = 0; k < 3; k++) {
        var cy = DIAL_Y0 + k * DIAL_DY;
        text(ROWS[k][0], DIAL_X + 16, cy - 3, 6.8, C.label, 0, 0.25);
        text(fmt(P[ROWS[k][1]]) + ROWS[k][2], DIAL_X + 16, cy + 8, 7.5, C.text, 2);
    }
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
