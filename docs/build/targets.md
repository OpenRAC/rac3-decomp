# The programs this repository builds

All addresses here are the PAL version's. The disc is `SCES-52456` (*Ratchet & Clank 3*,
Europe and Australia, English, French, German, Spanish and Italian), kept locally as
`baserom/SCES_524.56.iso` (the July 2004 beta, docs/game/beta-disc.md, as `baserom/TCES_524.56.iso`); `SYSTEM.CNF` reads `BOOT2 = cdrom0:\SCES_524.56;1`,
`VER = 1.00`, `VMODE = PAL`. The image this was done with has SHA-1
`5593eab45eac8814ce4b95fa1c23510fc0a21ebf` (4,464,115,712 bytes).

| Program | Where it comes from | Size | SHA-1 | Entry |
| --- | --- | ---: | --- | --- |
| `frontbin` | `globals/misc/frontbin.elf` of Wrench's unpack (inside the global WAD files) | 2,219,756 | `5a7ff1fe9c73a63c6ce6fe7b5f80cd7cab3aa553` | `0x381250` |
| `boot_elf` | `boot_elf.elf` of Wrench's unpack: `SCES_524.56`'s compressed payload, with ELF headers | 3,534,436 | `e0a4e82e9a363a64db5a555db8c8f927ef58c3d8` | `0x13ADA8` |
| `i5bootn` | `I5BOOTN.ELF` in the disc's root (Wrench: `files/i5bootn.elf`), as it is | 810,640 | `c1166658edad1b6b04b7671af77fff53f2560e71` | `0x800008` |

`tools/targets.py` is the registry: each program's ELF and SHA-1, its code sections ("units"), its
tables, linker script and splat configuration. Every tool takes `--target NAME` (or `all`).

## The disc's executables

- **`SCES_524.56`** (771,648 bytes, SHA-1 `e3a8f37d6033b007a80f63dfbfca9afe24f27a47`), the
  program `SYSTEM.CNF` boots, is a loader linked at `0x800000`. Its `.text` is `i5bootn`'s code
  (5,093 of its 5,110 words are the same; the 17 others are relocations of its `.bss`, which moved
  with the payload's size), and its `.rodata` carries a WAD-compressed image at file offset
  `0x7080` ("WAD", then the compressed size, `0xB53FC`): the main program, 0x35BF54 bytes once
  decompressed, entry `0x13ADA8`. Wrench decompresses it and rebuilds its ELF headers and section
  table: that file is `boot_elf.elf`. It is not built here (it would be `i5bootn`'s code again with
  another payload).
- **`I5BOOTN.ELF`** (`i5bootn`) is the same loader with another payload at `0x7080` (compressed
  `0xBEC4B` bytes, 0x20A194 once decompressed, entry `0x192D18`): the multiplayer program, which
  levels 39-53 run on. Its strings are the network start-up's (`ezNetCnf*`, `ezNetCtl*`, the ISP
  connection messages), and the multiplayer levels call into it: with the decompressed payload's
  first byte at `0x100078`, 2,534 of their 3,274 distinct call targets outside their own code are
  a function start in it, against 238 of the story levels' 5,890 (which call `boot_elf`'s core).
  open-rac-engine (THIRD_PARTY_NOTICES.md) found the same in the running game, where its `$gp` is
  the multiplayer levels' `0x247FC0` ([globals.md](globals.md)).
- `frontbin.elf` is not a disc file: it is in the global WAD files, as on the US disc.

This matches what notes on Ratchet: Deadlocked's PAL version describe for that game (a small
loader at `0x800000` that decompresses the real game to `0x100000`; the menu program and the
level overlays loaded at one shared address): the same engine generation. The Deadlocked notes' byte signature of a
32-byte-block `memcpy` (`00864821 2484ffe0 2528fff0 2529ffe0`) does not occur in any of these
programs.

## Compared with the US programs

The US programs are rac3-uya-decomp's (`SCUS-97353`). Same layout, same section names; what
moved:

| | US | PAL |
| --- | --- | --- |
| `boot_elf` `core.text` (`0x116F80`, 0x264A0 bytes) | | the same bytes but one word (`0x13B3C0`, a relocated `%lo`) |
| `boot_elf` `.vutext`, `core.rdata`, `legal.data`, `mc1.data` | | identical |
| `boot_elf` `.lit` / `.bss` / `.data` | `0x1D5680` / `0x1D9900` / `0x31BE80` | `0x1D5680` (0x40 bytes shorter) / `0x1D9880` / `0x31BE00` |
| `boot_elf` `.text` (the front end) | `0x381180`, 0x71438 bytes | `0x381080`, 0x716F8 bytes |
| `frontbin` `.data`, `.text` | `0x317E80`, `0x37D100` (0x6FCF8 bytes) | `0x31BE00`, `0x381080` (0x71340 bytes) |
| `i5bootn` `.text` | | the same but 17 relocated words |
| `i5bootn` `.rodata` (the payload) | 0xBEFC3 bytes | 0xBF2CB bytes; `.sbss`/`.bss` 0x300 later |

In PAL, `frontbin`'s and `boot_elf`'s front ends both start at `0x381080` (in the US version
`frontbin` was linked at `0x37D100`). `$gp` is `0x1DC8B0` in both versions: `core.text`, which
reaches its small data through `$gp`, is unchanged. (The multiplayer levels have their own `$gp`:
[globals.md](globals.md).)

Function by function (masked comparison, `tools/port_from_us.py`): every function of
`boot_elf`'s core and of `i5bootn` is still there; of the front end, 1,799 of frontbin's 1,867 US
functions and 1,828 of boot_elf's 1,891 are found again; the rest changed, and PAL has code of
its own in their place. [porting.md](../history/porting-from-us.md) has the
details.

## Layout of each program

