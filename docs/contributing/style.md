# Code style

Short rules for C in `src/` and `include/`. If a rule would change the built bytes, the bytes win: keep the old form and
say why in a `KEPT` comment. [AGENTS.md](../../AGENTS.md) comes first where the two differ.

## Names

| What | Style | Example |
|---|---|---|
| Function | `snake_case`, system first | `moby_spawn`, `particle_free` |
| Function of the resident multiplayer code | with `mp` | `sound_reverb_request_mp` |
| NTSC-U's own function or data | with `_us` | `moby_spawn_us` |
| Global | `snake_case`, says what it holds | `moby_array`, `frame_counter` |
| Local variable, parameter | `snake_case` | `path_point`, `moby` |
| Type | `PascalCase` | `HeroWeaponRow`, `ParticleFireball` |
| Private data of a moby class | the class + `Vars` | `CrateUpdateVars` |
| Enum value, macro | `UPPER_CASE` with a shared prefix | `HERO_STATE_IDLE` |
| Unknown field | its offset | `unk_24` |
| Unknown function or data | its address | `func_L01_002F7800`, `D_001A8CFC` |

- A readable name is a row in `config/names.tsv` with evidence, never a `#define` by hand ([names.md](names.md)).
- Keep the spelling of recovered names and library names.
- Leave a thing unnamed rather than name it wrong.
- A struct field cannot have the name of a function or a global: the name headers would replace it. Add a `_` at the
  end (`state_`).

## Types

- `s8 s16 s32 u8 u16 u32 f32` from `include/common.h`. Take the width that the code loads and stores.
- Use a struct field, not a raw offset. A raw offset stays when the field changes the bytes, or when nothing shows what
  the object is ([raw-offsets.md](../research/raw-offsets.md)).
- One type has one definition. A type that two files use lives in `include/` ([includes.md](includes.md)).
- Each field has its offset in a comment in front: `/* 0x24 */ s16 timer;`
- No `typedef` of a pointer, and no macro that stands for a field.

## Comments

Every function has one or two short sentences: what it does, in the words of the game.

```c
/* Frees the particle and puts its slot back in the pool. */
```

- `/* */` only, full sentences, plain English. No dates, names of people or PR numbers.
- Say why, not what the line says already.
- Mark a guess with `(assumed)`.
- Credit lines such as "from rac2-decomp's `...`" stay as they are.

| Marker | Meaning |
|---|---|
| `/* BUG: ... */` | The game does something odd here. It stays, because the port must do the same. All are in [original_bugs.md](../game/original_bugs.md) |
| `/* KEPT: ... */` | A clearer form changes the bytes |
| `/* FAKEMATCH: ... */` | It matches, but the authors did not write it so. Listed in `config/fakematch.tsv` |
| `INCLUDE_ASM`, `ASM_FUNC`, `LINKER_REMNANT` | Not C, see [AGENTS.md](../../AGENTS.md) |

## Format

4 spaces, braces on the line of the statement, 120 columns, LF line ends.
