// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sshaper.tone.js | sshaper.follow.js | sshaper.adsr.js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = (process.argv[2].match(/sshaper\.(header|follow|tone|adsr)\.js$/) || [])[1];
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
    tone: ["inh", "noise", "tilt", "mamt", "rate", "sync", "finh", "fnoise", "anchor", "gain"], follow: ["eqfol", "fslope"],
    adsr: ["fea", "fed", "feh", "fer", "aa", "ad", "as", "ar", "ha", "hd", "hs", "hr", "ja", "jd", "js", "jr", "na", "nd", "ns", "nr"]}[kind];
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
    let painted = 0;
    for (const v of [-24, 0, 12]) {
        send("inh", v); send("noise", v); send("tilt", v / 2); send("mamt", (v + 24) * 5); send("rate", 0.35 + (v + 24) / 15);
        send("sync", v + 24); send("finh", v + 30); send("fnoise", v + 30); send("anchor", v + 60); send("gain", v * 2);
        if (paints() > 30) painted++;
    }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    expect(typeof ctx.onclick !== "function" && typeof ctx.ondrag !== "function", "no mouse here: the Live controls over it take every click");
    // every slider: its word ends before its value starts (the longest values)
    send("inh", -24); send("noise", -23.5); send("tilt", -11.5); send("mamt", 200); send("rate", 2.8); send("sync", 70); send("finh", 100); send("fnoise", 100);
    const t = texts(), SX = 6, SW = 86;
    const vals = t.filter(x => /( dB| dB\/oct| s| %|\dx)$/.test(x[0]) && x[1] > SX + 20 && x[1] < SX + SW);
    let clear = vals.length === 8;
    for (const v of vals) {
        const words = t.filter(x => Math.abs(x[2] - v[2]) < 0.01 && x[1] < v[1] && /^[A-Z]$/.test(x[0]));   // (spaced: letter by letter)
        const end = Math.max(...words.map(x => x[1] + W(x)));
        if (!(end < v[1] - 2 && v[1] + W(v) <= SX + SW - 3)) clear = false;
    }
    expect(clear, "every slider's word ends before its value, the value inside the slider (" + vals.map(v => v[0]).join(" | ") + ")");
    send("anchor", 45); send("gain", -70);
    let s = texts().map(x => x[0]);
    expect(s.indexOf("A2") >= 0 && s.indexOf("-inf") >= 0, "MIDI 45 reads A2; GAIN at -70 reads -inf");
    send("gain", 0); send("rate", 1);
    s = texts().map(x => x[0]);
    expect(s.indexOf("0.0") >= 0 && s.indexOf("1.00x") >= 0, "GAIN 0 dB reads 0.0; SPEED (08b: a rate) 1.00x");
    process.exit(failures ? 1 : 0);
}
if (kind === "follow") {
    let painted = 0;
    for (const v of [0, 60, 100]) { send("eqfol", v); send("fslope", v > 50 ? 1 : 0); if (paints() > 8) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    send("fslope", 0);
    sent.length = 0;
    ctx.onclick(38 + 14, 55);   // 24
    send("fslope", 1);          // (Live echoes the parameter)
    ctx.onclick(38 + 14, 55);   // 24 again: nothing
    ctx.onclick(8 + 14, 55);    // 12
    ctx.onclick(30, 18);        // (the EQ FOLLOW slider: the Live slider's) nothing
    expect(sent.join(", ") === "p fslope 1, p fslope 0", "SLOPE: 24, 24 again, 12; elsewhere nothing (" + sent.join(", ") + ")");
    process.exit(failures ? 1 : 0);
}
if (kind === "adsr") {
    expect(typeof ctx.onclick !== "function", "no mouse here: the Live number boxes over it take every click");
    mg.size = [138, 34];
    let t = texts(), s = t.map(x => x[0]);
    expect(["A", "D", "S", "R"].every(l => s.filter(x => x === l).length === 1) && ["5 ms", "600 ms", "85 %", "200 ms"].every(v => s.indexOf(v) >= 0),
        "FILTER: one envelope's A D S R, its values (" + s.join(" | ") + ")");
    send("fea", 1500); send("feh", 1);
    s = texts().map(x => x[0]);
    expect(s.indexOf("1.50 s") >= 0 && s.indexOf("100 %") >= 0, "1500 ms reads 1.50 s; the FILTER sustain in %");
    mg.size = [510, 34];
    send("as", -6); send("ns", -60); send("hr", 10000);
    t = texts(); s = t.map(x => x[0]);
    expect(s.filter(x => x === "A").length === 4 && s.filter(x => x === "R").length === 4, "AMP: four envelopes' A D S R");
    expect(s.indexOf("-6.0 dB") >= 0 && s.indexOf("off") >= 0 && s.indexOf("10.00 s") >= 0, "sustains in dB, -60 reads off; 10 s (" + s.join(" | ") + ")");
    // each value ends inside its box and after its letter
    const bw = (117 - 8 - 3) / 2;
    let fits = true;
    for (const v of t.filter(x => x[0].length > 1)) {
        const l = t.filter(x => x[0].length === 1 && Math.abs(x[2] - v[2]) < 0.01 && x[1] < v[1]).sort((a, b) => b[1] - a[1])[0];
        if (!l || l[1] + W(l) > v[1] - 2 || v[1] + W(v) > l[1] - 3 + bw - 2) fits = false;
    }
    expect(fits, "every value inside its box, clear of its letter");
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
