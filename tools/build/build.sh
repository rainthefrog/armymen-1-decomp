#!/bin/sh
# Build the game from this source tree with Visual C++ 5 (CL/LINK under Wine) and your own Armymen.exe.
#   tools/build/build.sh --exe PATH/Armymen.exe --vc5 DIR --dx5 DIR [--out build] [--jobs N]
# --vc5: the VC5 CD unpacked (tools/inputs/vc5_iso.py VCPP-5.00.iso DIR); --dx5: the DirectX 5 SDK unpacked (tools/inputs/dx5sdk.py
# idx5sdk.exe DIR; the folder that has inc/ and lib/). The game folder (Armymen.exe and SmackW32.dll) is the exe's directory.
# AM_BUILD_IMAGE=<docker image with wine and i686-w64-mingw32-gcc>: run the compiler and linker in a container.
set -eu
HERE=$(cd "$(dirname "$0")" && pwd); REPO=$(cd "$HERE/../.." && pwd); T=$REPO/tools
EXE=; VC5=; DX5=; OUT=$REPO/build; JOBS=4
while [ $# -gt 0 ]; do case "$1" in
  --exe) EXE=$2; shift 2;; --vc5) VC5=$2; shift 2;; --dx5) DX5=$2; shift 2;; --out) OUT=$2; shift 2;; --jobs) JOBS=$2; shift 2;;
  *) echo "unknown $1" >&2; exit 2;; esac; done
[ -f "$EXE" ] && [ -d "$VC5" ] && [ -d "$DX5" ] || { sed -n 2,6p "$0" >&2; exit 2; }
abs() { (cd "$1" && pwd); }
EXE=$(abs "$(dirname "$EXE")")/$(basename "$EXE"); GAME=$(dirname "$EXE"); VC5=$(abs "$VC5"); DX5=$(abs "$DX5")
mkdir -p "$OUT"; B=$(abs "$OUT")
python3 -I "$T/build/check_exe.py" "$EXE"
rm -rf "$B/tree" "$B/gen" "$B/platform" "$B/lib" "$B/log"; mkdir -p "$B/gen" "$B/tree" "$B/platform"
python3 -I "$T/extract/extract_res.py" "$EXE" "$B/armymen.res"
python3 -I "$T/extract/gen_globals.py" --exe "$EXE" --out "$B/gen" > "$B/gen/stats.txt"
python3 -I "$T/extract/gen_startup.py" --exe "$EXE" --out "$B/gen" >> "$B/gen/stats.txt"
python3 -I "$T/extract/libsyms.py" --map "$T/data/libdata_map.csv" --out "$B/gen/am_libsyms.obj" >> "$B/gen/stats.txt"
cp -r "$REPO/src" "$REPO/include" "$B/tree/"
cp "$B/gen/am_data.h" "$B/tree/include/"; cp "$B/gen/am_data.cpp" "$B/gen/am_startup.cpp" "$B/tree/src/"; cp "$B/gen/am_libsyms.obj" "$B/tree/"
cp "$REPO/platform/stdint.h" "$B/platform/"; cp "$T/data/thunk_map.json" "$B/"
if [ -n "${AM_BUILD_IMAGE:-}" ]; then
  chown -R 1000:1000 "$B" 2>/dev/null || true
  run() { docker run --rm --network none --memory 12g -e WINEDEBUG=-all -v "$VC5:/vc:ro" -v "$DX5:/dx:ro" -v "$GAME:/game:ro" -v "$B:/w" -v "$T:/t:ro" \
      -e AM_VC=/vc -e AM_DX=/dx -e AM_GAME=/game -e AM_W=/w -e AM_T=/t --entrypoint sh "$AM_BUILD_IMAGE" /t/build/inner.sh "$@"; }
else
  run() { AM_VC=$VC5 AM_DX=$DX5 AM_GAME=$GAME AM_W=$B AM_T=$T sh "$T/build/inner.sh" "$@"; }
fi
run compile "$JOBS"
run smacklib; run link 1
for n in 2 3 4; do run thunks; run link $n; done
python3 -I "$T/build/summary.py" "$B"
