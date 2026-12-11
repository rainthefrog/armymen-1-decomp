# Army Men (1998): C++ source of the game, rebuilt with Visual C++ 5

This repository holds the game's code as C++ that builds with the compiler the game was made with (Microsoft Visual C++ 5.0,
`CL`/`LINK`, run under Wine on Linux or natively on Windows). Names are placeholders derived from addresses
(`fn_<address>`, `g_<address>`, `field_0x<offset>`) unless the binary gave evidence for a real name; every function carries one
marker comment with the address of the original function it was written from.

**No game data is stored here.** Strings, tables, vtables, static data and resources are read from your own copy of the game
at build time. You need to own the game.

## What you supply

| Input | Check |
|---|---|
| `Armymen.exe` of the GOG release (with `SmackW32.dll` in the same folder) | SHA-256 `0c3ad26468be7d1b597ab698a3e86ba81b6f26542369e0e34e811348dd846caa` (checked by `tools/build/check_exe.py`) |
| the Visual C++ 5.0 CD image `VCPP-5.00.iso` | SHA-256 `3328b827ad403957b6b621bffb9d9619e1407950c52d4663e4c9d0315291a1aa` |
| the DirectX 5 SDK installer `idx5sdk.exe` | SHA-256 `6cde9ba718866e21e8b197b599fc9193a9044b8159af8baddbefec16ae531b51` |
| Wine, Python 3 and `i686-w64-mingw32-gcc` (one stub DLL) | or a Docker image that has them (`AM_BUILD_IMAGE`) |

## Build

```
python3 -I tools/inputs/vc5_iso.py VCPP-5.00.iso vc5          # compiler, linker, CRT/MFC headers and libraries
python3 -I tools/inputs/dx5sdk.py idx5sdk.exe dx5             # DirectX 5 headers and import libraries (dx5/extracted)
tools/build/build.sh --exe /path/to/Armymen.exe --vc5 vc5 --dx5 dx5/extracted [--out build] [--jobs 4]
```

Paths must not contain spaces. Python 3 alone is enough for the two unpack steps; the build script needs Wine (32-bit capable) and
`i686-w64-mingw32-gcc`, either installed or in a Docker image named by `AM_BUILD_IMAGE` (for example
`AM_BUILD_IMAGE=myimage tools/build/build.sh ...`; the script runs the compiler in `docker run --network none`, mounting the VC5 tree,
the DirectX tree, your game folder, the output folder and `tools/`; the image's entrypoint is overridden). The unpack commands above
write `vc5` and `dx5` into the current folder; run them from the repository root as shown, or elsewhere and pass those paths to
`--vc5`/`--dx5` (they are not ignored by git). The build takes a few minutes. The script

1. checks the exe's checksum,
2. extracts from the exe what the sources refer to by address: the data sections as C definitions (`tools/extract/gen_globals.py`, driven by
   the offset tables in `tools/data`), the static-initialiser list, the resources (`extract_res.py`) and the library data aliases,
3. compiles every `src/**/*.cpp` with `CL /MT /O2` and links with the original's CRT/MFC libraries, the DirectX 5 import libraries
   and an import library made from your `SmackW32.dll`; calls that the sources make by address are bound by link-time thunks
   (`tools/extract/thunks.py`, table `tools/data/thunk_map.json`),
4. prints a summary (0 compile errors, 0 unresolved symbols, `armymen_vc5.exe` written).

While it links, `LNK2001 unresolved external symbol _am_fn_0x...` lines scroll by: the first link passes are expected to fail and
each one feeds the thunk list for the next (`thunks 712; ...`). Only the last line counts; it must read
`compile errors 0, link errors 0, unresolved symbols 0, exe written True`.

The result is `build/armymen_vc5.exe`; copy it into your game folder (next to `SmackW32.dll`, `MFC42.DLL` and the game's data
folders) and run it from there; it needs the game's files at runtime, as the original does.

## Layout

```
src/game/         the game, one file per original object file, in address order
src/platform/     crash log helper
include/          headers (types, recovered structs, function declarations by address, global data members)
platform/         stdint.h for VC5
tools/data/       offset tables of the binary (addresses, regions, library symbol names); no bytes, no text of the game
tools/extract/    build-time extraction from your exe
tools/build/      build scripts
tools/inputs/     unpackers for the VC5 CD image and the DirectX 5 SDK installer
```

## Status

Functions with an address marker in `src/`: 3033. Build result: see `tools/build/summary.py` output (0 compile errors, 0 unresolved symbols).

## How the names and code were made

The code was written from the behaviour of the binary and observation of the running game; names are accepted only with evidence from
the binary (a string, an import, a constant, a runtime class name, a call pattern). Where there is none, a placeholder stays. No
source code of the game was used.

## License

MIT (see `LICENSE`). The license covers the files in this repository only; the game and its data belong to their owners.
