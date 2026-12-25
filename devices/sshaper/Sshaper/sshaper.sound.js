// sshaper.sound.js - the sound column (build 15c, the redesign, user 12-15, mockup redesign_v4; jsui in the background
// layer; Max 8 / ES5: no let, const, arrows, classes or template strings; plain ASCII). 24a (mockup pages_v4): the box is
// 294 x 169 at the device's (656, 0), on every page: the gap, then the right panel (x 4 .. 290), one dark field a group:
//   | TONE                 | LANES      | MOTION | VELOCITY   | VOICE   | OUT       |  L|R
//   HARMONIC     FUND [M]    RATE         DEPTH    LEVEL        DRIFT     TRANSPOSE
//              [HI][12]
//              [LO][12]
//   INHARMONIC [HI][12]      CURVE AMT    SPEED    FILTER ENV   WIDTH     MEMORY
//   NOISE      [HI][12]      OFFSET       SYNC     FM           SHIMMER   GAIN
// 25a (user 12-25): VELOCITY (how much a key's velocity sets the level, the FILTER envelope, FM), MEMORY (how long what the
// lanes take away rings on), FUND's M, the layers' levels down to silence.
// 21a (user 12-16 .. 12-21, mockups edit_v4 .. v8): TONE is wider, each layer's HI (top) and LO cut beside its
// level dial, with its 12 | 24 dB slope (click); FOLLOW went to the FILTER page, LANES has RATE (from OUT), CURVE AMT
// (every lane's curve scaled, -100 .. 100 %) and OFFSET (every Seq lane's start, a share of its steps, %).
// Six fields (COL_X, COL_W) 1.8 apart, three rows of 47.4 (SY0 + SCH * r), each knob centred in its cell (TONE's left of
// its cuts); the titles in the lanes' name style, centred on their field. The output meter (L | R) in a field of its own;
// its clip mark level with the titles' foot.
// Every knob is the RULEBOOK knob standard: Live's Vertical dial (ring r 12.2, 0.75 under its 30 x 36 box's top, the
// number 17.3 under the centre), a see-through live.dial over each (tools/build_device.py places them from KN, KX, KY);
// this view draws the knob, its word and its value from what Live echoes. The two meters are live.meter~s over the
// wells drawn here (their box from MET_X, MET_Y0, MET_Y1).
// The cut boxes: a see-through Live numbox over each (its value drawn here, "20k"); the slope boxes are this view's.
//
// in:  harm, inh, noise <dB>, mamt <%>, rate <x>, sync <%>, drift <ct>, width <%>, shim <ct>, pitch <st>, gain <dB>,
//      lrate <x> (15d), gcurve, goff <%> (21a), (25a) mem <s>, vlev, vfenv, vfm <%>, fmute <0|1>, the cuts hlc hhc jlc jhc nlc nhc <Hz> and their slopes *lcs *hcs <0|1|2> (22a: 12 / 24 / 48)
// out: "p <slope> <0|1|2>", "p fmute <0|1>" (a slope box or FUND's M clicked: to the hidden parameter, which echoes back)
// Max calls a function named like an incoming message instead of anything(): none here is named like one.

inlets = 1;
outlets = 1;
mgraphics.init();
mgraphics.relative_coords = 0;
mgraphics.autofill = 0;

var FONT = "Ableton Sans Semibold", BOLD = "Ableton Sans Bold", MONO = "Menlo";
function hex(h) { return [parseInt(h.substr(1, 2), 16) / 255, parseInt(h.substr(3, 2), 16) / 255, parseInt(h.substr(5, 2), 16) / 255]; }
var C = {
    bg: hex("#19181a"), panel: hex("#1f1f20"), well: hex("#100f11"), mid: hex("#969698"), text: hex("#efeeef"),
    label: hex("#b7b7b8"), dim: hex("#6a6b6d"), track: hex("#4b4c4e"), accent: hex("#469bc5"), mute: hex("#e2a83a")
};

