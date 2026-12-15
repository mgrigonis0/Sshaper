// sshaper.random.js - the RANDOM page's switches (build 15c, the redesign, user 12-15, mockup redesign_v4; jsui in the
// background layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). The box is 438 x 142
// at the device's (210, 27), where the SOUND page has its spectrum and points. Level with each lane's row in the list
// (sshaper.list.js), two switches: "commit on / off" (RANDOM COMMIT's Roll gives the lane a random picker stroke) and
// "action on / off" (RANDOM ACTION's Roll gives it a random Road or Seq action), then what the Roll does to it.
// The Rolls sit in the tool column (sshaper.list.js): it sends "roll 0|1" here, and this sends the lanes that are on.
// User 12-13 14:12: the switches start all on, are not saved with the set and are no Live parameters, so this view
// takes its own clicks.
//
// in:  roll <0|1> <n> (the list's Rolls; 15d: n times), reset (13d, user 12-14 16:04: the header's Reset turns every switch back on; the
//      header's other messages come too and are ignored)
// out: rcommit <bits> <n>, raction <bits> <n> (bit l = lane l: 0 TIMBRE, 1 PITCH MOD, 2 AMP, 3 REVOICE, 4 VOWEL, 5 FM)

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", SANS = "Ableton Sans Medium";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), text: hex("#efeeef"), label: hex("#b7b7b8"),
    dim: hex("#6a6b6d"), track: hex("#4b4c4e"), accent: hex("#469bc5")
};

// layout (1x, this box's own coordinates = the device's minus (210, 27); tools/build_device.py checks W and H)
var W = 438, H = 142, PANEL_H = 138, BOT = 133;
var RH = 20.3, RG = 1.5, GG = 5;                       // the list's rows (sshaper.list.js)
var ROW_LANE = [0, 3, 4, 5, 1, 2];
var SW_X = [6, 98], SW_W = 86, SW_IN = 3, DESC_X = 196;
var MSG = ["rcommit", "raction"], SW_T = ["commit ", "action "];
var DESC = ["rolls timbre (add, blend or prune)", "rolls pitch mod (add or calm)", "rolls amp (add or calm)",
            "rolls revoice (add or take away)", "rolls vowel (add or take away)", "rolls fm (add or take away)"];

var on = [[1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 1, 1]];   // (all on at load; not saved)

function rowY(r) { return r * (RH + RG) + (r >= 4 ? GG - RG : 0); }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c) { col(c); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    var w = mgraphics.text_measure(s)[0];
    col(c); mgraphics.move_to(align === 1 ? x - w / 2 : x, y); mgraphics.show_text(s);
}
function swRect(k, r) { return [SW_X[k], rowY(r) + SW_IN, SW_W, RH - 2 * SW_IN]; }
function bits(k) { var b = 0; for (var l = 0; l < 6; l++) if (on[k][l]) b |= 1 << l; return b; }

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(0, 0, W, PANEL_H, C.panel);
    rect(0, 0, W, BOT, C.well);
    for (var r = 0; r < 6; r++) {
        var l = ROW_LANE[r];
        for (var k = 0; k < 2; k++) {
            var q = swRect(k, r), o = on[k][l];
            if (o) rect(q[0], q[1], q[2], q[3], C.accent); else frame(q[0], q[1], q[2], q[3], C.track, 0.8);
            text(SW_T[k] + (o ? "on" : "off"), q[0] + q[2] / 2, q[1] + q[3] / 2 + 2.3, 6.5, o ? C.text : C.label, FONT, 1);
        }
        text(DESC[l], DESC_X, rowY(r) + RH / 2 + 2, 5.4, C.dim, SANS, 0);
    }
}

function onclick(x, y) {
    for (var r = 0; r < 6; r++) for (var k = 0; k < 2; k++) {
        var q = swRect(k, r), l = ROW_LANE[r];
        if (x >= q[0] && x <= q[0] + q[2] && y >= q[1] && y <= q[1] + q[3]) { on[k][l] = on[k][l] ? 0 : 1; mgraphics.redraw(); return; }
    }
}
onclick.local = 1;

function roll(k, n) {   // (15d: n, how many, 1 .. 64: the list's "x16")
    k = Math.round(k); if (k !== 0 && k !== 1) return;
    n = Math.max(1, Math.min(64, Math.round(n > 0 ? n : 1)));
    var b = bits(k); if (b) outlet(0, MSG[k], b, n);
}
function reset() { on = [[1, 1, 1, 1, 1, 1], [1, 1, 1, 1, 1, 1]]; mgraphics.redraw(); }

function anything() { }
