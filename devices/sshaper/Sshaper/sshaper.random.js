// sshaper.random.js - the RANDOM page (build 12h, user 12-13 13:41 .. 14:12, mockup new_layout_v3; jsui in the
// background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 412 x 142
// at the device's (155, 27), under the header, left of the TONE column (which stays on this page). Two rows:
//   RANDOM COMMIT: Roll, then six lane toggles (BODY: TIMBRE, PITCH MOD, AMP | SHAPE: REVOICE, VOWEL, SIEVE); Roll gives
//     each lane that is on a fully random wheel commit ("rcommit <bits>" to sshaper~, bit l = lane l);
//   RANDOM ACTION: the same; Roll gives each lane that is on a random road leg and a random Seq step (a dot or a dragged
//     length), at a random place and length, whatever the lane's mode (13b, user 12-13 16:40): "raction <bits>", sshaper~
//     passes it to the lines.
// 13b (user 12-13 16:44, mockup random_modes_13b_v1; 16:46: "all six lanes"): under ACTION's Roll, Road and Seq set
// all six lanes' modes to Road or Seq ("p mode 1", "p mmode 1", ... to the Live parameters).
// User 12-13 14:12: the toggles start all on, are not saved with the set and are no Live parameters; the Rolls are not
// automated. So this view takes its own clicks: no Live control lies over it.
//
// in:  reset (13d, user 12-14 16:04: the header's Reset turns every toggle back on and redraws; the header's other
//      messages come too and are ignored)
// out: rcommit <bits>, raction <bits>, p <mode name> <1|2> (13b)

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium", BOLD = "Ableton Sans Bold";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), divider: hex("#2e2e30"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#5e5f60"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates; tools/build_device.py checks W and H)
var W = 412, H = 142, PANEL_H = 138;
var WELL_X = 5, WELL_W = 402, WELL_H = 65, ROW_Y = [0, 68];          // two wells, as the lanes' (0 .. 133)
var TITLE_X = 11, TITLE_Y = 11, DESC_X = 140;
var ROLL_X = 11, ROLL_Y = 23, ROLL_W = 52, ROLL_H = [32, 18];   // (13b: ACTION's shorter, Road / Seq under it)
var MB_Y = 3, MB_H = 11, MB_GAP = 4;                              // Road / Seq: 3 under ACTION's Roll, two halves of its width
var MODE_P = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode"], MB_T = ["Road", "Seq"];
var GROUP_X = [73, 241], GROUP_Y = 28, TOG_Y = 34, TOG_W = 50, TOG_H = 13.5, TOG_GAP = 4, SPLIT_X = 236;
var TITLES = ["RANDOM COMMIT", "RANDOM ACTION"], MSG = ["rcommit", "raction"];
var DESC = ["a random wheel commit on each lane that is on", "a random road and Seq step on each lane that is on; Road / Seq switch all six lanes"];
var LANE_T = ["TIMBRE", "PITCH MOD", "AMP", "REVOICE", "VOWEL", "SIEVE"], GROUP_T = ["BODY", "SHAPE"];

var on = [[1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 1, 1]];  // (all on at load; not saved)
var pressed = -1;                                   // the Roll lit for a moment after a click
var unlight = new Task(function () { pressed = -1; mgraphics.redraw(); }, this);

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function measure(s, size, face) { mgraphics.select_font_face(face); mgraphics.set_font_size(size); return mgraphics.text_measure("" + s)[0]; }
function text(s, x, y, size, c, face, align, sp) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = mgraphics.text_measure(s)[0] + sp * Math.max(0, s.length - 1), xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!(sp > 0)) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (var i = 0; i < s.length; i++) { var ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}

