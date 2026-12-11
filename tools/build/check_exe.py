#!/usr/bin/env python3
"""Check that a file is a supported Armymen.exe (SHA-256).  usage: check_exe.py EXE"""
import hashlib
import sys

SUPPORTED = {
    "0c3ad26468be7d1b597ab698a3e86ba81b6f26542369e0e34e811348dd846caa": "the GOG release",
    "87b600d78652fda5e596daf8460d8891ab74a57a7ddc95a872cb864e20a6e134": "the original CD (1998)",
}

h = hashlib.sha256(open(sys.argv[1], "rb").read()).hexdigest()
if h not in SUPPORTED:
    sys.exit("%s: sha256 %s is not a supported Armymen.exe (%s)" % (sys.argv[1], h, "; ".join(v + " " + k for k, v in SUPPORTED.items())))
print("exe ok", h, SUPPORTED[h])
