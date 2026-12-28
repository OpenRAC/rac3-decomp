# Data in C

The initialised data of the programs has C files too: `src/data/`. Each block of data is an array with
the name that the code uses for it:

```c
f32 hero_run_speed[] = {
#include "data_inc/D_001D9A40.inc"
};
```

The values are game data, so they are not in the repository ([LEGAL.md](../../LEGAL.md)).
`tools/data_in_c.py verify` reads them from your own disc, writes the include files into
`build/<version>/data/`, compiles the blocks with the game's compiler and compares every section with
the disc. So a match here proves the name, the type and the place of each block. It does not prove
that the values were found without the disc. rac1-decomp counts its data in the same way.

## Commands

After a build of PAL and NTSC-U ([building.md](building.md), [versions.md](versions.md)):

```sh
python3 tools/data_in_c.py --version pal places    # where each named block is in each program
python3 tools/data_in_c.py --version us places    # and jp, kr (asian-versions.md)
python3 tools/data_in_c.py --version pal verify    # compile, compare, write progress/data.tsv
python3 tools/data_in_c.py --version us verify
python3 tools/data_in_c.py check                   # no disc: the table, src/data/ and the names agree
```

After a rename, `python3 tools/data_in_c.py rewrite` writes `src/data/` again with the new names. After
new `extern` declarations in the code, run `places` for both versions and then `split`. Do not
edit the files in `src/data/` or `config/data_in_c.tsv` by hand.

## Blocks

- A block starts at an address that the code names and runs to the next one. The blocks of a section
  cover each of its bytes once. When the code names the second field of a struct, the struct is two blocks.
- One file serves every disc and every level that has the block. `verify` leaves out a block that
  a program does not have.
- The type is the one that the code declares, when the values fit it. Structs, pointers and 64-bit
  numbers are `u32` words.
- A file's folder is the program, or the level, or `levels/shared` for data of more than one level.
  Its name is the folder of the code that uses the data. `unnamed.c` has the blocks that only
  library or assembly code refers to.
- When two blocks have the same readable name, both keep their `D_` label.

The build of the programs does not use these files. It still takes the data sections from the disc.

## What counts

`progress/data.tsv` has the size of each section and the bytes that match, by disc and program.
`tools/progress.py` puts the sums into the reports as `matched_data` and `matched_data_percent`: one
number for the disc, and one for each program and level. A level's data counts in every level
that has it, because the bytes of every level are compared.

| Disc | Bytes | Match |
|---|---|---|
| PAL | 17,651,943 | 100% |
| NTSC-U | 17,650,159 | 100% |
| Japan | 18,267,830 | 100% |
| Korea | 18,983,121 | 100% |

Counted: `.lit`, `.data`, `core.data`, `core.rdata`, `core.lit`, `.rodata`, `lvl.vtbl`, `lvl.camvtbl` and
`lvl.sndvtbl`. Not counted, as in rac1-decomp: `.vutext` (vector unit programs), `legal.data` (a
picture), `mc1.data` (two driver files for the I/O processor), `.reginfo` and `patch.data`.
