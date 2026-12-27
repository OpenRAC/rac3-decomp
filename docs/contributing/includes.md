# Includes

## Folders

| Folder | What it holds |
|---|---|
| `include/` | `common.h` (types, macros), the assembler macros, and the helpers `vu0.h`, `cpu.h`, `assert.h`, `dnas.h` |
| `include/structs/` | Shared records: `moby.h`, `hero.h`, `mp_hero.h`, `enemy.h`, `particle.h`, `spline.h`, `camera.h` and others |
| `include/structs/<place>_records.h` | Smaller records of one system or one level |
| `include/pvars/` | Private data of the moby classes, by system and level |
| `include/enums/` | Named numbers, such as the states of the hero |
| `include/names/` | Written by `tools/names.py`. Never edit by hand |

## Order in a file

1. `common.h`.
2. The headers of `include/names/`. `tools/names.py apply` puts them in. They are macros, so they also change the names
   in the headers after them: a struct field must not have the name of a function or a global.
3. The struct and enum headers.
4. Helpers with assembly such as `vu0.h` can stand further down, before the function that needs them.

## What stays in the `.c` file

- Declarations of functions and globals. One symbol can need another type in another file to match, so there is no shared
  list of prototypes.
- `__asm__(".extern ...")` lines, which tell the assembler how to address a symbol.
- A struct that only this file uses.

## Adding a record

Add it to the header of its system. Give each field its offset, and keep the size when the code multiplies by it. Then
compile every file that includes the header, on both discs.
