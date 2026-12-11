#!/usr/bin/env python3
"""Check that a file is the supported Armymen.exe (SHA-256).  usage: check_exe.py EXE"""
import hashlib
import sys

EXPECTED = "0c3ad26468be7d1b597ab698a3e86ba81b6f26542369e0e34e811348dd846caa"

h = hashlib.sha256(open(sys.argv[1], "rb").read()).hexdigest()
if h != EXPECTED:
    sys.exit("%s: sha256 %s, expected %s (the GOG release of Armymen.exe)" % (sys.argv[1], h, EXPECTED))
print("exe ok", h)