// layout (1x, this box's own coordinates = the device's minus 656; tools/build_device.py checks W, H and places the Live
// controls from these)
var W = 294, H = 169;
var BOX_X = 656, BOX_Y = 0;
var P2_X = 4, P2_W = 286, P_Y = 4, P_H = 161;                     // the right panel (device 660 .. 946, y 4 .. 165)
var Y0 = 6.4, Y1 = 162.6;                                          // the fields' top and foot (as the shelves')
var COL_X = [6.4, 84.8, 123.2, 161.6, 200, 238.4], COL_W = [76.6, 36.6, 36.6, 36.6, 36.6, 36.6];
var KNOB_X = [23.9, 103.1, 141.5, 179.9, 218.3, 256.7];                  // the knobs' centres
var SY0 = 20.4, SCH = 47.4;                                        // the rows
var TITLES = ["TONE", "LANES", "MOTION", "VELOCITY", "VOICE", "OUT"];
var TITLE_Y = 16;
// the knobs: parameter, column, row (15d, mockup v5: OUT TRANSPOSE, RATE, GAIN; 21a: LANES RATE, CURVE AMT, OFFSET)
var KN = ["harm", "inh", "noise", "lrate", "gcurve", "goff", "mamt", "rate", "sync", "drift", "width", "shim", "pitch", "gain", "mem", "vlev", "vfenv", "vfm"];
var KT = ["HARMONIC", "INHARMONIC", "NOISE", "RATE", "CURVE AMT", "OFFSET", "DEPTH", "SPEED", "SYNC", "DRIFT", "WIDTH", "SHIMMER", "TRANSPOSE", "GAIN", "MEMORY", "LEVEL", "FILTER ENV", "FM"];
var KC = [0, 0, 0, 1, 1, 1, 2, 2, 2, 4, 4, 4, 5, 5, 5, 3, 3, 3];
var KR = [0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 2, 1, 0, 1, 2];
// Live's Vertical dial (RULEBOOK): the ring's centre 24.3 under the cell's top, r 12.2, 0.75 under the box's top
var RING_R = 12.2, RING_DY = 24.3, LABEL_DY = 7.5, VALUE_DY = 43.7;
var DIAL_W = 30, DIAL_H = 36, DIAL_TOP = 0.75;
var KX = [], KY = [];                                              // each dial's box (build_device.py reads them)
for (var i = 0; i < KN.length; i++) { KX.push(cx(KC[i]) - DIAL_W / 2); KY.push(cy(KR[i]) + RING_DY - RING_R - DIAL_TOP); }
// (21a) each layer's cut boxes, right of its level dial: HI on top, LO under it (CUT_X, cutY(r, k)); the Live numbox
// over each CUT_W x CUT_H box (build_device.py), the slope box beside it (SLOPE_W) this view's
var CUT_X = 40.7, CUT_W = 28, CUT_H = 11, CUT_DY = 12.4, SLOPE_GAP = 1.5, SLOPE_W = 10.4;   // (22a, user 12-21: 4 px wider, "15.6k" clear of its word; from the dial's box end, 47)
var CUT_P = [["hhc", "hlc"], ["jhc", "jlc"], ["nhc", "nlc"]], CUT_T = ["HI", "LO"];
function cutY(r, k) { return cy(r) + RING_DY - 11.6 + k * CUT_DY; }
// the meter: two bars 1 apart in its own field (MET_FX, MET_FW); 0 dB (the clip mark) at the rows' top
var MET_FX = 276.8, MET_FW = 10.8;
var MET_X = 277.8, MET_W = 3.9, MET_GAP = 1, MET_Y0 = 20.4, MET_Y1 = 161.6;
// each one's range, its normal value (the arc runs from there) and its taper (Live's: value = lo + (hi - lo) * place ^ EXP)
var RANGE = { gcurve: [-100, 100, 100], goff: [0, 100, 0], harm: [-70, 12, 0], inh: [-70, 12, 0], noise: [-70, 12, 0],
              mamt: [0, 200, 0], rate: [0.35, 2.8, 0.35], sync: [0, 100, 0], drift: [0, 50, 0], width: [0, 100, 0],
              shim: [0, 50, 0], pitch: [-48, 48, 0], gain: [-70, 18, 0], lrate: [0.0625, 16, 1], mem: [0, 21, 0], vlev: [0, 100, 0], vfenv: [-100, 100, 0], vfm: [-100, 100, 0] };
var GAIN_LO = -70, GAIN_EXP = 0.5656, RATE_EXP = 1.914, DRIFT_EXP = 1.7565, SHIM_EXP = 2.3219;
var LEVEL_LO = -70, LEVEL_EXP = 0.3902, MEM_EXP = 2.5;              // (25a) the layers' levels down to silence, 0 dB at 2/3 of the way as GAIN's; MEMORY, s
var MEM_MIN = 0.05, MEM_HOLD = 20;                                 // (synth.h) under: off; over: hold until the key is let go
var LRATE_EXP = 4.0875;   // (15d) RATE 1/16 .. 16 x (user 12-15 20:29), 1.00x at the middle: (1 - 1/16) / (16 - 1/16) = 0.5 ^ LRATE_EXP   // (tools/build_device.py)
var TAPER = { rate: RATE_EXP, gain: GAIN_EXP, drift: DRIFT_EXP, shim: SHIM_EXP, lrate: LRATE_EXP, harm: LEVEL_EXP, inh: LEVEL_EXP, noise: LEVEL_EXP, mem: MEM_EXP };

