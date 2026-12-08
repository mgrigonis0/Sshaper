#!/usr/bin/env python3
"""Generate the Sshaper Max for Live device (never hand-edit the outputs).

Writes devices/sshaper/Sshaper/Sshaper.maxpat (plain patcher) and Sshaper.amxd (the same, as a Live instrument).
Same generator design as Tshaper's and Fshaper's tools/build_device.py (proven in Live 11).

Notes:    midiin -> midiparse -> [prepend note] -> sshaper~ (velocity 0 = off). Chords: 8 voices.
Tempo:    live.path live_set -> live.observer tempo -> [prepend tempo] -> sshaper~ (roads are tempo-synced).
Signal:   sshaper~ (outlets 0, 1) -> plugout~
Layout:   mockup v08, 820 x 169: the SOUND circle (left), the middle section (header on top; two pages under it), the
          MOVEMENT circle (right). LINES page: the two memory lines (sshaper.line) and the TONE column (jsui). EQ page:
          the FOLLOW column (jsui) and the EQ display (sshaper.eq). The header (jsui) has the page tabs, Order, the
          status, Reroll and Undo. The hidden Page parameter shows one page: [thispatcher] script show / hide by
          varname. No two boxes of a page overlap, and each page covers the middle section (checked below).
Displays: sshaper.circle, sshaper.line and sshaper.eq are C++ UI objects (source/display/); their messages go to
          sshaper~ (outlets 2..6 answer them). "p <name> <v>" from any display goes to that hidden Live parameter.
Knobs:    Live's own dials (visible, 24 x 24, Carbon) for the TONE dials (LINES page) and the FOLLOW dials (EQ page).
          The rest are hidden Live parameters, drawn and dragged in the displays.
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


def valueof(longname, short, ptype, lo, hi, init, unitstyle=1, exponent=1.0, enum=None, invisible=0, initial_enable=1):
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
    return {"valueof": v}


def c255(r, g, b, a=1.0):
    return [r / 255, g / 255, b / 255, a]


# --------------------------------------------------------------------------------------------- the layout (mockup v10)
DEVICE_W, DEV_H = 820, 169
SOUND_R = (0, 0, 155, 169)          # sshaper.circle kind 0 (its panel at 4, 4, 147 x 161)
HEADER_R = (155, 0, 510, 27)        # the header jsui (the middle section's panel starts at its y 4)
LINE_R = (155, 27, 400, 142)        # LINES page: sshaper.line (05a: 34 px narrower)
TONE_R = (555, 27, 110, 142)        # LINES page: the TONE jsui (05a: with the layers' FOLLOW and the anchor)
FOLLOW_R = (155, 27, 88, 142)       # SHAPE page: its left column jsui (EQ FOLLOW, SLOPE)
EQ_R = (243, 27, 422, 142)          # SHAPE page: sshaper.eq
MOVE_R = (665, 0, 155, 169)         # sshaper.circle kind 1
TONE_X, TONE_Y0, TONE_DY = 16, 29, 30       # the TONE dials' centres in the TONE box (sshaper.tone.js DIAL_X, ...)
FOLLOW_X, FOLLOW_Y0, FOLLOW_DY = 24, 29, 32  # the EQ FOLLOW dial's centre in the SHAPE column (sshaper.follow.js)
FOL_X, FOL_Y0, FOL_DY = 79, 29, 30          # the layers' FOLLOW knobs' centres in the TONE box (drawn by sshaper.tone.js)
DIAL, DIAL_S = 24, 16                       # the dials' size; the FOLLOW dials beside the TONE ones (mockup v10, r 6.2)
STORES = 8                          # source/engine/state.h STORES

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
INFO = ("Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into "
        "+ (add), the rings (blend into a newly rolled sound) or - (prune); along + and -, left to right, the tones "
        "aim low .. mids .. high, and the SPREAD knob (bottom-right) sets how far around the aim they land; along the "
        "rings, a little .. a lot of change; the distance from the centre is the strength. Let go to keep it: a new "
        "point on the TIMBRE line. MOVEMENT circle (right): + (more tones wobble, or deeper), the third arc (a new "
        "speed, slow .. fast; the distance: how many tones take it), - (tones calm); the SYNC knob sets how much the "
        "tones move together, AMP DRIFT how deep each moving tone's loudness rises and falls over bars: a new point on the MOVEMENT line. LINES: each line has Drag, Road and Seq; shift and "
        "stretch move a road or a sequence. SHAPE: the EQ curve (alt-drag a bump: its width); F is the filter (drag up "
        "/ down: resonance); the FILTER envelope (its AMOUNT knob: how far it moves F) and the AMP envelope beside it. "
        "Undo removes the last point; Reset (click twice) starts everything over, and Undo right after brings it back.")
EQ_PAGE = []    # boxes shown only on the EQ page (hidden at first); LINE_PAGE: only on the LINES page
LINE_PAGE = []
snd = box("sshaper.circle", (500, 300, 155, 169), ins=1, outs=1, pres=SOUND_R, kind=0, annotation=INFO, annotation_name="Sshaper")
mov = box("sshaper.circle", (900, 300, 155, 169), ins=1, outs=1, pres=MOVE_R, kind=1, annotation=INFO, annotation_name="Sshaper")
hdr = box("jsui", (500, 230, 510, 27), ins=1, outs=1, pres=HEADER_R, filename="sshaper.header.js", parameter_enable=0,
          border=0, annotation=INFO, annotation_name="Sshaper", background=1)
lin = box("sshaper.line", (500, 520, 400, 142), ins=1, outs=1, pres=LINE_R, varname="sh_line", annotation=INFO, annotation_name="Sshaper")
tone = box("jsui", (960, 520, 110, 142), ins=1, outs=1, pres=TONE_R, filename="sshaper.tone.js", parameter_enable=0,
           border=0, varname="sh_tone", annotation=INFO, annotation_name="Sshaper", background=1)
fol = box("jsui", (500, 700, 88, 142), ins=1, outs=1, pres=FOLLOW_R, filename="sshaper.follow.js", parameter_enable=0,
          border=0, varname="sh_follow", annotation=INFO, annotation_name="Sshaper", background=1, hidden=1)
eqv = box("sshaper.eq", (600, 700, 422, 142), ins=1, outs=1, pres=EQ_R, varname="sh_eq", annotation=INFO, annotation_name="Sshaper", hidden=1)
LINE_PAGE += ["sh_line", "sh_tone"]
EQ_PAGE += ["sh_follow", "sh_eq"]
wire(eng, 2, snd, 0); wire(eng, 3, mov, 0); wire(eng, 4, lin, 0); wire(eng, 5, hdr, 0); wire(eng, 6, eqv, 0)
# 06b: the circles' corner knobs send "p <name> <v>" (SPREAD, SYNC) like the other displays
croute = obj("route p", (500, 480, 60, 22), ins=2, outs=2)
wire(snd, 0, croute, 0); wire(croute, 1, eng, 0)
mroute = obj("route p", (900, 480, 60, 22), ins=2, outs=2)
wire(mov, 0, mroute, 0); wire(mroute, 1, eng, 0)

# "p <name> <v>" from the displays -> the hidden parameters; the line's "hdr ..." -> the header; the rest -> sshaper~
lroute = obj("route p hdr", (500, 680, 80, 22), ins=2, outs=3)
wire(lin, 0, lroute, 0); wire(lroute, 1, hdr, 0); wire(lroute, 2, eng, 0)
hroute = obj("route p", (1050, 260, 60, 22), ins=2, outs=2)
wire(hdr, 0, hroute, 0); wire(hroute, 1, eng, 0)
froute = obj("route p", (500, 860, 60, 22), ins=2, outs=2)
wire(fol, 0, froute, 0)
eroute = obj("route p", (600, 860, 60, 22), ins=2, outs=2)
wire(eqv, 0, eroute, 0)
troute = obj("route p", (960, 680, 60, 22), ins=2, outs=2)
wire(tone, 0, troute, 0)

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
MS = 3.0   # exponent of the ms parameters (finer at the short end), HAND-PICKED
PARAMS = [
    ("mode", "Mode", "Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
    ("order", "Order", "Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
    # agreed (12-03): "Inharmonic fade length", 0-100 %, default 40 %, 0 % allowed on purpose
    ("fade", "Inharm Fade", "Inh Fade", 0, 0, 100, 40, 5, 1.0, None),
    # TONE (user, 12-03, mockup v05; ranges HAND-PICKED): the inharmonic and noise layers' levels, and the tilt
    ("inh", "Inharmonic", "Inharmonic", 0, -24, 12, 0, 4, 1.0, None),
    ("noise", "Noise", "Noise", 0, -24, 12, 0, 4, 1.0, None),
    # 04d (user 12-04: the high end goes first): -12 .. +6 dB/oct, the corner comes down as the slope grows (synth.h)
    ("tilt", "Tilt", "Tilt", 0, -12, 6, 0, 1, 1.0, None),
    # ---- 04d (mockup v08)
    ("mmode", "Move Mode", "Move Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
    ("page", "Page", "Page", 2, 0, 1, 0, 0, 1.0, ["Lines", "Shape"]),   # (05a: the EQ page is SHAPE)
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
    ("fed", "Fenv Decay", "FE Dec", 0, 0, 10000, 300, 2, MS, None),
    ("feh", "Fenv Sustain", "FE Sus", 0, 0, 1, 0.4, 1, 1.0, None),
    ("fer", "Fenv Release", "FE Rel", 0, 0, 10000, 200, 2, MS, None),
    ("aa", "Amp Attack", "Amp Att", 0, 0, 10000, 5, 2, MS, None),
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
    # HAND-PICKED); its dial sits in the sound circle's well, bottom-left, on both pages
    ("spread", "Spread", "Spread", 0, 0.3, 4, 1, 1, 1.0, None),
    # ---- 06b (agreed 12-06, mockup v11): SYNC, the glue every movement pull moves toward (0 .. 70 % = TOGETHER_MAX,
    # agreed 12-05; starts at 0, as a new line did); the FILTER envelope's AMOUNT, Operator-style (its levels are 0 .. 1
    # of it; -6 .. +6 octaves, starts at +3: HAND-PICKED)
    ("sync", "Sync", "Sync", 0, 0, 70, 0, 5, 1.0, None),
    ("feamt", "Fenv Amount", "FE Amount", 0, -6, 6, 3, 1, 1.0, None),
    # ---- 06c (user 12-07): AMP DRIFT, how deep a moving tone's loudness dips over its slow swell (0 .. 24 dB, starts 12:
    # HAND-PICKED); the movement circle's second knob, bottom-left
    ("adrift", "Amp Drift", "Amp Drift", 0, 0, 24, 12, 4, 1.0, None),
]
NAMES = [p[0] for p in PARAMS]
proute = obj("route " + " ".join(NAMES), (40, 760, 900, 22), ins=2, outs=len(NAMES) + 1)
for r in (lroute, hroute, froute, eroute, troute, croute, mroute):
    wire(r, 0, proute, 0)
wire(eng, 8, proute, 0)   # 05a: Reset and its Undo set the parameters ("<name> <value>")
# 05a: every parameter's default, for Reset (sent at load, before the parameters' own values)
dflt = msg("defaults " + " ".join(f"{p[0]} {p[6]:g}" for p in PARAMS if p[0] != "page"), (200, 50, 300, 22))
wire(tinit, 2, dflt, 0); wire(dflt, 0, eng, 0)

PANEL, TRACK, NEEDLE = c255(0x1f, 0x1f, 0x20), c255(0x4b, 0x4c, 0x4e), c255(0xef, 0xee, 0xef)
ACCENT = (0x46, 0x9b, 0xc5)   # sky blue (the user, 2026-12-03; RULEBOOK "Look")
LOOK = dict(showname=0, shownumber=0, panelcolor=PANEL, dialcolor=TRACK, activefgdialcolor=TRACK,
            activedialcolor=c255(*ACCENT), needlecolor=NEEDLE, activeneedlecolor=NEEDLE, focusbordercolor=c255(0, 0, 0, 0))
def at(cx, cy, size=DIAL):
    return (cx - size / 2, cy - size / 2, size, size)
KNOBS = {}
for k, name in enumerate(("inh", "noise", "tilt", "mamt")):
    KNOBS[name] = dict(pres=at(TONE_R[0] + TONE_X, TONE_R[1] + TONE_Y0 + k * TONE_DY), **LOOK)
# (06b: the layers' FOLLOW knobs are drawn by the TONE view, sshaper.tone.js, their values beside them)
KNOBS["eqfol"] = dict(pres=at(FOLLOW_R[0] + FOLLOW_X, FOLLOW_R[1] + FOLLOW_Y0), hidden=1, **LOOK)
# (06b: SPREAD and SYNC are drawn by the circles, circle.h; RULEBOOK: no Live control over a C++ display)
# varnames: the old parameters keep theirs (their long names); new ones get sh_<name> (the page script uses them)
VARNAME = {p[0]: (p[1] if i < 6 else "sh_" + p[0]) for i, p in enumerate(PARAMS)}
LINE_PAGE += [VARNAME[n] for n in ("inh", "noise", "tilt", "mamt")]
EQ_PAGE += [VARNAME["eqfol"]]
EQ_NAMES = [n for n in NAMES[NAMES.index("eqlo"):] if n not in ("mamt", "eqfol", "fslope", "spread", "sync", "adrift")]
TARGETS = {"mode": [eng, lin, hdr], "mmode": [eng, lin, hdr], "order": [eng, hdr], "fade": [eng, lin], "page": [hdr],
           "inh": [eng, tone], "noise": [eng, tone], "tilt": [eng, tone], "mamt": [eng, tone],
           "finh": [eng, tone], "fnoise": [eng, tone], "anchor": [eng, tone, eqv],
           "eqfol": [eng, eqv, fol], "fslope": [eng, eqv, fol, hdr], "spread": [eng, snd], "sync": [eng, mov], "adrift": [eng, mov]}
for n in EQ_NAMES:
    TARGETS[n] = [eng, eqv] + ([hdr] if n in ("eqfo", "eqfr") else [])
assert set(TARGETS) == set(NAMES), set(NAMES) ^ set(TARGETS)
dials = {}
for i, (name, longn, short, ptype, lo, hi, init, ustyle, expo, enum) in enumerate(PARAMS):
    px, py = 40 + (i % 12) * 80, 800 + (i // 12) * 110
    d = box("live.dial", (px, py, 44, 48), ins=1, outs=2, outtypes=["", "float"], varname=VARNAME[name], parameter_enable=1,
            saved_attribute_attributes=valueof(longn, short, ptype, lo, hi, init, ustyle, exponent=expo, enum=enum),
            **KNOBS.get(name, {}))
    wire(proute, i, d, 0)
    pre = obj(f"prepend {name}", (px, py + 55, 80, 22))
    wire(d, 0, pre, 0)
    for t in TARGETS[name]:
        wire(pre, 0, t, 0)
    dials[name] = d
for d in dials.values():
    wire(tinit, 1, d, 0)   # at load: every parameter's value to the engine, the displays and the views

# the page: show one page's boxes, hide the other's ([thispatcher] scripting by varname)
psel = obj("sel 0 1", (1050, 800, 60, 22), ins=2, outs=3)
wire(dials["page"], 0, psel, 0)
def script(show, hide):
    return ", ".join([f"script show {v}" for v in show] + [f"script hide {v}" for v in hide])
pg0 = msg(script(LINE_PAGE, EQ_PAGE), (1050, 830, 300, 22))
pg1 = msg(script(EQ_PAGE, LINE_PAGE), (1050, 860, 300, 22))
tpat = obj("thispatcher", (1050, 890, 80, 22), ins=1, outs=2)
wire(psel, 0, pg0, 0); wire(psel, 1, pg1, 0); wire(pg0, 0, tpat, 0); wire(pg1, 0, tpat, 0)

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
                             for j in ("header", "tone", "follow")] +
                            [{"name": f"{x}.mxo", "type": "iLaX"} for x in ("sshaper~", "sshaper.circle", "sshaper.line", "sshaper.eq")],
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
    # each page: its boxes never overlap, and with the circles and the header they cover the whole device
    by_var = {b["box"].get("varname"): b["box"] for b in boxes if b["box"].get("varname")}
    for page, other in ((LINE_PAGE, EQ_PAGE), (EQ_PAGE, LINE_PAGE)):
        for v in page + other:
            assert v in by_var, f"no box named {v}"
        shown = [by_var[v] for v in page if by_var[v]["maxclass"] != "live.dial"]
        regions = [byid[x]["presentation_rect"] for x in (snd, hdr, mov)] + [b["presentation_rect"] for b in shown]
        for i in range(len(regions)):
            for j in range(i + 1, len(regions)):
                assert not overlap(regions[i], regions[j]), ("boxes overlap", regions[i], regions[j])
        assert sum(r[2] * r[3] for r in regions) == DEVICE_W * DEV_H, f"a page's boxes do not cover the device ({page})"
    for v in EQ_PAGE:
        assert by_var[v].get("hidden") == 1, f"{v} (EQ page) must start hidden"
    for v in LINE_PAGE:
        assert not by_var[v].get("hidden"), f"{v} (LINES page) must start shown"
    for b in boxes:   # every visible dial sits on a page and inside its view
        bb = b["box"]
        if bb["maxclass"] == "live.dial" and bb.get("presentation_rect"):
            assert bb["varname"] in LINE_PAGE + EQ_PAGE, bb["varname"]
            host = TONE_R if bb["varname"] in LINE_PAGE else FOLLOW_R
            r = bb["presentation_rect"]
            assert host[0] <= r[0] and r[0] + r[2] <= host[0] + host[2] and host[1] <= r[1] and r[1] + r[3] <= host[1] + host[3], bb["varname"]
    # the code agrees with the layout
    def jsnum(src, k):
        m = re.search(rf"\b{k} = ([\d.]+)", src)
        assert m, k
        return float(m.group(1))
    for f, rr in (("header", HEADER_R), ("tone", TONE_R), ("follow", FOLLOW_R)):
        js = (OUT / f"sshaper.{f}.js").read_text()
        assert (jsnum(js, "W"), jsnum(js, "H")) == (rr[2], rr[3]), f"sshaper.{f}.js's W, H differ"
    tj, fj = (OUT / "sshaper.tone.js").read_text(), (OUT / "sshaper.follow.js").read_text()
    for src, vals, f in ((tj, (TONE_X, TONE_Y0, TONE_DY), "tone"), (fj, (FOLLOW_X, FOLLOW_Y0, FOLLOW_DY), "follow")):
        for k, v in zip(("DIAL_X", "DIAL_Y0", "DIAL_DY"), vals):
            assert abs(jsnum(src, k) - v) < 1e-9, f"sshaper.{f}.js's {k} differs from the generator's ({v})"
    for k, v in zip(("FOL_X", "FOL_Y0", "FOL_DY"), (FOL_X, FOL_Y0, FOL_DY)):
        assert abs(jsnum(tj, k) - v) < 1e-9, f"sshaper.tone.js's {k} differs from the generator's ({v})"
    assert re.search(r"W = 400, H = 142", (ROOT / "source/display/line.h").read_text()), "line.h's box differs from LINE_R"
    assert re.search(r"W = 422, H = 142", (ROOT / "source/display/eq.h").read_text()), "eq.h's box differs from EQ_R"
    assert re.search(r"W = 155, H = 169", (ROOT / "source/display/circle.h").read_text()), "circle.h's box differs"
    # RULEBOOK (06b): no Live control's rectangle touches a C++ display's (Live draws the display over it)
    for b in boxes:   # (on the same page: the line display on LINES, the EQ display on SHAPE; the circles on both)
        bb = b["box"]
        if bb["maxclass"].startswith("live.") and bb.get("presentation_rect"):
            v = bb.get("varname")
            cpp = [byid[x]["presentation_rect"] for x in (snd, mov) + ((lin,) if v not in EQ_PAGE else ()) + ((eqv,) if v not in LINE_PAGE else ())]
            for r in cpp:
                assert not overlap(bb["presentation_rect"], r), ("a Live control over a C++ display", bb.get("varname"), r)
    eh = (ROOT / "source/display/eq.h").read_text()
    for n in EQ_NAMES:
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
