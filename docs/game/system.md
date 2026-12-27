# Start, loading, controllers, tools

## From power on to a level

1. The loader (`i5bootn`'s code) unpacks the main program and jumps to it.
2. `boot_main` reads the arguments, then runs `frontend_run_boot`: language, video mode, first screens.
3. When a program ends, `boot_main` installs the next from the image that was loaded and calls its entry point. This goes
   on for ever: front end, level, level, front end.
4. A level's program starts with `main_loop`. It clears its memory, loads what the player's items need
   (`wrench_load`, `clank_texture_load`), then the level itself.

## Loading a level

`level_load_core` unpacks the core data of the level: textures, collision, the classes of mobys, ties and shrubs.
[`LevelIndex`](../../include/structs/level_file.h) at its start says where each of them is. RAC1 has the same index up to 0xA4.
`level_load_gameplay` then reads the gameplay data onto the level's heap: settings, texts, mobys, paths, rails, volumes,
occlusion. After a death only the second part is loaded again, and mobys recorded as destroyed stay away.

Large levels are cut into chunks. `level_chunk_load` changes the ground and its collision behind a fade when the hero goes
to another part, and `chunk_visibility_apply` hides the objects of the other parts. The files are packed; the
decompressor is in the core.

## Memory

There is no general `malloc` in a level. Each large thing has a place: a table of memory slots (`init_memory_slots`), a
heap for the level data that only grows, a pool of blocks of 64 bytes for pvars (`moby_pvar_alloc`), and seven
buffers for menus and loading (`buffer_pool_init`). The first 16 KB (scratchpad) are fast memory inside the processor, and
functions use fixed places in it for a short time.

## Controllers

A pad has a record with the buttons that are held, those that were just pressed, the sticks, and a ring of the last
frames. Level code reads bits such as these:

| Bit | Button | Bit | Button |
|---|---|---|---|
| 0x0001 | L2 | 0x0100 | Select |
| 0x0002 | R2 | 0x0200 | L3 |
| 0x0004 | L1 | 0x0400 | R3 |
| 0x0008 | R1 | 0x0800 | Start |
| 0x0010 | Triangle | 0x1000 | Up |
| 0x0020 | Circle | 0x2000 | Right |
| 0x0040 | Cross | 0x4000 | Down |
| 0x0080 | Square | 0x8000 | Left |

`rumble_start` plays a pattern of up to eight steps on the motors of a pad.

## Collision

`coll_line` tests a line, and `coll_sphere_cast` a moving ball. Both test the ground, the ties and the mobys that have
collision. The result is in a global record: the point, the normal, the material and the moby. A material number says what
the ground is, for the sound of steps, for damage and for slipping.

## Numbers

Vectors are four floats, and much of the math uses the vector unit VU0 through a few inline helpers
([`vu0.h`](../../include/vu0.h)). Angles are in radians. `rand_int`, `rand_float` and `rand_range` share one random
generator.

## Code

`src/boot_elf/core/` (kernel, disc, libraries), `src/boot_elf/text/system/`, `src/levels/shared/system/`; see
[system](code/system.md), [collision](code/collision.md) and [math](code/math.md).
