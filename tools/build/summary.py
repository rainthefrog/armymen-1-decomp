#!/usr/bin/env python3
"""Summarise a build directory: compile errors, unresolved link symbols, exe written.  usage: summary.py BUILD_DIR"""
import glob
import os
import re
import sys

b = sys.argv[1]
cl = open(os.path.join(b, "log", "cl.all.log"), errors="replace").read()
errs = len(re.findall(r"error C\d+", cl))
objs = len(glob.glob(os.path.join(b, "obj", "*.obj")))
files = len(open(os.path.join(b, "log", "files.txt")).read().split())
links = sorted(glob.glob(os.path.join(b, "log", "link.[0-9].log")))
last = open(links[-1], errors="replace").read() if links else ""
unres = len(set(re.findall(r"unresolved external symbol (.*)", last)))
lerr = len(re.findall(r"error LNK\d+", last))
exe = os.path.exists(os.path.join(b, "armymen_vc5.exe"))
print("sources %d, objects %d, compile errors %d, link errors %d, unresolved symbols %d, exe written %s"
      % (files, objs, errs, lerr, unres, exe))
sys.exit(0 if exe and not errs and not unres and objs >= files else 1)
