# Instructions for agents

This file is for AI agents (Claude, Codex or others) working in this repository. Read it
completely before changing anything; then read README.md, CONTRIBUTING.md,
docs/build/build-fidelity.md and the wiki pages in `docs/wiki/` (Setup, Workflow, Matching-Patterns,
Pull-Requests), plus docs/contributing/LESSONS.md (the rules agents keep rediscovering). The repository follows the structure of rac1-decomp and rac2-decomp, the other
OpenRAC decompilations, and of rac3-uya-decomp (the US version), which it started from: keep it
that way.

## What this repository is

A matching decompilation of Ratchet & Clank 3 (PS2, PAL, `SCES-52456`): four core programs and
the 49 level programs from the disc, rebuilt from C and assembly until every byte equals retail.

| Program | What it is | SHA-1 of the retail file |
| --- | --- | --- |
| `frontbin` | the front end (menus) | `5a7ff1fe9c73a63c6ce6fe7b5f80cd7cab3aa553` |
| `boot_elf` | the engine core plus a second copy of the front end | `e0a4e82e9a363a64db5a555db8c8f927ef58c3d8` |
| `i5bootn` | a loader that decompresses and starts another program | `c1166658edad1b6b04b7671af77fff53f2560e71` |
| `mp_core` | the multiplayer program carried by `i5bootn` | `9ba8c749b45e1c512c3318d8620f389b1d10c595` |

`tools/targets.py` names every program's files; every tool reads its paths there and takes
`--target frontbin|boot_elf|i5bootn|mp_core` (or `all` where it makes sense), or `--target level_NN` for a
level. The levels ([docs/build/levels.md](docs/build/levels.md)): their code is `src/levels/shared/` (in two
or more levels) and `src/levels/<NN_name>/` (one level), each distinct function once under its
catalogue name `func_LNN_XXXXXXXX`; `config/levels/functions.tsv` lists every place it has. A
level's build tree is made from them under `build/levels/` (`tools/levels.py tree`). Level C keeps the
catalogue keys in its markers and is built into every level that has it (docs/build/levels.md, "C in level code").
In `mp_core` use the recovered or descriptive identifier in C, declarations, assembly markers
and both `localdecomp` comments. Candidates retain address names. In other programs use the generated headers
under `include/names/` for readable C identifiers. Keep address keys in the markers, assembly
and linker tables. Run `tools/names.py header` and `tools/names.py apply` for new names.
Use `tools/names.py rename` for changed names and `tools/rename.py --write` for PAL multiplayer
([names.md](docs/contributing/names.md)). Avoid hand-written aliases. One exception (the maintainer,
2026-11-19): a callee that is C++ `operator new` may be declared under g++'s own name with the address
name as its assembler label, `extern void *__nw(s32, void *) __asm__("func_XXXXXXXX");`, because the
compiler treats a call to `__nw` (or `malloc`) as returning fresh memory, as the original's `new` did. Shared layouts (the
hero, mobys, cameras, the pad, weapon rows, particles) are in `include/structs/`, and the hero's
state numbers in `include/enums/`; `common.h` doesn't include them, so a file includes the ones
it uses, as long as it has no per-function type of the same name (docs/wiki/Matching-Patterns.md).

### Multiplayer source layout

Look for multiplayer code in `src/mp_core/<subsystem>/<file>.c`. Each file covers one
contiguous range in `config/mp_core/src_files.txt` and has one line at the same start
address in `text_parts.txt`. Use the full relative path. Basenames repeat across subsystems.
For a historical PAL address, use the last start at or below it within the same section.
Use `tools/move_src.py` for file moves, `tools/names.py` for C aliases and
`tools/rename.py` for PAL multiplayer identifiers.
Keep shared multiplayer layouts in `include/structs/mp_*.h` and include them where used.

