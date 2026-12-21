#!/usr/bin/env python3
"""Generate the Sshaper Max for Live device (never hand-edit the outputs).

Writes devices/sshaper/Sshaper/Sshaper.maxpat (plain patcher) and Sshaper.amxd (the same, as a Live instrument).
Same generator design as Tshaper's and Fshaper's tools/build_device.py (proven in Live 11).

Notes:    midiin -> midiparse -> [prepend note] -> sshaper~ (velocity 0 = off). Chords: 8 voices.
Tempo:    live.path live_set -> live.observer tempo -> [prepend tempo] -> sshaper~ (roads are tempo-synced).
Signal:   sshaper~ (outlets 0, 1) -> plugout~ (and the output meter)
Layout:   15c (the redesign, user 12-15, mockup redesign_v4; 21a: 908 wide), 908 x 169: the left panel (the header; four pages) and the
          sound column on the right (every page). SOUND page: the lane list and the tool column (jsui sshaper.list.js),
          the SPECTRUM strip (sshaper.show: a press with the armed tool) over the chosen lane's POINTS (sshaper.line,
          solo). FILTER page: the FOLLOW column (jsui), the EQ (sshaper.eq kind 0), the FILTER envelope (kind 1) and its
          A / D / S / R strip (jsui sshaper.adsr.js). AMP page: the layers' and the master envelopes (kind 2) and their
          strip. EDIT page (21a, was RANDOM): the narrow list and every lane's CURVE, RATE, OFFSET, slot, RANDOM switches,
          the Rolls and GLOBAL (jsui sshaper.edit.js). The hidden
          Page parameter shows one page: [thispatcher] script show / hide by varname. No two boxes of a page overlap,
          and with the header and the sound column each page tiles the device (checked below).
Displays: sshaper.show, sshaper.line and sshaper.eq are C++ UI objects (source/display/); their messages go to
          sshaper~ (outlets 2..6 answer them). "p <name> <v>" from any display goes to that hidden Live parameter.
Controls: every knob, slider, tab, menu and A / D / S / R box is a real Live control, see-through apart from what it
          must draw itself, laid over the jsui that draws it from the values Live echoes: a click selects it for clip
          and arrangement automation. RULEBOOK: none lies over a C++ display (checked below).
Load:     live.thisdevice -> the parameters re-output, "hello" to sshaper~ (the displays get the lines and the counts),
          the tempo followed, the version printed, "init" (sshaper~ asks the stores for a saved state).
Saving:   8 hidden [pattr] blob parameters st0..st7 hold the memory lines as numbers (source/engine/state.h,
          RULEBOOK "Saving in the Live set"): sshaper~ "getstate k" -> pattr k bang -> [prepend load k] -> sshaper~;
          sshaper~ "statelist k <numbers>" -> pattr k (stored in the Live set; its echo is recognised).
"""
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "Sshaper"
VERSION = re.search(r'VERSION = "([^"]+)"', (ROOT / "source/engine/version.h").read_text()).group(1)
# the look-ahead limiter's delay (limiter.h, build 07b): declared as the device's latency, the same at every sample rate
LATENCY = int(re.search(r"LIMIT_LATENCY = LIMIT_WIN - 1 \+ TP_DELAY;\s*// (\d+) samples", (ROOT / "source/engine/limiter.h").read_text()).group(1))

boxes, lines = [], []
_n = [0]


def box(maxclass, rect, text=None, ins=1, outs=1, outtypes=None, pres=None, **extra):
    _n[0] += 1
    bid = f"obj-{_n[0]}"
    b = {"id": bid, "maxclass": maxclass, "numinlets": ins, "numoutlets": outs, "patching_rect": [float(v) for v in rect]}
    if outs:
        b["outlettype"] = outtypes if outtypes is not None else [""] * outs
    if text is not None:
        b["text"] = text
    if pres is not None:
        b["presentation"] = 1
        b["presentation_rect"] = [float(v) for v in pres]
    b.update(extra)
    boxes.append({"box": b})
    return bid


def obj(text, rect, ins=1, outs=1, outtypes=None, **extra):
    return box("newobj", rect, text=text, ins=ins, outs=outs, outtypes=outtypes, **extra)


def msg(text, rect):
    return box("message", rect, text=text, ins=2, outs=1)


def wire(src, so, dst, di):
    lines.append({"patchline": {"source": [src, so], "destination": [dst, di]}})


def valueof(longname, short, ptype, lo, hi, init, unitstyle=1, exponent=1.0, enum=None, invisible=0, initial_enable=1, units=None):
    """initial_enable=0: no initial value (the stores: an initial value would wipe a stored state on load)."""
    v = {"parameter_longname": longname, "parameter_shortname": short, "parameter_type": ptype,
         "parameter_mmin": lo, "parameter_mmax": hi, "parameter_initial_enable": 1 if initial_enable else 0,
         "parameter_unitstyle": unitstyle}
    if initial_enable:
        v["parameter_initial"] = [init]
    if exponent != 1.0:
        v["parameter_exponent"] = exponent
    if enum:
        v["parameter_enum"] = enum
    if invisible:
        v["parameter_invisible"] = invisible
    if units:
        v["parameter_units"] = units
    return {"valueof": v}


def c255(r, g, b, a=1.0):
    return [r / 255, g / 255, b / 255, a]


# --------------------------------------------------------------------------------------------- the layout (15c: mockup redesign_v4)
# 15c (the redesign, user 12-15, mockup redesign_v4): the left panel (x 4 .. 652) has the header and four pages, the
# right panel (656 .. 866) the sound column on every page. Every page's boxes, with the header and the sound column,
# tile the device exactly (checked below).
DEVICE_W, DEV_H = 908, 169          # 21a (user 12-16 15:28): 38 wider, TONE's cut boxes (the pages keep their width)
HEADER_R = (0, 0, 648, 27)          # the header jsui: SOUND (a title), EDIT, FILTER / AMP, Undo, Reset (15d: no SOUND tab)
SOUNDCOL_R = (648, 0, 260, 169)     # the sound column jsui (every page): TONE (21a: with the cuts), LANES, MOTION, VOICE, OUT, the meter
LIST_R = (0, 27, 210, 142)          # SOUND page: the lane list and the tool column (sshaper.list.js)
LISTN_R = (0, 27, 96, 142)          # 15d (mockup v5): FILTER, AMP (21a: and EDIT) pages: the same box, the list alone (the page sets its size)
SPEC_R = (210, 27, 438, 53)         # SOUND page: the SPECTRUM strip (sshaper.show; show.h W x BOX_H)
POINTS_R = (210, 80, 438, 89)       # SOUND page: the chosen lane's points (sshaper.line, solo; line.h SOLO_W x SOLO_BOX_H)
EDIT_R = (96, 27, 552, 142)         # 21a: EDIT page: every lane's CURVE, RATE, OFFSET, slot, RANDOM switches; the Rolls, GLOBAL (sshaper.edit.js)
FOLLOW_R = (96, 27, 94, 142)        # FILTER page: its left column jsui (15d, mockup v5: KEY FOLLOW, at the tool column)
EQ_R = (190, 27, 315, 142)          # FILTER page: sshaper.eq kind 0 (15d: eq.h EQ_W)
FENV_R = (505, 27, 143, 108)        # FILTER page: sshaper.eq kind 1 (the FILTER envelope; 22a: its divider on the master AMP's)
FSTRIP_R = (505, 135, 143, 34)      # FILTER page: its A / D / S / R strip (sshaper.adsr.js)
AMP_R = (96, 27, 552, 108)          # AMP page: sshaper.eq kind 2 (15d: from the tool column, eq.h AMP_W; 21a: 108 high, as FILTER's)
ASTRIP_R = (96, 135, 552, 34)       # AMP page: their A / D / S / R strip (sshaper.adsr.js; 21a: the cuts went to TONE)
STORES = 8                          # source/engine/state.h STORES


def jsconst(src, k):
    """A number or an array of numbers, as a jsui file declares it ("K = 1.5" or "K = [1, 2]")."""
    m = re.search(rf"\b{k} = (\[[^\]]*\]|-?[\d.]+)", src)
    assert m, k
    v = m.group(1)
    return [float(x) for x in v.strip("[]").split(",")] if v.startswith("[") else float(v)


FOLLOW_JS = (OUT / "sshaper.follow.js").read_text()
ADSR_JS = (OUT / "sshaper.adsr.js").read_text()
ANCHOR_JS = (OUT / "sshaper.anchor.js").read_text()
LIST_JS = (OUT / "sshaper.list.js").read_text()
SOUND_JS = (OUT / "sshaper.sound.js").read_text()
EDIT_JS = (OUT / "sshaper.edit.js").read_text()
JS_FILES = ("header", "sound", "list", "edit", "follow", "adsr", "anchor")


# --------------------------------------------------------------------------------------------- core
eng = obj("sshaper~ ---shp", (40, 400, 160, 22), ins=1, outs=9, outtypes=["signal", "signal"] + [""] * 7)
plug_out = obj("plugout~", (40, 460, 60, 22), ins=2, outs=0)
wire(eng, 0, plug_out, 0); wire(eng, 1, plug_out, 1)

midi = obj("midiin", (40, 200, 50, 22), ins=1, outs=1, outtypes=["int"])
parse = obj("midiparse", (40, 230, 100, 22), ins=1, outs=8, outtypes=[""] * 7 + ["int"])
pnote = obj("prepend note", (40, 260, 80, 22))
wire(midi, 0, parse, 0); wire(parse, 0, pnote, 0); wire(pnote, 0, eng, 0)

# at load (right to left): the tempo, "hello" (the displays), the parameters, then "init" (ask the stores) and the
# version printed
thisdev = obj("live.thisdevice", (40, 20, 90, 22), ins=1, outs=3, outtypes=["bang", "int", "int"])
tinit = obj("t b b b b", (40, 50, 80, 22), ins=1, outs=4, outtypes=["bang"] * 4)
wire(thisdev, 0, tinit, 0)
vmsg = msg(f"patch {VERSION}", (240, 80, 120, 22))
vprint = obj("print sshaper", (240, 110, 90, 22), ins=1, outs=0)
wire(tinit, 0, vmsg, 0); wire(vmsg, 0, vprint, 0)
initm = msg("init", (200, 80, 35, 22))
wire(tinit, 0, initm, 0); wire(initm, 0, eng, 0)
hello = msg("hello", (160, 80, 35, 22))
wire(tinit, 2, hello, 0); wire(hello, 0, eng, 0)
# tempo: Live's own, followed (Rshaper's live.path -> live.observer pattern, proven in Live)
tpath = msg("path live_set", (380, 80, 100, 22))
lpath = obj("live.path", (380, 110, 70, 22), ins=1, outs=3)
tprop = msg("property tempo", (500, 110, 100, 22))
lobs = obj("live.observer", (380, 140, 90, 22), ins=2, outs=2)
ptempo = obj("prepend tempo", (380, 170, 90, 22))
wire(tinit, 3, tpath, 0); wire(tpath, 0, lpath, 0); wire(lpath, 0, lobs, 1)
wire(tinit, 2, tprop, 0); wire(tprop, 0, lobs, 0); wire(lobs, 0, ptempo, 0); wire(ptempo, 0, eng, 0)
# 21a (user 12-16: "restarting live transport doesnt restart the sequence"): Live's play pressed -> every Seq lane from
# its start step (plus its OFFSET); sshaper~ "restart 1" (0, the stop, does nothing)
pplay = msg("property is_playing", (620, 110, 120, 22))
lobs2 = obj("live.observer", (620, 140, 90, 22), ins=2, outs=2)
prest = obj("prepend restart", (620, 170, 100, 22))
wire(lpath, 0, lobs2, 1); wire(tinit, 2, pplay, 0); wire(pplay, 0, lobs2, 0); wire(lobs2, 0, prest, 0); wire(prest, 0, eng, 0)

