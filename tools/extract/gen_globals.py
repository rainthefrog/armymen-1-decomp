"""
Data generator of the build: C definitions with initial values for every data address the sources and headers
reference, read from your own Armymen.exe (never stored in this repository).

    python3 -I tools/extract/gen_globals.py --exe Armymen.exe --out DIR

Inputs: the exe's .rdata/.data/.bss bytes; the data addresses named in include/*.h and src/ (am_addr_0xADDR members);
the offset tables of tools/data (function starts, pointer slots, string addresses, library data). The referenced
addresses split the data sections into objects; consecutive objects form a run emitted as one packed struct whose
members follow the original layout (offsets asserted). Output: am_data.h (declarations and am_addr_ macros),
am_data.cpp (definitions), unclear.csv, stats.json.
"""
import argparse
import bisect
import csv
import collections
import glob
import json
import os
import re
import struct
import sys

sys_path_here = os.path.dirname(os.path.abspath(__file__))
import sys
sys.path.insert(0, sys_path_here)
import interior

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TOOLCHAIN_DATA = os.path.join(REPO, "tools", "data")
DATA_LO, DATA_HI = 0x4A0000, 0x6AE000
CODE_LO, GAME_HI, LIB_HI = 0x401000, 0x46C6D0, 0x49F33E
TYPE_SIZES = {"int8_t": 1, "uint8_t": 1, "char": 1, "BYTE": 1, "bool": 1, "int16_t": 2, "uint16_t": 2, "short": 2,
              "WORD": 2, "int32_t": 4, "uint32_t": 4, "int": 4, "unsigned": 4, "DWORD": 4, "float": 4, "long": 4,
              "uintptr_t": 4, "intptr_t": 4, "int64_t": 8, "uint64_t": 8, "double": 8, "HWND": 4, "BOOL": 4}

class Pe:
    def __init__(self, path):
        self.d = open(path, "rb").read()
        pe = struct.unpack_from("<I", self.d, 0x3C)[0]
        n = struct.unpack_from("<H", self.d, pe + 6)[0]
        so = struct.unpack_from("<H", self.d, pe + 20)[0]
        self.base = struct.unpack_from("<I", self.d, pe + 0x34)[0]
        self.secs = []
        for i in range(n):
            o = pe + 24 + so + i * 40
            nm = self.d[o:o + 8].rstrip(b"\0").decode()
            vs, va, rs, rp = struct.unpack_from("<IIII", self.d, o + 8)
            self.secs.append((nm, self.base + va, vs, rp, rs))

    def sec(self, addr):
        for nm, va, vs, rp, rs in self.secs:
            if va <= addr < va + max(vs, rs):
                return nm
        return None

    def read(self, addr, n):
        out = bytearray()
        for a in range(addr, addr + n):
            pass
        for nm, va, vs, rp, rs in self.secs:
            if va <= addr < va + max(vs, rs):
                have = max(0, min(n, rs - (addr - va))) if addr - va < rs else 0
                out += self.d[rp + (addr - va): rp + (addr - va) + have]
                out += bytes(n - have)
                return bytes(out)
        return bytes(n)

    def raw_end(self, name):
        for nm, va, vs, rp, rs in self.secs:
            if nm == name:
                return va + rs
        return None