After a move, follow [the multiplayer build checks](docs/build/targets.md#moving-multiplayer-sources).
Preserve the original ByteMatch units on both discs. A single source can own many units.
Test the full binary after changing file boundaries, including the read-only data and loader.

| Path | What it is | Who writes it |
| --- | --- | --- |
| `src/<program>/` | one C file per source file: C, or `INCLUDE_ASM` markers | you (C replacing markers) |
| `config/<program>/src_files.txt` | each program's source files and their start addresses | by hand, rarely |
| `config/unit_aliases.tsv` | current source, PAL start and historical progress unit | `tools/move_src.py` |
| `config/<program>/text_parts.txt` | one flag line per source file (see "Compiler flags") | by hand |
| `config/<program>/symbol_addrs.txt`, `divs_nops.txt`, `sq_ra_funcs.txt` | symbols, and the tables the build reads by function (the levels': `config/levels/divs_nops.txt`, `sq_ra_funcs.txt`, by catalogue name) | by hand / their tools |
| `config/<program>/symbol_addrs_resolved.txt` | addresses of the names no object defines | `tools/resolve_symbols.py` |
| `config/names.tsv` | PAL keys, program, spellings, tier and evidence for each name | by hand, then `tools/names.py header` and `apply`, or `tools/rename.py --write` for PAL MP |
| `include/names/`, `include/bytematch_names.h` | scoped C headers and the separate ByteMatch report index | `tools/names.py header`, `tools/gen_bytematch_names.py` |
| `include/structs/`, `include/enums/` | shared layouts and named numbers, each header citing its source | by hand |
| `config/splat/<program>.yaml` | splat's configuration (`tools/setup_asm.py` runs it) | by hand |
| `include/`, `linker_scripts/` | headers, assembler macros, the hand-kept linker scripts | by hand |
| `config/levels/dnas_blocks.tsv`, `config/us/levels/dnas_blocks.tsv` | the random words of level 39's protected DNAS blocks (docs/build/dnas.md) | `tools/dnas_blocks.py --write` |
| `nonmatching/` | near misses and the US drafts not carried, never linked (`nonmatching/README.md`) | you |
| `src/data/`, `config/data_in_c.tsv`, `progress/data.tsv` | the initialised data, one array per block, without its values (docs/build/data-in-c.md) | `tools/data_in_c.py` |
| `progress/report.json` | the counts per program | `tools/progress.py --write` |
| `objdiff.json` | objdiff's units (stays in the root, where objdiff looks) | `tools/objdiff/gen_objdiff_units.py` |
| `tools/`, `tests/` | build, checks, the local matching editor | by hand |
| `docs/`, `docs/wiki/` | research notes; the wiki's source; `docs/research/us/` is the US project's notes | by hand |
| the retail programs, `asm/`, `build/` | game data, generated assembly, build output | never committed |

## Two versions

The repository also covers the NTSC-U disc (`SCUS-973.53`): docs/build/versions.md. PAL stays the
primary target and every path above is PAL's. A function whose code is the same on both discs
is one C source in `src/`, never a copy; NTSC-U's own C goes in `src/us/` only where its bytes
differ. After any change to `src/` (and before every push):

    TOOLCHAINS=~/Projects/RAC/rac3-toolchains JOBS=32 sh tools/carry_us.sh

Its `tools/c_objects.py` step runs `JOBS` check workers that live for the whole step, about 210 MB
each (peaks of up to 215 MB measured; a separate `tools/check.py` process was about 58 MB): `JOBS=32`
needs about 7 GB of memory for them, the default 16 about 3.4 GB. On a machine with less, lower `JOBS`.

`tools/version_map.py --check` (part of `progress.py --check` and `tests/check_repository.py`)
fails when the versions are out of step. `python3 tools/check.py --version us FILE.c IDENTIFIER`
checks a PAL function on NTSC-U; `--version us --native` checks src/us/ C. The NTSC-U programs
are built from src/'s C and assembly: `python3 tools/asm_build.py --version us --c` (after
`tools/c_objects.py`; carry_us.sh runs both).

## How a function is matched

1. Pick a function with an `INCLUDE_ASM` marker (`python3 tools/todo.py` sorts what is left). If
   `nonmatching/<program>/` has a draft for it (often the US C), start from that.
2. Write C for it with `python3 tools/check.py FILE.c [IDENTIFIER]` (or localdecomp) until it
   compiles to retail's bytes with **its file's** flags.
3. Replace the marker with the C, in place, in the file that owns its address, inside
   `/* localdecomp:start IDENTIFIER */ ... /* localdecomp:end IDENTIFIER */`.
4. `python3 tools/resolve_symbols.py --target <program>`, `python3 tools/progress.py --write`,
   `python3 tests/check_repository.py` and `python3 -m unittest discover -s tests`.
5. The real check: the full build (`python3 tools/build.py --target all`) prints one `MATCH`
   line per program with the SHA-1s above. A function counts only when it links into a program
   that equals retail byte for byte.

If you get close but not exact, put your C in `nonmatching/<program>/func_XXXXXXXX.c` with a row
in `nonmatching/README.md` saying what still differs, and keep the `INCLUDE_ASM` marker.

## Commands

| Command | What it does |
| --- | --- |
| `python3 tools/setup_asm.py --target all` | generates `asm/` from your programs in `baserom/` |
| `python3 tools/build.py --target all -j 8 --toolchain DIR --runner WIBO --ee29 DIR` | the full build, one `MATCH` per program; reuses every object whose inputs did not change (`build/objcache/`, docs/build/incremental.md), `--no-cache` to build all again |
| `python3 tools/check.py FILE.c [IDENTIFIER]` | compiles a snippet with its file's flags and diffs it against retail |
| `python3 tools/check.py FILE.c func_LNN_XXXXXXXX [--target level_MM]` | the same for a level function, at its place in level NN (or MM) |
| `python3 tools/names.py check` | check scoped identifiers, evidence, variants and the generated headers |
| `python3 tools/todo.py [--target NAME]` | the functions still to match, sorted by what they need |
| `python3 tools/idioms.py query func_X` | for each block of the function, the C that gave its shapes in the matched functions (docs/matching/IDIOMS.md; `build` first) |
| `python3 tools/port_verify.py --target NAME` | after a build: every function's bytes against retail |
| `python3 tests/check_repository.py` | source checks of every program, tables, progress, no game data (CI) |
| `python3 -m unittest discover -s tests` | the tools' unit tests (CI) |
| `python3 tools/progress.py [--write\|--check]` | the counts and the report |
| `python3 tools/levels.py dump` | the 49 level programs from your disc into `baserom/levels/` |
| `python3 tools/build_levels.py --setup -P 8 -j 4 ...` | every level's build, one `MATCH` per level (reusing unchanged objects across runs and levels; `--no-cache` to build all again) |
| `python3 tools/dnas_blocks.py --show func_L39_XXXXXXXX` | a function of level 39's DNAS library with its encrypted blocks decrypted (docs/build/dnas.md) |

## Compiler flags: one set per source file

`config/<program>/text_parts.txt` has exactly one line per source file, at the file's first
function (tests check it). There are no per-function flags: a function that matches only with
flags its neighbours do not use is not matched here, even when it was matched that way in the US
project (docs/build/build-fidelity.md). Sony's library code is built with Sony's ee-gcc
2.9-ee-991111 (`@ee29`) in files of its own, because Sony compiled it separately; level 39's
DNAS2 library with Sony's ee-gcc 2.96-ee-001003-1 (`@ee296 @newas -O2 -G0`, tools/ee296.py).
`@eeas` assembles a file with Sony's ee-as 2.10-ee-001003-1 instead of SN's assemblers (in place
of `@newas`/`@ps2as`, with `@ee29` or `@ee296`; tools/eeas.py, `UYA_EEAS`): Sony's library
objects fill a `jal`/`jr` delay slot with the last instruction of an expanded macro where SN's
leave a `nop`.

What may differ inside a file is not a compiler flag: an assembly block (`INCLUDE_ASM`,
`ASM_FUNC`, `LINKER_REMNANT`, `DNAS_KEY_TABLE`) in an `@ps2as` file is assembled with GNU as, because SN's
Ps2EeAs cannot read the assembler macros its `.s` uses
(`tools/build_text.py`, `file_slices`). Nothing compiled is affected.

## Matching rules

- **Plain C.** No inline assembly for ordinary EE instructions, no register pins, no artificial
  barriers, no hand-written `#define` aliases and no hardcoded addresses (except the hardware ones under `volatile`
  below). Exception, last resort only: a function that no plain-C or ordinary FAKEMATCH form can
  close (the stop rule reached) may use register pins (`register T x __asm__("$N")`) and empty
  `__asm__ volatile("")` barriers, each site marked `/* FAKEMATCH: reason */` and listed in
  `config/fakematch.tsv` (`tools/fakematch.py`). When even pins and barriers cannot close it,
  the few instructions that stay wrong may be written as an `__asm__ volatile` block of real
  instructions inside the C function, marked the same way (an asm-body FAKEMATCH); the rest of
  the function stays C. Only when no smaller block can match, the whole function may be a
  file-scope asm body of retail's instructions with symbol names (no hardcoded addresses), with
  one `/* FAKEMATCH: asm body: whole function ... */` header giving the reason and the best C
  version kept above it under `#if 0` (`tools/fakematch.py` skips `#if 0` code). Anything else that matches only with one of these stays a near miss in
  `nonmatching/`. Asm is allowed in six cases only:
  - the size hint `__asm__(".extern X, N");`;
  - **the vector-library helpers in `include/vu0.h`** (`qzero`, `fabs_asm`, `sqrt_asm`,
    `fmax_asm`, `abs_asm`, `plzcw_asm`, `pextlh_asm`, `psraw_asm`, `dist2_asm`): small macros that retail proves were asm in the original (the
    compiler cannot emit the instruction, or retail never schedules it into a delay slot), each
    defined once there with its evidence, and used at all of a file's sites or none
    (docs/wiki/Matching-Patterns.md, "Vector-library asm macros"). A new one needs the same
    evidence;
  - **VU0 code** (since 2026-11-08): the macro-mode/COP2 instructions the compiler cannot emit
    (`lqc2`, `sqc2`, `vadd*`, `vsub*`, `vmul*`, `vmadd*`, `vopmula`/`vopmsub`, `vdiv`, `vsqrt`,
    `vrsqrt`, `qmfc2`/`qmtc2`, `ctc2`/`cfc2`, `vcallms`, ...), written the way Insomniac's source
    plausibly had it: one asm block per VU0 sequence with real operands and clobbers, or shared
    VU0 helpers in a header. Such a block may include the `mfc1`/`mtc1` that moves a float into or
    out of its sequence, as `mat_scale` in `include/vu0.h` does (the maintainer, 2026-11-19);
  - **the assert trap** (since 2026-11-14): `ASSERT(c)` from `include/assert.h`, the game's assert,
    which executes `break 1` when its test fails. Neither compiler can emit that instruction from
    C, and the one compiled function that has it (`func_L39_0067BCA8`) shows the macro's
    `do { } while (0)` around it. Only where retail's compiled code has `break 1` at that place;
  - **the DNAS protection stubs** (since 2026-11-14): `DNAS_BEGIN`, `DNAS_END` and `DNAS_END_ONCE`
    from `include/dnas.h`, around the 112 blocks of level 39's DNAS library that retail stores
    encrypted (docs/build/dnas.md). Each block decrypts to ordinary ee-gcc 2.96 code inside one
    frame, and the stub's flag test, argument loads and call are scheduled like the compiler's
    own, so they are C; only its two address loads (always an adjacent `lui`/`addiu`, an
    assembler `la`) and the `b`, filler words and record between the stub and the block are
    asm. Only in that one header (never copied into a source file), only where retail has the
    stub, with the function's own name and the block's number. The block's random words are
    never written in C: the build takes them from the version's table and encrypts the block on
    the object (`tools/dnas.py`). `DNAS_STRING("text")`, in the same header (allowed by the lead
    maintainer on 2026-11-14 after two independent reviews), is the text retail stores inside
    such a block: a `b` over two zero words, the text and its padding, then a `nop` and the `la`
    of the text's address (all 65 text sites of the 30 blocks with text, on both discs; never
    outside a block). Only between a block's `DNAS_BEGIN` and its `DNAS_END`/`DNAS_END_ONCE`,
    only where the decrypted block has that sequence, with exactly one string literal holding
    retail's text (no concatenated literals, no `%`). Text only, and never outside level 39's
    protected blocks. `DNAS_BYTES(var, bytes...)`, in the same header (the maintainer,
    2026-11-28), is the same envelope around a binary table, its address loaded into `var`: the
    12 DER tables of the two certificate blocks (`func_L39_004B8208`, `func_L39_004BAA78`). The
    same limits, with byte constants (0 to 0xFF) for retail's DER object instead of the literal
    (docs/build/dnas.md, "Binary tables inside a block").
  - **the CPU helpers in `include/cpu.h`** (since 2026-11-15): `CpuSync()`, `CpuSyncP()`,
    `CpuDisableInt()` and `CpuEnableInt()`, for the `sync`, `sync.p`, `di` and `ei` that Sony's
    library code has in compiled functions and the compiler cannot emit (rac1-decomp and
    rac2-decomp use the same helpers). Functions call them and never write the asm themselves,
    only where retail has the instruction. Since 2026-11-19 also `CpuGetGp()`, `CpuGp()` and
    `CpuSwapGp()` for reading and switching `$gp` the three ways retail does, and since
    2026-11-28 `CpuStoreGp()` (a store of `$gp` that may write memory, `func_00125A70`) and
    `CpuLoadGp()`/`CpuSetGp()` (the switch to a gp saved in memory and back, `func_0012ADC8`)
    (the maintainer; issue #67), in Sony's library code only. Since 2026-11-28 also
    `CpuGetCount()`, the `mfc0` of COP0 Count (the cycle counter) that the multiplayer levels'
    `func_L39_0057CEB0` reads twice to time its work (the maintainer).

  Never asm for an ordinary EE instruction, nor asm used to force register allocation, scheduling
  or a delay slot.
- **`volatile`** only where it describes the memory: hardware registers and memory written by the
  IOP, DMA or interrupts, on a named declaration (never `*(volatile T *)0xADDR`), with one
  exception (the maintainer, 2026-11-14): the EE hardware registers (`0x1000xxxx`) and the
  scratchpad (`0x70000000`) may be read and written at their literal addresses,
  `*(volatile u32 *)0x10000800`, in level code as in the core, because retail loads those
  addresses as constants (`lui; ori`) and a named extern cannot reproduce that
  (`src/boot_elf/core/`, `func_L01_003F1600`). Any other address stays a named declaration. Never as a
  code-generation barrier on game data or locals. Older notes that say a function "matched with
  volatile" as a barrier are history, not a method to copy.
- **Globals are `extern`.** Never define a variable in `src/`: it creates data that breaks the
  layout. One exception (the maintainer, 2026-11-28): read-only data that retail's object of a level
  file holds between that file's own switch jump tables is defined `const` in the file, with retail's
  values, where the compiler emits it in that order; the level build checks it word for word with the
  tables (docs/build/levels.md, "Read-only data of a level file"). Only where the level's data shows
  it: `D_L01_002BE708` and `D_L01_002BE820`, after `func_L01_002F78B0` in
  src/levels/shared/gameplay/pickups/bolt_coin_spin_init.c.
- **`$gp` differs per program** (`config/gp.tsv`): the multiplayer levels have their own. A
  `$gp`-relative global in code they have is named by its slot, `D_XXXXXXXX_sda`
  (docs/build/globals.md).
- **Handwritten assembly** (`ASM_FUNC`) and linker remnants (`LINKER_REMNANT`) are final source,
  marked only on evidence (VU0 / COP2 code, instructions the compiler never emits), never because a
  function resisted matching. So are level 39's two **DNAS key tables** (`DNAS_KEY_TABLE`:
  `func_L39_004BE388` and `func_L39_00509558`, and their NTSC-U twins), data the catalogue lists as
  functions: key ids and object offsets of Sony's tool and the original link, which no source can
  produce (docs/build/dnas.md, "The key tables"). They are not to be matched; nothing else is
  `DNAS_KEY_TABLE`.
