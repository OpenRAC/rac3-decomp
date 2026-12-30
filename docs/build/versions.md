# Two versions: PAL and NTSC-U

One repository, one source tree, two discs:

| Version | Disc | ISO (yours, never committed) | Role |
| --- | --- | --- | --- |
| `pal` | PAL, `SCES-524.56` (Europe and Australia) | `baserom/SCES_524.56.iso` | the primary target: every C function in `src/` was matched against it |
| `us` | NTSC-U v1.00, *Ratchet & Clank: Up Your Arsenal*, `SCUS-973.53` | `baserom/SCUS_973.53.iso` | the second version |

The Japanese and Korean discs (`jp` and `kr`) are built from this source too, on top of NTSC-U's objects:
[asian-versions.md](asian-versions.md).

`baserom/TCES_524.56.iso` (the July 2004 PAL beta, [beta-disc.md](../game/beta-disc.md)) is a reference only: never
a target and never counted.

Every tool takes `--version pal|us`, and the ones of [asian-versions.md](asian-versions.md) also `jp|kr` (or the environment's `UYA_VERSION`; `pal` without either,
`tools/version.py`). PAL's paths are the repository's own and stay as they were; NTSC-U's are
kept apart:

| | PAL | NTSC-U |
| --- | --- | --- |
| dumps (never committed) | `baserom/{frontbin,boot_elf,i5bootn,mp_core}.elf`, `baserom/levels/` | `baserom/us/...`, `baserom/us/levels/` |
| program tables | `tools/targets.py`, `config/levels/levels.tsv` | `config/us/programs.tsv`, `config/us/levels/levels.tsv` |
| function tables | `config/inventory.tsv`, `config/frontend_pairs.tsv`, `config/levels/functions.tsv` | `config/us/inventory.tsv`, `config/us/frontend_pairs.tsv`, `config/us/levels/functions.tsv` |
| the catalogue's exceptions (by hand) | `config/levels/boundaries.tsv` | `config/us/levels/boundaries.tsv` |
| the protected DNAS blocks' random words ([dnas.md](dnas.md)) | `config/levels/dnas_blocks.tsv` | `config/us/levels/dnas_blocks.tsv` |
| the source | `src/` | `src/` (shared) and `src/us/` (NTSC-U only) |
| how it is matched | the full build (`tools/build.py`, `tools/build_levels.py`) | `config/us/map.tsv` (`tools/version_map.py`) |
| report | `progress/report.json` (`SCES_524.56_report`) | `progress/us/report.json` (`SCUS_973.53_report`) |

## The NTSC-U disc

    python3 tools/levels.py --version us dump      # baserom/us/: the four core programs and the 51 levels
    python3 tools/levels.py --version us config    # config/us/programs.tsv, config/us/levels/levels.tsv

`dump` reads everything straight from the ISO (no Wrench unpack) and checks that each ELF
converts back to the disc's bytes; it does the same for PAL, where it reproduces Wrench's
`frontbin.elf`, `boot_elf.elf`, `i5bootn.elf` and `mp_core.elf` byte for byte (their SHA-1s in
`tools/targets.py`):

- `i5bootn`: `I5BOOTN.ELF` in the disc's root, as it is;
- `mp_core`: the multiplayer program `I5BOOTN.ELF` carries WAD-compressed (18 section records),
  unpacked and given `boot_elf`'s ELF headers by `levels.mp_core_image()`, which checks the
  loader's, the payload's and the ELF's SHA-1s of each disc (`levels.MP_CORE_SHA1`);
- `boot_elf`: the loader `SYSTEM.CNF` boots (`SCUS_973.53` / `SCES_524.56`) carries the main
  program WAD-compressed in its `.rodata`; `tools/unpack_wad.py` unpacks it (18 section
  records) and `levels.boot_elf_image()` gives it Wrench's ELF headers;
- `frontbin`: the front end's program in the MISC wad (the global header of size 0x48 at
  table-of-contents offset 0x648, its `frontend_code` range at +0x20);
- the levels: through the table of contents at sector 1001, as for PAL ([levels.md](levels.md)).

| Program | NTSC-U SHA-1 (the ELF) | Code |
| --- | --- | --- |
| `frontbin` | `3bc94ee895e4b4af9b5602a229af599c1103b542` | `.text` `0x37D100`, 0x6FCF8 bytes |
| `boot_elf` | `487975305f8a263c750dfede50391b575ed07835` | `core.text` `0x116F80` (0x264A0), `.text` `0x381180` (0x71438) |
| `i5bootn` | `71f3ecfc54c3d24d1475ef9efe8228fbfe59d65f` | `.text` `0x800000`, 0x4FD8 bytes |
| `mp_core` | `fffadb1f90fa9361bdb4901b787f13ec334d5f3e` (payload `944590a632c4210cd3c3068c405dbe256f864070`) | `core.text` `0x118E80` (0x84810), `.text` `0x27B200` (0x257C8) |

