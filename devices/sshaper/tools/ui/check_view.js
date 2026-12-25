// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sound | list | edit | follow | adsr | anchor | pad | keymenu .js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = (process.argv[2].match(/sshaper\.(header|follow|sound|list|adsr|anchor|edit|pad|keymenu)\.js$/) || [])[1];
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
const fnames = (src.match(/^function\s+\w+/gm) || []).map(f => f.replace(/^function\s+/, "")), twice = fnames.filter((f, k) => fnames.indexOf(f) !== k);
expect(twice.length === 0, "no function defined twice (" + (twice.join(", ") || "the later one would win") + ")");
const LANE_IN = ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode", "order", "morder", "aorder", "rvorder", "vworder", "svorder",
    "tpos", "mpos", "apos", "rvpos", "vwpos", "svpos"];
const INS = {header: ["page", "canundo"],
    sound: ["harm", "inh", "noise", "mamt", "rate", "sync", "gain", "drift", "width", "shim", "pitch", "lrate", "gcurve", "goff", "hlc", "hhc", "jlc", "jhc", "nlc", "nhc", "hlcs", "hhcs", "jlcs", "jhcs", "nlcs", "nhcs",
        "mem", "vlev", "vfenv", "vfm", "fmute"], follow: ["eqfol", "fslope", "hps", "finh", "fnoise", "anchor"],
    anchor: ["anchor", "page"], keymenu: ["menuat", "open", "skey", "sscale", "page"],
    pad: ["padx", "pady", "padpos", "padloop", "hover", "page"].concat([].concat(...["turn", "fol", "pcv"].map(k => ["t", "m", "a", "rv", "vw", "sv"].map(p => p + k)))),
    list: LANE_IN.concat(["page", "mmute", "amute", "rvmute", "vwmute", "svmute", "line", "reset"]),
    edit: LANE_IN.slice(0, 12).concat(["tcurve", "mcurve", "acurve", "rvcurve", "vwcurve", "svcurve", "tlr", "mlr", "alr", "rvlr", "vwlr", "svlr",
        "toff", "moff", "aoff", "rvoff", "vwoff", "svoff", "tlen", "mlen", "alen", "rvlen", "vwlen", "svlen", "fade", "vowamt", "fmamt", "glide", "skey", "sscale", "seq", "setseq", "reset"]),
    adsr: ["fea", "fed", "feh", "fer", "aa", "ad", "as", "ar", "ha", "hd", "hs", "hr", "ja", "jd", "js", "jr", "na", "nd", "ns", "nr",
        "hlc", "hhc", "hlcs", "hhcs", "jlc", "jhc", "jlcs", "jhcs", "nlc", "nhc", "nlcs", "nhcs"]}[kind];
for (const name of INS) expect(!new RegExp("function\\s+" + name + "\\s*\\(").test(code), `no function named ${name} (Max would call it instead of anything)`);

const ops = [], sent = [];
const mg = { relative_coords: 0, autofill: 0 };
for (const f of ["init", "set_source_rgba", "rectangle", "rectangle_rounded", "fill", "stroke", "set_line_width", "move_to", "line_to", "arc",
    "show_text", "select_font_face", "set_font_size", "redraw", "new_path", "close_path"]) mg[f] = (...a) => ops.push([f, ...a]);
