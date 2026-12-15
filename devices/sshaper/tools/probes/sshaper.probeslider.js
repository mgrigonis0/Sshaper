// sshaper.probeslider.js - slider probe (13d, user 12-14): a home-made sideways slider (jsui) at GAIN's place; it drives a
// hidden live.slider (the parameter) and follows it. Max 8 / ES5.
// round 5: args mode 0 = sideways drag only, 1 = sideways and up/down
// round 6 (user 12-14 13:18: no fight, but no typing, no double-click default): mode 2 = round 5's 0, plus
//   a double-click sets the default (0 dB); a click without a drag opens a number field (a textedit) in its place,
//   ready to type: Enter sets the value, Escape or clicking away closes it
// in 0: <float> the parameter's value (-70 .. 18)   in 1: what the textedit sends on Enter
// out 0: <float> a new value   out 1: to thispatcher (show / hide the field)   out 2: to the textedit
inlets = 2;
outlets = 3;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;
var MODE = jsarguments.length > 1 ? jsarguments[1] : 0;
var FIELD = jsarguments.length > 2 ? jsarguments[2] : "";
var LO = -70, HI = 18, DEF = 0, val = 0, x0 = 0, y0 = 0, v0 = 0, moved = false;
var opener = new Task(openField, this);
function frac(v) { return (v - LO) / (HI - LO); }
function paint() {
    var w = mgraphics.size[0], h = mgraphics.size[1];
    mgraphics.set_source_rgba(0.12, 0.12, 0.13, 1); mgraphics.rectangle(0, 0, w, h); mgraphics.fill();
    mgraphics.set_source_rgba(0.27, 0.61, 0.77, 1); mgraphics.rectangle(0, 0, w * frac(val), h); mgraphics.fill();
    mgraphics.set_source_rgba(0.94, 0.93, 0.94, 1); mgraphics.select_font_face("Arial Bold"); mgraphics.set_font_size(8);
    mgraphics.move_to(3, h - 4); mgraphics.show_text(val.toFixed(1) + " dB");
}
function put(v) { v = Math.max(LO, Math.min(HI, v)); if (v !== val) { val = v; mgraphics.redraw(); } outlet(0, val); }
function msg_float(v) {
    if (inlet === 1) { closeField(); put(v); return; }
    val = Math.max(LO, Math.min(HI, v)); mgraphics.redraw();
}
function msg_int(v) { msg_float(v); }
function list() { var a = arrayfromargs(arguments); if (inlet === 1 && a.length) msg_float(parseFloat(a[0])); }
function text() {   // (the textedit's "text <what was typed>")
    var a = arrayfromargs(arguments);
    if (inlet !== 1) return;
    var v = parseFloat(a.join(" "));
    closeField();
    if (!isNaN(v)) put(v);
}
function anything() { var v = parseFloat(messagename); if (inlet === 1) { closeField(); if (!isNaN(v)) put(v); } }
function openField() {
    if (!FIELD) return;
    outlet(1, "script", "show", FIELD);
    outlet(2, "set", val.toFixed(1));
    outlet(2, "select");
    outlet(2, "activate", 1);
}
function closeField() { if (FIELD) { outlet(1, "script", "hide", FIELD); } }
function onclick(x, y) { x0 = x; y0 = y; v0 = val; moved = false; opener.cancel(); }
function ondrag(x, y, but) {
    if (!but) {   // released: a click that did not move opens the field (after a double-click's time)
        if (MODE === 2 && !moved) opener.schedule(280);
        return;
    }
    var d = (x - x0) + (MODE === 1 ? (y0 - y) : 0);
    if (Math.abs(d) > 1) moved = true;
    var v = Math.max(LO, Math.min(HI, v0 + d * (HI - LO) / mgraphics.size[0]));
    if (v !== val) { val = v; mgraphics.redraw(); outlet(0, val); }
}
function ondblclick(x, y) { opener.cancel(); if (MODE === 2) put(DEF); }
onclick.local = 1; ondrag.local = 1; ondblclick.local = 1; openField.local = 1; closeField.local = 1; frac.local = 1;
