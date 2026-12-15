"""Slider probe (13d, user 12-14 09:31): GAIN / PITCH in Sshaper's TONE column "fight" a drag to the right, and no TONE
slider takes a typed number + Enter. Nine copies of GAIN's slider (its parameter: -70 .. 18 dB, exponent 0.5656, a
horizontal see-through live.slider 64.5 x 14 at the device's y 146), each with one thing changed, so a test in Live
shows which part causes it. A grey panel marks each slider; the number above shows its value.
  python3 slider_probe.py <out.amxd>   (an audio effect: put it on any track; needs Sshaper's folder in the Max Library
  for sshaper.adsr.js, the hidden view under 1 and 2)
"""
import json
import struct
import sys

boxes, lines = [], []
n = [0]
CLEAR = [0.0, 0.0, 0.0, 0.0]


def box(cls, rect, pres=None, text=None, ins=1, outs=1, **kw):
    n[0] += 1
    b = {"id": f"obj-{n[0]}", "maxclass": cls, "numinlets": ins, "numoutlets": outs, "patching_rect": [float(v) for v in rect]}
    if outs:
        b["outlettype"] = [""] * outs
    if text is not None:
        b["text"] = text
    if pres:
        b["presentation"] = 1
        b["presentation_rect"] = [float(v) for v in pres]
    b.update(kw)
    boxes.append({"box": b})
    return b["id"]


def wire(a, o, b, i):
    lines.append({"patchline": {"source": [a, o], "destination": [b, i]}})


def valueof(longname, lo, hi, init, unit, expo=1.0):
    v = {"parameter_longname": longname, "parameter_shortname": longname[-8:], "parameter_type": 0, "parameter_mmin": lo,
         "parameter_mmax": hi, "parameter_initial_enable": 1, "parameter_initial": [init], "parameter_unitstyle": unit}
    if expo != 1.0:
        v["parameter_exponent"] = expo
    return {"valueof": v}


SEE = dict(slidercolor=CLEAR, textcolor=CLEAR, tricolor=CLEAR, trioncolor=CLEAR, tribordercolor=CLEAR,
           focusbordercolor=CLEAR, modulationcolor=CLEAR)
NUMBOX = dict(appearance=0, activebgcolor=CLEAR, activeslidercolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR,
              textcolor=[0.94, 0.93, 0.94, 1.0], tricolor=CLEAR, tricolor2=CLEAR, activetricolor=CLEAR, activetricolor2=CLEAR,
              lcdcolor=CLEAR, lcdbgcolor=CLEAR, inactivelcdcolor=CLEAR, fontname="Menlo", fontsize=6.0)
# (label, slider y, see-through, showname/number, relative, hidden box under, hidden view under, box out of layout)
import os
if os.environ.get("ROUND") == "7":   # round 7 (user 12-14 15:36: no control offers Show Automation): one plain
    # slider; PARAMS=1 adds the patcher's "parameters" block (Max writes it on save; the generator never did)
    V = [("1 slider", 80, 0, 1, 0, 0, 0, 0, "h")]
elif os.environ.get("ROUND") == "6":   # round 6 (user 12-14 13:18: home-made doesn't fight; no typing, no double-click):
    # the home-made slider with a double-click default and a click that opens a number field
    V = [("1 slider (control)", 146, 1, 1, 0, 0, 0, 0, "h"),
         ("2 home-made + typing", 146, 1, 1, 0, 0, 0, 0, "jsui2")]
elif os.environ.get("ROUND") == "5":   # round 5 (user 12-14 13:13): a home-made slider (sshaper.probeslider.js) drives
    # a hidden live.slider; 2 moves only sideways, 3 sideways and up / down
    V = [("1 slider (control)", 146, 1, 1, 0, 0, 0, 0, "h"),
         ("2 home-made, sideways", 146, 1, 1, 0, 0, 0, 0, "jsui0"),
         ("3 home-made, both ways", 146, 1, 1, 0, 0, 0, 0, "jsui1")]
elif os.environ.get("ROUND") == "4":   # round 4 (user 12-14 12:53: keep the layout, find a workaround): at GAIN's
    # place, Max's own controls (not Live's) set a hidden live.slider that holds the parameter, and a live.slider in a bpatcher
    V = [("1 slider (control)", 146, 1, 1, 0, 0, 0, 0, "h"),
         ("2 Max slider", 146, 1, 1, 0, 0, 0, 0, "maxslider"),
         ("3 Max number", 146, 1, 1, 0, 0, 0, 0, "maxnum"),
         ("4 slider in bpatcher", 146, 1, 1, 0, 0, 0, 0, "bpatcher")]
