# What RAC3 shares with RAC2

Going Commando's engine is the parent of this one. Its decompilation,
[rac2-decomp](https://git.openrac.dev/OpenRAC/rac2-decomp), is a good lead for a field or a name that is
open here. It is a lead, not a copy: prove it in this game's code first.

(measured) means counted or read in both repositories, (assumed) means not proven. RAC2 is at revision
`c9ee228ce`. Addresses here are PAL's. rac2-decomp has the same page from its side,
`docs/research/shared-with-rac3.md`: it covers the equal functions, the math library and the moby record in
more detail. This page covers what helps here, the particles most of all.

## At a glance

| Part | The same? |
|---|---|
| Functions with equal code | 797 of RAC2's 7,443, or 249 of those above 100 bytes (measured) |
| Math library | The same order; 46 of 90 functions have equal code (measured) |
| Moby record | 0x100 bytes; every field that both name is at the same offset (measured) |
| Damage record | `MobyHit` here, `Impact` there: 0x40 bytes, a queue of 64 (measured) |
| Hero record | Same parts, moved: the state is at 0x2294 there and at 0x25C4 here (measured) |
| Particle record | The first 0x20 bytes are equal, and so are the types up to 0x6E, see below |

## Particles

Both games keep a pool of 0x40-byte records: 0x20 bytes that are the same for all types, then 0x20 bytes
that each type uses in its own way ([effects.md](../game/effects.md), `include/structs/particle.h`).

**The type numbers did not change.** RAC2 has the types 0x00 to 0x6E, and RAC3 adds 0x6F to 0x80 behind
them. The layouts of these types agree field by field (measured from the two sets of structs):

| Type | Here | In RAC2 (`include/structs/particles/`) |
|---|---|---|
| 0x02 | `ThreePhaseData` | `ThreePhase` |
| 0x10 | falling drop; the floor is `velocity.w` | `FallingDrop`, with a `floor_z` |
| 0x17 | smoke with four states | `FadingPuff` |
| 0x23 | falls until it hits something | `FallingDrop` of `falling_spark.h` |
| 0x2C | an ember | `DriftingCloud` |
| 0x3A, 0x51 | vents that throw damaging sparks | `BurstEffect`, `BurstEmber` |
| 0x43 | circles a moby and leaves a trail | `OrbitSpark` |
| 0x45 | stays on a point that `kind` picks | `Flicker`, with `mode` |
| 0x4A | puff of a jet, `JetPuffConfig` | `OwnerSpark`, `SparkDef` |
| 0x56 | `ParticleKeyframes` | `ParticleKeyframes` |
| 0x5C | burst with a delay | `DelayedSizeAlpha` |
| 0x61, 0x62 | size and alpha at an even rate | `FadingFall` |
| 0x63, 0x66 | sways as it falls | `FloatingDust`, `FallingSmoke` |
| 0x6A, 0x6B, 0x6C | smoke of embers and fires | `Flying`, `DriftMotion`, `ColorChanging` |

Things to watch for:

- In type 0x6C the two games name the vectors the other way round: `drift` at 0x00 here is `velocity` there,
  and `velocity` at 0x10 here is `drift` there. The offsets and the use are the same.
- One RAC2 word can stand for two of ours. Both games have a `FallingDrop`, for types 0x10 and 0x23.
- RAC2's `attacker` is called `hit_kind` in the vents; here the value reaches the damage queue as the
  attacker. Which name is right in RAC2 is not checked.
- Lengths in frames can differ. The PAL and NTSC-U programs of this game already differ, because PAL scales
  them by 5/6.

## Names

Names that agree in both games are the safest. Three names here look wrong next to RAC2 (assumed):

| Here | RAC2 | Why |
|---|---|---|
| `fast_subtract_rotations_cf` (`func_L01_0040E020`) | `fast_dec_byte_timer` | Equal code, and its callers use it as a timer |
| `func_0038D098`, `func_0038D0B0` | `FastCos`, `FastSin` | Same size and same place in the library |
| `moby_lights_apply` (`func_003E0B10`) | `shrub_process_render_data` | Equal code; one of the two names is wrong |

## What is different

- **The compiler.** This game uses SN's GCC 2.95.3, RAC2 GNU EE-GCC 2.9-ee-991111b. C that matches there may
  need another shape here.
- **The programs.** The front end is a program of its own here (`frontbin`), and `boot_elf` has a second copy.
- **Multiplayer.** Everything in the `_mp` functions, the network code and the squads is new.

## How to use RAC2

1. Find the function there: `python3 tools/xgame_index.py query rac3:func_XXXXXXXX`, or by size and
   fingerprint in the two `config/levels/functions.tsv`.
2. Read both bodies. Equal shape alone can be chance.
3. Take the name or the field, and check each offset in this game's code.
4. Build, because a struct can change the code that the compiler makes.
5. Say in the evidence column of `config/names.tsv` where it came from.
