# Names in C

## Using a name

Look up a name or address with `python3 tools/names.py class_sounds_stop`.
Use the name for the C definition, prototypes, calls and data. For example,
the level code calls `class_sounds_stop` and reads `coll_result`. The generated
headers under `include/names/` give the compiler these definitions.

```c
#define class_sounds_stop func_L01_004AA760
#define coll_result D_L01_001EAA00
```

Keep the address key in both `localdecomp` markers, in assembly macros such as
`INCLUDE_ASM` and in assembler labels. The linker and reports use those keys too.
You can start with address keys in new C. Run these commands from the repository root.

    python3 tools/names.py header
    python3 tools/names.py apply
    python3 tools/names.py apply-suffixes
    python3 tools/gen_bytematch_names.py
    python3 tools/names.py check

`header` reads `config/names.tsv` and `config/source_names.tsv`. The second table
gives a name to just one program. An address can mean different things in the
two front ends or on different discs. For a front-end function, put `frontbin` or
`boot_elf` in column seven of `names.tsv`. Use separate rows when both programs
have a function at the address. Level code uses the frontbin name when
`config/levels/functions.tsv` lists the key as `frontbin`. Only
`config/frontend_pairs.tsv` links the same routine across the two programs.
The frontbin name wins for a pair. US code uses its own parts. A PAL name
can carry across through a recorded US placement.

`apply` adds the includes each file needs. A level file can use shared names
and names from several levels. In comments, backticks mark references so a
rename can tell a symbol from a word in a sentence. To change
just the function definitions, use `apply-defs`. Both commands can run again.
Use the same data name for the same variable in different levels. Each level
gets its own header. When a file needs both, the tool adds a planet or level
name from the level list.
A name that clashes with a local identifier can still work in another file.
The tool gives it a separate include and leaves the key at the clash.
Keep the key if the name is reserved or in a common header. Never edit a generated header by hand.

### Short addresses and suffixed labels

Run `apply-suffixes` after `header` and `apply`. It looks for declarations.
A short address can use the same name as a zero-padded one. A suffix
can distinguish types or select a caller's copy of a symbol. The generated
header under `include/names/variants/` maps each spelling back to the
exact token in that file. Include this part last.

Use the plain name when the file needs only one declaration and the
name is free. Keep the suffix when several spellings meet. For example,
a file that uses two views of `hero` can have this definition in its part.

```c
#define hero_005003D0 D_001A4BE0_005003D0
```

Keep the string inside `__asm__` exactly as it is. A US label can differ
from the PAL key. Check the recorded placement before naming it.

`_sda` marks an offset from the program's `$gp`. Look up the address
for the levels that use the file. A multiplayer slot can also have its own
`levels/mp_core` row in `source_names.tsv` when the code identifies it.
See [Globals](../build/globals.md). Compare the compiler's assembly before
and after this pass.

### NTSC-U files use NTSC-U names

A file under `src/us` must use the names its own headers define. They end
in `_us` for NTSC-U's functions and data. A PAL name there is an
undefined symbol, and no PAL build sees it. `names.py check` reports every
declaration of such a name.

### Changing a name

If you change or remove an existing name, run `python3 tools/names.py rename`
**before** regenerating the headers. It uses the old headers to find the old
spellings. If you run `header` first, it restores keys in files that include
a part losing a binding. Run `apply` and `apply-suffixes` to finish the change.
Then refresh ByteMatch and run the checks above. Tools that need
address keys can call `srcnames.canon(text)` on each file before splitting it.

### Finding the next name

Run `python3 tools/names.py left > ../left.tsv` to list the remaining PAL
spellings, most used first. The counts skip comments, literals, the arguments
of the assembly macros (`INCLUDE_ASM`, `DNAS_BEGIN`), US code and
`src/mp_core`. Each row gives the exact spelling, uses, number of files
and the path to the function's definition when known. For data and unknown
functions, the path leads to the file with the most uses. Break ties by path.

## PAL multiplayer

For level files, check every function's placements in the level catalogue.
If all are in levels 39 through 53, the file uses the resident names in
`levels/mp_core.h`. Story and mixed files use `levels/boot_elf.h`.
Use `levels/mp_core` in `source_names.tsv` for a name supported by the
level callers when the linker spelling in `src/mp_core` must stay as it is.
For resident data shared with boot or the front end, record the other
program's name in `source_names.tsv`. Check that the address belongs
to the same resident program first.