elif os.environ.get("ROUND") == "3":   # round 3 (user 12-14 11:44: shorter rows leave dead space): at GAIN's place (y 146),
    # controls that drag up / down instead of sideways; the class goes in the 9th field
    V = [("1 slider (control)", 146, 1, 1, 0, 0, 0, 0, "h"),
         ("2 slider, drag up/down", 146, 1, 1, 0, 0, 0, 0, "v"),
         ("3 number box", 146, 1, 1, 0, 0, 0, 0, "numbox"),
         ("4 number box, visible", 146, 0, 1, 0, 0, 0, 0, "numbox"),
         ("5 knob (dial)", 133, 1, 1, 0, 0, 0, 0, "dial")]
elif os.environ.get("ROUND") == "2":   # round 2 (user 12-14 10:41: only 5, higher up, did not fight; 7 and 8 took typing):
    # how high must a slider sit? the same slider (nothing under, Live's number on and see-through) at nine heights
    V = [(f"{k + 1} at y {y}", y, 1, 1, 0, 0, 0, 0) for k, y in enumerate((100, 110, 118, 124, 128, 132, 136, 140, 146))]
else:
    V = [("1 like GAIN now", 146, 1, 0, 0, 1, 1, 0),
         ("2 hidden view under", 146, 1, 0, 0, 0, 1, 0),
         ("3 hidden box under", 146, 1, 0, 0, 1, 0, 0),
         ("4 nothing under", 146, 1, 0, 0, 0, 0, 0),
         ("5 nothing, higher up", 80, 1, 0, 0, 0, 0, 0),
         ("6 box out of layout", 146, 1, 0, 0, 1, 1, 1),
         ("7 number on, clear", 146, 1, 1, 0, 0, 0, 0),
         ("8 number on, visible", 146, 0, 1, 0, 0, 0, 0),
         ("9 relative drag", 146, 1, 0, 1, 0, 0, 0)]
COL = 76
W, H = 8 + COL * len(V), 169

