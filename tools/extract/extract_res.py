"""
Resources of your Armymen.exe as a .res file (read at build time, nothing is stored in the repository).

    python3 -I tools/extract/extract_res.py Armymen.exe out.res
"""
import struct
import sys

def main():
    exe, out = sys.argv[1], sys.argv[2]
    d = open(exe, "rb").read()
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    n = struct.unpack_from("<H", d, pe + 6)[0]
    so = struct.unpack_from("<H", d, pe + 20)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + so + i * 40
        nm = d[o:o + 8].rstrip(b"\0")
        vs, va, rs, rp = struct.unpack_from("<IIII", d, o + 8)
        secs.append((nm, va, vs, rp, rs))
    dd = pe + 24 + 96 + 2 * 8
    rva, size = struct.unpack_from("<II", d, dd)

    def foff(r):
        for nm, va, vs, rp, rs in secs:
            if va <= r < va + max(vs, rs):
                return rp + r - va
        raise ValueError(hex(r))

    base = foff(rva)

    def name_of(v):
        if v & 0x80000000:
            o = base + (v & 0x7FFFFFFF)
            ln = struct.unpack_from("<H", d, o)[0]
            return d[o + 2:o + 2 + 2 * ln]
        return v & 0xFFFF

    def entries(off):
        nn, ni = struct.unpack_from("<HH", d, off + 12)
        for i in range(nn + ni):
            nm, tgt = struct.unpack_from("<II", d, off + 16 + 8 * i)
            yield nm, tgt

    def walk(off, path):
        for nm, tgt in entries(off):
            if tgt & 0x80000000:
                yield from walk(base + (tgt & 0x7FFFFFFF), path + [nm])
            else:
                dr, ds, cp, _ = struct.unpack_from("<IIII", d, base + tgt)
                yield path + [nm], d[foff(dr):foff(dr) + ds]

    def idname(v):
        x = name_of(v)
        if isinstance(x, int):
            return struct.pack("<HH", 0xFFFF, x)
        return x + b"\0\0"

    def pad4(b):
        return b + b"\0" * (-len(b) % 4)

    recs = [struct.pack("<IIHHHHIHHII", 0, 32, 0xFFFF, 0, 0xFFFF, 0, 0, 0, 0, 0, 0)]
    count = 0
    for (t, nme, lang), data in walk(base, []):
        lg = name_of(lang)
        ids = pad4(idname(t) + idname(nme))
        fixed = struct.pack("<IHHII", 0, 0x1030, lg if isinstance(lg, int) else 0, 0, 0)
        head = struct.pack("<II", len(data), 8 + len(ids) + len(fixed)) + ids + fixed
        recs.append(head + pad4(data))
        count += 1
    open(out, "wb").write(b"".join(recs))
    print(f"{count} resources, {sum(len(r) for r in recs)} bytes")

if __name__ == "__main__":
    main()
