#!/usr/bin/env python3
"""Generate the Sshaper Max for Live device (never hand-edit the outputs).

Writes devices/sshaper/Sshaper/Sshaper.maxpat (plain patcher) and Sshaper.amxd (the same, as a Live instrument).
Same generator design as Tshaper's and Fshaper's tools/build_device.py (proven in Live 11).

Notes:    midiin -> midiparse -> [prepend note] -> sshaper~ (velocity 0 = off). Chords: 8 voices.
Tempo:    live.path live_set -> live.observer tempo -> [prepend tempo] -> sshaper~ (roads are tempo-synced).
Signal:   sshaper~ (outlets 0, 1) -> plugout~
Displays: sshaper.circle kind 0 (SOUND, left), sshaper.line (MEMORY's upper part), sshaper.circle kind 1 (MOVEMENT,
          right): C++ UI objects (source/display/); their messages go to sshaper~ and sshaper~ answers them
          (outlets 2, 3, 4). The line's tabs send "p mode <m>" to the hidden Mode parameter.
View:     a jsui in the background layer (Sshaper/sshaper.view.js): MEMORY's lower part (the fade cell's labels, the
          Order tabs and Undo, drawn; "p order <i>" to the hidden Order parameter, "undo" to sshaper~). No box overlaps
          another (checked below). A second jsui (Sshaper/sshaper.tone.js) draws the TONE panel on the right.
          Together they draw design/mockup_v05 (758 x 169).
Knobs:    Live's own dials (visible, 24 x 24, Carbon) for Inharmonic fade and the TONE dials Harmonics, Noise and Tilt.
          Mode and Order are hidden Live parameters. Reroll and Undo are drawn buttons in the view (to sshaper~).
Load:     live.thisdevice -> the parameters re-output, "hello" to sshaper~ (the displays get the line and the
          counts), the version printed, the tempo followed.
Saving:   the Live parameters only (2026-12-03a: the memory line is not saved in the set yet).
"""
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "Sshaper"
VERSION = re.search(r'VERSION = "([^"]+)"', (ROOT / "source/engine/version.h").read_text()).group(1)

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


def valueof(longname, short, ptype, lo, hi, init, unitstyle=1, exponent=1.0, enum=None, invisible=0):
    v = {"parameter_longname": longname, "parameter_shortname": short, "parameter_type": ptype,
         "parameter_mmin": lo, "parameter_mmax": hi, "parameter_initial_enable": 1, "parameter_initial": [init],
         "parameter_unitstyle": unitstyle}
    if exponent != 1.0:
        v["parameter_exponent"] = exponent
    if enum:
        v["parameter_enum"] = enum
    if invisible:
        v["parameter_invisible"] = invisible
    return {"valueof": v}


def c255(r, g, b, a=1.0):
    return [r / 255, g / 255, b / 255, a]


# --------------------------------------------------------------------------------------------- the layout (mockup v05)
DEVICE_W, DEV_H = 758, 169
SOUND_R = (0, 0, 155, 169)          # sshaper.circle kind 0 (its panel at 4, 4, 147 x 161)
LINE_R = (155, 0, 352, 114)         # sshaper.line (MEMORY's upper part)
VIEW_R = (155, 114, 352, 55)        # the jsui (MEMORY's lower part)
MOVE_R = (507, 0, 155, 169)         # sshaper.circle kind 1
TONE_R = (662, 0, 96, 169)          # the TONE jsui (its panel at 662, 4, 92 x 161)
FADE_C = (155 + 30, 114 + 27)       # the fade dial's centre (sshaper.view.js FADE_X, FADE_Y)
TONE_X, TONE_Y0, TONE_DY = 20, 50, 42   # the TONE dials' centres in the TONE box (sshaper.tone.js DIAL_X, DIAL_Y0, DIAL_DY)
DIAL = 24

# --------------------------------------------------------------------------------------------- core
eng = obj("sshaper~ ---shp", (40, 400, 160, 22), ins=1, outs=6, outtypes=["signal", "signal", "", "", "", ""])
plug_out = obj("plugout~", (40, 460, 60, 22), ins=2, outs=0)
wire(eng, 0, plug_out, 0); wire(eng, 1, plug_out, 1)