def strip_comments(t):
    out, i, n = [], 0, len(t)
    while i < n:
        c = t[i]
        if t.startswith("/*", i):
            j = t.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
        elif t.startswith("//", i):
            j = t.find("\n", i)
            i = n if j < 0 else j
        elif c in "\"'":
            j = i + 1
            while j < n and t[j] != c:
                j += 2 if t[j] == "\\" else 1
            out.append(t[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return "".join(out)

LIT = re.compile(r"(?<![\w.])0x([0-9a-fA-F]{6})(?![\w])")
AMADDR = re.compile(r"\(\*\(\s*((?:[^()]|\([^()]*\))+?)\s*\*\)\s*am_addr_0x([0-9a-fA-F]{6})\s*\)")
AMTOK = re.compile(r"\bam_addr_0x([0-9a-fA-F]{6})\b")
AMAT = re.compile(r"AM_AT\(\s*([^,()]+(?:\([^()]*\))?[^,()]*?)\s*,\s*0x([0-9a-fA-F]{6})\s*\)")

def scan_refs():
    refs = collections.defaultdict(lambda: {"kinds": set(), "types": set(), "files": set()})
    bare = collections.defaultdict(set)
    files = sorted(glob.glob(os.path.join(REPO, "include", "*.h")) + glob.glob(os.path.join(REPO, "src", "*", "*.c")) + glob.glob(os.path.join(REPO, "src", "*", "*.cpp")))
    for f in files:
        rel = os.path.relpath(f, REPO)
        t = strip_comments(open(f, encoding="utf-8", errors="replace").read())
        typed = set()
        for m in AMAT.finditer(t):
            a = int(m.group(2), 16)
            if DATA_LO <= a < DATA_HI:
                refs[a]["kinds"].add("AM_AT")
                refs[a]["types"].add(" ".join(m.group(1).split()))
                refs[a]["files"].add(rel)
                typed.add(m.start(2) - 2)
        for m in LIT.finditer(t):
            a = int(m.group(1), 16)
            if not (DATA_LO <= a < DATA_HI) or (m.start() in typed):
                continue
            pre = t[:m.start()].rstrip()
            if pre.endswith(")") or pre.endswith("&"):
                refs[a]["kinds"].add("cast")
                refs[a]["files"].add(rel)
            else:
                bare[a].add(rel)
    p = os.path.join(TOOLCHAIN_DATA, "data_refs.tsv")
    if os.path.exists(p):
        for l in open(p, encoding="utf-8"):
            c = l.rstrip("\n").split("\t")
            if len(c) >= 2 and c[0].startswith("0x"):
                a = int(c[0], 16)
                if DATA_LO <= a < DATA_HI:
                    refs[a]["kinds"].add(c[1])
                    if c[1] == "AM_AT" and len(c) > 2:
                        refs[a]["types"].add(c[2])
                    refs[a]["files"].add("decomp/toolchain/data_refs.tsv")
    for f in files:
        rel = os.path.relpath(f, REPO)
        t = strip_comments(open(f, encoding="utf-8", errors="replace").read())
        for m in AMADDR.finditer(t):
            a = int(m.group(2), 16)
            if DATA_LO <= a < DATA_HI:
                refs[a]["kinds"].add("AM_AT")
                refs[a]["types"].add(" ".join(m.group(1).split()))
                refs[a]["files"].add(rel)
        for m in AMTOK.finditer(t):
            a = int(m.group(1), 16)
            if DATA_LO <= a < DATA_HI:
                refs[a]["kinds"].add("cast")
                refs[a]["files"].add(rel)
    return refs, bare

EXTENT_CALL = re.compile(r"\b(?:memset|memcpy|memmove|lib_memset|lib_memcpy|ZeroMemory)\s*\(\s*(?:\([^()]*\)\s*)*&?\s*(\w+)\s*(?:\[\s*0\s*\])?\s*,"
                         r"(?:[^,()]|\([^()]*\))*,?\s*(0x[0-9a-fA-F]+|\d+)\s*(?:\*\s*(0x[0-9a-fA-F]+|\d+)\s*)?\)")

def code_extents():
    names = {}
    for f in glob.glob(os.path.join(REPO, "include", "*.h")):
        for m in re.finditer(r"^#define\s+(\w+)\s+.*?(?:\b|_)0x([0-9a-fA-F]{6})\b", open(f, encoding="utf-8", errors="replace").read(), re.M):
            a = int(m.group(2), 16)
            if DATA_LO <= a < DATA_HI:
                names.setdefault(m.group(1), a)
    out = {}
    for f in glob.glob(os.path.join(REPO, "include", "*.h")):
        for m in re.finditer(r"/\*\s*AM_EXTENT\s+0x([0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+|\d+)\s*\*/", open(f, encoding="utf-8", errors="replace").read()):
            out[int(m.group(1), 16)] = max(out.get(int(m.group(1), 16), 0), int(m.group(2), 0))
    for f in glob.glob(os.path.join(REPO, "src", "*", "*.c")) + glob.glob(os.path.join(REPO, "src", "*", "*.cpp")):
        t = strip_comments(open(f, encoding="utf-8", errors="replace").read())
        for m in EXTENT_CALL.finditer(t):
            a = names.get(m.group(1))
            if a is None:
                continue
            n = int(m.group(2), 0) * (int(m.group(3), 0) if m.group(3) else 1)
            if 4 <= n <= 0x100000:
                out[a] = max(out.get(a, 0), n)
    return out

def lib_immediates(pe):
    code = pe.read(GAME_HI, LIB_HI - GAME_HI)
    out = set()
    for i in range(len(code) - 3):
        v = struct.unpack_from("<I", code, i)[0]
        if DATA_LO <= v < DATA_HI:
            out.add(v)
    return out

def game_immediates(pe):
    code = pe.read(CODE_LO, GAME_HI - CODE_LO)
    out = set()
    for i in range(len(code) - 3):
        v = struct.unpack_from("<I", code, i)[0]
        if DATA_LO <= v < DATA_HI:
            out.add(v)
    return out

def printable_string(b):
    i = b.find(b"\0")
    if i < 1 or any(x for x in b[i:]):
        return None
    s = b[:i]
    if not all(0x20 <= c < 0x7F or c in (9, 10, 13) for c in s):
        return None
    return s.decode("ascii")

def c_str(s):
    out = []
    for ch in s:
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\r":
            out.append("\\r")
        elif ch == "\t":
            out.append("\\t")
        elif ch == "?":
            out.append("\\?")
        else:
            out.append(ch)
    return "".join(out)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    pe = Pe(a.exe)
    refs0, bare = scan_refs()
    extra = set()
    for _pass in range(40):
        new = run_pass(a, pe, collections.defaultdict(lambda: {"kinds": set(), "types": set(), "files": set()}, refs0), bare, extra)
        if not new:
            break
        extra |= new
    print("pointer closure: %d passes, %d added boundaries" % (_pass + 1, len(extra)), file=sys.stderr)

def run_pass(a, pe, refs, bare, extra):
    libimm = lib_immediates(pe)
    gameimm = game_immediates(pe)
    funcs = {}
    for r in csv.DictReader(open(os.path.join(TOOLCHAIN_DATA, "functions.csv"))):
        funcs[int(r["address"], 16)] = r["region"]
    ptr_slots = {}
    pointed = set()
    for sname, lo, hi in ((".rdata", 0x4A0000, 0x4AB000), (".data", 0x4AB000, pe.raw_end(".data"))):
        blob = pe.read(lo, hi - lo)
        pointed.update(struct.unpack_from("<%dI" % (len(blob) // 4), blob, 0))
    survey_strings = set()
    for r in csv.DictReader(open(os.path.join(TOOLCHAIN_DATA, "strings.csv"))):
        try:
            survey_strings.add(int(r["address"], 16))
        except (KeyError, ValueError):
            pass
    for r in csv.DictReader(open(os.path.join(TOOLCHAIN_DATA, "data_pointers.csv"))):
        ptr_slots[int(r["slot"], 16)] = (int(r["target"], 16), r["kind"], r["target_known"])
    unclear = []
    interior_rows = []
    libmap = {}
    for r in csv.DictReader(open(os.path.join(TOOLCHAIN_DATA, "libdata_map.csv"))):
        libmap[int(r["address"], 16)] = (r["role"], r["symbol"])
    libvirt = {int(r["address"], 16) for r in csv.DictReader(open(os.path.join(TOOLCHAIN_DATA, "libvirt_map.csv")))}
    libalias = {x for x, (role, _) in libmap.items() if role == "alias"}
    libgame = {x for x, (role, _) in libmap.items() if role == "game"}

    lib_shared = sorted(x for x in refs if x in libimm and x not in libgame)
    game_objs = sorted(x for x in refs if x not in libimm or x in libgame)
    for x in lib_shared:
        unclear.append((hex(x), "lib_alias" if x in libalias else "lib_data", ("resolved: weak alias of " + libmap[x][1]) if x in libalias else "referenced by lifted code and by library code (CRT/MFC global): resolve to the library symbol", ",".join(sorted(refs[x]["files"]))[:120]))
    stats = collections.Counter()
    page_lib = collections.Counter(x >> 12 for x in libimm)
    page_game = collections.Counter(x >> 12 for x in refs)
    lib_ok = {x for x in libimm if x not in refs and (page_lib[x >> 12] >= 8 or page_game[x >> 12] == 0)}
    bss_lo = pe.raw_end(".data")
    aligned_page = collections.Counter(x >> 12 for x in libimm if x % 4 == 0 and x >= bss_lo)
    bss_lib_start = min([p << 12 for p, c in aligned_page.items() if c >= 8] or [DATA_HI])
    dropped = {x for x in lib_ok if bss_lo <= x < bss_lib_start and x not in libmap}
    lib_ok -= dropped
    stats["lib_immediates_in_game_bss_dropped"] = len(dropped)
    stats["bss_library_start"] = bss_lib_start
    stats["lib_immediates_dropped_as_coincidence"] = len({x for x in libimm if x not in refs} - lib_ok)
    ext = code_extents()
    inside = {x for x in lib_ok for a, n in ext.items() if a < x < a + n and x not in libmap}
    lib_ok -= inside
    stats["code_extents"] = len(ext)
    stats["lib_immediates_inside_code_extents_dropped"] = len(inside)
    bounds = sorted(set(game_objs) | lib_ok | extra)
    lib_bounds = lib_ok | set(lib_shared)
    sec_end = {}
    for nm, va, vs, rp, rs in pe.secs:
        sec_end[nm] = va + max(vs, rs)
    objs = []
    for i, x in enumerate(bounds):
        if x in lib_bounds:
            continue
        s = pe.sec(x)
        nxt = bounds[i + 1] if i + 1 < len(bounds) else sec_end[s]
        nxt = min(nxt, sec_end[s])
        need = 0
        for t in refs[x]["types"]:
            tt = re.sub(r"\bconst\b|\bstruct\b|\bvolatile\b", "", t).strip()
            sz = 4 if tt.endswith("*") else TYPE_SIZES.get(tt)
            if sz:
                need = max(need, sz)
        if nxt - x < need:
            unclear.append((hex(x), "extent_short", f"typed access of {need} bytes but the next reference is {nxt - x} bytes away", ""))
        objs.append((x, nxt))
    raw_data_end = pe.raw_end(".data")
    raw_rdata_end = pe.raw_end(".rdata")
    runs = []
    for s, e in objs:
        sec = pe.sec(s)
        zero = (sec == ".data" and s >= raw_data_end)
        if runs and runs[-1]["end"] == s and runs[-1]["sec"] == sec and runs[-1]["zero"] == zero:
            runs[-1]["end"] = e
            runs[-1]["objs"].append((s, e))
        elif sec == ".data" and not zero and e > raw_data_end:
            if runs and runs[-1]["end"] == s and runs[-1]["sec"] == sec and not runs[-1]["zero"]:
                runs[-1]["end"] = raw_data_end
                runs[-1]["objs"].append((s, raw_data_end))
            else:
                runs.append({"sec": sec, "zero": False, "start": s, "end": raw_data_end, "objs": [(s, raw_data_end)]})
            runs.append({"sec": sec, "zero": True, "start": raw_data_end, "end": e, "objs": [(raw_data_end, e)]})
        else:
            runs.append({"sec": sec, "zero": zero, "start": s, "end": e, "objs": [(s, e)]})
    for i, r in enumerate(runs):
        r["name"] = f"am_run_{i}"
    run_of = {}
    for r in runs:
        run_of[(r["start"], r["end"])] = r

    def find_run(addr):
        for r in runs:
            if r["start"] <= addr < r["end"]:
                return r
        return None

    obj_starts = {s for s, e in objs}
    new_targets = set()
    ext_inside = {x for x in range(0)}
    members = {}
    member_at = {}
    obj_sorted = sorted(obj_starts)

    def obj_at(addr):
        i = bisect.bisect_right(obj_sorted, addr) - 1
        return obj_sorted[i] if i >= 0 else None

    def classify_word(addr, v):
        if v == 0:
            return ("num", 0)
        slot = ptr_slots.get(addr)
        if CODE_LO <= v < DATA_LO:
            if v >= GAME_HI and v not in funcs and v not in libvirt:
                unclear.append((hex(addr), "lib_code_word_number", f"value {hex(v)} is inside the library code but not a function start nor an identified virtual; kept as a number", ""))
                return ("num", v)
            if slot and slot[0] == v or v in funcs:
                return ("func", v)
            return ("num", v)
        if DATA_LO <= v < DATA_HI:
            tgt = find_run(v)
            if slot and slot[0] == v:
                return ("data", v) if tgt else (("libsym", v) if v in libalias else ("lib", v))
            if v in obj_starts:
                return ("data", v)
            if tgt is None and v in libalias:
                return ("libsym", v)
            if tgt is None and v in lib_bounds:
                return ("lib", v)
            w = struct.pack("<I", v)
            if all(0x20 <= c < 0x7F or c == 0 for c in w):
                before = pe.read(addr - 1, 1)
                def _bss_col(a):
                    for d in (-8, 8):
                        nb = pe.read(a + d, 4)
                        if nb and len(nb) == 4:
                            nv = struct.unpack("<I", nb)[0]
                            if bss_lo <= nv < DATA_HI and not all(0x20 <= c < 0x7F or c == 0 for c in nb):
                                return True
                    return False
                if (before and 0x20 <= before[0] < 0x7F) or w[3] != 0 or (v >= bss_lo and not _bss_col(addr)) or (w[1] == 0 and v % 4 != 0) \
                        or addr in survey_strings \
                        or (addr in pointed and interior.is_text_at(pe, addr)):
                    stats["text_like_words"] += 1
                    return ("num", v)
                stats["text_like_words_as_pointers"] += 1
            if tgt is not None:
                ob = obj_at(addr)
                typed = None
                if ob is not None and ob == addr and len(refs[ob]["types"]) == 1:
                    typed = next(iter(refs[ob]["types"]))
                ve, why = interior.verdict(pe, addr, v, lambda a: find_run(a) is not None, None, typed, bss_lo=bss_lo)
                interior_rows.append((hex(addr), hex(v), ve, why))
                stats["interior_pointer_words"] += 1
                stats["interior_" + ve] += 1
                if ve == "number":
                    return ("num", v)
                if ve == "unclear":
                    unclear.append((hex(addr), "interior_pointer_unclear", f"value {hex(v)} lies inside run {tgt['name']}: {why}; emitted as a pointer", ""))
                return ("data", v)
            if v < raw_data_end and v not in lib_bounds and v not in libmap and v not in ext_inside and v not in extra:
                new_targets.add(v)
                return ("num", v)
            unclear.append((hex(addr), "word_in_image_range", f"value {hex(v)} points into no emitted run; kept as a number", ""))
            stats["ambiguous_words"] += 1
        return ("num", v)

    def emit_bytes(name, off, b, init):
        n = len(b)
        if not init:
            return f"    uint8_t {name}[{n}];"
        s = printable_string(b) if n > 1 else None
        if s is not None:
            stats["string_objects"] += 1
            return f'    char {name}[{n}]; /* "{c_str(s)[:60]}" */', f'"{c_str(s)}"'
        if n % 4 == 0 and (off % 4 == 0):
            vals = struct.unpack("<%dI" % (n // 4), b)
            return f"    uint32_t {name}[{n // 4}];", "{" + ", ".join(f"0x{v:x}" for v in vals) + "}"
        return f"    uint8_t {name}[{n}];", "{" + ", ".join(str(x) for x in b) + "}"

    out_h = ["/* GENERATED by tools/standalone/gen_globals.py from the GOG exe's data sections and the declarations",
             " * in include/ and src/. Not committed (derived). The original data layout, as C: one packed struct per",
             " * run of referenced objects (offsets asserted), plus am_addr_0xADDR for every referenced address. */",
             "#ifndef AM_DATA_H", "#define AM_DATA_H", "#include <stddef.h>", "#include <stdint.h>", "#pragma pack(push, 1)"]
    out_c = ['#include "am_data.h"', "#pragma pack(push, 1)"]
    fn_refs = set()
    libsym_refs = set()
    ptr_count = collections.Counter()
    decls = []
    defs = []
    asserts = []
    macro_lines = []
    for r in runs:
        lines = [f"struct {r['name']}_t {{"]
        inits = []
        cur_off = 0
        for (s, e) in r["objs"]:
            b = pe.read(s, e - s)
            init = not r["zero"]
            segs = []
            i = 0
            plain_start = 0
            while i < len(b):
                ad = s + i
                if init and ad % 4 == 0 and i + 4 <= len(b):
                    v = struct.unpack_from("<I", b, i)[0]
                    k = classify_word(ad, v)
                    if k[0] in ("func", "data", "libsym"):
                        if plain_start < i:
                            segs.append((s + plain_start, "bytes", b[plain_start:i]))
                        segs.append((ad, k[0], k[1]))
                        ptr_count[k[0]] += 1
                        i += 4
                        plain_start = i
                        continue
                    if k[0] == "lib":
                        unclear.append((hex(ad), "ptr_to_lib_data", f"pointer {hex(v)} into library data; emitted as 0 until resolved", ""))
                        if plain_start < i:
                            segs.append((s + plain_start, "bytes", b[plain_start:i]))
                        segs.append((ad, "num0", 0))
                        i += 4
                        plain_start = i
                        continue
                i += 1
            if plain_start < len(b):
                segs.append((s + plain_start, "bytes", b[plain_start:]))
            first = True
            for ad, kind, pay in segs:
                nm = f"d_{ad:x}"
                off = ad - r["start"]
                if kind == "bytes":
                    res = emit_bytes(nm, ad, pay, init)
                    if isinstance(res, str):
                        lines.append(res)
                        inits.append(None)
                    else:
                        lines.append(res[0])
                        inits.append(res[1])
                elif kind == "num0":
                    lines.append(f"    uint32_t {nm};")
                    inits.append("0")
                elif kind == "libsym":
                    libsym_refs.add(pay)
                    lines.append(f"    void *{nm};")
                    inits.append(f"(void *)am_libsym_0x{pay:x}")
                elif kind == "func":
                    fn_refs.add(pay)
                    lines.append(f"    void *{nm};")
                    inits.append(f"(void *)am_fn_0x{pay:x}")
                else:
                    t = find_run(pay)
                    lines.append(f"    void *{nm};")
                    inits.append(f"(char *)&{t['name']} + {pay - t['start']}")
                members.setdefault(r["name"], []).append((off, nm))
        lines.append("};")
        r["decl"] = lines
        r["inits"] = inits
    for r in runs:
        out_h += r["decl"]
        out_h.append(f"extern struct {r['name']}_t {r['name']};")
    out_h.append("#pragma pack(pop)")
    out_h.append("")
    out_h.append("/* code addresses in data: defined by the post-link thunk pass (tools/extract/thunks.py) */")
    out_h.append('#ifdef __cplusplus\nextern "C" {\n#endif')
    for f in sorted(fn_refs):
        out_h.append(f"void am_fn_0x{f:x}(void);")
    out_h.append("#ifdef __cplusplus\n}\n#endif")
    out_h.append("")
    for x in sorted(libalias):
        if x in refs or x in libsym_refs:
            libsym_refs.add(x)
    out_h.append("/* library-owned data: weak aliases of the library's own symbols (tools/extract/libsyms.py, tools/data/libdata_map.csv) */")
    out_h.append('#ifdef __cplusplus\nextern "C" {\n#endif')
    for x in sorted(libsym_refs):
        out_h.append(f"extern char am_libsym_0x{x:x}[]; /* {libmap[x][1]} */")
    out_h.append("#ifdef __cplusplus\n}\n#endif")
    out_h.append("")
    n_in = n_out = 0
    all_refs = sorted(set(refs) | set(bare))
    for x in all_refs:
        r = find_run(x)
        if r is None:
            if x in refs and x in libalias:
                n_out += 1
                out_h.append(f"#define am_addr_0x{x:x} ((void *)am_libsym_0x{x:x})")
            elif x in refs:
                n_out += 1
                out_h.append(f"extern char am_nodata_0x{x:x}[]; /* not emitted: {'library data' if x in lib_shared else 'outside every run'} */")
                out_h.append(f"#define am_addr_0x{x:x} ((void *)am_nodata_0x{x:x})")
                if x not in lib_shared:
                    unclear.append((hex(x), "not_in_run", "referenced address not covered by any emitted object", ",".join(sorted(refs[x]['files']))[:120]))
            continue
        n_in += 1
        out_h.append(f"#define am_addr_0x{x:x} ((void *)((char *)&{r['name']} + {x - r['start']}))")
    for x, fl in sorted(bare.items()):
        if x not in refs:
            unclear.append((hex(x), "bare_literal", "data-range literal that is not a pointer cast or AM_AT: number or address? not rewritten", ",".join(sorted(fl))[:120]))
    out_h.append("#endif")
    for r in runs:
        if r["zero"]:
            out_c.append(f"struct {r['name']}_t {r['name']};")
        else:
            body = []
            for ln, ini in zip([l for l in r["decl"][1:-1]], r["inits"]):
                body.append(ini if ini is not None else "{0}")
            out_c.append(f"struct {r['name']}_t {r['name']} = {{")
            out_c.append(",\n".join("  " + b for b in body))
            out_c.append("};")
        for off, nm in members[r["name"]]:
            out_c.append(f"typedef char am_chk_{r['name']}_{nm}[offsetof(struct {r['name']}_t, {nm}) == {off} ? 1 : -1];")
        out_c.append(f"typedef char am_size_{r['name']}[sizeof(struct {r['name']}_t) == {r['end'] - r['start']} ? 1 : -1];")
    out_c.append("#pragma pack(pop)")
    open(os.path.join(a.out, "am_data.h"), "w").write("\n".join(out_h) + "\n")
    open(os.path.join(a.out, "am_data.cpp"), "w").write("\n".join(out_c) + "\n")
    with open(os.path.join(a.out, "interior.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "value", "verdict", "reason"])
        w.writerows(interior_rows)
    with open(os.path.join(a.out, "unclear.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["address", "class", "note", "files"])
        w.writerows(unclear)
    cls = collections.Counter(u[1] for u in unclear)
    st = {"referenced_addresses": len(refs), "bare_literals_unclassified": sum(1 for x in bare if x not in refs),
          "objects": len(objs), "runs": len(runs), "run_bytes_init": sum(r["end"] - r["start"] for r in runs if not r["zero"]),
          "run_bytes_bss": sum(r["end"] - r["start"] for r in runs if r["zero"]),
          "members": sum(len(v) for v in members.values()), "string_objects": stats["string_objects"],
          "pointer_words": dict(ptr_count), "interior_pointer_words": stats["interior_pointer_words"], "interior_pointer": stats["interior_pointer"], "interior_number": stats["interior_number"], "interior_unclear": stats["interior_unclear"], "text_like_words_kept_as_numbers": stats["text_like_words"], "text_like_words_classified_further": stats["text_like_words_as_pointers"], "number_words_in_image_range": stats["ambiguous_words"], "lib_immediates_dropped": stats["lib_immediates_dropped_as_coincidence"], "code_extents": stats["code_extents"], "lib_immediates_inside_code_extents_dropped": stats["lib_immediates_inside_code_extents_dropped"], "function_thunk_refs": len(fn_refs), "address_macros_in_runs": n_in,
          "address_macros_not_in_runs": n_out, "lib_shared_addresses": len(lib_shared), "lib_boundaries": len(lib_bounds),
          "unclear_by_class": dict(cls)}
    json.dump(st, open(os.path.join(a.out, "stats.json"), "w"), indent=1)
    with open(os.path.join(a.out, "runs.csv"), "w") as f:
        f.write("name,start,end,section,zero\n")
        for r in runs:
            f.write("%s,0x%x,0x%x,%s,%d\n" % (r["name"], r["start"], r["end"], r["sec"], r["zero"]))
    if new_targets - extra:
        return new_targets - extra
    print(json.dumps(st, indent=1))
    return set()

if __name__ == "__main__":
    main()
