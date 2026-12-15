"""Cut probe (13d, user 12-14 16:36: no Sshaper control offers Show Automation; a plain slider, on the same kind of
track, does): copies of the built Sshaper.amxd with one part taken out each, to find the part that takes the menu away.
  python3 cut_probe.py <Sshaper.amxd> <out dir>
"""
import json, struct, sys, os

src, out = sys.argv[1], sys.argv[2]
d = open(src, "rb").read()
i = d.index(b"ptch") + 8
n = struct.unpack("<I", d[i - 4:i])[0]
head, body = d[:i - 8], d[i:i + n]
pat = json.loads(body.rstrip(b"\x00"))


def cls(b):
    return b["maxclass"] if b["maxclass"] != "newobj" else b.get("text", "").split(" ")[0]


VARIANTS = {
    "A as is": lambda b: False,
    "B no engine": lambda b: cls(b) == "sshaper~",
    "C no js views": lambda b: b["maxclass"] == "jsui",
    "D no drawn displays": lambda b: cls(b) in ("sshaper.circle", "sshaper.eq", "sshaper.line", "sshaper.show"),
    "E no page scripts": lambda b: cls(b) in ("live.thisdevice", "thispatcher"),
}
for name, cut in list(VARIANTS.items()) + [("F as audio effect", None)]:
    p = json.loads(json.dumps(pat))
    P = p["patcher"]
    if cut:
        gone = {b["box"]["id"] for b in P["boxes"] if cut(b["box"])}
        P["boxes"] = [b for b in P["boxes"] if b["box"]["id"] not in gone]
        P["lines"] = [l for l in P["lines"] if l["patchline"]["source"][0] not in gone and l["patchline"]["destination"][0] not in gone]
    else:
        gone = set()
    hd = head
    if name.startswith("F"):
        hd = hd.replace(b"iiii", b"aaaa", 1)
        P["project"]["amxdtype"] = int.from_bytes(b"aaaa", "big")
    bd = json.dumps(p, indent="\t").encode() + b"\x00"
    open(os.path.join(out, f"Sshaper cut {name}.amxd"), "wb").write(hd + b"ptch" + struct.pack("<I", len(bd)) + bd)
    print(name, "- removed", len(gone), "boxes")
