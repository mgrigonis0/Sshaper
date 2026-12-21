// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sound | list | edit | follow | adsr | anchor .js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = (process.argv[2].match(/sshaper\.(header|follow|sound|list|adsr|anchor|edit)\.js$/) || [])[1];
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
    sound: ["harm", "inh", "noise", "mamt", "rate", "sync", "gain", "drift", "width", "shim", "pitch", "lrate", "gcurve", "goff", "hlc", "hhc", "jlc", "jhc", "nlc", "nhc", "hlcs", "hhcs", "jlcs", "jhcs", "nlcs", "nhcs"], follow: ["eqfol", "fslope", "hps", "finh", "fnoise", "anchor"],
    anchor: ["anchor", "page"], list: LANE_IN.concat(["page", "mmute", "amute", "rvmute", "vwmute", "svmute", "line", "reset"]),
    edit: LANE_IN.slice(0, 12).concat(["tcurve", "mcurve", "acurve", "rvcurve", "vwcurve", "svcurve", "tlr", "mlr", "alr", "rvlr", "vwlr", "svlr",
        "toff", "moff", "aoff", "rvoff", "vwoff", "svoff", "fade", "vowamt", "fmamt", "seq", "setseq", "reset"]),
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
    send("anchor", 57); send("finh", 40);
    expect(texts().some(x => x[0] === "A3") && texts().some(x => x[0] === "ANCHOR") && texts().some(x => x[0] === "40"), "21a: ANCHOR reads its note (A3); INHARMONIC follow 40");
    expect(s.indexOf("LOW-PASS SLOPE") >= 0 && s.indexOf("HIGH-PASS SLOPE") >= 0 && s.join("").replace(/ /g, "").indexOf("KEYFOLLOW") >= 0, "15d (mockup v5): KEY FOLLOW, LOW-PASS SLOPE, HIGH-PASS SLOPE");
    expect(ctx.W === 94 && ctx.SX + ctx.SW <= ctx.W - 4 && ctx.segRect(1)[0] + ctx.segRect(1)[1] <= ctx.SX + ctx.SW + 1e-9, "15d: 94 wide, everything inside");
    process.exit(failures ? 1 : 0);
}
if (kind === "anchor") {   // 08b: click ANCHOR, the menu opens; an octave, then a note: set, closed
    send("anchor", 45);
    ctx.bang();
    const cover = ctx.COVER.map(v => "script hide " + v).join(", ");
    expect(ctx.COVER.length === 0 && sent.join(", ") === "script show sh_amenu", "21a: nothing under it; a click on ANCHOR shows the menu and hides the dials under it (" + sent.join(", ") + ")");
    const back = ctx.COVER.map(v => "script show " + v).join(", ");
    const s = texts().map(x => x[0]);
    expect(["1", "2", "3", "4", "5"].every(o => s.indexOf(o) >= 0) && ["C", "C#", "A", "B"].every(n => s.indexOf(n) >= 0) && s.indexOf("OCTAVE") >= 0 && s.indexOf("NOTE") >= 0,
        "OCTAVE 1..5 and the 12 notes, labelled (" + s.join(" | ") + ")");
    sent.length = 0;
    const bw = (94 - 4) / 5;
    ctx.onclick(2 + 3 * bw + 5, 14);                   // octave 4
    expect(sent.length === 0, "an octave: nothing set yet, the menu stays");
    ctx.onclick(2 + 1 * 15 + 5, 31 + 10 + 5);           // the second row's second note: G
    expect(sent.join(", ") === ["p anchor 67", "script hide sh_amenu"].concat(ctx.COVER.map(v => "script show " + v)).join(", "), "then G: G4 (67) is set and the menu closes (" + sent.join(", ") + ")");
    sent.length = 0; ctx.bang(); send("page", 1);
    expect(sent.join(", ") === "script show sh_amenu, script hide sh_amenu", "a page change closes it (" + sent.join(", ") + ")");
    sent.length = 0; ctx.bang(); ctx.bang();
    expect(sent.join(", ") === "script show sh_amenu, script hide sh_amenu", "a second click on NOTE closes it");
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
    expect(typeof ctx.onclick !== "function", "no mouse here: the number boxes in front take every click");
    expect(bare(552, 34) === 16, "AMP: sixteen A / D / S / R boxes (21a: no cuts)");
    mg.size = [552, 34]; s = texts().map(x => x[0]);
    expect(s.filter(x => x === "A").length === 4 && s.filter(x => x === "R").length === 4 && !s.some(x => /LO|HI|24/.test(x)), "AMP: four envelopes' A D S R, nothing else");
    expect(ctx.AMP_H === ctx.H && ctx.MASTER_BOX_Y.join() === ctx.AMP_BOX_Y.join(), "21a: AMP's strip as FILTER's, every pair on the same rows");
    process.exit(failures ? 1 : 0);
}
if (kind === "edit") {
    // 21a (mockups edit_v3 .. v8, queued_build): one row per lane level with the list; the switches, the Rolls, GLOBAL
    expect(paints() > 60, "paints");
    let t = texts().map(e => e[0]);
    expect(t.filter(w => w === "commit").length === 6 && t.filter(w => w === "action").length === 6 && t.filter(w => w === "CURVE").length === 6
        && t.filter(w => w === "RATE").length === 6 && t.filter(w => w === "OFFSET").length === 6 && t.indexOf("INHARMONIC FADE") >= 0 && t.indexOf("KEY") >= 0
        && t.filter(w => w === "STRENGTH").length === 2 && t.join("").indexOf("GLOBAL") >= 0 && t.indexOf("Path") >= 0, "every lane's CURVE, RATE, OFFSET, slot and switches; GLOBAL (" + t.join("|") + ")");
    expect(!t.some(w => /lane that is|a picker|Road/.test(w)), "no hint texts (RULEBOOK), no Road");
    const sw = (k, l) => { const q = ctx.swRect(k, ctx.ROW_LANE.indexOf(l)); ctx.onclick(q[0] + 3, q[1] + 3); };
    const roll = k => { const q = ctx.rollRect(k); ctx.onclick(q[0] + 3, q[1] + 3); };
    sent.length = 0; roll(0); roll(1);
    expect(sent.join(", ") === "rcommit 63 16, raction 63 1", "all on: each Roll sends every lane and its count (" + sent.join(", ") + ")");
    sw(0, 1); sw(0, 4); sw(1, 0);
    sent.length = 0; roll(0); roll(1);
    expect(sent.join(", ") === "rcommit 45 16, raction 62 1", "a switch takes its lane out of its own Roll only (" + sent.join(", ") + ")");
    send("reset"); sent.length = 0; roll(1);
    expect(sent.join(", ") === "raction 63 1", "Reset: every switch on again");
    // the count: dragged right / up for more, x1 .. x64
    const c = ctx.cntRect(1);
    ctx.onclick(c[0] + 5, c[1] + 5); ctx.ondrag(c[0] + 5 + ctx.CNT_PX / 2, c[1] + 5, 1); ctx.ondrag(c[0] + 5 + ctx.CNT_PX / 2, c[1] + 5, 0);
    sent.length = 0; roll(1);
    expect(sent.join(", ") === "raction 63 8", "ACTION's count dragged half its travel: x8 (" + sent.join(", ") + ")");
    ctx.onclick(c[0] + 5, c[1] + 5); ctx.ondrag(c[0] + 5, c[1] + 500, 1); ctx.ondrag(c[0] + 5, c[1] + 500, 0);
    ctx.ondrag(c[0] + 500, c[1], 1);   // (a drag with no press on the count: nothing)
    sent.length = 0; roll(1);
    expect(sent.join(", ") === "raction 63 1", "dragged down past the end: x1; a drag elsewhere nothing");
    // GLOBAL: every lane's mode and ORDER; lit only when the lanes agree
    sent.length = 0; let q = ctx.gsegRect(0, 1); ctx.onclick(q[0] + 3, q[1] + 3); q = ctx.gsegRect(1, 2); ctx.onclick(q[0] + 3, q[1] + 3);
    expect(sent.join(", ") === "p mode 1, p mmode 1, p amode 1, p rvmode 1, p vwmode 1, p svmode 1, p order 2, p morder 2, p aorder 2, p rvorder 2, p vworder 2, p svorder 2",
        "Path, then the shuffle: every lane (" + sent.join(", ") + ")");
    expect(ctx.common([1, 1, 1, 1, 1, 1]) === 1 && ctx.common([1, 1, 2, 1, 1, 1]) === -1, "lit when every lane is the same, none when they differ");
    // the readings: OFFSET the step it lands on (Seq only), RATE as x or 1/N x
    send("svmode", 2); ctx.messagename = "setseq"; ctx.anything(5, 0, 1, 2, 1, 2, 2, 2, 3, 2, 3, 0, 2); send("svoff", 50);
    expect(ctx.offT(5) === "+2", "FM in Seq, 4 steps, OFFSET 50 %: +2 (" + ctx.offT(5) + ")");
    send("svoff", 99); expect(ctx.offT(5) === "+3", "99 %: +3 (the last step)");
    send("svmode", 1); expect(ctx.offT(5) === "-", "not Seq: -");
    expect(ctx.rateT(1) === "1.00x" && ctx.rateT(0.5) === "1/2x" && ctx.rateT(0.7) === "0.70x" && ctx.rateT(16) === "16.0x", "RATE reads 1.00x, 1/2x, 0.70x, 16.0x");
    // the cells on the list's rows, inside the box, apart
    let rows = true;
    for (let r = 0; r < 6; r++) { const y = ctx.cellY(r); if (y < ctx.rowY(r) || y + ctx.CH > ctx.rowY(r) + ctx.RH + 1e-9) rows = false; }
    expect(rows && ctx.CX + ctx.CW < ctx.RX && ctx.RX + ctx.RW < ctx.OX && ctx.OX + ctx.OW < ctx.LX && ctx.LX + ctx.LW < ctx.DIV1 && ctx.DIV1 < ctx.SX
        && ctx.SX + 2 * ctx.SW + ctx.SGAP < ctx.DIV2 && ctx.DIV2 < ctx.GX && ctx.GX + ctx.GW <= ctx.W - 4, "the cells on the list's rows, apart, inside");
    expect(ctx.W === 552 && ctx.H === 142, "552 x 142");
    // 22a: RANGE's slope boxes step 12 | 24 | 48 (not on TIMBRE's row); GLIDE reads its time
    sent.length = 0;
    const qs = ctx.slopeRect(1, ctx.ROW_LANE.indexOf(2));
    ctx.onclick(qs[0] + 3, qs[1] + 4); send("arhis", 2); ctx.onclick(qs[0] + 3, qs[1] + 4);
    const q0 = ctx.slopeRect(0, ctx.ROW_LANE.indexOf(0)); ctx.onclick(q0[0] + 3, q0[1] + 4);
    expect(sent.join(", ") === "p arhis 1, p arhis 0", "22a: a RANGE slope steps 12 | 24 | 48; TIMBRE has none (" + sent.join(", ") + ")");
    send("glide", 120); send("mrlo", 2500);
    expect(texts().some(x => x[0] === "120 ms") && texts().some(x => x[0] === "2.5k"), "22a: GLIDE and RANGE read 120 ms, 2.5k");
    process.exit(failures ? 1 : 0);
}
if (kind === "list") {
    // 15c (mockup redesign_v4): the lane list and the tool column; 21a: the slots and RANDOM on the EDIT page
    expect(ctx.IN_X === ctx.TOOL_X0 + 4 && ctx.IN_W === ctx.TOOL_X1 - ctx.TOOL_X0 - 8, "IN_X, IN_W: the tool column's inner edges");
    sent.length = 0; send("page", 0);
    expect(sent.indexOf("script show Mode") >= 0 && sent.indexOf("script show Order") >= 0 && !sent.some(x => /Fade|fmamt|skey/.test(x)),
        "SOUND page: TIMBRE's mode and ORDER shown (21a: no slot controls here)");
    let painted = 0;
    for (const pg of [0, 3, 1]) { send("page", pg); if (paints() > (pg === 0 ? 20 : 10)) painted++; }
    expect(painted === 3, "paints the SOUND, EDIT and FILTER states");
    send("page", 0);
    const t = texts().map(e => e[0]).join("");
    expect(["TIMBRE", "REVOICE", "VOWEL", "FM", "PITCH MOD", "AMP", "ADD", "BLEND", "PRUNE", "sparse", "thick", "Path"].every(w => t.indexOf(w) >= 0) && t.indexOf("Road") < 0 && t.indexOf("INHARMONIC FADE") < 0,
        "the lanes, TIMBRE's tools, Path (no Road, no slot) (" + t + ")");
    const row = l => { const r = ctx.ROW_LANE.indexOf(l); ctx.onclick(ctx.LIST_X0 + 10, ctx.rowY(r) + 5); };
    sent.length = 0; row(5);
    expect(sent.indexOf("focus 5") >= 0 && sent.indexOf("tool -1 0 0") >= 0 && sent.indexOf("script hide Mode") >= 0 && sent.indexOf("script show sh_svmode") >= 0,
        "FM picked: focus 5, no tool, its mode shown, TIMBRE's hidden (" + sent.join(", ") + ")");
    const T = texts().map(e => e[0]).join("");
    expect(T.indexOf("LESS") >= 0 && T.indexOf("h32") >= 0, "FM's tools");
    const g = ctx.toolGeo(1);
    sent.length = 0; ctx.onclick(g.tx + 0.5 * (g.tx1 - g.tx), g.ty);
    expect(sent.join(", ") === "tool 5 1 0.5", "a click on LESS halfway: tool 5 1 0.5 (" + sent.join(", ") + ")");
    sent.length = 0; ctx.onclick(g.tx + 0.51 * (g.tx1 - g.tx), g.ty);
    expect(sent.join(", ") === "tool -1 0 0", "again at the same place: disarmed");
    sent.length = 0; ctx.onclick(ctx.LIST_X1 - ctx.POS_DX, ctx.rowY(0) + 10);
    expect(sent.length === 0, "the POS knob is the Live dial's: no pick");
    let same = true;
    for (const l of [0, 1, 3]) { row(l); const a = ctx.toolGeo(0), b = ctx.toolGeo(ctx.TOOLS[l].length - 1); if (a.y0 !== ctx.LY0 || Math.abs(b.y0 + b.P - ctx.LY1) > 1e-9) same = false; }
    expect(same && ctx.LY1 + 1.5 < ctx.MODE_Y && ctx.MODE_Y + ctx.SEG_H < ctx.ORDER_Y && ctx.ORDER_Y + ctx.SEG_H <= ctx.BOT,
        "every lane's tools, mode and ORDER in the same places, inside the column (21a: the tools down to the mode)");
    // 21a: the M on every lane but TIMBRE, lit amber while muted; left of POS, clear of the name and the knob
    send("page", 0);
    const amber = () => { ops.length = 0; ctx.paint(); let n = 0, c = null; for (const o of ops) { if (o[0] === "set_source_rgba") c = o.slice(1, 4).map(v => Math.round(v * 255)).join(); if (o[0] === "fill" && c === "226,168,58") n++; } return n; };
    const a0 = amber(); send("vwmute", 1); const a1 = amber(); send("vwmute", 0);
    expect(a0 === 0 && a1 === 1, "VOWEL muted: its M lit (" + a0 + " -> " + a1 + ")");
    const mx = ctx.LIST_X1 - ctx.MUTE_DX;
    expect(mx + ctx.MUTE_S < ctx.LIST_X1 - 21.5 - 8 && mx > ctx.LIST_X0 + 40, "the M left of POS, right of the names");
    // 22a (user 12-21: every mute on at load): the M is the list's own click, to the hidden parameter
    sent.length = 0;
    const my4 = ctx.rowY(ctx.ROW_LANE.indexOf(4)) + ctx.RH / 2;
    ctx.onclick(mx + ctx.MUTE_S / 2, my4); send("vwmute", 1); ctx.onclick(mx + ctx.MUTE_S / 2, my4); send("vwmute", 0);
    expect(sent.join(", ") === "p vwmute 1, p vwmute 0", "22a: a click on the M flips its mute (" + sent.join(", ") + ")");
    // 15d: the list on every page; on another page a lane's click goes to its tools (the page back to 0)
    for (const pg of [1, 2, 3]) {
        send("page", pg); sent.length = 0; row(4);
        expect(sent.indexOf("p page 0") >= 0 && sent.indexOf("focus 4") >= 0 && ctx.lane === 4, `page ${pg}: a lane's click picks it and opens its tools (${sent.join(", ")})`);
        send("page", 0); row(0);
    }
    expect(ctx.NARROW_W === ctx.TOOL_X0, "the narrow box is the list alone");
    expect(typeof ctx.line !== "function" && typeof ctx.reset !== "function", "no function named like a message");
    process.exit(failures ? 1 : 0);
}
if (kind === "sound") {
    // 15c (mockup redesign_v4): five columns, three rows, the knob standard's Vertical dial
    let painted = 0;
    for (const v of [-24, 0, 12]) { for (const k of ["harm", "inh", "noise", "pitch", "gain"]) send(k, v); send("rate", 2); send("drift", 30); if (paints() > 25) painted++; }
    expect(painted === 3, "paints every state");
    // 21a (mockup edit_v5): each layer's HI over LO beside its dial, clear of the dial and of the LANES divider
    let cuts = ctx.CUT_X === ctx.cx(0) + 15 && ctx.CUT_W === 28 &&   // (22a: 4 px wider)
         ctx.CUT_X > ctx.cx(0) + ctx.RING_R + 2 && ctx.CUT_X + ctx.CUT_W + ctx.SLOPE_GAP + ctx.SLOPE_W < ctx.dx(1) - 2;
    for (let r = 0; r < 3; r++) cuts = cuts && ctx.cutY(r, 1) === ctx.cutY(r, 0) + ctx.CUT_DY && ctx.cutY(r, 1) + ctx.CUT_H < ctx.cy(r) + ctx.SCH;
    expect(cuts, "TONE: each layer's HI over LO, right of its dial, inside the column");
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
    send("jhc", 2500); send("nlc", 300); expect(texts().some(x => x[0] === "2.5k") && texts().some(x => x[0] === "300") && texts().some(x => x[0] === "20k"), "the cuts read 20k, 2.5k, 300");
    sent.length = 0;
    const sx = ctx.CUT_X + ctx.CUT_W + ctx.SLOPE_GAP + 3;
    ctx.onclick(sx, ctx.cutY(0, 0) + 4); send("hhcs", 1); ctx.onclick(sx, ctx.cutY(0, 0) + 4); send("hhcs", 2); ctx.onclick(sx, ctx.cutY(0, 0) + 4); ctx.onclick(sx, ctx.cutY(2, 1) + 4);
    ctx.onclick(ctx.CUT_X + 5, ctx.cutY(1, 0) + 4); ctx.onclick(ctx.cx(2), ctx.cy(1) + 20);
    expect(sent.join(", ") === "p hhcs 1, p hhcs 2, p hhcs 0, p nlcs 1", "a slope box steps 12 | 24 | 48 (22a); the cut boxes and knobs: the Live controls' (" + sent.join(", ") + ")");
    expect(ctx.W === 260 && ctx.KN.indexOf("finh") < 0 && ctx.KN.indexOf("gcurve") >= 0, "21a: 260 wide; FOLLOW gone, LANES there");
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
expect(ctx.TAB_X[2] === 96 && ctx.TAB_X[0] - ctx.TAB_X[2] - ctx.TAB_W[2] === 4 && ctx.TAB_X[1] - ctx.TAB_X[0] - ctx.TAB_W[0] === 4
    && ctx.TAB_W.every(w => w === 52) && ctx.TITLE_X === 8 && ctx.TITLE_Y === 18
    && ctx.RESET_X + ctx.BTN_W === 648 && ctx.TAB_T.join() === "FILTER,AMP,EDIT",
    "22a (user 12-21, tabs v4): EDIT, FILTER, AMP one width (52), 4 apart, from the pages' left edge (96); Reset ending at 648");
for (const pg of [1, 2, 3]) {   // (15d: the open page's tab filled, RANDOM too: 3 pages' tabs for pages 1 .. 3)
    send("page", pg); ops.length = 0; ctx.paint();
    const k = ctx.TAB_P.indexOf(pg);
    expect(ops.some(o => o[0] === "rectangle" && o[1] === ctx.TAB_X[k] && o[3] === ctx.TAB_W[k] && o[4] === ctx.H - ctx.BTN_Y), `page ${pg}: its tab runs down into its page (22a)`);
}
expect(texts().map(x => x[0]).join("").indexOf("SOUND") >= 0 && !texts().some(x => x[0] === "LANES"), "21a: a SOUND title (no tab)");
process.exit(failures ? 1 : 0);
