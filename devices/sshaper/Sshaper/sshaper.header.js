// sshaper.header.js - the icon strip (jsui in the background layer; Max 8 / ES5: no let, const, arrows, classes or template
// strings; plain ASCII). 24a (user 12-24, mockup pages_v4) it replaces the header: the box is 26 x 169 at the device's
// (0, 0), the left panel's left end, the lanes' shelves right of it. Top to bottom: EDIT (three sliders), FILTER (a low
// cut-off), AMP (level bars), PAD (a dot in a square; 24b); at the foot Undo and Reset (clockwise, so the two differ). The open page's icon is blue; on
// a lane's page none is (the lane's shelf has the blue bar). The pages sit behind the hidden Page parameter (it echoes
// back); Undo and Reset go to sshaper~. Reset (05a) needs two clicks: the first arms it (blue) for RESET_MS; a second
// click inside that resets. The filter's reading is in the EQ's corner now (eq.h), ANCHOR's on KEY FOLLOW.
// It repaints only when one of its values changes.
//
// in:  page <0..4> (a lane, FILTER, AMP, EDIT, PAD), canundo <0|1>
// out: "p page <i>" (to the hidden parameter), "undo", "reset"
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = { bg: hex("#19181a"), panel: hex("#1f1f20"), label: hex("#b7b7b8"), mid: hex("#969698"), dim: hex("#5e5f60"), accent: hex("#469bc5") };

// layout (1x, this box's own coordinates = the device's). tools/build_device.py checks W and H.
var W = 26, H = 169;
var ICON_X = 15.3;                                 // every icon's centre
var FILTER = 1, AMP = 2, EDIT = 3, PAD = 4;
var PAGE_P = [EDIT, FILTER, AMP, PAD], PAGE_Y = [20.9, 51.4, 81.9, 112.4], PAGE_H = 30.5;   // the pages' icons, each its whole share of the strip to click
var UNDO_Y = 139, RESET_Y = 154.6, BTN_H = 15.4;
var RESET_MS = 400;                                // HAND-PICKED (user 12-05: "a short amount of time"): the double-click window

var P = { page: 0, canundo: 0 };
var armed = false;                                 // Reset clicked once: a second click inside RESET_MS resets
var disarm = new Task(function () { armed = false; mgraphics.redraw(); }, this);

function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c) { col(c); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function poly(pts, c, w) {
    col(c); mgraphics.set_line_width(w); mgraphics.new_path();
    for (var i = 0; i < pts.length; i++) { if (i) mgraphics.line_to(pts[i][0], pts[i][1]); else mgraphics.move_to(pts[i][0], pts[i][1]); }
    mgraphics.stroke();
}
function shape(pts, c, a) {
    col(c, a); mgraphics.new_path();
    for (var i = 0; i < pts.length; i++) { if (i) mgraphics.line_to(pts[i][0], pts[i][1]); else mgraphics.move_to(pts[i][0], pts[i][1]); }
    mgraphics.close_path(); mgraphics.fill();
}
function dot(x, y, r, c) { col(c); mgraphics.new_path(); mgraphics.arc(x, y, r, 0, Math.PI * 2); mgraphics.fill(); }

function editIcon(x, y, c) {
    var U = [0.7, 0.25, 0.55];
    for (var k = 0; k < 3; k++) { var yy = y - 3.4 + k * 3.4; poly([[x - 5, yy], [x + 5, yy]], c, 0.8); dot(x - 5 + 10 * U[k], yy, 1.5, c); }
}
function filterIcon(x, y, c) {
    var q = [[x - 5.2, y - 2], [x - 0.6, y - 2]];
    for (var k = 1; k <= 12; k++) q.push([x - 0.6 + 5.4 * k / 12, y - 2 + 6 * Math.pow(k / 12, 1.8)]);
    shape(q.concat([[x - 5.2, y + 4]]), c, 0.33);
    poly(q, c, 0.95);
}
function ampIcon(x, y, c) {
    var U = [3.2, 7.2, 9.4, 5.6, 2.4];
    for (var k = 0; k < 5; k++) rect(x - 5.35 + 2.4 * k, y - U[k] / 2, 1.1, U[k], c);
}
function padIcon(x, y, c) {
    poly([[x - 4.3, y - 4.3], [x + 4.3, y - 4.3], [x + 4.3, y + 4.3], [x - 4.3, y + 4.3], [x - 4.3, y - 4.3]], c, 0.8);
    dot(x + 1.3, y - 1.2, 1.6, c);
}
function undoIcon(x, y, c) {
    var q = [[x - 3.8, y - 1.4], [x + 1.2, y - 1.4]];
    for (var k = 1; k <= 16; k++) { var a = Math.PI / 2 - Math.PI * k / 16; q.push([x + 1.2 + 2.5 * Math.cos(a), y + 1.1 - 2.5 * Math.sin(a)]); }
    q.push([x - 1.6, y + 3.6]);
    poly(q, c, 0.95);
    poly([[x - 1.7, y - 3.6], [x - 3.9, y - 1.4], [x - 1.7, y + 0.8]], c, 0.95);
}
function resetIcon(x, y, c) {   // once round, clockwise, its head on the right
    var k = 0.43, q = [];
    for (var a = 200; a < 496; a += 5) { var r = a * Math.PI / 180; q.push([x - (1 + 9 * Math.cos(r)) * k, y - 9 * Math.sin(r) * k]); }
    q.push([x + 10 * k, y - 2 * k]);
    poly(q, c, 0.95);
    poly([[x + 10 * k, y - 8.4 * k], [x + 10 * k, y - 2 * k], [x + 3.6 * k, y - 2 * k]], c, 0.95);
}
var ICONS = [editIcon, filterIcon, ampIcon, padIcon];

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(4, 4, W - 4, 161, C.panel);
    var page = Math.round(P.page);
    for (var k = 0; k < PAGE_P.length; k++) ICONS[k](ICON_X, PAGE_Y[k], PAGE_P[k] === page ? C.accent : C.label);
    undoIcon(ICON_X, UNDO_Y, P.canundo > 0 ? C.mid : C.dim);
    resetIcon(ICON_X, RESET_Y, armed ? C.accent : C.mid);
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}

function onclick(x, y) {
    if (x < 4) return;
    for (var k = 0; k < PAGE_P.length; k++) if (Math.abs(y - PAGE_Y[k]) <= PAGE_H / 2) { outlet(0, "p", "page", PAGE_P[k]); return; }
    if (Math.abs(y - RESET_Y) <= BTN_H / 2) {
        disarm.cancel();
        if (armed) { armed = false; outlet(0, "reset"); }
        else { armed = true; disarm.schedule(RESET_MS); }
        mgraphics.redraw();
        return;
    }
    if (Math.abs(y - UNDO_Y) <= BTN_H / 2) outlet(0, "undo");
}
