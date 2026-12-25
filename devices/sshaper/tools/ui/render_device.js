// Render the whole device as Live will show it, one page at a time (15c, the redesign: RULEBOOK "render the page as
// the user will see it, with every Live control drawn in its place"). It reads the generated Sshaper.maxpat, shows the
// page's boxes as its [thispatcher] script does, paints each jsui view (fonts are stand-ins; shapes and places are the
// views'), puts in the C++ displays' own SVGs from display_test, and draws what Live draws itself (the menus' values,
// the A / D / S / R numbers, the meters). The see-through controls draw nothing.
//   node render_device.js <Sshaper.maxpat> <display_test's out dir> <out.svg> <page 0..4> [view message ...]
//   e.g. node render_device.js Sshaper/Sshaper.maxpat /tmp/dto /tmp/page0.svg 0 "list:pick 3"
"use strict";
const WID = JSON.parse(require("fs").readFileSync(require("path").join(__dirname, "font_widths.json"), "utf8"));   // (each letter's width in the stand-in fonts, em)
const fs = require("fs");
const path = require("path");
const vm = require("vm");
const [patFile, dispDir, outFile, pageArg, ...extra] = process.argv.slice(2);
const page = +pageArg;
const pat = JSON.parse(fs.readFileSync(patFile, "utf8")).patcher;
const boxes = pat.boxes.map(b => b.box);
const byVar = {};
for (const b of boxes) if (b.varname) byVar[b.varname] = b;
const hidden = {};
for (const b of boxes) if (b.presentation_rect) hidden[b.varname || b.id] = !!b.hidden;
const rectOf = {};   // (15d) a box's size set by its page ("script sendbox <v> presentation_rect x y w h")
for (const b of boxes) if (b.presentation_rect) rectOf[b.varname || b.id] = b.presentation_rect;
function script(words) {
    if (words[0] === "script" && (words[1] === "show" || words[1] === "hide")) hidden[words[2]] = words[1] === "hide";
    if (words[0] === "script" && words[1] === "sendbox" && words[3] === "presentation_rect") rectOf[words[2]] = words.slice(4, 8).map(Number);
}
// the page's own message ("script show a, script hide b, ...")
const pageMsg = boxes.filter(b => b.maxclass === "message" && /^script show /.test(b.text || "")).find(b => {
    const shows = b.text.split(", ").filter(t => t.startsWith("script show ")).map(t => t.slice(12));
    return shows.indexOf(["sh_show", "sh_follow", "sh_amp", "sh_edit", "sh_pad"][page]) >= 0;
});
for (const t of pageMsg.text.split(", ")) script(t.split(" "));
const initial = {};   // each parameter's initial value, by its message name (the [prepend <name>] under it)
const lines = pat.lines.map(l => l.patchline);
for (const b of boxes) {
    const v = b.saved_attribute_attributes && b.saved_attribute_attributes.valueof;
    if (!v || b.parameter_enable !== 1 || !v.parameter_initial) continue;
    const l = lines.find(x => x.source[0] === b.id && x.source[1] === 0);
    const pre = l && boxes.find(x => x.id === l.destination[0]);
    if (pre && /^prepend /.test(pre.text)) initial[pre.text.slice(8)] = { v: v.parameter_initial[0], enum: v.parameter_enum, box: b };
}
const msgsFor = {};   // "view:message value" from the command line, by the view's file name
for (const e of extra) { const [v, m] = e.split(":"); (msgsFor[v] = msgsFor[v] || []).push(m.split(" ")); }

