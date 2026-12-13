// Offline check of the jsui view (Node; Tshaper's check_view.js, cut down): ES5 only (Max 8's JS engine), plain
// ASCII, loads, paints every state, answers clicks with the right messages.
//   node check_view.js <sshaper.header.js | sshaper.tone.js | sshaper.follow.js | sshaper.adsr.js>
"use strict";
const fs = require("fs");
const vm = require("vm");

const src = fs.readFileSync(process.argv[2], "utf8");
const kind = (process.argv[2].match(/sshaper\.(header|follow|tone|adsr|anchor|lanes|rcol|random)\.js$/) || [])[1];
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
    tone: ["harm", "inh", "noise", "mamt", "rate", "sync", "finh", "fnoise", "anchor", "gain", "drift", "width", "shim", "pitch"], follow: ["eqfol", "fslope", "hps"],
    anchor: ["anchor", "page"], lanes: ["mode", "mmode", "amode", "order", "morder", "aorder", "page", "focus", "pick", "hidden"],
    random: ["rcommit", "raction", "page"],
    rcol: ["mode", "mmode", "amode", "rvmode", "vwmode", "svmode", "tpos", "mpos", "apos", "rvpos", "vwpos", "svpos", "fade", "page", "focus", "hidden"],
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
if (kind === "tone") {
    // 11b (mockup sequence_page_11b_v2): two columns of one slider a row, the name inside on the left, the value on the
    // right; GAIN the last row under both
    const all = (v) => { send("harm", v); send("inh", v); send("noise", v); send("mamt", (v + 24) * 5); send("rate", 0.35 + (v + 24) / 15);
        send("sync", v + 24); send("finh", v + 30); send("fnoise", v + 30); send("anchor", v + 60); send("gain", v * 2); send("drift", (v + 24) / 3.6); send("width", (v + 24) * 2.7); send("shim", (v + 24) / 1.44); send("pitch", v * 2); };
    let painted = 0;
    for (const v of [-24, 0, 12]) { all(v); if (paints() > 30) painted++; }
    expect(painted === 3, `paints every state (${painted} of 3)`);
    expect(typeof ctx.onclick !== "function" && typeof ctx.ondrag !== "function", "no mouse here: the Live controls over it take every click");
    // every slider: its name at the left and its number and unit at the right, inside it and apart, at the longest values
    send("harm", -23.5); send("inh", -24); send("noise", -23.5); send("mamt", 200); send("rate", 2.8); send("sync", 70); send("finh", 100); send("fnoise", 100);
    send("drift", 50); send("width", 100); send("gain", -70); send("shim", 50); send("pitch", -48);
    const t = texts();
    let inside = true, n = 0;
    for (let i = 0; i < ctx.SLN.length; i++) {
        const x = ctx.SLX[i], y = ctx.SLY[i], w = ctx.SLW[i];
        const mine = t.filter(e => e[2] > y && e[2] < y + ctx.SH && e[1] >= x - 0.01 && e[1] < x + w).sort((a, b) => a[1] - b[1]);
        if (mine.length < 3 || mine[0][0] !== ctx.SLT[i]) { inside = false; continue; }
        n++;
        const a = mine[0][1], nameEnd = mine[0][1] + W(mine[0]), num = mine[1][1], b = Math.max(...mine.map(e => e[1] + W(e)));
        if (a < x + 1 || b > x + w - 1 || nameEnd > num) { /* (the mock measures 0.6 em a character, wider than the fonts) */ inside = false; console.log("    " + mine.map(e => e[0]).join("|") + " " + a.toFixed(1) + ".." + b.toFixed(1) + " in " + x + ".." + (x + w)); }
    }
    expect(inside && n === ctx.SLN.length, `every slider's name and value inside it, apart (${n} of ${ctx.SLN.length})`);
    // the rows use the box (RULEBOOK): the first header at the top, the last row 5.6 over the panel's end; the columns'
    // rows on the same lines; no two sliders in a row closer than 9 px
    const bottom = Math.max(...ctx.SLY.map((y, i) => y + ctx.SH));
    let apart = true;
    for (let i = 0; i < ctx.SLN.length; i++) for (let j = i + 1; j < ctx.SLN.length; j++)
        if (ctx.SLY[i] === ctx.SLY[j] && Math.abs(ctx.SLX[i] - ctx.SLX[j]) < Math.min(ctx.SLW[i], ctx.SLW[j]) + 9) apart = false;
    expect(Math.abs(ctx.ROW_Y[0]) < 1e-9 && Math.abs(bottom - 133) < 0.01 && apart,
        "12d: the rows from the lanes' wells' top (0) to their bottom (133), side by side at least 9 px apart");
    send("anchor", 45); send("gain", -70);
    let s = texts().map(x => x[0]);
    expect(s.indexOf("A2") >= 0 && s.indexOf("-inf") >= 0, "MIDI 45 reads A2; GAIN at -70 reads -inf");
    send("gain", 0); send("rate", 1);
    s = texts().map(x => x[0]);
    expect(s.indexOf("0.0") >= 0 && s.indexOf("1.0") >= 0 && s.indexOf("x") >= 0, "GAIN 0 dB reads 0.0; SPEED (08b: a rate) 1.0x (12f: one decimal)");
    // 12f: every row's number ends on one line (its units after it), one decimal; the titles spaced alike
    const nums = texts().filter(e => /^-?[\d.]+$|^-inf$|^[A-G]#?-?\d$/.test(e[0]) && e[3] === 6.4);
    const ends = {};
    for (const e of nums) { const k = e[1] < 70 ? "L" : "R"; (ends[k] = ends[k] || []).push(e[1] + W(e)); }
    expect(Object.values(ends).every(a => a.length >= 3 && a.every(x => Math.abs(x - a[0]) < 1e-6)) && nums.every(e => !/^\d+$/.test(e[0])),
        "12f: each column's numbers end on one line, with one decimal (" + Object.keys(ends).map(k => k + " " + ends[k].length).join(", ") + ")");
    const gap2 = ctx.ROW_Y[3] - (ctx.HEAD_Y[1] + 2), gap1 = ctx.ROW_Y[0] - (ctx.HEAD_Y[0] + 2), above2 = ctx.HEAD_Y[1] - 8 - (ctx.ROW_Y[2] + ctx.SH);
    expect(Math.abs(gap2 - gap1) < 1e-9 && Math.abs(above2 - 7) < 1e-9, "12f: FOLLOW and VOICE spaced as TONE and MOVEMENT (7 over, 6 under)");
    expect(["FOLLOW", "VOICE", "HARMONIC", "DEPTH", "NOTE", "SHIMMER", "GAIN"].every(w => s.join("").indexOf(w) >= 0) && s.indexOf("EQ") < 0,
        "the groups and rows (12d: TONE and MOVEMENT in the header); no EQ (it stays on the FILTER page)");
    // the anchor's button lies over its note (12d: FOLLOW's NOTE row)
    const an = texts().find(e => e[0] === "A2");
    expect(an && an[1] >= ctx.ANCHOR_X && an[1] + W(an) <= ctx.ANCHOR_X + ctx.ANCHOR_W && an[2] >= ctx.ANCHOR_Y && an[2] <= ctx.ANCHOR_Y + ctx.ANCHOR_H,
        "the anchor's note lies inside its button");
    // 12h (user 12-13 14:01, new_layout_v3): PITCH left of GAIN in the last row, -48 .. +48 st, 0 in the middle
    const ip = ctx.SLN.indexOf("pitch"), ig = ctx.SLN.indexOf("gain");
    expect(ip >= 0 && ctx.SLY[ip] === ctx.SLY[ig] && ctx.SLX[ip] < ctx.SLX[ig] && ctx.SLX[ig] === ctx.CX[1] && ctx.SLX[ip] === ctx.CX[0],
        "12h: PITCH on the left, GAIN on the right, in one row");
    send("pitch", 12);
    s = texts().map(x => x[0]);
    expect(s.indexOf("12.0") >= 0 && s.indexOf("st") >= 0 && s.indexOf("PITCH") >= 0 && Math.abs(ctx.place("pitch", 0) - 0.5) < 1e-9, "12h: PITCH reads 12.0 st, 0 at the middle");
    process.exit(failures ? 1 : 0);
}
if (kind === "lanes") {
    // 11b: the lanes' column draws every focus and mode, and places its Live controls
    let painted = 0;
    for (let f = 0; f < 3; f++) for (let m = 0; m < 3; m++) { send("mode", m); send("mmode", (m + 1) % 3); send("amode", (m + 2) % 3); send("focus", f); if (paints() > 4) painted++; }
    expect(painted === 9, `paints every focus and mode (${painted} of 9)`);
    send("mode", 0); send("mmode", 0); send("amode", 2); send("focus", 0);
    sent.length = 0; send("page", 0);
    const shows = sent.filter(x => x.startsWith("script show")).map(x => x.split(" ")[2]).sort();
    expect(shows.join(",") === ["Mode", "Order", "sh_lpick1", "sh_lpick2"].sort().join(","),
        "page SEQUENCE, TIMBRE in focus, AMP in Seq: its mode and ORDER, the strips' buttons (" + shows.join(",") + ")");
    sent.length = 0; ctx.messagename = "pick"; ctx.anything(1);
    expect(sent.indexOf("focus 1") >= 0 && sent.some(x => x === "script show sh_mmode") && sent.some(x => x === "script hide Mode") && sent.some(x => x === "script show sh_lpick0"),
        "a strip's button: the line view follows, PITCH MOD's controls come, TIMBRE's go (" + sent.join(" / ") + ")");
    sent.length = 0; ctx.messagename = "focus"; ctx.anything(2);
    expect(sent.indexOf("focus 2") < 0 && sent.some(x => x === "script show sh_amode"), "the line view's focus: followed, not sent back");
    sent.length = 0; send("page", 1);
    expect(sent.some(x => x === "script show sh_rvmode") && sent.some(x => x === "script hide sh_amode") && sent.some(x => x === "script show sh_lpick4"),
        "12h: the SHAPE page: REVOICE's controls (its own focus), BODY's go");
    sent.length = 0; ctx.messagename = "pick"; ctx.anything(5);
    expect(sent.indexOf("focus 5") >= 0 && sent.some(x => x === "script show sh_svmode"), "12h: a SHAPE strip's button: lane 5 in focus, sent on as 5");
    sent.length = 0; send("page", 2);
    expect(sent.filter(x => x.startsWith("script show")).length === 0 && sent.some(x => x === "script hide sh_svmode"), "another page: everything hides");
    send("page", 0);
    expect(ctx.focus === 2, "12h: back on BODY its own lane in focus again");
    sent.length = 0; ctx.messagename = "hidden"; ctx.anything(); send("page", 0);
    expect(sent.some(x => x === "script show sh_amode"), "after the show-case, the page brings them back");
    expect(!/sh_[tma]pos/.test(src), "12b: no POS here (it is at the lanes' right end)");
    process.exit(failures ? 1 : 0);
}
if (kind === "rcol") {
    // 12b (user 12-12): POS by FADE on the open lane only, FADE on TIMBRE; their Live sliders on what they cover
    let painted = 0;
    for (let f = 0; f < 3; f++) for (let m = 0; m < 3; m++) { send("mode", m); send("mmode", (m + 1) % 3); send("amode", (m + 2) % 3); send("focus", f); ops.length = 0; ctx.paint(); if (ops.length > 10) painted++; }
    expect(painted === 9, `paints every focus and mode (${painted} of 9)`);
    send("mode", 0); send("mmode", 0); send("amode", 0); send("focus", 0);
    sent.length = 0; send("page", 0);
    let shows = sent.filter(x => x.startsWith("script show")).map(x => x.split(" ").slice(2).join(" ")).sort();
    expect(shows.join(",") === ["Inharm Fade", "sh_tpos"].sort().join(","), "TIMBRE open: its POS and FADE only, not the folded lanes' (" + shows.join(",") + ")");
    const t = texts().map(e => e[0]);
    expect(t.indexOf("POS") >= 0 && t.indexOf("FADE") >= 0 && t.filter(x => x === "POS").length === 1, "one POS (the open lane's), and FADE");
    const pr = Array.prototype.slice.call(ctx.rectOf(ctx.posRect(0)));   // (where place() sends it)
    const kx = ctx.BOX_X + ctx.POS_X, ky = ctx.BOX_Y + ctx.POS_Y;
    expect(Math.abs(pr[0] + pr[2] / 2 - kx) < 1e-9 && Math.abs(pr[1] + ctx.DIAL_CY - ky) < 1e-9 && pr[2] === 30 && pr[3] === 36 && pr[2] >= 2 * ctx.POS_R,
        "13b: POS's live.dial (30 x 36) on its knob: the ring centred on it (" + pr.join(" ") + ")");
    const fr = Array.prototype.slice.call(ctx.rectOf(ctx.fadeRect()));
    expect(Math.abs(fr[0] - pr[0]) < 1e-9 && fr[2] === pr[2] && fr[3] === pr[3] && fr[1] >= pr[1] + pr[3] && fr[1] + fr[3] <= ctx.BOX_Y + ctx.FOCUS_H,
        "12d: FADE a knob the size of POS, under it in one column, inside the open lane (" + fr.join(" ") + ")");
    sent.length = 0; send("focus", 1);
    shows = sent.filter(x => x.startsWith("script show")).map(x => x.split(" ")[2]);
    expect(sent.indexOf("focus 1") < 0 && shows.indexOf("sh_mpos") >= 0 && sent.some(x => x === "script hide sh_tpos") && sent.some(x => x === "script hide Inharm Fade"),
        "PITCH MOD opened elsewhere: its POS comes, TIMBRE's and FADE go, nothing sent back");
    sent.length = 0; send("mmode", 1);
    expect(sent.some(x => x === "script hide sh_mpos"), "in Road: no POS");
    send("mmode", 0);
    sent.length = 0; ctx.onclick(20, ctx.top(2) + 10);
    expect(sent.indexOf("focus 2") >= 0, "a click on a folded lane opens it");
    sent.length = 0; send("page", 2);
    expect(sent.filter(x => x.startsWith("script show")).length === 0 && sent.some(x => x === "script hide sh_apos"), "another page: everything hides");
    // 12h (user 12-13, new_layout_v3): the SHAPE page, its own lanes and focus; KEY / SCALE on REVOICE under POS
    sent.length = 0; send("page", 1);
    shows = sent.filter(x => x.startsWith("script show")).map(x => x.split(" ")[2]).sort();
    expect(shows.join(",") === ["sh_rvpos", "sh_skey", "sh_sscale"].sort().join(","), "12h: SHAPE: REVOICE's POS, KEY and SCALE, no FADE (" + shows.join(",") + ")");
    const kr = Array.prototype.slice.call(ctx.rectOf(ctx.menuRect(ctx.KEY_Y))), sr = Array.prototype.slice.call(ctx.rectOf(ctx.menuRect(ctx.SCALE_Y)));
    const pr0 = Array.prototype.slice.call(ctx.rectOf(ctx.posRect(0)));
    expect(kr[1] >= pr0[1] + pr0[3] - 1e-9 && sr[1] >= kr[1] + kr[3] && sr[1] + sr[3] <= ctx.BOX_Y + ctx.FOCUS_H && kr[0] >= ctx.BOX_X && kr[0] + kr[2] <= ctx.BOX_X + ctx.WELL_R,
        "12h: KEY then SCALE under POS, inside the open lane's end (" + kr.join(" ") + " / " + sr.join(" ") + ")");
    sent.length = 0; ctx.onclick(20, ctx.top(1) + 10);
    expect(sent.indexOf("focus 4") >= 0 && sent.some(x => x === "script hide sh_skey") && sent.some(x => x === "script show sh_vwpos"), "12h: VOWEL opened: focus 4, KEY / SCALE go, its POS comes");
    sent.length = 0; send("page", 0);
    expect(sent.some(x => x === "script show sh_apos") && sent.some(x => x === "script hide sh_vwpos"), "12h: back on BODY: AMP still in focus there");
    sent.length = 0; send("focus", 3);
    expect(sent.length === 0, "12h: a SHAPE lane's focus on the BODY page changes nothing shown");
    sent.length = 0; send("page", 1);
    expect(sent.some(x => x === "script show sh_rvpos"), "12h: ... and shows when SHAPE does");
    let tt = texts().map(e => e[0]);
    expect(tt.indexOf("FADE") < 0 && tt.indexOf("POS") >= 0, "12h: no FADE on SHAPE");
    process.exit(failures ? 1 : 0);
}
if (kind === "random") {
    // 12h (user 12-13, new_layout_v3): two rows, Roll and six lane toggles each; all on at first, not saved
    expect(paints() > 20, "paints");
    const t = texts().map(e => e[0]);
    expect(["RANDOM COMMIT", "RANDOM ACTION", "BODY", "SHAPE", "TIMBRE", "PITCH MOD", "AMP", "REVOICE", "VOWEL", "SIEVE"].every(w => t.join("").indexOf(w) >= 0)
        && t.filter(w => w === "Roll").length === 2, "the titles, two Rolls, the groups and the six lanes");
    const roll = r => ctx.onclick(ctx.ROLL_X + 5, ctx.ROW_Y[r] + ctx.ROLL_Y + 5);
    const tog = (r, l) => ctx.onclick(ctx.togX(l) + 5, ctx.ROW_Y[r] + ctx.TOG_Y + 5);
    sent.length = 0; roll(0); roll(1);
    expect(sent.join(", ") === "rcommit 63, raction 63", "all on at first: Roll sends every lane (" + sent.join(", ") + ")");
    tog(0, 1); tog(0, 4); tog(1, 0);
    sent.length = 0; roll(0); roll(1);
    expect(sent.join(", ") === "rcommit 45, raction 62", "a toggle takes its lane out of its own row only (" + sent.join(", ") + ")");
    for (let l = 0; l < 6; l++) if (l !== 0) tog(1, l);
    sent.length = 0; roll(1);
    expect(sent.length === 0, "every lane off: Roll sends nothing");
    sent.length = 0; ctx.onclick(ctx.SPLIT_X, ctx.ROW_Y[0] + ctx.TOG_Y + 5); ctx.onclick(200, 62);
    expect(sent.length === 0, "between the buttons: nothing");
    let inside = true;
    for (let r = 0; r < 2; r++) for (let l = 0; l < 6; l++) {
        const x = ctx.togX(l);
        if (x < ctx.WELL_X || x + ctx.TOG_W > ctx.WELL_X + ctx.WELL_W || (l === 2 && x + ctx.TOG_W >= ctx.SPLIT_X) || (l === 3 && x <= ctx.SPLIT_X)) inside = false;
    }
    expect(inside && ctx.ROW_Y[1] + ctx.WELL_H === 133, "the toggles inside the wells, the groups either side of the split; the wells end where the lanes do (133)");
    expect(!/Task\.prototype|function\s+(rcommit|raction)\b/.test(code), "no stray handlers");
    // 13b (user 16:44 / 16:46): Road / Seq under ACTION's Roll set all six lanes' modes
    const mb = k => { const r = ctx.mbRect(k); ctx.onclick(r[0] + 3, r[1] + 3); };
    sent.length = 0; mb(0);
    expect(sent.join(", ") === "p mode 1, p mmode 1, p amode 1, p rvmode 1, p vwmode 1, p svmode 1", "13b: Road sets all six lanes to Road (" + sent.join(", ") + ")");
    sent.length = 0; mb(1);
    expect(sent.length === 6 && sent.every(x => / 2$/.test(x)), "13b: Seq all six to Seq");
    const r1 = ctx.mbRect(1);
    expect(r1[1] + r1[3] <= ctx.ROW_Y[1] + ctx.WELL_H - 3 && ctx.mbRect(0)[0] === ctx.ROLL_X && r1[0] + r1[2] === ctx.ROLL_X + ctx.ROLL_W,
        "13b: Road / Seq under Roll, on its edges, inside the well");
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
    expect(ctx.btnX(0, 0, 1) + ctx.BTN_W <= ctx.boxX(ctx.AMP_WX[0], ctx.AMP_WW, 0) + ctx.boxW(ctx.AMP_WW) + 1e-9 && ctx.boxX(ctx.AMP_WX[0], ctx.AMP_WW, 0) + ctx.CUT_BW < ctx.btnX(0, 0, 0),
        "a cut's box, then its two buttons, ending on the column's right edge");
    process.exit(failures ? 1 : 0);
}
let painted = 0, total = 0;
for (const page of [0, 1, 2, 3, 4]) for (const can of [0, 1]) for (const fo of [0, 4, 10]) {
    send("page", page); send("canundo", can); send("eqfo", fo); send("eqfr", 0.3);
    total++; if (paints() >= 5) painted++;
}
expect(painted === total, `paints every state (${painted} of ${total})`);
send("page", 0);
let s0 = texts().map(x => x[0]).join("");
send("page", 2); send("note", 45); send("eqfo", 6.3); send("fslope", 1);
const right = texts().map(x => x[0]).join("|");
expect(/F 8\.7 kHz/.test(right) && /24 dB/.test(right) && !/GAIN/.test(right.replace(/\|/g, "")) && !/GAIN/.test(s0),
    "FILTER page: F 6.3 oct over A2 reads 8.7 kHz, 24 dB; no GAIN word in the header (08b: the TONE view draws it) (" + right + ")");
send("page", 0);
sent.length = 0;
ctx.onclick(ctx.TAB_X[1] + 22, 15);   // SHAPE tab (12h)
ctx.onclick(ctx.TAB_X[2] + 22, 15);   // FILTER tab
ctx.onclick(ctx.TAB_X[3] + 22, 15);   // AMP tab
ctx.onclick(ctx.TAB_X[4] + 22, 15);   // RANDOM tab
ctx.onclick(ctx.RESET_X + 26, 14);       // Reset once: armed, nothing yet
const armed = texts().some(x => x[0] === "Again");
for (const t of tasks) t.fire();  // the window ran out
ctx.onclick(ctx.RESET_X + 26, 14);       // once more: armed again, nothing
ctx.onclick(ctx.RESET_X + 26, 14);       // and a second click inside the window: reset
ctx.onclick(ctx.UNDO_X + 26, 14);       // Undo
ctx.onclick(300, 5);             // nothing
ctx.onclick(232, 15);            // (12h: in the gap before RANDOM) nothing
ctx.onclick(296, 15);            // (12d: between the tabs and Undo) nothing
expect(armed, "a first click on Reset shows Again");
send("page", 0);
expect(texts().map(x => x[0]).join("").indexOf("TONE") >= 0 && texts().every(x => !/TONE|MOVEMENT/.test(x[0]) || Math.abs(x[2] - 19) < 1e-9),
    "12d: BODY page: TONE and MOVEMENT on the wheels' title baseline, y 19");
send("page", 1);
expect(texts().map(x => x[0]).join("").indexOf("TONE") >= 0, "12h: the SHAPE page keeps the TONE column's titles");
send("page", 4);
expect(texts().map(x => x[0]).join("").indexOf("TONE") >= 0, "12h: and the RANDOM page");
send("page", 0);
const tb = [ctx.TAB_W[0], ctx.TAB_W[1], ctx.TAB_W[2], ctx.TAB_W[3], ctx.TAB_W[4], ctx.BTN_W];
expect(tb.every(w => w === tb[0]) && ctx.RESET_X + ctx.BTN_W === 408 && ctx.RESET_X - ctx.UNDO_X === ctx.TAB_X[1] - ctx.TAB_X[0],
    "12d / 12h (option B): five tabs, Undo and Reset one size (52) and spacing; Reset ends on the wells' right wall");
expect(ctx.TAB_X[4] - (ctx.TAB_X[3] + ctx.TAB_W[3]) > ctx.TAB_X[1] - (ctx.TAB_X[0] + ctx.TAB_W[0]) && ctx.TAB_X[4] + ctx.TAB_W[4] < ctx.UNDO_X,
    "12h: a gap before RANDOM; RANDOM ends before Undo");
expect(sent.join(", ") === "p page 1, p page 2, p page 3, p page 4, reset, undo", "clicks: SHAPE, FILTER, AMP, RANDOM, Reset (twice, inside the window), Undo, elsewhere nothing (" + sent.join(", ") + ")");
process.exit(failures ? 1 : 0);
