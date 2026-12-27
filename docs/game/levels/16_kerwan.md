# Kerwan (level 16)

Metropolis on Kerwan, with Tyhrranoids in the streets. The hero crosses the city in and over traffic, and at its end
fights Giant Klunk, the robot double of Clank.

Missions, by their texts on the disc **(data)**:

- Fly to Metropolis
- Defeat Giant Klunk

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/16_kerwan/` (40 files: enemies 7, gameplay 11, hero 1, math 1, moby 4, movie 5, particles 2, ui 3, weapons 6).
The pvars of its classes are in [`include/pvars/kerwan.h`](../../../include/pvars/kerwan.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3122 | `level16_script_update` | 1 | Update of a level controller: asks for two help messages when their conditions hold, hides a moby group in a certain cutscene or once a game bit is set, and early on may skip the departure sequence. |
| 3741 | `clock_update` | 2 | Update of a clock: reads the console's time once, then ticks every 50 frames, turns the three hands, shows or hides a moby on even hours, sets a flag at three and chimes the hour. |
| 6666 | `kerwan_boss_update` | 1 | Per-frame update of a Kerwan boss: after the shared upkeep (`kerwan_boss_upkeep`), runs its state machine, in which it moves between anchor mobys, throws energy balls, fires bursts of shots, taunts, flinches and dies. |
| 7011 | `kerwan_breakable_update` | 20 | When a hit arrives, plays the moby's sound, throws debris and four bursts of glint pieces from around it, and removes it. |
| 7037 | `kerwan_breakable_beam_update` | 1 | Update of a breakable object: when hit, throws debris, spawns a burst of light beams tinted 0x8EF3F4 with a texture that depends on the level, and switches to state 1, which removes it. |
| 7040 | `kerwan_breakable_beam_small_update` | 1 | A smaller variant of the breakable beam object: when hit, throws debris, spawns the beam burst with shorter beams and then removes itself through state 1. |
| 7047 | `kerwan_breakable_beam_alt_update` | 1 | Another variant of the breakable beam object: when hit, throws debris, spawns the beam burst and then removes itself through state 1. |
| 7089, 7093 | `path_vehicle_update` | 2, 6 | Update of a vehicle that follows a path: mirrors its visibility onto its companion moby, sets it up, and while running moves it and applies the change in position and angles to what it carries. |
| 7202 | `kerwan_breakable_parts_update` | 16 | Update of a damageable object with breakable parts: state 0 records its full part mask, part count and health, and state 1 applies any queued hit. |
| 7425 | `kerwan_energy_ball_update` | by code | Update of the boss's energy ball: held (state 0), flying until it strikes something or reaches the floor height (state 1, with trailing particles and a shrinking size), then an expanding shockwave that damages the hero once and fades out (state 2). |
| 7460 | `kerwan_exploding_object_update` | 10 | When hit, the object bursts: debris, sound, a spawned moby, particles, an explosion above it and a bolt drop, and it removes itself. |
| 7465 | `kerwan_boss_shot_update` | by code | Update of a homing shot: steers towards a moving target point with a capped step, leaves ember and line particles, and explodes on a collision, on arrival or after a maximum age, damaging what it touches. |
| 7468 | `beam_burst_update` | by code | Update of a beam burst: registers its draw callback every frame while the hero is within 40 units, and removes the moby once he is farther away. |
| 7475 | `kerwan_boss_fight_update` | 1 | Runs the Kerwan boss fight: waits for the hero to enter the arena (or for a trigger), plays the transition, places the boss and the hero and shows the arena, lowers a barrier when the boss is weak, and on victory cleans up, teleports the hero out and sets the progress flag. |
| 7931, 7932, 7933, 7934 | `attached_moby_update` | 2, 1, 1, 1 | Keeps the moby attached to a parent moby: on its first frame it records its position and rotation relative to the parent, and afterwards reapplies them. |

## How the parts work

### Enemies

`enemies/kerwan_boss_init.c`:

- `kerwan_boss_init`: Sets up the Kerwan boss's private data on its first frame: health (lowered after four or more
  attempts at the fight), timers, node indices, color and initial state.
- `kerwan_boss_timers_update`: Per-frame upkeep of the Kerwan boss: advances a saturating frame counter, runs down
  its timers and drives the two joint layers in its private data.

`enemies/kerwan_boss_lead_target.c`:

- `kerwan_boss_lead_target`: Leads a throw at the hero's anchor moby: shifts the point by how far that moby will
  travel along its spline in the given number of frames, then subtracts the drift over the same time, and writes the
  result to the last vector.

`enemies/kerwan_boss_mark_aim.c`:

- `kerwan_boss_mark_aim`: Picks the anchor moby in the hero's slot and stores, relative to that moby, the hero's
  offset with its height replaced by 1.618, together with the current frame number.
- `kerwan_boss_aim_point`: Writes the world position of the saved aim point: the stored offset turned by the anchor
  moby's matrix and added to its position.
- `polar_003CC1A8`: from an angle and a radius: the point on the circle round the origin, z cleared
- `kerwan_boss_jet_particles`: While the boss hovers (movement mode 2), emits jet particles from two of its joints
  and, scaled by how close each joint is to the ground, a ring of dust on the ground below.

`enemies/kerwan_boss_move.c`:

- `kerwan_boss_move`: Moves the Kerwan boss towards a goal point and turns it to a yaw, according to its movement
  mode: mode 2 hovers (with a looping sound and a height that depends on the distance), mode 0 walks, any other only
  stops the sound.

`enemies/kerwan_boss_shot_spawn.c`:

- `kerwan_boss_shot_spawn`: Spawns the boss's shot (class 0x1D29) at a start point, facing as its owner does, and
  records the target, drift and two tuning values; returns it, or 0 if it could not spawn.

`enemies/kerwan_boss_update.c`:

- `path_of`: The pvars viewed as words, shifted by the destination anchor slot.
- `path2_of`: The pvars viewed as words, shifted by two minus the boss's current anchor slot.
- `ent`: Address of word i from p.
- `kerwan_boss_upkeep`: Shared upkeep of the Kerwan boss each frame: initializes it, applies hits (with a flinch
  once enough damage has built up), sends it back to an anchor moby when it has strayed far, sets the fight phase from
  its health, shows the boss health bar, and tracks which anchor mobys the hero and the boss are on.

### Gameplay

`gameplay/kerwan_breakable_parts_shed.c`:

- `kerwan_breakable_parts_shed`: Reacts to a hit on the object with breakable parts: throws sparks and dust at the
  hit according to how much health is gone, and knocks off parts, choosing among them by the direction of the hit.

`gameplay/kerwan_breakable_parts_update.c`:

- `kerwan_breakable_flutter_pieces_throw`: Forwards to `flutter_pieces_spawn` with fixed values 1.0, 0.3 and 0.013,
  passing on the moby, point, piece kinds, count, sizes and flags; callers use it to throw pieces from a point.
- `kerwan_breakable_parts_damage`: Subtracts a hit's damage from the object's health.

`gameplay/kerwan_breakable_update.c`:

- `kerwan_breakable_debris`: Plays the moby's sound and throws a level-tuned number of debris pieces from random
  points around it, spread sideways and forward by the two factors.

`gameplay/kerwan_energy_ball_arcs_update.c`:

- `polar_003E7350`: Sets a horizontal vector from a yaw and a radius, with z cleared.
- `kerwan_energy_ball_arcs_update`: Updates the energy ball's 32 lightning arcs.
- `kerwan_energy_ball_draw`: Draw callback of the energy ball: the arcs and, in the shockwave state, three rotating
  quads; otherwise glows at the arc ends and a central glow.

`gameplay/kerwan_energy_ball_launch.c`:

- `kerwan_energy_ball_launch`: Launches the held energy ball: stores its velocity, drift, speed, target moby and the
  frame at which it starts to fade, and switches it to the flying state.
- `kerwan_energy_ball_hold`: Keeps a held energy ball in the thrower's hands: sets its size, sets its velocity to
  reach the hand point next update and copies the drift.

`gameplay/kerwan_energy_ball_spawn.c`:

- `kerwan_energy_ball_spawn`: Spawns the Kerwan boss's energy ball (class 0x1D01) at a point with a full size and
  damage, gives it the next of eight sets of lightning arcs and returns it, or 0 if no moby slot is free.

`gameplay/kerwan_energy_ball_update.c`:

- `dir_003E6D40`: A random offset from the ball's center: random yaw and pitch, with a length up to a fraction of
  its size.

`gameplay/navigation/path_cache_segment_lengths.c`:

- `path_vehicle_init`: Initializes the path vehicle: sets its starting speed, saves its start position and angles,
  spawns the class 0x1BB3 companion for class 0x1BB1, measures its path and enters state 2.
- `path_cache_segment_lengths`: Caches the length of each segment of a looped path (at most 256 points) unless that
  path is already cached.
- `path_vehicle_move`: Advances the vehicle along its path and places it between points ahead and behind.
- `path_advance`: Moves a path parameter (segment index plus fraction) forward by a distance, using the cached
  segment lengths.
- `path_retreat`: Moves a path parameter back by a distance, using the cached segment lengths, and returns the new
  parameter.
- `path_point_offset`: Writes the point at a path parameter, offset sideways by a distance, interpolating between
  the two neighbouring offset points.
- `path_node_offset`: Writes path point `index` moved sideways, level with the ground and at right angles to the
  line between its neighbors.
- `path_vehicle_set_running`: Starts or resets a path vehicle and, first, the leader it follows: non-zero places it
  on its path and runs it; zero returns it and its companion to the start.

`gameplay/pickups/vendor_item_available_kerwan.c`:

- `vendor_item_available_kerwan`: Returns whether an id counts as available for an index: true if
  `challenge_mode_active` says so, if id 0x67 has its flag set, or if the id's table entry names that index or has its
  flag set.

### Hero

`hero/hero_ground_carry_hold_kerwan.c`:

- `hero_ground_carry_hold_kerwan`: Stores `frame_counter` (probably the game tick counter) plus value in
  `ground_carry_end_frame`, probably setting a time that many ticks ahead.

### Math

`math/random_point_around.c`:

- `random_point_around`: Writes a random point on the horizontal plane around a base point, at a distance between
  the two bounds in a random direction.
- `beam_burst_spawn`: Spawns a burst of light beams (class 0x1D2C): stores the axis, tint, size, texture and beam
  length, then places four points, the first ones fixed near the position and the rest scattered, each with its own
  width and texture offset.
- `axis_beam_draw`: Draws one beam of the given length centered on a point along an axis, after moving the point
  towards the camera by a given distance.

### Moby

`moby/moby_l16_color_pulse_rgb.c`:

- `moby_l16_color_pulse_rgb`: Pulses a moby's color: a sine with the given period (in 60 Hz frames, scaled to 50 Hz)
  swings each of red, green and blue from its base value by up to its swing, and the color eases 6% of the way there.

`moby/moby_offset_to_local_axes_kerwan.c`:

- `moby_offset_to_local_axes_kerwan`: Takes the offset from a point to the moby, capped in length, and writes its
  scaled components along the moby's left and forward axes.

### Movie

`movie/kerwan_cinematic_arcs_init.c`:

- `kerwan_cinematic_arcs_init`: Initializes ten lightning arcs with their colors and wobble and, if a moby is given,
  scatters nine target points widely around it.
- `kerwan_cinematic_arcs_draw`: Draw callback that draws the ten lightning arcs.
- `kerwan_cinematic_arc_origin_set`: Sets the first arc point to the moby's position plus an offset.
- `kerwan_cinematic_arc_set`: Sets one lightning arc's ends (the first relative to the moby, if given, the second
  absolute), sets its colors and moves its handles with `curve_handles_wobble`.

`movie/kerwan_cinematic_exhaust.c`:

- `kerwan_cinematic_exhaust`: Puffs a spinning sprite from each of two fixed points with a little random velocity
  and life.

`movie/kerwan_cinematic_fire.c`:

- `kerwan_cinematic_fire`: Spawns a projectile from a random point in a box around the moby plus an offset, aimed
  back towards it with some jitter; the kind picks which of two spawners is used, and half the time it plays a sound.

`movie/kerwan_cinematic_update.c`:

- `kerwan_cinematic_update`: Per-frame update of the Kerwan cutscenes: applies class-specific fix-ups to the playing
  scene's mobys (hidden parts, color pulses, draw callbacks) and then, on level 16, runs the frame-timed effects of
  scenes 0 to 3: projectiles, lightning arcs, the ring effect, debris and explosions.

`movie/kerwan_cutscene_screen_update.c`:

- `kerwan_cutscene_screen_update`: Sets up level 16's opening state: resets a few globals and, on level 16, starts
  `cutscene_screen_setup` on a data block and copies a saved value into its record.

### Particles

`particles/kerwan_breakable_part_debris.c`:

- `kerwan_breakable_part_debris`: Throws pieces from one of three fixed offsets on the moby, chosen by an index from
  1 to 3.
- `kerwan_breakable_pieces_throw`: Throws the given number of pieces of kinds 0x68 and 0x69 from half a unit above a
  point.
- `kerwan_breakable_dust`: Spawns two dust or smoke sprites drifting upward from the point's x and y, at 1.179 above
  the object's height.
- `kerwan_breakable_sparks`: Spawns one large spinning sprite and twenty small ones with random upward velocities at
  the point, 1.179 above the object's height.
- `kerwan_breakable_part_remove`: Removes one breakable part: clears its bit in the moby's part mask, lowers the
  remaining part count and throws pieces for it.

`particles/kerwan_particle_vent_emit.c`:

- `kerwan_particle_vent_emit`: Sends two sprays of particles from the moby in opposite z directions with some random
  sideways velocity, then stores a random delay of 90 to 180 sixtieths, converted to frames, in its private data.

### Ui

`ui/menu_1c3_refresh_rows_kerwan.c`:

- `menu_1c3_refresh_rows_kerwan`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

`ui/menu_1c4_refresh_rows_kerwan.c`:

- `menu_1c4_refresh_rows_kerwan`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

`ui/unlock_menu_refresh_entries_kerwan.c`:

- `unlock_menu_refresh_entries_kerwan`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

### Weapons

`weapons/beam_burst_draw.c`:

- `beam_burst_draw`: Draw callback of a beam burst: draws its four beams, the first ones steady and the rest
  pulsing; a pulsing beam that has finished is moved to a new random point and restarted.
- `kerwan_boss_arena_set_visible`: Shows or hides the boss arena's anchor mobys and the mobys linked to them.

`weapons/beam_burst_draw_pulse.c`:

- `beam_burst_draw_pulse`: Draws a pulsing beam: widens it a little each frame, fades its alpha in and out over its
  life and draws it offset slightly along the axis.

`weapons/beam_burst_draw_steady.c`:

- `beam_burst_draw_steady`: Draws the two layers of a steady beam at a point and scrolls its texture offset
  downward, wrapping from -10 back to 10.

`weapons/kerwan_breakable_beam_alt_update.c`:

- `sound_003DE7E8`: Picks the beam texture for the current level (0x10 or 0x401); leaves it unset on any other.

`weapons/laser_l16_beam_trace.c`:

- `laser_l16_beam_trace`: Traces one of a laser emitter's four beam segments for this frame.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 505, 511 | `crate_update` | 87, 11, 1, 42, 22 |
| 4939, 7238, 7241, 7245, 7246 | `rail_group_update` | 1, 15, 20, 30, 1 |
| 5821 | `tyhrranoid_one_eyed_update` | 32 |
| 5861 | `tyhrranoid_three_eyed_update` | 31 |
| 7344 | `breakable_l16_update` | 24 |
| 6969 | `tyhrranoid_four_eyed_update` | 17 |
| 6626 | `challenge_terminal_update` | 6 |
| 6800 | `func_L01_003BC530` | 6 |
| 3171 | `bank_reward_trigger` | 4 |
| 6476 | `rider_carrier_update` | 4 |
| 11 | `vendor_update` | 3 |
| 805 | `checkpoint_moby_update` | 3 |
| 3950 | `cutscene_trigger_update` | 3 |
| 1134 | `titanium_bolt_update` | 2 |
| 4545 | `laser_emitter_update` | 2 |
| 6240 | `laser_receiver_update` | 2 |
| 6465 | `item_machine_update` | 2 |
| 803 | `linked_hidden_object_update` | 1 |
| 2903 | `bolt_crank_update` | 1 |
| 3174 | `floating_attachment_moby_update` | 1 |
| 3546 | `area_switch_update` | 1 |
| 3921 | `teleporter_update` | 1 |
| 4909 | `lens_flare_update` | 1 |
| 5662 | `flame_enemy_update` | 1 |
| 5670 | `hover_ride_update` | 1 |
| 6364 | `moby_mover_update` | 1 |
| 6376 | `progress_mover_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7315 | `bobbing_path_object_update` | 1 |
| 7505 | `phoenix_collectible_b4_update` | 1 |
| 7549 | `func_L04_00523E58` | 1 |

20 more placed mobys have a class without an update function: scenery and marks for the code.
