# The Japanese and Korean versions

Two more discs are built from the same source. They are smaller targets than PAL and NTSC-U: both start from NTSC-U's
functions, and what does not match stays assembly.

| Version | Disc | ISO (yours, never committed) | C is compiled with |
| --- | --- | --- | --- |
| `jp` | Japan, `SCPS-150.84` | `baserom/SCPS_150.84.iso` | NTSC-U's options and `-DVERSION_JP=1` |
| `kr` | Korea, `SCKA-200.37` | `baserom/SCKA_200.37.iso` | NTSC-U's options, `-DVERSION_KR=1` and `-ffast-math` |

What the discs hold and how they differ is in [asian-discs.md](../research/asian-discs.md).

## Building them

NTSC-U must be built first ([versions.md](versions.md)), because most functions take its objects. Then, for each
version:

    python3 tools/levels.py --version jp dump         # baserom/jp/: the core programs and the 51 levels
    python3 tools/asian.py --version jp tables        # config/jp/: its functions and which NTSC-U function each one is
    python3 tools/asian.py --version jp objects       # build/jp/cobj/: the C that gives this disc's bytes
    python3 tools/asian.py --version jp files         # build/jp/whole/: the shared files that are compiled whole
    python3 tools/asm_build.py --version jp --c       # links every program and compares it with the disc
    python3 tools/asian.py --version jp assembly      # config/jp/assembly.tsv: what the build linked as assembly
    python3 tools/progress.py --version jp --write    # progress/jp/report.json

Run Japan's `tables` before Korea's, because Korea is lined up with Japan first. The needed toolchains are the ones of
the other versions. `$UYA_TOOLCHAIN`, `$UYA_RUNNER`, `$UYA_EE29`, `$UYA_EE296` and `$UYA_EEAS` name them.

`objects` keeps its results in `build/<version>/cobj/results.tsv`, also when it is stopped, so the next run only
compiles functions whose source changed. The functions it could not match are in `build/<version>/cobj/left.tsv` with
the first byte that differs.

## How a function gets its source

1. `tables` lines up the code of the disc with NTSC-U's, with all addresses masked, and writes
   `config/<version>/map.tsv`. The state is `same` (the same code), `changed` (other code in the same place) or `new`
   (no NTSC-U function). Korea is lined up with Japan first, because it has most of Japan's changes. Functions with the
   same code but for their calls are told apart by who calls them and what they call. A function that Japan left out
   and Korea has again is paired with NTSC-U's directly.
2. Where the order of the code does not show the pair, `config/<version>/pairs.tsv` names it, with the reason.
   Levels with the same code get the same pair: level 27 has a hero of its own on NTSC-U, but on the Korean disc it has
   the hero code of the other levels.
3. A `same` function uses NTSC-U's object. The linker's values are read from the disc.
4. Every other function is compiled again from the same source with the version's options. So is a function whose source
   names one of the two versions, because a call of another function does not show in the masked code.
5. Libraries that came compiled to the developers have the same code on every disc: libm, libc, libgcc, a part of `dme`
   and DNAS. `LIBRARIES` in `tools/asian.py` names them, and they are compiled without `-ffast-math`. DNAS functions
   also need the random words of their disc: `objects` writes those to `build/<version>/dnas_blocks.tsv` from your disc
   ([dnas.md](dnas.md)).
6. A `new` function has its C in `src/asia/`. `config/asia/functions.tsv` gives its place on both discs, and
   `config/asia/text_parts.txt` its options.

## Differences in shared C

A function that differs keeps one source. Small differences use the macros of
[`include/version.h`](../../include/version.h), others `#ifdef VERSION_ASIA`:

| Macro | Use |
| --- | --- |
| `VERSION_ASIA` | set for both versions |
| `ASIA_OR(asia, other)` | a value that both versions change |
| `ASIA_ONLY(text)` | a part that only they have, such as one more argument |
| `BY_VERSION(other, jp, kr)` | a value that is different on each |
| `KOREA_ONLY(text)` | a part that only Korea has |
| `GP_IN_KOREA`, `GP_COUNT_IN_KOREA` | a global that only Korea reads through `$gp` ([globals.md](globals.md)) |
| `PAD_CONFIRM`, `DISC_TOC_SHIFT`, `SKIN_COUNT`, … | values that many files share |

PAL and NTSC-U define neither version, so the text of their C stays the same. Still check both after a change: a
part outside of the `#ifdef` changes all four discs.

## What Korea shows about the source