var P = { gcurve: 100, goff: 0, hlc: 20, hhc: 20000, jlc: 20, jhc: 20000, nlc: 20, nhc: 20000, hlcs: 0, hhcs: 0, jlcs: 0, jhcs: 0,
          nlcs: 0, nhcs: 0, harm: 0, inh: 0, noise: 0, mamt: 100, rate: 1, sync: 0, drift: 0, width: 0, shim: 0, pitch: 0, gain: 0, lrate: 1, mem: 0, vlev: 100, vfenv: 0, vfm: 0, fmute: 0 };

function cx(c) { return KNOB_X[c]; }
function cy(r) { return SY0 + SCH * r; }
function col(c, a) { mgraphics.set_source_rgba(c[0], c[1], c[2], a === undefined ? 1 : a); }
function rect(x, y, w, h, c, a) { col(c, a); mgraphics.rectangle(x, y, w, h); mgraphics.fill(); }
function frame(x, y, w, h, c, lw) { col(c); mgraphics.set_line_width(lw); mgraphics.rectangle(x + lw / 2, y + lw / 2, w - lw, h - lw); mgraphics.stroke(); }
function line(x0, y0, x1, y1, c, lw, a) { col(c, a); mgraphics.set_line_width(lw); mgraphics.move_to(x0, y0); mgraphics.line_to(x1, y1); mgraphics.stroke(); }
function text(s, x, y, size, c, face, align, sp) {
    mgraphics.select_font_face(face); mgraphics.set_font_size(size);
    s = "" + s; sp = sp || 0;
    var w = sp ? sp * Math.max(0, s.length - 1) : mgraphics.text_measure(s)[0], i, ch;
    if (sp) for (i = 0; i < s.length; i++) w += mgraphics.text_measure(s.charAt(i))[0];
    var xx = align === 1 ? x - w / 2 : (align === 2 ? x - w : x);
    col(c);
    if (!sp) { mgraphics.move_to(xx, y); mgraphics.show_text(s); return; }
    for (i = 0; i < s.length; i++) { ch = s.charAt(i); mgraphics.move_to(xx, y); mgraphics.show_text(ch); xx += mgraphics.text_measure(ch)[0] + sp; }
}
function clamp(v, a, b) { return Math.max(a, Math.min(b, v)); }
function place(k, v) {
    var r = RANGE[k], f = (clamp(v, r[0], r[1]) - r[0]) / (r[1] - r[0]);
    return TAPER.hasOwnProperty(k) ? Math.pow(f, 1 / TAPER[k]) : f;
}
// a value as the mockup reads it
function fmt(k, v) {
    if (k === "mem") return v < MEM_MIN ? "off" : (v > MEM_HOLD ? "hold" : v.toFixed(v < 1 ? 2 : 1) + " s");
    if (k === "harm" || k === "inh" || k === "noise") return v <= LEVEL_LO ? "-inf dB" : v.toFixed(1) + " dB";
    if (k === "gain") return v <= GAIN_LO ? "-inf dB" : v.toFixed(1) + " dB";
    if (k === "rate" || k === "lrate") return v.toFixed(2) + " x";
    if (k === "drift" || k === "shim") return v.toFixed(1) + " ct";
    if (k === "pitch") return v.toFixed(1) + " st";
    return Math.round(v) + " %";
}
function ring(x, y, r, v, z) {
    var a0 = Math.PI * 0.75, a1 = Math.PI * 2.25, av = a0 + (a1 - a0) * v, az = a0 + (a1 - a0) * z;
    col(C.track); mgraphics.set_line_width(2.1); mgraphics.new_path(); mgraphics.arc(x, y, r, a0, a1); mgraphics.stroke();
    if (Math.abs(av - az) > 0.01) { col(C.accent); mgraphics.new_path(); mgraphics.arc(x, y, r, Math.min(av, az), Math.max(av, az)); mgraphics.stroke(); }
    line(x + Math.cos(av) * r * 0.3, y + Math.sin(av) * r * 0.3, x + Math.cos(av) * r * 0.86, y + Math.sin(av) * r * 0.86, C.text, 1.3);
}
function knob(i) {
    var k = KN[i], x = cx(KC[i]), t = cy(KR[i]), r = RANGE[k];
    text(KT[i], x, t + LABEL_DY, 4.8, C.mid, FONT, 1);
    ring(x, t + RING_DY, RING_R, place(k, P[k]), place(k, r[2]));
    text(fmt(k, P[k]), x, t + VALUE_DY, 5.8, C.text, MONO, 1);
}

