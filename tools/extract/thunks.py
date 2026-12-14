"""
Link-time thunks: `jmp target` COFF objects generated from the linker's unresolved list.

    python3 -I tools/extract/thunks.py make --map thunk_map.json --obj OBJDIR --link LINK.LOG... --out OBJDIR/thunks.obj
"""
import argparse
import csv
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

def coff_symbols(path):
    d = open(path, "rb").read()
    if len(d) < 20 or struct.unpack_from("<H", d, 0)[0] != 0x14C:
        return []
    ptr, n = struct.unpack_from("<II", d, 8)
    out, i = [], 0
    strtab = ptr + 18 * n
    while i < n:
        o = ptr + 18 * i
        nm, val, sec, typ, cls, aux = struct.unpack_from("<8sIhHBB", d, o)
        if nm[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", nm, 4)[0]
            e = d.index(b"\0", strtab + off)
            name = d[strtab + off:e].decode("latin1")
        else:
            name = nm.rstrip(b"\0").decode("latin1")
        out.append((name, sec, cls))
        i += 1 + aux
    return out

QUALIFIED = set()
SORTNAME = {}

def sortkey(s):
    q = re.match(r"\?(\w+?)@(\w+)@@(.*)$", s)
    if q and q.group(2) + "::" + q.group(1) in SORTNAME:
        return "?" + SORTNAME[q.group(2) + "::" + q.group(1)] + "@" + q.group(2) + "@@" + q.group(3)
    return s

def ident(sym):
    q = re.match(r"\?(\w+?)@(\w+)@@", sym)
    if q and q.group(2) + "::" + q.group(1) in QUALIFIED:
        return q.group(2) + "::" + q.group(1)
    m = re.match(r"\?(\w+?)@", sym) or re.match(r"[_@](\w+?)(?:@\d+)?$", sym)
    return m.group(1) if m else sym

def build_coff(thunks):
    syms, strs = [], bytearray(4)
    def sname(n):
        b = n.encode("latin1")
        if len(b) <= 8:
            return b.ljust(8, b"\0")
        off = len(strs)
        strs.extend(b + b"\0")
        return struct.pack("<II", 0, off)
    code = bytearray(); relocs = []
    tindex = {}
    for k, (name, target) in enumerate(thunks):
        syms.append((sname(name), len(code), 1, 0x20, 2))
        if target not in tindex:
            tindex[target] = None
        relocs.append((len(code) + 1, target))
        code += b"\xE9\0\0\0\0" + b"\xCC\xCC\xCC"
    n_def = len(thunks)
    order = []
    for target in tindex:
        tindex[target] = n_def + len(order)
        order.append(target)
    for t in order:
        syms.append((sname(t), 0, 0, 0x20, 2))
    raw_off = 20 + 40
    rel_off = raw_off + len(code)
    sym_off = rel_off + 10 * len(relocs)
    hdr = struct.pack("<HHIIIHH", 0x14C, 1, 0, sym_off, len(syms), 0, 0)
    sec = struct.pack("<8sIIIIIIHHI", b".text\0\0\0", 0, 0, len(code), raw_off, rel_off, 0, len(relocs), 0, 0x60500020)
    rel = b"".join(struct.pack("<IIH", va, tindex[t], 0x14) for va, t in relocs)
    st = b"".join(struct.pack("<8sIhHBB", n, v, s, t, c, 0) for n, v, s, t, c in syms)
    strs[0:4] = struct.pack("<I", len(strs))
    return hdr + sec + bytes(code) + rel + st + bytes(strs)

OPS = {"=": "4", "+=": "Y", "-=": "Z", "==": "8", "!=": "9", "[]": "A", "*": "D", "->": "C", "+": "H", "-": "G", "<<": "6", ">>": "5"}

def narrow(cands, kbname):
    if re.fullmatch(r"_?[A-Za-z_]\w*", kbname or ""):
        for pre in ("_", "__"):
            hit = [c for c in cands if c == pre + kbname.lstrip("_")]
            if hit:
                return hit
    m = re.match(r"(\w+)::(operator\s*(\S+?)|~?\w+)", kbname or "")
    if not m:
        return []
    cls, member = m.group(1), m.group(2)
    if member.startswith("operator"):
        op = OPS.get(m.group(3).split("(")[0])
        keys = [f"??{op}{cls}@@"] if op else []
    elif member == "~" + cls:
        keys = [f"??1{cls}@@", f"??_G{cls}@@"]
    elif member == cls:
        keys = [f"??0{cls}@@"]
    else:
        keys = [f"?{member}@{cls}@@"]
    out = [c for c in cands if any(c.startswith(k) for k in keys)]
    return out or [c for c in cands if f"@{cls}@@" in c]

def make(a):
    m = json.load(open(a.map))
    sp, lib_lo = m["symbol_prefix"], m["lib_lo"]
    QUALIFIED.update(k for k in m["addr_of"] if "::" in k)
    SORTNAME.update(m.get("sortname", {}))
    defined, defined_full = {}, set()
    for f in sorted(os.listdir(a.obj)):
        if f.lower().endswith(".obj") and f != os.path.basename(a.out):
            for name, sec, cls in coff_symbols(os.path.join(a.obj, f)):
                if sec > 0 and cls == 2:
                    defined.setdefault(ident(name), name)
                    defined_full.add(name)
    unres = set()
    for lf in a.link:
        for l in open(lf, errors="replace"):
            mm = re.search(r"error LNK2001: unresolved external symbol (.*)$", l)
            if mm:
                s = mm.group(1).strip()
                mq = re.search(r"\((\?[^)]*)\)\s*$", s)
                unres.add(mq.group(1) if mq else s)
    thunks, unclear = [], []
    def order_key(s):
        mf0 = re.match(r"_" + re.escape(sp) + r"fn_0x([0-9a-f]+)$", s)
        if mf0:
            return (int(mf0.group(1), 16), s)
        ad = m["addr_of"].get(ident(s))
        return (int(ad, 16) if ad else 1 << 40, s)
    for s in sorted(unres, key=lambda s: (order_key(s)[0], sortkey(s))):
        mf = re.match(r"_" + re.escape(sp) + r"fn_0x([0-9a-f]+)$", s)
        if mf:
            addr = "0x" + mf.group(1)
            tgt = next((defined[n] for n in m["names_at"].get(addr, []) if n in defined), None)
            if tgt is None and m.get("slots", {}).get(addr) in defined_full:
                tgt = m["slots"][addr]
            if tgt is None and addr in m["lib"]:
                tgt = m["lib"][addr][0]
            if tgt:
                thunks.append((s, tgt))
            else:
                unclear.append((s, sp + "fn", "no defined symbol for the function declared at " + addr))
            continue
        idn = ident(s)
        addr = m["addr_of"].get(idn)
        if addr and int(addr, 16) >= lib_lo:
            cands = m["lib"].get(addr, [])
            if len(cands) > 1:
                cands = narrow(cands, m["named"].get(addr, "")) or cands
            kbn = m["named"].get(addr, "")
            if not cands and addr in m.get("imp", {}):
                dec = re.search(r"(@\d+)$", s)
                cands = ["_" + m["imp"][addr] + (dec.group(1) if dec else "")]
            if not cands and re.fullmatch(r"[A-Za-z_]\w*", kbn) and s.startswith("_"):
                cands = ["_" + kbn]
            if len(cands) == 1:
                thunks.append((s, cands[0]))
            else:
                unclear.append((s, "lib_" + ("ambiguous" if cands else "nomatch"), f"{addr} {m['named'].get(addr, '')} {cands[:4]}"))
            continue
        if addr:
            tgt = next((defined[n] for n in m["names_at"].get(addr, []) if n in defined and n != idn), None)
            if tgt:
                thunks.append((s, tgt))
            else:
                unclear.append((s, "game_function_not_defined", f"{addr} {idn}"))
    if thunks:
        open(a.out, "wb").write(build_coff(thunks))
    with open(os.path.join(os.path.dirname(a.out), "thunks_unclear.csv"), "w", newline="") as f:
        csv.writer(f).writerows([("symbol", "class", "note")] + unclear)
    print(f"thunks {len(thunks)}; unclear {len(unclear)}; unresolved {len(unres)}")

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    sp = ap.add_subparsers(dest="cmd", required=True)
    q = sp.add_parser("make"); q.add_argument("--map", required=True); q.add_argument("--obj", required=True)
    q.add_argument("--link", required=True, nargs="+"); q.add_argument("--out", required=True); q.set_defaults(f=make)
    a = ap.parse_args()
    a.f(a)