- **A match is the full build saying `MATCH`.** Not a compiled object, not a masked comparison, not
  a model's claim. Report exactly what you ran and what it printed.

## When to stop on a function

Stop when it is not a function (it reads registers it never sets or has no `jr $ra`), when it is
handwritten, when three different wordings compile to the same wrong bytes, or after about ten
compiles without getting closer. Leave the attempt in `nonmatching/` with what differs, and move
on.

## Rules

- **Sources.** Use the retail programs of your own disc, SDK library *binaries*, open-source code
  under its licence, public decompilations and tools, and public hardware documentation. Never use
  Sony's SDK source, samples or headers, or leaked or NDA material, not even as a reference. If a
  function looks like SDK sample code, decode it from the assembly. The beta disc
  (docs/game/beta-disc.md) is a reference for names and behaviour only; nothing taken from it is
  committed.
- Refer to the third-party Ratchet & Clank NTSC-U decompilation as "the NTSC decomp", never by
  an author's name or handle.
- **Never commit game data or proprietary tools**: the retail programs, level overlays, disc
  images, `asm/`, build output, the SN or Sony toolchains. They stay in ignored places; keep them
  so. `python3 tests/check_repository.py` checks this. There is one exception, by the lead
  maintainer's ruling of 2026-11-14: the two tables `config/levels/dnas_blocks.tsv` and
  `config/us/levels/dnas_blocks.tsv`, fifteen words per protected DNAS block that Sony's tool
  drew at random at build time and no source can produce (docs/build/dnas.md). Nothing else
  from a disc: not a block's plaintext, not its ciphertext, not the key tables (their `.s`, like
  every `.s`, comes from your disc through `tools/setup_asm.py`; only the `DNAS_KEY_TABLE` line
  is committed).
