#!/usr/bin/env python3
"""
Unpack the DirectX 5 SDK installer without installing it.

    python3 -I tools/inputs/dx5sdk.py idx5sdk.exe OUT_DIR
"""
import os
import struct
import sys
import zlib

def cabinets(data):
    i = data.find(b"MSCF\0\0\0\0")
    while i >= 0:
        yield i
        i = data.find(b"MSCF\0\0\0\0", i + 4)

def unpack_cab(data, at):
    c = data[at:at + struct.unpack_from("<I", data, at + 8)[0]]
    off_files = struct.unpack_from("<I", c, 16)[0]
    nfold, nfile, flags = struct.unpack_from("<HHH", c, 26)
    pos, res_folder, res_data = 36, 0, 0
    if flags & 4:
        res_hdr, res_folder, res_data = struct.unpack_from("<HBB", c, 36)
        pos = 40 + res_hdr
    folders = []
    for _ in range(nfold):
        start, nblocks, comp = struct.unpack_from("<IHH", c, pos)
        pos += 8 + res_folder
        if comp & 0xf not in (0, 1):
            sys.exit("cabinet folder with compression %d (only stored and MSZIP are supported)" % (comp & 0xf))
        out, p, window = bytearray(), start, b""
        for _ in range(nblocks):
            n = struct.unpack_from("<H", c, p + 4)[0]
            blk = c[p + 8 + res_data:p + 8 + res_data + n]
            p += 8 + res_data + n
            if comp & 0xf == 1:
                assert blk[:2] == b"CK", "bad MSZIP block"
                d = zlib.decompressobj(-15, zdict=window) if window else zlib.decompressobj(-15)
                blk = d.decompress(blk[2:]) + d.flush()
                window = (window + blk)[-32768:]
            out += blk
        folders.append(bytes(out))
    files, p = {}, off_files
    for _ in range(nfile):
        size, uoff, ifold = struct.unpack_from("<IIH", c, p)
        end = c.index(b"\0", p + 16)
        name = c[p + 16:end].decode("utf-8" if c[p + 14] & 0x80 else "cp437").replace("\\", "/")
        p = end + 1
        files[name] = folders[ifold][uoff:uoff + size]
    return files

DPLAY = {"dplay.dll", "dplay.inf", "dplaysvr.exe", "dplayx.dll", "dpmodemx.dll", "dpserial.dll", "dpwsock.dll",
         "dpwsockx.dll"}

def place(name):
    for src, dst in (("/cdrom/sdk/inc/", "inc/"), ("/cdrom/sdk/lib/", "lib/"), ("/cdrom/docs/", "docs/")):
        if name.startswith(src):
            return dst + name[len(src):]
    base = name.rsplit("/", 1)[-1]
    if name.startswith("/cdrom/redist/directx/") and base.lower() in DPLAY:
        return "redist-dplay/" + base
    if name == "/cdrom/license/redist.txt":
        return "redist-dplay/redist.txt"
    return None

def main(exe, out):
    data = open(exe, "rb").read()
    outer = next(cabinets(data), None)
    if outer is None:
        sys.exit(f"{exe}: no cabinet inside (not idx5sdk.exe?)")
    inner_exe = {k.upper(): v for k, v in unpack_cab(data, outer).items()}.get("DX5SDK.EXE")
    if inner_exe is None:
        sys.exit(f"{exe}: no DX5SDK.EXE in its package")
    files = {}
    for at in cabinets(inner_exe):
        files.update(unpack_cab(inner_exe, at))
    n = 0
    for name, blob in files.items():
        rel = place(name)
        if rel:
            dst = os.path.join(out, "extracted", rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            open(dst, "wb").write(blob)
            n += 1
    print(f"{n} files")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