thisdev = box("live.thisdevice", (20, 20, 90, 22), outs=3)
tpat = box("newobj", (20, 400, 80, 22), text="thispatcher", outs=2)
pin = box("newobj", (20, 60, 60, 22), text="plugin~", ins=2, outs=2)
pout = box("newobj", (20, 100, 60, 22), text="plugout~", ins=2, outs=0)
wire(pin, 0, pout, 0); wire(pin, 1, pout, 1)
for i, v in enumerate(V):
    label, sy, see, num, rel, hbox, hview, out = v[:8]
    kind = v[8] if len(v) > 8 else "h"
    x = 6 + i * COL
    px = 150 + i * 120
    box("comment", (px, 150, 110, 30), pres=(x, 4, 70, 30), text=label, fontsize=9.0, textcolor=[0.9, 0.9, 0.9, 1.0], ins=1, outs=0)
    fl = box("flonum", (px, 190, 60, 22), pres=(x, 36, 60, 18), ins=1, outs=2, parameter_enable=0)
    box("panel", (px, 220, 60, 20), pres=(x - 2, sy - 2, 68.5, 18), bgcolor=[0.29, 0.30, 0.31, 1.0], background=1, ins=1, outs=0)
    if hview:   # the FILTER strip view Sshaper hides under GAIN (sshaper.adsr.js, background, hidden)
        box("jsui", (px, 250, 60, 34), pres=(x - 4, 135, 74, 34), filename="sshaper.adsr.js", parameter_enable=0,
            background=1, hidden=1, border=0, ins=1, outs=1)
    if hbox:    # an A / D / S / R number box Sshaper hides under GAIN (another page's Live control)
        nb = box("live.numbox", (px, 290, 50, 15), pres=(x + 2, 148, 58.5, 9.5), varname=f"probebox{i}", parameter_enable=1,
                 hidden=1, ins=1, outs=2, saved_attribute_attributes=valueof(f"Probe Box {i + 1}", 0, 10000, 80, 2), **NUMBOX)
        if out:
            m = box("message", (px, 320, 110, 22), text=f"script sendbox probebox{i} presentation 0", ins=2, outs=1)
            wire(thisdev, 0, m, 0); wire(m, 0, tpat, 0)
    look = dict(SEE) if see else {}
    va = valueof(f"Probe Slider {i + 1}", -70, 18, 0, 4, 0.5656)
    if kind.startswith("jsui"):
        s = box("live.slider", (px, 350, 44, 48), pres=(x, 60, 64.5, 14), varname=f"probeslider{i}", parameter_enable=1,
                hidden=1, orientation=1, showname=0, shownumber=1, ins=1, outs=2, saved_attribute_attributes=va, **look)
        md = int(kind[4])
        args = [md, f"te{i}"] if md == 2 else [md]
        c = box("jsui", (px, 420, 64.5, 14), pres=(x, sy, 64.5, 14), filename="sshaper.probeslider.js",
                jsarguments=args, parameter_enable=0, border=0, ins=2 if md == 2 else 1, outs=3 if md == 2 else 1)
        wire(c, 0, s, 0); wire(s, 0, c, 0)
        if md == 2:   # the number field, hidden until a click opens it (in front of the slider)
            te = box("textedit", (px, 470, 64.5, 14), pres=(x, sy, 64.5, 14), varname=f"te{i}", hidden=1, keymode=1, lines=1,
                     tabmode=0, wordwrap=0, parameter_enable=0, fontsize=9.0, bgcolor=[0.1, 0.1, 0.11, 1.0],
                     textcolor=[0.94, 0.93, 0.94, 1.0], bordercolor=[0.27, 0.61, 0.77, 1.0], border=1.0, ins=1, outs=4)
            wire(c, 1, tpat, 0); wire(c, 2, te, 0); wire(te, 0, c, 1)
    elif kind in ("maxslider", "maxnum"):   # the parameter sits hidden, higher up; Max's control drives it and follows it
        s = box("live.slider", (px, 350, 44, 48), pres=(x, 60, 64.5, 14), varname=f"probeslider{i}", parameter_enable=1,
                hidden=1, orientation=1, showname=0, shownumber=1, ins=1, outs=2, saved_attribute_attributes=va, **look)
        if kind == "maxslider":
            c = box("slider", (px, 420, 64, 14), pres=(x, sy, 64.5, 14), orientation=1, floatoutput=1, min=-70.0, size=88.0,
                    parameter_enable=0, bgcolor=[0.2, 0.2, 0.2, 1.0], knobcolor=[0.6, 0.6, 0.6, 1.0], ins=1, outs=1)
        else:
            c = box("flonum", (px, 420, 64, 14), pres=(x, sy, 64.5, 14), minimum=-70.0, maximum=18.0, format=6,
                    parameter_enable=0, ins=1, outs=2)
        st = box("message", (px, 450, 50, 22), text="set $1", ins=2, outs=1)
        wire(c, 0, s, 0); wire(s, 0, st, 0); wire(st, 0, c, 0)
    elif kind == "bpatcher":   # the same live.slider, inside an embedded patcher
        inner = {"boxes": [{"box": {"id": "obj-1", "maxclass": "live.slider", "numinlets": 1, "numoutlets": 2,
                                    "outlettype": ["", "float"], "patching_rect": [0.0, 0.0, 64.5, 14.0], "varname": f"probeslider{i}",
                                    "parameter_enable": 1, "orientation": 1, "showname": 0, "shownumber": 1,
                                    "saved_attribute_attributes": va, **look}},
                           {"box": {"id": "obj-2", "maxclass": "outlet", "numinlets": 1, "numoutlets": 0,
                                    "patching_rect": [0.0, 60.0, 30.0, 30.0]}}],
                 "lines": [{"patchline": {"source": ["obj-1", 0], "destination": ["obj-2", 0]}}]}
        sub = {"fileversion": 1, "appversion": {"major": 8, "minor": 6, "revision": 4, "architecture": "x64", "modernui": 1},
               "classnamespace": "box", "rect": [0.0, 0.0, 200.0, 120.0], "bglocked": 0, "openinpresentation": 0,
               "default_fontsize": 10.0, "default_fontface": 0, "default_fontname": "Arial Bold", **inner}
        s = box("bpatcher", (px, 350, 64.5, 14), pres=(x, sy, 64.5, 14), embed=1, patcher=sub, ins=0, outs=1,
                offset=[0.0, 0.0], bgmode=0, border=0, clickthrough=0, enablehscroll=0, enablevscroll=0, lockeddragscroll=0,
                viewvisibility=1)
    elif kind == "numbox":
        nlook = dict(NUMBOX, textcolor=CLEAR) if see else {}
        s = box("live.numbox", (px, 350, 44, 15), pres=(x, sy, 64.5, 14), varname=f"probeslider{i}", parameter_enable=1,
                ins=1, outs=2, saved_attribute_attributes=va, **nlook)
    elif kind == "dial":
        dlook = dict(activedialcolor=CLEAR, dialcolor=CLEAR, activefgdialcolor=CLEAR, fgdialcolor=CLEAR, activeneedlecolor=CLEAR,
                     needlecolor=CLEAR, textcolor=CLEAR, bordercolor=CLEAR, focusbordercolor=CLEAR, panelcolor=CLEAR,
                     tricolor=CLEAR, color=CLEAR) if see else {}
        s = box("live.dial", (px, 350, 30, 36), pres=(x + 17, sy, 30, 36), varname=f"probeslider{i}", parameter_enable=1,
                appearance=0, triangle=0, showname=0, shownumber=1, ins=1, outs=2, saved_attribute_attributes=va, **dlook)
    else:
        s = box("live.slider", (px, 350, 44, 48), pres=(x, sy, 64.5, 14), varname=f"probeslider{i}", parameter_enable=1,
                orientation=1 if kind == "h" else 0, showname=0, shownumber=num, relative=rel, ins=1, outs=2,
                saved_attribute_attributes=va, **look)
    wire(s, 0, fl, 0)

