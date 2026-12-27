# Clean up matched code

How to make matched C easier to read without changing a byte. It has the same rules as the page of this name in
rac1-decomp and rac2-decomp, fitted to the 49 level programs and two discs here. Read [style.md](style.md) first.

## The one rule

**The bytes win.** A clean-up changes names, types, comments and layout of the source, never the built programs. If the
clean form changes one byte on one disc, keep the old form with `/* KEPT: reason */`.

## What stays

- Which functions share a file, their order, and the order of data. A file is one object of the original build.
- The `localdecomp` markers with their address keys, and the names inside `__asm__(".extern ...")`.
- `LINKER_REMNANT`, `INCLUDE_ASM`, `ASM_FUNC`, `FAKEMATCH` and credit lines.
- The flags in `text_parts.txt`.
- What the game does wrong. Mark it with `BUG:` and do not repair it.
- The path of a file, except with `tools/move_src.py` ([layout.md](layout.md)).

Do not add `volatile`, assembly, register pins or code that only exists to get a match.

## What you may change

| Change | Watch out for |
|---|---|
| Comments | nothing, but check anyway |
| A name | goes through `config/names.tsv`, see [names.md](names.md) |
| `*(s32 *)(p + 0x24)` to `p->timer` | same offset, same type |
| A local struct to the shared one | the same size when it is in an array or on the stack |
| A number to an enum value | same type |
| `s32` to `u32`, adding `const` | often changes the bytes |

## Types and structs

Work from the shared record to the single file:

1. Look in `include/structs/` and `include/pvars/` first. The record is probably there.
2. Prove each offset in the code of this game. RAC1 and RAC2 are good for ideas
   ([shared-with-rac2.md](../research/shared-with-rac2.md)), but fields moved.
3. A field that nothing explains is `unk_XX`.
4. Two uses with a different type at one offset get an anonymous `union`.

What the compiler does with a struct instead of a raw address:

- `p->a` and `*(s32 *)(p + 0x24)` build the same code in nearly all cases.
- **An indexed address is different.** `base + i * 0x100` on a number and `&array[i]` on a struct can swap the two
  operands of the add. Those places keep the old form.
- **A pointer that was a number** (`s32 moby`) can pick another register when it becomes a pointer. Change the
  parameter and look at the result; if it moves, cast once at the top or keep it.
- A 16-byte copy needs a type with 16-byte alignment (`vu0_v4`). A struct copy of four floats is four moves.
- 64-bit fields are `long`, because `long long` is aligned to 16 bytes here.
- A field with the name of a name macro does not compile. Give the field a `_` at the end.

## Private data of mobys

Each class has one struct in `include/pvars/`, named after its update function. The first words are often pointers to
shared blocks ([pvars.md](../game/pvars.md)). A block in a header is shared by all files of the class, so a change there
needs a check of all of them.

## Both discs

One source in `src/` builds PAL and NTSC-U where the code is the same. `src/us/` has only what differs. When you clean
a PAL file, look for its twin in `src/us/` at the same path and give it the same types, names (with `_us`) and comments.
Offsets can differ between the discs, most of all in the hero and the multiplayer records.

## How to work

1. Take one folder or one record, not a bit of everything.
2. Build the old state first, so there is something to compare with.
3. Do one kind of change at a time: types, then names, then comments.
4. Compile each changed file before and after and compare the code and the relocations.
5. For a changed header, check every file that includes it.
6. When a file differs, find the one access that does it and keep only that one in the old form.

Tools that rewrite many files are fine. Each file they write still has to pass the check on its own, or it goes back.

## Check

| What | Command |
|---|---|
| NTSC-U from the shared C | `TOOLCHAINS=<dir> JOBS=<n> sh tools/carry_us.sh` |
| The core programs | `python3 tools/build.py --target all` |
| The levels | `python3 tools/build_levels.py --setup` |
| Names | `python3 tools/names.py check` |
| Reports | `python3 tools/progress.py --check` |
| The repository | `python3 tests/check_repository.py` |
| The tools | `python3 -m unittest discover -s tests` |

A check that did not run is not a pass. Say in the pull request what ran, what it printed and what did not run.