function mbRect(k) { var w = (ROLL_W - MB_GAP) / 2; return [ROLL_X + k * (w + MB_GAP), ROW_Y[1] + ROLL_Y + ROLL_H[1] + MB_Y, w, MB_H]; }
function togX(l) { return GROUP_X[l < 3 ? 0 : 1] + (l % 3) * (TOG_W + TOG_GAP); }
function bits(r) { var b = 0; for (var l = 0; l < 6; l++) if (on[r][l]) b |= 1 << l; return b; }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    for (var r = 0; r < 2; r++) {
        var y0 = ROW_Y[r];
        rect(WELL_X, y0, WELL_W, WELL_H, C.well);
        // the title, as the wheels' (a 2 x 10 bar, bold, spaced), a divider, then what it does
        rect(TITLE_X, y0 + TITLE_Y - 8, 2, 10, C.accent);
        text(TITLES[r], TITLE_X + 6, y0 + TITLE_Y, 7.5, C.text, BOLD, 0, 1.2);
        var tw = measure(TITLES[r], 7.5, BOLD) + 1.2 * (TITLES[r].length - 1);
        line(TITLE_X + 6 + tw + 4, y0 + TITLE_Y - 3, DESC_X - 6, y0 + TITLE_Y - 3, C.divider, 0.8);
        text(DESC[r], DESC_X, y0 + TITLE_Y - 1, 5.2, C.dim, SANS, 0);
        // Roll
        var rh = ROLL_H[r];
        rect(ROLL_X, y0 + ROLL_Y, ROLL_W, rh, pressed === r ? C.text : C.accent);
        text("Roll", ROLL_X + ROLL_W / 2, y0 + ROLL_Y + rh / 2 + 3, 8, C.bg, FONT, 1);
        if (r === 1) for (var k = 0; k < 2; k++) {
            var m = mbRect(k);
            if (pressed === 2 + k) rect(m[0], m[1], m[2], m[3], C.text);
            else frame(m[0], m[1], m[2], m[3], C.track, 1);
            text(MB_T[k], m[0] + m[2] / 2, m[1] + 7.8, 6, pressed === 2 + k ? C.bg : C.label, SANS, 1);
        }
        // the lanes' toggles, in two groups
        for (var g = 0; g < 2; g++) text(GROUP_T[g], GROUP_X[g], y0 + GROUP_Y, 5.4, C.label, SANS, 0, 0.6);
        line(SPLIT_X, y0 + GROUP_Y - 6, SPLIT_X, y0 + TOG_Y + TOG_H, C.divider, 0.8);
        for (var l = 0; l < 6; l++) {
            var x = togX(l), y = y0 + TOG_Y;
            if (on[r][l]) { rect(x, y, TOG_W, TOG_H, C.accent); text(LANE_T[l], x + TOG_W / 2, y + TOG_H / 2 + 2.4, 6.4, C.bg, FONT, 1); }
            else { frame(x, y, TOG_W, TOG_H, C.track, 1); text(LANE_T[l], x + TOG_W / 2, y + TOG_H / 2 + 2.4, 6.4, C.label, SANS, 1); }
        }
    }
}

function onclick(x, y) {
    for (var r = 0; r < 2; r++) {
        var y0 = ROW_Y[r];
        if (x >= ROLL_X && x < ROLL_X + ROLL_W && y >= y0 + ROLL_Y && y < y0 + ROLL_Y + ROLL_H[r]) {
            var b = bits(r);
            if (b) outlet(0, MSG[r], b);
            pressed = r; unlight.cancel(); unlight.schedule(150);
            mgraphics.redraw();
            return;
        }
        if (r === 1) for (var k = 0; k < 2; k++) {
            var mr = mbRect(k);
            if (x >= mr[0] && x < mr[0] + mr[2] && y >= mr[1] && y < mr[1] + mr[3]) {
                for (var g = 0; g < 6; g++) outlet(0, "p", MODE_P[g], k + 1);
                pressed = 2 + k; unlight.cancel(); unlight.schedule(150);
                mgraphics.redraw();
                return;
            }
        }
        for (var l = 0; l < 6; l++) {
            var tx = togX(l), ty = y0 + TOG_Y;
            if (x >= tx && x < tx + TOG_W && y >= ty && y < ty + TOG_H) { on[r][l] = on[r][l] ? 0 : 1; mgraphics.redraw(); return; }
        }
    }
}
onclick.local = 1;

function reset() { on = [[1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 1, 1]]; mgraphics.redraw(); }

function anything() { }
