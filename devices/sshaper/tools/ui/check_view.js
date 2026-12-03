// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.view.js | sshaper.tone.js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const isTone = /tone\.js$/.test(process.argv[2]);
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
for (const name of isTone ? ["harm", "noise", "tilt"] : ["fade", "mode", "order", "count", "back"]) expect(!new RegExp("function\\s+" + name + "\\s*\\(").test(code), `no function named ${name} (Max would call it instead of anything)`);

const ops = [], sent = [];
const mg = { relative_coords: 0, autofill: 0 };
for (const f of ["init", "set_source_rgba", "rectangle", "rectangle_rounded", "fill", "stroke", "set_line_width", "move_to", "line_to",
    "show_text", "select_font_face", "set_font_size", "redraw"]) mg[f] = (...a) => ops.push([f, ...a]);
mg.text_measure = s => [String(s).length * 4.2, 8];
const ctx = { mgraphics: mg, outlet: (...a) => sent.push(a.slice(1).join(" ")), arrayfromargs: a => Array.prototype.slice.call(a), post: () => {}, messagename: "" };
vm.createContext(ctx);
vm.runInContext(src, ctx);
expect(typeof ctx.paint === "function", "loads and has paint()");
if (isTone) {
    let painted = 0;
    for (const v of [-24, 0, 12]) {
        for (const k of ["harm", "noise", "tilt"]) { ctx.messagename = k; ctx.anything(k === "tilt" ? v / 4 : v); }
        ops.length = 0; ctx.paint();
        const shown = ops.filter(o => o[0] === "show_text").length;
        if (shown > 10) painted++;
    }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    process.exit(failures ? 1 : 0);
}
let painted = 0;
for (const back of [0, 1]) for (const mode of [0, 1, 2]) for (const order of [0, 1, 2]) for (const count of [1, 12]) {
    for (const [k, v] of [["mode", mode], ["order", order], ["count", count], ["fade", 40], ["back", back]]) { ctx.messagename = k; ctx.anything(v); }
    ops.length = 0; ctx.paint(); if (ops.length > 10) painted++;
}
expect(painted === 36, `paints every state (${painted} of 36)`);
sent.length = 0;
ctx.onclick(128 + 34 + 10, 22 + 5);
ctx.onclick(290 + 20, 22 + 5);
ctx.onclick(232 + 20, 22 + 5);
ctx.onclick(10, 50);
expect(sent.length === 3 && sent[0] === "p order 1" && sent[1] === "undo" && sent[2] === "reroll",
    "clicks: Down -> p order 1, Undo -> undo, Reroll -> reroll, elsewhere nothing (" + sent.join(", ") + ")");
process.exit(failures ? 1 : 0);