let fontSize = 7;   // (the measure: 0.6 em a character)
mg.set_font_size = z => { fontSize = z; ops.push(["set_font_size", z]); };
let painting = false;   // (as Max: outside paint() there is no graphics context, and text_measure gives null)
mg.text_measure = s => painting ? [String(s).length * fontSize * 0.6, 8] : null;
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
const paint0 = ctx.paint;
if (ctx.onidle) { let ok = true; try { ctx.onidle(200, 80, 0, 0, 0, 0, 0, 0); } catch (e) { ok = false; } expect(ok, "the mouse over it before its first paint"); }
ctx.paint = () => { painting = true; try { paint0(); } finally { painting = false; } };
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
    expect(ctx.W === 94 && ctx.H === 169 && ctx.SX + ctx.SW <= ctx.W - 4 && ctx.SEG_Y[1] + ctx.SEG_H < ctx.PY1 - 2 && ctx.segRect(1)[0] + ctx.segRect(1)[1] <= ctx.SX + ctx.SW + 1e-9, "15d: 94 wide, everything inside");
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
if (kind === "keymenu") {   // 24b: EDIT's KEY and SCALE
    send("skey", 2); send("sscale", 0);
    send("menuat", 0);   // (25a: "open" was one of Max's own words)
    expect(sent.join(", ") === "script hide sh_vowamt, script show sh_kmenu", "KEY clicked: open, the slider under it hidden (" + sent.join(", ") + ")");
    let t = texts();
    expect(t.length === 12 && t.every(x => x[1] >= 1 && x[1] + W(x) <= ctx.W - 1 && x[2] < ctx.H), "the 12 notes, inside the box");
    sent.length = 0; send("menuat", 1);
    t = texts();
    expect(sent.join(", ") === "script hide sh_vowamt, script show sh_kmenu" && t.length === 8 && t.every(x => x[1] >= 1 && x[1] + W(x) <= ctx.W - 1), "SCALE clicked: its 8 instead, inside the box (" + t.map(x => x[0]).join(" ") + ")");
    for (const x of t) { const q = ctx.cell(1, t.indexOf(x)); if (x[1] < q[0] + 0.5 || x[1] + W(x) > q[0] + q[2] - 0.5) expect(false, x[0] + " runs out of its cell"); }
    sent.length = 0; ctx.onclick(ctx.cell(1, 2)[0] + 3, ctx.cell(1, 2)[1] + 3);
    expect(sent.join(", ") === "p sscale 2, script show sh_vowamt, script hide sh_kmenu", "min: set, closed, the slider back (" + sent.join(", ") + ")");
    sent.length = 0; send("menuat", 0); send("menuat", 0);
    expect(sent.join(", ") === "script hide sh_vowamt, script show sh_kmenu, script show sh_vowamt, script hide sh_kmenu", "a second click on KEY closes it");
    sent.length = 0; send("menuat", 0); sent.length = 0; send("page", 1); send("page", 3);
    expect(sent.join(", ") === "script hide sh_kmenu", "a page change closes it and leaves the slider to the page (" + sent.join(", ") + ")");
    process.exit(failures ? 1 : 0);
}
if (kind === "pad") {   // 24b
    const send2 = (k, ...v) => { ctx.messagename = k; ctx.anything(...v); };
    const TURN = ["tturn", "mturn", "aturn", "rvturn", "vwturn", "svturn"];
    const names = ["TIMBRE", "VIBRATO", "AMP", "REVOICE", "VOWEL", "FM"];
    // the names round the pad: none over another, none out of the pad's part or on its boxes, whatever the TURNs
    const clear = () => {
        const L = ctx.labels();
        for (let i = 0; i < 6; i++) {
            const [, x, y, w] = L[i];
            if (x < ctx.PX0 + 2 || x + w > ctx.PX1 - 2 || y < ctx.Y0 + 5 || y > ctx.BY - 2) return names[L[i][0]] + " out at " + x.toFixed(1) + ", " + y.toFixed(1);
            for (let j = 0; j < i; j++) if (x < L[j][1] + L[j][3] && L[j][1] < x + w && Math.abs(y - L[j][2]) < 5) return names[L[i][0]] + " over " + names[L[j][0]];
        }
        return "";
    };
    ctx.paint();   // (the widths are measured while painting)
    let bad = clear(), n = 0, seed = 7;
    const rnd = () => (seed = seed * 16807 % 2147483647) / 2147483647;
    for (let a = 0; a < 360 && !bad; a += 3) { for (const t of TURN) send2(t, a); bad = clear(); if (bad) bad += " (all at " + a + ")"; n++; }
    for (let k = 0; k < 3000 && !bad; k++) { const v = TURN.map(() => Math.round(rnd() * 359)); TURN.forEach((t, i) => send2(t, v[i])); bad = clear(); if (bad) bad += " (" + v.join(" ") + ")"; n++; }
    expect(!bad, "the names stay clear of each other and inside, in " + n + " ways the lines can stand" + (bad ? ": " + bad : ""));
    ctx.turn = [10, 20, 30, 40, 50, 60]; sent.length = 0;
    ctx.onclick(ctx.RX + 5, ctx.BY + 5);
    expect(sent.join(", ") === "p tturn 0, p mturn 120, p aturn 150, p rvturn 30, p vwturn 60, p svturn 90", "Reset lines: every TURN as at first (" + sent.join(", ") + ")");
    ctx.TURN0.forEach((v, i) => send2(TURN[i], v));
    sent.length = 0; ctx.onclick(ctx.RX + 5, ctx.BY + 5);
    expect(sent.length === 0, "again: nothing to change, nothing sent");
    ctx.onclick(ctx.PCX + ctx.PR, ctx.PCY); ctx.ondrag(ctx.PCX + 500, ctx.PCY - ctx.PR / 2, 1); ctx.ondrag(ctx.PCX, ctx.PCY, 0); ctx.ondrag(ctx.PCX - 20, ctx.PCY, 1);
    expect(sent.join(", ") === "p padx 100, p pady 75", "a press puts the dot there, a drag moves it and stops at the edge, let go: still (" + sent.join(", ") + ")");
    expect(ctx.onLine(0) === ctx.PR && Math.abs(ctx.onLine(5) - ctx.PR / 2) < 1e-6, "its place on TIMBRE's line (0 degrees) the end, on FM's (90) half way");
    sent.length = 0; ctx.ondblclick(ctx.PCX + 10, ctx.PCY);
    expect(sent.join(", ") === "p padx 50, p pady 50", "a double-click: the middle (" + sent.join(", ") + ")");
    sent.length = 0; ctx.onclick(ctx.XX + 3, ctx.BY + 5); ctx.onclick(ctx.BX + 20, 20); ctx.onclick(ctx.TX + 5, 20);
    expect(sent.length === 0, "X, the bars, the cells: nothing from this view (the Live controls' own)");
    ctx.onidle(ctx.BX + 5, ctx.rowY(2) + 5); ctx.onidle(ctx.VX + 5, ctx.rowY(2) + 9); ctx.onidleout(ctx.TX + 5, ctx.rowY(2) + 9); ctx.onidle(ctx.PCX, ctx.PCY - 40); ctx.onidleout(-3, 40);
    expect(sent.join(", ") === "hover 4, hover 5, hover -1", "hover: VOWEL's row, onto its Live control still VOWEL, FM's line, out (" + sent.join(", ") + ")");
    send2("padpos", 0.3, 0.5, 0, 0, 1, 0, 0.9, 0.1, 1, 0.4, 0.6, 0, 0.2, 0.2, 0, 0.1, 0.8, -1);
    expect(ctx.own[0] === 0.3 && ctx.out[1] === 1 && ctx.own[2] === 0.9 && ctx.out[2] === 0.1 && ctx.wrap[2] === 1 && ctx.wrap[5] === -1, "the bars take the engine's places (25a: and which went round an end)");
    // 25a: Stop | Loop; TURN is endless: 360 goes on to 0, told while it is dragged, the parameter once at the end
    sent.length = 0; ctx.onclick(ctx.LPX + ctx.LPW + 5, ctx.BY + 5); send2("padloop", 1); ctx.onclick(ctx.LPX + 5, ctx.BY + 5);
    expect(sent.join(", ") === "p padloop 1, p padloop 0", "Loop, then Stop (" + sent.join(", ") + ")");
    const ty = ctx.rowY(1) + 12;   // (REVOICE's row)
    sent.length = 0; send2("rvturn", 350); ctx.onclick(ctx.TX + 5, ty); ctx.ondrag(ctx.TX + 5, ty - 5, 1); ctx.ondrag(ctx.TX + 5, ty - 25, 1); send2("rvturn", 350); ctx.ondrag(ctx.TX + 5, ty - 25, 0);
    expect(sent.join(", ") === "live rvturn 355, live rvturn 15, p rvturn 15", "TURN goes on past 359, the parameter once (" + sent.join(", ") + ")");
    sent.length = 0; ctx.onclick(ctx.TX + 5, ty); ctx.ondrag(ctx.TX + 5, ty, 0); expect(sent.length === 0, "a click on TURN alone: nothing");
    ctx.ondblclick(ctx.TX + 5, ty); expect(sent.join(", ") === "p rvturn 30", "a double-click: as at first (" + sent.join(", ") + ")");
    expect(ctx.YX + ctx.XW + 3 < ctx.LPX && ctx.LPX + 2 * ctx.LPW + 3 < ctx.RX && ctx.RX + ctx.RW < ctx.PX1, "the boxes under the pad apart");
    for (const v of [-100, -40, 0, 60, 100]) for (const h of [-1, 4]) { ctx.hover = h; send2("vwpcv", v); if (paints() < 30) expect(false, "paints at CURVE " + v); }
    const t = texts();
    expect(ops.every(o => o.slice(1).every(v => typeof v !== "number" || isFinite(v))), "every state drawn with real numbers");
    expect(["TURN", "FOLLOW", "CURVE"].every(w => t.filter(x => x[0] === w).length === 6) && t.some(x => x[0] === "Reset lines"), "a TURN, FOLLOW and CURVE a lane");
    for (const w of ["TURN", "FOLLOW"]) for (const x of t.filter(q => q[0] === w)) {
        const v = t.find(q => q !== x && Math.abs(q[2] - x[2]) < 0.5 && q[1] > x[1]);
        if (x[1] + W(x) > v[1]) expect(false, w + " runs into " + v[0]);
    }
    process.exit(failures ? 1 : 0);
}
if (kind === "adsr") {
    // 08c: the number boxes draw their own values over this view; it draws each box and letter, no value
    const bare = (w, h) => { mg.size = [w, h]; ops.length = 0; ctx.paint(); return ctx.HOLES.length; };
    let s = texts().map(x => x[0]);
    expect(bare(139, 34) === 4, "FILTER: four boxes");
    mg.size = [139, 34]; s = texts().map(x => x[0]);
    expect(["A", "D", "S", "R"].every(l => s.filter(x => x === l).length === 1) && s.every(x => x.length === 1),
        "FILTER: the letters only, no values (" + s.join(" | ") + ")");
    expect(typeof ctx.onclick !== "function", "no mouse here: the number boxes in front take every click");
    expect(bare(530, 34) === 16, "AMP: sixteen A / D / S / R boxes (21a: no cuts)");
    mg.size = [530, 34]; s = texts().map(x => x[0]);
    expect(s.filter(x => x === "A").length === 4 && s.filter(x => x === "R").length === 4 && !s.some(x => /LO|HI|24/.test(x)), "AMP: four envelopes' A D S R, nothing else");
    expect(ctx.AMP_H === ctx.H && ctx.MASTER_BOX_Y.join() === ctx.AMP_BOX_Y.join(), "21a: AMP's strip as FILTER's, every pair on the same rows");
    process.exit(failures ? 1 : 0);
}
if (kind === "edit") {
    // 21a (mockups edit_v3 .. v8, queued_build): one row per lane level with the list; the switches, the Rolls, GLOBAL
    const near2 = (a, b) => Math.abs(a - b) <= 0.6;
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
    // the count (25a: a slider): x1 .. x64 over its width; a click jumps there, a drag goes on, a double-click: its usual one
    const c = ctx.cntRect(1);
    ctx.onclick(c[0] + c[2] / 2, c[1] + 5); ctx.ondrag(c[0] + c[2] / 2, c[1] + 5, 0);
    sent.length = 0; roll(1);
    expect(sent.join(", ") === "raction 63 8", "ACTION's count clicked in its middle: x8 (" + sent.join(", ") + ")");
    ctx.onclick(c[0] + 5, c[1] + 5); ctx.ondrag(c[0] + 500, c[1] + 5, 1); ctx.ondrag(c[0] + 500, c[1] + 5, 0);
    sent.length = 0; roll(1); expect(sent.join(", ") === "raction 63 64", "dragged past its right end: x64 (" + sent.join(", ") + ")");
    ctx.ondblclick(c[0] + 5, c[1] + 5); sent.length = 0; roll(1); expect(sent.join(", ") === "raction 63 1", "a double-click: x1 again (" + sent.join(", ") + ")");
    ctx.onclick(c[0] + 5, c[1] + 5); ctx.ondrag(c[0] - 500, c[1] + 5, 1); ctx.ondrag(c[0] - 500, c[1] + 5, 0);
    ctx.ondrag(c[0] + 500, c[1], 1);   // (a drag with no press on the count: nothing)
    sent.length = 0; roll(1);
    expect(sent.join(", ") === "raction 63 1", "dragged past its left end: x1; a drag elsewhere nothing");
    // GLOBAL: every lane's mode and ORDER; lit only when the lanes agree
    sent.length = 0; let q = ctx.gsegRect(0, 1); ctx.onclick(q[0] + 3, q[1] + 3); q = ctx.gsegRect(1, 2); ctx.onclick(q[0] + 3, q[1] + 3);
    expect(sent.join(", ") === "p mode 1, p mmode 1, p amode 1, p rvmode 1, p vwmode 1, p svmode 1, p order 2, p morder 2, p aorder 2, p rvorder 2, p vworder 2, p svorder 2",
        "Path, then the shuffle: every lane (" + sent.join(", ") + ")");
    expect(ctx.common([1, 1, 1, 1, 1, 1]) === 1 && ctx.common([1, 1, 2, 1, 1, 1]) === -1, "lit when every lane is the same, none when they differ");
    // 25a (user 12-25: "the EDIT portion looks outdated, lopsided"): the right column on the lanes' own rows and as far from both edges
    let onRows = true;
    for (let k = 0; k < 2; k++) onRows = onRows && ctx.rollRect(k)[1] === ctx.cellY(1 + k) && ctx.cntRect(k)[1] === ctx.cellY(1 + k) && ctx.gsegRect(k, 0)[1] === ctx.cellY(4 + k) && ctx.cntRect(k)[0] + ctx.cntRect(k)[2] < ctx.rollRect(k)[0];
    expect(onRows && near2(ctx.GX - ctx.DIV2, ctx.X1 - ctx.GX - ctx.GW), "RANDOM and GLOBAL on the lanes' rows, as far from both edges");
    sent.length = 0; const kr = ctx.cellY(ctx.ROW_LANE.indexOf(3)) + 5; ctx.onclick(ctx.LX + 4, kr); ctx.onclick(ctx.LX + ctx.MENU_W[0] + 6, kr);
    expect(sent.join(", ") === "keymenu menuat 0, keymenu menuat 1", "KEY and SCALE open their menu (" + sent.join(", ") + ")");
    // the readings: OFFSET the step it lands on (Seq only), RATE as x or 1/N x
    send("svmode", 2); ctx.messagename = "setseq"; ctx.anything(5, 0, 1, 2, 1, 2, 2, 2, 3, 2, 3, 0, 2); send("svoff", 50);
    expect(ctx.offT(5) === "+2", "FM in Seq, 4 steps, OFFSET 50 %: +2 (" + ctx.offT(5) + ")");
    send("svoff", 99); expect(ctx.offT(5) === "+3", "99 %: +3 (the last step)");
    send("svmode", 1); expect(ctx.offT(5) === "-", "not Seq: -");
    // LENGTH (mockup length_v1): beside OFFSET; GLOBAL's box drags every lane's: heard at once, Live told on letting go
    const LENS = ["tlen", "mlen", "alen", "rvlen", "vwlen", "svlen"], each = (how, n) => LENS.map(m => how + " " + m + " " + n).join(", ");
    expect(ctx.lenT(0) === "all" && ctx.lenT(4) === "4" && ctx.OX + ctx.OW + 2 === ctx.NX && ctx.NX + ctx.NW < ctx.GRX - 8.9, "LENGTH reads all, 4; beside OFFSET, clear of RANGE");
    const gb = ctx.glenRect(), gx = gb[0] + 5, gy = gb[1] + 6;
    sent.length = 0; ctx.onclick(gx, gy); ctx.ondrag(gx, gy, 0); expect(sent.length === 0, "GLOBAL's LENGTH: a press alone changes nothing");
    ctx.onclick(gx, gy); ctx.ondrag(gx, gy - 6, 1); ctx.ondrag(gx, gy - 6.2, 1); ctx.ondrag(gx, gy - 12, 1); ctx.ondrag(gx, gy - 12, 0); ctx.ondrag(gx, gy - 90, 1);
    expect(sent.join(", ") === [each("live", 2), each("live", 4), each("p", 4)].join(", "), "dragged up: 2, 4 on every lane, kept on letting go (" + sent.join(", ") + ")");
    expect(texts().filter(x => x[0] === "4").length >= 1 && ctx.common(ctx.len) === 4, "it reads 4");
    send("mlen", 3); expect(ctx.common(ctx.len) === -1, "lanes that differ: -");
    sent.length = 0; ctx.ondblclick(gx, gy); expect(sent.join(", ") === each("p", 0), "a double-click: all again");
    expect(gb[1] === ctx.cellY(3) && near2(gb[0] + gb[2], ctx.GX + ctx.GW), "on GLOBAL's row, to the column's edge");
    expect(ctx.rateT(1) === "1.00x" && ctx.rateT(0.5) === "1/2x" && ctx.rateT(0.7) === "0.70x" && ctx.rateT(16) === "16.0x", "RATE reads 1.00x, 1/2x, 0.70x, 16.0x");
    // the cells on the list's rows, inside the box, apart
    let rows = true;
    for (let r = 0; r < 6; r++) { const y = ctx.cellY(r); if (y < ctx.rowY(r) || y + ctx.CH > ctx.rowY(r) + ctx.RH + 1e-9) rows = false; }
    expect(rows && ctx.CX + ctx.CW < ctx.RX && ctx.RX + ctx.RW < ctx.OX && ctx.OX + ctx.OW < ctx.LX && ctx.LX + ctx.LW < ctx.DIV1 && ctx.DIV1 < ctx.SX
        && ctx.SX + 2 * ctx.SW + ctx.SGAP < ctx.DIV2 && ctx.DIV2 < ctx.GX && ctx.GX + ctx.GW <= ctx.X1 - 4, "the cells on the list's rows, apart, inside");
    expect(ctx.W === 530 && ctx.H === 169, "530 x 169");
    // 24a (user 12-24): a line between separate settings, each in the middle of its gap; sliders 9 apart (RULEBOOK)
    const mid = (a, b) => (a + b) / 2, near = (a, b) => Math.abs(a - b) <= 0.6;
    const hiEnd = ctx.slopeRect(1, 1)[0] + ctx.GSW;
    expect(ctx.SEPS.length === 6 && ctx.SEPS[5] === ctx.DIV2 && near(ctx.SEPS[5], mid(ctx.SX + 2 * ctx.SW + ctx.SGAP, ctx.GX)) && near(ctx.SEPS[0], mid(ctx.CX + ctx.CW, ctx.RX)) && near(ctx.SEPS[1], mid(ctx.RX + ctx.RW, ctx.OX)) && near(ctx.SEPS[2], mid(ctx.NX + ctx.NW, ctx.GRX))
        && near(ctx.SEPS[3], mid(hiEnd, ctx.LX)) && near(ctx.SEPS[4], mid(ctx.LX + ctx.LW, ctx.SX)), "24a: a line in the middle of every gap between settings");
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
    // 24a (mockups pages_v4, tools_v13): the shelves (name, M, POS, mode, ORDER) and the lane's tools
    sent.length = 0; send("page", 0);
    expect(sent.join(", ") === "tool 0 0 0.6", "a lane's page opens with its tool ready (" + sent.join(", ") + ")");
    let painted = 0;
    for (const pg of [0, 3, 1]) { send("page", pg); if (paints() > (pg === 0 ? 20 : 10)) painted++; }
    expect(painted === 3, "paints a lane's, the EDIT and the FILTER state");
    send("page", 0);
    const words = () => texts().map(e => e[0]).join("");
    const t = words();
    expect(["TIMBRE", "REVOICE", "VOWEL", "FM", "VIBRATO", "AMP", "ADD", "RE-BLEND", "PRUNE", "64 %", "55 %", "46 %", "Drag"].every(w => t.indexOf(w) >= 0) && !/PITCH|sparse|thick|POS|point/.test(t),
        "the lanes, TIMBRE's tools and their amounts (" + t + ")");
    const cyRow = l => ctx.rowY(ctx.ROW_LANE.indexOf(l)) + ctx.RH / 2;
    const at = (l, dx) => ctx.onclick(ctx.LIST_X0 + dx, cyRow(l));
    const row = l => at(l, 10);
    sent.length = 0; row(5);
    expect(sent.join(", ") === "focus 5, tool 5 0 0.226", "FM opened: focus 5, its ADD ready (" + sent.join(", ") + ")");
    expect(words().indexOf("LESS") >= 0 && words().indexOf("RE-BLEND") >= 0 && words().indexOf("h8") >= 0, "FM's tools");
    // a tool: a press on its word picks it, a press on its picture sets the amount there, a drag goes on, a double-click its usual one
    const q = ctx.toolRect(5, 2), amtX = a => q[0] + ctx.PIC_DX + ctx.PIC_W * a;
    sent.length = 0; ctx.onclick(amtX(0.9), q[1] + 8);
    expect(sent.join(", ") === "tool 5 2 0.5" && ctx.drag === null, "a press on LESS's word picks it at its amount (" + sent.join(", ") + ")");
    ctx.onclick(amtX(0.25), q[1] + 40);
    expect(Math.abs(ctx.amt[5][2] - 0.25) < 1e-9, "a press on its picture, a quarter along: 0.25 at once (" + sent[sent.length - 1] + ")");
    ctx.ondrag(amtX(0.75), q[1] + 40, 1);
    expect(Math.abs(ctx.amt[5][2] - 0.75) < 1e-9 && words().indexOf("79 %") >= 0, "dragged to three quarters: 0.75, reads 79 %");
    ctx.ondrag(q[0] + 900, q[1], 1); expect(ctx.amt[5][2] === 1, "past the end: all");
    ctx.ondrag(q[0] + 900, q[1], 0); const n0 = sent.length; ctx.ondrag(q[0], q[1], 1);
    expect(sent.length === n0, "let go: no more dragging");
    ctx.ondblclick(q[0] + 50, q[1] + 30); expect(ctx.amt[5][2] === 0.5, "a double-click: its usual amount");
    row(0); sent.length = 0; row(5);
    expect(sent.join(", ") === "focus 5, tool 5 2 0.5", "each lane keeps its picked tool");
    sent.length = 0; send("reset"); expect(sent.join(", ") === "tool 5 0 0.226", "Reset: the tools as at first");
    // every picture: nine bars exactly, inside its cell, at every amount
    let nineOk = true, inside = true;
    for (let l = 0; l < 6; l++) for (let i = 0; i < ctx.TOOLS[l].length; i++) for (let a = 0; a <= 1.0001; a += 0.05) {
        const c = ctx.toolRect(l, i), h = c[3] < 60 ? 24 : 42, y = c[1] + c[3] - 7.5 - h;
        ops.length = 0; ctx.nine(l, i, Math.min(1, a), [1, 1, 1], c[0] + 8.4, y, 83.2, h);
        if (i !== 1 && ops.filter(o => o[0] === "fill").length !== 9) nineOk = false;
        if (i === 1 && ops.filter(o => o[0] === "arc").length < 2) nineOk = false;
        for (const o of ops) if (o[0] === "arc" && (o[1] - o[3] < c[0] + 3 || o[1] + o[3] > c[0] + c[2] - 3 || o[2] - o[3] - 0.75 < c[1] + ctx.WORD_H - 4 || o[2] + o[3] + 0.75 > c[1] + c[3] - 3)) inside = false;
        for (const o of ops) {
            const pts = o[0] === "rectangle" ? [[o[1], o[2]], [o[1] + o[3], o[2] + o[4]]] : /_to$/.test(o[0]) ? [[o[1], o[2]]] : [];
            for (const p of pts) if (p[0] < c[0] + 3 || p[0] > c[0] + c[2] - 3 || p[1] < (i === 1 ? c[1] + 14 : y - 1e-6) || p[1] > (i === 1 ? c[1] + c[3] - 3 : y + h + 1e-6) || p.some(isNaN)) inside = false;
        }
    }
    expect(nineOk && inside, "24a, 25b: every tool's picture is nine bars, RE-BLEND's a ring, inside its cell, at every amount");
    {   // 25b: RE-BLEND the middle tool of every lane; its mark goes from white to blue; each lane has its own; its amount's words
        expect(ctx.TOOLS.every(t => t.length === 3 && t[1] === "RE-BLEND"), "25b: RE-BLEND in the middle of every lane");
        const N = [0, 0, 1], seen = {}, cols = f => { ops.length = 0; ctx.reMark(l, 50, 50, 14.4, 10.4, f, N); return ops.filter(o => o[0] === "set_source_rgba").map(o => o.slice(1, 4).join()); };
        let l, go = true;
        for (l = 0; l < 6; l++) {
            const w = ctx.C.text.join(), a = cols(0), b = cols(1);
            if (!a.every(c => c === w) || b.filter(c => c === "0,0,1").length < b.length - 1) go = false;
            seen[JSON.stringify(ops)] = 1;
        }
        expect(go && Object.keys(seen).length === 6, "25b: the mark in the ring is white at nothing, blue at all, another on each lane");
        expect(ctx.amountT(0, 1, 0) === "10 %" && ctx.amountT(3, 1, 0) === "15 %" && ctx.amountT(3, 1, 1) === "100 %", "25b: RE-BLEND's amount in words");
    }
    let cells = true;
    for (let l = 0; l < 6; l++) { const n = ctx.TOOLS[l].length; for (let i = 0; i < n; i++) { const c = ctx.toolRect(l, i); if (i && c[1] <= ctx.toolRect(l, i - 1)[1] + ctx.toolRect(l, i - 1)[3]) cells = false; if (i === n - 1 && Math.abs(c[1] + c[3] - ctx.Y1) > 1e-6) cells = false; } }
    expect(cells, "the cells level with the shelves, down to the content's foot");
    // a shelf's parts: the M, the POS knob (the Live dial's), the mode's word, the ORDER's arrow, the rest opens the lane
    send("page", 0);
    const amber = () => { ops.length = 0; ctx.paint(); let n = 0, c = null; for (const o of ops) { if (o[0] === "set_source_rgba") c = o.slice(1, 4).map(v => Math.round(v * 255)).join(); if (o[0] === "fill" && c === "226,168,58") n++; } return n; };
    const a0 = amber(); send("vwmute", 1); const a1 = amber();
    expect(a0 === 0 && a1 === 1, "VOWEL muted: its M lit (" + a0 + " -> " + a1 + ")");
    sent.length = 0; at(4, ctx.mDx + 4); send("vwmute", 0); at(4, ctx.mDx + 4);
    expect(sent.join(", ") === "p vwmute 0, p vwmute 1", "a click on the M flips its mute (" + sent.join(", ") + ")");
    sent.length = 0; at(4, ctx.POS_DX); expect(sent.length === 0, "the POS knob is the Live dial's");
    sent.length = 0; for (const m of [1, 2, 0]) { at(4, ctx.MODE_DX + 5); send("vwmode", m); }
    expect(sent.join(", ") === "p vwmode 1, p vwmode 2, p vwmode 0", "the mode's word steps Drag, Path, Seq (" + sent.join(", ") + ")");
    sent.length = 0; for (const m of [1, 2, 0]) { at(1, ctx.ORDER_DX); send("morder", m); }
    expect(sent.join(", ") === "p morder 1, p morder 2, p morder 0" && ctx.lane === 5, "the arrow steps up, down, random; the open lane stays (" + sent.join(", ") + ")");
    sent.length = 0; at(0, ctx.mDx + 4); expect(sent.indexOf("focus 0") >= 0, "TIMBRE has no M: a click there opens it");
    expect(ctx.mDx + ctx.MUTE_S + 1.5 <= ctx.POS_DX - ctx.POS_R - 1 + 0.01 && ctx.POS_DX + ctx.POS_R + 1 <= ctx.MODE_X0 && ctx.LIST_X0 + ctx.ORDER_DX + 4.7 < ctx.LIST_X1 - 1.5, "a shelf's parts apart");
    for (const pg of [1, 2, 3]) {   // on another page a lane's click opens its page; a mode's click stays
        send("page", pg); sent.length = 0; row(4);
        expect(sent.indexOf("p page 0") >= 0 && sent.indexOf("focus 4") >= 0 && ctx.lane === 4, `page ${pg}: a lane's click opens its page (${sent.join(", ")})`);
        sent.length = 0; at(4, ctx.MODE_DX + 5); expect(sent.join(", ") === "p vwmode 1", `page ${pg}: the mode's word there too`);
        send("page", 0); row(0);
    }
    expect(ctx.LIST_X1 < ctx.NARROW_W && ctx.NARROW_W <= ctx.TOOL_X0, "the narrow box is the shelves alone");
    expect(typeof ctx.line !== "function" && typeof ctx.reset !== "function", "no function named like a message");
    process.exit(failures ? 1 : 0);
}
if (kind === "sound") {
    // 15c (mockup redesign_v4): five columns, three rows, the knob standard's Vertical dial
    let painted = 0;
    for (const v of [-24, 0, 12]) { for (const k of ["harm", "inh", "noise", "pitch", "gain"]) send(k, v); send("rate", 2); send("drift", 30); if (paints() > 25) painted++; }
    expect(painted === 3, "paints every state");
    // 21a (mockup edit_v5): each layer's HI over LO beside its dial, clear of the dial and of the LANES divider
    let cuts = ctx.CUT_X > ctx.cx(0) + 15 && ctx.CUT_X + ctx.CUT_W + ctx.SLOPE_GAP + ctx.SLOPE_W < ctx.COL_X[0] + ctx.COL_W[0] - 2;
    for (let r = 0; r < 3; r++) cuts = cuts && ctx.cutY(r, 1) === ctx.cutY(r, 0) + ctx.CUT_DY && ctx.cutY(r, 1) + ctx.CUT_H < ctx.cy(r) + ctx.SCH;
    expect(cuts, "TONE: each layer's HI over LO, right of its dial, inside its field");
    expect(ctx.MET_X > ctx.MET_FX && ctx.MET_X + 2 * ctx.MET_W + ctx.MET_GAP < ctx.MET_FX + ctx.MET_FW && ctx.MET_Y1 < ctx.Y1, "the meter inside its field");
    const tx = texts();
    let centred = true;   // (24a: spaced, letter by letter: the word's middle on its field's)
    ctx.TITLES.forEach((t, c) => {
        const l = tx.filter(x => x[2] === ctx.TITLE_Y && x[1] >= ctx.COL_X[c] && x[1] < ctx.COL_X[c] + ctx.COL_W[c]);
        const e = l[l.length - 1];
        if (l.map(x => x[0]).join("") !== t || Math.abs((l[0][1] + e[1] + W(e)) / 2 - ctx.COL_X[c] - ctx.COL_W[c] / 2) > 1e-6) centred = false;
    });
    expect(centred, "the titles centred on their fields");
    let labels = true;
    for (let i = 0; i < ctx.KN.length; i++) { const e = tx.find(x => x[0] === ctx.KT[i] && Math.abs(x[2] - (ctx.cy(ctx.KR[i]) + ctx.LABEL_DY)) < 1e-6); if (!e) labels = false; }
    expect(labels, "every knob's word on its row's label line (TRANSPOSE too)");
    let fits = true;
    for (let i = 0; i < ctx.KN.length; i++) for (const e of tx.filter(x => x[0] === ctx.KT[i])) if (W(e) > 38) fits = false;
    expect(fits, "every word inside its column");
    sent.length = 0; ctx.onclick(ctx.CUT_X + ctx.CUT_W + ctx.SLOPE_GAP + 3, ctx.fundY() + 4); send("fmute", 1); ctx.onclick(ctx.CUT_X + ctx.CUT_W + ctx.SLOPE_GAP + 3, ctx.fundY() + 4);
    expect(sent.join(", ") === "p fmute 1, p fmute 0", "25a: FUND's M flips its mute (" + sent.join(", ") + ")");
    expect([["mem", 0, "off"], ["mem", 21, "hold"], ["mem", 3.7, "3.7 s"], ["mem", 0.4, "0.40 s"], ["harm", -70, "-inf dB"], ["vfenv", -50, "-50 %"]].every(q => ctx.fmt(q[0], q[1]) === q[2]), "MEMORY reads off, seconds, hold; a level at its foot -inf");
    send("gain", -70); expect(texts().some(x => x[0] === "-inf dB"), "GAIN at its foot reads -inf");
    send("jhc", 2500); send("nlc", 300); expect(texts().some(x => x[0] === "2.5k") && texts().some(x => x[0] === "300") && texts().some(x => x[0] === "20k"), "the cuts read 20k, 2.5k, 300");
    sent.length = 0;
    const sx = ctx.CUT_X + ctx.CUT_W + ctx.SLOPE_GAP + 3;
    ctx.onclick(sx, ctx.cutY(0, 0) + 4); send("hhcs", 1); ctx.onclick(sx, ctx.cutY(0, 0) + 4); send("hhcs", 2); ctx.onclick(sx, ctx.cutY(0, 0) + 4); ctx.onclick(sx, ctx.cutY(2, 1) + 4);
    ctx.onclick(ctx.CUT_X + 5, ctx.cutY(1, 0) + 4); ctx.onclick(ctx.cx(2), ctx.cy(1) + 20);
    expect(sent.join(", ") === "p hhcs 1, p hhcs 2, p hhcs 0, p nlcs 1", "a slope box steps 12 | 24 | 48 (22a); the cut boxes and knobs: the Live controls' (" + sent.join(", ") + ")");
    expect(ctx.W === 294 && ctx.TITLES.join(" ") === "TONE LANES MOTION VELOCITY VOICE OUT" && ctx.COL_X.every((x, c) => c === 0 || Math.abs(x - ctx.COL_X[c - 1] - ctx.COL_W[c - 1] - 1.8) < 1e-6), "25a: 294 wide, the six columns in order, evenly apart");
    process.exit(failures ? 1 : 0);
}
// 24a: the icon strip
const blue = () => { ops.length = 0; ctx.paint(); let n = 0, c = ""; for (const o of ops) { if (o[0] === "set_source_rgba") c = o.slice(1, 4).map(v => Math.round(v * 255)).join(); if ((o[0] === "fill" || o[0] === "stroke") && c === "70,155,197") n++; } return n; };
send("canundo", 0); send("page", 0);
expect(blue() === 0, "a lane's page: no icon blue (its shelf has the bar)");
for (const pg of [1, 2, 3]) { send("page", pg); expect(blue() > 0, `page ${pg}: its icon blue`); }
expect(texts().length === 0, "icons only");
let inBox = true;
for (const o of ops) if (/_to$/.test(o[0]) && (o[1] < 4 || o[1] > ctx.W - 2 || o[2] < 6.4 || o[2] > 162.6)) inBox = false;
expect(inBox, "every icon inside the strip");
send("page", 0); sent.length = 0;
for (const y of ctx.PAGE_Y) ctx.onclick(ctx.ICON_X, y);
ctx.onclick(ctx.ICON_X, ctx.RESET_Y);     // Reset once: armed, nothing yet
const armed = blue() > 0;
for (const t of tasks) t.fire();          // the window ran out
const off = blue() === 0;
ctx.onclick(ctx.ICON_X, ctx.RESET_Y);     // once more: armed again, nothing
ctx.onclick(ctx.ICON_X, ctx.RESET_Y);     // and a second click inside the window: reset
ctx.onclick(ctx.ICON_X, ctx.UNDO_Y);      // Undo
expect(armed && off, "a first click on Reset turns it blue, the window over: grey again");
expect(sent.join(", ") === "p page 3, p page 1, p page 2, p page 4, reset, undo", "clicks: EDIT, FILTER, AMP, PAD, Reset (twice, inside the window), Undo, elsewhere nothing (" + sent.join(", ") + ")");
expect(ctx.UNDO_Y + ctx.BTN_H / 2 <= ctx.RESET_Y - ctx.BTN_H / 2 + 0.3, "Undo and Reset apart");
process.exit(failures ? 1 : 0);
