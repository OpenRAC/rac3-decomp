# Code index: particles

Every file with functions of this system, with one line about the main function of each. How the system works is in
[effects.md](../effects.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/particles/`

| File | Functions | What it has |
|---|---:|---|
| `destructible_part_update.c` | 1 | Update of one destructible machine part: state 0 sets it up (state 1, hidden flags, health at pVar +0x4) and hooks its light. |
| `droid_spawner_drip_particles.c` | 1 | While the spawner is active, emits `droid_drips_per_frame` falling particles per frame from its model point `droid_drip_model_point`, jittered sideways by `random_flat_direction` and given a small downward speed (1.5..2.5 x 0.02). @param moby the spawner. |
| `particle_burst_update.c` | 20 | Update of a burst part (particle type 0x5C): after its delay, for the first grow_frames it moves from its starting size toward the middle size and half alpha, then on to the end size and alpha 0, moving all the while. |
| `particle_emitter_update.c` | 1 | Adds the emitter's rate to its accumulator and spawns one particle, owned by the given object, for each whole unit, with a random life between its limits. |
| `particle_falling_update_mp.c` | 1 | Updates a type 35 particle according to its state: it flies freely, or ends where a line test hits the world or where it drops below a height (probably water), spawning a splash-like particle there in some cases. |
| `particle_glow_update.c` | 1 | Update of the glow (particle type 0x5B): lerps its color over its life, moves it under gravity and with moving platforms, and either sheds a fire puff on odd frames or damps its velocity. |
| `particle_l30_spawn_custom.c` | 1 | Spawns a type 0x78 particle, which runs its own routine each frame (the function at handler+0x14), with a life rounded to a multiple of 4 frames and a random seed; runs the routine once at once with bit 0 of the state byte set. |
| `particle_on_moby_update.c` | 5 | Update of the sprite on a moby (particle type 0x59): keeps it at its offset from the moby or joint, fades it by how much the chosen axis faces the camera, applies its size rate and spin, and pulls it toward the camera. |
| `particle_spawn_burst.c` | 1 | Spawns one part of a burst (particle type 0x5C) just in front of pos toward the camera. |
| `particle_spawn_custom.c` | 1 | Spawns a type 0x75 particle, which runs its own routine with the given data, calls that routine once with a first-frame flag set and returns the particle, or 0. |
| `particle_spawn_drift_mp.c` | 1 | Spawns a type 60 particle with a position, velocity, color, lifetime, roll and size. |
| `particle_spawn_drifting_puff_mp.c` | 1 | Spawns a type 66 particle that lasts 4 frames with one of two textures and a small random horizontal velocity; a color of -1 picks gray with a random low alpha. |
| `particle_spawn_ember_mp.c` | 1 | Spawns a type 109 particle (probably an orange ember) with random roll, lifetime, alpha and shade. |
| `particle_spawn_fading_sprite.c` | 1 | Spawns a type 0x7D sprite particle whose size goes from size to end over its life, with a start and an end color and a random spin. |
| `particle_spawn_fire_puff.c` | 1 | Spawns a type-0x0F particle, the fire and smoke puffs that shrink, lerp to an end colour and fall (open-rac-engine docs/research/effects.md). |
| `particle_spawn_fireball.c` | 1 | Spawns a type 11 particle whose velocity is `vel` plus a random offset of length `jitter`. |
| `particle_spawn_glow.c` | 1 | Spawns a glow (particle type 0x5B) that goes from color to end_color over life frames, flying with velocity under gravity; with sheds_sparks set it throws off fire puffs. color -1 for blend means 0x48, and texture index -1 the first entry. |
| `particle_spawn_glow_2.c` | 1 | Spawns a type 91 particle with a position, velocity, color, lifetime, size and pull (`g` times 0.0004); a texture or blend of -1 takes the default. |
| `particle_spawn_growing_mp.c` | 1 | Spawns a type 22 particle that starts at a fifth of `size` and is given the per-frame step that grows it to `size` over `frames` frames. |
| `particle_spawn_icon.c` | 1 | Creates a type 0x29 particle at pos, belonging to owner, with a texture from a table, a color and a size. |
| `particle_spawn_jet.c` | 1 | Spawns a type 74 particle with color and lifetime taken from a descriptor. |
| `particle_spawn_on_moby.c` | 1 | Spawns a sprite (particle type 0x59) at an offset from a moby, or from one of its joints, or at a fixed position with no moby. face_mode picks the axis that fades it when turned away, camera_pull moves it toward the camera and size_rate scales its size each frame. |
| `particle_spawn_packed_frames.c` | 1 | Spawns particle type 0x6C with two vectors, random packed frame numbers and four motion bytes in units of 1/128 (each picked at random when passed as 0). tex 1 to 14 fixes the upper nibble, which also sets the alpha. |
| `particle_spawn_pulled_puff_mp.c` | 1 | Spawns a type 99 particle (probably smoke) with random size, roll, spin and pull. |
| `particle_spawn_rain_streak.c` | 1 | Spawns one particle of system 0 at pos, heading along vel. type 0, 1 or 2 picks how far it travels, how opaque it is and its texture. |
| `particle_spawn_ripple.c` | 64 | Spawns a water ripple (particle type 0x2D) drifting slowly in a random direction across. color -1 picks grey with a random low alpha; height, if not null, is a surface the ripple stays on; growth is added to its size each frame. |
| `particle_spawn_ripple_2.c` | 1 | Spawns a type 45 particle that lasts 4 frames with a small random horizontal velocity; a color of -1 picks gray with a random low alpha. |
| `particle_spawn_smoke_puff.c` | 18 | A type 4 particle, a smoke puff at position drifting at velocity, growing from base_size to base_size + size_growth (x 1000) over its life and fading from rgba to end_rgba; added if added is set, else blended. |
| `particle_spawn_smoke_puff_2.c` | 1 | Spawns a type 4 particle at a position with a second vector (probably its velocity), color and lifetime; the last argument picks blend 0x48 over 0x44. |
| `particle_spawn_snowflake.c` | 1 | Spawns one particle of system 0x49 at pos carrying the vector vec, in one of two kinds (opacity, size and texture differ) with a random spin. |
| `particle_spawn_spark_mp.c` | 1 | Spawns a type 27 particle with a position, velocity, color and size; `val` is stored twice in its data. |
| `particle_spawn_spin.c` | 1 | Spawns a type 0x30 particle at pos moving at vel, with a life in frames, size, color (it starts transparent) and spin. |
| `particle_spawn_still_mp.c` | 1 | Spawns a type 59 particle. |
| `particle_spawn_three_phase.c` | 1 | Spawns a type 2 particle that fades in at its start velocity and size, blends velocity, size and color to the end values, then fades out. |
| `particle_spawn_type_21_mp.c` | 1 | Spawns a type 21 particle with a position, velocity, color, lifetime and size. |
| `particle_spawn_type_40_mp.c` | 1 | Spawns a type 40 particle with a random one of eight textures and a size proportional to `scale`/32; kinds below 5 get a random size and lifetime, others fixed ones. |
| `particle_spawn_type_42_mp.c` | 1 | Spawns a type 42 particle with a random one of eight textures; kinds below 5 get a random size and lifetime, others fixed ones. |
| `particle_spawn_type_56.c` | 1 | Spawns a type 0x56 particle described by a spec: random color and size from its ranges, a random head start along the direction and a velocity scaled by that. flag picks blend 0x48 over 0x44. |
| `particle_spawn_type_82_mp.c` | 1 | Spawns a type 82 particle with a random one of eight textures; kinds below 5 get a random size and lifetime, others fixed ones. |
| `particle_spawn_velocity_sprite.c` | 1 | Spawns a particle of type 0x1B at pos with velocity dir, the given color and size, and a3 stored twice (probably its lifetime). |
| `particle_spray_along_axis.c` | 1 | Sprays particles from pos, their velocities spread around the first of the three axis vectors at axes along the other two. |
| `particle_type16_spawn_mp.c` | 1 | Spawns a type 16 particle with a position, velocity, color, lifetime, texture variant and size, and records a height 0.5 below the start. |
| `particle_type_34_spawn_mp.c` | 1 | Spawns a type 34 particle with random size, roll, lifetime, angle and speeds. |
| `particle_type_64_spawn_mp.c` | 1 | Spawns a type 64 particle with a position, velocity, lifetime, size, color and two float parameters, and a random roll. |
| `particle_types_init.c` | 4 | Fills particle_update_table, the update routine of each particle type. |
| `particle_update_attached_mp.c` | 1 | Updates an attached particle: holds it at a joint or offset of its owner moby and, when a facing axis is set, scales its alpha by how much that axis faces the camera. |
| `particle_update_blend_gravity_mp.c` | 1 | Updates a type 127 particle: blends its color over its life, moves it by its velocity, applies gravity, and advances its roll and size. |
| `particle_update_blue_fall_fade_mp.c` | 1 | Updates a type 128 particle in three stages: it blends from gray toward blue, then falls until it reaches its floor height, then fades out and is freed. |
| `particle_update_color_size_blend_mp.c` | 1 | Updates a type 52 particle: blends its color and size from the start values to the end values as its lifetime runs down, then frees it. |
| `particle_update_damaging_fragment_mp.c` | 1 | Updates a type 124 particle (probably a burning fragment): fades and resizes it over its life, moves it and settles it on its floor height, sometimes sheds smoke or sparks, and can damage what it touches while still visible. |
| `particle_update_damped_up_accel_mp.c` | 1 | Updates a type 44 particle: fades its alpha over its life, moves it, accelerates it along the up direction, damps its velocity, and advances its roll and size. |
| `particle_update_drift_follow_mp.c` | 1 | Updates a type 60 particle: moves it by its velocity (relative to its target in follow mode 1), frees it when it leaves the 2 to 1021 world box or its lifetime ends, and fades its alpha out once under 250 frames remain. |
| `particle_update_ember_mp.c` | 1 | Updates a type 109 particle: it moves, grows, slows, is pushed up or down along the up direction depending on its red channel, darkens toward black, and is freed when its alpha counts down to 0. |
| `particle_update_fire_puff.c` | 42 | Updates a type-0x0F fire or smoke puff: ages it, shrinks its size and lerps its color by the life left, then moves it under gravity. |
| `particle_update_fire_smoke.c` | 50 | Update of particle type 0x6C: moves it by its acceleration direction and its eased velocity, spins it and blends color and size. |
| `particle_update_follow_target_mp.c` | 1 | Updates a type 59 particle: in follow mode 1 places it at its target's position plus the stored offset, and frees it when its lifetime ends. |
| `particle_update_gray_fall_fade_mp.c` | 1 | Updates a type 126 particle in three stages: it shifts between two grays, then falls until it reaches its floor height, then fades out and is freed. |
| `particle_update_gray_wobble_mp.c` | 1 | Updates a type 99 particle: damps and pulls its velocity, wobbles it every tenth tick, and fades it over the last part of its life, in dark or light gray depending on the fade length. |
| `particle_update_planet_gravity_mp.c` | 1 | Updates a type 97 particle: steps its alpha, moves it by its velocity, pulls that velocity down (along the planet's up where gravity is not along z), and advances its roll and size. |
| `particle_update_stick_on_hit_mp.c` | 1 | Updates a type 25 particle: moves it by its velocity, stops it and doubles its size if a line test hits the world, otherwise applies its pull to the velocity, and fades its color channels. |
| `particle_update_swirl_to_target_mp.c` | 2 | Updates a type 78 particle: grows its size and fades its alpha over its life and moves it. |
| `particle_update_table_init_mp.c` | 1 | Fills the multiplayer levels' particle table `particle_update_table_mp` with the per-frame update routine of each particle type, indexed by type. |
| `particle_wobble_fade_update_mp.c` | 1 | Updates a type 121 particle: damps and pulls its velocity, wobbles it every tenth tick, fades it over the last frames of its life and spins it. |
| `puff_emitter_update.c` | 1 | Particle emitter: every 25 to 75 frames sprays a puff from one of two offsets, chosen at random. |

## `src/boot_elf/text/particles/`

| File | Functions | What it has |
|---|---:|---|
| `add_pool_particle.c` | 8 | Copies a particle template into the first free slot of the particle pool (350 slots of 0x50 bytes) and tags it with its owner. |
| `spawn_exhaust_particle.c` | 1 | Spawns one exhaust particle for a moby from a start and end point, with random color blend, size, spin and lifetime, after first tinting the moby's existing particles toward 0x502020. |
| `spawn_streak_particle.c` | 3 | Spawns a streak particle at a position, moving with the given velocity; its second end is offset along the velocity by a random factor, and it is removed once it climbs 5 units above where it started. |
| `update_particles.c` | 4 | Updates every particle that belongs to owner: fades its alpha with remaining life, shifts its color toward fade_color, spins it, grows it if flagged, moves it with a 1% drag per frame and frees it when its life runs out. |

## `src/frontbin/particles/`

| File | Functions | What it has |
|---|---:|---|
| `update_particles.c` | 2 | Binds to the IOP RPC server 0x11, retrying until it is there, and asks it for the destination buffer's address and size. |
