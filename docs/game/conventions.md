# Conventions

## 1. Names

The code uses readable names, and the build uses address names. The headers in `include/names/` are generated from
`config/names.tsv` and turn one into the other with macros ([names.md](../contributing/names.md)).

| Name | Meaning |
|---|---|
| `func_XXXXXXXX`, `D_XXXXXXXX` | a function or data of the core or the front end, by its address |
| `func_LNN_XXXXXXXX`, `D_LNN_XXXXXXXX` | the same for level NN. Code of many levels has the number of the first that has it |
| `name_XXXXXXXX` | the same thing declared in another way in this file |
| `D_XXXXXXXX_sda` | data reached through the small-data pointer |
| `…_mp` | the copy of the multiplayer game |
| `…_us` | only on the NTSC-U disc |
| `…_l13`, `…_l13_…`, `…_florana` | the copy that one level has |

Names say the thing first and the action last: `crate_update`, `particle_spawn_dust`.

## 2. Types

`s8` to `u32` and `f32` from [`common.h`](../../include/common.h). `vu0_v4` is a vector of four floats that starts at a
multiple of 16. Records of the game are in `include/structs/`, those of moby classes in `include/pvars/`. A struct has the
offset of each field in a comment, and fields that nobody understands are `unk_XX`.

A struct named `…Record` or `…Record2` in a `*_records.h` header was made from the offsets that the code of that folder
uses. It is right in its offsets and types, but nobody has found its real name yet.

## 3. Markers in comments

| Marker | Meaning |
|---|---|
| `localdecomp:start`, `localdecomp:end` | which function of the disc this C is. Tools read them, so they stay |
| `(assumed)`, "probably" | the code does not prove it |
| `BUG:` | a mistake of the original game ([original_bugs.md](original_bugs.md)) |
| `KEPT:` | an odd form that stays because the clean one gives other bytes |
| `FAKEMATCH` | C that gives the right bytes but surely was not written like this |
| `LINKER_REMNANT` | a piece of dead code that the linker left |
| "from rac2-decomp's …" | where the C comes from. This is credit and stays |

## 4. Units

| What | Unit |
|---|---|
| place, distance | world units, about a metre (assumed). Ratchet is 1.3 to 2 high |
| angle | radians. Yaw 0 looks along +x, z is up |
| time | frames: 50 a second on PAL, 60 on NTSC-U |
| speed | units per frame |
| colour | red in the lowest byte, then green, blue, alpha. 0x80 is 1 |
| bolts | whole numbers, at most 99,999,999 |

## 5. PAL and NTSC-U in one source

A shared file is compiled for both. Where the difference is small it stands in an `#if`; where it is large, `src/us/` has a
file with the same path. A constant such as `5.0f / 6.0f` or `1.2f` often turns 60 Hz into 50 Hz.

## 6. Verifying a change

1. Build the file and compare its object with the one before: no instruction may differ.
2. Build all programs and levels that have the file: each must print `MATCH` ([building.md](../build/building.md)).
3. Run `python3 tools/names.py check`, `python3 tools/progress.py --check` and the tests.
4. Do the same for NTSC-U ([versions.md](../build/versions.md)).
