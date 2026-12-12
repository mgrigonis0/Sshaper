// Render a jsui view to SVG (12b: to look at a page as Live will show it, with the C++ displays' own SVGs from
// display_test). Fonts are stand-ins; shapes and places are the view's.
//   node render_view.js <view.js> <out.svg> [message value ...]   e.g. "focus 0" "tpos 40"
"use strict";
const fs = require("fs");
const vm = require("vm");
const [file, outFile, ...msgs] = process.argv.slice(2);
const src = fs.readFileSync(file, "utf8");
let svg = "", path = "", col = "#000", alpha = 1, lw = 1, font = 7, face = "Inter", at = [0, 0];
const rgb = (r, g, b) => "#" + [r, g, b].map(v => Math.round(v * 255).toString(16).padStart(2, "0")).join("");
const mg = {
    relative_coords: 0, autofill: 0, size: [100, 100], init() {}, redraw() {},
    set_source_rgba(r, g, b, a) { col = rgb(r, g, b); alpha = a === undefined ? 1 : a; },
    set_line_width(w) { lw = w; },
    new_path() { path = ""; }, close_path() { path += "Z "; },
    move_to(x, y) { path += `M${x},${y} `; at = [x, y]; }, line_to(x, y) { path += `L${x},${y} `; },
    rectangle(x, y, w, h) { path += `M${x},${y} h${w} v${h} h${-w}Z `; },
    rectangle_rounded(x, y, w, h) { path += `M${x},${y} h${w} v${h} h${-w}Z `; },
    arc(cx, cy, r, a0, a1) {
        const n = 32;
        for (let i = 0; i <= n; i++) { const a = a0 + (a1 - a0) * i / n, x = cx + r * Math.cos(a), y = cy + r * Math.sin(a); path += (i === 0 && !path ? "M" : "L") + `${x},${y} `; }
    },
    fill() { svg += `<path d="${path}" fill="${col}" fill-opacity="${alpha}"/>\n`; path = ""; },
    stroke() { svg += `<path d="${path}" fill="none" stroke="${col}" stroke-opacity="${alpha}" stroke-width="${lw}"/>\n`; path = ""; },
    select_font_face(f) { face = /Menlo/.test(f) ? "DejaVu Sans Mono" : "Inter"; }, set_font_size(z) { font = z; },
    text_measure(s) { return [String(s).length * font * (face === "Inter" ? 0.55 : 0.6), font]; },
    show_text(s) { svg += `<text x="${at[0]}" y="${at[1]}" font-family="${face}" font-size="${font}" fill="${col}" fill-opacity="${alpha}">${String(s)}</text>\n`; path = ""; }
};
const ctx = { mgraphics: mg, outlet() {}, arrayfromargs: a => Array.prototype.slice.call(a), post() {}, messagename: "", Task: function () { this.schedule = () => {}; this.cancel = () => {}; } };
vm.createContext(ctx);
vm.runInContext(src, ctx);
for (let i = 0; i + 1 < msgs.length + 1; i++) {
    const [m, v] = msgs[i].split(" ");
    ctx.messagename = m; ctx.anything(+v);
}
ctx.paint();
const W = ctx.W, H = ctx.H;
fs.writeFileSync(outFile, `<svg xmlns="http://www.w3.org/2000/svg" width="${W}" height="${H}" viewBox="0 0 ${W} ${H}">\n${svg}</svg>\n`);
