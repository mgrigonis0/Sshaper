// sshaper.keymenu.js - EDIT's KEY and SCALE menus (24b; user 12-23: Live's own menus opened as empty black lists, their
// words see-through; jsui, in front; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). As
// the ANCHOR menu (sshaper.anchor.js): hidden until KEY or SCALE is clicked, it opens under the two boxes, as wide as they are:
//   KEY    [C][C#][D][D#][E][F]          SCALE  [off][maj][min][dor]
//          [F#][G][G#][A][A#][B]                [mixo][pent+][pent-][chrom]
// A click on a cell sets it and closes the menu; a click on the same box again, or a page change, closes it.
// It covers VOWEL's STRENGTH: that see-through Live slider (COVER, checked by tools/build_device.py) is hidden while it is
// open, so the clicks reach this box.
//
// in:  menuat <0|1> (KEY | SCALE clicked; 25a: not "open", one of Max's own words, which never came through: open it, or close it if it is the open one), skey <0..11>, sscale <0..7>, page <k> (close)
// out: p skey <0..11> | p sscale <0..7> (to the hidden parameters), script show / hide <varname> (to [thispatcher])
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = { panel: hex("#1f1f20"), well: hex("#100f11"), text: hex("#efeeef"), track: hex("#4b4c4e"), accent: hex("#469bc5"), bg: hex("#19181a"), key: hex("#2a2a2c") };

// layout (tools/build_device.py places the box from W and H)
var W = 85, H = 25, IN = 2, ROW_H = 10.5;
var COLS = [6, 4];
var COVER = ["sh_vowamt"];
var KEYS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
var SCALES = ["off", "maj", "min", "dor", "mixo", "pent+", "pent-", "chrom"];   // (build_device.py SCALES)
var WORDS = [KEYS, SCALES], NAME = ["skey", "sscale"];

var val = [0, 0], which = -1, hover = -1;   // which: the menu open (0 KEY, 1 SCALE, -1 none)

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function cell(m, i) { var n = COLS[m], w = (W - 2 * IN) / n; return [IN + (i % n) * w, IN + Math.floor(i / n) * ROW_H, w, ROW_H]; }
function hit(x, y) {
    if (which < 0) return -1;
    for (var i = 0; i < WORDS[which].length; i++) { var q = cell(which, i); if (x >= q[0] && x < q[0] + q[2] && y >= q[1] && y < q[1] + q[3]) return i; }
    return -1;
}
function paint() {
    rect(0, 0, W, H, C.panel);
    frame(0, 0, W, H, C.accent, 0.8);
    if (which < 0) return;
    for (var i = 0; i < WORDS[which].length; i++) {
        var q = cell(which, i), on = i === val[which], s = WORDS[which][i];
        rect(q[0] + 0.5, q[1] + 0.5, q[2] - 1, q[3] - 1, on ? C.accent : (which === 0 && s.length > 1 ? C.well : C.key));
        if (!on && hover === i) rect(q[0] + 0.5, q[1] + 0.5, q[2] - 1, q[3] - 1, C.text, 0.14);
        frame(q[0] + 0.5, q[1] + 0.5, q[2] - 1, q[3] - 1, C.track, 0.4);
        mgraphics.select_font_face(MONO); mgraphics.set_font_size(5.4);
        col(on ? C.bg : C.text); mgraphics.move_to(q[0] + q[2] / 2 - mgraphics.text_measure(s)[0] / 2, q[1] + 7.2); mgraphics.show_text(s);
    }
}
function show(m, covers) {   // covers: put the control under it back (not on a page change: the page shows its own)
    which = m; hover = -1;
    if (covers) for (var i = 0; i < COVER.length; i++) outlet(0, "script", m >= 0 ? "hide" : "show", COVER[i]);
    outlet(0, "script", m >= 0 ? "show" : "hide", "sh_kmenu");
    mgraphics.redraw();
}
function anything() {
    var a = arrayfromargs(arguments), name = messagename, i;
    if (a.length < 1) return;
    if (name === "menuat") { i = Math.round(a[0]) ? 1 : 0; show(i === which ? -1 : i, true); }
    else if ((i = NAME.indexOf(name)) >= 0) { val[i] = Math.round(a[0]); if (which === i) mgraphics.redraw(); }
    else if (name === "page" && which >= 0) show(-1, false);
}
function onclick(x, y) {
    var i = hit(x, y), m = which;
    if (i < 0) return;
    if (i !== val[m]) outlet(0, "p", NAME[m], i);
    show(-1, true);
}
onclick.local = 1;
function onidle(x, y) { var i = hit(x, y); if (i !== hover) { hover = i; mgraphics.redraw(); } }
onidle.local = 1;
function onidleout() { if (hover >= 0) { hover = -1; mgraphics.redraw(); } }
onidleout.local = 1;