The build reproduces each file as a straight memory image: every section at its retail file
offset (the linker scripts' `AT(...)`), the gaps zero, the ELF headers and the trailing section
table as raw bytes (`asm/<program>/header.s`, `trailer.s`).

| Program | Code units | Data the linker places around the code |
| --- | --- | --- |
| `frontbin` | `.text` `0x381080`..`0x3F256C` (the file's end) | `.lit`, `.data` (split around the jump tables), `lvl.vtbl`, `lvl.camvtbl`, `lvl.sndvtbl` |
| `boot_elf` | `core.text` `0x116F80`..`0x13D420`, `.text` `0x381080`..`0x3F2778` | `.vutext`, `core.data`, `core.rdata`, `core.lit`, `.lit`, `.data`, the three vtables, `patch.data`, `legal.data`, two `mc1.data` |
| `mp_core` | `core.text` and `.text` | loader metadata, VU microcode, data and ELF tables |
| `i5bootn` | `.text` `0x800000`..`0x804FD8` | `.data`, `.rodata` (its first part, the code's read-only data, comes from the sources) |

## Fixed image header address on PAL

The image loaders in frontbin (00397FE8), boot_elf (003983C8) and mp_core
(00285A68) share one fixed destination, the 16 MiB boundary in EE RAM.
Use [IMAGE_HEADER_ADDRESS](../../include/enums/image_header.h) for those three
loads. This narrow exception to the address rule keeps the address a compile-time
constant. An external object at the same address introduces a relocation and
changes code generation in all three programs.

## PAL multiplayer program

The `mp_core` target builds the program that runs the multiplayer menu and maps. Its
input is the same PAL `baserom/i5bootn.elf` as the loader target. Setup checks the loader,
decompresses its WAD, and uses the same 18-section ELF layout as `boot_elf`. The generated
`baserom/mp_core.elf`, assembly and build products stay local.

```sh
python3 tools/setup_asm.py --target mp_core
python3 tools/build.py --target mp_core --toolchain "$UYA_TOOLCHAIN" --runner "$UYA_RUNNER" \
    --ee29 "$UYA_EE29" --ee296 "$UYA_EE296" --eeas "$UYA_EEAS"
python3 tools/port_verify.py --target mp_core
```

Set the same toolchain variables as for the main executable and level 39.
The Sony 2.96 compiler and 2.10 assembler need a Linux environment or their
platform wrappers. On Windows the complete toolchain can run under WSL.
On PAL, `setup_asm.py --target all` also sets up this target
when the loader is present. The full build includes it once set up.

| Comparison | SHA-1 |
| --- | --- |
| Rebuilt ELF in `build/mp_core/mp_core.bin` | `9ba8c749b45e1c512c3318d8620f389b1d10c595` |
| Loader records reconstructed from that ELF | `ab3b93c1291ec9b844bf22bd52c8907ce2d84eee` |

The [multiplayer sources](../../src/mp_core) are grouped by subsystem. For example,
the [DME client API](../../src/mp_core/dme/api.c) and
[packet handling](../../src/mp_core/dme/packet.c) occupy separate runs of the same
subsystem. The linker places `core.text`
at `0x118E80` and `.text` at `0x27B100`. Their end addresses are `0x19D550` and
`0x2A0A38` (exclusive). The multiplayer source uses C, `ASM_FUNC` and
`LINKER_REMNANT`. `TEXT_FILL` preserves the original linker fill between objects. The
provisional entry list includes linker remnants. The signed and unsigned
conversion helpers, software floating-point code and exception support in
[`src/mp_core/libgcc`](../../src/mp_core/libgcc) share the GCC sources
and license notices described in [the libgcc notes](../../src/libgcc/README.md).
The frame unwinder's 47-entry switch table is built from C and linked into
`core.rdata` by `tools/core_rodata.py`. The `.text` unit's switch tables and other
read-only data are in `.data` (`0x278480`, file `0x17A400`), which with the three
`lvl` vtables after it is the splat data segment `data`, up to `.text`. The same tool
cuts it around each C file's read-only data, so a `.text` switch function can be C
like a core one (`func_00298A18`). Use
`tools/pr_check.py --target mp_core` for local counts and
`tools/port_verify.py --target mp_core` to check placement. The PAL report
(`progress/report.json`) counts `mp_core` as a core program: its rows in
`config/inventory.tsv` come from `tools/inventory.py --program mp_core --write`.
The NTSC-U disc's `I5BOOTN.ELF` carries its own build of the program:
`tools/levels.py --version us dump` writes `baserom/us/mp_core.elf`, `tools/asm_build.py
--version us` builds it, and src/mp_core's C is checked against it and counted in the NTSC-U
report (`progress/us/report.json`), as for the other core programs
([versions.md](versions.md), "The multiplayer program").

When a linker prefix shares a symbol with the following function, inspect
the original call targets and the instruction pairs before splitting it.
Run `python3 tools/split_remnant_prefix.py --target mp_core` for candidates.
The split at 0029AEA8 needs manual inspection because the assembler listing
represents the preceding store as a word directive. Keep the prefix as a
`LINKER_REMNANT` and use `TEXT_FILL` for linker fill, in words. Regenerate
assembly, refresh declarations and compare both hashes after a split.

The [DME transport](../../src/mp_core/dme/api.c) registers handlers with the
four-argument receive signature. The [session update](../../src/mp_core/net/update.c)
handles client updates and the periodic player and world reports.
The [sixteen map relays](../../src/mp_core/net/channels.c) handle channels 0-15.
The [four room callbacks](../../src/mp_core/net/room_callbacks.c) handle channels 16-19.
They share the [network and settings layouts](../../include/structs/mp_net.h).

The dispatcher at `0x152FB8` puts the body pointer in `a3` before calling the relay.
Although the relay does not read the body, the map callback needs that fourth argument.
Channel 9 (`func_00198D98`) also updates the per-slot state time and the host timer.
The host tests exercise the callbacks, room admission, slot updates, player voice
indicators and the motion queue across four sequence cycles, without a server.
The transport unit groups related client, session and polling routines
so that Sony's compiler can see the definitions of its local calls. Keeping
these definitions together reproduces the original branch delay slots.
The queue test exercises DME's allocation and shutdown functions. It simulates
a failure at each of the four allocations and checks the returned status, the
disabled dispatcher and the explicit cleanup of earlier allocations. The test
then registers channel 9 and dispatches 1,024 states plus 1,023 duplicate
messages through `0x00152FB8`, `0x00198D98`, `0x0019AF90` and
`0x0019B478` together. Run `python3 -m unittest discover -s tests -p test_mp_core.py`.

The message handlers at `0x0017FFC8` through `0x00182610` use Sony's 2.96 compiler.
Their registration order is explicit in `func_00182610`. A size-only handler still
has the same four arguments as a handler that consumes a reply. The decompilation
keeps the fourth argument even when the original code simply passes the register
through to the map callback.

### Moving multiplayer sources

The layout has 530 files in 42 subsystem directories. Use
[`src_files.txt`](../../config/mp_core/src_files.txt) for link order and
[`text_parts.txt`](../../config/mp_core/text_parts.txt) for the compiler and flags at
each start. Both tables have one row per file. Files in a directory can be far apart
in the executable. Keep each file inside a single section and a single continuous
run of addresses. The full path below `src/mp_core/` also distinguishes objects
with the same basename, including the separate assembler slices.

Preview a move with the repository root as your working directory.

```sh
python3 tools/move_src.py --dry-run src/mp_core/dme/api.c "$new_path"
python3 tools/move_src.py --check
```

Remove `--dry-run` to perform the move. For several moves or a merge use
`python3 tools/move_src.py --plan moves.tsv`. Give the TSV a header with
`new_path`, `first_file`, `last_file` and `flags_line`. Paths are relative to the root.
The last two columns can be omitted for renames. A range includes both endpoints.
If its members have different flag lines, supply a complete line from one member
and check each affected function under that line before keeping the merge.

The tool updates both tables, source references and
[`unit_aliases.tsv`](../../config/unit_aliases.tsv). The last table associates each
historical unit with a PAL start address in its current source. Progress on both
discs uses those unit names and records the current file in `metadata.source_path`.
Native NTSC-U functions stay in `src/us/mp_core/`. Local compiler overrides,
`divs_nops.txt` and `sq_ra_funcs.txt` are keyed by function. Keep them with the
function when moving files. Use [the identifier procedure](../contributing/names.md)
for a symbol rename.

Review repeated declarations after a merge. Share compatible layouts in
`include/structs/mp_*.h` and preserve distinct data views through the scoped
spellings in `config/names.tsv`. Regenerate the declarations and verify the linked
result. Compiling the functions separately misses jump table placement and changes
to 2.96-ee branch delay slots when the callee moves into the same file.

```sh
python3 tools/split_text.py --target mp_core --refresh
python3 tools/resolve_symbols.py --target mp_core
python3 tools/fakematch.py --write
python3 tools/move_src.py --check
python3 tools/build.py --target all
python3 tools/port_verify.py --target mp_core
python3 tools/pr_check.py --target mp_core
sh tools/carry_us.sh
python3 tests/check_repository.py
python3 -m unittest discover -s tests
```

Use the [toolchain environment](versions.md#machines) and both disc dumps for these
checks. Build the PAL programs in the carry checkout first. The carry reads their
whole-file objects, and a missing object can leave a function in assembly even when
the program matches. Inspect `config/us/map.tsv`, `config/us/built.tsv` and both reports.
For a pure move, match statuses, linked functions and progress measures should stay
the same. The carry computes source hashes from the checked inputs.

## Adding a program

As in the US project ([us/targets.md](../research/us/targets.md), "Adding a target"): an entry in
`tools/targets.py`, a splat configuration, a linker script, then `tools/setup_asm.py` and a
build that prints `MATCH`.
