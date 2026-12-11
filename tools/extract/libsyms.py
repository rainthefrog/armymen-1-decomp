"""
Link-time aliases for library data objects: a COFF object whose weak externals point at the library's own symbols.

    python3 -I tools/extract/libsyms.py --map tools/data/libdata_map.csv --out am_libsyms.obj
"""
import argparse, csv, os, struct, sys

def build(pairs):
    syms, strs = [], bytearray(4)

    def sname(n):
        b = n.encode("latin1")
        if len(b) <= 8:
            return b.ljust(8, b"\0")
        off = len(strs)
        strs.extend(b + b"\0")
        return struct.pack("<II", 0, off)
    tags = {}
    for i, (name, target) in enumerate(pairs):
        tags.setdefault(target, None)
    n = 0
    ent = []
    for name, target in pairs:
        ent.append(("w", name, target))
    order = []
    idx = 0
    body = b""
    tag_index = {}
    pos = 0
    for name, target in pairs:
        pos += 2
    for t in tags:
        tag_index[t] = pos
        pos += 1
    st = b""
    for name, target in pairs:
        st += struct.pack("<8sIhHBB", sname("_" + name), 0, 0, 0, 105, 1)
        st += struct.pack("<IIxxxxxxxxxx", tag_index[target], 3)
    for t in tags:
        st += struct.pack("<8sIhHBB", sname(t), 0, 0, 0, 2, 0)
    strs[0:4] = struct.pack("<I", len(strs))
    hdr = struct.pack("<HHIIIHH", 0x14C, 0, 0, 20, pos, 0, 0)
    return hdr + st + bytes(strs)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--map", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    pairs = []
    for r in csv.DictReader(open(a.map)):
        if r["role"] == "alias":
            pairs.append((f"am_libsym_{r['address']}", r["symbol"]))
    open(a.out, "wb").write(build(pairs))
    print(f"{len(pairs)} library data aliases")

if __name__ == "__main__":
    main()