midi = obj("midiin", (40, 200, 50, 22), ins=1, outs=1, outtypes=["int"])
parse = obj("midiparse", (40, 230, 100, 22), ins=1, outs=8, outtypes=[""] * 7 + ["int"])
pnote = obj("prepend note", (40, 260, 80, 22))
wire(midi, 0, parse, 0); wire(parse, 0, pnote, 0); wire(pnote, 0, eng, 0)

thisdev = obj("live.thisdevice", (40, 20, 90, 22), ins=1, outs=3, outtypes=["bang", "int", "int"])
tinit = obj("t b b b b", (40, 50, 80, 22), ins=1, outs=4, outtypes=["bang"] * 4)
wire(thisdev, 0, tinit, 0)
vmsg = msg(f"patch {VERSION}", (240, 80, 120, 22))
vprint = obj("print sshaper", (240, 110, 90, 22), ins=1, outs=0)
wire(tinit, 0, vmsg, 0); wire(vmsg, 0, vprint, 0)
hello = msg("hello", (160, 80, 50, 22))
wire(tinit, 2, hello, 0); wire(hello, 0, eng, 0)
# tempo: Live's own, followed (Rshaper's live.path -> live.observer pattern, proven in Live)
tpath = msg("path live_set", (380, 80, 100, 22))
lpath = obj("live.path", (380, 110, 70, 22), ins=1, outs=3)
tprop = msg("property tempo", (500, 110, 100, 22))
lobs = obj("live.observer", (380, 140, 90, 22), ins=2, outs=2)
ptempo = obj("prepend tempo", (380, 170, 90, 22))
wire(tinit, 3, tpath, 0); wire(tpath, 0, lpath, 0); wire(lpath, 0, lobs, 1)
wire(tinit, 2, tprop, 0); wire(tprop, 0, lobs, 0); wire(lobs, 0, ptempo, 0); wire(ptempo, 0, eng, 0)

# --------------------------------------------------------------------------------------------- the displays and the view
INFO = ("Sshaper: a sound built sine by sine. Hold a note or a chord. SOUND circle (left): drag from the centre into "
        "+ (add), the rings (blend into a newly rolled sound) or - (prune); along an arc, left to right, a few .. a "
        "lot of elements; the distance from the centre is the strength. Let go to keep it: a new point on the memory "
        "line. MOVEMENT circle (right): + (blocks join movement groups), the wave (groups get a new range and speed), "
        "- (blocks leave groups). MEMORY: Drag: drag along the line; Road: click commits to make a road, click a tag "
        "for its time; Seq: click a commit for a step, drag between two for a short road; each new note plays the next "
        "step (Order). Undo removes the last point.")
snd = box("sshaper.circle", (500, 300, 155, 169), ins=1, outs=1, pres=SOUND_R, kind=0, annotation=INFO, annotation_name="Sshaper")
mov = box("sshaper.circle", (900, 300, 155, 169), ins=1, outs=1, pres=MOVE_R, kind=1, annotation=INFO, annotation_name="Sshaper")
lin = box("sshaper.line", (500, 520, 352, 114), ins=1, outs=1, pres=LINE_R, annotation=INFO, annotation_name="Sshaper")
view = box("jsui", (500, 660, 352, 55), ins=1, outs=1, pres=VIEW_R, filename="sshaper.view.js", parameter_enable=0,
           border=0, annotation=INFO, annotation_name="Sshaper", background=1)
tone = box("jsui", (900, 660, 96, 169), ins=1, outs=0, pres=TONE_R, filename="sshaper.tone.js", parameter_enable=0,
           border=0, annotation=INFO, annotation_name="Sshaper", background=1)
wire(eng, 2, snd, 0); wire(eng, 3, mov, 0); wire(eng, 4, lin, 0); wire(eng, 5, view, 0)
wire(snd, 0, eng, 0); wire(mov, 0, eng, 0)