# --------------------------------------------------------------------------------------------- the displays and views
INFO = ("Sshaper: a sound built sine by sine. Hold a note or a chord. Pick a lane in the LANES list (TIMBRE, "
        "REVOICE, VOWEL, FM, PITCH MOD, AMP; from FILTER or AMP too), then one of its tools in the column beside it; where you click along the "
        "tool is its amount (TIMBRE ADD: sparse .. thick, PITCH MOD ADD: slow .. fast, FM ADD: the modulator h1 .. h32). "
        "Then press on the SPECTRUM: where you press is the aim, move sideways to widen the band, higher for stronger; "
        "let go to keep it (a new point on the lane, shown under POINTS). Move down into the re-roll / cancel strip to "
        "drop the pull (let go there: nothing kept); move back up out of it for a new roll of the tool's picks. Each lane "
        "has Drag, Path and Seq and its own ORDER, a POS knob in the list (where Drag plays, 0 .. 100 % of the lane: "
        "automate it) and an M (mute: the lane's sound bypassed, the lane still plays on; not TIMBRE). EDIT: each lane's "
        "CURVE (how a Path / Seq move goes from point to point: -100 % jumps at the start, +100 % at the end, 0 even), "
        "RATE (its Path / Seq times, times the global RATE), OFFSET (the Seq's start step, a share of its steps), its own "
        "slot (TIMBRE's INHARMONIC FADE, REVOICE's KEY and SCALE, VOWEL's STRENGTH -200 .. 200 %, FM's STRENGTH 0 .. 200 %) "
        "and its RANDOM switches; RANDOM COMMIT's Roll gives each lane whose switch is on a random picker stroke, RANDOM "
        "ACTION's a random Path or Seq action, as many as the count beside it (drag it: x1 .. x64; one Undo takes a whole "
        "COMMIT batch back); GLOBAL sets every lane's mode and ORDER. The sound column: TONE (each layer's level, its HI "
        "and LO cut and their 12 / 24 dB slopes), LANES (RATE, CURVE AMT scaling every lane's CURVE, OFFSET added to "
        "every Seq lane's), MOTION (DEPTH, SPEED, SYNC), VOICE (DRIFT, WIDTH, SHIMMER), OUT (TRANSPOSE, GAIN) and the "
        "output meter. FILTER: KEY FOLLOW (how much the EQ, the inharmonic and the noise layers follow the note, toward "
        "ANCHOR; the LP and HP slopes), the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: "
        "resonance), HP the high-pass; the FILTER envelope: drag the curve up or down for its AMOUNT. AMP: each layer's "
        "level envelope and the master AMP envelope. Live's play starts every Seq lane from its start step. Every knob, "
        "slider and box can be automated. Undo removes the last "
        "point; Reset (click twice) starts everything over, and Undo right after brings it back.")
# 15c: four pages (the Page parameter's order): SOUND, FILTER, AMP, RANDOM (21a: EDIT). The header and the sound column are on all.
SOUND = 0; FILTER = 1; AMP = 2; EDIT = 3
NPAGES = 4
LIST_PAGES = (SOUND, FILTER, AMP, EDIT)   # the lane list's (and its POS knobs' and M's; 15d: every page)
PAGE_RECT = {"sh_list": {FILTER: LISTN_R, AMP: LISTN_R, EDIT: LISTN_R}}   # (15d) a box's size on a page, when not its own
CLEAR = c255(0, 0, 0, 0)
PAGES = [[] for _ in range(NPAGES)]     # each page's boxes, by varname (page 0 shown at first, the others hidden)


def on_pages(page):
    return page if isinstance(page, tuple) else (page,)


def add_page(varname, page):
    for k in on_pages(page):
        PAGES[k].append(varname)


def view(cls, patch_rect, pres, varname, page, **extra):
    add_page(varname, page)
    hid = {} if SOUND in on_pages(page) else {"hidden": 1}
    if cls == "jsui":
        extra.update(parameter_enable=0, border=0, background=1)
        return box("jsui", patch_rect, ins=1, outs=extra.pop("outs", 1), pres=pres, varname=varname, annotation=INFO,
                   annotation_name="Sshaper", **hid, **extra)
    return box(cls, patch_rect, ins=1, outs=1, pres=pres, varname=varname, annotation=INFO, annotation_name="Sshaper",
               **hid, **extra)


hdr = box("jsui", (500, 230, 648, 27), ins=1, outs=1, pres=HEADER_R, filename="sshaper.header.js", parameter_enable=0, varname="sh_hdr",
          border=0, annotation=INFO, annotation_name="Sshaper", background=1)
sndc = box("jsui", (1200, 230, 260, 169), ins=1, outs=1, pres=SOUNDCOL_R, filename="sshaper.sound.js", parameter_enable=0,
           varname="sh_sound", border=0, annotation=INFO, annotation_name="Sshaper", background=1)
listv = view("jsui", (380, 520, 210, 142), LIST_R, "sh_list", LIST_PAGES, filename="sshaper.list.js", outs=4)
show = view("sshaper.show", (620, 300, 438, 53), SPEC_R, "sh_show", SOUND)
lin = view("sshaper.line", (620, 380, 438, 89), POINTS_R, "sh_line", SOUND, solo=1)
edv = view("jsui", (380, 900, 552, 142), EDIT_R, "sh_edit", EDIT, filename="sshaper.edit.js")
fol = view("jsui", (500, 700, 94, 142), FOLLOW_R, "sh_follow", FILTER, filename="sshaper.follow.js")
eqv = view("sshaper.eq", (600, 700, 315, 142), EQ_R, "sh_eq", FILTER, kind=0)
fenv = view("sshaper.eq", (1060, 700, 143, 108), FENV_R, "sh_fenv", FILTER, kind=1)
fstrip = view("jsui", (1060, 820, 143, 34), FSTRIP_R, "sh_fstrip", FILTER, filename="sshaper.adsr.js")
ampv = view("sshaper.eq", (1100, 900, 552, 108), AMP_R, "sh_amp", AMP, kind=2)
astrip = view("jsui", (1100, 1010, 552, 34), ASTRIP_R, "sh_astrip", AMP, filename="sshaper.adsr.js")
CPP = {show: SPEC_R, lin: POINTS_R, eqv: EQ_R, fenv: FENV_R, ampv: AMP_R}   # the C++ displays
# ANCHOR (08b; 21a, user 12-16: on the FILTER page's KEY FOLLOW, sshaper.follow.js AX .. AH): an invisible Live button
# over the box opens the menu (a jsui in front, shown by [thispatcher] while open) under it, over the slope rows (no
# Live control there: sshaper.anchor.js COVER is empty)
_ax, _ay, _aw, _ah = (jsconst(FOLLOW_JS, k) for k in ("AX", "AY", "AW", "AH"))
ANCHOR_BTN_R = (FOLLOW_R[0] + _ax, FOLLOW_R[1] + _ay, _aw, _ah)   # (14 high: RULEBOOK, a see-through control at least 14 px)
AMENU_W, AMENU_H = jsconst(ANCHOR_JS, "W"), jsconst(ANCHOR_JS, "H")
AMENU_R = (FOLLOW_R[0], DEV_H - AMENU_H, AMENU_W, AMENU_H)
add_page("sh_anchorbtn", FILTER)
abtn = box("live.text", (1200, 420, 40, 15), ins=1, outs=2, pres=ANCHOR_BTN_R, varname="sh_anchorbtn", parameter_enable=0, hidden=1,
           mode=0, text="", texton="", bgcolor=CLEAR, bgoncolor=CLEAR, activebgcolor=CLEAR, activebgoncolor=CLEAR,
           bordercolor=CLEAR, focusbordercolor=CLEAR, textcolor=CLEAR, textoncolor=CLEAR, activetextcolor=CLEAR,
           activetextoncolor=CLEAR, annotation=INFO, annotation_name="Sshaper")
amenu = box("jsui", (1250, 420, AMENU_W, AMENU_H), ins=1, outs=1, pres=AMENU_R, varname="sh_amenu", filename="sshaper.anchor.js",
            parameter_enable=0, border=0, background=0, hidden=1, annotation=INFO, annotation_name="Sshaper")
wire(abtn, 0, amenu, 0)
aroute = obj("route p", (1250, 500, 60, 22), ins=2, outs=2)
wire(amenu, 0, aroute, 0)
# the output meter (15c, as Wanderer's): two live.meter~s over the sound column's wells, L and R after the limiter
MET_X, MET_W, MET_GAP, MET_Y0, MET_Y1 = (jsconst(SOUND_JS, k) for k in ("MET_X", "MET_W", "MET_GAP", "MET_Y0", "MET_Y1"))
METER = dict(bgcolor=c255(0x10, 0x0f, 0x11), coldcolor=c255(0x46, 0x9b, 0xc5), warmcolor=c255(0x46, 0x9b, 0xc5),
             hotcolor=c255(0xe0, 0xb8, 0x4a), overloadcolor=c255(0xe0, 0x52, 0x4a), orientation=0)
meters = []
for m in range(2):
    mr = (SOUNDCOL_R[0] + MET_X + m * (MET_W + MET_GAP), SOUNDCOL_R[1] + MET_Y0, MET_W, MET_Y1 - MET_Y0)
    meters.append(box("live.meter~", (1200 + m * 30, 470, 10, 100), ins=1, outs=1, pres=mr, varname=f"sh_meter{m}",
                      annotation=INFO, annotation_name="Sshaper", **METER))
    wire(eng, m, meters[-1], 0)

# what sshaper~ answers: outlet 2 the SOUND side (tones, info), 3 the movement side, 4 the lanes (line, heads,
# pulling, raction), 5 the header (canundo, note), 6 the EQ (note, partials)
wire(eng, 2, show, 0); wire(eng, 3, show, 0)      # (the tones at the cursor, and a press's with its candidates)
wire(eng, 4, lin, 0); wire(eng, 4, listv, 0)      # (each lane's count of points for the list)
wire(eng, 4, edv, 0)                              # (21a: setseq, each lane's steps restored: EDIT's OFFSET reading)
wire(eng, 5, hdr, 0)
for e in (eqv, fenv, ampv):
    wire(eng, 6, e, 0)   # (the note and the partials: the EQ uses them, the envelopes ignore them)
