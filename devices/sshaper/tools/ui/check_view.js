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
const INS = {header: ["page", "order", "mode", "mmode", "tcount", "mcount", "canundo", "note", "eqfo", "eqfr"], tone: ["inh", "noise", "tilt", "mamt"], follow: ["finh", "fnoise", "anchor"]}[kind];
for (const name of INS) expect(!new RegExp("function\\s+" + name + "\\s*\\(").test(code), `no function named ${name} (Max would call it instead of anything)`);

const ops = [], sent = [];
const mg = { relative_coords: 0, autofill: 0 };
for (const f of ["init", "set_source_rgba", "rectangle", "rectangle_rounded", "fill", "stroke", "set_line_width", "move_to", "line_to",
    "show_text", "select_font_face", "set_font_size", "redraw"]) mg[f] = (...a) => ops.push([f, ...a]);
mg.text_measure = s => [String(s).length * 4.2, 8];
const ctx = { mgraphics: mg, outlet: (...a) => sent.push(a.slice(1).join(" ")), arrayfromargs: a => Array.prototype.slice.call(a), post: () => {}, messagename: "" };
vm.createContext(ctx);
vm.runInContext(src, ctx);
expect(typeof ctx.paint === "function", "loads and has paint()");
function send(k, v) { ctx.messagename = k; ctx.anything(v); }
function paints() { ops.length = 0; ctx.paint(); return ops.filter(o => o[0] === "show_text").length; }
if (kind === "tone") {
    let painted = 0;
    for (const v of [-24, 0, 12]) {
        send("inh", v); send("noise", v); send("tilt", v / 2); send("mamt", (v + 24) * 5);
        if (paints() > 10) painted++;
    }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    process.exit(failures ? 1 : 0);
}
if (kind === "follow") {
    let painted = 0;
    for (const v of [5, 60, 100]) { send("finh", v); send("fnoise", v); send("anchor", v); if (paints() > 8) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    send("anchor", 45); ops.length = 0; ctx.paint();
    expect(ops.some(o => o[0] === "show_text" && o[1] === "A2"), "MIDI 45 reads A2");
    sent.length = 0;
    ctx.onclick(20, 98); ctx.ondrag(20, 90, 1); ctx.ondrag(20, 90, 0);
    ctx.onclick(70, 20); ctx.ondrag(70, 0, 1);
    expect(sent.length === 1 && sent[0] === "p anchor 47", "drag the anchor up 8 px -> p anchor 47; elsewhere nothing (" + sent.join(", ") + ")");
    process.exit(failures ? 1 : 0);
}
let painted = 0, total = 0;
for (const page of [0, 1]) for (const mode of [0, 1, 2]) for (const mmode of [0, 1, 2]) for (const n of [0, 1, 4]) for (const can of [0, 1]) {
    send("page", page); send("mode", mode); send("mmode", mmode); send("tcount", n); send("mcount", n); send("canundo", can);
    send("eqfo", n === 4 ? 10 : n * 2); send("eqfr", 0.3);
    total++; if (paints() >= (page ? 3 : 8)) painted++;
}
expect(painted === total, `paints every state (${painted} of ${total})`);
send("page", 1); send("note", 45); send("eqfo", 6.3); ops.length = 0; ctx.paint();
const right = ops.filter(o => o[0] === "show_text").map(o => o[1]).join("|");
expect(/F 8\.7 kHz/.test(right), "EQ page: F 6.3 oct over A2 reads 8.7 kHz (" + right + ")");
send("page", 0);
sent.length = 0;
ctx.onclick(62 + 5, 15);         // EQ tab
ctx.onclick(148 + 24 + 10, 14);  // Dn
ctx.onclick(442 + 14, 14);       // Reroll
ctx.onclick(474 + 14, 14);       // Undo
ctx.onclick(300, 5);             // nothing
expect(sent.join(", ") === "p page 1, p order 1, reroll, undo", "clicks: EQ, Dn, Reroll, Undo, elsewhere nothing (" + sent.join(", ") + ")");
process.exit(failures ? 1 : 0);