# the line: p mode <m> -> the Mode parameter; the rest -> sshaper~. The view: p order <i> -> Order; undo -> sshaper~
lroute = obj("route p", (500, 650, 60, 22), ins=2, outs=2)
wire(lin, 0, lroute, 0); wire(lroute, 1, eng, 0)
vroute = obj("route p", (700, 740, 60, 22), ins=2, outs=2)
wire(view, 0, vroute, 0); wire(vroute, 1, eng, 0)

# --------------------------------------------------------------------------------------------- the Live parameters
# New parameters go at the END of this list (old sets keep opening).
# (message name, long name, short name, type 0 float / 2 enum, min, max, initial, unit style, exponent, enum)
PARAMS = [
    ("mode", "Mode", "Mode", 2, 0, 2, 0, 0, 1.0, ["Drag", "Road", "Seq"]),
    ("order", "Order", "Order", 2, 0, 2, 0, 0, 1.0, ["Up", "Down", "Random"]),
    # agreed (12-03): "Inharmonic fade length", 0-100 %, default 40 %, 0 % allowed on purpose
    ("fade", "Inharm Fade", "Inh Fade", 0, 0, 100, 40, 5, 1.0, None),
    # TONE (user, 12-03, mockup v05; ranges HAND-PICKED, shown on the mockup): the inharmonic layer's (round 3: not
    # the harmonics') and the noise layer's level, and a tilt across the harmonics; the fundamental is never moved
    ("inh", "Inharmonic", "Inharmonic", 0, -24, 12, 0, 4, 1.0, None),
    ("noise", "Noise", "Noise", 0, -24, 12, 0, 4, 1.0, None),
    ("tilt", "Tilt", "Tilt", 0, -6, 6, 0, 1, 1.0, None),
]
NAMES = [p[0] for p in PARAMS]
proute_l = obj("route " + " ".join(NAMES), (500, 690, 200, 22), ins=2, outs=len(NAMES) + 1)
proute_v = obj("route " + " ".join(NAMES), (700, 770, 200, 22), ins=2, outs=len(NAMES) + 1)
wire(lroute, 0, proute_l, 0); wire(vroute, 0, proute_v, 0)

PANEL, TRACK, NEEDLE = c255(0x1f, 0x1f, 0x20), c255(0x4b, 0x4c, 0x4e), c255(0xef, 0xee, 0xef)
ACCENT = (0x46, 0x9b, 0xc5)   # sky blue (the user, 2026-12-03; RULEBOOK "Look")
LOOK = dict(showname=0, shownumber=0, panelcolor=PANEL, dialcolor=TRACK, activefgdialcolor=TRACK,
            activedialcolor=c255(*ACCENT), needlecolor=NEEDLE, activeneedlecolor=NEEDLE, focusbordercolor=c255(0, 0, 0, 0))
def at(cx, cy):
    return (cx - DIAL / 2, cy - DIAL / 2, DIAL, DIAL)
KNOBS = {"fade": dict(pres=at(*FADE_C), **LOOK)}
for k, name in enumerate(("inh", "noise", "tilt")):
    KNOBS[name] = dict(pres=at(TONE_R[0] + TONE_X, TONE_R[1] + TONE_Y0 + k * TONE_DY), **LOOK)
TARGETS = {"mode": [eng, lin, view], "order": [eng, view], "fade": [eng, view], "inh": [eng, tone], "noise": [eng, tone],
           "tilt": [eng, tone]}
dials = []
for i, (name, longn, short, ptype, lo, hi, init, ustyle, expo, enum) in enumerate(PARAMS):
    px, py = 40 + i * 100, 800
    d = box("live.dial", (px, py, 44, 48), ins=1, outs=2, outtypes=["", "float"], varname=longn, parameter_enable=1,
            saved_attribute_attributes=valueof(longn, short, ptype, lo, hi, init, ustyle, exponent=expo, enum=enum),
            **KNOBS.get(name, {}))
    wire(proute_l, i, d, 0); wire(proute_v, i, d, 0)
    pre = obj(f"prepend {name}", (px, py + 55, 80, 22))
    wire(d, 0, pre, 0)
    for t in TARGETS[name]:
        wire(pre, 0, t, 0)
    dials.append(d)