wire(show, 0, eng, 0)                             # (the presses: sweep, msweep, ssweep, release, cancel, redeal)
# "p <name> <v>" from the displays -> the hidden parameters; the rest -> sshaper~
lroute = obj("route p hdr focus", (620, 500, 100, 22), ins=2, outs=4)
wire(lin, 0, lroute, 0); wire(lroute, 3, eng, 0)
wire(lroute, 3, edv, 0)                           # (21a: seq, a lane's steps drawn: EDIT's OFFSET reading)
wire(listv, 1, lin, 0)                            # (a lane picked: the points show it)
wire(listv, 2, show, 0)                           # (a tool armed: the spectrum's presses use it)
lsroute = obj("route p", (450, 680, 60, 22), ins=2, outs=2)   # (15d: p page 0, a lane's click on another page)
wire(listv, 3, lsroute, 0)
edroute = obj("route p", (450, 1060, 60, 22), ins=2, outs=2)   # (21a, EDIT: GLOBAL's modes / ORDERs; rcommit / raction to sshaper~)
wire(edv, 0, edroute, 0); wire(edroute, 1, eng, 0)
scroute = obj("route p", (1200, 410, 60, 22), ins=2, outs=2)   # (21a: TONE's slope boxes)
wire(sndc, 0, scroute, 0)
hroute = obj("route p", (1050, 260, 60, 22), ins=2, outs=2)
wire(hdr, 0, hroute, 0); wire(hroute, 1, eng, 0)
wire(hroute, 1, edv, 0)     # (13d, user 12-14 16:04: Reset turns RANDOM's switches back on, and shows it)
wire(hroute, 1, listv, 0)   # (15c: and the armed tool goes)
froute = obj("route p", (500, 860, 60, 22), ins=2, outs=2)
wire(fol, 0, froute, 0)
eroutes = []
stroute = obj("route p", (1100, 1080, 60, 22), ins=2, outs=2)   # 08c: the strip's 12 | 24 buttons
wire(astrip, 0, stroute, 0)
eroutes.append(stroute)
for k, e in enumerate((eqv, fenv, ampv)):
    r = obj("route p", (600 + k * 300, 860, 60, 22), ins=2, outs=2)
    wire(e, 0, r, 0)
    eroutes.append(r)


# --------------------------------------------------------------------------------------------- saving (the stores)
sroute = obj("route getstate statelist", (40, 1000, 150, 22), ins=2, outs=3)
wire(eng, 7, sroute, 0)
ks = " ".join(str(k) for k in range(STORES))
groute = obj(f"route {ks}", (40, 1030, 200, 22), ins=2, outs=STORES + 1)
lroute2 = obj(f"route {ks}", (260, 1030, 200, 22), ins=2, outs=STORES + 1)
wire(sroute, 0, groute, 0); wire(sroute, 1, lroute2, 0)
for k in range(STORES):
    px = 40 + k * 110
    tb = obj("t b", (px, 1060, 30, 22), ins=1, outs=1, outtypes=["bang"])
    # RULEBOOK: parameter mode of a pattr goes in saved_object_attributes; blob, Stored Only, no initial value
    pt = obj(f"pattr st{k}", (px, 1090, 60, 22), ins=1, outs=3, parameter_enable=1, varname=f"st{k}",
             saved_object_attributes={"parameter_enable": 1, "parameter_mappable": 0},
             saved_attribute_attributes=valueof(f"State {k}", f"State {k}", 3, 0, 1, 0, invisible=1, initial_enable=0))
    pl = obj(f"prepend load {k}", (px, 1120, 80, 22))
    wire(groute, k, tb, 0); wire(tb, 0, pt, 0)
    wire(lroute2, k, pt, 0)
    wire(pt, 0, pl, 0); wire(pl, 0, eng, 0)

# --------------------------------------------------------------------------------------------- the Live parameters
# New parameters go at the END of this list (old sets keep opening).
# (message name, long name, short name, type 0 float / 1 int / 2 enum, min, max, initial, unit style, exponent, enum)
# unit styles: 0 int, 1 float, 2 ms, 4 dB, 5 %, 8 MIDI note
MS = 3.5   # exponent of the ms parameters (finer at the short end), HAND-PICKED; 08b (user 12-08: "finer toward small
           # numbers, faster toward long"): 3 -> 5; 08c (user 12-08: "too conservative"): 3.5, 100 ms at 27 % of the travel
