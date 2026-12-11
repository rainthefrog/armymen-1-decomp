#!/usr/bin/env python3
"""
Build the game from your own originals in orig/ (nothing is downloaded, nothing from orig/ is committed).

    python3 -I tools/build/build_from_orig.py [--orig orig] [--out build] [--game gog|iso] [--jobs 4]

Looks in --orig for
  setup_army_men_2.0.0.6.exe   GOG installer          (needs innoextract)   -> Armymen.exe, SmackW32.dll
  ARMYMEN.iso                  original CD image      (needs 7z or bsdtar)  -> Armymen.exe, SmackW32.dll
  VCPP-5.00.iso                Visual C++ 5.0 CD      (unpacked in Python)  -> compiler, linker, CRT/MFC
  idx5sdk.exe                  DirectX 5 SDK          (unpacked in Python)  -> headers, import libraries
If both game sources are present the GOG one is used unless --game iso is given. The exe's SHA-256 must be in the supported
list of tools/build/check_exe.py. Unpacked files go to OUT/orig_unpacked/; the build itself is tools/build/build.sh.
"""
import argparse
import glob
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))

GOG = "setup_army_men_2.0.0.6.exe"
ISO = "ARMYMEN.iso"
VC5 = "VCPP-5.00.iso"
DX5 = "idx5sdk.exe"
GAME_FILES = ("Armymen.exe", "SmackW32.dll")


def find(orig, name):
    """Case-insensitive lookup of NAME directly in ORIG."""
    for f in os.listdir(orig):
        if f.lower() == name.lower() and os.path.isfile(os.path.join(orig, f)):
            return os.path.join(orig, f)
    return None


def run(cmd):
    print("+", " ".join(cmd), flush=True)
    subprocess.check_call(cmd)


def unpack_gog(setup, dest):
    if not shutil.which("innoextract"):
        sys.exit("innoextract is needed to unpack the GOG installer (apt install innoextract), or use the CD image")
    run(["innoextract", "-s", "-d", dest] + sum((["-I", "app/" + f] for f in GAME_FILES), []) + [setup])
    return os.path.join(dest, "app")


def unpack_iso(iso, dest):
    if shutil.which("7z") or shutil.which("7zz") or shutil.which("7za"):
        exe = shutil.which("7z") or shutil.which("7zz") or shutil.which("7za")
        run([exe, "x", "-y", "-o" + dest, iso, "Armymen.exe", "SMACKW32.DLL"])  # 7z matches names case-sensitively
    elif shutil.which("bsdtar"):
        run(["bsdtar", "-xf", iso, "-C", dest, "Armymen.exe", "SMACKW32.DLL"])
    else:
        sys.exit("7z (p7zip) or bsdtar is needed to read the CD image")
    return dest


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--orig", default=os.environ.get("AM_ORIG", os.path.join(REPO, "orig")))
    ap.add_argument("--out", default=os.environ.get("AM_OUT", os.path.join(REPO, "build")))
    ap.add_argument("--game", choices=("gog", "iso"))
    ap.add_argument("--jobs", default="4")
    a = ap.parse_args()
    orig, out = os.path.abspath(a.orig), os.path.abspath(a.out)
    if not os.path.isdir(orig):
        sys.exit("%s: no such folder; put your originals there (see README)" % orig)

    gog, iso, vc5_iso, dx5_exe = (find(orig, n) for n in (GOG, ISO, VC5, DX5))
    print("found: " + ", ".join("%s=%s" % (n, "yes" if p else "NO") for n, p in
                                ((GOG, gog), (ISO, iso), (VC5, vc5_iso), (DX5, dx5_exe))))
    missing = [n for n, p in ((VC5, vc5_iso), (DX5, dx5_exe)) if not p]
    if missing:
        sys.exit("missing in %s: %s" % (orig, ", ".join(missing)))
    src = a.game or ("gog" if gog else "iso" if iso else None)
    if src is None or (src == "gog" and not gog) or (src == "iso" and not iso):
        sys.exit("need %s (GOG) or %s (original CD) in %s" % (GOG, ISO, orig))

    un = os.path.join(out, "orig_unpacked")
    game = os.path.join(un, "game_" + src)
    have = os.listdir(os.path.join(game, "app" if src == "gog" else "")) if os.path.isdir(game) else []
    if not all(f.lower() in [h.lower() for h in have] for f in GAME_FILES):
        shutil.rmtree(game, ignore_errors=True)
        os.makedirs(game)
        (unpack_gog if src == "gog" else unpack_iso)(gog if src == "gog" else iso, game)
    gamedir = os.path.join(game, "app") if src == "gog" else game
    # file names differ in case between sources (SMACKW32.DLL on the CD); normalise
    for f in os.listdir(gamedir):
        for want in GAME_FILES:
            if f.lower() == want.lower() and f != want:
                os.rename(os.path.join(gamedir, f), os.path.join(gamedir, want))
    exe = os.path.join(gamedir, "Armymen.exe")
    run([sys.executable, "-I", os.path.join(HERE, "check_exe.py"), exe])

    vc5 = os.path.join(un, "vc5")
    if not os.path.isfile(os.path.join(vc5, "DEVSTUDIO", "VC", "MFC", "INCLUDE", "AFXWIN.H")):
        run([sys.executable, "-I", os.path.join(REPO, "tools", "inputs", "vc5_iso.py"), vc5_iso, vc5])
    dx5 = os.path.join(un, "dx5")
    if not os.path.isfile(os.path.join(dx5, "extracted", "inc", "ddraw.h")):
        run([sys.executable, "-I", os.path.join(REPO, "tools", "inputs", "dx5sdk.py"), dx5_exe, dx5])

    env = dict(os.environ)
    env.pop("AM_BUILD_IMAGE", None)  # already inside the build environment (Docker image or your own Wine)
    run_cmd = ["sh", os.path.join(HERE, "build.sh"), "--exe", exe, "--vc5", vc5, "--dx5", os.path.join(dx5, "extracted"),
               "--out", os.path.join(out, "work"), "--jobs", a.jobs]
    print("+", " ".join(run_cmd), flush=True)
    sys.exit(subprocess.call(run_cmd, env=env))


if __name__ == "__main__":
    main()
