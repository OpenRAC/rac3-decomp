# Names

Every symbol keeps its address name: `func_XXXXXXXX` in the core programs, `func_LNN_XXXXXXXX` in
level code, `D_XXXXXXXX` / `D_LNN_XXXXXXXX` for data. The build and the tools read the address (and
level) out of that name, so it is what `INCLUDE_ASM` and the `localdecomp` markers name, what C
declares and what the linker sees.

Readable names sit alongside, as a lookup table. They are **not** used in C: `#define` aliases are not allowed in matched C (AGENTS.md), so no source file or header includes `names.h`:

| File | What it is |
| --- | --- |
| `config/names.tsv` | one row per named symbol: its name, tier, source (Sources, below), the evidence for the name, and other names it has been given |
| `include/names.h` | generated from the table (`#define hero_update func_L01_004EE4E0` lines) for every row that is not a candidate; a reference list only, never included |
| `tools/names.py` | `header` (table to `names.h`), `check` (the table is valid and `names.h` current; `tests/check_repository.py` runs it), and lookup: `python3 tools/names.py func_L01_004EE4E0` or `... hero_update` |

C keeps the address name everywhere: definitions, bodies, markers, `INCLUDE_ASM`, `extern` declarations and prototypes. Use `python3 tools/names.py` to look a name up while reading or writing code.

## Tiers

| Tier | In names.h | Meaning |
| --- | --- | --- |
| recovered | yes | the original identifier |
| descriptive | yes | a name with evidence: read in the code and checked in the running game, or read in the code |
| candidate | no | weaker (inferred, or a library name seeded from another game's build), or held back (below) |

A name is given to one symbol only. Held back as candidates for now:

- names that are already identifiers in `src/` or `include/` (`memcpy`, libgcc's soft-float
  helpers): a macro would rename those uses too;
- front-end functions (catalogue kind `frontbin`/`boot_elf`): their name is frontbin's address,
  and boot_elf's copy of the front end is at other addresses, so one macro cannot name both yet.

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
- **matched C** (this repository's own matched C): a level function named from reading its matched
  C, the names of its callees and its call sites, without a test in the running game. The source
  column says `matched C`; the evidence says what the function takes and does, names its callees
  by their rows here, and ends with "Read in FILE.c". Tier: descriptive (a front-end function stays
  a candidate, above).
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
