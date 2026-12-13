#!/bin/sh
# Compile or link inside the build environment (Wine with the VC5 tools, mingw for one stub DLL).
# Called by build.sh.   usage: inner.sh compile [jobs] | smacklib | thunks | link N
# Environment: AM_VC (unpacked VC5 CD tree), AM_DX (DirectX 5 SDK extracted/), AM_GAME (game folder), AM_W (build dir),
# AM_T (the repository's tools/ directory); paths without spaces.
set -u
: "${AM_VC:?}" "${AM_DX:?}" "${AM_GAME:?}" "${AM_W:?}" "${AM_T:?}"
export WINEDEBUG=-all
wp() { printf 'Z:%s' "$(printf '%s' "$1" | sed 's|/|\\|g')"; }
VC=$(wp "$AM_VC/DEVSTUDIO/VC")
export WINEPATH="$(wp "$AM_W/stub");$VC\\BIN;$(wp "$AM_VC/DEVSTUDIO/SHAREDIDE/BIN")"
export INCLUDE="$(wp "$AM_W/tree/include");$(wp "$AM_DX/inc");$VC\\INCLUDE;$VC\\MFC\\INCLUDE"
export LIB="$(wp "$AM_W/lib");$(wp "$AM_DX/lib");$VC\\LIB;$VC\\MFC\\LIB"
export TMP=${TMP:-/tmp}
quiet() { grep -v "XDG_RUNTIME_DIR\|starting debugger"; }
stub() {
  [ -f "$AM_W/stub/MSDIS100.DLL" ] || { mkdir -p "$AM_W/stub"
    i686-w64-mingw32-gcc -shared -o "$AM_W/stub/MSDIS100.DLL" "$AM_T/extract/stubs/msdis_stub.c" "$AM_T/extract/stubs/msdis_stub.def" -Wl,--enable-stdcall-fixup; }
}
case "$1" in
compile)
  JOBS=${2:-4}
  # AM_FILELIST=<file of tree-relative .cpp paths>: compile only those (the objects of the others stay: an incremental build);
  # without it every source is compiled from an empty obj/. JOBS compiler processes run at once, each taking small batches.
  mkdir -p "$AM_W/obj" "$AM_W/log"; rm -f "$AM_W"/log/cl.*.log "$AM_W"/log/batch.*
  cd "$AM_W/obj"
  wineboot -i >/dev/null 2>&1 || true
  [ -n "${AM_FILELIST:-}" ] || rm -f "$AM_W"/obj/*.obj
  (cd "$AM_W/tree" && ls src/*/*.cpp src/*.cpp 2>/dev/null) | sort > "$AM_W/log/files.txt"
  LIST=${AM_FILELIST:-$AM_W/log/files.txt}
  N=$(wc -l < "$LIST"); PER=$(( (N + JOBS * 4 - 1) / (JOBS * 4) )); [ "$PER" -ge 1 ] || PER=1   # about 4 batches per process: the slow files do not pile up
  [ "$N" -gt 0 ] && split -l "$PER" -d -a 3 "$LIST" "$AM_W/log/batch."
  export AM_W AM_VC
  ls "$AM_W"/log/batch.* 2>/dev/null | xargs -r -P "$JOBS" -I{} sh -c '
    b=$(basename {}); cd "$AM_W/obj"
    files=$(sed "s|^|Z:$AM_W/tree/|; s|/|\\\\|g" {} | tr "\n" " ")
    wine "$AM_VC/DEVSTUDIO/VC/BIN/CL.EXE" /nologo /c /MT /O2 /Gy /TP /DCINTERFACE /DNDEBUG $files > "$AM_W/log/cl.$b.log" 2>&1 || true'
  cat "$AM_W"/log/cl.*.log 2>/dev/null | quiet > "$AM_W/log/cl.all.log"
  echo "objects: $(ls "$AM_W"/obj/*.obj 2>/dev/null | wc -l) of $(wc -l < "$AM_W/log/files.txt")" ;;
smacklib)
  stub
  mkdir -p "$AM_W/lib"; cd "$AM_W/lib"
  { echo "LIBRARY SmackW32"; echo "EXPORTS"; objdump -p "$AM_GAME/SmackW32.dll" | sed -n "/Ordinal\/Name Pointer/,/^\$/p" | grep -o "_[A-Za-z0-9_]*@[0-9]*"; } > smackw32.def
  wine "$AM_VC/DEVSTUDIO/VC/BIN/LIB.EXE" /nologo /machine:ix86 /def:smackw32.def /out:smackw32.lib 2>&1 | quiet
  ls -la smackw32.lib ;;
thunks)
  python3 -I "$AM_T/extract/thunks.py" make --map "$AM_W/thunk_map.json" --obj "$AM_W/obj" --link $(ls "$AM_W"/log/link.[0-9].log) --out "$AM_W/obj/thunks.obj" ;;
link)
  stub
  N=${2:-1}
  cd "$AM_W/obj"
  RES=; [ -f "$AM_W/armymen.res" ] && RES=$(wp "$AM_W/armymen.res")
  if [ "$N" = 1 ]; then [ -n "${AM_KEEP_THUNKS:-}" ] || rm -f "$AM_W/obj/thunks.obj"; rm -f "$AM_W"/log/link.[0-9].log "$AM_W/armymen_vc5.exe"; cp "$AM_W/tree/am_libsyms.obj" "$AM_W/obj/" 2>/dev/null; fi
  # link order: tools/data/link_order.txt (the former address order of the source files), then any object not listed
  { sed 's|$|.obj|' "$AM_T/data/link_order.txt" | while read -r o; do [ -f "$o" ] && echo "$o"; done; ls *.obj; } | awk '!seen[$0]++' \
    | sed "s|^|Z:$AM_W/obj/|; s|/|\\\\|g" > "$AM_W/log/objs.rsp"
  wine "$AM_VC/DEVSTUDIO/VC/BIN/LINK.EXE" /nologo /subsystem:windows /machine:ix86 /out:"$(wp "$AM_W/armymen_vc5.exe")" /map:"$(wp "$AM_W/log/link.map")" \
    @"$(wp "$AM_W/log/objs.rsp")" $RES nafxcw.lib libcmt.lib ctl3d32s.lib smackw32.lib ddraw.lib dsound.lib dinput.lib dplayx.lib dxguid.lib \
    kernel32.lib user32.lib gdi32.lib winmm.lib advapi32.lib shell32.lib comdlg32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib winspool.lib wsock32.lib version.lib 2>&1 | quiet > "$AM_W/log/link.$N.log"
  cp "$AM_W/log/link.$N.log" "$AM_W/log/link.log"; tail -3 "$AM_W/log/link.log" ;;
esac
