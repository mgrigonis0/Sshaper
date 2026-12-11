// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sshaper.tone.js | sshaper.follow.js | sshaper.adsr.js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = (process.argv[2].match(/sshaper\.(header|follow|tone|adsr|anchor)\.js$/) || [])[1];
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
const INS = {header: ["page", "canundo", "note", "eqfo", "eqfr", "fslope"],
    tone: ["harm", "inh", "noise", "mamt", "rate", "sync", "finh", "fnoise", "anchor", "gain", "drift", "width"], follow: ["eqfol", "fslope", "hps"],
    anchor: ["anchor", "page"], adsr: ["fea", "fed", "feh", "fer", "aa", "ad", "as", "ar", "ha", "hd", "hs", "hr", "ja", "jd", "js", "jr", "na", "nd", "ns", "nr",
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
if (kind === "tone") {
    // 11a (mockup tone_panel_proposal_v3): one row a layer (LEVEL, FOLLOW), MOVEMENT, VOICE; GAIN at the side
    const all = (v) => { send("harm", v); send("inh", v); send("noise", v); send("mamt", (v + 24) * 5); send("rate", 0.35 + (v + 24) / 15);
        send("sync", v + 24); send("finh", v + 30); send("fnoise", v + 30); send("anchor", v + 60); send("gain", v * 2); send("drift", (v + 24) / 3.6); send("width", (v + 24) * 2.7); };
    let painted = 0;
    for (const v of [-24, 0, 12]) { all(v); if (paints() > 30) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    expect(typeof ctx.onclick !== "function" && typeof ctx.ondrag !== "function", "no mouse here: the Live controls over it take every click");
    // every slider: its number and unit centred inside it, at the longest values
    send("harm", -23.5); send("inh", -24); send("noise", -23.5); send("mamt", 200); send("rate", 2.8); send("sync", 70); send("finh", 100); send("fnoise", 100);
    send("drift", 10); send("width", 100);
    const t = texts();
    let inside = true, n = 0;
    for (let i = 0; i < ctx.SLN.length; i++) {
        const x = ctx.SLX[i], y = ctx.SLY[i], w = ctx.SLW[i];
        const mine = t.filter(e => e[2] > y && e[2] < y + ctx.SH && e[1] >= x - 0.01 && e[1] < x + w && e[3] >= 4.5);   // (not HARM.'s "follows the note")
        if (mine.length < 2) { inside = false; continue; }
        n++;
        const a = Math.min(...mine.map(e => e[1])), b = Math.max(...mine.map(e => e[1] + W(e)));
        if (a < x + 1 || b > x + w - 1) { inside = false; console.log("    " + mine.map(e => e[0]).join("") + " " + a.toFixed(1) + ".." + b.toFixed(1) + " in " + x + ".." + (x + w)); }
    }
    expect(inside && n === ctx.SLN.length, `every slider's value and unit inside it (${n} of ${ctx.SLN.length})`);
    // the row words end before the sliders start
    const words = t.filter(e => e[1] < ctx.SX - 1 && Math.abs(e[3] - 5.6) < 1e-9);
    expect(words.length > 0 && words.every(e => e[1] + W(e) <= ctx.SX - 1), "the row words end before the sliders (" + words.map(e => e[0]).join("") + ")");
    // the rows use the box (RULEBOOK): the first header at the top, the last row on GAIN's track's bottom
    expect(Math.abs(ctx.HEAD_Y[0] - 4) < 1e-9 && Math.abs(ctx.ROW_Y[6] + ctx.SH - ctx.GY1) < 0.01 && Math.abs(ctx.ROW_Y[0] - ctx.GY0) < 1e-9,
        "the rows fill the box: GAIN's track runs from the first row's top to the last row's bottom");
    send("anchor", 45); send("gain", -70);
    let s = texts().map(x => x[0]);
    expect(s.indexOf("A2") >= 0 && s.indexOf("-inf") >= 0, "MIDI 45 reads A2; GAIN at -70 reads -inf");
    send("gain", 0); send("rate", 1);
    s = texts().map(x => x[0]);
    expect(s.indexOf("0.0") >= 0 && s.indexOf("1.00") >= 0 && s.indexOf("x") >= 0, "GAIN 0 dB reads 0.0; SPEED (08b: a rate) 1.00x");
    expect(["HARM.", "INHARM.", "NOISE", "DEPTH", "SPEED", "SYNC", "SPREAD"].every(w => s.join("").indexOf(w) >= 0) && s.indexOf("TILT") < 0,
        "the rows' words, and no TILT");
    process.exit(failures ? 1 : 0);
}
if (kind === "follow") {
    let painted = 0;
    for (const v of [0, 60, 100]) { send("eqfol", v); send("fslope", v > 50 ? 1 : 0); send("hps", v > 50 ? 0 : 1); if (paints() > 8) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    send("fslope", 0); send("hps", 0);
    sent.length = 0;
    ctx.onclick(52, 55);        // LP 24
    send("fslope", 1);          // (Live echoes the parameter)
    ctx.onclick(52, 55);        // 24 again: nothing
    ctx.onclick(28, 55);        // LP 12
    ctx.onclick(52, 71);        // (11a) HP 24
    ctx.onclick(30, 18);        // (the EQ FOLLOW slider: the Live slider's) nothing
    expect(sent.join(", ") === "p fslope 1, p fslope 0, p hps 1", "SLOPE: LP 24, 24 again, 12, HP 24; elsewhere nothing (" + sent.join(", ") + ")");
    const s = texts().map(x => x[0]);
    expect(s.indexOf("LP") >= 0 && s.indexOf("HP") >= 0, "the two rows are named LP and HP");
    process.exit(failures ? 1 : 0);
}
if (kind === "anchor") {   // 08b: click ANCHOR, the menu opens; an octave, then a note: set, closed
    send("anchor", 45);
    ctx.bang();
    expect(sent.join(", ") === "script show sh_amenu", "a click on ANCHOR shows the menu (" + sent.join(", ") + ")");
    const s = texts().map(x => x[0]);
    expect(["1", "2", "3", "4", "5"].every(o => s.indexOf(o) >= 0) && ["C", "C#", "A", "B"].every(n => s.indexOf(n) >= 0) && s.indexOf("OCTAVE") >= 0 && s.indexOf("NOTE") >= 0,
        "OCTAVE 1..5 and the 12 notes, labelled (" + s.join(" | ") + ")");
    sent.length = 0;
    const bw = (94 - 4) / 5;
    ctx.onclick(2 + 3 * bw + 5, 14);                   // octave 4
    expect(sent.length === 0, "an octave: nothing set yet, the menu stays");
    ctx.onclick(2 + 1 * 15 + 5, 31 + 10 + 5);           // the second row's second note: G
    expect(sent.join(", ") === "p anchor 67, script hide sh_amenu", "then G: G4 (67) is set and the menu closes (" + sent.join(", ") + ")");
    sent.length = 0; ctx.bang(); send("page", 1);
    expect(sent.join(", ") === "script show sh_amenu, script hide sh_amenu", "a page change closes it (" + sent.join(", ") + ")");
    sent.length = 0; ctx.bang(); ctx.bang();
    expect(sent.join(", ") === "script show sh_amenu, script hide sh_amenu", "a second click on ANCHOR closes it");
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
    expect(ctx.btnX(0, 0, 1) + ctx.BTN_W <= ctx.boxX(5, 117, 0) + ctx.boxW(117) + 1e-9 && ctx.boxX(5, 117, 0) + ctx.CUT_BW < ctx.btnX(0, 0, 0),
        "a cut's box, then its two buttons, ending on the column's right edge");
    process.exit(failures ? 1 : 0);
}
let painted = 0, total = 0;
for (const page of [0, 1, 2]) for (const can of [0, 1]) for (const fo of [0, 4, 10]) {
    send("page", page); send("canundo", can); send("eqfo", fo); send("eqfr", 0.3);
    total++; if (paints() >= 5) painted++;
}
expect(painted === total, `paints every state (${painted} of ${total})`);
send("page", 0);
let s0 = texts().map(x => x[0]).join("");
send("page", 1); send("note", 45); send("eqfo", 6.3); send("fslope", 1);
const right = texts().map(x => x[0]).join("|");
expect(/F 8\.7 kHz/.test(right) && /24 dB/.test(right) && !/GAIN/.test(right.replace(/\|/g, "")) && !/GAIN/.test(s0),
    "FILTER page: F 6.3 oct over A2 reads 8.7 kHz, 24 dB; no GAIN word in the header (08b: the TONE view draws it) (" + right + ")");
send("page", 0);
sent.length = 0;
ctx.onclick(77 + 22, 15);        // FILTER tab
ctx.onclick(124 + 16, 15);       // AMP tab
ctx.onclick(453 + 26, 14);       // Reset once: armed, nothing yet
const armed = texts().some(x => x[0] === "Again");
for (const t of tasks) t.fire();  // the window ran out
ctx.onclick(453 + 26, 14);       // once more: armed again, nothing
ctx.onclick(453 + 26, 14);       // and a second click inside the window: reset
ctx.onclick(398 + 26, 14);       // Undo
ctx.onclick(300, 5);             // nothing
expect(armed, "a first click on Reset shows Again");
expect(sent.join(", ") === "p page 1, p page 2, reset, undo", "clicks: FILTER, AMP, Reset (twice, inside the window), Undo, elsewhere nothing (" + sent.join(", ") + ")");
process.exit(failures ? 1 : 0);
