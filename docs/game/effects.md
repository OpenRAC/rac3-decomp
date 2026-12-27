# Effects

## Particles

Small sprites come from one pool of 0x800 particles of 0x40 bytes ([`particle.h`](../../include/structs/particle.h)).
The first half of a particle is the same for all: type, size, colour, texture, blend, life and place. The second half
belongs to the type, a member of `union ParticleData`.

**Spawning.** Each `particle_spawn_…` function makes one type. It takes a free particle and returns it, or 0 if the pool is
full, so callers must test the result. The pool gives up on far or many particles first: several spawn functions roll a
dice when the frame load is high.

**Updating.** `particle_update_all` calls the update function of each particle's type from `particle_update_table`, which
`particle_types_init` fills. The multiplayer programs change some entries, so a few types mean something else there.
Type 0x75 runs a function that the caller gives.

**Drawing.** `particle_draw_all` sends them after the mobys, in the effects layer. Each sprite faces the camera, except for
the streaks, which are drawn from a head to a tail.

Common types:

| Type | Spawned by | What it is |
|---|---|---|
| 0x0B | `particle_spawn_fireball` | a fireball that goes from one colour to another |
| 0x0D | `particle_spawn_dust` | dust |
| 0x17 | `particle_spawn_smoke` | dark smoke |
| 0x19 | `particle_spawn_spark` | a drop or spark that falls until it meets the world |
| 0x22 | `particle_spawn_bubble` | a bubble that pops at the surface |
| 0x2C | `particle_spawn_ember` | an ember that slows and falls |
| 0x2D | `particle_spawn_ripple` | a ring on water |
| 0x35 | `particle_spawn_sparkle` | a sparkle |
| 0x4A | `particle_spawn_jet` | a puff of a jet that can follow its owner |
| 0x55 | `particle_spawn_flame` | a flame |
| 0x59 | `particle_spawn_on_moby` | a sprite that sticks to a moby or its joint |
| 0x5B | `particle_spawn_glow` | a glow that can shed sparks |
| 0x61 | `particle_spawn_sprite` | a sprite with a start and an end size |
| 0x6F, 0x77 | `particle_spawn_ray`, `particle_spawn_streak` | a line from head to tail |
| 0x7E | `particle_spawn_debris` | a piece of debris |

## Emitters

A moby that gives off particles keeps an emitter in its pvars (`particle_emitter_update`): a rate, a shape and the
settings of the particles. Placed emitters have all of it in the level data, so one class can be smoke on one level and
water on another.

## Explosions

An explosion is a moby. `explosion_spawn` makes one, and its update function spawns the parts over a few frames: a flash,
a dome or a ring, fireballs, thrown sprites and smoke. `explosion_effects_spawn` also shakes the camera when the hero is
near. The damage is not part of the effect: the shot deals it (`blast_damage_apply`).

Breakables throw the parts of their own model: `moby_break_apart` shows one bangle in each new debris moby, and
`debris_update` lets it tumble and bounce.

## Lines and surfaces

These are drawn by callbacks ([render.md](render.md#draw-callbacks)) with shared helpers:

| Helper | Draws |
|---|---|
| `fx_beam` | a beam between two points |
| `fx_jagged_beam`, `arc_l05_ribbon_draw` | lightning |
| `ribbon_glow_draw`, `fx_ribbon_trail_draw` | a ribbon through a list of points: a bright core and a wide glow |
| `fx_billboards_draw` | squares that face the camera |
| `fx_sprite_draw_on_surface` | a square that lies on a surface |
| `fx_sphere_draw`, `fx_ring_spawn` | a sphere, a ring that grows |
| `fx_warp_disc` | a disc that bends the picture behind it |

## Screen effects

`glow_draw_blur` and `glow_draw_composite` copy the bright parts of the picture, blur them and add them again.
`eruptor_warp_draw` and `camera_screen_warp_draw` bend the picture by drawing it again in pieces. `screen_fade_*` fades to
black or white.

## Code

`src/levels/shared/particles/` and `src/levels/shared/effects/`; see [particles](code/particles.md) and
[effects](code/effects.md).
