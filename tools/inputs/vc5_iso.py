#!/usr/bin/env python3
"""
Unpack the parts of the Visual C++ 5.0 CD image the build uses.

    python3 -I tools/inputs/vc5_iso.py VCPP-5.00.iso OUT_DIR
"""
import os
import struct
import sys

SECTOR = 2048
KEEP = ("DEVSTUDIO/SHAREDIDE/BIN", "DEVSTUDIO/VC/BIN", "DEVSTUDIO/VC/CRT", "DEVSTUDIO/VC/INCLUDE",
        "DEVSTUDIO/VC/LIB", "DEVSTUDIO/VC/MFC")

def records(f, lba, size):
    f.seek(lba * SECTOR)
    data = f.read(size)
    pos = 0
    while pos < len(data):
        n = data[pos]
        if n == 0:
            pos = (pos // SECTOR + 1) * SECTOR
            continue
        rec = data[pos:pos + n]
        ext, dlen, flags, nlen = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0], rec[25], rec[32]
        name = rec[33:33 + nlen]
        pos += n
        if name in (b"\0", b"\1"):
            continue
        yield name.decode("ascii").split(";")[0].rstrip("."), ext, dlen, bool(flags & 2)

def walk(f, lba, size, path, out):
    for name, ext, dlen, is_dir in records(f, lba, size):
        p = path + "/" + name if path else name
        inside = any(p == k or p.startswith(k + "/") for k in KEEP)
        if is_dir and (inside or any(k.startswith(p + "/") for k in KEEP)):
            walk(f, ext, dlen, p, out)
        elif inside and not is_dir:
            dst = os.path.join(out, p)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            f.seek(ext * SECTOR)
            with open(dst, "wb") as o:
                left = dlen
                while left:
                    b = f.read(min(left, 1 << 20))
                    o.write(b)
                    left -= len(b)

def main(iso, out):
    with open(iso, "rb") as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        if pvd[1:6] != b"CD001":
            sys.exit(f"{iso}: not an ISO 9660 image")
        root = pvd[156:156 + 34]
        walk(f, struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0], "", out)
    if not os.path.exists(os.path.join(out, "DEVSTUDIO/VC/BIN/CL.EXE")):
        sys.exit(f"{iso}: no DEVSTUDIO/VC/BIN/CL.EXE (not the Visual C++ 5.0 CD?)")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