function paint() {
    rect(0, 0, W, H, C.bg);
    rect(P2_X, P_Y, P2_W, P_H, C.panel);
    for (var c = 0; c < TITLES.length; c++) {
        rect(COL_X[c], Y0, COL_W[c], Y1 - Y0, C.well);
        text(TITLES[c], COL_X[c] + COL_W[c] / 2, TITLE_Y, 6.2, C.label, BOLD, 1, 0.25);   // (as the lanes' names)
    }
    for (var i = 0; i < KN.length; i++) knob(i);
    // (21a) each layer's HI / LO cut: the frequency (the Live numbox over it) and its 12 | 24 | 48 dB slope (a click; 22a)
    for (var r = 0; r < 3; r++) for (var k = 0; k < 2; k++) cut(r, k);
    fundMute();
    // the meter's field (the live.meter~s cover it from MET_Y0 down) and the clip mark
    rect(MET_FX, Y0, MET_FW, Y1 - Y0, C.well);
    rect(MET_X - 0.5, MET_Y0 - 1, 2 * MET_W + MET_GAP + 1, 0.8, C.mid);
}

// 25a (user 12-25): FUND's M, over HARMONIC's cuts: the fundamental alone out of the sound (the overtones stay)
function fundY() { return cutY(0, 0) - CUT_DY; }
function fundMute() {
    var x = CUT_X + CUT_W + SLOPE_GAP, y = fundY(), on = P.fmute;
    text("FUND", CUT_X + CUT_W - 2.5, cy(0) + LABEL_DY, 4.8, C.mid, FONT, 2);
    if (on) rect(x, y, SLOPE_W, CUT_H, C.mute); else frame(x, y, SLOPE_W, CUT_H, C.track, 0.8);
    col(on ? C.bg : C.label); mgraphics.set_line_width(0.9); mgraphics.new_path();   // (the M, as the shelves')
    mgraphics.move_to(x + 2.9, y + 7.8); mgraphics.line_to(x + 2.9, y + 3.2); mgraphics.line_to(x + 5.2, y + 5.9);
    mgraphics.line_to(x + 7.5, y + 3.2); mgraphics.line_to(x + 7.5, y + 7.8); mgraphics.stroke();
}
function hz(v) { return v >= 1000 ? (Math.round(v / 100) / 10) + "k" : "" + Math.round(v); }
function cut(r, k) {
    var x = CUT_X, y = cutY(r, k), n = CUT_P[r][k], sx = x + CUT_W + SLOPE_GAP;
    rect(x, y, CUT_W, CUT_H, C.well); frame(x, y, CUT_W, CUT_H, C.track, 0.8);
    text(CUT_T[k], x + 2.5, y + 7.6, 4.6, C.label, FONT, 0);
    text(hz(P[n]), x + CUT_W - 2.5, y + 7.6, 5.4, C.text, MONO, 2);
    slopeBox(sx, y, SLOPE_W, CUT_H, Math.round(P[n + "s"]), 4.8, 7.6);
}
// 22a (user 12-21: "12 stays a black background, 24 becomes ... this color", 48 blue): a 12 / 24 / 48 slope box
function slopeBox(x, y, w, h, sl, size, base) {
    sl = Math.max(0, Math.min(2, sl));
    if (sl === 2) rect(x, y, w, h, C.accent);
    else if (sl === 1) { rect(x, y, w, h, C.well); rect(x, y, w, h, C.accent, 0.25); }
    else { rect(x, y, w, h, C.well); frame(x, y, w, h, C.track, 0.8); }
    text(["12", "24", "48"][sl], x + w / 2, y + base, size, sl ? C.text : C.label, MONO, 1);
}
function onclick(x, y) {   // FUND's M, or a slope box: 12 -> 24 -> 48 -> 12 dB (22a)
    var sx = CUT_X + CUT_W + SLOPE_GAP;
    if (x < sx || x >= sx + SLOPE_W) return;
    if (y >= fundY() && y < fundY() + CUT_H) { outlet(0, "p", "fmute", P.fmute ? 0 : 1); return; }
    for (var r = 0; r < 3; r++) for (var k = 0; k < 2; k++) {
        var y0 = cutY(r, k);
        if (y >= y0 && y < y0 + CUT_H) { var n = CUT_P[r][k] + "s"; outlet(0, "p", n, (Math.round(P[n]) + 1) % 3); return; }
    }
}

function anything() {
    var a = arrayfromargs(arguments), name = messagename;
    if (P.hasOwnProperty(name) && a.length > 0 && P[name] !== a[0]) {   // an echo of the same value: no repaint
        P[name] = a[0];
        mgraphics.redraw();
    }
}
