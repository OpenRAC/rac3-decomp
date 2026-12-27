# Final Boss (level 20)

The last fight, against Dr. Nefarious and then the Biobliterator. Its code is bosses, orbs, beams, lightning and
missiles, more of a level's own effects than anywhere else.

Missions, by their texts on the disc **(data)**:

- Defeat Dr. Nefarious
- Defeat the Biobliterator

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/20_final_boss/` (78 files: effects 9, enemies 36, gameplay 19, hero 1, moby 2, render 8, vehicles 1, weapons 2).
The pvars of its classes are in [`include/pvars/final_boss.h`](../../../include/pvars/final_boss.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2043 | `lightning_emitter_update` | 24 | Update for a moby that keeps striking a lightning bolt: builds a bolt, alternates between two countdowns at pvar +0x10, and while the bolt's timer runs it animates it and queues its drawing. |
| 4347 | `contact_spark_emitter_update` | 2 | Update for a moby that scrolls two texture offsets and, while the hero is touching a moby of class 0x10FB, sprays sparks from the contact point and keeps sound 1 playing. |
| 6554 | `final_l20_boss_update` | 1 | Per-frame update of the final boss and its two part mobys (pvars +0x2E0 and +0x2E4): runs the phase logic by sub-state, including the defeat sequence, then the current attack by state, and queues its glow drawing. |
| 6897 | `final_boss_orb_update` | by code | Update for the energy orb (probably the charged shot the final boss releases). |
| 6909 | `final_boss_update` | 1 | Update of the final boss: picks its attacks, runs its phases and takes its hits. |
| 7343 | `final_boss_spawn_update` | by code | Update for the class 0x1CAF moby the boss throws out. |
| 7361 | `boss_beam_update` | by code | Update of the boss beam (spawned by `boss_beam_spawn`). |
| 7386 | `red_orb_update` | by code | Update of the red energy orb, removed after 126 updates. |
| 7387 | `green_orb_update` | by code | Update of the green energy orb: like the red orb's (`red_orb_update`) but it fires nothing and has no lifetime limit of its own. |
| 7462 | `shockwave_ring_update` | by code | Update of the expanding shockwave ring (probably the one `shockwave_ring_spawn` spawns). |
| 7479 | `drop_missile_update` | by code | Update of the drop missile. |
| 7492 | `final_boss_flag_prop_update_1` | 1 | Removes the moby once bit 0x2000000 of the flag word at D_00142C58 is set. |
| 7493 | `final_boss_flag_prop_update_2` | 1 | Removes the moby once bit 0x2000000 of the flag word at D_00142C58 is set. |
| 7494 | `boss_explosion_update` | by code | Update of the boss explosion: rides its carrier, spawns further glare, smoke, debris and sprite bursts at set values of its countdown, registers the draw callback and removes the moby when the countdown ends. |
| 7498 | `moby_fade_timer_update` | by code | Removes the moby when the timer in its first pvars word runs out; until then copies the timer's low byte to moby +0x23, probably its opacity, so it fades. |
| 7552 | `final_boss_moby_swap_update` | 1 | Controller for a scripted change in the level. |
| 7557 | `homing_missile_update` | by code | Update for a homing missile. |
| 7565 | `energy_orb_update` | by code | Update for a flying energy orb with two crackling ribbons, probably lightning. |
| 7569 | `eruption_patch_update` | by code | Update for an eruption patch on the ground. |
| 7573 | `final_boss_retracting_moby_update` | 4 | A moby that can be hidden, restored and slid away. |
| 7574 | `hero_slide_to_target_update` | 1 | While the hero is in state 0x86, slides him horizontally to a target point, slowing steadily so that he stops there. |
| 7578 | `path_flyer_update` | 1 | Update for a flying craft that patrols a looping path with a jet trail, steering to the next node and banking into turns. |
| 7672 | `energy_ball_update` | by code | Update for a lobbed energy ball. |
| 7679 | `enemy_pair_update` | 6 | Update for an enemy made of two mobys, itself and a partner at pvar 0x2EC. |
| 7682 | `soldier_bot_l20_update` | 22 | Per-frame update of a two-moby enemy (itself and the partner at pvar 0x3EC): handles death, then animation and state changes by sub-state and state, covering waking on a trigger, path following, attacks and the dive with damage. |
| 8022 | `final_boss_cutscene_prop_update_1` | 1 | While the word at `game_mode_current` is 2, shows the moby again and restores its collision and class mode bit; otherwise hides it, drops its collision and stops its sounds. |
| 8053 | `final_boss_cutscene_prop_update_2` | 1 | Same as `final_boss_cutscene_prop_update_1`: restores the moby while `game_mode_current` is 2, else hides it and stops its sounds. |
| 8054 | `final_boss_cutscene_prop_update_3` | 1 | Same as `final_boss_cutscene_prop_update_1`: restores the moby while `game_mode_current` is 2, else hides it and stops its sounds. |
| 8055 | `final_boss_cutscene_prop_update_4` | 1 | Same as `final_boss_cutscene_prop_update_1`: restores the moby while `game_mode_current` is 2, else hides it and stops its sounds. |
| 8076 | `final_boss_explosion_chunk_update` | by code | Update for a moving trail moby: state 1 counts down a fuse, state 2 moves it and lays particles until 120 frames pass or the range is used up, and state 3 hands it to `gui_set_screen_size_forward`. |

## How the parts work

### Effects

`effects/energy_orb_glow_draw.c`:

- `energy_orb_glow_draw`: Draws the orb's glow: several camera-facing quads in a pulsing color, and twelve beams
  from its center to ray ends that turn and grow to length 2.5.

`effects/fx_l20_ribbon_trail_draw.c`:

- `fx_l20_ribbon_trail_draw`: Draws a trail through a ring buffer of n points from index start to end: first a
  camera-facing ribbon blending from color c1 to c0, then a second layer of short quads along the line of sight
  blending from c3 to c2. w0 and w1 are the widths and w2 lengthens each quad.

`effects/green_orb_lightning_draw.c`:

- `vcopy_003E90C0`: Copies one quadword vector.
- `green_orb_lightning_draw`: Draws the lightning around the orb: ribbons that turn to the camera along each arc.

`effects/lightning_l20_bolt_spawn.c`:

- `copy_00336AA0`: Copies one quadword vector.
- `lightning_l20_bolt_spawn`: Builds a new lightning bolt in the moby's pvars: 32 jittered and smoothed points with
  drift velocities along the local y axis, plus four forks of four points each, and a random lifetime.

`effects/lightning_l20_bolt_step.c`:

- `lightning_l20_bolt_step`: Advances the lightning bolt by one frame: counts its timer down, drifts the middle
  points and the fork points, keeps each fork attached to its starting point, and fades the color through three stages
  (0 once nearly expired).
- `copy_3372C8`: Copies one quadword vector.
- `lightning_l20_bolt_draw`: Draw callback for the lightning bolt: renders the main path and its four forks as
  textured quads that turn to face the camera, 0.1 units to each side of the points.

`effects/red_orb_lightning_draw.c`:

- `vcopy_003E6F88`: Copies one quadword vector.
- `red_orb_lightning_draw`: Draws the lightning around the orb: ribbons that turn to the camera along each arc.

`effects/twin_lightning_bolt_draw.c`:

- `vcopy_003CF108`: Copies one quadword vector.
- `twin_lightning_bolt_draw`: Draws the two lightning bolts as ribbons that turn to the camera.

### Enemies

`enemies/boss_beam_end_sparks.c`:

- `boss_beam_end_sparks`: Throws two sparkles from the far end of a boss beam (its start at pvars +0x10 plus its
  direction at length +0x30), each with a small random velocity and size.

`enemies/boss_beam_spawn.c`:

- `boss_beam_spawn`: Spawns a boss beam (class 0x1CC1) for `owner` at `start` pointing along `dir`, carrying the
  given damage and damage flags and living for 17 frames, with a sparkle at its start.

`enemies/boss_explosion_spawn.c`:

- `boss_explosion_spawn`: Spawns the boss explosion (class 0x1D46) at `pos` with its particle counts, size, damage
  and colors, shakes the camera if asked and near, and sets off the first burst.

`enemies/boss_explosion_update.c`:

- `boss_explosion_burst`: The explosion's first burst: flame particles at the center, then the fire, smoke and spark
  sprites counted in the pvars, an effect of size `effect_scale` if it is in view, and area damage if the damage is
  above 0.
- `boss_explosion_damage`: Damages what is within the explosion's damage radius (pvars +0x68) with the given damage
  and the flags at pvars +0x64.
- `boss_explosion_draw`: Draw callback of the boss explosion: a full-screen flash, a warping shock ring and a fading
  glow quad facing the camera, each as enabled in the pvars.
- `screen_warp_billboard_draw`: Draws a camera-facing quad of the given size at a world point, moved `toward_camera`
  units and rolled by `roll`, then draws it again textured with the screen behind it, which warps the view.

`enemies/enemy_pair_anim_blend.c`:

- `enemy_pair_anim_blend`: If the moby is not already blending to animation a1, blends both it and its partner to it
  (a2 is the keyframe, a3 the ticks).

`enemies/enemy_pair_killed.c`:

- `enemy_pair_killed`: Death of the two-moby enemy: plays a sound of class 0x1E00, removes the partner moby and
  awards the kill.
- `enemy_pair_frame_end`: Ticks the enemy's two timers and frame counter and updates one of its joint layers.

`enemies/enemy_pair_update.c`:

- `enemy_pair_update_common`: Per-frame shared enemy work: first-update setup, hit reaction and group alert,
  infection, holding the partner, roster entry and target search, which depend on whether it is infected.
- `enemy_pair_init`: First-update setup: fills the pvars with movement, health and attack settings, spawns the
  partner moby (class 0x1E00), doubles both scales and sets the starting state and animation.

`enemies/final_boss_anim_blend.c`:

- `final_boss_anim_blend`: Blends the boss and both its part mobys to an animation sequence, unless the boss is
  already playing it.

`enemies/final_boss_beam_draw.c`:

- `final_boss_beam_draw`: Draw callback that moves and draws the boss's beam: its end swings toward the hero's
  vehicle, or toward another chosen moby when the hero is not in one, stops at the first thing it hits, and is drawn
  as two beam layers with a glow at the end.

`enemies/final_boss_cutscene_fx.c`:

- `final_boss_cutscene_fx`: Per-frame effects for this level's cutscenes: joint scaling, highlights on certain moby
  classes, and, in level 20, the particles, explosions, beams and shakes timed to the current scene number and frame.

`enemies/final_boss_draw_charge_flare.c`:

- `final_boss_draw_charge_flare`: Draw callback for the boss's shot charge: draws the flare overlay at point 3 of
  the moby and, while the pvars +0x2F0 timer runs, a camera-facing quad and a faint full-screen tint in the shot's
  color.
- `screen_flare_draw`: Draws a screen overlay: calls `gs_alpha_blend_state_add` with the position and the four
  values, draws one texture mirrored into the four quarters of the screen at the given alpha, then a second
  full-screen textured rectangle with tunable blending.
- `final_boss_draw_shield`: Draw callback for the boss's shield (probably): draws a tinted 290-vertex shell around
  the moby, turned toward the camera, then 32 additive quads around it.
- `final_boss_draw_orbit_trails`: Draw callback for four spark trails circling the boss: rotates each trail head
  about its axis, keeps its length within 10% of the set radius, records up to 20 past positions, adds sparkles at the
  tail end and draws the ribbon.

`enemies/final_boss_draw_rings.c`:

- `final_boss_draw_rings`: Draw callback for the boss's effects: draws up to five fading loop strips from the table
  at `final_boss_loop_strips`, advances a 0..7 scroll value in the pvars and draws a ring fan around the point above
  the boss.

`enemies/final_boss_explosion_chunk_init.c`:

- `final_boss_explosion_damage`: Damages whatever is within the radius at params +0x38 of the moby, using the damage
  and the source id.
- `final_boss_explosion_chunk_init`: Initializes a newly spawned moby from a parameter block: position, velocity
  (direction, speed), sprite, scale and chance, plus a random travel range.

`enemies/final_boss_explosion_spawn.c`:

- `final_boss_explosion_spawn`: Spawns an explosion from a parameter block: creates the moving class 0x1F8C moby,
  throws two random sets of particles around it, applies damage if params +0x34 is positive and starts the moby's fuse
  or active state.
- `final_boss_explosion_chunk_move`: Moves the object by its velocity and leaves a trail of sprite particles along
  the path, spaced by the emission rate and shrinking as the distance travelled approaches the maximum range.

`enemies/final_boss_finish.c`:

- `final_boss_finish`: Ends the boss fight: removes the two attachments, frees its camera volume, sets the
  fight-over flags, restores music and, depending on a timer and the moby's data, records the boss as killed.
- `final_boss_tick_common`: Per-frame housekeeping for the boss: ticks its timers and age counter, drives its joint
  layers, and probes the ground under it while it is drawn and within 90 units of the camera.

`enemies/final_boss_first_arm_shot_frame.c`:

- `final_boss_first_arm_shot_frame`: Returns 1 if the moby's animation has just passed frame 112, 120, 128, 136 or
  144 (the boss's first set of shot timings).
- `final_boss_second_arm_shot_frame`: Returns 1 if the moby's animation has just passed frame 116, 124, 132 or 140
  (the boss's second set of shot timings, between the first set's).

`enemies/final_boss_glow_draw.c`:

- `final_boss_glow_draw`: Draw callback: draws a red glow quad at point 1 of the boss's first part moby.

`enemies/final_boss_init.c`:

- `final_boss_init`: Sets up the final boss: spawns and hides its two attachments, builds the four orbiting trail
  vectors, sets combat and movement parameters and its health, which is lowered the more often the hero has died (and
  fixed at 32000 in challenge mode).

`enemies/final_boss_joint_glow_draw.c`:

- `final_boss_joint_glow_draw`: Draws two flickering billboard glows just off joint 0 of the moby, offset by a fixed
  direction.

`enemies/final_boss_killed.c`:

- `final_boss_killed`: Calls message_show with no text (probably to clear the message) and then moby_killed for the
  moby.
- `final_boss_tick`: Per-frame bookkeeping for the boss: ticks its two countdown timers, advances the frame counter
  (stopping at 0xFFFF) and updates the scale of a joint, 2.5 while a global flag is set (probably a cheat).

`enemies/final_boss_orb_draw_glow.c`:

- `final_boss_orb_draw_glow`: Draw callback for the energy orb: draws three pulsing, spinning glows at the moby and
  twelve short beams that swing round toward the camera, then scrolls the beam texture offset kept in the pvars.
- `final_boss_orb_draw_beam`: Draw callback for the orb's attack beam.

`enemies/final_boss_place_arms.c`:

- `final_boss_place_arms`: Places the boss's two attached mobys (pvars +0x2F8 and +0x2FC, probably its arm weapons)
  on joints 0 and 1 and copies each joint's orientation.

`enemies/final_boss_scene_glow_draw.c`:

- `final_boss_scene_glow_draw`: Draws one large billboard glow at a fixed world position.

`enemies/final_boss_scene_moby_scale_in.c`:

- `final_boss_scene_moby_scale_in`: Between scene frames start and end (given in 60 Hz frames), scales two of the
  moby's matrix rows from 0 up to 1 and the third from 2 down to 1.

`enemies/final_boss_screen_picture_start.c`:

- `final_boss_screen_picture_start`: Sets up the record at D_L20_002F05E0 (pointing it at the value
  `cutscene_screen_quad_buffer_final_boss`) and, in level 20 when the word at `final_boss_scene_number` is 0, opens
  the entry at D_L20_002F0630.

`enemies/final_boss_unlock_check.c`:

- `final_boss_unlock_check`: Returns 1 if `challenge_mode_active` does, or if id is 0x67 and its own flag is set, or
  if id has a row in the table at `final_boss_unlock_level_table` whose value equals slot or whose entry in
  `level_visited` is set; else 0.

`enemies/final_l20_boss_update.c`:

- `vec_add_bt`: Stores a + b in dest for x, y and z (w comes from a), loading b before a.
- `final_boss_upkeep`: The boss's shared upkeep each frame: initializes it, passes hits on its part mobys on to the
  body, handles damage, keeps the parts attached and reports targeting and the health gauge.
- `final_l20_boss_init`: Sets up the boss: spawns its two part mobys (classes 0x199B and 0x199C), fills in health
  (32000), movement and reaction settings, hides all three and puts the boss in its waiting state.

`enemies/final_l20_boss_upkeep.c`:

- `final_l20_boss_upkeep`: Per-frame upkeep for the final boss; returns 1 if setup asked for it to be removed.

`enemies/unlock_entries_refresh_all_final_boss.c`:

- `unlock_entries_refresh_all_final_boss`: Refreshes the flag of every row in the table at `unlock_entries_all`
  (probably whether a menu entry is unlocked).

`enemies/unlock_entries_refresh_any_final_boss.c`:

- `unlock_entries_refresh_any_final_boss`: Refreshes the flag of every row in the table at `unlock_entries_any`
  (probably whether a menu entry is unlocked).

`enemies/unlock_menu_refresh_entries_final_boss.c`:

- `unlock_menu_refresh_entries_final_boss`: Refreshes the flag of every row in the table at `unlock_menu_entries`
  (probably whether a menu entry is unlocked).

### Gameplay

`gameplay/auto_l20_aim_find_target.c`:

- `auto_l20_aim_find_target`: Picks an auto-aim target as seen from origin, updates yaw and pitch toward it and
  returns it, or 0.

`gameplay/energy_ball_spawn.c`:

- `energy_ball_spawn`: Spawns a lobbed energy ball (class 0x1DF8) at position src2 with velocity src1 and gravity f,
  following self.

`gameplay/energy_orb_ribbons_step.c`:

- `energy_orb_ribbons_step`: Advances the orb's two ribbons by one frame, moving their points and branches by their
  velocities and re-attaching each branch to its ribbon, then sets the ribbon color from the frames left in the
  strike.

`gameplay/eruption_patch_init.c`:

- `eruption_patch_init`: Prepares the eruption patch: the first time the ground is found below, it stores the ground
  normal and height, then picks eight random points around the moby at that height, three within half the radius and
  five between half and full radius.

`gameplay/soldier_bot_l20_alert_group.c`:

- `soldier_bot_l20_alert_group`: Sets the flag at pvars +0x3D8 on every member of the moby's group that has the same
  class as the moby.

`gameplay/soldier_bot_l20_fire.c`:

- `soldier_bot_l20_fire`: Fires a shot from the companion moby's point 0 toward the point at pvars +0x220, with a
  sound.

`gameplay/soldier_bot_l20_frame_end.c`:

- `soldier_bot_l20_frame_end`: Per-frame upkeep: ticks two timers and the frame counter, turns a joint of the
  companion toward the target point at pvars +0x220 (or lets it settle back when the target is behind), and queues the
  draw callbacks while the moby is visible.

`gameplay/soldier_bot_l20_init.c`:

- `soldier_bot_l20_init`: Sets up this moby's movement, health and behavior pvars and spawns its companion moby
  (class 0x1610), then picks the starting state from which trigger ids and flags the pvars carry.

`gameplay/soldier_bot_l20_no_ally_in_line_of_fire.c`:

- `soldier_bot_l20_no_ally_in_line_of_fire`: Casts a line from point 0 of the companion moby to the point at pvars
  +0x220.

`gameplay/soldier_bot_l20_pick_mode.c`:

- `soldier_bot_l20_pick_mode`: Chooses the behavior mode stored at pvars +0x3E0 (1 to 6) from whichever of the
  trigger ids and flags in the pvars are set.

`gameplay/soldier_bot_l20_remove.c`:

- `soldier_bot_l20_remove`: Removes the companion moby and, if byte +0xBC is 0, alerts the moby's group.

`gameplay/soldier_bot_l20_short_line_check.c`:

- `soldier_bot_l20_short_line_check`: Casts a short line (3 units, flattened) from height h above the moby toward
  the point at pvars +0x220.

`gameplay/soldier_bot_l20_target_ahead.c`:

- `soldier_bot_l20_target_ahead`: Returns 1 if the target moby (pvars +0x230) is farther than a set distance and
  lies within a set angle of the direction this moby faces.

`gameplay/soldier_bot_l20_thruster_particles.c`:

- `soldier_bot_l20_thruster_particles`: Spawns bursts of randomly moving particles at two points on joint 2 of the
  companion moby, each pushed a set distance toward the point `final_boss_camera_position` (probably the camera).

`gameplay/soldier_bot_l20_torso_in_aim_anim.c`:

- `soldier_bot_l20_torso_in_aim_anim`: Returns 1 if the moby's current or next animation is 7, 8, 0xB or 0xC, else
  0.
- `soldier_bot_l20_in_thruster_anim`: Returns 1 if the moby's current or next animation is 0x12 or 0x13, else 0.

`gameplay/soldier_bot_l20_update.c`:

- `soldier_bot_l20_start_idle_anim`: Blends the moby to its idle animation, unless it is in animation 0x12 or 0x13:
  6 when pvar 0x3F4 is 0, otherwise 5 or 4 depending on whether pvar 0x394 is set.
- `f_lt`: Returns 1 if a is less than b, else 0.
- `f_le`: Returns 1 if a is less than or equal to b, else 0.
- `soldier_bot_l20_update_common`: Shared per-frame work for the two-moby enemy: first-update setup, keeping the
  partner on joint 0, hit reaction, color and damage record sharing, infection, and roster entry and target search.

`gameplay/soldier_bot_l20_walker_move.c`:

- `soldier_bot_l20_walker_move`: Moves the moby's walker for this frame: in place when pvar 0x3DA is 0, otherwise
  through the frame-relative move with the moby's own position as the goal.

### Hero

`hero/hero_slide_to_target_update.c`:

- `hero_slide_to_target_point`: Writes the slide's target point to out: the position of a cuboid, or, when a moby is
  given instead, that moby's position moved 5 units along its second matrix row.

### Moby

`moby/group_alert_same_class.c`:

- `group_alert_same_class`: Alerts the moby's group: sets the flag at pvar 0x2E8 on every group member of the same
  class.

`moby/moby_1d91_spawn.c`:

- `moby_1d91_spawn`: Spawns a moby of class 0x1D91 at the position a0 with radius x and a second value y, and puts
  it in state 0.

### Render

`render/distortion_l20_quad_draw.c`:

- `distortion_l20_quad_draw`: Draws a camera-facing quad of the given size at the moby, pulled 0.05 toward the
  camera, in two passes: a textured one, then one whose texture coordinates are the corners' screen positions
  (probably a distortion of what is behind it).
- `copy_003CE4F8`: Copies one quadword vector.
- `twin_lightning_bolt_spawn`: Builds a pair of lightning bolts in the moby's pvars from the same random base
  points, with a random lifetime, and, if the camera is at least 4 units away, spawns glow particles along each,
  turned by the moby's angles with some random spread.
- `twin_lightning_bolt_step`: Advances the pair of lightning bolts by one frame: drifts their points and forks and
  sets their shared color from the timer, fading through three stages.

`render/distortion_quad_draw_by_distance.c`:

- `distortion_quad_draw_by_distance`: Eases the distortion quad's size by the camera's horizontal distance (2.0 when
  far, 0.5 between 1 and 2 units, 0 within 1) and draws it at the moby.

`render/drop_target_marker_draw.c`:

- `drop_target_marker_draw`: Draw callback of the drop missile: the marker at its target point.

`render/energy_orb_ribbons_draw.c`:

- `vcopy_003F3528`: Copies one vector (d = s).
- `energy_orb_ribbons_draw`: Draws the ribbons of the energy orb, turned to the camera.

`render/green_orb_warp_draw.c`:

- `green_orb_warp_draw`: Draw callback of the green energy orb: eases the warp quad's size according to the camera's
  flat distance (0 within 1 unit, 0.5 up to 2, otherwise 2) and draws it.
- `green_orb_glow_draw`: Draw callback of the green energy orb: three camera-facing glow quads with a pulsing color,
  and twelve beams from its center that turn about the line to the camera and lengthen up to 2.5 units.
- `sub_003E9E38`: d.xyz = qa - *b, with qa already in a VU0 register
- `shockwave_ring_draw`: Draws the shockwave as a ring that bends the picture behind it.
- `shockwave_ring_spawn`: Spawns a shockwave ring (class 0x1D26) at `pos` for `parent`, with radius 2, and hits what
  is within 2 units at once.
- `drop_missile_spawn`: Spawns a drop missile (class 0x1D37) at `pos` with initial velocity `dir` and the given
  damage; `aim_at_hero` is stored as a negative damage, which the target picker reads.
- `add_003EB4E0`: d.xyz = qa + *b, with qa already in a VU0 register
- `drop_missile_pick_target`: Chooses where the drop missile will land and stores it in pvars +0x20, raised a little
  above the ground.
- `drop_missile_trail`: Every fourth frame, spawns an exhaust jet for the drop missile, thrown back against its
  velocity with a little random spread.

`render/red_orb_warp_draw.c`:

- `red_orb_warp_draw`: Draw callback of the red energy orb: eases the warp quad's size according to the camera's
  flat distance (0 within 1 unit, 0.5 up to 2, otherwise 2) and draws it.
- `red_orb_glow_draw`: Draw callback of the red energy orb: three camera-facing glow quads with a pulsing color, and
  twelve beams from its center that turn about the line to the camera and lengthen up to 2.5 units.
- `green_orb_warp_quad_draw`: The green orb's copy of `red_orb_warp_quad_draw`: draws a camera-facing quad just in
  front of the moby, then again with the screen under it as its texture.
- `vcopy_003E84B0`: Copies one quadword vector.
- `green_orb_lightning_build`: The green orb's copy of `red_orb_lightning_build`: makes two jagged, smoothed
  32-point bolts with four branches each in the pvars, and spawns particles along them when the orb is at least 4
  units from the camera.
- `step_003E8E68`: Advances lightning bolt set `set_index` one frame: counts the shared frame counter down, moves
  the bolt and branch points by their drift and records where each branch starts.
- `green_orb_lightning_update`: Advances both lightning bolts and fades their color according to the frames left,
  ending at 0.

`render/red_orb_warp_quad_draw.c`:

- `red_orb_warp_quad_draw`: Draws a camera-facing quad of the given size just in front of the moby, then draws it
  again with the screen under it as its texture, probably to warp the view around the orb. to_camera, side, up and
  position are the rows of its matrix.
- `cp_003E6378`: The vector class's assignment (an inline operator= in the original C++): *d = *p
  `red_orb_lightning_build`: builds the final boss's two lightning bolts (32 smoothed points each, plus four branches
  of eight points) and spawns the bolt effects (`particle_spawn_three_phase`) along them when the moby is at least 4
  units from `final_boss_camera_position`.
- `red_orb_lightning_build`: Builds the arcs of the red orb's lightning for this frame and spawns its sparks.
- `step_003E6D30`: Advances lightning bolt set `set_index` one frame: counts the shared frame counter down, moves
  the bolt and branch points by their drift and records where each branch starts.
- `red_orb_lightning_update`: Advances both lightning bolts and fades their color according to the frames left,
  ending at 0.

`render/sprite_burst_spawn.c`:

- `sprite_burst_spawn`: Spawns count sprite particles at pos, flying along dir with a random sideways x jitter, in
  two colors chosen by sel.
- `sprite_burst_spawn_scattered`: Calls the sprite burst at a random offset from pos: up to spread either way in x
  and y and between 0 and height in z.
- `eruption_rock_spawn`: from rac3-decomp's `whip_wave_rocks` (its `high` branch, one rock, colours of case 0x2A)

### Vehicles

`vehicles/jet_trail_emit.c`:

- `jet_trail_emit`: Emits spinning sprite particles from the moby's first joint, spread along the path from last
  frame's emission point to this one, as a jet or exhaust trail.

### Weapons

`weapons/homing_missile_camera_distance_ease.c`:

- `homing_missile_camera_distance_ease`: Eases the value D_L20_001DF408 according to the moby's x-y distance from
  the point `final_boss_game_camera` (probably the camera): toward 0 within 1 unit, 0.5 between 1 and 2, and 2 beyond
  that.

`weapons/homing_missile_update.c`:

- `collide_003F1A78`: Line collision test for the missile, ignoring the moby, with the damage record attached.
- `homing_missile_spawn`: Spawns a homing missile (class 0x1D85) at pos with starting velocity dir, its z shifted by
  a random 0.035 to 0.44 either way, aimed at target; one in 30 gets speed mode 1, the rest -1.
- `energy_orb_spawn`: Spawns an energy orb (class 0x1D8D) at position a1 with velocity a2, gravity x and damage
  radius y, following parent a0.
- `copy_003F2918`: Copies one vector (d = s).
- `energy_orb_ribbons_reset`: Rebuilds the orb's two ribbons for a new strike: picks how long it lasts, lays 32
  jittered and smoothed points and velocities along a random line, and starts four side branches from each.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 511 | `crate_update` | 12, 8, 19 |
| 7031 | `func_L01_00329E70` | 34 |
| 6465 | `item_machine_update` | 10 |
| 6800 | `func_L01_003BC530` | 8 |
| 3305 | `scenery_color_pulse_update` | 7 |
| 6886 | `galactic_ranger_update` | 4 |
| 7032 | `actor_script_update` | 4 |
| 6626 | `challenge_terminal_update` | 3 |
| 7877 | `breakable_wreck_1edf_update` | 3 |
| 6476 | `rider_carrier_update` | 2 |
| 2871 | `water_surface_update` | 1 |
| 3950 | `cutscene_trigger_update` | 1 |
| 4222 | `vehicle_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6679 | `hover_vehicle_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7046 | `ride_update` | 1 |
| 7549 | `func_L01_005195E0` | 1 |

4 more placed mobys have a class without an update function: scenery and marks for the code.
