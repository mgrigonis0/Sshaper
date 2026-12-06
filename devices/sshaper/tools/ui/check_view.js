// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sshaper.tone.js | sshaper.follow.js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = /header\.js$/.test(process.argv[2]) ? "header" : (/follow\.js$/.test(process.argv[2]) ? "follow" : "tone");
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
const INS = {header: ["page", "order", "mode", "mmode", "tcount", "mcount", "canundo", "note", "eqfo", "eqfr", "fslope"],
    tone: ["inh", "noise", "tilt", "mamt", "finh", "fnoise", "anchor"], follow: ["eqfol", "fslope"]}[kind];
for (const name of INS) expect(!new RegExp("function\\s+" + name + "\\s*\\(").test(code), `no function named ${name} (Max would call it instead of anything)`);

const ops = [], sent = [];
const mg = { relative_coords: 0, autofill: 0 };
for (const f of ["init", "set_source_rgba", "rectangle", "rectangle_rounded", "fill", "stroke", "set_line_width", "move_to", "line_to", "arc",
    "show_text", "select_font_face", "set_font_size", "redraw"]) mg[f] = (...a) => ops.push([f, ...a]);
mg.text_measure = s => [String(s).length * 4.2, 8];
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
if (kind === "tone") {
    let painted = 0;
    for (const v of [-24, 0, 12]) {
        send("inh", v); send("noise", v); send("tilt", v / 2); send("mamt", (v + 24) * 5);
        send("finh", v + 30); send("fnoise", v + 30); send("anchor", v + 60);
        if (paints() > 16) painted++;
    }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    // the TILT value stays clear of the anchor box at x 70 (Menlo 6: 0.6 em a character)
    send("tilt", -12); ops.length = 0; ctx.paint();
    const tilt = ops.filter(o => o[0] === "show_text" && /dB\/oct/.test(o[1]))[0];
    expect(tilt && 31 + tilt[1].length * 3.6 < 66, "the tilt's value ends before the FOLLOW divider at x 66 (" + (tilt && tilt[1]) + ")");
    // 06b: the FOLLOW knobs are drawn here; their values sit right of them, never under them, inside the box
    send("finh", 100); send("fnoise", 60); ops.length = 0; ctx.paint();
    let at = null; const vals = [];
    for (const o of ops) { if (o[0] === "move_to") at = [o[1], o[2]]; if (o[0] === "show_text" && / %$/.test(o[1]) && at) vals.push([o[1], at[0], at[1]]); }
    const fol = vals.filter(v => v[0] === "100 %" || v[0] === "60 %");
    expect(fol.length === 2 && fol.every(v => v[1] >= 79 + 6.2 + 2 && v[1] + v[0].length * 3.9 <= 110), "the FOLLOW values sit right of their knobs, inside the box (" + JSON.stringify(fol) + ")");
    send("anchor", 45); ops.length = 0; ctx.paint();
    expect(ops.some(o => o[0] === "show_text" && o[1] === "A2"), "MIDI 45 reads A2");
    sent.length = 0;
    ctx.onclick(80, 95); ctx.ondrag(80, 87, 1); ctx.ondrag(80, 87, 0);
    ctx.onclick(20, 20); ctx.ondrag(20, 0, 1);
    ctx.onclick(79, 59); ctx.ondrag(79, 49, 1); ctx.ondrag(79, 49, 0);
    ctx.ondblclick(79, 29);
    expect(sent.join(", ") === "p anchor 47, p fnoise 70, p finh 100", "anchor up 8 px -> 47; the noise FOLLOW knob up 10 px -> 70; double-click INH's -> 100; elsewhere nothing (" + sent.join(", ") + ")");
    process.exit(failures ? 1 : 0);
}
if (kind === "follow") {
    let painted = 0;
    for (const v of [0, 60, 100]) { send("eqfol", v); send("fslope", v > 50 ? 1 : 0); if (paints() > 8) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    send("fslope", 0);
    sent.length = 0;
    ctx.onclick(35 + 11, 92);   // 24
    ctx.onclick(35 + 11, 92);   // 24 again: nothing
    ctx.onclick(12 + 11, 92);   // 12
    ctx.onclick(60, 20);        // nothing
    expect(sent.join(", ") === "p fslope 1, p fslope 0", "SLOPE: 24, 24 again, 12; elsewhere nothing (" + sent.join(", ") + ")");
    process.exit(failures ? 1 : 0);
}
let painted = 0, total = 0;
for (const page of [0, 1]) for (const mode of [0, 1, 2]) for (const mmode of [0, 1, 2]) for (const n of [0, 1, 4]) for (const can of [0, 1]) {
    send("page", page); send("mode", mode); send("mmode", mmode); send("tcount", n); send("mcount", n); send("canundo", can);
    send("eqfo", n === 4 ? 10 : n * 2); send("eqfr", 0.3);
    total++; if (paints() >= (page ? 3 : 8)) painted++;
}
expect(painted === total, `paints every state (${painted} of ${total})`);
send("page", 1); send("note", 45); send("eqfo", 6.3); send("fslope", 1); ops.length = 0; ctx.paint();
const right = ops.filter(o => o[0] === "show_text").map(o => o[1]).join("|");
expect(/F 8\.7 kHz/.test(right) && /24 dB/.test(right), "SHAPE page: F 6.3 oct over A2 reads 8.7 kHz, 24 dB (" + right + ")");
send("page", 0);
sent.length = 0;
ctx.onclick(58 + 20, 15);        // SHAPE tab
ctx.onclick(142 + 24 + 12, 14);  // Dn
ctx.onclick(408 + 14, 14);       // Reset once: armed, nothing yet
ops.length = 0; ctx.paint();
const armed = ops.some(o => o[0] === "show_text" && o[1] === "Again");
for (const t of tasks) t.fire();  // the window ran out
ctx.onclick(408 + 14, 14);       // once more: armed again, nothing
ctx.onclick(408 + 14, 14);       // and a second click inside the window: reset
ctx.onclick(440 + 14, 14);       // Undo
ctx.onclick(300, 5);             // nothing
expect(armed, "a first click on Reset shows Again");
expect(sent.join(", ") === "p page 1, p order 1, reset, undo", "clicks: SHAPE, Dn, Reset (twice, inside the window), Undo, elsewhere nothing (" + sent.join(", ") + ")");
process.exit(failures ? 1 : 0);