GAIN_EXP = 0.5656   # GAIN's slider taper (finer near 0 dB; 12f: 0 dB at 2/3 of it, as the levels' 0 dB), sshaper.sound.js GAIN_EXP draws the same
PARAMS = [
    ("mode", "Mode", "Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Path", "Seq"]),
    ("order", "Order", "Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
    # agreed (12-03): "Inharmonic fade length", 0-100 %, default 40 %, 0 % allowed on purpose
    ("fade", "Inharm Fade", "Inh Fade", 0, 0, 100, 40, 5, 1.0, None),
    # TONE (user, 12-03, mockup v05; ranges HAND-PICKED): the inharmonic and noise layers' levels (11a, user 12-10: the
    # tilt is gone, its parameter too: "nothing is tilted, code is out")
    ("inh", "Inharmonic", "Inharmonic", 0, -24, 12, 0, 4, 1.0, None),
    ("noise", "Noise", "Noise", 0, -24, 12, 0, 4, 1.0, None),
    # ---- 04d (mockup v08)
    ("mmode", "Move Mode", "Move Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Path", "Seq"]),
    ("page", "Page", "Page", 2, 0, 3, 0, 0, 1.0, ["Sound", "Filter", "Amp", "Random"]),   # (08a: three pages; 12h: five; 15c: four, a Hidden parameter)
    # agreed (12-04): follow 5 .. 100 %, anchor note default A2 (MIDI 45)
    ("finh", "Inh Follow", "Inh Follow", 0, 5, 100, 100, 5, 1.0, None),
    ("fnoise", "Noise Follow", "Nse Follow", 0, 5, 100, 100, 5, 1.0, None),
    ("anchor", "Anchor", "Anchor", 1, 0, 127, 45, 8, 1.0, None),
    # the EQ (agreed 12-04, mockup v08; ranges HAND-PICKED): positions in octaves over the played note, gains in dB;
    # neutral at first (all gains 0, the filter open)
    ("eqlo", "Low Shelf", "Lo Shelf", 0, -2, 9, 0, 1, 1.0, None),
    ("eqlg", "Low Gain", "Lo Gain", 0, -18, 18, 0, 4, 1.0, None),
    ("eq1o", "Bump 1", "Bump 1", 0, -2, 9, 2, 1, 1.0, None),
    ("eq1g", "Bump 1 Gain", "B1 Gain", 0, -18, 18, 0, 4, 1.0, None),
    ("eq2o", "Bump 2", "Bump 2", 0, -2, 9, 4, 1, 1.0, None),
    ("eq2g", "Bump 2 Gain", "B2 Gain", 0, -18, 18, 0, 4, 1.0, None),
    ("eqho", "High Shelf", "Hi Shelf", 0, -2, 9, 6, 1, 1.0, None),
    ("eqhg", "High Gain", "Hi Gain", 0, -18, 18, 0, 4, 1.0, None),
    # 05a (agreed 12-05): the filter starts at 15 kHz at A2 (7.09 octaves over the note), following the note
    ("eqfo", "Filter", "Filter", 0, -1, 10, 7.09, 1, 1.0, None),
    ("eqfr", "Resonance", "Res", 0, 0, 1, 0, 1, 1.0, None),
    # the FILTER envelope (octaves from the cutoff; ms) and the AMP envelope (ms; sustain dB)
    ("fes", "Fenv Initial", "FE Init", 0, -1, 1, 0, 1, 1.0, None),   # 22a (user 12-21): levels -1 .. 1, the move itself (FE_OCT)
    ("fea", "Fenv Attack", "FE Att", 0, 0, 10000, 5, 2, MS, None),
    ("fed", "Fenv Decay", "FE Dec", 0, 0, 10000, 600, 2, MS, None),
    ("feh", "Fenv Sustain", "FE Sus", 0, -1, 1, 0.85, 1, 1.0, None),
    ("fer", "Fenv Release", "FE Rel", 0, 0, 10000, 200, 2, MS, None),
    ("aa", "Amp Attack", "Amp Att", 0, 0, 10000, 1, 2, MS, None),   # (09e, user 12-09: default 1 ms)
    ("ad", "Amp Decay", "Amp Dec", 0, 0, 10000, 300, 2, MS, None),
    ("as", "Amp Sustain", "Amp Sus", 0, -60, 0, 0, 4, 1.0, None),
    ("ar", "Amp Release", "Amp Rel", 0, 0, 10000, 80, 2, MS, None),
    # ---- 04f (user 12-04): MOVE AMOUNT (the wobble's depth, 0 .. 200 %, HAND-PICKED range) replaces Harm Stretch
    ("mamt", "Move Amount", "Move Amt", 0, 0, 200, 100, 5, 1.0, None),
    # the Operator-style envelopes (user 12-04): every node a time and a level; bends -1 .. 1 (0 = even, the S shape)
    ("fep", "Fenv Peak", "FE Peak", 0, -1, 1, 1, 1, 1.0, None),
    ("fee", "Fenv End", "FE End", 0, -1, 1, 0, 1, 1.0, None),
    ("fca", "Fenv Att Bend", "FE A Bend", 0, -1, 1, 0, 1, 1.0, None),
    ("fcd", "Fenv Dec Bend", "FE D Bend", 0, -1, 1, 0, 1, 1.0, None),
    ("fcr", "Fenv Rel Bend", "FE R Bend", 0, -1, 1, 0, 1, 1.0, None),
    ("ai", "Amp Initial", "Amp Init", 0, -60, 0, -60, 4, 1.0, None),
    ("ap", "Amp Peak", "Amp Peak", 0, -60, 0, 0, 4, 1.0, None),
    ("ae", "Amp End", "Amp End", 0, -60, 0, -60, 4, 1.0, None),
    ("aca", "Amp Att Bend", "Amp A Bend", 0, -1, 1, 0, 1, 1.0, None),
    ("acd", "Amp Dec Bend", "Amp D Bend", 0, -1, 1, 0, 1, 1.0, None),
    ("acr", "Amp Rel Bend", "Amp R Bend", 0, -1, 1, 0, 1, 1.0, None),
    # ---- 05a (agreed 12-05): a third bump (flat at 5 octaves, HAND-PICKED), each bump's Q (alt-drag; 0.3 .. 6,
    # HAND-PICKED; 0.83 = the old 0.6-octave width), EQ FOLLOW (0 .. 100 %), the filter's slope (12 / 24 dB per octave)
    ("eq3o", "Bump 3", "Bump 3", 0, -2, 9, 5, 1, 1.0, None),
    ("eq3g", "Bump 3 Gain", "B3 Gain", 0, -18, 18, 0, 4, 1.0, None),
    ("eq1q", "Bump 1 Q", "B1 Q", 0, 0.3, 6, 0.83, 1, 1.0, None),
    ("eq2q", "Bump 2 Q", "B2 Q", 0, 0.3, 6, 0.83, 1, 1.0, None),
    ("eq3q", "Bump 3 Q", "B3 Q", 0, 0.3, 6, 0.83, 1, 1.0, None),
    ("eqfol", "EQ Follow", "EQ Follow", 0, 0, 100, 100, 5, 1.0, None),
    ("fslope", "Filter Slope", "Slope", 2, 0, 2, 0, 0, 1.0, ["12 dB", "24 dB", "48 dB"]),
    # ---- 06a (agreed 12-06): SPREAD, how far around the sound + arc's aim new tones land (octaves; 0.3 .. 4, start 1,
    # HAND-PICKED); its knob sits in the sound wheel's well
    ("spread", "Spread", "Spread", 0, 0.3, 4, 1, 1, 1.0, None),
    # ---- 06b (agreed 12-06, mockup v11): SYNC, the glue every movement pull moves toward (0 .. 70 % = TOGETHER_MAX,
    # agreed 12-05; starts at 0, as a new line did; 08a: a TONE column slider); the FILTER envelope's AMOUNT,
    # Operator-style (its levels are 0 .. 1 of it; -6 .. +6 octaves, starts at +3: HAND-PICKED)
    ("sync", "Sync", "Sync", 0, 0, 100, 0, 5, 1.0, None),   # (12c: 0 .. 100 %; past 70 the notes lock together)
    ("feamt", "Fenv Amount", "FE Amount", 0, -100, 100, 0, 5, 1.0, None),   # 22a (user 12-21: no AMOUNT): unused, kept so old sets open
    # ---- 06c (user 12-07): AMP DRIFT. 08a: unused (the AMP line took its place), kept so old sets keep opening
    ("adrift", "Amp Drift", "Amp Drift", 0, 0, 24, 12, 4, 1.0, None),
    # ---- 08a (agreed 12-08, mockups v13 .. v21): GAIN (-70 = off .. +6 dB, HAND-PICKED; the engine's Engine::gainDb,
    # after everything but the limiter), SPEED (the movement's turn, s; the old fixed GLUE_TURN = 0.14 s, its range the
    # roads' TURN_LO .. TURN_HI), the AMP line's mode, each line's own ORDER
    ("gain", "Gain", "Gain", 0, -70, 18, 0, 4, GAIN_EXP, None),   # (09e, user 12-09: more headroom; was +6)
    ("speed", "Speed", "Speed", 0, 0.05, 0.4, 0.14, 1, 1.0, None),
    ("amode", "Amp Mode", "Amp Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Path", "Seq"]),
    ("morder", "Move Order", "Mv Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
    ("aorder", "Amp Order", "Amp Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
]
# 08a: the three layers' own level envelopes (HARMONIC, INHARMONIC, NOISE), the master AMP's ranges. 08b (user 12-08,
# mockup v22): they start as an amp shape that changes nothing (0 ms up from silence, full, 2 s down: HAND-PICKED so the
# master's release alone ends a note); the FILTER envelope 5 / 600 ms, 85 %, 200 ms, AMOUNT 0 (the user's picture)
for pre, longp, shortp in (("h", "Harm", "H"), ("j", "Inh", "I"), ("n", "Noise", "N")):
    PARAMS += [
        (pre + "i", f"{longp} Initial", f"{shortp} Init", 0, -60, 0, -60, 4, 1.0, None),
        (pre + "a", f"{longp} Attack", f"{shortp} Att", 0, 0, 10000, 0, 2, MS, None),
        (pre + "p", f"{longp} Peak", f"{shortp} Peak", 0, -60, 0, 0, 4, 1.0, None),
        (pre + "d", f"{longp} Decay", f"{shortp} Dec", 0, 0, 10000, 300, 2, MS, None),
        (pre + "s", f"{longp} Sustain", f"{shortp} Sus", 0, -60, 0, 0, 4, 1.0, None),
        (pre + "r", f"{longp} Release", f"{shortp} Rel", 0, 0, 10000, 2000, 2, MS, None),
        (pre + "e", f"{longp} End", f"{shortp} End", 0, -60, 0, -60, 4, 1.0, None),
        (pre + "ca", f"{longp} Att Bend", f"{shortp} A Bend", 0, -1, 1, 0, 1, 1.0, None),
        (pre + "cd", f"{longp} Dec Bend", f"{shortp} D Bend", 0, -1, 1, 0, 1, 1.0, None),
        (pre + "cr", f"{longp} Rel Bend", f"{shortp} R Bend", 0, -1, 1, 0, 1, 1.0, None),
    ]
# ---- 08b (user 12-08, mockup v22: "I expect higher to be fast"): SPEED as a rate, 0.35x .. 2.8x of the committed wobble
# (the same span as 0.4 .. 0.05 s), 1.00x in the middle of the slider (RATE_EXP); replaces Speed (s), which stays unused
# so old sets keep opening (their SPEED starts at 1.00x)
# 12h (agreed 12-13): DRIFT 0 .. 50 ct with 10 ct at 40 % of the knob (10 / 50 = 0.4 ^ DRIFT_EXP); SHIMMER 0 .. 50 ct
# with 10 ct at its middle (10 / 50 = 0.5 ^ SHIM_EXP); sshaper.sound.js draws the same
DRIFT_EXP = 1.7565
SHIM_EXP = 2.3219
RATE_EXP = 1.914   # (1 - 0.35) / (2.8 - 0.35) = 0.5 ^ RATE_EXP: 1.00x at the middle; sshaper.sound.js draws the same
PARAMS += [("rate", "Move Speed", "Rate", 0, 0.35, 2.8, 1.0, 1, RATE_EXP, None)]
# 08b (user 12-08): SOUND's gesture mode, WHEEL | SWEEP (the circle draws the switch and sends "p smode"); hidden
PARAMS += [("smode", "Sound Gesture", "Gesture", 2, 0, 1, 0, 0, 1.0, ["Wheel", "Sweep"])]
# 08c (agreed 12-08, mockup v23): each layer's LO and HI cut, fixed Hz (20 Hz / 20 kHz: off, the engine's CUT_LO_OFF /
# CUT_HI_OFF), each 12 or 24 dB per octave (hidden: the strip's buttons set them)
CUT_EXP = 3.0   # HAND-PICKED: 300 Hz at a quarter of the box's travel, 2.5 kHz at half
for pre, longp, shortp in (("h", "Harm", "H"), ("j", "Inh", "I"), ("n", "Noise", "N")):
    PARAMS += [
        (pre + "lc", f"{longp} Low Cut", f"{shortp} Lo Cut", 0, 20, 20000, 20, 3, CUT_EXP, None),
        (pre + "hc", f"{longp} High Cut", f"{shortp} Hi Cut", 0, 20, 20000, 20000, 3, CUT_EXP, None),
        (pre + "lcs", f"{longp} Low Cut Slope", f"{shortp} Lo Slope", 2, 0, 2, 0, 0, 1.0, ["12 dB", "24 dB", "48 dB"]),
        (pre + "hcs", f"{longp} High Cut Slope", f"{shortp} Hi Slope", 2, 0, 2, 0, 0, 1.0, ["12 dB", "24 dB", "48 dB"]),
    ]
CUT_NAMES = [p[0] for p in PARAMS[-12:]]
# 11a (agreed 12-10 .. 12-11, mockup tone_panel_proposal_v3): the harmonic layer's level (12d: harmonics 2 and up only, the fundamental untouched; as the
# other two); DRIFT, each note's tones a few random cents apart (0 .. 10 ct, HAND-PICKED top); WIDTH; the high-pass
# (octaves over the note, -2 = off at the EQ's left end; its own 12 / 24 dB, hidden: the FILTER page's buttons); each
# lane's POSITION (0 .. 100 % of the lane: its Drag cursor, automatable; hidden, the line display's knobs). New sets and
# old ones start them at 0 / off: an old set sounds as before.
PARAMS += [
    ("harm", "Harmonic", "Harmonic", 0, -24, 12, 0, 4, 1.0, None),
    ("drift", "Drift", "Drift", 0, 0, 50, 0, 1, DRIFT_EXP, None),   # (12h: 0 .. 50 ct, curved, user 12-13)
    ("width", "Width", "Width", 0, 0, 100, 0, 5, 1.0, None),
    ("hpo", "High-pass", "High-pass", 0, -2, 10, -2, 1, 1.0, None),
    ("hps", "High-pass Slope", "HP Slope", 2, 0, 2, 0, 0, 1.0, ["12 dB", "24 dB", "48 dB"]),
    ("tpos", "Timbre Position", "T Pos", 0, 0, 100, 0, 5, 1.0, None),
    ("mpos", "Pitch Mod Position", "PM Pos", 0, 0, 100, 0, 5, 1.0, None),
    ("apos", "Amp Position", "Amp Pos", 0, 0, 100, 0, 5, 1.0, None),
]
# 12c (user 12-12: "yeah, lets do that"): SHIMMER, each sine's own slow wander, 0 .. 25 ct (HAND-PICKED top, synth.h
# SHIMMER_MAX); 0 in old sets: an old set sounds as before
# 12h (user 12-13 10:10, the 2-copy plan agreed): SHIMMER 0 .. 50 ct (synth.h SHIMMER_MAX), 10 ct at mid-travel
PARAMS += [("shim", "Shimmer", "Shimmer", 0, 0, 50, 0, 1, SHIM_EXP, None)]
# 12h (user 12-13, new_layout_v3): the SHAPE lanes REVOICE, VOWEL, SIEVE (15b: FM) (each its mode, ORDER and POSITION, as the BODY
# lanes'); REVOICE's KEY (C .. B) and SCALE (off = no snapping, the default: user 12-13 13:58; shape.h scaleName); PITCH,
# -48 .. +48 st (user 12-13: "+- 48 of course"), 0 in old sets: an old set sounds as before
SHAPE_LANES = (("rv", "Revoice", "Rv"), ("vw", "Vowel", "Vw"), ("sv", "FM", "FM"))   # (15b: FM in SIEVE's place; its messages keep the name sv)
for pre, longp, shortp in SHAPE_LANES:
    PARAMS += [(pre + "mode", f"{longp} Mode", f"{shortp} Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Path", "Seq"]),
               (pre + "order", f"{longp} Order", f"{shortp} Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
               (pre + "pos", f"{longp} Position", f"{shortp} Pos", 0, 0, 100, 0, 5, 1.0, None)]
KEYS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
SCALES = ["off", "maj", "min", "dor", "mixo", "pent+", "pent-", "chrom"]   # (user 12-13 15:35: "shorten the names")
PARAMS += [("skey", "Key", "Key", 2, 0, 11, 0, 0, 1.0, KEYS),
           ("sscale", "Scale", "Scale", 2, 0, 7, 0, 0, 1.0, SCALES),
           ("pitch", "Pitch", "Pitch", 0, -48, 48, 0, 1, 1.0, None)]
# 15c (user 12-15, mockup redesign_v4): FM STRENGTH 0 .. 200 % ("let's try to 200 % as a test") and VOWEL STRENGTH
# -200 .. 200 % (bipolar: below 0 the curve turns over), each in its lane's slot; 100 % in old sets: as before
PARAMS += [("fmamt", "FM Strength", "FM Str", 0, 0, 200, 100, 5, 1.0, None),
           ("vowamt", "Vowel Strength", "Vow Str", 0, -200, 200, 100, 5, 1.0, None)]
# 15d (user 12-15, mockup redesign_v5): RATE, every Road / Seq interval 0.25 .. 4 x (1.00x at the knob's middle:
# LRATE_EXP); REVOICE's CURVE -100 .. 100 % (-100 a step at the start, +100 a step at the end, 0 even, as before);
# 1x and 0 in old sets: an old set plays as before
LRATE_EXP = 4.0875   # (1 - 1/16) / (16 - 1/16) = 0.5 ^ LRATE_EXP; sshaper.sound.js draws the same (user 12-15 20:29: "x16 both ways"; was 0.25 .. 4)
PARAMS += [("lrate", "Lane Rate", "Lane Rate", 0, 0.0625, 16, 1, 1, LRATE_EXP, None),
           ("rvcurve", "Revoice Curve", "Rv Curve", 0, -100, 100, 0, 5, 1.0, None)]
# 21a (the EDIT page, user 12-16 .. 12-21, mockups edit_v1 .. v9): each lane's CURVE (-100 .. 100 %; REVOICE's is
# rvcurve, above), RATE (1/16 .. 16 x, times the global RATE, 1x at mid-travel), OFFSET (its Seq's start, a share of its
# steps, 0 .. 100 %) and MUTE (not TIMBRE: its sound bypassed, the lane plays on); the master's LANES: CURVE AMT
# (scales every lane's CURVE; 100 % = as set) and OFFSET (added to every lane's). 0 / 1x / off / 100 % in old sets: an
# old set plays as before
LANE_LONG = (("t", "Timbre"), ("m", "Pitch Mod"), ("a", "Amp"), ("rv", "Revoice"), ("vw", "Vowel"), ("sv", "FM"))
for pre, longp in LANE_LONG:
    if pre != "rv":
        PARAMS.append((pre + "curve", f"{longp} Curve", f"{pre.upper()} Curve", 0, -100, 100, 0, 5, 1.0, None))
for pre, longp in LANE_LONG:
    PARAMS.append((pre + "lr", f"{longp} Rate", f"{pre.upper()} Rate", 0, 0.0625, 16, 1, 1, LRATE_EXP, None))
for pre, longp in LANE_LONG:
    PARAMS.append((pre + "off", f"{longp} Offset", f"{pre.upper()} Offset", 0, 0, 100, 0, 5, 1.0, None))
for pre, longp in LANE_LONG[1:]:
    PARAMS.append((pre + "mute", f"{longp} Mute", f"{pre.upper()} Mute", 2, 0, 1, 0, 0, 1.0, ["Off", "On"]))
PARAMS += [("gcurve", "Curve Amount", "Curve Amt", 0, -100, 100, 100, 5, 1.0, None),
           ("goff", "Offset", "Offset", 0, 0, 100, 0, 5, 1.0, None)]
# 22a (user 12-21, mockup tabs_v4): each lane's RANGE but TIMBRE's (user 22:46: "timbre doesnt need an extra cutoff"):
# LO / HI fixed Hz (20 Hz / 20 kHz: off, the engine's CUT_LO_OFF / CUT_HI_OFF; user 20:07: they start there, 12 dB),
# their slopes 12 / 24 / 48 dB (hidden: EDIT's slope boxes set them). GLIDE (user 19:55 .. 20:07): 0 .. 2 s, legato,
# chords note to note; its travel curved as Live's time knobs (200 ms at the middle: GLIDE_EXP). Old sets: off
RANGE_NAMES = []
for pre, longp in LANE_LONG[1:]:
    PARAMS += [(pre + "rlo", f"{longp} Range Low", f"{pre.upper()} Rng Lo", 0, 20, 20000, 20, 3, CUT_EXP, None),
               (pre + "rhi", f"{longp} Range High", f"{pre.upper()} Rng Hi", 0, 20, 20000, 20000, 3, CUT_EXP, None),
               (pre + "rlos", f"{longp} Range Low Slope", f"{pre.upper()} Rng Lo Sl", 2, 0, 2, 0, 0, 1.0, ["12 dB", "24 dB", "48 dB"]),
               (pre + "rhis", f"{longp} Range High Slope", f"{pre.upper()} Rng Hi Sl", 2, 0, 2, 0, 0, 1.0, ["12 dB", "24 dB", "48 dB"])]
    RANGE_NAMES += [pre + "rlo", pre + "rhi", pre + "rlos", pre + "rhis"]
GLIDE_EXP = 3.3219   # 2000 * 0.5 ^ GLIDE_EXP = 200 ms; sshaper.edit.js draws the same
PARAMS += [("glide", "Glide", "Glide", 0, 0, 2000, 0, 9, GLIDE_EXP, None)]
LANE_CURVE = ["tcurve", "mcurve", "acurve", "rvcurve", "vwcurve", "svcurve"]   # (lane order: the engine's)
LANE_RATE = [p + "lr" for p, _ in LANE_LONG]
LANE_OFF = [p + "off" for p, _ in LANE_LONG]
LANE_MUTE = [None] + [p + "mute" for p, _ in LANE_LONG[1:]]
NAMES = [p[0] for p in PARAMS]
proute = obj("route " + " ".join(NAMES), (40, 760, 1400, 22), ins=2, outs=len(NAMES) + 1)
for r in [lroute, hroute, froute, lsroute, aroute, edroute, scroute] + eroutes:
    wire(r, 0, proute, 0)
wire(eng, 8, proute, 0)   # 05a: Reset and its Undo set the parameters ("<name> <value>")
# 05a: every parameter's default, for Reset (sent at load, before the parameters' own values)
dflt = msg("defaults " + " ".join(f"{p[0]} {p[6]:g}" for p in PARAMS if p[0] not in ("page", "smode")), (200, 50, 300, 22))
wire(tinit, 2, dflt, 0); wire(dflt, 0, eng, 0)

# ---- the visible Live controls: see-through, over the jsui that draws them (their places from its constants)
SLIDER = dict(showname=0, shownumber=1, relative=0, slidercolor=CLEAR, textcolor=CLEAR, tricolor=CLEAR, trioncolor=CLEAR,
              tribordercolor=CLEAR, focusbordercolor=CLEAR, modulationcolor=CLEAR)   # (13d: Live's number on, see-through: typed values work)
NUMBOX = dict(appearance=0, activebgcolor=CLEAR, activeslidercolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR,
              textcolor=CLEAR, tricolor=CLEAR, tricolor2=CLEAR, activetricolor=CLEAR, activetricolor2=CLEAR,
              lcdcolor=CLEAR, lcdbgcolor=CLEAR, inactivelcdcolor=CLEAR)
# 08b / 08c: the A / D / S / R boxes draw their own value, in the views' text colour (Menlo 6), see-through otherwise
ADSR_BOX = dict(NUMBOX, textcolor=c255(0xef, 0xee, 0xef), fontname="Menlo", fontsize=6.0,
                textjustification=2)   # 15d (user 12-15: the numbers sat centred and low): right-aligned, as the mockup
NUM_LIFT = 1.5   # 15d: Live's box a little shorter at the bottom, so its number sits higher, level with the drawn letter
TAB = dict(bgcolor=CLEAR, bgoncolor=CLEAR, activebgcolor=CLEAR, activebgoncolor=CLEAR, bordercolor=CLEAR,
           focusbordercolor=CLEAR, textcolor=CLEAR, textoncolor=CLEAR, activetextcolor=CLEAR, activetextoncolor=CLEAR,
           spacing_x=0.0, spacing_y=0.0)
# 13b (RULEBOOK "Knobs: the standard for every device"): a Vertical live.dial with every colour at alpha 0, no
# triangle, no name, its number on (its click area: the ring and the number)
KNOB = dict(appearance=0, activedialcolor=CLEAR, dialcolor=CLEAR, activefgdialcolor=CLEAR, fgdialcolor=CLEAR,
            activeneedlecolor=CLEAR, needlecolor=CLEAR, textcolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR,
            panelcolor=CLEAR, tricolor=CLEAR, color=CLEAR, triangle=0, showname=0, shownumber=1)
TINY = dict(KNOB, appearance=1, shownumber=0)   # 15c: the list's POS knobs, Live's Tiny dial (~15 px), no number
# KEY / SCALE (12h): live.menus drawn by Live, see-through box, in the views' text colours (the list draws the box)
MENU = dict(bgcolor=CLEAR, activebgcolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR, textcolor=CLEAR,
            tricolor=CLEAR,   # 22a (user 12-21: the value "isnt centered"): see-through, sshaper.edit.js draws the value and arrow
            fontname="Ableton Sans Medium", fontsize=7.0,
            textjustification=0)   # 15d (user 12-15: the KEY / SCALE values sat off and small): larger, the words' face, on the left
CONTROLS = {}   # name -> (maxclass, presentation rect, attributes, pages (None: every page), host rect)
ALWAYS = None
# the sound column's knobs (15c): sshaper.sound.js KN, KX, KY (computed there from its grid: the same sums here)
KN = re.findall(r'"(\w+)"', re.search(r"var KN = \[(.*?)\];", SOUND_JS).group(1))
KC, KR = jsconst(SOUND_JS, "KC"), jsconst(SOUND_JS, "KR")
SX0, SCW, SY0 = (jsconst(SOUND_JS, k) for k in ("SX0", "SCW", "SY0"))
assert re.search(r"SCH = 137 / 3;", SOUND_JS)
SCH = 137 / 3
RING_R, RING_DY, DIAL_TOP, DIAL_W, DIAL_H = (jsconst(SOUND_JS, k) for k in ("RING_R", "RING_DY", "DIAL_TOP", "DIAL_W", "DIAL_H"))
LH_W = jsconst(SOUND_JS, "LH_W")
def snd_cx(c): return SX0 + SCW * (c + 0.5) + (LH_W if c >= 1 else 0)   # (sshaper.sound.js cx: 21a, TONE LH_W wider)
for n, c, r in zip(KN, KC, KR):
    cx, cy = snd_cx(c), SY0 + SCH * r + RING_DY
    CONTROLS[n] = ("live.dial", (SOUNDCOL_R[0] + cx - DIAL_W / 2, SOUNDCOL_R[1] + cy - RING_R - DIAL_TOP, DIAL_W, DIAL_H), KNOB, ALWAYS, SOUNDCOL_R)
# the A / D / S / R boxes (sshaper.adsr.js): two rows of two in each envelope's well
FILTER_ADSR = [["fea", "fed", "feh", "fer"]]
AMP_ADSR = [["ha", "hd", "hs", "hr"], ["ja", "jd", "js", "jr"], ["na", "nd", "ns", "nr"], ["aa", "ad", "as", "ar"]]
ADSR_NAMES = set(sum(FILTER_ADSR + AMP_ADSR, []))
BOX_Y, BOX_H, BOX_IN, BOX_GAP = (jsconst(ADSR_JS, k) for k in ("BOX_Y", "BOX_H", "BOX_IN", "BOX_GAP"))
for envs, wxs, ww, strip, page in ((FILTER_ADSR, jsconst(ADSR_JS, "FILTER_WX"), jsconst(ADSR_JS, "FILTER_WW"), FSTRIP_R, FILTER),
                                   (AMP_ADSR, jsconst(ADSR_JS, "AMP_WX"), jsconst(ADSR_JS, "AMP_WW"), ASTRIP_R, AMP)):
    bw = (ww - 2 * BOX_IN - BOX_GAP) / 2
    for e, (names, wx) in enumerate(zip(envs, wxs)):
        rows = BOX_Y if strip is FSTRIP_R else (jsconst(ADSR_JS, "AMP_BOX_Y") if e < 3 else jsconst(ADSR_JS, "MASTER_BOX_Y"))
        for k, n in enumerate(names):
            CONTROLS[n] = ("live.numbox", (strip[0] + wx + BOX_IN + (k % 2) * (bw + BOX_GAP), strip[1] + rows[k // 2], bw - 2, BOX_H - NUM_LIFT),
                           ADSR_BOX, page, strip)
# 21a (user 12-16, mockup edit_v5): each layer's HI (top) and LO cut boxes beside its TONE dial (sshaper.sound.js
# CUT_X, cutY): a see-through Live number box over each (the view draws its value, "20k"; the slope boxes are the view's)
CUT_X, CUT_W, CUT_H, CUT_DY = (jsconst(SOUND_JS, k) for k in ("CUT_X", "CUT_W", "CUT_H", "CUT_DY"))
assert re.search(r"function cutY\(r, k\) \{ return cy\(r\) \+ RING_DY - 12\.5 \+ k \* CUT_DY; \}", SOUND_JS)
for r, pre in enumerate("hjn"):
    for k, n in enumerate((pre + "hc", pre + "lc")):
        CONTROLS[n] = ("live.numbox", (SOUNDCOL_R[0] + CUT_X, SOUNDCOL_R[1] + SY0 + SCH * r + RING_DY - 12.5 + k * CUT_DY, CUT_W, CUT_H), NUMBOX, ALWAYS, SOUNDCOL_R)
# KEY FOLLOW (sshaper.follow.js): EQ, and (21a) the inharmonic and noise layers' follow, each a see-through slider
_sx, _sw, _sh = (jsconst(FOLLOW_JS, k) for k in ("SX", "SW", "SH"))
for n, y in zip(("eqfol", "finh", "fnoise"), [jsconst(FOLLOW_JS, "SY")] + jsconst(FOLLOW_JS, "FY")):
    CONTROLS[n] = ("live.slider", (FOLLOW_R[0] + _sx, FOLLOW_R[1] + y, _sw, _sh), dict(SLIDER, orientation=1, shownumber=0), FILTER, FOLLOW_R)

# varnames: the old parameters keep theirs (their long names); new ones get sh_<name> (the scripts use them)
VARNAME = {p[0]: (p[1] if p[0] in ("mode", "order", "fade", "inh", "noise") else "sh_" + p[0]) for p in PARAMS}
# 15c: the lane list and the tool column (sshaper.list.js): each lane's POS knob on its row (SOUND and RANDOM pages);
# the picked lane's mode, ORDER and extra slot in the tool column, shown by the list (one lane's set at a time)
L = {k: jsconst(LIST_JS, k) for k in ("LIST_X1", "POS_DX", "POS_W", "POS_H", "RH", "RG", "GG", "IN_X", "IN_W", "MODE_Y", "ORDER_Y",
                                       "SEG_H", "TOOL_X0", "TOOL_X1", "LIST_X0", "MUTE_DX", "MUTE_S")}
ROW_LANE = [int(v) for v in jsconst(LIST_JS, "ROW_LANE")]
def list_row_y(r): return r * (L["RH"] + L["RG"]) + (L["GG"] - L["RG"] if r >= 4 else 0)
def at_list(r): return (LIST_R[0] + r[0], LIST_R[1] + r[1], r[2], r[3])
LANE_P = (("mode", "order", "tpos"), ("mmode", "morder", "mpos"), ("amode", "aorder", "apos"),
          ("rvmode", "rvorder", "rvpos"), ("vwmode", "vworder", "vwpos"), ("svmode", "svorder", "svpos"))
DYNAMIC = set()
LANE_SET = {}   # a dynamic control -> its lane (only one lane's set shows at a time)
# 21a: the M (mute) on every lane but TIMBRE. 22a (user 12-21: every mute was on at load): a hidden parameter the list
# sets by a click (a live.text toggle flipped at load, by the bang that sends every parameter its value)
# 21a: the EDIT page (sshaper.edit.js): each lane's row of cells, every one a see-through Live control
E = {k: jsconst(EDIT_JS, k) for k in ("RH", "RG", "GG", "CH", "CX", "CW", "RX", "RW", "OX", "OW", "LX", "LW", "KEY_LW", "GRX", "GRW", "GSW", "GRG")}
assert E["RH"] == L["RH"] and E["RG"] == L["RG"] and E["GG"] == L["GG"] and jsconst(EDIT_JS, "ROW_LANE") == jsconst(LIST_JS, "ROW_LANE")
def at_edit(r): return (EDIT_R[0] + r[0], EDIT_R[1] + r[1], r[2], r[3])
SLIDER_H = dict(SLIDER, orientation=1)
for l in range(6):
    cy = list_row_y(ROW_LANE.index(l)) + (E["RH"] - E["CH"]) / 2
    CONTROLS[LANE_CURVE[l]] = ("live.slider", at_edit((E["CX"], cy, E["CW"], E["CH"])), SLIDER_H, EDIT, EDIT_R)
    CONTROLS[LANE_RATE[l]] = ("live.numbox", at_edit((E["RX"], cy, E["RW"], E["CH"])), NUMBOX, EDIT, EDIT_R)
    CONTROLS[LANE_OFF[l]] = ("live.numbox", at_edit((E["OX"], cy, E["OW"], E["CH"])), NUMBOX, EDIT, EDIT_R)
    if l in (0, 1, 4, 5):   # the slot's slider (the view draws its word, fill and value; 22a: PITCH MOD's GLIDE)
        CONTROLS[{0: "fade", 1: "glide", 4: "vowamt", 5: "fmamt"}[l]] = ("live.slider", at_edit((E["LX"], cy, E["LW"], E["CH"])), SLIDER_H, EDIT, EDIT_R)
    if l > 0:            # 22a: RANGE's LO and HI number boxes (sshaper.edit.js rboxX: the view draws the value and the slope)
        for k, n in enumerate((LANE_LONG[l][0] + "rlo", LANE_LONG[l][0] + "rhi")):
            CONTROLS[n] = ("live.numbox", at_edit((E["GRX"] + k * (E["GRW"] + 1 + E["GSW"] + E["GRG"]), cy, E["GRW"], E["CH"])), NUMBOX, EDIT, EDIT_R)
    if l == 3:           # KEY / SCALE: two menus, each right of its word (the view draws the boxes; 22a: and the values)
        mw, mlw = jsconst(EDIT_JS, "MENU_W"), jsconst(EDIT_JS, "MENU_LW")
        assert mw[0] + 2 + mw[1] == E["LW"], "22a: KEY and SCALE fill the slot"
        for k, n in enumerate(("skey", "sscale")):
            CONTROLS[n] = ("live.menu", at_edit((E["LX"] + k * (mw[0] + 2) + mlw[k], cy + 1, mw[k] - mlw[k] - 1, E["CH"] - 2)), MENU, EDIT, EDIT_R)
for l, (mn, on, pn) in enumerate(LANE_P):
    r = ROW_LANE.index(l)
    cy = list_row_y(r) + L["RH"] / 2 + 0.5
    CONTROLS[pn] = ("live.dial", at_list((L["LIST_X1"] - L["POS_DX"] - L["POS_W"] / 2, cy - L["POS_H"] / 2, L["POS_W"], L["POS_H"])), TINY, LIST_PAGES, LIST_R)
    CONTROLS[mn] = ("live.tab", at_list((L["IN_X"], L["MODE_Y"], L["IN_W"], L["SEG_H"])), dict(multiline=0, num_lines_patching=1, num_lines_presentation=1, **TAB), SOUND, LIST_R)
    CONTROLS[on] = ("live.tab", at_list((L["IN_X"], L["ORDER_Y"], L["IN_W"], L["SEG_H"])), dict(multiline=0, num_lines_patching=1, num_lines_presentation=1, **TAB), SOUND, LIST_R)
    for n in [mn, on]:
        DYNAMIC.add(n); LANE_SET[n] = l
for n, c in CONTROLS.items():
    if n in DYNAMIC or c[3] is ALWAYS:
        continue
    add_page(VARNAME[n], c[3])
EQ_NAMES = [n for n in NAMES[NAMES.index("eqlo"):NAMES.index("gain")]
            if n not in ("mamt", "eqfol", "fslope", "spread", "sync", "adrift", "speed")]
LANEV = [eng, lin, listv, edv]   # (21a: EDIT dims a lane's cells by its mode; GLOBAL lights the common one)
TARGETS = {"mode": LANEV, "mmode": LANEV, "amode": LANEV, "order": LANEV, "morder": LANEV, "aorder": LANEV,
           "fade": LANEV, "page": [hdr, amenu, listv],
           "inh": [eng, sndc], "noise": [eng, sndc], "harm": [eng, sndc], "mamt": [eng, sndc], "speed": [eng], "rate": [eng, sndc],
           "sync": [eng, sndc], "gain": [eng, sndc], "finh": [eng, fol], "fnoise": [eng, fol], "anchor": [eng, fol, eqv, amenu],
           "eqfol": [eng, eqv, fol], "fslope": [eng, eqv, fol, hdr], "spread": [eng], "adrift": [eng], "smode": [],
           "drift": [eng, sndc], "width": [eng, sndc], "hpo": [eng, eqv], "hps": [eng, eqv, fol],
           "tpos": [eng, lin, listv], "mpos": [eng, lin, listv], "apos": [eng, lin, listv], "shim": [eng, sndc],
           "rvmode": LANEV, "vwmode": LANEV, "svmode": LANEV, "rvorder": LANEV, "vworder": LANEV, "svorder": LANEV,
           "rvpos": [eng, lin, listv], "vwpos": [eng, lin, listv], "svpos": [eng, lin, listv],
           "skey": [eng, edv], "sscale": [eng, edv], "pitch": [eng, sndc], "glide": [eng, edv],
           "fmamt": [eng, edv], "vowamt": [eng, edv], "lrate": [eng, sndc], "rvcurve": [eng, edv],
           "gcurve": [eng, sndc], "goff": [eng, sndc]}
TARGETS["fade"] = [eng, lin, edv]
for n in LANE_CURVE + LANE_RATE + LANE_OFF:   # 21a
    TARGETS.setdefault(n, [eng, edv])
for n in LANE_MUTE[1:]:
    TARGETS[n] = [eng, listv]
for n in RANGE_NAMES:   # 22a
    TARGETS[n] = [eng, edv]
for n in EQ_NAMES:   # the EQ's, the FILTER envelope's and the master AMP envelope's
    TARGETS[n] = [eng, eqv if n.startswith("eq") else (fenv if n.startswith("fe") or n[0] == "f" else ampv)]
    if n in ("eqfo", "eqfr"):
        TARGETS[n].append(hdr)
for n in NAMES[NAMES.index("aorder") + 1:NAMES.index("rate")]:   # the layers' envelopes
    TARGETS[n] = [eng, ampv]
for n in CUT_NAMES:   # 08c: the cuts (21a: TONE draws their values and slopes)
    TARGETS[n] = [eng, sndc]
assert set(TARGETS) == set(NAMES), set(NAMES) ^ set(TARGETS)
# 12h (user 12-13: "limit the undo to the absolute minimum"): the page is a Hidden parameter
HIDDEN_PARAMS = ("page",)
dials = {}
for i, (name, longn, short, ptype, lo, hi, init, ustyle, expo, enum) in enumerate(PARAMS):
    px, py = 40 + (i % 16) * 90, 1300 + (i // 16) * 110
    cls, extra, units = "live.dial", {}, None
    if (name in CUT_NAMES or name in RANGE_NAMES) and ustyle == 3:   # 08c: the cut boxes read plain whole Hz ("300", "20000": "20.0 kHz" does not fit)
        ustyle, units = 9, "%.0f"
    if name in ("drift", "shim"):   # (11a) DRIFT and (12c) SHIMMER read cents ("3.0 ct")
        ustyle, units = 9, "%.1f ct"
    if name == "glide":   # (22a) GLIDE reads whole ms
        units = "%.0f ms"
    if name == "pitch":   # (12h) PITCH (15c: TRANSPOSE) reads semitones, one decimal ("12.0 st")
        ustyle, units = 9, "%.1f st"
    if name in ADSR_NAMES and ustyle == 2:   # 08c (user 12-08): the boxes read whole ms ("5 ms", "1500 ms"), Custom units
        ustyle, units = 9, "%.0f ms"   # (Live's unit styles: 0 Int, 1 Float, 2 Time, 3 Hertz, 4 dB, 5 %, 6 Pan, 7 Semitones, 8 MIDI, 9 Custom)
    if name in CONTROLS:
        cls, pres, look, page, _ = CONTROLS[name]
        shown0 = page is ALWAYS or (SOUND in on_pages(page) and name not in DYNAMIC)
        extra = dict(presentation=1, presentation_rect=[float(v) for v in pres], **look, **({} if shown0 else {"hidden": 1}))
    d = box(cls, (px, py, 44, 48), ins=1, outs=2, outtypes=["", "float"], varname=VARNAME[name], parameter_enable=1,
            saved_attribute_attributes=valueof(longn, short, ptype, lo, hi, init, ustyle, exponent=expo, enum=enum, units=units,
                                               invisible=2 if name in HIDDEN_PARAMS else 0), **extra)
    wire(proute, i, d, 0)
    pre = obj(f"prepend {name}", (px, py + 55, 80, 22))
    wire(d, 0, pre, 0)
    for t in TARGETS[name]:
        wire(pre, 0, t, 0)
    dials[name] = d
for d in dials.values():
    wire(tinit, 1, d, 0)   # at load: every parameter's value to the engine, the displays and the views

# the NOTE menu goes last, so it is in front of every Live control while shown
boxes.append(boxes.pop(next(i for i, b in enumerate(boxes) if b["box"]["id"] == amenu)))

# the page: show one page's boxes, hide the others' ([thispatcher] scripting by varname)
byid0 = {b["box"]["varname"]: b["box"]["presentation_rect"] for b in boxes if b["box"].get("varname") in PAGE_RECT}
psel = obj("sel " + " ".join(str(k) for k in range(NPAGES)), (1050, 1200, 60, 22), ins=2, outs=NPAGES + 1)
wire(dials["page"], 0, psel, 0)
tpat = obj("thispatcher", (1050, 1290, 80, 22), ins=1, outs=2)
for k in range(NPAGES):
    others = sorted({v for j in range(NPAGES) if j != k for v in PAGES[j]} - set(PAGES[k]))   # (SOUND and RANDOM share the list)
    resize = [f"script sendbox {v} presentation_rect " + " ".join(f"{x:g}" for x in r.get(k, byid0[v]))
              for v, r in PAGE_RECT.items()]   # (15d: the list alone on FILTER / AMP)
    m = msg(", ".join([f"script show {v}" for v in PAGES[k]] + [f"script hide {v}" for v in others] + resize), (1050 + k * 320, 1230, 300, 22))
    wire(psel, k, m, 0); wire(m, 0, tpat, 0)
wire(aroute, 1, tpat, 0)   # the menu's "script show / hide sh_amenu" (and the dials under it)
wire(listv, 0, tpat, 0)    # (15c) the list shows the picked lane's controls



patcher = {
    "patcher": {
        "fileversion": 1,
        "appversion": {"major": 8, "minor": 6, "revision": 4, "architecture": "x64", "modernui": 1},
        "classnamespace": "box",
        "rect": [60.0, 60.0, 1300.0, 950.0],
        "openrect": [0.0, 0.0, float(DEVICE_W), float(DEV_H)],
        "bglocked": 0, "openinpresentation": 1,
        "default_fontsize": 10.0, "default_fontface": 0, "default_fontname": "Arial Bold",
        "gridonopen": 1, "gridsize": [8.0, 8.0], "gridsnaponopen": 1, "objectsnaponopen": 1,
        "statusbarvisible": 2, "toolbarvisible": 1, "boxanimatetime": 200, "enablehscroll": 1,
        "enablevscroll": 1, "devicewidth": float(DEVICE_W), "description": "Sshaper",
        "digest": "", "tags": "", "style": "", "subpatcher_template": "",
        "boxes": boxes, "lines": lines,
        "dependency_cache": [{"name": f"sshaper.{j}.js", "bootpath": ".", "patcherrelativepath": ".", "type": "TEXT", "implicit": 1}
                             for j in JS_FILES] +
                            [{"name": f"{x}.mxo", "type": "iLaX"} for x in ("sshaper~", "sshaper.line", "sshaper.eq", "sshaper.show")],
        "latency": LATENCY, "is_mpe": 0, "minimum_live_version": "", "minimum_max_version": "",
        "platform_compatibility": 0,
        "project": {
            "version": 1, "creationdate": 3590052493, "modificationdate": 3590052493,
            "viewrect": [0.0, 0.0, 300.0, 500.0], "autoorganize": 1, "hideprojectwindow": 1,
            "showdependencies": 1, "autolocalize": 0, "contents": {"patchers": {}},
            "layout": {}, "searchpath": {}, "detailsvisible": 0,
            "amxdtype": int.from_bytes(b"iiii", "big"), "readonly": 0, "devpathtype": 0, "devpath": ".",
            "sortmode": 0, "viewmode": 0, "includepackages": 0,
        },
        "autosave": 0,
    }
}


def amxd(patch_json: bytes, devtype: bytes = b"iiii") -> bytes:
    """Unfrozen device container: ampf(type) + meta + ptch(JSON, NUL-terminated), little-endian lengths.
    Type "iiii" = instrument."""
    body = patch_json + b"\x00"
    return (b"ampf" + struct.pack("<I", 4) + devtype +
            b"meta" + struct.pack("<I", 4) + struct.pack("<I", 0) +
            b"ptch" + struct.pack("<I", len(body)) + body)


def overlap(a, b):
    return a[0] < b[0] + b[2] and b[0] < a[0] + a[2] and a[1] < b[1] + b[3] and b[1] < a[1] + a[3]



def check():
    ids = {b["box"]["id"] for b in boxes}
    byid = {b["box"]["id"]: b["box"] for b in boxes}
    for l in lines:
        s, d = l["patchline"]["source"], l["patchline"]["destination"]
        assert s[0] in ids and d[0] in ids, l
        assert s[1] < byid[s[0]]["numoutlets"], (byid[s[0]].get("text"), s)
        assert d[1] < byid[d[0]]["numinlets"], (byid[d[0]].get("text"), d)
    for b in boxes:
        r = b["box"].get("presentation_rect")
        if r:
            assert r[0] >= 0 and r[1] >= 0 and r[0] + r[2] <= DEVICE_W + 0.01 and r[1] + r[3] <= DEV_H + 0.01, (b["box"].get("text"), r)
    for b in boxes:   # every name shared inside a device starts with --- (duplicates must never crosstalk)
        t = b["box"].get("text", "")
        if b["box"]["maxclass"] == "newobj" and re.match(r"^(send|s|receive|r|buffer~|dict|value|v|table)\b", t):
            assert " ---" in t, f"shared name without ---: {t}"
    longnames = [b["box"]["saved_attribute_attributes"]["valueof"]["parameter_longname"]
                 for b in boxes if b["box"].get("parameter_enable") == 1]
    assert len(longnames) == len(set(longnames)) == len(PARAMS) + STORES, f"Live parameter names: {longnames}"
    for b in boxes:   # RULEBOOK: a pattr's parameter mode in saved_object_attributes, blob, Stored Only, no initial
        if b["box"].get("text", "").startswith("pattr "):
            v = b["box"]["saved_attribute_attributes"]["valueof"]
            assert b["box"]["saved_object_attributes"]["parameter_enable"] == 1 and v["parameter_type"] == 3
            assert v["parameter_invisible"] == 1 and v["parameter_initial_enable"] == 0 and "parameter_initial" not in v
    assert patcher["patcher"]["project"]["amxdtype"] == int.from_bytes(b"iiii", "big")
    st = (ROOT / "source/engine/state.h").read_text()
    assert re.search(rf"STORES = {STORES};", st), "state.h's STORES differs"
    # each page: its views never overlap, and with the header and the sound column they tile the whole device
    by_var = {b["box"].get("varname"): b["box"] for b in boxes if b["box"].get("varname")}
    for k, page in enumerate(PAGES):
        for v in page:
            assert v in by_var, f"no box named {v}"
            assert bool(by_var[v].get("hidden")) == (v not in PAGES[0]), f"{v}: must start {'shown' if v in PAGES[0] else 'hidden'}"
        shown = [by_var[v] for v in page if not by_var[v]["maxclass"].startswith("live.")]
        regions = [byid[x]["presentation_rect"] for x in (hdr, sndc)] + [list(PAGE_RECT.get(b["varname"], {}).get(k, b["presentation_rect"])) for b in shown]
        for i in range(len(regions)):
            for j in range(i + 1, len(regions)):
                assert not overlap(regions[i], regions[j]), ("boxes overlap", k, regions[i], regions[j])
        assert abs(sum(r[2] * r[3] for r in regions) - DEVICE_W * DEV_H) < 1e-6, f"page {k}'s boxes do not cover the device"
    # every visible Live control: inside the jsui that draws it, over no C++ display (RULEBOOK 06b) and over no other
    # control that can show with it (a dynamic control shows with its own lane's set only)
    cpp_on = {k: [CPP[x] for x in CPP if byid[x].get("varname") in PAGES[k]] for k in range(NPAGES)}
    always = [n for n, c in CONTROLS.items() if c[3] is ALWAYS]
    for k in range(NPAGES):
        names = [n for n, c in CONTROLS.items() if c[3] is ALWAYS or k in on_pages(c[3])]
        for n in names:
            r, host = CONTROLS[n][1], CONTROLS[n][4]
            assert host[0] <= r[0] and r[0] + r[2] <= host[0] + host[2] + 1e-9 and host[1] <= r[1] and r[1] + r[3] <= host[1] + host[3] + 1e-9, n
            for c in cpp_on[k]:
                assert not overlap(r, c), ("a Live control over a C++ display", n, c)
            for o in names:
                if o == n or (n in LANE_SET and o in LANE_SET and LANE_SET[n] != LANE_SET[o]):
                    continue
                assert not overlap(r, CONTROLS[o][1]), ("Live controls overlap", n, o)
        for x, host in ([(abtn, FOLLOW_R)] if k == FILTER else []) + [(m, SOUNDCOL_R) for m in meters]:   # (ANCHOR's button, the meters: apart from the controls)
            r = byid[x]["presentation_rect"]
            assert host[0] <= r[0] and r[0] + r[2] <= host[0] + host[2] and host[1] <= r[1] and r[1] + r[3] <= host[1] + host[3], byid[x]["varname"]
            for n in names:
                assert not overlap(r, CONTROLS[n][1]), ("over a control", byid[x]["varname"], n)
    # the ANCHOR menu (21a): inside KEY FOLLOW, under its box; it covers no Live control of the FILTER page (COVER empty)
    assert FOLLOW_R[0] <= AMENU_R[0] and AMENU_R[0] + AMENU_R[2] <= FOLLOW_R[0] + FOLLOW_R[2] and AMENU_R[1] >= ANCHOR_BTN_R[1] + ANCHOR_BTN_R[3]
    cover = [VARNAME[n] for n, c in CONTROLS.items() if (c[3] is ALWAYS or FILTER in on_pages(c[3])) and overlap(AMENU_R, c[1])]
    assert sorted(cover) == sorted(re.findall(r'"([^"]+)"', re.search(r"var COVER = \[(.*?)\];", ANCHOR_JS).group(1))), ("sshaper.anchor.js COVER", cover)
    # the list's dynamic controls: unknown to no script, hidden at first
    for n in DYNAMIC:
        assert by_var[VARNAME[n]].get("hidden") == 1, f"{n}: the list shows it"
        assert f'"{VARNAME[n]}"' in LIST_JS, f"{n}: unknown to sshaper.list.js"
    for b in boxes:   # (no other Live control is visible)
        bb = b["box"]
        if bb["maxclass"].startswith("live.") and bb.get("presentation_rect"):
            assert any(bb["varname"] in p for p in PAGES) or bb["varname"] in {VARNAME[n] for n in DYNAMIC | set(always)} \
                or bb["varname"] in ("sh_anchorbtn", "sh_meter0", "sh_meter1"), bb["varname"]
    # the code agrees with the layout
    assert jsconst(LIST_JS, "NARROW_W") == LISTN_R[2] and LISTN_R[:2] == LIST_R[:2] and LISTN_R[2] == L["TOOL_X0"], "15d: the narrow list"
    for f, rr in (("header", HEADER_R), ("sound", SOUNDCOL_R), ("list", LIST_R), ("edit", EDIT_R), ("follow", FOLLOW_R)):
        js = (OUT / f"sshaper.{f}.js").read_text()
        assert (jsconst(js, "W"), jsconst(js, "H")) == (rr[2], rr[3]), f"sshaper.{f}.js's W, H differ"
    for f, rr in (("sound", SOUNDCOL_R), ("list", LIST_R)):
        js = (OUT / f"sshaper.{f}.js").read_text()
        assert (jsconst(js, "BOX_X"), jsconst(js, "BOX_Y")) == rr[:2], f"sshaper.{f}.js's BOX_X, BOX_Y differ"
    # the mockup's grid (redesign_v4): the list 8 .. 92, the tools 96 .. 206, the spectrum 210 .. 648; the tabs on it
    assert (L["LIST_X0"], L["LIST_X1"], L["TOOL_X0"], L["TOOL_X1"]) == (8, 92, 96, 206) and SPEC_R[0] == 210 and SPEC_R[0] + SPEC_R[2] == 648
    HJ = (OUT / "sshaper.header.js").read_text()
    tx, tw = jsconst(HJ, "TAB_X"), jsconst(HJ, "TAB_W")
    # 22a (user 12-21, tabs v4): EDIT, FILTER, AMP one width, 4 apart, from the pages' left edge (the tool column, 96)
    assert tx[2] == L["TOOL_X0"] and tx[0] - tx[2] - tw[2] == 4 and tx[1] - tx[0] - tw[0] == 4 and len(set(tw)) == 1 and jsconst(HJ, "TAB_P") == [FILTER, AMP, EDIT]
    assert FOLLOW_R[0] == L["TOOL_X0"] and AMP_R[0] == L["TOOL_X0"] and ASTRIP_R[0] == L["TOOL_X0"], "15d: FILTER / AMP start at the tool column"
    assert jsconst(HJ, "RESET_X") + jsconst(HJ, "BTN_W") == 648, "Reset ends on the spectrum's right edge (user 12-15 14:36)"
    # the meter's wells and the sound column's grid (the mockup's: 661 + 38 i, titles centred)
    assert SOUNDCOL_R[0] + SX0 == 661 and SCW == 38 and SY0 == 23
    assert (jsconst(ADSR_JS, "FILTER_W"), jsconst(ADSR_JS, "H")) == (FSTRIP_R[2], FSTRIP_R[3]), "sshaper.adsr.js's FILTER box differs"
    assert (jsconst(ADSR_JS, "AMP_W"), jsconst(ADSR_JS, "AMP_H")) == (ASTRIP_R[2], ASTRIP_R[3]), "sshaper.adsr.js's AMP box differs"
    assert sorted(KN) == sorted(["harm", "inh", "noise", "lrate", "gcurve", "goff", "mamt", "rate", "sync", "drift", "width", "shim", "gain", "pitch"]), KN
    assert re.findall(r'"([^"]+)"', re.search(r"N\[NSCALES\] = \{(.*?)\};", (ROOT / "source/engine/shape.h").read_text()).group(1)) == SCALES, "12h: SCALE's names differ from shape.h"
    tl = (ROOT / "source/projects/sshaper_tilde/sshaper_tilde.cpp").read_text()
    assert all(n in tl for n in ("\"rvpos\"", "\"skey\"", "\"sscale\"", "\"pitch\"", "\"rcommit\"", "\"raction\"", "\"cancel\"", "\"fmamt\"", "\"vowamt\"", "\"lrate\"", "\"rvcurve\"", "\"gcurve\"", "\"goff\"", "\"restart\"")), "sshaper~ doesn't know a new message"
    for names in (LANE_CURVE, LANE_RATE, LANE_OFF, [""] + LANE_MUTE[1:]):   # 21a: the wrapper's tables, in the engine's lane order
        assert "{" + ", ".join(f'"{n}"' for n in names) + "}" in tl, ("sshaper~'s lane table differs", names)
    assert "tilt" not in NAMES and VARNAME["mmode"] == "sh_mmode", "11a: Tilt is out; the others keep their varnames"
    for n in KN:   # (the sound column's ranges are the parameters')
        r = re.search(rf"\b{n}: \[(-?[\d.]+), (-?[\d.]+), ", SOUND_JS)
        p = PARAMS[NAMES.index(n)]
        assert r and (float(r.group(1)), float(r.group(2))) == (p[4], p[5]), f"sshaper.sound.js's range for {n} differs"
    for k, n in (("GAIN_EXP", "gain"), ("RATE_EXP", "rate"), ("DRIFT_EXP", "drift"), ("SHIM_EXP", "shim"), ("LRATE_EXP", "lrate")):
        assert jsconst(SOUND_JS, k) == PARAMS[NAMES.index(n)][8], f"sshaper.sound.js's {k} differs"
    assert jsconst(SOUND_JS, "GAIN_LO") == PARAMS[NAMES.index("gain")][4]
    assert abs(0.0625 + 15.9375 * 0.5 ** LRATE_EXP - 1) < 0.001, "15d: RATE 1.00x at the knob's middle"
    assert abs(50 * 0.4 ** DRIFT_EXP - 10) < 0.01 and abs(50 * 0.5 ** SHIM_EXP - 10) < 0.01, "12h: 10 ct at 40 % (DRIFT) and at the middle (SHIMMER)"
    assert (DIAL_W, DIAL_H, RING_R, DIAL_TOP) == (30, 36, 12.2, 0.75), "the RULEBOOK's Vertical dial"
    for envs, var in ((FILTER_ADSR, "FILTER_ENV"), (AMP_ADSR, "AMP_ENV")):
        js = re.search(rf"var {var} = \[(.*?)\];", ADSR_JS).group(1)
        assert re.findall(r'"(\w+)"', js) == sum(envs, []), f"sshaper.adsr.js's {var} differs"
    eh = (ROOT / "source/display/eq.h").read_text()
    assert re.search(r"EQ_W = 315, EQ_H = 142, FENV_W = 143, ENV_H = 108, AMP_W = 552;", eh), "eq.h's boxes differ"
    assert (EQ_R[2:], FENV_R[2:], AMP_R[2:]) == ((315, 142), (143, 108), (552, 108))
    gw0 = (552 - 10 - 18 - 14) / 4
    assert abs(FENV_R[0] + 0.4 - (AMP_R[0] + 5 + 3 * (gw0 + 6) + 14 - 10)) < 0.2, "22a (user 12-21): the FILTER envelope's divider on the master AMP's"
    assert FOLLOW_R[0] + FOLLOW_R[2] == EQ_R[0] and EQ_R[0] + EQ_R[2] == FENV_R[0], "15d: KEY FOLLOW, EQ, FILTER envelope side by side"
    assert re.search(r"AMP_H = 108;", eh) and AMP_R[1] + AMP_R[3] == ASTRIP_R[1] and ASTRIP_R[1] + ASTRIP_R[3] == DEV_H
    assert re.search(r"FENV_X = 5, FENV_WW = 133;", eh) and jsconst(ADSR_JS, "FILTER_WX") == [5] and jsconst(ADSR_JS, "FILTER_WW") == 133
    assert re.search(r"AMP_GW = \(AMP_W - 10 - 18 - 14\) / 4\.0;", eh) and re.search(r"5 \+ i \* \(AMP_GW \+ 6\) \+ \(i == 3 \? 14 : 0\)", eh)
    gw = (552 - 10 - 18 - 14) / 4
    assert jsconst(ADSR_JS, "AMP_WW") == gw and jsconst(ADSR_JS, "AMP_WX") == [5 + i * (gw + 6) + (14 if i == 3 else 0) for i in range(4)]
    assert re.search(r"ENV_WH = 134;", eh) and 108 + jsconst(ADSR_JS, "WELL_H") == 134 and 108 + jsconst(ADSR_JS, "AMP_WELL_H") == 134
    sh = (ROOT / "source/display/show.h").read_text()
    assert re.search(r"W = 438, H = 50;", sh) and re.search(r"BOX_H = 53;", sh) and SPEC_R[2:] == (438, 53), "show.h's box differs"
    lh = (ROOT / "source/display/line.h").read_text()
    assert re.search(r"SOLO_W = 438, SOLO_H = 80;", lh) and re.search(r"SOLO_BOX_H = 89;", lh) and POINTS_R[2:] == (438, 89), "line.h's solo box differs"
    assert SPEC_R[1] + SPEC_R[3] == POINTS_R[1] and POINTS_R[1] + 80 == 160, "the points' well from y 80 to the columns' foot (160)"
    for n in EQ_NAMES + NAMES[NAMES.index("aorder") + 1:NAMES.index("rate")]:
        assert f'"{n}"' in eh, f"eq.h doesn't know the parameter {n}"



def main():
    OUT.mkdir(exist_ok=True)
    boxes.sort(key=lambda b: 0 if b["box"].get("background") == 1 else 1)   # the background views drawn first
    check()
    text = json.dumps(patcher, indent="\t").encode("utf-8")
    (OUT / "Sshaper.maxpat").write_bytes(text)
    (OUT / "Sshaper.amxd").write_bytes(amxd(text))
    nparams = sum(1 for b in boxes if b["box"].get("parameter_enable") == 1) - STORES
    print(f"sshaper patch {VERSION}: {len(boxes)} boxes, {len(lines)} connections, {nparams} Live parameters + {STORES} stores, "
          f"device {DEVICE_W}x{DEV_H}")


if __name__ == "__main__":
    main()