for d in dials:
    wire(tinit, 1, d, 0)   # at load: every parameter's value to the engine, the line and the view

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
        "dependency_cache": [{"name": "sshaper.view.js", "bootpath": ".", "patcherrelativepath": ".", "type": "TEXT", "implicit": 1},
                             {"name": "sshaper.tone.js", "bootpath": ".", "patcherrelativepath": ".", "type": "TEXT", "implicit": 1},
                             {"name": "sshaper~.mxo", "type": "iLaX"}, {"name": "sshaper.circle.mxo", "type": "iLaX"},
                             {"name": "sshaper.line.mxo", "type": "iLaX"}],
        "latency": 0, "is_mpe": 0, "minimum_live_version": "", "minimum_max_version": "",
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
    assert len(longnames) == len(set(longnames)) == len(PARAMS), f"Live parameter names: {longnames}"
    assert patcher["patcher"]["project"]["amxdtype"] == int.from_bytes(b"iiii", "big")
    # the displays and the view: never overlapping, together the whole device
    regions = [byid[x]["presentation_rect"] for x in (snd, lin, view, mov, tone)]
    for i in range(len(regions)):
        for j in range(i + 1, len(regions)):
            assert not overlap(regions[i], regions[j]), ("boxes overlap", regions[i], regions[j])
    assert sum(r[2] * r[3] for r in regions) == DEVICE_W * DEV_H, "the five boxes do not cover the device"
    # the code agrees with the layout
    js = (OUT / "sshaper.view.js").read_text()
    for k, v in (("FADE_X", FADE_C[0] - VIEW_R[0]), ("FADE_Y", FADE_C[1] - VIEW_R[1])):
        m = re.search(rf"\b{k} = ([\d.]+)", js)
        assert m and abs(float(m.group(1)) - v) < 1e-9, f"the view's {k} differs from the generator's ({v})"
    wh = re.search(r"var W = (\d+), H = (\d+);", js)
    assert (int(wh.group(1)), int(wh.group(2))) == (VIEW_R[2], VIEW_R[3]), "the view's W, H differ"
    tj = (OUT / "sshaper.tone.js").read_text()
    wh = re.search(r"var W = (\d+), H = (\d+);", tj)
    assert (int(wh.group(1)), int(wh.group(2))) == (TONE_R[2], TONE_R[3]), "the TONE view's W, H differ"
    for k, v in (("DIAL_X", TONE_X), ("DIAL_Y0", TONE_Y0), ("DIAL_DY", TONE_DY)):
        m = re.search(rf"\b{k} = ([\d.]+)", tj)
        assert m and abs(float(m.group(1)) - v) < 1e-9, f"the TONE view's {k} differs from the generator's ({v})"
    ln = (ROOT / "source/display/line.h").read_text()
    assert re.search(r"W = 352, H = 114", ln), "line.h's box differs from LINE_R"
    ci = (ROOT / "source/display/circle.h").read_text()
    assert re.search(r"W = 155, H = 169", ci), "circle.h's box differs from SOUND_R / MOVE_R"


def main():
    OUT.mkdir(exist_ok=True)
    boxes.sort(key=lambda b: 0 if b["box"].get("background") == 1 else 1)   # the background view drawn first
    check()
    text = json.dumps(patcher, indent="\t").encode("utf-8")
    (OUT / "Sshaper.maxpat").write_bytes(text)
    (OUT / "Sshaper.amxd").write_bytes(amxd(text))
    nparams = sum(1 for b in boxes if b["box"].get("parameter_enable") == 1)
    print(f"sshaper patch {VERSION}: {len(boxes)} boxes, {len(lines)} connections, {nparams} Live parameters, "
          f"device {DEVICE_W}x{DEV_H}")


if __name__ == "__main__":
    main()