The NTSC-U build has 51 levels: the 49 of the PAL build and two more split-screen multiplayer maps,
54 (Metropolis) and 55 (Blackwater City). The PAL disc has these two as well, but its build leaves
them out ([levels.md](levels.md)). They are builds of 44 and 45 linked 0x11000 higher, as 50-53 are of 40-43. Their code is
44's and 45's: they add no distinct function.

### The multiplayer program

Shared `src/mp_core/` uses [real identifiers](../contributing/names.md). For example,
`voice_quantize_pair` maps through `tools/symbols.py` to `func_00186A78` in the `mp_core`
rows of `config/us/map.tsv` and from there to NTSC-U `func_00186B68`. The checker, object
slicer and linker use the actual emitted symbol. The map, `built.tsv` and progress reports
keep their address keys. After a rename, run the carry to recheck the new file hashes. A
spelling change alone should leave placements, match statuses and counts unchanged.

`mp_core` ([targets.md](targets.md)) is on both discs, inside each `I5BOOTN.ELF`. Its engine core
is its own: unlike boot_elf's (below `0x1D5680`, the same on both discs), it sits at other addresses
on each disc, so nothing in it is resident (`inventory.resident_end("mp_core")` is 0): its twins are
paired with every address masked, a name in its C is read at its twin's NTSC-U place, and its `$gp`
is its own (`.reginfo`: `0x247FC0` on PAL, `0x248140` on NTSC-U, level 39's). It is one link on
both discs, its functions in the same order, so `version_map.core_twins()` keeps only twins in that
order (a stub with the same masked code far away is not one), and NTSC-U's cut takes the extents of
PAL's C and ASM_FUNC functions found at their PAL place moved by the distance of the code around
them (`version_map.shifted_extents()`): where only a tail call reaches a wrapper, or a function
follows a linker remnant of its own, NTSC-U's cut alone would keep two functions as one.
Four pairs whose masked code is the same differ in a constant or field offset
(`config/us/distinct_core_pairs.tsv`). Its rows in config/us/inventory.tsv come from
`tools/inventory.py --version us --program mp_core --write`, run until it and the map no longer
change (each reads the other). Five starts no rule finds are kept by hand
(`inventory.US_EXTRA`): three functions after the remnant `addiu $sp, $sp, 0x10` + nop
(`0x17E5F0`, `0x17E708`, `0x17E788`), the SPR-DMA leaf after twelve fill words (`0x28B7C0`) and the
function after the remnants PAL keeps as `func_00295FB0` (`0x296040`).

Its own C (`src/us/mp_core/`) names every address with the `func_U_`/`D_U_` prefix, plain names
included: no plain name is resident here (`version_map.NativeNames` takes the program, and
`tools/us_port.py` writes mp_core's names that way). Most of it is PAL's C with NTSC's values: 60 Hz
frame counts (25 and 30, 75 and 90, 250 and 300), text ids one lower, and a record whose fields
from `+0x240` and `+0x6A4` sit lower on NTSC-U (`G_00677FD8` in the files that use it).

Level 39 functions compiled with Sony's 2.96-ee compiler can need earlier
definitions in the same PAL build run. `check.py --version us --whole-level`
generates the original PAL run, compiles it with its file's flags, and checks
the selected C function. An all-C file must form one contiguous run. A mixed
run needs the generated PAL assembly for its assembly markers. The check
verifies both discs with their own DNAS protection data when the compiler
emits protected blocks.

The selected object preserves internal addresses and relocates calls and tail
jumps to other functions through their known catalogue counterparts. When
ee-as pairs a global's HI16 relocation with a LO16 in another function, the
slice needs a local LO16 for the same symbol with the same addend. A switch
table carries with the function only when its complete span belongs to that
function. Tables belonging to siblings must have no targets in the slice.
The checker compares the original and isolated instructions, bindings, and
table against retail before the NTSC-U build uses the object.

### Building it

    python3 tools/asm_build.py --version us -P 16      # 55 targets: MATCH for each

The NTSC-U programs are built from assembly alone (`tools/asm_build.py`, rac-deadlocked-decomp's
`asm_programs.py` and `build_levels.py` applied to this game): one `.s` per function from the
committed function tables, assembled in parts of about 8 KB that no branch crosses with
binutils 2.10-ee (`sn-prodg-24-ee`, native on Linux; `--bin`), linked at their addresses, written
back into the dump's ELF and the disc's program format, and compared with both SHA-1s. All 55
targets (frontbin, boot_elf, i5bootn, mp_core and the 51 levels) match. The words the assembler does not
give back as they are (VU0 macro instructions, COP0 moves, data among code) are found by the
build itself (`--rounds`) and written as `.word`. `--version pal` builds PAL the same way (53 targets, mp_core
included), as a check of its dumps and tables; PAL's real build is still `tools/build.py`.

### With the shared C

    python3 tools/c_objects.py -j 32 --toolchain DIR --runner WIBO --ee29 DIR
    python3 tools/asm_build.py --version us --c -P 16
    python3 tools/c_objects.py --collect

The NTSC-U programs are built from src/'s C and assembly, as PAL's are:

1. `tools/c_objects.py` compiles every function that checks MATCH on NTSC-U (config/us/map.tsv,
   below) on its own, with its file's flags and context, exactly as `tools/check.py --version us`
   compiles it, and keeps the object when that very compile gives MATCH. A function whose inputs
   have not changed since the last run is not checked again (since 2026-11-16): its result (the
   object or "-", and the SHA-1 of the object file the check left) is stored in
   build/us/cobj_reuse/results.tsv under a key, and taken when the key is the same and the object
   file is still that one. The key covers every input of the check: the tools a result comes
   from (since 2026-11-17 `c_objects.py`, `check.py` and `check_batch.py` with every module of
   `tools/` they import; before, all of `tools/`), `config/` of both versions, both discs'
   dumps, the toolchain's files and options and the `UYA_*` variables, of config/us/map.tsv the
   columns the check reads for the names a function uses (twin, place, size, near or not), the
   source entries of the core programs; and per function its map row, its whole source file,
   its file's flags line(s) in text_parts.txt, the divs_nops.txt / sq_ra_funcs.txt rows of the
   names its file mentions, in a core program the declarations of the files before it, and the
   headers its compile can include (since 2026-11-17; before, all of `include/` and src/'s
   headers): `tools/includes.py` follows every `#include` of its file (in a core program also
   of the files before it), whatever `#if` stands around it, through every folder the compilers
   search, and the assembler's `.include` files, with the `common.h` the check adds. So editing
   a tool of the check or a table redoes every function; a header the functions whose compile
   can include it (every function for `common.h` and `include_asm.h`, none for
   `include/bytematch_names.h`, and only the relevant files for each part of `include/names/`); a source file the functions of that file (and
   of the later files of its core program when the declarations or includes it exports
   change); another tool (`pr_check.py`, `asm_build.py`) nothing; and a match typically 20 to
   100 functions:
   on the 8-core build VM a run with nothing changed takes 7 s, where checking all 11,528
   functions took 21 minutes with one `tools/check.py` process per check. Since 2026-11-17 the
   checks run in `-j` long-lived workers (`tools/check_batch.py`), each running check after
   check as `tools/check.py` would and keeping the tables they all read (`tools/memo.py`): on a
   sample of 1,189 functions at `-j 4`, 0.13 CPU-s per check instead of 1.06 (52 s against
   327 s). A check that takes more than 600 s has its worker (and every process it started)
   killed and replaced, as does a worker that dies; such a check is not stored and the run
   names it. A worker takes about 210 MB (up to 215 MB measured, against about 58 MB for a
   `tools/check.py` process), so `-j 32` is about 7 GB of memory.
   `--no-batch` starts `tools/check.py` once per check, as before (the same results).
   A fresh check's object is not byte for byte the last one's (gcc and the check write the
   random names of their temporary files into `.mdebug` and one local symbol), so compare
   objects with those names masked.
   `--no-reuse` checks every function again. A check that timed out or was killed is not stored.
2. `tools/asm_build.py --c` links each object at the function's NTSC-U place(s) in place of its
   assembly. The values of the names the C uses are read from the disc's bytes as PAL's level
   build reads them (`tools/level_symbols.py`'s `derive()`): every word without a relocation must
   be the disc's, each relocation gives its name's value, a name gets one value per program, a
   function's name the address of its NTSC-U twin. A function that disagrees stays assembly and
   the build says why. A core function whose block's object has linker fill before it
   (`TEXT_FILL`, mp_core) is linked as the function alone (`c_function_slice`, the compiler's
   extent of it): the disc has the fill right after the code before it (an empty relocation
   section, such as the `.rela.text` SN's assembler leaves, is no obstacle). A shared core function
   at a 4-mod-8 place links from an exact-size object: one the compiler already aligned to 4
   (ee-gcc 2.96 at `-Os`, mp_core's `func_00183BDC`) as it is, an 8-aligned one as an aligned
   copy. A function that a whole file's object (step 3) carries counts as C there even when its
   own object could not be placed. A C object may start
   inside an inventory function. For example, the former object at PAL `0x001532F8` began
   with a linker remnant that the inventory groups with the preceding function. Both now
   belong to [the DME clock source](../../src/mp_core/dme/clock.c).
3. A core function whose block does not reproduce alone (a block of several functions such as
   libgcc's, an `@ps2as` file's slices, data of its own) is built the way PAL's build builds it:
   `c_objects.py` takes the PAL build's own object of its whole file (build/.../src/<unit>/
   <file>.o) when every function of that file has its NTSC-U twin at one and the same distance
   (build/us/cobj/files.tsv), and `asm_build.py` links the whole object there, with its `.data` or
   `.rodata` at the place its code reads it (or, when its code does not, the one place in the
   disc's data with its bytes). When a whole file cannot be carried, a standalone shared core
   function can still link with its read-only data if the code points to the section and the
   entries, bytes, and alignment match retail. Existing C code and data take precedence.
   A shared core function that checks MATCH only in its whole source file (its block names a
   function defined before it in the file, which the block alone does not declare, or the compiler
   shapes it after an earlier function: mp_core's `func_0019BEB8` and `func_0019BFF0` in
   `src/mp_core/net/voice.c`, whose `func_0019BC10` differs on NTSC-U so the file cannot go whole)
   uses that compile's `.text` slice (`c_function_slice`, `calls_out` and `function_addends`):
   the assembler's `.text`-relative references to the file's earlier functions (`jal .text+0x1D0`,
   `%hi(.text)`) become references to their names, which `asm_build.py` resolves and checks at the
   NTSC-U place like any other.
   13 files are built whole (libgcc's `frame.c`, i5bootn's two files
   with read-only data, nine of boot_elf's front-end files and one of frontbin's).
   A level function can also depend on the compiler state of its whole PAL C owner.
   For `func_L39_0066ACA8`, the checker and `c_objects.py` compile that owner with its
   existing flags and keep the function's symbol range and relocations. The checker
   verifies the slice at every NTSC-U placement. This path requires a complete C
   owner and rejects allocated data and relocations that depend on the rest of its text.
4. Each of the 55 programs must still equal the disc byte for byte: all 55 do.
5. `--collect` writes config/us/built.tsv: per function, the programs that build it from C, and
   where it stays assembly and why. The NTSC-U report counts a C function as final only when every
   program that has it builds it from C, so its exact figure is a full build's, as PAL's is.
   4,686 of the 4,719 C functions that check MATCH build from C everywhere. The others stay
   assembly: libgcc's `_eh.c` (17; its `.data`, an exception table, is laid out otherwise in the
   disc), 14 functions of files that differ inside between the two discs or still hold a literal
   address (`src/frontbin/movie/movie_video_callback.c`), and 2 that start on a 4-mod-8 address in one NTSC-U program
   (`func_0039ADD8` in frontbin, `func_L01_004D2DC8` in level 39), where C cannot start, as in
   PAL's build. The checker still counts them in the fuzzy figure.

Where one PAL name stood for what are two places on NTSC-U (another copy of a front-end function,
of a level function, or of a variable, in some levels), the shared C names it with an alias
(`<name>_<caller>`, docs/build/levels.md): PAL's bytes are unchanged and each disc's build reads the
alias's value from its own bytes. 17 level functions use one for that.

A caller-specific data alias also works for resident data. The Level 39 HTTP status parser
uses `D_001B3331_004B9720` for the same character-class table at two disc-specific addresses.
The linker derives the address by comparing the object's relocations with retail's bytes.
Plain resident names and resident function aliases use their given addresses. Small-data
slots follow the program's `_sda` rule.

NTSC-U's inventory cuts a class's 8-byte type-id getter (`jr ra; li v0, N`) off the linker remnant
before it as PAL's does: a PAL C function that follows a remnant of its own, and has no twin yet, starts
where the remnant, its padding and the function occur once, word for word, in NTSC-U's section
(`version_map.proven()`). A function NTSC-U has that no PAL function pairs with is a `us-only` row in
config/us/map.tsv (PAL name and state `-`), and an INCLUDE_ASM entry inside another function (src/
splits `func_003D30F8` before its last word, `func_003D3154`) has a row of its own at its function's twin
plus the same offset. `tools/us_names.py --levels` keeps the D_ globals each level's NTSC-U build reads
from the disc in `config/us/levels/names.tsv` (level, name, value).

`tools/us_names.py --write` keeps the values that build reads for the core programs in
`config/us/names.tsv` (program, the name as the C writes it, its NTSC-U value, from where), so a
tool that reads the C for NTSC-U without building it, such as OpenRAC's port, knows them too; with
`config/us/map.tsv` (each PAL function's NTSC-U name and place) it renames the shared C to
NTSC-U's addresses. A global only C the build leaves as assembly uses (a draft in nonmatching/)
is placed from the twins: every twin function that reaches its PAL address (a `lui` and its low
half, a `$gp` offset) reaches the NTSC-U one at the same instruction (`pair`; on the globals the
build does place, this agrees with the build every time), else its paired neighbours below and
above are moved by one distance (`shift`). Write it again after a build whose C changes them
(`--check` says whether it is behind). `tools/us_names.py --candidates` writes
`nonmatching/functional.tsv`: the US drafts for functions NTSC-U has and src/us/ has no C for,
which the port reads in place of their assembly.

## One source for both

A function whose code is the same on both discs is **one C source**: the PAL source in `src/`,
compiled with that file's flags (`config/<program>/text_parts.txt`, `config/levels/text_parts.txt`;
one set per file, never per function). It is never copied. C for NTSC-U alone goes in `src/us/`,
only where the bytes differ: `src/us/<frontbin|boot_elf|i5bootn|mp_core>/XXXXXXXX.c`, one function per
file, with each file's flags in `config/us/text_parts.txt` (the flags of the PAL file its
counterpart is in). Its names have a prefix of their own, `func_U_XXXXXXXX` and `D_U_XXXXXXXX`
(NTSC-U addresses), so they never meet src/'s PAL names in one build; a name in the resident
engine core (below `0x1D5680`, the same on both discs) is written plainly, except in mp_core,
which has no resident core (above).

Native level C normally uses its NTSC-U catalogue name. If that spelling is already the C symbol
of a PAL function carried into NTSC-U, use `func_U_LNN_XXXXXXXX` for the native definition and its
source marker. The NTSC-U map and catalogue keep the raw name and every placement. The C object,
build ledger and NTSC-U progress report use the distinct source symbol.

32 functions are there now. `tools/us_port.py` wrote 30 of them: for a PAL function whose
NTSC-U counterpart differs only in immediates (the 60 Hz values of NTSC against PAL's 50 Hz: 30
and 25, 300 and 250, 210 and 180, 0x60 and 0x50, 1/60.0f and 1/50.0f), it replaces each PAL
constant in the C, checks the result on NTSC-U, reads every name's NTSC-U value from the bytes,
and writes the file only when it checks MATCH natively (`tools/check.py --version us --native`).
Two (`func_U_003EB588`, `func_U_003EB598`) were written by hand: NTSC-U stores a value that PAL
converts to 50 Hz frames first. The counterparts of `func_003C0C60` (boot_elf) and `func_003C08A8` (frontbin), whose PAL C writes a byte through a literal address, name it as a field of a small struct at `0x1DA340` with a
size hint: gcc treats a symbol plus an offset as a two-instruction address and keeps the store out of
the branch's delay slot, as retail does.

`tools/version_map.py --write` (needs both dumps and the toolchain) makes `config/us/map.tsv`:

1. **Twins.** Every PAL function is paired with the NTSC-U function with the same code: equal
   `inventory.identity()` (only address fields masked) and equal size. Core programs: per code
   section, unique code first as anchors, then repeated code copy by copy in order. Levels:
   PAL catalogue row against NTSC-U catalogue row.
2. **The check.** PAL's C for a function with a twin is compiled with its own file's flags and
   context and compared with the twin by the stock checker, `tools/check.py --version us`:
   calls and function addresses as the NTSC-U disc has them (the twins' addresses), the resident
   engine core (below `0x1D5680`, the same on both discs) at its own addresses, any other name
   masked. MATCH there is `match`; anything else is `nomatch` with its closeness.
   `ASM_FUNC` and `LINKER_REMNANT` are final source on both discs by their twin's code.
3. **Counterparts.** A PAL function with no twin (`differs`) is paired by position with the
   NTSC-U function between the same twinned neighbours: that is where NTSC-U's own C goes. Most
   are the 60 Hz constants of NTSC against PAL's 50 Hz (30 frames against 25, 60 against 50,
   a float 60.0 against 50.0), counts and offsets. A pair documented in
   `config/us/levels/distinct_pairs.tsv` can also span an unpaired linker remnant. Its position
   between matched neighbours must then agree in every level that contains the pair. Its PAL C is checked there too: the diff count
   gives a fuzzy figure.
   `config/us/distinct_core_pairs.tsv` and `config/us/levels/distinct_pairs.tsv` record
   proven scalar differences that the fingerprints mask. The generator checks that
   each recorded pair still has the same addresses under the positional pairing.
   A distinct level pair that its neighbours do not place (the function before it is
   an identical linker remnant paired in another position) can name the two
   `PAL_anchor=NTSC-U_anchor` columns described below after its evidence; they are
   checked in the same way.
   `config/us/levels/relocated_pairs.tsv` records equal-sized positional counterparts
   whose separate fingerprints come from an address operand. Each entry identifies
   the relocation evidence. Where the PAL source already has a twin elsewhere, the
   rule adds the positional counterpart in its own level and keeps the primary twin.
   The generator checks each added level with the shared PAL C. The NTSC-U build
   checks that object and its relocations at every place, and progress counts each
   catalogue row when its own placements are built from C.
   A pair outside the ordinary positional gaps can include two optional
   `PAL_anchor=NTSC-U_anchor` columns after its relocation evidence. Each anchor
   must be a unique equal-fingerprint function in every corresponding level.
   Both discs must place it at the same relative offset from the candidate,
   including NTSC-U's extra copies in levels 54 and 55. The build still verifies
   the shared object's instructions, relocations and tables at every placement.
4. **Near misses** in `nonmatching/` are checked at their twin: their closeness is NTSC-U's fuzzy
   figure for that function.
5. **Protected DNAS functions** ([dnas.md](dnas.md)). A function of level 39's DNAS library
   that holds an encrypted block stores other bytes on each disc for the same code: Sony's tool
   drew other random words for each build, and step 1's identity compares stored words. Such a
   PAL function is paired by position (step 3) with the NTSC-U function that has the same
   blocks (the two tables' offsets and lengths, and the same size), and is its twin, `match`,
   when the shared C checks MATCH there: the check protects the compiled object with NTSC-U's
   words (`config/us/levels/dnas_blocks.tsv`, under the twin's NTSC-U name). When it does not
   (three blocks hold the `eu`/`us` server names), the row stays `differs`.

`tools/check.py --version us FILE.c func_XXXXXXXX` checks one PAL function on NTSC-U;
`--version us --native` checks NTSC-U's own C (NTSC-U names, its file's flags).

Native core C with compiler-generated data, such as a switch jump table, is carried
as a whole object through `c_objects.py`'s existing `files.tsv` path. It must first
pass the stock native check with its inherited file flags. The full build resolves
the object's named symbols with `NativeNames`, places its data where the code reads
it (or where those bytes occur uniquely in the retail data), and links both code
and data from the compiler object. The entire program must still match retail;
a code-only check or a masked relocation is not evidence that the data matches.
Shared objects retain their existing whole-PAL-file requirements and compiler flags do
not change. A level function's own object may have a `.rodata` of switch jump tables
(docs/build/levels.md): `asm_build.py` links it where the function's code reads it, and the whole
program must still match the disc; other data still keeps a level function assembly.

For a native NTSC-U level function starting 4 mod 8 in every level, the stock compiler
may add one zero word after its body solely to align the next function. When that is
the only extra word and the function ends on an 8-byte boundary, `c_objects.py` keeps
the exact C body and lowers only the generated object's `.text` size and alignment
metadata. `asm_build.py` checks that trimmed object at every retail place before linking.
For PAL C carried to a four-mod-eight NTSC-U address, `asm_build.py` can also
use a placement-specific copy of a standalone compiler object when its sole
function occupies exactly the recorded retail size and it has no other
allocated data. This changes the copy's `.text` alignment to four bytes.
The cached object, compiler flags and PAL alignment stay the same, as do
placements already aligned to eight bytes. NTSC-U still compares the complete
linked program with the disc.

### Native C compiled after other functions

A PAL file `config/levels/joins.txt` lists is compiled after the functions retail compiled before
it in its unit ([levels.md](levels.md)): GCC carries state from one function to the next (the
Phoenix state handlers match only after a function with branches). A function inside a complete
original PAL C owner can also depend on the C before it. The source prefix through the function
must contain only C in its actual contiguous catalogue order (`version_map.native_owner_prefix()`);
it cannot cross an earlier assembly block. Later functions or remnants do not affect that prefix.
Its preceding functions supply the unit, without adding a PAL join. Their NTSC-U counterparts need the same unit. A native
level file `config/us/joins.txt` lists is compiled by `tools/check.py --native` after the C NTSC-U
has right before its function in that unit (`version_map.native_joined_context()`): back from the
function in its canonical NTSC-U level, each function whose PAL counterpart is in its counterpart's
unit, in order, and has C on NTSC-U, up to the first that is not; a native file's text, or a twin's
PAL C as one unit holds it (`level_tree.c_functions_text()`, its level names spelled `pal_...` so
they never meet the native file's NTSC-U names). Its line in `config/us/text_parts.txt` holds the
same flags as those files'. The check diffs the function in that unit, and the object it keeps for
the build is the function alone (`c_function_slice.slice_text_function(calls_out=True)`): a call
to a function compiled before it in the unit stays a reference to its name, which `asm_build.py`
checks at every placement as any other. Existing divide/sqrt padding and RA-save rows for a
shared predecessor follow its emitted `pal_func_...` name on NTSC-U; an exact emitted-name row
takes precedence. No new counts are inferred from the context. The original predecessor sources,
their transitive headers, flags and measured metadata are in the reuse key of `c_objects.py` and
its input watch; the source text and profiles also participate in `config/us/map.tsv`'s hash.

The seven Phoenix state handlers (`src/us/levels/shared/gameplay/phoenix_collectible_update.c` ...) are such files: NTSC-U's
60 Hz values in the PAL C (25.0f and 30.0f, 417 and 500, five turn rates five-sixths of PAL's), each
compiled after its class's three or four functions (native C, and the twin of the last).
The Florana class 0x1D4D update (`func_L02_003B3118`) uses three predecessors from the complete
original owner `L02_003B4A98.c`: two existing native functions followed by shared PAL C, in the
same order at its two NTSC-U placements. These predecessors retain their separately linked code.

### Staying in step

`tools/version_map.py --check` (run by `tools/progress.py --check`, by
`tests/check_repository.py` and by CI; it needs no disc) fails when:

- `src/` changed since the map was written: a PAL change or a new PAL match not carried to
  NTSC-U (each row keeps a hash of its source file in address spelling and its flags line);
- a function final on one disc and with the same code on the other is not final there
  (`nomatch`): the shared C must match both;
- `src/us/` has C for a function that has a PAL twin (shared code is one source) or C that does
  not check MATCH (near misses go in `nonmatching/`).

- a function that checks MATCH has no line in config/us/built.tsv: it was not carried into the
  NTSC-U build.

Before every push, after any change to `src/`, on a Linux machine with both discs' dumps and the
toolchains (it builds the 55 NTSC-U programs with the C):

    TOOLCHAINS=~/Projects/RAC/rac3-toolchains JOBS=32 sh tools/carry_us.sh

Its `tools/c_objects.py` step runs `JOBS` check workers that live for the whole step, about 210 MB
each (peaks of up to 215 MB measured; a separate `tools/check.py` process was about 58 MB): `JOBS=32`
needs about 7 GB of memory for them, the default 16 about 3.4 GB. On a machine with less, lower `JOBS`.

It runs `tools/version_map.py --write` (only the functions whose file changed are checked
again), `tools/c_objects.py`, `tools/asm_build.py --version us --c`, `tools/c_objects.py
--collect` and both progress reports; commit what it changes in config/us/, progress/ and the
README with the change.

## The counts

Each version is counted from its own disc's function tables with the same rules
([levels.md](levels.md), "Counting functions"): `tools/inventory.py --version us`,
`tools/levels.py --version us catalogue`. boot_elf's front end counts once with frontbin, a
level function once however many levels have it.

| | PAL functions / bytes | PAL final | NTSC-U functions / bytes | NTSC-U final | NTSC-U fuzzy |
| --- | ---: | ---: | ---: | ---: | ---: |
| frontbin (its own; boot_elf's front end counts here) | 1,878 / 459,616 | 1,878 (100.00%) | 1,865 / 453,900 | 1,865 (100.00%) | 100.00% |
| boot_elf (engine core and the front-end functions frontbin lacks) | 835 / 159,504 | 835 (100.00%) | 858 / 164,616 | 858 (100.00%) | 100.00% |
| i5bootn | 194 / 20,308 | 194 (100.00%) | 194 / 20,308 | 194 (100.00%) | 100.00% |
| mp_core (the multiplayer program) | 3,438 / 689,724 | 3,327 (90.38%) | 3,440 / 689,684 | 3,289 (85.94%) | 89.39% |
| Shared level code | 7,790 / 3,917,064 | 7,790 (100.00%) | 7,779 / 3,883,004 | 7,779 (100.00%) | 100.00% |
| Level-specific code | 5,898 / 2,976,576 | 5,898 (100.00%) | 5,916 / 2,959,612 | 5,916 (100.00%) | 100.00% |
| **Total** | 20,033 / 8,222,792 | 19,922 (99.19%) | 20,052 / 8,171,124 | 19,901 (98.81%) | 99.10% |

(Percentages are of the code bytes; NTSC-U final is what its build makes from C. A snapshot of
2026-12-19, when mp_core joined the NTSC-U report: the reports in progress/ have the current
figures. Before it, the NTSC-U report counted 16,612 of 16,612 functions, 7,481,440 bytes.)

**Why the totals differ.** NTSC-U has 58 more functions in 37,968 fewer bytes:

- *Core programs.* NTSC-U's front end is 0x1648 bytes smaller (frontbin's `.text` 0x6FCF8 against
  0x71340) and is cut into 1,858 functions against 1,878; boot_elf's front end the same (0x71438
  against 0x716F8, 1,870 functions against 1,876). The engine core (`core.text`) is the same size,
  cut into 820 functions against 828: each inventory takes the extents the C proves, and PAL's
  sources split a few functions NTSC-U's tables keep whole. Fewer of boot_elf's front-end
  functions pair with frontbin's on NTSC-U (1,846 against 1,872: every pair their code allows,
  tools/level_catalogue.py align(); a pair counts once), so it has
  2,893 distinct core functions against 2,904.
- *Levels.* 51 levels built against 49: 54 and 55 are split-screen builds of 44 and 45 and add no
  distinct function. 14,624 distinct level functions against 14,571: 7,728 shared, 5,601
  level-specific, 1,294 counted with frontbin.
- *mp_core.* NTSC-U's multiplayer program is cut into 3,440 functions against PAL's 3,438
  (`core.text` 0x84810 bytes against 0x846D0, `.text` 0x257C8 against 0x25938). Of PAL's 3,440
  entries (its 3,438 functions and two second INCLUDE_ASM entries), 3,397 have a twin: 2,716 C,
  all of which check MATCH there (2,710 build from C), 310 ASM_FUNC, 258 linker remnants and 113
  INCLUDE_ASM. 25 C functions and 10 linker remnants have a counterpart whose bytes differ (four
  of them in config/us/distinct_core_pairs.tsv), 4 C functions, 1 ASM_FUNC and 3 remnants have
  none, and 8 NTSC-U functions pair with no PAL function (`us-only`).
- *Matched.* NTSC-U's exact figure is its build's: a C function counts when every program
  that has it builds it from C (config/us/built.tsv, above). Of PAL's 4,688 final C functions with an NTSC-U twin (counted per
  program: boot_elf's front-end copies too), 4,687 check MATCH there; 1 does not
  (config/us/exceptions.tsv). 34 PAL C functions have a counterpart whose bytes differ (32 of
  those counterparts have their own C in src/us/), 34 have none. ASM_FUNC and LINKER_REMNANT twins
  (621 and 1,102) are final on both discs. NTSC-U counts 497 linker remnants of its own as final, as PAL
  does.
- *Fuzzy.* NTSC-U's fuzzy figure adds the near misses of nonmatching/ checked at their twins (548)
  and PAL's C checked at its differing counterparts. PAL's report keeps fuzzy equal to exact:
  nothing partly matched is built there.

## Machines

The PAL build compiles with SN's Windows compilers through [wibo](https://github.com/decompals/wibo),
on Linux and on an Apple Silicon Mac alike. wibo publishes a build for each: `wibo-x86_64` (or
`wibo-i686`) for Linux and `wibo-macos`, an x86-64 macOS program that runs under Rosetta 2
(wibo 1.2.0). Rosetta runs its 32-bit code natively; the *Linux* builds do not run on a Mac, not
even in a container (Rosetta rejects their segment setup with "invalid gdt selector", and under
QEMU wibo 1.x fails to start child processes).

Each machine keeps its toolchains in `~/Projects/RAC/rac3-toolchains` with `wibo` there being the
right build for it (on the Mac, a link to `wibo-macos`), so every command is the same on all of them:

    T=~/Projects/RAC/rac3-toolchains
    export UYA_TOOLCHAIN=$T/eegcc_2.95.3_sn_v1.36 UYA_RUNNER=$T/wibo UYA_EE29=$T/sn-prodg-24-ee/gcc

`tools/check.py`, `tools/build.py`, `tools/build_levels.py`, `tools/c_objects.py`,
`tools/version_map.py` and the permuter tools read those three variables when `--toolchain`,
`--runner` and `--ee29` are not given, and `tools/carry_us.sh` passes `$T/wibo` itself.

The NTSC-U build needs only binutils 2.10-ee, which exists only as i386 Linux programs. On a Mac
`tools/asm_build.py` (and `carry_us.sh`'s step 3) default to `$T/mac-bin`, whose `ee-as` and `ee-ld`
run those programs in a `linux/386` container (OrbStack or Docker); `--bin` or `UYA_BINUTILS`
override it.

The Mac's output is the boxes' byte for byte: on 2026-10-21 the full PAL build on the Mac (the
three core programs and all 49 levels) printed the same SHA-1s as box1's, and its checks the same
results. Measured against box1 (wibo 1.2.0 on both):

| | Mac (M-series, 18 cores) | box1 (32 threads) |
| --- | --- | --- |
| one `check.py` call | 0.43 s | 0.33 s |
| 144 checks, 12 at a time | 8.4 s: 17 checks/s | 8.6 s: 17 checks/s |
| 144 checks, 32 at a time | not run | 6.4 s: 23 checks/s |
| core build (`build.py --target all`) | 12 s at `-j 18`, 18 s at `-j 12` | 9 s at `-j 32` |
| 49 levels with `--setup` | 34 min at `-P 6 -j 2` | |

Wine for macOS (WineHQ 11.18, WoW64) also builds byte-identical programs, but is several times
slower: 0.8 s per check, 3.6 s for 32 checks at once, 76 s for the core build.

Builds split per program, per level and per version: `tools/build_levels.py NN ...` and
`tools/asm_build.py TARGET ...` take the targets to build.

## PAL's catalogue, refreshed (2026-10-21)

`tools/levels.py catalogue` regenerated config/levels/functions.tsv and config/frontend_pairs.tsv
from the committed config/inventory.tsv, which they no longer followed in one place: frontbin's
0x397AF0 is a 28-byte linker remnant there, followed by a 176-byte function at 0x397B10. So
boot_elf's 208-byte 0x397ED0 no longer pairs with a frontbin function of its size (one pair fewer:
1,872), and in the 34 levels that have it the old 192-byte `func_L01_004218C8` is that remnant's
12 bytes (now `LINKER_REMNANT`) followed by frontbin's `func_00397B10`. PAL counts one more
function and one more final one: 5,193 of 16,164.
