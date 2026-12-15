#!/usr/bin/env python3
"""Generate the Sshaper Max for Live device (never hand-edit the outputs).

Writes devices/sshaper/Sshaper/Sshaper.maxpat (plain patcher) and Sshaper.amxd (the same, as a Live instrument).
Same generator design as Tshaper's and Fshaper's tools/build_device.py (proven in Live 11).

Notes:    midiin -> midiparse -> [prepend note] -> sshaper~ (velocity 0 = off). Chords: 8 voices.
Tempo:    live.path live_set -> live.observer tempo -> [prepend tempo] -> sshaper~ (roads are tempo-synced).
Signal:   sshaper~ (outlets 0, 1) -> plugout~
Layout:   mockup v21, 870 x 169 (11b: 50 px wider): the SOUND circle (left), the middle section (header on top; three pages under it), the
          MOVEMENT circle (right). SEQUENCE page: the three memory lines (sshaper.line) and the TONE column (jsui, with
          GAIN). FILTER page: the FOLLOW column (jsui), the EQ (sshaper.eq kind 0), the FILTER envelope (kind 1) and its
          A / D / S / R strip (jsui sshaper.adsr.js). AMP page: the layers' and the master envelopes (kind 2) and their
          strip. The header (jsui) has the page tabs, Undo and Reset. The hidden Page parameter shows one page:
          [thispatcher] script show / hide by varname. No two boxes of a page overlap, and each page covers the middle
          section (checked below).
Displays: sshaper.circle, sshaper.line and sshaper.eq are C++ UI objects (source/display/); their messages go to
          sshaper~ (outlets 2..6 answer them). "p <name> <v>" from any display goes to that hidden Live parameter.
Controls: (08a, user 12-07) the TONE column's sliders, GAIN, ANCHOR, EQ FOLLOW and every A / D / S / R box are real Live
          controls (live.slider, live.numbox), every colour see-through, laid over the jsui that draws them from the
          values Live echoes: a click selects one for clip and arrangement automation. RULEBOOK: none lies over a C++
          display (checked below). The rest are hidden Live parameters, drawn and dragged in the displays.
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


# --------------------------------------------------------------------------------------------- the layout (mockup v21)
DEVICE_W, DEV_H = 870, 169          # (11b, user 12-11: 50 px wider, for the lanes' POS dials and a roomier TONE)
SOUND_R = (0, 0, 155, 169)          # sshaper.circle kind 0 (its panel at 4, 4, 147 x 161)
HEADER_R = (155, 0, 560, 27)        # the header jsui (the middle section's panel starts at its y 4)
MOVE_R = (715, 0, 155, 169)         # sshaper.circle kind 1
LANES_R = (155, 27, 62, 142)        # SEQUENCE page (11b): the lanes' left column (sshaper.lanes.js): Drag / Road / Seq, ORDER, POS
LINE_X0 = 42                        # (11b) where the line view's own box starts in its 392 px of logic (its left column is LANES_R now)
LINE_R = (217, 27, 309, 142)        # BODY / SHAPE pages: sshaper.line (08a: three lines; 11b: from its x 42 on; 12b: to its x RX; 12h: RX 351)
RCOL_R = (526, 27, 41, 142)         # BODY / SHAPE pages (12b): the lanes' right end (sshaper.rcol.js): POS, FADE, KEY / SCALE, the chevrons
RANDOM_R = (155, 27, 412, 142)      # RANDOM page (12h): sshaper.random.js, two rows of Roll and six lane toggles
TONE_R = (567, 27, 148, 142)        # SEQUENCE page: the TONE column jsui (08a: SPEED, SYNC and GAIN in it)
FOLLOW_R = (155, 27, 67, 142)       # FILTER page: its narrow left column jsui (EQ FOLLOW, SLOPE; 08b: 5 px margins)
EQ_R = (222, 27, 355, 142)          # FILTER page: sshaper.eq kind 0 (the EQ)
FENV_R = (577, 27, 138, 108)        # FILTER page: sshaper.eq kind 1 (the FILTER envelope)
FSTRIP_R = (577, 135, 138, 34)      # FILTER page: its A / D / S / R strip (sshaper.adsr.js)
AMP_R = (155, 27, 560, 96)          # AMP page: sshaper.eq kind 2 (the three layers' envelopes and the master's; 08c: 12 px shorter)
SHOW_R = (155, 4, 560, 161)         # 09a: the show-case (sshaper.show), over the whole middle section while a sweep is held
ASTRIP_R = (155, 123, 560, 46)      # AMP page: their A / D / S / R strip and the layers' LO / HI cuts (sshaper.adsr.js; 08c: a row more)
STORES = 8                          # source/engine/state.h STORES


def jsconst(src, k):
    """A number or an array of numbers, as a jsui file declares it ("K = 1.5" or "K = [1, 2]")."""
    m = re.search(rf"\b{k} = (\[[^\]]*\]|-?[\d.]+)", src)
    assert m, k
    v = m.group(1)
    return [float(x) for x in v.strip("[]").split(",")] if v.startswith("[") else float(v)


TONE_JS = (OUT / "sshaper.tone.js").read_text()
FOLLOW_JS = (OUT / "sshaper.follow.js").read_text()
ADSR_JS = (OUT / "sshaper.adsr.js").read_text()
ANCHOR_JS = (OUT / "sshaper.anchor.js").read_text()
LANES_JS = (OUT / "sshaper.lanes.js").read_text()
RCOL_JS = (OUT / "sshaper.rcol.js").read_text()
RANDOM_JS = (OUT / "sshaper.random.js").read_text()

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

# --------------------------------------------------------------------------------------------- the displays and views
INFO = ("Sshaper: a sound built sine by sine. Hold a note or a chord. Both wheels sweep: on SOUND (left) press on ADD, "
        "BLEND (into a newly rolled sound) or PRUNE, on MOVEMENT (right) on PITCH MOD, AMP or CALM, and the wheel turns "
        "into its sweep view, the dot in its middle; move round the middle ring to aim (low at the lower left, high at "
        "the lower right), move out for how much, swing round either way to widen the band on both sides; let go to keep "
        "it (a new point on its line), let go in the middle to keep nothing. On "
        "PITCH MOD and AMP where you press along the arc is the speed (the ticks are guides). PITCH MOD (tones' pitch "
        "and level wander, or deeper: a point on the PITCH MOD line), AMP (tones' loudness rises and falls at that rate; "
        "another rate stacks: a point on the AMP line), CALM (tones steady, on both lines). A pull keeps its place and "
        "its count of tones: on a TIMBRE point where its tones are not there, the nearest tones of its place take its "
        "movement. While you hold, the middle shows what the pull does. BODY: three lanes (TIMBRE, PITCH MOD, AMP); click a strip to work on it; each has "
        "Drag, Road and Seq and its own ORDER and a POS knob (where Drag plays, 0 .. 100 % of the line: automate it); the "
        "bar under a line shifts it, its ends stretch it. The TONE column: each layer's LEVEL and FOLLOW (the anchor "
        "note in FOLLOW's title), MOVEMENT's DEPTH, SPEED and SYNC (how much of every tone's PITCH MOD and AMP the note's "
        "tones share), VOICE's DRIFT (each note's tones a few random cents apart) and WIDTH (the higher tones spread "
        "left and right), GAIN. FILTER: the EQ curve (alt-drag a bump: its width); F is the low-pass (drag up / down: "
        "resonance), HP the high-pass (off at the left end), each with its own 12 / 24 dB SLOPE; the FILTER envelope "
        "and its AMOUNT. SHAPE: the wheels turn into SHAPE (REVOICE, VOWEL, FM: add) and TAKE AWAY (RETURN, FLATTEN, "
        "LESS), and the lanes into REVOICE, VOWEL and FM (some harmonics frequency-modulated by another harmonic of the "
        "note: along picks the modulator h1 .. h32, the pull the depth and how many; LESS takes depth away); REVOICE's KEY and SCALE boxes snap its moves (SCALE off: no "
        "snapping). PITCH (by GAIN): -48 .. +48 semitones. RANDOM: Roll gives each lane that is on a random wheel commit "
        "(COMMIT) or a random road and Seq step (ACTION, in any mode); Road / Seq switch all six lanes. AMP: each layer's level "
        "envelope and the master AMP envelope. Every slider and A / D / S / R box can be automated. Undo removes the "
        "last point; Reset (click twice) starts everything over, and Undo right after brings it back.")
# 12h (user 12-13, new_layout_v3): five pages, BODY / SHAPE / FILTER / AMP, a gap, RANDOM. BODY and SHAPE show the same
# boxes (the lanes, the TONE column: the views swap their set by the page message); RANDOM keeps the TONE column
BODY = 0; SHAPE = 1; FILTER = 2; AMP = 3; RANDOM = 4
SEQ = (BODY, SHAPE)                     # the lanes' pages
TONE_PAGES = (BODY, SHAPE, RANDOM)      # the TONE column's
NPAGES = 5
CLEAR = c255(0, 0, 0, 0)
PAGES = [[] for _ in range(NPAGES)]     # each page's boxes, by varname (page 0 shown at first, the others hidden)


def on_pages(page):
    return page if isinstance(page, tuple) else (page,)


def add_page(varname, page):
    for k in on_pages(page):
        PAGES[k].append(varname)


def view(cls, patch_rect, pres, varname, page, **extra):
    add_page(varname, page)
    hid = {} if BODY in on_pages(page) else {"hidden": 1}
    if cls == "jsui":
        extra.update(parameter_enable=0, border=0, background=1)
        return box("jsui", patch_rect, ins=1, outs=1, pres=pres, varname=varname, annotation=INFO,
                   annotation_name="Sshaper", **hid, **extra)
    return box(cls, patch_rect, ins=1, outs=1, pres=pres, varname=varname, annotation=INFO, annotation_name="Sshaper",
               **hid, **extra)


snd = box("sshaper.circle", (500, 300, 155, 169), ins=1, outs=1, pres=SOUND_R, kind=0, annotation=INFO, annotation_name="Sshaper")
mov = box("sshaper.circle", (900, 300, 155, 169), ins=1, outs=1, pres=MOVE_R, kind=1, annotation=INFO, annotation_name="Sshaper")
hdr = box("jsui", (500, 230, 560, 27), ins=1, outs=1, pres=HEADER_R, filename="sshaper.header.js", parameter_enable=0, varname="sh_hdr",
          border=0, annotation=INFO, annotation_name="Sshaper", background=1)
lin = view("sshaper.line", (500, 520, 350, 142), LINE_R, "sh_line", SEQ)
# 11b (user 12-11): the lanes' left column, a jsui under real Live controls that it places (two outlets: [thispatcher], the
# line view's focus)
add_page("sh_lanes", SEQ)
lanes = box("jsui", (380, 520, 62, 142), ins=1, outs=2, pres=LANES_R, varname="sh_lanes", filename="sshaper.lanes.js",
            parameter_enable=0, border=0, background=1, ignoreclick=1, annotation=INFO, annotation_name="Sshaper")
# 12b (user 12-12: POS "where there's space", by FADE): the lanes' right end, a jsui under real Live controls that it
# places (POS per lane, FADE); a click on a strip there opens it (outlet 1: focus <lane>)
add_page("sh_rcol", SEQ)
# 13b put it in the front layer (RULEBOOK knob standard), and in Live it covered the KEY / SCALE live.menus (user
# 12-13 16:59, screenshot: REVOICE without them; as Wanderer 11-16a). 13c: back in the background layer, as every other
# Sshaper view; the see-through dials and the menus are Live controls in the front layer, above it
rcol = box("jsui", (860, 520, 41, 142), ins=1, outs=2, pres=RCOL_R, varname="sh_rcol", filename="sshaper.rcol.js",
           parameter_enable=0, border=0, background=1, annotation=INFO, annotation_name="Sshaper")
tone = view("jsui", (960, 520, 148, 142), TONE_R, "sh_tone", TONE_PAGES, filename="sshaper.tone.js")
# 12h (user 12-13 14:12): the RANDOM page, a jsui taking its own clicks (no Live controls: the toggles are not saved, the
# Rolls not automated); "rcommit <bits>" and "raction <bits>" straight to sshaper~
rnd = view("jsui", (380, 900, 412, 142), RANDOM_R, "sh_random", RANDOM, filename="sshaper.random.js")
fol = view("jsui", (500, 700, 67, 142), FOLLOW_R, "sh_follow", FILTER, filename="sshaper.follow.js")
eqv = view("sshaper.eq", (600, 700, 355, 142), EQ_R, "sh_eq", FILTER, kind=0)
fenv = view("sshaper.eq", (920, 700, 138, 108), FENV_R, "sh_fenv", FILTER, kind=1)
fstrip = view("jsui", (920, 820, 138, 34), FSTRIP_R, "sh_fstrip", FILTER, filename="sshaper.adsr.js")
ampv = view("sshaper.eq", (1100, 700, 560, 96), AMP_R, "sh_amp", AMP, kind=2)
astrip = view("jsui", (1100, 820, 560, 46), ASTRIP_R, "sh_astrip", AMP, filename="sshaper.adsr.js")
CPP = {snd: SOUND_R, mov: MOVE_R, lin: LINE_R, eqv: EQ_R, fenv: FENV_R, ampv: AMP_R}   # the C++ displays
# 08b (user 12-08): ANCHOR, click to open a menu (OCTAVE 1..5, the 12 notes), click to pick. The box is an invisible
# Live button over the TONE view's ANCHOR box (no parameter: the anchor is no longer clicked into automation); the menu
# a jsui in front, shown by [thispatcher] while open, just above the box (sshaper.anchor.js)
ANCHOR_BTN_R = (TONE_R[0] + jsconst(TONE_JS, "ANCHOR_X"), TONE_R[1] + jsconst(TONE_JS, "ANCHOR_Y"),
                jsconst(TONE_JS, "ANCHOR_W"), jsconst(TONE_JS, "ANCHOR_H"))
AMENU_W, AMENU_H = jsconst(ANCHOR_JS, "W"), jsconst(ANCHOR_JS, "H")
# the menu just above the box, or (11a: the anchor sits in FOLLOW's caption, near the top) just under it
_amy = ANCHOR_BTN_R[1] - AMENU_H - 2
AMENU_R = (TONE_R[0] + max(0, ANCHOR_BTN_R[0] - TONE_R[0] + ANCHOR_BTN_R[2] - AMENU_W),
           _amy if _amy >= 0 else ANCHOR_BTN_R[1] + ANCHOR_BTN_R[3] + 2, AMENU_W, AMENU_H)
abtn = box("live.text", (960, 680, 40, 15), ins=1, outs=2, pres=ANCHOR_BTN_R, varname="sh_anchorbtn", parameter_enable=0,
           mode=0, text="", texton="", bgcolor=CLEAR, bgoncolor=CLEAR, activebgcolor=CLEAR, activebgoncolor=CLEAR,
           bordercolor=CLEAR, focusbordercolor=CLEAR, textcolor=CLEAR, textoncolor=CLEAR, activetextcolor=CLEAR,
           activetextoncolor=CLEAR, annotation=INFO, annotation_name="Sshaper")
add_page("sh_anchorbtn", TONE_PAGES)
amenu = box("jsui", (1010, 680, AMENU_W, AMENU_H), ins=1, outs=1, pres=AMENU_R, varname="sh_amenu", filename="sshaper.anchor.js",
            parameter_enable=0, border=0, background=0, hidden=1, annotation=INFO, annotation_name="Sshaper")
wire(abtn, 0, amenu, 0)
aroute = obj("route p", (1010, 760, 60, 22), ins=2, outs=2)
wire(amenu, 0, aroute, 0)
wire(eng, 2, snd, 0); wire(eng, 3, mov, 0); wire(eng, 4, lin, 0); wire(eng, 5, hdr, 0)
for e in (eqv, fenv, ampv):
    wire(eng, 6, e, 0)   # (the note and the partials: the EQ uses them, the envelopes ignore them)
# 06b: the sound wheel's SPREAD knob sends "p <name> <v>" like the other displays
# 09a: "gesture ..." (a held sweep) to the show-case, made at the end
croute = obj("route p gesture", (500, 480, 100, 22), ins=2, outs=3)
wire(snd, 0, croute, 0); wire(croute, 2, eng, 0)
mroute = obj("route p gesture", (900, 480, 100, 22), ins=2, outs=3)
wire(mov, 0, mroute, 0); wire(mroute, 2, eng, 0)

# "p <name> <v>" from the displays -> the hidden parameters; the rest -> sshaper~ (the line's "hdr" counts: unused
# since 08a, the header shows no status)
lroute = obj("route p hdr focus", (500, 680, 100, 22), ins=2, outs=4)
wire(lin, 0, lroute, 0); wire(lroute, 3, eng, 0)
lfoc = obj("prepend focus", (620, 680, 80, 22))   # (11b: a strip clicked in the line view: the lanes' column follows)
wire(lroute, 2, lfoc, 0); wire(lfoc, 0, lanes, 0); wire(lfoc, 0, rcol, 0)
wire(lanes, 1, lin, 0); wire(lanes, 1, rcol, 0)   # (a strip's button in the column: the line view and the right end follow)
wire(rcol, 1, lin, 0); wire(rcol, 1, lanes, 0)    # (12b: a strip clicked at its right end: the line view and the column follow)
rroute = obj("route p", (380, 1060, 60, 22), ins=2, outs=2)   # (12h: RANDOM's Rolls to sshaper~; 13b: Road / Seq to the modes)
wire(rnd, 0, rroute, 0); wire(rroute, 1, eng, 0)
# the strips' buttons: invisible Live buttons (no parameter) the column places over each strip's box (12h: six, a set's
# three on its page)
for l in range(6):
    pb = box("live.text", (380 + l * 50, 680 if l < 3 else 740, 40, 15), ins=1, outs=2, pres=(LANES_R[0] + jsconst(LANES_JS, "COL_X"), LANES_R[1], jsconst(LANES_JS, "COL_W"), 21), varname=f"sh_lpick{l}",
             parameter_enable=0, hidden=1, mode=0, text="", texton="", bgcolor=CLEAR, bgoncolor=CLEAR, activebgcolor=CLEAR,
             activebgoncolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR, textcolor=CLEAR, textoncolor=CLEAR,
             activetextcolor=CLEAR, activetextoncolor=CLEAR, annotation=INFO, annotation_name="Sshaper")
    pm = msg(f"pick {l}", (380 + l * 50, 710 if l < 3 else 770, 45, 22))
    wire(pb, 0, pm, 0); wire(pm, 0, lanes, 0)
hroute = obj("route p", (1050, 260, 60, 22), ins=2, outs=2)
wire(hdr, 0, hroute, 0); wire(hroute, 1, eng, 0)
wire(hroute, 1, rnd, 0)   # (13d, user 12-14 16:04: Reset turns RANDOM's lane toggles back on, and shows it)
froute = obj("route p", (500, 860, 60, 22), ins=2, outs=2)
wire(fol, 0, froute, 0)
eroutes = []
stroute = obj("route p", (1100, 880, 60, 22), ins=2, outs=2)   # 08c: the strip's 12 | 24 buttons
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
GAIN_EXP = 0.5656   # GAIN's slider taper (finer near 0 dB; 12f: 0 dB at 2/3 of it, as the levels' 0 dB), sshaper.tone.js GAIN_EXP draws the same
PARAMS = [
    ("mode", "Mode", "Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
    ("order", "Order", "Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
    # agreed (12-03): "Inharmonic fade length", 0-100 %, default 40 %, 0 % allowed on purpose
    ("fade", "Inharm Fade", "Inh Fade", 0, 0, 100, 40, 5, 1.0, None),
    # TONE (user, 12-03, mockup v05; ranges HAND-PICKED): the inharmonic and noise layers' levels (11a, user 12-10: the
    # tilt is gone, its parameter too: "nothing is tilted, code is out")
    ("inh", "Inharmonic", "Inharmonic", 0, -24, 12, 0, 4, 1.0, None),
    ("noise", "Noise", "Noise", 0, -24, 12, 0, 4, 1.0, None),
    # ---- 04d (mockup v08)
    ("mmode", "Move Mode", "Move Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
    ("page", "Page", "Page", 2, 0, 4, 0, 0, 1.0, ["Body", "Shape", "Filter", "Amp", "Random"]),   # (08a: three pages; 12h: five, a Hidden parameter)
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
    ("fes", "Fenv Initial", "FE Init", 0, 0, 1, 0, 1, 1.0, None),   # 06b: levels 0 .. 1 of Fenv Amount (feamt)
    ("fea", "Fenv Attack", "FE Att", 0, 0, 10000, 5, 2, MS, None),
    ("fed", "Fenv Decay", "FE Dec", 0, 0, 10000, 600, 2, MS, None),
    ("feh", "Fenv Sustain", "FE Sus", 0, 0, 1, 0.85, 1, 1.0, None),
    ("fer", "Fenv Release", "FE Rel", 0, 0, 10000, 200, 2, MS, None),
    ("aa", "Amp Attack", "Amp Att", 0, 0, 10000, 1, 2, MS, None),   # (09e, user 12-09: default 1 ms)
    ("ad", "Amp Decay", "Amp Dec", 0, 0, 10000, 300, 2, MS, None),
    ("as", "Amp Sustain", "Amp Sus", 0, -60, 0, 0, 4, 1.0, None),
    ("ar", "Amp Release", "Amp Rel", 0, 0, 10000, 80, 2, MS, None),
    # ---- 04f (user 12-04): MOVE AMOUNT (the wobble's depth, 0 .. 200 %, HAND-PICKED range) replaces Harm Stretch
    ("mamt", "Move Amount", "Move Amt", 0, 0, 200, 100, 5, 1.0, None),
    # the Operator-style envelopes (user 12-04): every node a time and a level; bends -1 .. 1 (0 = even, the S shape)
    ("fep", "Fenv Peak", "FE Peak", 0, 0, 1, 1, 1, 1.0, None),
    ("fee", "Fenv End", "FE End", 0, 0, 1, 0, 1, 1.0, None),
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
    ("fslope", "Filter Slope", "Slope", 2, 0, 1, 0, 0, 1.0, ["12 dB", "24 dB"]),
    # ---- 06a (agreed 12-06): SPREAD, how far around the sound + arc's aim new tones land (octaves; 0.3 .. 4, start 1,
    # HAND-PICKED); its knob sits in the sound wheel's well
    ("spread", "Spread", "Spread", 0, 0.3, 4, 1, 1, 1.0, None),
    # ---- 06b (agreed 12-06, mockup v11): SYNC, the glue every movement pull moves toward (0 .. 70 % = TOGETHER_MAX,
    # agreed 12-05; starts at 0, as a new line did; 08a: a TONE column slider); the FILTER envelope's AMOUNT,
    # Operator-style (its levels are 0 .. 1 of it; -6 .. +6 octaves, starts at +3: HAND-PICKED)
    ("sync", "Sync", "Sync", 0, 0, 100, 0, 5, 1.0, None),   # (12c: 0 .. 100 %; past 70 the notes lock together)
    ("feamt", "Fenv Amount", "FE Amount", 0, -6, 6, 0, 1, 1.0, None),
    # ---- 06c (user 12-07): AMP DRIFT. 08a: unused (the AMP line took its place), kept so old sets keep opening
    ("adrift", "Amp Drift", "Amp Drift", 0, 0, 24, 12, 4, 1.0, None),
    # ---- 08a (agreed 12-08, mockups v13 .. v21): GAIN (-70 = off .. +6 dB, HAND-PICKED; the engine's Engine::gainDb,
    # after everything but the limiter), SPEED (the movement's turn, s; the old fixed GLUE_TURN = 0.14 s, its range the
    # roads' TURN_LO .. TURN_HI), the AMP line's mode, each line's own ORDER
    ("gain", "Gain", "Gain", 0, -70, 18, 0, 4, GAIN_EXP, None),   # (09e, user 12-09: more headroom; was +6)
    ("speed", "Speed", "Speed", 0, 0.05, 0.4, 0.14, 1, 1.0, None),
    ("amode", "Amp Mode", "Amp Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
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
# with 10 ct at its middle (10 / 50 = 0.5 ^ SHIM_EXP); sshaper.tone.js draws the same
DRIFT_EXP = 1.7565
SHIM_EXP = 2.3219
RATE_EXP = 1.914   # (1 - 0.35) / (2.8 - 0.35) = 0.5 ^ RATE_EXP: 1.00x at the slider's middle; sshaper.tone.js draws the same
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
        (pre + "lcs", f"{longp} Low Cut Slope", f"{shortp} Lo Slope", 2, 0, 1, 0, 0, 1.0, ["12 dB", "24 dB"]),
        (pre + "hcs", f"{longp} High Cut Slope", f"{shortp} Hi Slope", 2, 0, 1, 0, 0, 1.0, ["12 dB", "24 dB"]),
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
    ("hps", "High-pass Slope", "HP Slope", 2, 0, 1, 0, 0, 1.0, ["12 dB", "24 dB"]),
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
    PARAMS += [(pre + "mode", f"{longp} Mode", f"{shortp} Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
               (pre + "order", f"{longp} Order", f"{shortp} Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
               (pre + "pos", f"{longp} Position", f"{shortp} Pos", 0, 0, 100, 0, 5, 1.0, None)]
KEYS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
SCALES = ["off", "maj", "min", "dor", "mixo", "pent+", "pent-", "chrom"]   # (user 12-13 15:35: "shorten the names")
PARAMS += [("skey", "Key", "Key", 2, 0, 11, 0, 0, 1.0, KEYS),
           ("sscale", "Scale", "Scale", 2, 0, 7, 0, 0, 1.0, SCALES),
           ("pitch", "Pitch", "Pitch", 0, -48, 48, 0, 1, 1.0, None)]
NAMES = [p[0] for p in PARAMS]
proute = obj("route " + " ".join(NAMES), (40, 760, 1400, 22), ins=2, outs=len(NAMES) + 1)
for r in [lroute, hroute, froute, croute, mroute, rroute] + eroutes:
    wire(r, 0, proute, 0)
wire(eng, 8, proute, 0)   # 05a: Reset and its Undo set the parameters ("<name> <value>")
# 05a: every parameter's default, for Reset (sent at load, before the parameters' own values)
dflt = msg("defaults " + " ".join(f"{p[0]} {p[6]:g}" for p in PARAMS if p[0] not in ("page", "smode")), (200, 50, 300, 22))
wire(tinit, 2, dflt, 0); wire(dflt, 0, eng, 0)

# ---- the visible Live controls (08a): see-through, over the jsui that draws them (their places from its constants)
SLIDER = dict(showname=0, shownumber=0, relative=0, slidercolor=CLEAR, textcolor=CLEAR, tricolor=CLEAR, trioncolor=CLEAR,
              tribordercolor=CLEAR, focusbordercolor=CLEAR, modulationcolor=CLEAR)
NUMBOX = dict(appearance=0, activebgcolor=CLEAR, activeslidercolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR,
              textcolor=CLEAR, tricolor=CLEAR, tricolor2=CLEAR, activetricolor=CLEAR, activetricolor2=CLEAR,
              lcdcolor=CLEAR, lcdbgcolor=CLEAR, inactivelcdcolor=CLEAR)
# 08b (user 12-08: what is typed must show): the A / D / S / R boxes draw their own value, in the views' text colour
# on the well's colour, in Live's own format; sshaper.adsr.js leaves their insides bare (its jsui would cover them)
# 08c (user 12-08: "lopsided"): Live draws the box in front of the jsui, so it stays see-through apart from its text
# (Menlo 6 as the views), and the jsui under it draws the box and its letter
ADSR_BOX = dict(NUMBOX, textcolor=c255(0xef, 0xee, 0xef), fontname="Menlo", fontsize=6.0)
CONTROLS = {}   # name -> (maxclass, presentation rect, attributes, page, host rect)
TONE_SLIDERS = re.findall(r'"(\w+)"', re.search(r"var SLN = \[(.*?)\];", TONE_JS).group(1))   # (11a: each its own place)
SLX, SLY, SLW, SH = (jsconst(TONE_JS, k) for k in ("SLX", "SLY", "SLW", "SH"))
for i, n in enumerate(TONE_SLIDERS):
    # 13d (user 12-14 08:48: typing a number and Enter did nothing on these): Live's number on (see-through, as the knob
    # standard's dials, whose typed numbers work), so the slider takes typed values
    CONTROLS[n] = ("live.slider", (TONE_R[0] + SLX[i], TONE_R[1] + SLY[i], SLW[i], SH), dict(SLIDER, orientation=1, shownumber=1), TONE_PAGES, TONE_R)
CONTROLS["eqfol"] = ("live.slider", tuple(FOLLOW_R[k] + jsconst(FOLLOW_JS, n) for k, n in ((0, "SX"), (1, "SY"))) +
                     (jsconst(FOLLOW_JS, "SW"), jsconst(FOLLOW_JS, "SH")), dict(orientation=1, **SLIDER), FILTER, FOLLOW_R)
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
            CONTROLS[n] = ("live.numbox", (strip[0] + wx + BOX_IN + (k % 2) * (bw + BOX_GAP), strip[1] + rows[k // 2], bw, BOX_H),
                           ADSR_BOX, page, strip)
# 08c: the layers' LO / HI cut boxes, on the A / D / S / R grid under S and R; the 12 | 24 buttons right of each (the strip
# draws them and sends "p <name> 0|1")
CUT_BW = jsconst(ADSR_JS, "CUT_BW")
for l, wx in enumerate(jsconst(ADSR_JS, "AMP_WX")[:3]):
    bw = (jsconst(ADSR_JS, "AMP_WW") - 2 * BOX_IN - BOX_GAP) / 2
    for k, n in enumerate(CUT_NAMES[4 * l:4 * l + 2]):
        CONTROLS[n] = ("live.numbox", (ASTRIP_R[0] + wx + BOX_IN + k * (bw + BOX_GAP), ASTRIP_R[1] + jsconst(ADSR_JS, "CUT_Y"), CUT_BW, BOX_H),
                       ADSR_BOX, AMP, ASTRIP_R)

# varnames: the old parameters keep theirs (their long names); new ones get sh_<name> (the page script uses them)
# (11a: by name, so taking Tilt out moved no other parameter's varname)
VARNAME = {p[0]: (p[1] if p[0] in ("mode", "order", "fade", "inh", "noise") else "sh_" + p[0]) for p in PARAMS}
# 11b (user 12-11): the lanes' column's controls (sshaper.lanes.js places, shows and hides them as the focus, the modes
# and the page change; they start hidden at the first layout: TIMBRE in focus, every lane in Drag)
TAB = dict(bgcolor=CLEAR, bgoncolor=CLEAR, activebgcolor=CLEAR, activebgoncolor=CLEAR, bordercolor=CLEAR,
           focusbordercolor=CLEAR, textcolor=CLEAR, textoncolor=CLEAR, activetextcolor=CLEAR, activetextoncolor=CLEAR,
           spacing_x=0.0, spacing_y=0.0)
DIAL = dict(showname=0, shownumber=0, dialcolor=CLEAR, activedialcolor=CLEAR, needlecolor=CLEAR, activeneedlecolor=CLEAR,
            panelcolor=CLEAR, textcolor=CLEAR, tricolor=CLEAR, tribordercolor=CLEAR, focusbordercolor=CLEAR)
# 13b (RULEBOOK "Knobs: the standard for every device", measured in Live with Wanderer's probe): a Vertical live.dial
# with every colour at alpha 0, no triangle, no name, its number on (its click area: the ring and the number)
KNOB = dict(appearance=0, activedialcolor=CLEAR, dialcolor=CLEAR, activefgdialcolor=CLEAR, fgdialcolor=CLEAR,
            activeneedlecolor=CLEAR, needlecolor=CLEAR, textcolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR,
            panelcolor=CLEAR, tricolor=CLEAR, color=CLEAR, triangle=0, showname=0, shownumber=1)
L_COLX, L_COLW, L_TABDY, L_TABH, L_ORDY, L_ORDH = (jsconst(LANES_JS, k) for k in ("COL_X", "COL_W", "TAB_DY", "TAB_H", "ORD_Y", "ORD_H"))
R_POSX, R_POSY, R_FADEY, R_DW, R_DH, R_DCY = (jsconst(RCOL_JS, k) for k in ("POS_X", "POS_Y", "FADE_Y", "DIAL_W", "DIAL_H", "DIAL_CY"))
R_MW, R_MH, R_KEYY, R_SCALEY = (jsconst(RCOL_JS, k) for k in ("MENU_W", "MENU_H", "KEY_Y", "SCALE_Y"))
L_FH, L_SH, L_GAP = (jsconst(LANES_JS, k) for k in ("FOCUS_H", "STRIP_H", "GAP"))
def lane_tops(f):
    t, y = [], 0
    for l in range(3):
        t.append(y); y += (L_FH if l == f else L_SH) + L_GAP
    return t
def lane_rects(f, l):   # where sshaper.lanes.js puts lane l's controls when lane f is in focus (this box's coordinates)
    y0 = lane_tops(f)[l]
    return {"mode": (L_COLX, y0, L_COLW, 2 * L_TABDY + L_TABH), "order": (L_COLX, y0 + L_ORDY, L_COLW, L_ORDH),
            "pick": (L_COLX, y0, L_COLW, L_SH)}
def rcol_rects(f, l, s=0):   # 12b: where sshaper.rcol.js puts lane l's POS (and, for TIMBRE, FADE): only while it is open
    if l != f:                  # (12h: s the set: on SHAPE, REVOICE has KEY and SCALE under POS, no FADE)
        return {}
    y0 = lane_tops(f)[l]
    r = {"pos": (R_POSX - R_DW / 2, y0 + R_POSY - R_DCY, R_DW, R_DH)}
    if l == 0 and s == 0:
        r["fade"] = (R_POSX - R_DW / 2, y0 + R_FADEY - R_DCY, R_DW, R_DH)   # (12d: a knob under POS)
    if l == 0 and s == 1:
        r["skey"] = (R_POSX - R_MW / 2, y0 + R_KEYY, R_MW, R_MH)
        r["sscale"] = (R_POSX - R_MW / 2, y0 + R_SCALEY, R_MW, R_MH)
    return r
def at_lanes(r): return (LANES_R[0] + r[0], LANES_R[1] + r[1], r[2], r[3])
def at_rcol(r): return (RCOL_R[0] + r[0], RCOL_R[1] + r[1], r[2], r[3])
DYNAMIC = set()
LANE_P = (("mode", "order", "tpos"), ("mmode", "morder", "mpos"), ("amode", "aorder", "apos"),
          ("rvmode", "rvorder", "rvpos"), ("vwmode", "vworder", "vwpos"), ("svmode", "svorder", "svpos"))   # (12h: six lanes)
for g, (mn, on, pn) in enumerate(LANE_P):
    l = g % 3
    rf = lane_rects(l, l)   # (mode and ORDER: where they sit when their lane is in focus)
    CONTROLS[mn] = ("live.tab", at_lanes(rf["mode"]), dict(multiline=1, num_lines_patching=3, num_lines_presentation=3, **TAB), SEQ, LANES_R)
    CONTROLS[on] = ("live.tab", at_lanes(rf["order"]), dict(multiline=0, num_lines_patching=1, num_lines_presentation=1, **TAB), SEQ, LANES_R)
    # 12b (user 12-12, Live screenshot: "the invisible dials you put in are visible?"): a live.dial with every colour at
    # alpha 0 still draws in Live, so the POS control is a see-through live.slider (proven since 08a on TONE), relative
    # so a click does not jump: dragged up / down like a dial; on the right end's knob (sshaper.rcol.js). The parameter
    # (name, range) is unchanged.
    # 13b (user 12-13 16:40): the RULEBOOK knob standard, a see-through live.dial (KNOB) over the drawn knob
    CONTROLS[pn] = ("live.dial", at_rcol(rcol_rects(l, l)["pos"]), KNOB, SEQ, RCOL_R)
    DYNAMIC |= {mn, on, pn}
# 12b: FADE a see-through live.slider over the right end's FADE; 12d: a knob like POS (relative, dragged up / down)
CONTROLS["fade"] = ("live.dial", at_rcol(rcol_rects(0, 0)["fade"]), KNOB, SEQ, RCOL_R)   # (13b: a live.dial)
DYNAMIC.add("fade")
# 12h (user 12-13 14:01 .. 14:03, new_layout_v3): KEY and SCALE, two live.menus drawn by Live (no labels: "just boxes
# containing menus for keys and scales"), in the views' well, track and text colours; on REVOICE under its POS
MENU = dict(bgcolor=c255(0x10, 0x0f, 0x11), activebgcolor=c255(0x10, 0x0f, 0x11), bordercolor=c255(0x4b, 0x4c, 0x4e),
            focusbordercolor=CLEAR, textcolor=c255(0xef, 0xee, 0xef), tricolor=c255(0x8a, 0x8b, 0x8c), fontname="Menlo", fontsize=6.0)
for n in ("skey", "sscale"):
    CONTROLS[n] = ("live.menu", at_rcol(rcol_rects(0, 0, 1)[n]), MENU, SEQ, RCOL_R)
    DYNAMIC.add(n)
for n, c in CONTROLS.items():
    if n in DYNAMIC:
        continue
    add_page(VARNAME[n], c[3])
EQ_NAMES = [n for n in NAMES[NAMES.index("eqlo"):NAMES.index("gain")]
            if n not in ("mamt", "eqfol", "fslope", "spread", "sync", "adrift", "speed")]
TARGETS = {"mode": [eng, lin, lanes, rcol], "mmode": [eng, lin, lanes, rcol], "amode": [eng, lin, lanes, rcol], "order": [eng, lin, lanes],
           "morder": [eng, lin, lanes], "aorder": [eng, lin, lanes], "fade": [eng, lin, rcol], "page": [hdr, amenu, lanes, rcol, lin, snd, mov],
           "inh": [eng, tone], "noise": [eng, tone], "harm": [eng, tone], "mamt": [eng, tone], "speed": [eng], "rate": [eng, tone],
           "sync": [eng, tone], "gain": [eng, tone], "finh": [eng, tone], "fnoise": [eng, tone], "anchor": [eng, tone, eqv, amenu],
           "eqfol": [eng, eqv, fol], "fslope": [eng, eqv, fol, hdr], "spread": [eng, snd], "adrift": [eng], "smode": [snd],
           # 11a
           "drift": [eng, tone], "width": [eng, tone], "hpo": [eng, eqv], "hps": [eng, eqv, fol],
           "tpos": [eng, lin, rcol], "mpos": [eng, lin, rcol], "apos": [eng, lin, rcol],
           "shim": [eng, tone],
           # 12h
           "rvmode": [eng, lin, lanes, rcol], "vwmode": [eng, lin, lanes, rcol], "svmode": [eng, lin, lanes, rcol],
           "rvorder": [eng, lin, lanes], "vworder": [eng, lin, lanes], "svorder": [eng, lin, lanes],
           "rvpos": [eng, lin, rcol], "vwpos": [eng, lin, rcol], "svpos": [eng, lin, rcol],
           "skey": [eng], "sscale": [eng], "pitch": [eng, tone]}
for n in EQ_NAMES:   # the EQ's, the FILTER envelope's and the master AMP envelope's
    TARGETS[n] = [eng, eqv if n.startswith("eq") else (fenv if n.startswith("fe") or n[0] == "f" else ampv)]
    if n in ("eqfo", "eqfr"):
        TARGETS[n].append(hdr)
for n in NAMES[NAMES.index("aorder") + 1:NAMES.index("rate")]:   # the layers' envelopes
    TARGETS[n] = [eng, ampv]
for n in CUT_NAMES:   # 08c: the cuts (the strip lights a cut that is on and its slope)
    TARGETS[n] = [eng, astrip]
assert set(TARGETS) == set(NAMES), set(NAMES) ^ set(TARGETS)
# 12h (user 12-13: "limit the undo to the absolute minimum"; the page "dont need this at all"): the page is a Hidden
# parameter: not in Live's undo history, not saved (a set opens on the first page), not automatable
HIDDEN_PARAMS = ("page",)
dials = {}
for i, (name, longn, short, ptype, lo, hi, init, ustyle, expo, enum) in enumerate(PARAMS):
    px, py = 40 + (i % 16) * 90, 800 + (i // 16) * 110
    cls, extra, units = "live.dial", {}, None
    if name in CUT_NAMES and ustyle == 3:   # 08c: the cut boxes read plain whole Hz ("300", "20000": "20.0 kHz" does not fit)
        ustyle, units = 9, "%.0f"
    if name in ("drift", "shim"):   # (11a) DRIFT and (12c) SHIMMER read cents ("3.0 ct")
        ustyle, units = 9, "%.1f ct"
    if name == "pitch":   # (12h) PITCH reads semitones, one decimal ("12.0 st"), as the TONE column draws it
        ustyle, units = 9, "%.1f st"
    if name in ADSR_NAMES and ustyle == 2:   # 08c (user 12-08): the boxes read whole ms ("5 ms", "1500 ms"), Custom units
        ustyle, units = 9, "%.0f ms"   # (Live's unit styles: 0 Int, 1 Float, 2 Time, 3 Hertz, 4 dB, 5 %, 6 Pan, 7 Semitones, 8 MIDI, 9 Custom)
    if name in CONTROLS:
        cls, pres, look, page, _ = CONTROLS[name]
        extra = dict(presentation=1, presentation_rect=[float(v) for v in pres], **look, **({"hidden": 1} if BODY not in on_pages(page) or name in DYNAMIC else {}))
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

# the ANCHOR menu's box goes last, so it is in front of every Live control while shown
boxes.append(boxes.pop(next(i for i, b in enumerate(boxes) if b["box"]["id"] == amenu)))
wire(aroute, 0, proute, 0)

# the page: show one page's boxes, hide the others' ([thispatcher] scripting by varname)
psel = obj("sel " + " ".join(str(k) for k in range(NPAGES)), (1050, 1200, 60, 22), ins=2, outs=NPAGES + 1)
wire(dials["page"], 0, psel, 0)
tpat = obj("thispatcher", (1050, 1290, 80, 22), ins=1, outs=2)
for k in range(NPAGES):
    others = sorted({v for j in range(NPAGES) if j != k for v in PAGES[j]} - set(PAGES[k]))   # (12h: BODY and SHAPE share boxes)
    m = msg(", ".join([f"script show {v}" for v in PAGES[k]] + [f"script hide {v}" for v in others]), (1050 + k * 320, 1230, 300, 22))
    wire(psel, k, m, 0); wire(m, 0, tpat, 0)
wire(aroute, 1, tpat, 0)   # the menu's "script show / hide sh_amenu"
wire(lanes, 0, tpat, 0)    # (11b) the lanes' column places and shows its controls
wire(rcol, 0, tpat, 0)     # (12b) and the right end its own

# 09a (user 12-08, mockup v24/c): the show-case, a C++ display over the whole middle section, hidden; a held sweep shows
# it and its let-go hides it. It is on no page and takes no clicks, so the pages' layout checks leave it out.
# 09c (user 12-09: in Live it showed only over the TONE column, the line display and the header stayed in front of it):
# while it shows, the middle section's own views are hidden (every page's boxes and the header); on let-go it hides
# and the page dial is banged, so the page's own script shows that page's boxes again
show = box("sshaper.show", (1300, 300, 560, 161), ins=1, outs=1, pres=SHOW_R, varname="sh_show", hidden=1, ignoreclick=1,
           annotation=INFO, annotation_name="Sshaper")
wire(eng, 2, show, 0); wire(eng, 3, show, 0)   # (the press's tones; the circles' other messages it ignores)
wire(croute, 1, show, 0); wire(mroute, 1, show, 0)
sroute2 = obj("route on off", (1300, 480, 80, 22), ins=2, outs=3)
wire(show, 0, sroute2, 0)
MIDDLE = list(dict.fromkeys(v for pg in PAGES for v in pg)) + ["sh_hdr"]
son = msg(", ".join([f"script hide {v}" for v in MIDDLE + [VARNAME[n] for n in sorted(DYNAMIC)] + [f"sh_lpick{l}" for l in range(6)]]
                    + ["script show sh_show"]), (1300, 520, 300, 22))
soff = msg("script hide sh_show, script show sh_hdr", (1300, 560, 200, 22))
stb = obj("t b b", (1300, 600, 40, 22), ins=1, outs=2, outtypes=["bang", "bang"])
wire(sroute2, 0, son, 0); wire(son, 0, tpat, 0)
wire(sroute2, 1, stb, 0); wire(stb, 1, soff, 0); wire(soff, 0, tpat, 0); wire(stb, 0, dials["page"], 0)
boxes.append(boxes.pop(next(i for i, b in enumerate(boxes) if b["box"]["id"] == show)))   # (last: in front)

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
                             for j in ("header", "tone", "follow", "adsr", "anchor", "lanes", "rcol", "random")] +
                            [{"name": f"{x}.mxo", "type": "iLaX"} for x in ("sshaper~", "sshaper.circle", "sshaper.line", "sshaper.eq", "sshaper.show")],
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
    # each page: its views never overlap, and with the wheels and the header they cover the whole device
    by_var = {b["box"].get("varname"): b["box"] for b in boxes if b["box"].get("varname")}
    for k, page in enumerate(PAGES):
        for v in page:
            assert v in by_var, f"no box named {v}"
            assert bool(by_var[v].get("hidden")) == (v not in PAGES[0]), f"{v}: must start {'shown' if v in PAGES[0] else 'hidden'}"
        shown = [by_var[v] for v in page if not by_var[v]["maxclass"].startswith("live.")]
        regions = [byid[x]["presentation_rect"] for x in (snd, hdr, mov)] + [b["presentation_rect"] for b in shown]
        for i in range(len(regions)):
            for j in range(i + 1, len(regions)):
                assert not overlap(regions[i], regions[j]), ("boxes overlap", regions[i], regions[j])
        assert abs(sum(r[2] * r[3] for r in regions) - DEVICE_W * DEV_H) < 1e-6, f"page {k}'s boxes do not cover the device"
    # every visible Live control: on its page, inside the jsui that draws it, over no C++ display (RULEBOOK 06b: Live
    # draws a C++ display over a Live control) and over no other control
    cpp_on = {k: [CPP[x] for x in CPP if x in (snd, mov) or byid[x].get("varname") in PAGES[k]] for k in range(NPAGES)}
    assert PAGES[BODY] == PAGES[SHAPE], "12h: BODY and SHAPE show the same boxes"
    assert set(PAGES[RANDOM]) == {"sh_random", "sh_tone", "sh_anchorbtn"} | {VARNAME[n] for n in TONE_SLIDERS}, PAGES[RANDOM]
    for k in range(NPAGES):
        mine = [by_var[v] for v in PAGES[k] if by_var[v]["maxclass"].startswith("live.")]
        for bb in mine:
            r = bb["presentation_rect"]
            host = next((c[4] for n, c in CONTROLS.items() if VARNAME[n] == bb["varname"]), TONE_R if bb["varname"] == "sh_anchorbtn" else None)
            assert host[0] <= r[0] and r[0] + r[2] <= host[0] + host[2] + 1e-9 and host[1] <= r[1] and r[1] + r[3] <= host[1] + host[3] + 1e-9, bb["varname"]
            for c in cpp_on[k]:
                assert not overlap(r, c), ("a Live control over a C++ display", bb["varname"], c)
            for o in mine:
                assert o is bb or not overlap(r, o["presentation_rect"]), ("Live controls overlap", bb["varname"], o["varname"])
    # 11b: the lanes' column's controls, in every layout its view makes (each focus, any modes): inside the column, over
    # no C++ display, apart from each other; its constants match line.h's
    lh = (ROOT / "source/display/line.h").read_text()
    # (12b: the column's width is its own: line.h's column lies outside the line view's box since 11b)
    for k in ("COL_X", "FOCUS_H", "STRIP_H", "GAP", "TAB_DY", "TAB_H", "ORD_Y", "ORD_H"):
        assert float(re.search(rf"\b{k} = ([\d.]+)", lh).group(1)) == jsconst(LANES_JS, k), f"lanes.js {k} differs from line.h"
    assert (jsconst(LANES_JS, "BOX_X"), jsconst(LANES_JS, "BOX_Y"), jsconst(LANES_JS, "W"), jsconst(LANES_JS, "H")) == LANES_R
    assert LINE_R[0] == LANES_R[0] + LANES_R[2] and abs(float(re.search(r"\bRX = ([\d.]+);", lh).group(1)) - LINE_X0 - LINE_R[2]) < 1e-9
    # 12b: the right end starts where the line view's box ends, and its constants are line.h's minus RX
    lx = {k: float(re.search(rf"\b{k} = ([^,;]+)[,;]", lh).group(1)) if re.match(r"^[\d.]+$", re.search(rf"\b{k} = ([^,;]+)[,;]", lh).group(1)) else None
          for k in ("RX", "WX", "WW", "FADE_W", "FADE_Y0", "FADE_Y1", "POS_Y", "POS_R", "FOCUS_H", "STRIP_H", "GAP")}
    rx = lx["RX"]
    assert RCOL_R[0] == LINE_R[0] + LINE_R[2] and RCOL_R[0] + RCOL_R[2] == TONE_R[0] and RCOL_R[1:] == (27, jsconst(RCOL_JS, "W"), 142)[0:1] + (jsconst(RCOL_JS, "W"), 142)
    assert (jsconst(RCOL_JS, "BOX_X"), jsconst(RCOL_JS, "BOX_Y"), jsconst(RCOL_JS, "W"), jsconst(RCOL_JS, "H")) == RCOL_R
    assert jsconst(RCOL_JS, "RX") == rx and jsconst(RCOL_JS, "WELL_R") == lx["WX"] + lx["WW"] - rx
    # 12d: the knobs inside the well, inside the open lane; 12h (new_layout_v3): their column centred in the wells' end
    assert jsconst(RCOL_JS, "POS_X") == jsconst(RCOL_JS, "WELL_R") / 2, "the knobs' column centred in the wells' end"
    assert jsconst(RCOL_JS, "POS_X") + jsconst(RCOL_JS, "POS_R") + 2 <= jsconst(RCOL_JS, "WELL_R")
    assert jsconst(RCOL_JS, "FADE_Y") - R_DCY + R_DH <= lx["FOCUS_H"] and jsconst(RCOL_JS, "POS_Y") - R_DCY >= 0, "13b: the dials inside the open lane"
    assert (R_DW, R_DH) == (30, 36) and abs(R_DCY - (0.75 + 12.8)) < 1e-9 and abs(jsconst(RCOL_JS, "LABEL_DY") - 17.3) < 2, "13b: Live's Vertical dial (RULEBOOK)"
    assert jsconst(RCOL_JS, "CHEV_X") == lx["WX"] + lx["WW"] - 12 - rx
    for k in ("FOCUS_H", "STRIP_H", "GAP"):
        assert jsconst(RCOL_JS, k) == lx[k], f"rcol.js {k} differs from line.h"
    assert re.search(rf"X0 = {LINE_X0};", (ROOT / "source/projects/sshaper.line/sshaper.line.cpp").read_text())
    for f, st in [(f, st) for f in range(3) for st in range(2)]:   # (12h: each set: BODY's FADE, SHAPE's KEY / SCALE)
        rs = []
        for l in range(3):
            r = lane_rects(f, l)
            rs += [at_lanes(x) for x in ([r["mode"], r["order"]] if l == f else [r["pick"]])]
            rs += [at_rcol(x) for x in rcol_rects(f, l, st).values()]   # (12b: POS and FADE at the right end)
        for a in rs:
            host = LANES_R if a[0] < RCOL_R[0] else RCOL_R
            assert host[0] <= a[0] and a[0] + a[2] <= host[0] + host[2] and host[1] <= a[1] and a[1] + a[3] <= host[1] + host[3] + 1e-9, a
            for c in cpp_on[BODY]:
                assert not overlap(a, c), ("a lanes control over a C++ display", a)
        for i in range(len(rs)):
            for j in range(i + 1, len(rs)):
                assert not overlap(rs[i], rs[j]), ("lanes controls overlap", f, rs[i], rs[j])
    LANE_CTRLS = {VARNAME[n] for n in DYNAMIC} | {f"sh_lpick{l}" for l in range(6)}
    for v in LANE_CTRLS:
        assert by_var[v].get("hidden") == 1, f"{v}: the lanes' column shows it"
        assert v in LANES_JS or v in RCOL_JS, f"{v}: unknown to sshaper.lanes.js / sshaper.rcol.js"
    sb = byid[show]   # 09a: the show-case starts hidden, takes no clicks, sits in front and covers the middle section
    assert sb.get("hidden") == 1 and sb.get("ignoreclick") == 1 and boxes[-1]["box"] is sb and sb["presentation_rect"] == [float(v) for v in SHOW_R]
    assert SHOW_R[0] == SOUND_R[2] and SHOW_R[0] + SHOW_R[2] == MOVE_R[0]
    assert re.search(r"W = 560, H = 161;", (ROOT / "source/display/show.h").read_text()), "show.h's box differs"
    for b in boxes:   # (no other Live control is visible)
        bb = b["box"]
        if bb["maxclass"].startswith("live.") and bb.get("presentation_rect"):
            assert any(bb["varname"] in p for p in PAGES) or bb["varname"] in LANE_CTRLS, bb["varname"]
    # the code agrees with the layout
    for f, rr in (("header", HEADER_R), ("tone", TONE_R), ("follow", FOLLOW_R), ("random", RANDOM_R)):
        js = (OUT / f"sshaper.{f}.js").read_text()
        assert (jsconst(js, "W"), jsconst(js, "H")) == (rr[2], rr[3]), f"sshaper.{f}.js's W, H differ"
    assert (jsconst(ADSR_JS, "FILTER_W"), jsconst(ADSR_JS, "H")) == (FSTRIP_R[2], FSTRIP_R[3]), "sshaper.adsr.js's FILTER box differs"
    assert (jsconst(ADSR_JS, "AMP_W"), jsconst(ADSR_JS, "AMP_H")) == (ASTRIP_R[2], ASTRIP_R[3]), "sshaper.adsr.js's AMP box differs"
    assert re.findall(r'"(\w+)"', re.search(r"var CUTS = \[(.*?)\];", ADSR_JS).group(1)) == CUT_NAMES, "sshaper.adsr.js's CUTS differ"
    assert TONE_SLIDERS == ["harm", "inh", "noise", "finh", "fnoise", "mamt", "rate", "sync", "drift", "width", "shim", "gain", "pitch"], TONE_SLIDERS
    assert re.findall(r'"([^"]+)"', re.search(r"N\[NSCALES\] = \{(.*?)\};", (ROOT / "source/engine/shape.h").read_text()).group(1)) == SCALES, "12h: SCALE's names differ from shape.h"
    assert all(n in (ROOT / "source/projects/sshaper_tilde/sshaper_tilde.cpp").read_text() for n in ("\"rvpos\"", "\"skey\"", "\"sscale\"", "\"pitch\"", "\"rcommit\"", "\"raction\"")), "12h: sshaper~ doesn't know a new message"
    assert len(SLX) == len(SLY) == len(SLW) == len(TONE_SLIDERS)
    assert "tilt" not in NAMES and VARNAME["mmode"] == "sh_mmode", "11a: Tilt is out; the others keep their varnames"
    for n in TONE_SLIDERS:   # (the TONE view's ranges are the parameters')
        r = re.search(rf"\b{n}: \[(-?[\d.]+), (-?[\d.]+), ", TONE_JS)
        p = PARAMS[NAMES.index(n)]
        assert r and (float(r.group(1)), float(r.group(2))) == (p[4], p[5]), f"sshaper.tone.js's range for {n} differs"
    # 11b (RULEBOOK, UI Process: the box is used, the edges line up): the two columns' rows on the same lines (12c: GAIN and SHIMMER the last),
    # the last row's bottom 5.6 px over the panel's end, nothing side by side closer than 9 px
    rows = sorted(set(SLY))
    assert rows == jsconst(TONE_JS, "ROW_Y") and min(SLY) == 0 and abs(max(SLY) + SH - 133) < 0.01, "TONE's rows differ (12d: from the wells' top to their bottom)"
    for i in range(len(TONE_SLIDERS)):
        for j in range(i + 1, len(TONE_SLIDERS)):
            if SLY[i] == SLY[j]:
                assert abs(SLX[i] - SLX[j]) >= SLW[min(i, j, key=lambda k: SLX[k])] + 9, ("TONE sliders too close", TONE_SLIDERS[i], TONE_SLIDERS[j])
    assert re.search(r"HOFF = -2;", eh := (ROOT / "source/display/eq.h").read_text()) and PARAMS[NAMES.index("hpo")][4] == -2 == PARAMS[NAMES.index("hpo")][6]
    g = PARAMS[NAMES.index("gain")]
    assert (jsconst(TONE_JS, "GAIN_LO"), jsconst(TONE_JS, "GAIN_HI"), jsconst(TONE_JS, "GAIN_EXP")) == (g[4], g[5], g[8]), "GAIN's range differs"
    assert jsconst(TONE_JS, "RATE_EXP") == PARAMS[NAMES.index("rate")][8] == RATE_EXP, "SPEED's taper differs"
    assert jsconst(TONE_JS, "DRIFT_EXP") == PARAMS[NAMES.index("drift")][8] and jsconst(TONE_JS, "SHIM_EXP") == PARAMS[NAMES.index("shim")][8], "DRIFT's / SHIMMER's taper differs"
    assert abs(50 * 0.4 ** DRIFT_EXP - 10) < 0.01 and abs(50 * 0.5 ** SHIM_EXP - 10) < 0.01, "12h: 10 ct at 40 % (DRIFT) and at the middle (SHIMMER)"
    for envs, var in ((FILTER_ADSR, "FILTER_ENV"), (AMP_ADSR, "AMP_ENV")):
        js = re.search(rf"var {var} = \[(.*?)\];", ADSR_JS).group(1)
        assert re.findall(r'"(\w+)"', js) == sum(envs, []), f"sshaper.adsr.js's {var} differs"
    eh = (ROOT / "source/display/eq.h").read_text()
    assert re.search(r"EQ_W = 355, EQ_H = 142, FENV_W = 138, ENV_H = 108, AMP_W = 560;", eh), "eq.h's boxes differ"
    assert (EQ_R[2:], FENV_R[2:], AMP_R[2:]) == ((355, 142), (138, 108), (560, 96))
    assert re.search(r"AMP_H = 96;", eh) and AMP_R[1] + AMP_R[3] == ASTRIP_R[1] and ASTRIP_R[1] + ASTRIP_R[3] == DEV_H
    # the strips' wells continue eq.h's: FENV_X, FENV_WW, ampX(i), AMP_GW; ENV_WH = ENV_H + the strip's WELL_H
    assert re.search(r"FENV_X = 5, FENV_WW = 128;", eh) and jsconst(ADSR_JS, "FILTER_WX") == [5] and jsconst(ADSR_JS, "FILTER_WW") == 128
    assert re.search(r"AMP_GW = \(AMP_W - 10 - 18 - 14\) / 4\.0;", eh) and re.search(r"5 \+ i \* \(AMP_GW \+ 6\) \+ \(i == 3 \? 14 : 0\)", eh)
    gw = (560 - 10 - 18 - 14) / 4
    assert jsconst(ADSR_JS, "AMP_WW") == gw and jsconst(ADSR_JS, "AMP_WX") == [5 + i * (gw + 6) + (14 if i == 3 else 0) for i in range(4)]
    assert re.search(r"ENV_WH = 134;", eh) and 108 + jsconst(ADSR_JS, "WELL_H") == 134 and 96 + jsconst(ADSR_JS, "AMP_WELL_H") == 134
    assert re.search(r"W = 392, H = 142", (ROOT / "source/display/line.h").read_text()), "line.h's box differs from LINE_R"
    assert re.search(r"W = 155, H = 169", (ROOT / "source/display/circle.h").read_text()), "circle.h's box differs"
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
