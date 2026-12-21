// sshaper.anchor.js - the ANCHOR menu (build 08b, mockup v22; jsui, in front; Max 8 / ES5: no let, const, arrows,
// classes or template strings; plain ASCII). 94 x 55 at the device's (547, 68), over the TONE column, just above the
// ANCHOR box; hidden until the box is clicked (user 12-08: "click to open a menu and click again on the note I want").
//   OCTAVE  [1][2][3][4][5]       click: that octave (the menu stays open)
//   NOTE    [C][C#][D][D#][E][F]  click: that note in the chosen octave; it is set and the menu closes
//           [F#][G][G#][A][A#][B]
// A click on the ANCHOR box again, or a page change, closes it without a change.
// 15c (the redesign): it opens over the sound column's NOTE box (FOLLOW's third cell), centred on the column; the
// see-through dials it covers (COVER, tools/build_device.py checks the list) are hidden while it is open, so its clicks
// reach it. 21a (user 12-16): ANCHOR is on the FILTER page's KEY FOLLOW; the menu opens under its box, over the slope
// rows (no Live control there: COVER is empty).
//
// in:  bang (the ANCHOR box clicked: open, or close if open), anchor <midi> (its value), page <k> (close)
// out: p anchor <midi> (to the hidden parameter), script show / hide sh_amenu (to [thispatcher])
// Max calls a function named like an incoming message instead of anything(): bang is one on purpose.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5"), key: hex("#2a2a2c")
};

// layout (mockup v22: 15 x 10 note cells, six to a row, 2 px inside; tools/build_device.py places the box from these)
var W = 94, H = 55;
var CW = 15, CH = 10, OCT_Y = 10.5, NOTE_Y = 31;
var OCT_LO = 1, OCT_HI = 5;
var COVER = [];   // (the dials under the menu: build_device.py)
var NOTE_N = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];

var anchor = 45, open = false, oct = 2, hover = -1;   // hover: 0..4 an octave, 10..21 a note

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s;
    var w = mgraphics.text_measure(s)[0], xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c); mgraphics.move_to(xx, y); mgraphics.show_text(s);
}
function octOf(m) { return Math.floor(Math.round(m) / 12) - 1; }
function noteOf(m) { return ((Math.round(m) % 12) + 12) % 12; }
// where things are: an octave button, a note cell
function octRect(k) { var bw = (W - 4) / 5; return [2 + k * bw, OCT_Y, bw, 9]; }
function noteRect(n) { return [2 + (n % 6) * CW, NOTE_Y + Math.floor(n / 6) * CH, CW, CH]; }
function inRect(x, y, r) { return x >= r[0] && x < r[0] + r[2] && y >= r[1] && y < r[1] + r[3]; }
function hit(x, y) {
    var k;
    for (k = 0; k < 5; k++) if (inRect(x, y, octRect(k))) return k;
    for (k = 0; k < 12; k++) if (inRect(x, y, noteRect(k))) return 10 + k;
    return -1;
}

function paint() {
    rect(0, 0, W, H, C.panel);
    frame(0, 0, W, H, C.accent, 0.8);
    text("OCTAVE", 3, 8, 5, C.label, FONT, 0);
    for (var k = 0; k < 5; k++) {
        var r = octRect(k), on = OCT_LO + k === oct;
        if (on) rect(r[0] + 0.5, r[1] + 0.5, r[2] - 1, r[3] - 1, C.accent);
        else { if (hover === k) rect(r[0] + 0.5, r[1] + 0.5, r[2] - 1, r[3] - 1, C.text, 0.12); frame(r[0] + 0.5, r[1] + 0.5, r[2] - 1, r[3] - 1, C.track, 0.6); }
        text(OCT_LO + k, r[0] + r[2] / 2, r[1] + 6.5, 6, on ? C.bg : C.text, MONO, 1);
    }
    text("NOTE", 3, 28, 5, C.label, FONT, 0);
    var cur = octOf(anchor) === oct ? noteOf(anchor) : -1;
    for (var n = 0; n < 12; n++) {
        var q = noteRect(n), sharp = NOTE_N[n].length > 1, isOn = n === cur;
        rect(q[0] + 0.5, q[1] + 0.5, q[2] - 1, q[3] - 1, isOn ? C.accent : (sharp ? C.well : C.key));
        if (!isOn && hover === 10 + n) rect(q[0] + 0.5, q[1] + 0.5, q[2] - 1, q[3] - 1, C.text, 0.14);
        frame(q[0] + 0.5, q[1] + 0.5, q[2] - 1, q[3] - 1, C.track, 0.4);
        text(NOTE_N[n], q[0] + q[2] / 2, q[1] + 7, 5.8, isOn ? C.bg : C.text, MONO, 1);
    }
}

function show(yes) {
    open = yes; hover = -1;
    if (yes) oct = Math.max(OCT_LO, Math.min(OCT_HI, octOf(anchor)));
    outlet(0, "script", yes ? "show" : "hide", "sh_amenu");
    for (var i = 0; i < COVER.length; i++) outlet(0, "script", yes ? "hide" : "show", COVER[i]);
    mgraphics.redraw();
}
function bang() { show(!open); }
function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (name === "anchor" && a.length > 0) { anchor = a[0]; if (open) mgraphics.redraw(); }
    else if (name === "page" && open) show(false);
}
function onclick(x, y, but, cmd, shift, capslock, option, ctrl) {
    var h = hit(x, y);
    if (h < 0) return;
    if (h < 10) { oct = OCT_LO + h; mgraphics.redraw(); return; }
    var m = (oct + 1) * 12 + (h - 10);
    if (m !== Math.round(anchor)) outlet(0, "p", "anchor", m);
    show(false);
}
function onidle(x, y, but, cmd, shift, capslock, option, ctrl) {
    var h = hit(x, y);
    if (h !== hover) { hover = h; mgraphics.redraw(); }
}
function onidleout() { if (hover >= 0) { hover = -1; mgraphics.redraw(); } }
