// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sound | list | random | follow | adsr | anchor .js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = (process.argv[2].match(/sshaper\.(header|follow|sound|list|adsr|anchor|random)\.js$/) || [])[1];
if (!kind) { console.log("which view? " + process.argv[2]); process.exit(1); }
let failures = 0;
function expect(ok, what) { console.log(`  [${ok ? " ok " : "FAIL"}] ${what}`); if (!ok) failures++; }

function stripCode(s) {
    let out = "", i = 0;
    while (i < s.length) {
        const c = s[i], n = s[i + 1];
        if (c === "/" && n === "/") { while (i < s.length && s[i] !== "\n") i++; continue; }
        if (c === "/" && n === "*") { i += 2; while (i < s.length && !(s[i] === "*" && s[i + 1] === "/")) i++; i += 2; continue; }
        if (c === '"' || c === "'") { const q = c; out += q; i++; while (i < s.length && s[i] !== q) { if (s[i] === "\\") i++; i++; } out += q; i++; continue; }
        out += c; i++;
    }
    return out;
}
const code = stripCode(src);
const banned = [[/\blet\s/, "let"], [/\bconst\s/, "const"], [/=>/, "arrow functions"], [/`/, "template strings"], [/\bclass\s/, "classes"],
    [/\.\.\./, "spread"], [/\bof\s/, "for...of"]];
const found = banned.filter(b => b[0].test(code)).map(b => b[1]);
expect(found.length === 0, "ES5 only (no " + (found.join(", ") || "later syntax") + ")");
expect(!/[^\x00-\x7f]/.test(src), "plain ASCII");
const LANE_IN = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode", "order", "morder", "aorder", "rvorder", "vworder", "svorder",
    "tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"];
const INS = {header: ["page", "canundo", "note", "eqfo", "eqfr", "fslope"],
    sound: ["harm", "inh", "noise", "mamt", "rate", "sync", "finh", "fnoise", "anchor", "gain", "drift", "width", "shim", "pitch", "lrate"], follow: ["eqfol", "fslope", "hps"],
    anchor: ["anchor", "page"], list: LANE_IN.concat(["page", "fade", "fmamt", "vowamt", "rvcurve", "line", "reset"]),
    random: ["page"],
    adsr: ["fea", "fed", "feh", "fer", "aa", "ad", "as", "ar", "ha", "hd", "hs", "hr", "ja", "jd", "js", "jr", "na", "nd", "ns", "nr",
        "hlc", "hhc", "hlcs", "hhcs", "jlc", "jhc", "jlcs", "jhcs", "nlc", "nhc", "nlcs", "nhcs"]}[kind];
for (const name of INS) expect(!new RegExp("function\\s+" + name + "\\s*\\(").test(code), `no function named ${name} (Max would call it instead of anything)`);

const ops = [], sent = [];
const mg = { relative_coords: 0, autofill: 0 };
for (const f of ["init", "set_source_rgba", "rectangle", "rectangle_rounded", "fill", "stroke", "set_line_width", "move_to", "line_to", "arc",
    "show_text", "select_font_face", "set_font_size", "redraw", "new_path", "close_path"]) mg[f] = (...a) => ops.push([f, ...a]);
let fontSize = 7;   // (the measure: 0.6 em a character)
mg.set_font_size = z => { fontSize = z; ops.push(["set_font_size", z]); };
mg.text_measure = s => [String(s).length * fontSize * 0.6, 8];
mg.size = [100, 100];
const tasks = [];   // Max's Task: scheduled by hand here (fire() = the time ran out)
function Task(fn, self) { this.fn = fn; this.on = false; tasks.push(this); }
Task.prototype.schedule = function () { this.on = true; };
Task.prototype.cancel = function () { this.on = false; };
Task.prototype.fire = function () { if (this.on) { this.on = false; this.fn(); } };
const ctx = { mgraphics: mg, outlet: (...a) => sent.push(a.slice(1).join(" ")), arrayfromargs: a => Array.prototype.slice.call(a), post: () => {}, messagename: "", Task: Task };
vm.createContext(ctx);
vm.runInContext(src, ctx);
expect(typeof ctx.paint === "function", "loads and has paint()");
function send(k, v) { ctx.messagename = k; ctx.anything(v); }
function paints() { ops.length = 0; ctx.paint(); return ops.filter(o => o[0] === "show_text").length; }
// the drawn texts with where they start: [text, x, y, size]
function texts() {
    ops.length = 0; ctx.paint();
    const out = []; let at = [0, 0], size = 7;
    for (const o of ops) {
        if (o[0] === "move_to") at = [o[1], o[2]];
        if (o[0] === "set_font_size") size = o[1];
        if (o[0] === "show_text") out.push([String(o[1]), at[0], at[1], size]);
    }
    return out;
}
const W = (t) => t[0].length * t[3] * 0.6;   // (the mock's measure)
if (kind === "follow") {
    let painted = 0;
    for (const v of [0, 60, 100]) { send("eqfol", v); send("fslope", v > 50 ? 1 : 0); send("hps", v > 50 ? 0 : 1); if (paints() > 8) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    send("fslope", 0); send("hps", 0);
    sent.length = 0;
    const sx = k => ctx.segRect(k)[0] + 5;
    ctx.onclick(sx(1), ctx.SEG_Y[0] + 4);   // LP 24
    send("fslope", 1);                       // (Live echoes the parameter)
    ctx.onclick(sx(1), ctx.SEG_Y[0] + 4);   // 24 again: nothing
    ctx.onclick(sx(0), ctx.SEG_Y[0] + 4);   // LP 12
    ctx.onclick(sx(1), ctx.SEG_Y[1] + 4);   // (11a) HP 24
    ctx.onclick(30, ctx.SY + 5);             // (the EQ FOLLOW slider: the Live slider's) nothing
    expect(sent.join(", ") === "p fslope 1, p fslope 0, p hps 1", "SLOPE: LP 24, 24 again, 12, HP 24; elsewhere nothing (" + sent.join(", ") + ")");
    const s = texts().map(x => x[0]);
    expect(s.indexOf("LOW-PASS SLOPE") >= 0 && s.indexOf("HIGH-PASS SLOPE") >= 0 && s.join("").replace(/ /g, "").indexOf("KEYFOLLOW") >= 0, "15d (mockup v5): KEY FOLLOW, LOW-PASS SLOPE, HIGH-PASS SLOPE");
    expect(ctx.W === 94 && ctx.SX + ctx.SW <= ctx.W - 4 && ctx.segRect(1)[0] + ctx.segRect(1)[1] <= ctx.SX + ctx.SW + 1e-9, "15d: 94 wide, everything inside");
    process.exit(failures ? 1 : 0);
}
if (kind === "anchor") {   // 08b: click ANCHOR, the menu opens; an octave, then a note: set, closed
    send("anchor", 45);
    ctx.bang();
    const cover = ctx.COVER.map(v => "script hide " + v).join(", ");
    expect(ctx.COVER.length > 0 && sent.join(", ") === "script show sh_amenu, " + cover, "a click on NOTE shows the menu and hides the dials under it (" + sent.join(", ") + ")");
    const back = ctx.COVER.map(v => "script show " + v).join(", ");
    const s = texts().map(x => x[0]);
    expect(["1", "2", "3", "4", "5"].every(o => s.indexOf(o) >= 0) && ["C", "C#", "A", "B"].every(n => s.indexOf(n) >= 0) && s.indexOf("OCTAVE") >= 0 && s.indexOf("NOTE") >= 0,
        "OCTAVE 1..5 and the 12 notes, labelled (" + s.join(" | ") + ")");
    sent.length = 0;
    const bw = (94 - 4) / 5;
    ctx.onclick(2 + 3 * bw + 5, 14);                   // octave 4
    expect(sent.length === 0, "an octave: nothing set yet, the menu stays");
    ctx.onclick(2 + 1 * 15 + 5, 31 + 10 + 5);           // the second row's second note: G
    expect(sent.join(", ") === "p anchor 67, script hide sh_amenu, " + back, "then G: G4 (67) is set and the menu closes (" + sent.join(", ") + ")");
    sent.length = 0; ctx.bang(); send("page", 1);
    expect(sent.join(", ") === "script show sh_amenu, " + cover + ", script hide sh_amenu, " + back, "a page change closes it (" + sent.join(", ") + ")");
    sent.length = 0; ctx.bang(); ctx.bang();
    expect(sent.join(", ") === "script show sh_amenu, " + cover + ", script hide sh_amenu, " + back, "a second click on NOTE closes it");
    process.exit(failures ? 1 : 0);
}
if (kind === "adsr") {
    // 08c: the number boxes draw their own values over this view; it draws each box and letter, no value
    const bare = (w, h) => { mg.size = [w, h]; ops.length = 0; ctx.paint(); return ctx.HOLES.length; };
    let s = texts().map(x => x[0]);
    expect(bare(138, 34) === 4, "FILTER: four boxes");
    mg.size = [138, 34]; s = texts().map(x => x[0]);
    expect(["A", "D", "S", "R"].every(l => s.filter(x => x === l).length === 1) && s.every(x => x.length === 1),
        "FILTER: the letters only, no values (" + s.join(" | ") + ")");
    sent.length = 0; ctx.onclick(100, 28);
    expect(sent.length === 0, "FILTER: no buttons (a click does nothing)");
    expect(bare(510, 46) === 22, "AMP: sixteen A / D / S / R boxes and six cut boxes");
    mg.size = [510, 46]; s = texts().map(x => x[0]);
    expect(s.filter(x => x === "A").length === 4 && s.filter(x => x === "R").length === 4 && s.filter(x => x === "LO").length === 3 &&
        s.filter(x => x === "24").length === 6 && !s.some(x => /Hz|off/.test(x)), "AMP: four envelopes' A D S R, three layers' LO / HI and 12 | 24, no values");
    // the buttons: NOISE's low cut to 24 dB, then a click on the chosen one does nothing
    const bx = ctx.btnX(2, 0, 1);
    sent.length = 0; ctx.onclick(bx + 4, ctx.CUT_Y + 5);
    expect(sent.join(", ") === "p nlcs 1", "a click on NOISE's LO 24 asks for 24 dB (" + sent.join(", ") + ")");
    send("nlcs", 1); sent.length = 0; ctx.onclick(bx + 4, ctx.CUT_Y + 5);
    expect(sent.length === 0, "the chosen one again: nothing");
    sent.length = 0; ctx.onclick(ctx.btnX(0, 1, 0) + 4, ctx.CUT_Y + 5); ctx.onclick(ctx.btnX(0, 1, 0) - 6, ctx.CUT_Y + 5);
    expect(sent.join(", ") === "", "HARMONIC's HI 12 is already chosen; the box beside it is the number box's (" + sent.join(", ") + ")");
    // a cut that is on is framed in the accent
    const accentFrames = () => { ops.length = 0; ctx.paint(); let n = 0, c = null; for (const o of ops) { if (o[0] === "set_source_rgba") c = o.slice(1, 4).map(v => Math.round(v * 255)).join(); if (o[0] === "stroke" && c === "70,155,197") n++; } return n; };
    const before = accentFrames(); send("nlc", 300);
    expect(accentFrames() === before + 1, "NOISE's LO at 300 Hz: its box framed in the accent");
    // the boxes sit inside the wells and on the grid
    expect(ctx.btnX(0, 0, 1) + ctx.BTN_W <= ctx.boxX(ctx.AMP_WX[0], ctx.AMP_WW, 0) + ctx.boxW(ctx.AMP_WW) + 1e-9 && ctx.boxX(ctx.AMP_WX[0], ctx.AMP_WW, 0) + ctx.CUT_BW < ctx.btnX(0, 0, 0),
        "a cut's box, then its two buttons, ending on the column's right edge");
    process.exit(failures ? 1 : 0);
}
if (kind === "random") {
    // 15c (mockup redesign_v4): two switches level with each lane's row, all on at first, not saved; the Rolls are the list's
    expect(paints() > 15, "paints");
    const t = texts().map(e => e[0]);
    expect(t.filter(w => w === "commit on").length === 6 && t.filter(w => w === "action on").length === 6, "six commit and six action switches, all on");
    const sw = (k, l) => { const q = ctx.swRect(k, ctx.ROW_LANE.indexOf(l)); ctx.onclick(q[0] + 3, q[1] + 3); };
    sent.length = 0; ctx.roll(0, 16); ctx.roll(1);
    expect(sent.join(", ") === "rcommit 63 16, raction 63 1", "all on: Roll sends every lane (" + sent.join(", ") + ")");
    sw(0, 1); sw(0, 4); sw(1, 0);
    sent.length = 0; ctx.roll(0, 2); ctx.roll(1, 200);
    expect(sent.join(", ") === "rcommit 45 2, raction 62 64", "a switch takes its lane out of its own Roll only (" + sent.join(", ") + ")");
    for (let l = 1; l < 6; l++) sw(1, l);
    sent.length = 0; ctx.roll(1);
    expect(sent.length === 0, "every lane off: Roll sends nothing");
    ctx.reset(); sent.length = 0; ctx.roll(1);
    expect(sent.join(", ") === "raction 63 1", "Reset: every switch on again");
    let rows = true;
    for (let r = 0; r < 6; r++) { const q = ctx.swRect(0, r); if (Math.abs(q[1] - ctx.SW_IN - ctx.rowY(r)) > 1e-9 || q[1] + q[3] > ctx.BOT) rows = false; }
    expect(rows && ctx.SW_X[1] > ctx.SW_X[0] + ctx.SW_W && ctx.DESC_X > ctx.SW_X[1] + ctx.SW_W, "the switches on the list's rows, apart, the words after them");
    process.exit(failures ? 1 : 0);
}
if (kind === "list") {
    // 15c (mockup redesign_v4): the lane list and the tool column
    expect(ctx.IN_X === ctx.TOOL_X0 + 4 && ctx.IN_W === ctx.TOOL_X1 - ctx.TOOL_X0 - 8, "IN_X, IN_W: the tool column's inner edges");
    sent.length = 0; send("page", 0);
    expect(sent.indexOf("script show Mode") >= 0 && sent.indexOf("script show Inharm Fade") >= 0 && sent.indexOf("script hide sh_fmamt") >= 0,
        "SOUND page: TIMBRE's mode, ORDER and FADE shown, the others hidden");
    let painted = 0;
    for (const pg of [0, 3, 1]) { send("page", pg); if (paints() > (pg === 1 ? 10 : 20)) painted++; }
    expect(painted === 3, "paints the SOUND, RANDOM and FILTER states");
    send("page", 0);
    const t = texts().map(e => e[0]).join("");
    expect(["TIMBRE", "REVOICE", "VOWEL", "FM", "PITCH MOD", "AMP", "ADD", "BLEND", "PRUNE", "sparse", "thick", "INHARMONIC FADE"].every(w => t.indexOf(w) >= 0), "the lanes, TIMBRE's tools and its slot (" + t + ")");
    // a row picks its lane: the points follow, the tool goes, the lane's controls show
    const row = l => { const r = ctx.ROW_LANE.indexOf(l); ctx.onclick(ctx.LIST_X0 + 10, ctx.rowY(r) + 5); };
    sent.length = 0; row(5);
    expect(sent.indexOf("focus 5") >= 0 && sent.indexOf("tool -1 0 0") >= 0 && sent.indexOf("script show sh_fmamt") >= 0 && sent.indexOf("script hide Mode") >= 0
        && sent.indexOf("script show sh_svmode") >= 0, "FM picked: focus 5, no tool, its STRENGTH and mode shown, TIMBRE's hidden (" + sent.join(", ") + ")");
    const T = texts().map(e => e[0]).join("");
    expect(T.indexOf("LESS") >= 0 && T.indexOf("h32") >= 0 && T.indexOf("STRENGTH") >= 0, "FM's tools and STRENGTH");
    // a tool armed where clicked, the same place again disarms it
    const g = ctx.toolGeo(1);
    sent.length = 0; ctx.onclick(g.tx + 0.5 * (g.tx1 - g.tx), g.ty);
    expect(sent.join(", ") === "tool 5 1 0.5", "a click on LESS halfway: tool 5 1 0.5 (" + sent.join(", ") + ")");
    sent.length = 0; ctx.onclick(g.tx + 0.51 * (g.tx1 - g.tx), g.ty);
    expect(sent.join(", ") === "tool -1 0 0", "again at the same place: disarmed");
    sent.length = 0; ctx.onclick(ctx.LIST_X1 - ctx.POS_DX, ctx.rowY(0) + 10);
    expect(sent.length === 0, "the POS knob is the Live dial's: no pick");
    // the tools' area is the same on every lane (user 12-15: "this un-uniformity I do not like")
    let same = true;
    for (const l of [0, 1, 3]) { row(l); const a = ctx.toolGeo(0), b = ctx.toolGeo(ctx.TOOLS[l].length - 1); if (a.y0 !== ctx.LY0 || Math.abs(b.y0 + b.P - ctx.LY1) > 1e-9) same = false; }
    expect(same && ctx.LY1 + 1.5 < ctx.SLOT_Y && ctx.SLOT_Y + ctx.SLOT_H < ctx.MODE_Y && ctx.MODE_Y + ctx.SEG_H < ctx.ORDER_Y && ctx.ORDER_Y + ctx.SEG_H <= ctx.BOT,
        "every lane's tools, slot, mode and ORDER in the same places, inside the column");
    // RANDOM: the Rolls to the switches, Road / Seq to all six modes
    send("page", 3);
    sent.length = 0; const q = ctx.rollRect(1); ctx.onclick(q[0] + 4, q[1] + 4);
    expect(sent.join(", ") === "roll 1 1", "RANDOM ACTION's Roll: roll 1 1 (" + sent.join(", ") + ")");
    // 15d (mockup v5): the count box beside each Roll steps 1, 2, 4 .. 64 and back to 1; the Roll sends it
    const cb = ctx.cntRect(0);
    for (let i = 0; i < 3; i++) ctx.onclick(cb[0] + 4, cb[1] + 4);   // 16 -> 32 -> 64 -> 1
    sent.length = 0; const q0 = ctx.rollRect(0); ctx.onclick(q0[0] + 4, q0[1] + 4);
    expect(sent.join(", ") === "roll 0 1" && texts().some(e => e[0] === "x1"), "the count box steps 16, 32, 64, 1 (" + sent.join(", ") + ")");
    expect(cb[0] >= q0[0] + q0[2] + 3 && cb[0] + cb[2] <= ctx.IN_X + ctx.IN_W + 1e-9 && cb[1] === q0[1] && cb[3] === q0[3], "the count box right of its Roll, as tall");
    sent.length = 0; const m = ctx.mbRect(1); ctx.onclick(m[0] + 3, m[1] + 3);
    expect(sent.join(", ") === "p mode 2, p mmode 2, p amode 2, p rvmode 2, p vwmode 2, p svmode 2", "Seq: all six lanes to Seq");
    expect(m[1] + m[3] < ctx.RND_Y[1] + ctx.MB_DY + ctx.MB_H + 2 && ctx.rollRect(1)[1] + ctx.rollRect(1)[3] < m[1], "Road / Seq under the Roll, above its words");
    // 15d (mockup v5): two slot rows on every lane, between the tools and the mode; REVOICE's second is CURVE
    expect(ctx.LY1 + 1.5 < ctx.SLOT_Y && ctx.SLOT_Y + ctx.SLOT_H <= ctx.SLOT2_Y && ctx.SLOT2_Y + ctx.SLOT_H <= ctx.MODE_Y && ctx.LY1 === 70 && ctx.SLOT_Y === 74 && ctx.SLOT2_Y === 89,
        "15d: the tools end at 70 (device 97), slot rows at 74 and 89 (101, 116), then the mode");
    send("page", 0); row(3); ops.length = 0; ctx.paint();
    expect(texts().map(e => e[0]).join("|").indexOf("CURVE") >= 0, "REVOICE: CURVE on its second row");
    expect(ctx.curveT(0.5, 0) === 0.5 && ctx.curveT(0.01, -1) === 1 && ctx.curveT(0.99, 1) === 0 && ctx.curveT(0.5, -0.5) > 0.5 && ctx.curveT(0.5, 0.5) < 0.5,
        "CURVE's picture: 0 even, -100 a step at the start, +100 at the end (as synth.h curveT)");
    // 15d: the list on every page; on FILTER / AMP a lane's click goes to its tools (the page back to 0)
    for (const pg of [1, 2]) {   // (and 3 below)
        send("page", pg); sent.length = 0; row(4);
        expect(sent.indexOf("p page 0") >= 0 && sent.indexOf("focus 4") >= 0 && ctx.lane === 4, `page ${pg}: a lane's click picks it and opens its tools (${sent.join(", ")})`);
        send("page", 0); row(0);
    }
    send("page", 3); sent.length = 0; row(1);
    expect(sent.indexOf("p page 0") >= 0 && sent.indexOf("focus 1") >= 0, "RANDOM: a lane's click goes back to its tools too (user 12-15 20:12)");
    expect(ctx.NARROW_W === ctx.TOOL_X0, "the narrow box is the list alone");
    expect(typeof ctx.line !== "function" && typeof ctx.reset !== "function", "no function named like a message");
    process.exit(failures ? 1 : 0);
}
if (kind === "sound") {
    // 15c (mockup redesign_v4): five columns, three rows, the knob standard's Vertical dial
    let painted = 0;
    for (const v of [-24, 0, 12]) { for (const k of ["harm", "inh", "noise", "pitch", "gain"]) send(k, v); send("rate", 2); send("drift", 30); if (paints() > 25) painted++; }
    expect(painted === 3, "paints every state");
    expect(ctx.ANCHOR_X === ctx.cx(1) - ctx.ANCHOR_W / 2 && Math.abs(ctx.ANCHOR_Y - (ctx.cy(2) + 16)) < 0.01, "NOTE's box in FOLLOW's third cell (ANCHOR_X, ANCHOR_Y)");
    expect(Math.abs(ctx.MET_X - (ctx.cx(4) + ctx.RING_R + 1.4 + 5)) < 1e-9 && ctx.MET_TOP === ctx.BAR_Y && ctx.MET_Y0 === ctx.SY0 - 1 && ctx.MET_Y1 === ctx.DIV_Y1,
        "the meter after OUT at the knob-to-divider gap, full height, 0 dB between the titles and the columns");
    expect(ctx.MET_X + 2 * ctx.MET_W + ctx.MET_GAP <= ctx.P2_X + ctx.P2_W - 4, "the meter inside the panel");
    const tx = texts();
    let centred = true;
    ctx.TITLES.forEach((t, c) => { const e = tx.find(x => x[0] === t); if (!e || Math.abs(e[1] + W(e) / 2 - ctx.cx(c)) > 1e-6) centred = false; });
    expect(centred, "the titles centred on their column's knobs (user 12-15 14:30)");
    let labels = true;
    for (let i = 0; i < ctx.KN.length; i++) { const e = tx.find(x => x[0] === ctx.KT[i] && Math.abs(x[2] - (ctx.cy(ctx.KR[i]) + ctx.LABEL_DY)) < 1e-6); if (!e) labels = false; }
    expect(labels, "every knob's word on its row's label line (TRANSPOSE too)");
    let fits = true;
    for (let i = 0; i < ctx.KN.length; i++) for (const e of tx.filter(x => x[0] === ctx.KT[i])) if (W(e) > ctx.SCW) fits = false;
    expect(fits, "every word inside its column");
    send("gain", -70); expect(texts().some(x => x[0] === "-inf dB"), "GAIN at its foot reads -inf");
    send("anchor", 57); expect(texts().some(x => x[0] === "A3"), "NOTE reads the anchor's note");
    expect(typeof ctx.onclick !== "function", "no mouse here: the Live controls over it take every click");
    process.exit(failures ? 1 : 0);
}
let painted = 0, total = 0;
for (const page of [0, 1, 2, 3]) for (const can of [0, 1]) for (const fo of [0, 4, 10]) {
    send("page", page); send("canundo", can); send("eqfo", fo); send("eqfr", 0.3);
    total++; if (paints() >= 5) painted++;
}
expect(painted === total, `paints every state (${painted} of ${total})`);
send("page", 1); send("note", 45); send("eqfo", 6.3); send("fslope", 1);
const right = texts().map(x => x[0]).join("|");
expect(/F 8\.7 kHz/.test(right) && /24 dB/.test(right), "FILTER page: F 6.3 oct over A2 reads 8.7 kHz, 24 dB (" + right + ")");
send("page", 0);
sent.length = 0;
for (const k of [0, 1, 2]) ctx.onclick(ctx.TAB_X[k] + 10, 15);
ctx.onclick(40, 15);                     // (15d: the LANES title is no tab) nothing
ctx.onclick(ctx.RESET_X + 26, 14);       // Reset once: armed, nothing yet
const armed = texts().some(x => x[0] === "Again");
for (const t of tasks) t.fire();         // the window ran out
ctx.onclick(ctx.RESET_X + 26, 14);       // once more: armed again, nothing
ctx.onclick(ctx.RESET_X + 26, 14);       // and a second click inside the window: reset
ctx.onclick(ctx.UNDO_X + 26, 14);        // Undo
ctx.onclick(300, 5); ctx.onclick(400, 15);   // nothing
expect(armed, "a first click on Reset shows Again");
expect(sent.join(", ") === "p page 1, p page 2, p page 3, reset, undo", "clicks: FILTER, AMP, RANDOM, (LANES nothing), Reset (twice, inside the window), Undo, elsewhere nothing (" + sent.join(", ") + ")");
expect(ctx.TAB_X[0] === 96 && ctx.TAB_X[1] + ctx.TAB_W[1] === 206 && ctx.TAB_X[2] === 210 && ctx.TITLE_X === 8 && ctx.TITLE_Y === 18
    && ctx.RESET_X + ctx.BTN_W === 648 && ctx.RESET_X - ctx.UNDO_X - ctx.BTN_W === ctx.TAB_X[1] - ctx.TAB_X[0] - ctx.TAB_W[0],
    "15d (mockup v5): LANES over the list, FILTER | AMP split the tool column, RANDOM at 210, Reset ending at 648, the gaps 4");
for (const pg of [1, 2, 3]) {   // (15d: the open page's tab filled, RANDOM too: 3 pages' tabs for pages 1 .. 3)
    send("page", pg); ops.length = 0; ctx.paint();
    const k = ctx.TAB_P.indexOf(pg);
    expect(ops.some(o => o[0] === "rectangle" && o[1] === ctx.TAB_X[k] && o[3] === ctx.TAB_W[k] && o[4] === ctx.BTN_H), `page ${pg}: its tab is the filled one`);
}
expect(texts().map(x => x[0]).join("").indexOf("LANES") >= 0 && !texts().some(x => x[0] === "SOUND"), "15d: a LANES title, no SOUND tab");
process.exit(failures ? 1 : 0);
