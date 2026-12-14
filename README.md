# Army Men (1998): C++ source of the game, rebuilt with Visual C++ 5

This repository holds the game's code as C++ that builds with the compiler the game was made with (Microsoft Visual C++ 5.0,
`CL`/`LINK`, run under Wine on Linux or natively on Windows). Names are placeholders derived from addresses
(`fn_<address>`, `g_<address>`, `field_0x<offset>`) unless the binary gave evidence for a real name; every function carries one
marker comment with the address of the original function it was written from.

**No game data is stored here.** Strings, tables, vtables, static data and resources are read from your own copy of the game
at build time. You need to own the game.

## Where to put your files

Create the folder `orig/` in the repository root (it is ignored by git; nothing in it is ever committed or copied into an image) and
put your own originals there under these names:

| File in `orig/` | What it is | Used for |
|---|---|---|
| `setup_army_men_2.0.0.6.exe` | the GOG installer | game source A: `Armymen.exe` and `SmackW32.dll` (read with `innoextract`) |
| `ARMYMEN.iso` | the original game CD image | game source B: `Armymen.exe` and `SMACKW32.DLL` (read with `7z` or `bsdtar`) |
| `VCPP-5.00.iso` | the Visual C++ 5.0 CD image (SHA-256 `3328b827ad403957b6b621bffb9d9619e1407950c52d4663e4c9d0315291a1aa`) | compiler, linker, CRT/MFC headers and libraries |
| `idx5sdk.exe` | the DirectX 5 SDK installer (SHA-256 `6cde9ba718866e21e8b197b599fc9193a9044b8159af8baddbefec16ae531b51`) | DirectX 5 headers and import libraries |

You need one of the two game files (the GOG installer wins if both are present; `--game iso` selects the CD) plus the last two.
`tools/build/check_exe.py` checks the `Armymen.exe` it gets: the GOG one (SHA-256
`0c3ad26468be7d1b597ab698a3e86ba81b6f26542369e0e34e811348dd846caa`) and the CD one
(`87b600d78652fda5e596daf8460d8891ab74a57a7ddc95a872cb864e20a6e134`) are accepted. The two differ in six bytes: the GOG exe has the
disc check bypassed (two conditional jumps at 0x44f862 and 0x463049), the CD exe still has it. The build reads the data of the
exe at build time, and the sources are the same for both.

## Build in Docker (nothing to install but Docker)

```
docker build -t armymen-build .
docker run --rm -v "$PWD":/repo:ro -v "$PWD/orig":/orig:ro -v "$PWD/build":/out armymen-build
```

The image holds Wine, innoextract, 7-Zip, Python 3 and a mingw stub compiler; your originals are mounted at run time and never copied
into the image. The container unpacks the originals into `build/orig_unpacked/`, builds, and leaves `build/work/armymen_vc5.exe`
(add `--game iso` after the image name to build from the CD image, `--jobs N` for more compile jobs). Files in `build/` are owned
by root when Docker runs as root.

Without Docker (Linux with Wine, Python 3, `innoextract` or `7z`, and `i686-w64-mingw32-gcc`):
`python3 -I tools/build/build_from_orig.py` does the same on the host.

## What you supply, step by step

| Input | Check |
|---|---|
| `Armymen.exe` of the GOG release or of the original CD (with `SmackW32.dll` in the same folder) | SHA-256 as above (`tools/build/check_exe.py`) |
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
src/game/         the game, one file per original object file (tools/data/link_order.txt has their address order)
include/          headers (types, recovered structs, function declarations by address, global data members, stdint.h for VC5)
tools/data/       offset tables of the binary (addresses, regions, library symbol names); no bytes, no text of the game
tools/extract/    build-time extraction from your exe
tools/build/      build scripts (build_from_orig.py unpacks orig/ and calls build.sh)
tools/inputs/     unpackers for the VC5 CD image and the DirectX 5 SDK installer
```

## Status

Functions with an address marker in `src/`: 3034. Build result: see `tools/build/summary.py` output (0 compile errors, 0 unresolved symbols).

## How this was made: AI-assisted

This code was produced with AI, directed and reviewed by a person. The exe was decompiled to pseudocode with Ghidra; AI turned
that into C++ and proposed names, which were kept only with evidence from the binary (otherwise a placeholder stays). Functions
were then checked against the original by running both and comparing results, and the code builds with Visual C++ 5, the
compiler the game was originally made with. No original source code of the game was used. Paths the test runs never reach may
still differ from the original.

## License

MIT (see `LICENSE`). The license covers the files in this repository only; the game and its data belong to their owners.