In `src/mp_core/` a reliable name is the identifier in the C, the object and the linker script.
Use that spelling for the definition, declarations, calls, assembly references, `INCLUDE_ASM`
and both `localdecomp` markers. Keep the file name and compiler flags. For example, the block
at PAL `0x00186A78` in `src/mp_core/voice/quantize_pair.c` starts with
`/* localdecomp:start voice_quantize_pair */`. Its NTSC-U twin is at `0x00186B68`.
For file moves, see [Moving multiplayer sources](../build/targets.md#moving-multiplayer-sources).

The stable key for tools and reports is still `(program, PAL address)`.
Use the separate multiplayer procedure below for this directory.

## Tiers

| Tier | In C | Evidence |
| --- | --- | --- |
| recovered | readable name | The original identifier is known. |
| descriptive | readable name | Matched code or observed behaviour supports the description. |
| candidate | address spelling | Tentative, inferred from another game or held back because the name conflicts. |

Library names such as `memcpy` may already have compiler semantics or a definition elsewhere.
For matched C, check the body and callers. If only a name clash held the row
back, choose words that describe the difference, such as the weapon or the planet.
Keep a low-confidence row or an unconfirmed match from another game as a candidate. Where the evidence is good, choose a distinct spelling
such as `mp_sscanf` and record the familiar spelling in `alternatives`. Check the program before naming a front-end copy.

## The table

Edit `config/names.tsv`. The first six tab-separated fields are `symbol` (the canonical PAL
address key), `name`, `tier`, `source`, `evidence` and `alternatives` (comma-separated).
Column seven, `program`, selects the front end or `mp_core` for real multiplayer identifiers.
Leave it blank for level keys and ordinary resident names. Entries are unique by program and key. A candidate never creates a binding.

Column eight, `spellings`, is optional. Leave it empty for a single canonical spelling.
For a short label or several declarations of the same address under different types, list the
exact old tokens in order, separated by commas. The first gets the base name. Additional
spellings keep their caller suffix or use `_short` for a shortened address. For instance,
`D_0019DDA0,D_0019DDA0_0012A070` gives `mp_file_descriptor_lock` and
`mp_file_descriptor_lock_0012A070`. Keep both. Different relocations can select different
data on NTSC-U.

`tools/symbols.py` reads this table. Use `source(program, key)` for the emitted name,
`key(identifier)` for the exact address spelling, and `address` or `function_address` for a
number. A key already in address form passes through. `tools/srcfiles.py` resolves block
owners for the build, checker, editor and progress tools. `setup_asm.py` gives splat temporary
address keys and publishes the generated assembly with the source labels and file names.
`resolve_symbols.py` regenerates the linker assignments. Both discs' progress reports,
`config/us/map.tsv` and `config/us/built.tsv` use their existing address keys. The carry
resolves shared C through the PAL table before looking up its NTSC-U placement. See
[versions.md](../build/versions.md).

`include/bytematch_names.h` is outside the build. It links report keys to C definitions for
ByteMatch. It has one namespace for both discs. A definition already using an address key
wins over a readable name at that address, then PAL takes precedence over a US twin.

## Changing a PAL multiplayer name

1. Look up the address and the proposed name. Save the old table before editing a spelling,
   program, tier or list of variants.

       python3 tools/names.py func_00186A78 voice_quantize_pair
       mkdir -p build
       cp config/names.tsv build/names-before.tsv

2. Edit the row and its evidence. Run the rename from the repository root. For a first promotion
   from an address spelling, `--write` alone suffices.

       python3 tools/rename.py --write --from-table build/names-before.tsv
       python3 tools/names.py header
       python3 tools/gen_bytematch_names.py
       python3 tools/names.py check

   The script handles MP sources, MP headers, host tests and MP configuration. It skips
   member declarations and accesses, ordinary comments and string data. It updates assembler
   labels and the owner comments. A collision with an existing token stops the run before
   writing. Check the diff for local shadowing, preprocessor uses and typed declarations.
   `tools/rename.py --check` reports stale spellings without writing files.

3. Regenerate assembly and linker assignments, then check and rebuild. The checker accepts
   either the identifier or the address key. Follow the [carry instructions](../build/versions.md)
   after changing shared C and commit the refreshed source hashes.

       python3 tools/setup_asm.py --target mp_core
       python3 tools/resolve_symbols.py --target mp_core
       python3 tools/check.py --target mp_core src/mp_core/voice/quantize_pair.c voice_quantize_pair --no-context
       python3 tools/build.py --target mp_core
       sh tools/carry_us.sh
       python3 tests/check_repository.py
       python3 -m unittest discover -s tests

## Reading an older spelling

For an external reader that still expects address tokens, run
`python3 tools/rename.py --address-view build/port-view` with a fresh destination. This writes
only files that change, at their original relative paths. Read each path from that directory
if present and otherwise from the checkout. Apply this lookup before scanning markers,
assembly labels, overrides or release mappings. Keep the original `config/names.tsv` for
evidence. The export is disposable and neither game build uses it.

## Sources

- **open-rac-engine** ([github.com/manstie/open-rac-engine](https://github.com/manstie/open-rac-engine), GPL-3.0):
  a Ratchet character controller with reverse-engineering notes on R&C3 PAL and UYA NTSC-U Veldin;
  [`re/SCES-52456/symbols.toml`](https://github.com/manstie/open-rac-engine/blob/main/re/SCES-52456/symbols.toml)
  and [`re/SCUS-97353/symbols.toml`](https://github.com/manstie/open-rac-engine/blob/main/re/SCUS-97353/symbols.toml),
  and the functions its [`docs/research/`](https://github.com/manstie/open-rac-engine/tree/main/docs/research)
  notes describe by address (source `open-rac-engine docs/research/<file>`): confidence `high` and
  `medium` as descriptive, `low` as candidate.
- **UYA multiplayer research** (this project's own notes on PAL multiplayer, Bakisi Isles, 2026-11):
  the guber (network object) layer, the Siege Ranger (Galactic Ranger), Shock Droid, Ball Bot and
  turret classes. Each row's evidence starts with the function's Bakisi (level 40) address, the
  address the notes use, and ends with "Read in FILE.c" when the name was checked against this
  repository's matched C. Tiers: descriptive when the C was read (or the class registers the
  function by name, as the update / think / create triples do); candidate when only the notes or a
  `nonmatching/` draft back it, because the function is still assembly here. The layouts are in
  `include/structs/guber.h`.
- **UYA campaign research** (this project's own notes on the PAL campaign, 2026-10 and 2026-11):
  the hero's body switch (the Tyhrra-Guise), hits and damage masks, the enemies' targeting and the
  Infector's infection, the moby update loop, and the AI of the campaign's enemy classes, from
  tests in the running PAL game (PCSX2) and reads of its code. Each row's evidence starts with the
  level and address the notes use (Veldin, level 1, unless the class lives elsewhere), says
  "Live:" for what was seen in the running game, and was checked against the retail code at that
  place: the calls, the class ids and the offsets it states. Tiers: descriptive when this
  repository's matched C was read too ("Read in FILE.c"), or for a class's update function, which
  the running game showed at the moby's +0x64 and which retail only names in data; candidate for
  a function that is still assembly here.
- **rac1-decomp and rac2-decomp** ([OpenRAC](https://github.com/OpenRAC)): the same engine and
  libraries, so many functions have a twin there. A name comes from rac1's `config/names.tsv`
  (PAL v2.00, `SCES-50916`; its recovered and descriptive rows) or rac2's `include/names.h` and
  `symbol_addrs/usa/symbol_addrs.txt` (USA v1.01, `SCUS-97268`), and the source column names the
  file and the twin's address name there (`rac1-decomp config/names.tsv func_00121DC8`). Twins are
  found by code alone: each function becomes its sequence of opcode names (registers, immediates
  and targets masked), compared with difflib's ratio inside a size window. The evidence column
  gives the ratio, the ratio of the masked register sequences, both sizes, and whether the twin is
  unique both ways (no other function of either game as close). Tiers:
  - recovered: rac1's name is recovered there (the original identifier), the opcode and register
    sequences are identical, and the twin is unique both ways;
  - descriptive: the opcode sequence is identical and the twin unique both ways, 48 bytes or more
    (32 when the registers are identical too);
  - candidate: everything else down to a ratio of 0.90 (64 bytes or more when not identical), and
    every name held back above. Shapes that more than three functions of either game share are
    left out.
- **matched C** (this repository's own matched C): a symbol named from reading its matched
  C, the names of its callees and its call sites, without a test in the running game. The source
  column says `matched C`; the evidence says what the function takes and does, names its callees
  by their rows here, and ends with "Read in FILE.c". Tier: descriptive.
- **OpenSSL source** (OpenSSL 0.9.x, which the DNAS library in level 39 links): a level 39 function
  whose matched C follows a function of OpenSSL's public source (`openssl-0.9.6.tar.gz` from
  openssl.org; 0.9.4 where 0.9.6 builds the function from a macro) gets that function's name, in
  0.9.6's spelling (`des_encrypt`, not 0.9.7's `DES_encrypt1`). The evidence names the source file,
  quotes the comment on the matched C that identifies it, gives the library and function code its
  error call passes to `ERR_put_error` (func_L39_004BC6C8) where that code names the function in
  0.9.6's `*_F_*` defines, and ends with "Read in FILE.c". Tiers: recovered where the error code
  names the function; descriptive otherwise (DNAS's numbering differs from 0.9.6's for some codes,
  such as `SSL_write`'s 209 for 0.9.6's 208, so a code that disagrees does not count against the
  name); candidate where the name is also an identifier in `src/` (above), or where the function
  is still assembly here and its draft in `nonmatching/` is what was read.
- **phkmalloc source** (FreeBSD's phkmalloc, `lib/libc/stdlib/malloc.c` of FreeBSD 4.0): the DNAS
  library's allocator in level 39 is phkmalloc on a fixed arena, so its functions get phkmalloc's
  names (descriptive), from the code and the warnings it passes to `wrtwarning`. Its public calls
  are renamed in this build, and their own strings give the names (recovered): `malloc_func` is
  `" in _sce_dnas_malloc():"` where phkmalloc has `" in malloc():"`, and `_sce_dnas_malloc`
  reports `"call _sce_dnas_malloc_init() first."`. The evidence ends with "Read in FILE.c".
