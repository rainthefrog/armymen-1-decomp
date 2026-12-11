"""
Classify a data word that lies inside an emitted run (pointer or number); used by gen_globals.py.
"""
import struct

LO, HI = 0x4A0000, 0x6AE000
CODE_LO, CODE_HI = 0x401000, 0x49F33E

def is_text_at(pe, v, minlen=2):
    b = pe.read(v - 1, 260)
    if len(b) < 3 or b[0] != 0:
        return False
    s = b[1:]
    n = s.find(b"\0")
    if n < minlen:
        return False
    return all(0x20 <= c < 0x7F or c in (9, 10, 13) for c in s[:n])

def verdict(pe, addr, v, in_run, obj_start_of, typed=None, bss_lo=None):
    if typed:
        t = typed.replace("const", "").replace("volatile", "").strip()
        if t.endswith("*") or t.endswith("]") and "*" in t:
            return "pointer", f"typed field ({typed})"
    if is_text_at(pe, v):
        return "pointer", "string: the value is the start of NUL-terminated text"
    if addr < v <= addr + 64 and v % 4 == 0 and addr % 4 == 0:
        return "pointer", "selfref: points into the same object/table just after the slot"
    if bss_lo is not None and v >= bss_lo and (v % 4 != 0 or (v & 0xFFFF) < 0x400):
        return "number", "bsspair: value inside .bss that is unaligned or has a low half < 0x400 (packed 16-bit pair)"
    best = None
    for stride in range(4, 68, 4):
        rows = 0
        left = right = 0
        for j in range(1, 4):
            for sgn in (-1, 1):
                a2 = addr + sgn * j * stride
                if not in_run(a2):
                    continue
                w = struct.unpack("<I", pe.read(a2, 4))[0]
                if (LO <= w < HI and in_run(w)) or (CODE_LO <= w < CODE_HI):
                    rows += 1
                    if sgn < 0:
                        left += 1
                    else:
                        right += 1
        if rows >= 3 or (stride >= 8 and left >= 1 and right >= 1):
            best = (stride, rows)
            break
    if best:
        return "pointer", f"column: stride {best[0]}, {best[1]} neighbouring rows hold image addresses"
    prev = struct.unpack("<I", pe.read(addr - 4, 4))[0]
    if 1 <= prev <= 0x400 and v % 4 == 0 and addr % 4 == 0:
        return "pointer", f"count+pointer pair: the word before is {prev} and the value is word aligned inside a run"
    if v % 4 != 0 and not is_text_at(pe, v, 1):
        return "number", "value is not word aligned and no text starts there"
    return "unclear", "no neighbouring pointer pattern, no text, no typed field"