- **English** in everything that lands here: code, comments, commits, `nonmatching/` notes.
- **LF line endings** in every text file you write or change (`.gitattributes` makes git commit and
  check them out so). On Windows, write files with LF too: Python's `open(path, "w", newline="\n")`,
  never PowerShell's `>`, `Out-File` or `Set-Content` (UTF-16 or CRLF). `config/us/map.tsv` hashes a
  source file's bytes, so a CRLF working copy of a file gives a hash no other checkout gets.
  `python3 tests/check_repository.py` checks it. Files committed with CRLF before this rule keep it
  until a change of their own converts them; don't convert files you don't otherwise change.
- **Coordinate before matching.** Check the pinned issue
  [#3, Contributor coordination](https://github.com/OpenRAC/rac3-decomp/issues/3) before you pick
  or assign matching work. Make sure the contributor you work for has their one comment there,
  creating it if it's missing. Claim scopes (a level, a shared source file, a directory) rather than
  single functions, and don't take anything another contributor's comment holds.
- **Never delete what you did not create**, and leave other people's uncommitted work alone.
- Before a commit: `python3 -m unittest discover -s tests` and `python3 tests/check_repository.py`
  (both need no game data; CI runs them), and for anything that affects the build, the full build
  with all four programs matching.

## Commits

- Conventional Commits with a scope: `feat(frontbin): match func_0039BEC0`,
  `fix(tools): ...`, `docs: ...`, `build: ...`, `chore: ...`.
- A body that says what changed, why, and what you verified (the commands and what they printed).
- No `Co-authored-by:` trailers or other attribution lines for AI tools.
- Commits cluster related matches, 10 or more NTSC-U functions each where possible; a PAL commit
  may hold one function (below).
- Each commit leaves the build and the checks green.

## Pull requests: batch your matches

Maintainers merge pull requests and refresh the reports by hand, once per round, so every extra
pull request costs real time and adds conflicts in the generated files. For match work, every
contributor and every agent follows these rules:

- **One open match pull request per contributor at a time.** While you work, keep adding commits to
  it instead of opening a new pull request for each small set of matches. Open a separate one only
  for unrelated work (a tool or docs change) or an urgent fix to a broken build.
- **Clustered commits.** Make one commit per cluster of related matches: a family of twins across
  levels, one source file, one level or one subsystem. For NTSC-U, aim for **10 or more functions
  per commit**, and gather small leftovers into one commit rather than committing them one at a
  time; a commit with a single function is right only when the function is large (1 KB or more)
  or needed a structural change, such as a file cut or a header change, that deserves its own
  review. For PAL, a commit with a single function is fine.
- **Prioritise clusters of 10+ in NTSC-U.** When choosing what to match next, prefer families and
  files where 10 or more functions can land together over scattered one-offs.
- **Ready for review: one PAL match, or about 20 NTSC-U functions.** About 100 PAL functions are
  left (2026-12-06), so a PAL pull request with a single checked match is fine. An NTSC-U pull
  request is ready at about 20 functions or more; a smaller one is fine when it finishes a family
  or a file, or fixes something.
- **Generated files once, in the last commit.** Regenerate the reports and maps in the pull
  request's final commit, not in every commit; they are where pull requests conflict most.
- Every commit still leaves the build and the checks green. The description lists the functions,
  grouped by commit.
