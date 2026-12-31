# RIPterm 1.54: byte-identical rebuild

`python3 build.py` deletes `build/`, extracts fresh reference copies from the (read-only) `RIPterm.zip` archive, builds `RIPTERM.EXE` and `DIALCONV.EXE` from `src/` and compares each with `cmp -s` and SHA-256. Results land in `build/out/`. Naming programs (`build.py RIPTERM`) builds only those. Needs `dosbox-staging`, Python 3 (standard library only).

[BUILD.BAT](BUILD.BAT) runs the DOS compilers, assemblers and linkers.
To run that batch in DOSBox Staging, including the host steps between passes,
use `python3 tools/dosbuild.py all`. It checks sizes and SHA-256 hashes
and puts the results in `work/dosbuild/PACKED/`. Use `python3 build.py` for a fresh archive comparison.

| Program | Size | Built from | Tools |
|---|---:|---|---|
| RIPTERM.EXE | 451,376 | `src/ripterm/` (286 modules, `MODULES.TXT`) | Borland C++ 3.1, TASM, BGIOBJ, TLIB, TLINK 5.1 with overlays |
| DIALCONV.EXE | 15,876 | `src/DIALCONV.C`, `src/pklite/STUB112.ASM` | Borland C++ 3.1, `tools/pklite.py` |

No program is patched after linking. The build does not read the reference copies except to compare.

## Running BUILD.BAT by hand

1. Run `python3 tools/dosbuild.py prepare` on the host. This replaces
   `work/dosbuild/` with a DOS work disk. It stages the batch, CP437 and CRLF
   `DIALCONV.C`, and writes `RIP\RIPCC.BAT` from [MODULES.TXT](src/ripterm/MODULES.TXT).
   Each RIPterm source gets a unique DOS filename listed in `RIP\FILES.TXT`.
2. Mount the work disk as C: and the Borland C++ 3.1 kit
   (`toolchain/bc31/`, with BIN, INCLUDE and LIB) as T:. From the root of C:
   run `BUILD ALL`. Use uppercase targets. Individual targets are
   `BUILD DIALCONV`, `BUILD RIPTERM` and `BUILD RIPLINK`.
3. After `ALL` or `RIPTERM`, exit DOS, run `python3 tools/dosbuild.py join`
   on the host and remount the disks. Run `BUILD RIPLINK` to convert the BGI
   driver, build RIPLIB and link the overlays. For the release timestamp,
   set the emulator date to 07/15/1993 before this link.
4. `BUILD DIALCONV` and `BUILD ALL` leave the unpacked `DIALCONV.EXE` in `C:\`.
   Run `python3 tools/dosbuild.py pack` on the host for the packed copy in
   `work/dosbuild/PACKED/`. `RIPTERM.EXE` is in `C:\`.

Both workflows use host Python for two operations. For byte-exact verification, [build.py](build.py) uses
[omfjoin.py](tools/omfjoin.py) through [ripterm.py](tools/ripterm.py)
to combine per-function objects before TLIB and TLINK. It packs DIALCONV
with [pklite.py](tools/pklite.py) and the assembled startup stub. The automated batch run uses the
DOSBox configuration in [bc.py](tools/bc.py).

## What the sources are, and are not

These are reconstructions, not the authors' lost files.

**RIPTERM**

The 286 DOS modules follow the link order in [MODULES.TXT](src/ripterm/MODULES.TXT).
They include 55 root modules, 103 library members, the final planar display module
and 127 overlays. The 1,219 C routines account for 279,854 bytes of code.
The 27 symbolic TASM routines account for 11,315 bytes. Including 124 C and
two TASM data files, the build compiles 1,343 C files and assembles 29 TASM files.

Start with [main](src/ripterm/RIPTERM/MAIN.C) and the
[terminal loop](src/ripterm/TERMINAL/TERMINAL.C). The
[RIPscrip dispatcher](src/ripterm/RIPSCRIP/RIPCMD.ASM) follows the command
table in [TERMVARS](src/ripterm/TERMVARS/DATA.C). Other entry points include
[phone dialing](src/ripterm/DIAL/DIAL.ASM), [help links](src/ripterm/HELP/HELPLINE.C)
and the [DOS swapper](src/ripterm/SWAP/SWAPSTUB.ASM).

Names describe observed roles. Types and ownership of shared storage are inferred.
Some names refer to adjacent parts of one record or the two words of a far pointer.
[RIPTYPES.H](src/ripterm/RIPTYPES.H) describes the packed 56-byte dialog
buttons. Each named caption, picture or edit-buffer pointer has its own
linker symbol. A declaration between pointers can therefore finish one
control and start the next. Its right-hand comment names the new control.
The declarations and casts use the Borland large memory model.

Across the 124 DATA.C files, 191 raw arrays became dialog records, six
became menu layouts, 36 became other records or tables and 63 became text
or control strings. The remaining 15 arrays in
[ARTWORK](src/ripterm/ARTWORK/DATA.C) hold 13 planar BGI images, two split
across adjacent symbols. [KEYMAP](src/ripterm/KEYMAP/DATA.C) also separates
ASCII, BIOS scan code and modifiers in the keyboard table.

Each function has its own source file. A manifest entry gives the DOS filename
and the full entry name. Consecutive `public` lines form one ordered list.
Small empty definitions give BCC a local call target while compiling a single
function. The object joiner keeps the requested body, resolves those calls
within its module and uses the data objects' public names for DGROUP fixups.
The 16 private overlay routines have no public stub entry.

Borland supplies CL, GRAPHICS, OVERLAY, EMU and MATHL. BGIOBJ creates
`EGAVGA.OBJ` from the graphics driver. The program's own display code uses
`EGABLIT.OBJ`. TLINK stores the link date, so the build sets it to 07/15/1993.
The two short jumps in `HelpLine` use `__emit__(235, 0)` for an I/O delay.

**DIALCONV**

PKLITE 1.12 itself was not available. `tools/pklite.py` reimplements it and
`src/pklite/STUB112.ASM` is its start-up code. The memory size formula was
fitted to this one file.

## Reference tables (`RECON/`)

Run `python3 RECON/lint.py` for the source checks, including the
planar image sizes and raw hex tables. After building
RIPterm, add `--map` to validate the linked segment sizes, stub placement,
public code addresses and data offsets against `build/ripterm/link/RIPTERM.MAP`.

| Table | Contents |
|---|---|
| [SYMBOLS.TSV](RECON/SYMBOLS.TSV) | Historical identifiers, current names and source paths for 1,246 functions, eight additional assembly entries and 4,015 data symbols. Code offsets are relative to the module. Data offsets are relative to DGROUP. |
| [GLOSSARY.TSV](RECON/GLOSSARY.TSV) | Subsystem terminology and related entry points. |
| [LAYOUT.TSV](RECON/LAYOUT.TSV) | Link order, module attributes, segment starts, stub starts, code sizes and source counts. Overlay starts refer to the map's `:OVY` rows. |
| [SHAPE.TSV](RECON/SHAPE.TSV) | Function boundaries, language, visibility, overlay declaration order and manifest switches. Only C compilation uses the BCC switches. |

## Folders

`src/` sources (`src/ripterm/`, `src/DIALCONV.C`, `src/pklite/`); `tools/` build tools (`dosbuild bc pklite ripterm omf omfjoin qb45`) and analysis tools (`tools/rip/`). The historical `tools/rip/export.py` emits the older address-based tree. Running it over the maintained sources would overwrite the naming work.
The verification build does not use `work/` or the reference tables.

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