patcher = {"patcher": {
    "fileversion": 1, "appversion": {"major": 8, "minor": 6, "revision": 4, "architecture": "x64", "modernui": 1},
    "classnamespace": "box", "rect": [60.0, 60.0, 1300.0, 600.0], "openrect": [0.0, 0.0, float(W), float(H)],
    "bglocked": 0, "openinpresentation": 1, "default_fontsize": 10.0, "default_fontface": 0, "default_fontname": "Arial Bold",
    "gridonopen": 1, "gridsize": [8.0, 8.0], "gridsnaponopen": 1, "objectsnaponopen": 1, "statusbarvisible": 2,
    "toolbarvisible": 1, "boxanimatetime": 200, "enablehscroll": 1, "enablevscroll": 1, "devicewidth": float(W),
    "description": "Sshaper slider probe", "digest": "", "tags": "", "style": "", "subpatcher_template": "",
    "boxes": sorted(boxes, key=lambda b: 0 if b["box"].get("background") == 1 else 1), "lines": lines,
    "dependency_cache": [{"name": "sshaper.probeslider.js", "bootpath": ".", "patcherrelativepath": ".", "type": "TEXT", "implicit": 1}, {"name": "sshaper.adsr.js", "bootpath": ".", "patcherrelativepath": ".", "type": "TEXT", "implicit": 1}],
    "latency": 0, "is_mpe": 0, "minimum_live_version": "", "minimum_max_version": "", "platform_compatibility": 0,
    "project": {"version": 1, "creationdate": 3590052493, "modificationdate": 3590052493, "viewrect": [0.0, 0.0, 300.0, 500.0],
                "autoorganize": 1, "hideprojectwindow": 1, "showdependencies": 1, "autolocalize": 0, "contents": {"patchers": {}},
                "layout": {}, "searchpath": {}, "detailsvisible": 0, "amxdtype": int.from_bytes(b"aaaa", "big"), "readonly": 0,
                "devpathtype": 0, "devpath": ".", "sortmode": 0, "viewmode": 0, "includepackages": 0},
    "autosave": 0}}
if os.environ.get("PARAMS") == "1":
    prm = {}
    for b in boxes:
        bb = b["box"]
        if bb.get("parameter_enable") and "saved_attribute_attributes" in bb:
            v = bb["saved_attribute_attributes"]["valueof"]
            prm[bb["id"]] = [v["parameter_longname"], v["parameter_shortname"], 0]
    prm["inherited_shortname"] = 1
    patcher["patcher"]["parameters"] = prm
body = json.dumps(patcher, indent="\t").encode() + b"\x00"
data = b"ampf" + struct.pack("<I", 4) + b"aaaa" + b"meta" + struct.pack("<I", 4) + struct.pack("<I", 0) + b"ptch" + struct.pack("<I", len(body)) + body
open(sys.argv[1], "wb").write(data)
print(f"slider probe: {len(V)} sliders, device {W}x{H} -> {sys.argv[1]}")