`-ffast-math` turns a division by a constant into a multiplication, and that changes the last digit of a constant that
the compiler folded. So Korea shows which constants were written as an expression, and which one:

| Constant in the code | NTSC-U | Korea | Written as |
| --- | --- | --- | --- |
| 1.5707964 | `3FC90FDB` | `3FC90FDC` | `DEG_TO_RAD(90.0f)` |
| 0.34906584 | `3EB2B8C2` | `3EB2B8C4` | `DEG_TO_RAD(20.0f)` |
| 0.20943953 | `3E567751` | `3E567752` | `DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME` |
| 0.00029088822 | `3998825B` | `3998825C` | `DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME` |

The game's angles are in degrees, times pi / 180, and its speeds are amounts a second, times 1 / 60. No other way to
write them gives both discs' bytes: `x * pi / 180`, `x / 57.29578` and a constant in radians all differ on one of them.
`DEG_TO_RAD` and `NTSC_FRAME_TIME` are in [`include/common.h`](../../include/common.h).

A constant that is the same on both discs is a plain number in the source.

The option also shows how other parts were written. These forms give the same code on PAL and NTSC-U:

| Korea's code | Written as |
| --- | --- |
| `c.lt.s`, then the branch for "not less" | `(a < b) == 0`: gcc turns `!(a < b)` into `a >= b` |
| `c.le.s` in that place | `!(a < b)` or `a >= b` |
| `min.s`, `max.s` | `m = a < b ? a : b;` An `if` with an `else` stays a branch |
| a multiplication by 1 / x | a division by a plain number. A constant in a variable stays a division |
| one product of two constants | `x * a * b` in one expression |
| two products | `x * a` is in a variable of its own, or is the result of an inline function |
| the same register for a value before and after its limit | one variable: `v = v < 0.0f ? 0.0f : v;` |
| `min.s` with its two operands swapped | the same limit the other way round: `K < v ? K : v` |
| `sqrt.s`, then a multiplication by 1 / r | `d = sqrt_asm(d); ratio = d * (1.0f / r);` |
| a product with two constants that are not made one | the speed is in a variable |
| two registers for one global next to another | the two globals are one array: `x[0]` and `x[1]` |
| no `nop` in front of a loop where NTSC-U has one | no `do { } while (0)` around the lines, where NTSC-U has one |

A speed along an angle is the most common case. NTSC-U multiplies the speed by the frame time first. Korea does it with
the cosine and the sine, each in a variable of its own:

    way_x = fast_cos(angle) * NTSC_FRAME_TIME;
    velocity.x += way_x * speed;

So these places have two versions of the lines.

Some files of Korea were assembled by the SDK's `ps2as` instead of gcc's `as`. That one adds a `nop` between an `mtc1`
and a `div.s` by itself. `objects` tries both, with a count of the `nop`s that leaves this one out.

Korea has textures of format 0x14, with two four-bit indices per byte. The function that returns a texture's TEX0 word
sends them to video memory at once, and the other formats wait in the upload queue as on the other discs. That part is
in `#ifdef VERSION_KR` in `mp_effect_tex0` (`mp_core`) and in its copies in the other programs.

Most often, the original writes a value directly in the call that uses it, also a random number or a long product:
`spawn(&pos, rand_int(-2, 2), scale * 0.15f * 210000.0f)`. Code with a helper variable for each argument gives the same
bytes on PAL and NTSC-U, but not on the Korean disc.

## Progress

| | Functions done | Code | Data |
| --- | --- | --- | --- |
| Japan | 20,053 of 20,144 | 99.16% | 100% |
| Korea | 19,935 of 20,230 | 95.27% | 100% |

Every program of both discs is linked and equals the disc: what does not match in C is linked from assembly. The counts
include assembly that is assembly on every disc, as on PAL and NTSC-U ([building.md](building.md)). The reports come
from the committed `config/<version>/assembly.tsv`, so CI needs no disc. Run the steps above again after a change of the
C.

Korea's code number is lower than its function number because the largest functions are the ones left: they have the
most arithmetic, and one other order of operations under `-ffast-math` is enough.

## What stays assembly

- Library code that another library version was used for: parts of the network libraries. The two key tables of DNAS
  are assembly on every disc ([dnas.md](dnas.md)).
- Leftovers of removed functions, as on the other discs ([trailing-padding.md](trailing-padding.md)).
- Functions whose changed code is not matched yet: the rows `asm` of `config/<version>/assembly.tsv`.