const rgb = (r, g, b) => "#" + [r, g, b].map(v => Math.round(v * 255).toString(16).padStart(2, "0")).join("");
function paintJs(file, size) {
    const src = fs.readFileSync(path.join(path.dirname(patFile), file), "utf8");
    let svg = "", p = "", col = "#000", alpha = 1, lw = 1, font = 7, face = "Inter", at = [0, 0];
    const mg = {
        relative_coords: 0, autofill: 0, size: size, init() {}, redraw() {},
        set_source_rgba(r, g, b, a) { col = rgb(r, g, b); alpha = a === undefined ? 1 : a; },
        set_line_width(w) { lw = w; }, new_path() { p = ""; }, close_path() { p += "Z "; },
        move_to(x, y) { p += `M${x},${y} `; at = [x, y]; }, line_to(x, y) { p += `L${x},${y} `; },
        rectangle(x, y, w, h) { p += `M${x},${y} h${w} v${h} h${-w}Z `; }, rectangle_rounded(x, y, w, h) { p += `M${x},${y} h${w} v${h} h${-w}Z `; },
        arc(cx, cy, r, a0, a1) { for (let i = 0; i <= 32; i++) { const a = a0 + (a1 - a0) * i / 32; p += (i === 0 && !p ? "M" : "L") + `${cx + r * Math.cos(a)},${cy + r * Math.sin(a)} `; } },
        fill() { svg += `<path d="${p}" fill="${col}" fill-opacity="${alpha}"/>\n`; p = ""; },
        stroke() { svg += `<path d="${p}" fill="none" stroke="${col}" stroke-opacity="${alpha}" stroke-width="${lw}" stroke-linecap="round"/>\n`; p = ""; },
        select_font_face(f) { face = /Menlo/.test(f) ? "DejaVu Sans Mono" : "Inter"; font_w = /Bold/.test(f) ? 700 : /Semibold/.test(f) ? 600 : 500; },
        set_font_size(z) { font = z; },
        text_measure(s) { let w = 0; for (const ch of String(s)) w += (WID[face + (face === "Inter" ? font_w : 500)][ch] || 0.6) * font; return [w, font]; },
        show_text(s) { svg += `<text x="${at[0]}" y="${at[1]}" font-family="${face}" font-weight="${font_w}" font-size="${font}" style="font-kerning:none" fill="${col}" fill-opacity="${alpha}">${String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;")}</text>\n`; p = ""; }
    };
    let font_w = 500;
    const outs = [];
    const ctx = { mgraphics: mg, outlet: (...a) => outs.push(a), arrayfromargs: a => Array.prototype.slice.call(a), post() {}, messagename: "",
        Task: function () { this.schedule = () => {}; this.cancel = () => {}; } };
    vm.createContext(ctx);
    vm.runInContext(src, ctx);
    const send = (m, args) => { ctx.messagename = m; if (typeof ctx[m] === "function" && m !== "paint") ctx[m](...args); else ctx.anything(...args); };
    for (const k of Object.keys(initial)) send(k, [initial[k].v]);
    send("page", [page]);
    for (const [m, ...a] of msgsFor[file.replace(/^sshaper\.|\.js$/g, "")] || []) send(m, a.map(Number));
    ctx.paint();
    for (const o of outs) if (o[1] === "script") script(o.slice(1));
    return svg;
}
function displaySvg(name) {
    const s = fs.readFileSync(path.join(dispDir, name), "utf8");
    return s.replace(/^[\s\S]*?<svg[^>]*>/, "").replace(/<\/svg>\s*$/, "");
}
const DISPLAY = { "sshaper.show": () => "display_spectrum.svg", "sshaper.line": () => "display_solo.svg",
    "sshaper.eq": b => ["display_eq.svg", "display_fenv.svg", "display_amp.svg"][b.kind] };
// the jsuis first (their scripts show the list's controls), then everything in the patcher's order
const parts = {};
for (const b of boxes) if (b.maxclass === "jsui" && b.presentation_rect) parts[b.id] = paintJs(b.filename, rectOf[b.varname || b.id].slice(2));
let out = "";
const fmt = (v, b) => {
    const a = b.saved_attribute_attributes.valueof;
    if (a.parameter_enum) return a.parameter_enum[Math.round(v)];
    if (a.parameter_units) return a.parameter_units.replace(/%\.(\d)f/, (m, d) => (+v).toFixed(+d));
    return String(v);
};
for (const b of boxes) {
    const r = b.presentation_rect;
    if (!r || hidden[b.varname || b.id]) continue;
    const [x, y, w, h] = rectOf[b.varname || b.id];
    if (parts[b.id] !== undefined) { out += `<svg x="${x}" y="${y}" width="${w}" height="${h}" overflow="hidden">${parts[b.id]}</svg>\n`; continue; }
    if (DISPLAY[b.maxclass]) { out += `<svg x="${x}" y="${y}" width="${w}" height="${h}" overflow="hidden">${displaySvg(DISPLAY[b.maxclass](b))}</svg>\n`; continue; }
    if (b.maxclass === "live.meter~") { out += `<rect x="${x}" y="${y}" width="${w}" height="${h}" fill="#100f11"/><rect x="${x}" y="${y + h * 0.45}" width="${w}" height="${h * 0.55}" fill="#469bc5"/>\n`; continue; }
    const name = Object.keys(initial).find(k => initial[k].box === b);
    if (b.maxclass === "live.menu" && name && !(b.textcolor && b.textcolor[3] === 0)) {   // (22a: a see-through menu: the view draws the value)
        const mf = /Menlo/.test(b.fontname || "") ? "DejaVu Sans Mono" : "Inter", mz = b.fontsize || 6;
        out += `<text x="${x + 2}" y="${y + h / 2 + mz * 0.36}" font-family="${mf}" font-weight="500" font-size="${mz}" fill="#efeeef">${fmt(initial[name].v, b)}</text>`;
        out += `<path d="M${x + w - 7},${y + h / 2 - 1} h4 l-2,2.5Z" fill="#8a8b8c"/>\n`;
    }
    if (b.maxclass === "live.numbox" && name && !(b.textcolor && b.textcolor[3] === 0)) out += `<text x="${x + w - 2}" y="${y + h / 2 + 2.2}" text-anchor="end" font-family="DejaVu Sans Mono" font-size="6" fill="#efeeef">${fmt(initial[name].v, b)}</text>\n`;
}
const W = pat.devicewidth;
fs.writeFileSync(outFile, `<svg xmlns="http://www.w3.org/2000/svg" width="${W}" height="169" viewBox="0 0 ${W} 169">\n<rect width="${W}" height="169" fill="#19181a"/>\n${out}</svg>\n`);
