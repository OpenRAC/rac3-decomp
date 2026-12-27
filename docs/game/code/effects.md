# Code index: effects

Every file with functions of this system, with one line about the main function of each. How the system works is in
[effects.md](../effects.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/effects/`

| File | Functions | What it has |
|---|---:|---|
| `allocate_owned_effect_particle.c` | 2 | Takes a free particle out of 320 for emitter `source` and returns it, or 0 if none is free or that type already has 149. |
| `burst_jet_emitter_spray.c` | 1 | Emits two bursts of particles from random points on the moby, thrown against its third axis with some scatter, then counts down the remaining bursts at pvars +4 and sets the next delay (90 to 180 frames at 60 Hz). |
| `charge_orb_spawn_smoke_ring.c` | 1 | Spawns a ring of smoke particles around the moby, in the plane facing the camera, all moving outward. |
| `comet_end_fx.c` | 39 | The end of the agents' comet: plays sound 0, throws 24 sparks in a ring around the flight direction, spawns 24 more effects at pos with speeds rising from 0 to 1.5, and stores the unit direction at the start of the comet's pvars. |
| `debris_and_smoke_burst.c` | 2 | When a point is in view (sphere test, radius 128), emits count bursts: smoke puffs (smoke_puff_burst) or, on one in four on the normal maps, a debris chunk (debris_chunk_spawn). @param pos the position. @param count the number of bursts. @param scale debris speed scale. @param lo smallest debris size factor. @param hi largest debris size factor. |
| `debris_init.c` | 19 | Sets up a debris moby's variables: velocity, spin quaternion, gravity (per second squared), lifetime in frames, bounce sound and mode. |
| `debris_l13_update.c` | 1 | Update of a tumbling debris piece: it falls and spins about its center, bouncing off the world, until it blows up (state 2) or times out and fades (states 1 and 3). |
| `debris_l19_piece_update.c` | 1 | Update of a flying piece: moves it by its velocity under gravity, spins it, and removes it when the counter runs out. |
| `debris_on_hit_update.c` | 1 | When anything hits the moby, throws its debris pieces and removes it. |
| `debris_spawn.c` | 1 | Spawns a piece of debris (class 0x1A50) at position, moving at velocity, drawn at its class's scale times scale and falling at gravity; smoke kind 3 picks one of the three at random; smoke_colours 0 gives four greys at alpha 0x2F. |
| `debris_update.c` | 9 | Updates a piece of debris: tumbles and moves it, optionally bouncing off the world at 0.76 of its speed, applies a pull scaled from its pvars, sheds particles and shrinks it over the last quarter of its life. |
| `deployable_10a9_trail_mp.c` | 1 | Spawns the deployable's exhaust: a line of ember particles from the previous position to the current one, thrown along the hero's vector, and early in its life sometimes one extra falling particle. |
| `destructible_burst_effects.c` | 2 | When the machine is on screen (`point_in_view`, 64) throws a ring of sparks and smoke above it (z 1.9 for level 0x2D, else the table value) and makes the two linked parts (pVar +0x8 and +0xC) with health left spark as well. @param moby the machine. |
| `destructible_spark_burst.c` | 1 | When the moby is on screen (sphere test 128), throws `destructible_spark_count` sparks (`smoke_puff_burst`, then `spark_burst_emit`) from points scattered round its position along its three axes, for a damaged machine. @param moby the destructible. |
| `draw_effect_slots.c` | 1 | Draws the weapon's active splats: a two-part glow lying on the surface, and two scrolling textured quads turned toward the camera, with the splat's opacity. |
| `effect_clear_finished_entry.c` | 1 | Goes through the ten-entry table and, for each entry tagged with `key`, counts its timer down; an entry whose timer has run out is cleared. |
| `explosion_cluster_effect.c` | 1 | When the object is in view (sphere test), spawns `explosion_cluster_burst_count` explosion bursts, each at a random point around one random base point above the object. base_height and base_spread place the base point, burst_spread scatters the bursts around it and scale sizes them. |
| `explosion_debris_burst.c` | 1 | Throws debris from `pos`: one piece lobbed toward the camera and nine more in a random upward cone turned by the moby's matrix. |
| `explosion_effect_data_forget.c` | 2 | Forgets the explosion effect's shared data by clearing its pointer and D_L01_001DC6A8. |
| `explosion_effect_update.c` | 1 | Update of a large explosion effect. |
| `explosion_effect_update_mp.c` | 1 | Per-tick update of an explosion effect moby. |
| `explosion_effects_spawn.c` | 3 | Spawns the particles of a large explosion at a moby: shakes the camera when the spot is in view, then spawns smoke, fire and dark smoke around a point halfway to the camera. |
| `explosion_emit_particles.c` | 1 | Emits all the particles of an explosion moby once: flames, three bursts of thrown sprites, sparks along the moby's axes, smoke, the blast pieces and, if the pvar asks for it, the dome. |
| `explosion_emitter_update.c` | 2 | Per-frame update of the particle emitter owned by moby `owner`: while its timer runs it spawns two streaming particles on about half the frames, afterwards it is freed once no particles are left. |
| `explosion_l01_burst_spawn.c` | 20 | Spawns an explosion burst at a position: a large flash, a full explosion one time in explosion_odds, and sprite_count spinning sprites with smaller orange ones mixed in. scale scales the sizes. |
| `explosion_l01_dome_spawn.c` | 1 | Spawns a tinted effect moby of class 0x4A8 at p with a random rotation, starting at size 0, carrying the vector q, a lifetime in frames, a target size and the owner in its pvars. |
| `explosion_l04_spawn.c` | 1 | Spawns an explosion moby (class 0x13A0) at a position, sets its particle counts and flags and bursts its particles; returns the moby, or 0. |
| `explosion_l07_burst_spawn.c` | 2 | Emits a burst at p: one glow effect, with a 1 in cnt chance of an explosion, and n pairs of spinning sparks. x scales the sizes. |
| `explosion_l13_fireball_burst.c` | 1 | Explosion effect at position: three fireballs in random orange shades, two explosion domes when a parent is given, and a flash of light when flash is non-zero (its radius, or 13 if negative). |
| `explosion_mini_burst.c` | 1 | Emits all the particles of a small explosion once: flames, three kinds of thrown sprites aimed around the direction of the camera, glares, smoke and optionally a dome. |
| `explosion_mini_spawn.c` | 1 | Spawns a small explosion (class 0xEAE) of the given size at pos and returns it, or 0. |
| `explosion_quad_init.c` | 2 | Sets up a textured quad packet: the four corners of a 2 by 2 square in the y-z plane, texture coordinates covering the whole image and the default GS register values. |
| `explosion_screen_flash_draw.c` | 7 | Draws a full-screen white flash with the alpha held in the pvars, with depth writes off while it draws. |
| `explosion_spawn.c` | 1 | Spawns an explosion moby (class 0x13A1) at a point and its first burst of effects. |
| `explosion_spawn_lod_mp.c` | 1 | Spawns an explosion at position, or at the moby's position when that is 0, if a sphere of the given radius there is in view within 128. |
| `explosion_sprite_draw_facing_camera.c` | 2 | Draws a square sprite at `position` turned to face the camera, with the given half size, color, alpha, roll, effect texture and blend setting, pulled `camera_offset` units toward the camera. |
| `explosion_update.c` | 5 | Update of the explosion moby: while its frame timer runs it follows its platform, spawns further bursts (glare, smoke, debris, sparks) at set timer counts and queues the flash drawing; then it removes itself. |
| `flux_trail_ribbon_draw.c` | 25 | Draws the ribbon along the shot's point list as two layers of quads, a narrow core and a wider glow, each segment turned to face the camera. |
| `fx_beam.c` | 2 | Draws a camera-facing beam quad from one point to the other, width wide at the start and width ratio at the end, with four corner colors and the texture scrolled by scroll. |
| `fx_billboards_draw.c` | 9 | Draws a camera-facing quad at each of n points, each in its own color. sa scales the corners and sb moves the quad towards the camera. |
| `fx_frame_reset_thunk.c` | 2 | Calls `begin_dma_section` (fx_frame_reset) with 0. |
| `fx_glow_random_roll.c` | 3 | Draws a glow at pos, turned towards the camera with a random roll, as three stacked quads: a dim one in half the color, one half as large in the color, and a small white one. big doubles the size. |
| `fx_jagged_beam.c` | 7 | Draws a jagged glowing beam between two points: ten points with the inner ones randomly offset, plus two glows at each end. |
| `fx_l04_quad_init.c` | 1 | Initializes an effect quad: a unit square in the YZ plane with corners at -1 and 1, texture coordinates covering 0 to 1, and default draw registers. |
| `fx_loop_strip.c` | 3 | Draws a camera-facing ribbon through the points as two strips, a core of half-width points[i].w and a glow scale times as wide. |
| `fx_quad_init_centered.c` | 2 | Initializes a quad packet as a square of half-size 1 centered in the y-z plane. |
| `fx_quad_init_colored.c` | 1 | Sets up an effect quad with the given texture, one color on all four corners and the whole texture mapped across it. |
| `fx_quad_init_square.c` | 1 | Sets up a textured quad packet: the four corners of a 2 by 2 square in the y-z plane, texture coordinates covering the whole image and the default GS register values. |
| `fx_quad_ring_draw.c` | 1 | Draws a ring or arc of quads: rotates each template quad's far edge by the matrix once, then draws it repeatedly, turning alternate edges by twice that rotation to make each next segment. |
| `fx_quad_scale.c` | 1 | Scales the four consecutive vectors at `corners` (a quad's corners) by `scale`, in place. |
| `fx_quad_set_colors.c` | 1 | Sets an effect quad's four corner colors; when the second argument is negative all four take the first. |
| `fx_quad_set_corners_xz.c` | 1 | Fills the four corners of a w by h rectangle in the x-z plane, centered on a point and rotated by an angle. |
| `fx_quad_set_render_state.c` | 1 | Sets the three render-state words of an effect quad. |
| `fx_ribbon_trail_draw.c` | 1 | Draws a ribbon trail from `start` through `count` points as two layers, a narrow one and one twice as wide, each segment turned to face the camera and narrowing by 0.7 per segment. |
| `fx_ring_spawn.c` | 4 | Spawns a ring effect (class 0x307) at pos, sized scale times its class scale, that grows by the factor grow and fades by fade each frame. |
| `fx_sphere_draw.c` | 1 | Draws a textured sphere, or a cap of one, under matrix m as triangle strips from the pole down, up to ten rings. |
| `fx_sprite_draw_facing_camera.c` | 1 | Draws a square sprite at `pos` turned to face the camera, with the given color, alpha, effect texture, blend setting, half size and roll, pulled `camera_offset` units toward the camera. |
| `fx_sprite_draw_on_surface.c` | 1 | Draws a square sprite at `pos` lying flat against a surface whose normal is `direction`, lifted 0.025 units off it, with the given color, alpha, effect texture, blend setting, half size and roll. |
| `fx_trail.c` | 1 | Draws a trail: a textured ribbon whose cross-section (vertices) is placed at past positions and rotations kept in a ring buffer, walking back from index and blending from color0 to color1. |
| `fx_warp_disc.c` | 8 | Draws a disc of the given number of slices placed by transform and turned by angle, in two passes: one with mask_texture and mask_colour, then one with warp_texture whose coordinates are the points' own screen positions, pulled by warp (probably a screen warp). |
| `glow_destroy.c` | 1 | Frees a glow moby's four sparkles. |
| `glow_emitter_flicker_update.c` | 1 | Per-frame look of a glowing emitter: tints the moby (brighter on alternate frames), flickers the size of its matrix in random bursts, and spawns a short ray particle rising from it. |
| `glow_init_mp.c` | 1 | Sets up the glow effect: assigns video memory addresses to its buffers, builds its two DMA chains and sets bit 0 of `screen_effect_ready_flags_mp`. |
| `glow_shot_draw.c` | 1 | Draw callback of the shot: draws a glow at its point 0 and an arc back to a point of its trail history. |
| `glow_shot_explode.c` | 1 | Ends a shot with an explosion (a smaller one near the hero on level 20, and none there otherwise unless in a cutscene), frees its light, plays a sound and removes it. |
| `glow_shot_spawn.c` | 1 | Spawns a shot moby (class 0x1EC4) from parent at pos with the given velocity and returns it, or 0. lifetime is in frames, coll_mask goes to the collision line test, scale multiplies the class size and gravity is added to the vertical speed each frame. |
| `glow_shot_update.c` | 1 | Update of the shot: falls under its gravity, damages what it hits, keeps a light on itself, faces its velocity, leaves embers and a short position history, and explodes on a hit, after its lifetime or on request. |
| `glow_sparkle_set.c` | 1 | Sets sparkle number slot_index of a glow moby: the first time it starts a follow sparkle (particle_spawn_follow_sparkle) at position and fills its colour, by the team byte pVar +0x43; later calls move it and add 4 to its byte +8. |
| `glow_strands_draw.c` | 14 | Draws the glowing strands of a moby as ribbons that turn to the camera. |
| `glow_update.c` | 2 | Update of a glow (halo) moby that follows the moby and wears four sparkles: state 0 sets it up (first one keeps a shared basis in `glow_flare_directions`), 1 and 2 follow the parent, bob the sparkles and, when on screen (sphere_in_view_mp), queue its draw callback (`glow_draw`) and place the sparkles (glow_sparkle_set); 3 ends it; 4 waits. @param moby the glow moby. |
| `ground_dust_palette_get.c` | 12 | Returns the start and end colors for a fire or smoke kind (0 to 4; kinds 3 and 4 differ on levels 41, 48 and 51) and, for kinds 1 to 4, sets a flag. |
| `hydra_charge_glow.c` | 9 | the Spitting Hydra's muzzle look each frame at charge c: a light of radius 4c (made once; its slot is kept in `hydra_glow_light`, -1 for none), the glows sized by c, and from c 0.45 the glare. |
| `impact_dust_spray.c` | 4 | Throws two dust or chip particles from the point pos, colored by the level. |
| `impact_projectile_streak_draw.c` | 1 | from rac2-decomp's func_L16_003E7248 |
| `lava_nozzle_glow_draw.c` | 4 | Draws an additive glow of texture 0x2C at pos, turned to face the camera with a random roll, pulled a quarter of the way toward it and sized by scale. |
| `lava_point_smoke_spawn.c` | 3 | Spawns a darkening smoke particle at pos, sized by the stream's strength; below level 4 (V5) the two blend modes alternate. |
| `lightning_arc_draw.c` | 1 | Draw callback of an electric arc: eases between two control points (pVar +0x00..+0x30, weight sin(pi * +0x4C)), draws four flickering sprites (textures 0x31 and 0xB, random colours and spins) and a beam from the first point to the joint of the moby at pVar +0x40. @param moby the arc moby. |
| `materialize_fx_draw_glow.c` | 1 | Draw callback of the effect: draws a camera-facing glow around the target, sized from its measured height and radius. |
| `materialize_fx_emit_sparkles.c` | 1 | Picks this frame's two sparkle colors from the effect's state and progress (color pulses inside fixed progress windows) and, unless both are zero, spawns sparkles on the target and every extra moby. |
| `materialize_fx_sparkle_moby.c` | 1 | Spawns one sparkle particle on each of a moby's collision spheres or capsules, pushed toward the camera, and updates the measured height and radius in vars. color1 sparkles are used at random when both colors are set. |
| `materialize_fx_spawn.c` | 2 | Places a moby at position and rotation and spawns the effect (class 0x1E29) that fades it in, hiding it and up to 4 extra mobys (the ones listed, topped up with its own attached ones) until then. |
| `materialize_fx_update.c` | 1 | Update of the effect that probably materializes a moby. |
| `mp_debris_piece_spawn.c` | 1 | Spawns a small class 0x1AC piece at pos with a random spin, size, lifetime and launch speed based on vel; returns it, or 0 if none is free. |
| `muzzle_l39_flash_draw.c` | 2 | Draw callback for a live moby of class 0x1094: while the timer at pvar +0x50 runs, draws its quad twice (`mp_twin_gun_flash_quad_draw`) and layered orange and white billboards, probably a muzzle flash. |
| `orb_trail_emit_sparks.c` | 2 | Emits two colored sparks from a trail orb. |
| `orb_trail_init.c` | 1 | Starts a trail orb on a target player: stores the target, sets state 3 and a 250 frame timer, and gives each of the four particles a curve end point on a circle around the line to the target and a random life of 20 to 80 ticks (scaled by 5/6). moby_addr is the orb moby passed as an integer; target has its position and its up vector. |
| `orb_trail_rotate_directions.c` | 3 | Turns the four shared flare directions at `glow_flare_directions` by 4 degrees around their axes (`glow_flare_axes`) and sets their length to 0.25. |
| `ribbon_glow_draw.c` | 15 | Draws a ribbon through a list of points as two camera-facing strips: a continuous core of half-width w0 and, over it, one separate glow quad per segment of half-width w1, stretched past both ends by the fraction k. a1 and a2 are their alphas; both fade out at the ends. |
| `ribbon_l39_trail_draw_mp.c` | 1 | Draws a ribbon along a path of points, turned to face the camera, in two layers: a bright core and a fainter one 1.5 times as wide. |
| `ribbon_trail_draw_mp.c` | 1 | Draws a ribbon along a ring buffer of n points from index start to end in two camera-facing layers, fading colors along its length. |
| `rift_flight_trail.c` | 1 | Leaves the rift's trail while it flies: embers every 0.1 units between its old and new positions, an occasional fire puff in its first 50 frames, and three particles around it from points that rotate over time. |
| `scene_spark_timeline.c` | 1 | Runs the scripted spark and lightning effect on a scene moby according to the scene's frame counter. timing[0] is the moby's class, timing[1] to [6] are frame numbers in 60 Hz units, and timing[7] to [9] are one-in-n chances for the random bursts. |
| `shield_trail_strip.c` | 1 | Draws a trail through a ring buffer of points as two camera-facing strips: a narrow core whose color fades from c1 to c0 along it, then a wider glow, a quad per piece with its ends lengthened, fading from c3 to c2. |
| `smoke_puff_burst.c` | 3 | Spawns count sprite particles (smoke or dust) at a moby, each with a random velocity, size and life, and a color that depends on the current map. |
| `spark_burst_emit_fixed.c` | 1 | Like spark_burst_emit but with the map's own constants (`fixed_spark_life` to `fixed_spark_z_max`) and no thinning for many players: emits sparks in the map's colour pair; on map 0x2D every other one is skipped. @param o the moby. |
| `spawn_explosion_effects.c` | 1 | Spawns an explosion at pos (or at the moby): area damage, sparks, flying debris, fire puffs and particles, expanding domes, a camera effect, a sound and a light. |
| `spawn_shrinking_effect_particle_with_gravity_and_secondary_spawns.c` | 1 | Spawns a type 15 particle with a position, velocity, color, lifetime and size; a texture or blend of -1 takes the default. |
| `tracer_impact_debris.c` | 1 | Impact effect for the shot: throws chunks of debris in tinted colors (from a palette in the pvars when there is one) and a few smoke puffs at the hit point. |
| `trail_effect_spawn.c` | 1 | Spawns a trail effect moby (class 0x1C5E) tied to the parent moby: copies the parent's position, four corner vectors (start0, start1, end0, end1), 1/steps as its step and the parent's packed colour. @return the new moby, or 0. |
| `zapper_glow_draw.c` | 1 | Draw callback for the zapper enemy: eases its color toward a pulsing color chosen by its mode and state, and draws a glow at joint point 0. |

## `src/boot_elf/text/effects/`

| File | Functions | What it has |
|---|---:|---|
| `scene_engine_glow_draw.c` | 1 | Draw callback that renders the glow sprite whose position, color, size and offset toward the camera were stored by `scene_moby_add_engine_glow`. |
| `spawn_attached_glow_particle.c` | 1 | Spawns a glow particle, optionally attached to a joint of a moby, at the given offset. |
| `update_attached_glow_particle.c` | 2 | Updates a glow particle: keeps it on its moby's joint (or at its stored position), scales its size and turns it each frame. |
