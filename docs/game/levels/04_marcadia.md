# Marcadia (level 4)

The Capital City of Marcadia, under attack by Tyhrranoids. The Rangers fight beside the hero for the palace, a laser
puzzle opens the way to the President, and the ranger missions start from here.

Missions, by their texts on the disc **(data)**:

- Fly to Marcadia

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/04_marcadia/` (27 files: effects 1, gameplay 13, hero 6, movie 1, render 1, ui 3, weapons 2).
The pvars of its classes are in [`include/pvars/marcadia.h`](../../../include/pvars/marcadia.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3110 | `marcadia_help_director_update` | 1 | Update of Marcadia's event moby. |
| 4398 | `energy_tube_update` | 1 | Update of an animated effect that only runs while its chunk of the level is current and is removed once the hero comes within 8 units. |
| 5969 | `beam_follower_update` | 1 | Update of a walking carrier of a laser receiver: it sets itself up, then each frame picks its target point from the deflected beam, walks towards it or waits there, plays a sound when the receiver is first lit and keeps its parts in place. |
| 5972 | `sparking_breakable_update` | 6 | Update of a breakable object: any hit destroys it, after which it throws off sparks every so often. |
| 6501 | `marcadia_gift_character_update` | 1 | Update of a character who watches the hero. |
| 6802 | `galactic_ranger_solo_update` | 8 | Update of a two-part Galactic Ranger that acts on its own (legs, with the torso moby at pvar +0x300). |
| 6988 | `item_presentation_pickup_update` | 1 | Update of the pickup for item 0x12, removed at once if `item_owned_12` is set. |
| 7054 | `light_bridge_segment_update` | 10 | Update for one segment of a chain of platforms, probably a light bridge. |
| 7359 | `marcadia_breakable_update_a` | 44 | Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of class 0x1CC9, sprays particles with an explosion above it, drops bolts and removes itself. |
| 7379 | `marcadia_breakable_update_b` | 78 | Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of class 0x1F25, sprays particles with an explosion just off it along its own axes, drops bolts and removes itself. |
| 7380 | `marcadia_small_breakable_update` | 27 | Update for a small breakable object: on any hit it plays a sound, throws debris, drops bolts and removes itself. |
| 7384 | `breakable_smoke_burst_update_marcadia` | 12 | Update for a breakable object: on any hit it plays a sound, throws debris, spawns a moby of class 0x1F22, bursts smoke above it, drops bolts and removes itself. |
| 7390 | `breakable_scaled_smoke_burst_update_marcadia` | 8 | Update for a breakable object: on any hit it plays a sound, throws debris, bursts smoke above it (scaled to its size), drops bolts and removes itself. |

## How the parts work

### Effects

`effects/break_smoke_burst.c`:

- `break_smoke_burst`: Throws 15 pairs of spinning smoke-like particles from pos + off, in random directions on the
  negative y side of the moby's own axes: one short drift and one faster, faint puff each.
- `break_smoke_burst_scaled`: Throws 15 pairs of spinning particles from pos + off in random directions, with their
  distances and speeds scaled by the moby's size.

### Gameplay

`gameplay/energy_tube_draw.c`:

- `energy_tube_draw`: Draw callback of the effect above: builds seven textured strips facing the camera side, with
  colors pulsing between tuning values and fading with the two scrolling phases, then draws them as a ring of quads in
  two passes.

`gameplay/galactic_ranger_ground_smoke_spawn.c`:

- `galactic_ranger_ground_smoke_spawn`: If the ground is less than 12 units below the position, spawns count smoke
  particles on it, fainter from 6 up: probably dust kicked up by a jet.
- `galactic_ranger_jet_smoke_update`: Every other frame (staggered by the moby's id), spawns ground smoke below each
  of the moby's two jet points.

`gameplay/galactic_ranger_solo_set_flight.c`:

- `galactic_ranger_solo_order_takeoff`: Orders the ranger into state 13, which waits for its timer before taking
  off; clears that timer and restarts its standing animation.
- `galactic_ranger_solo_set_flight`: Sets up a flight: a short random delay, the heading (arg1, jittered by half a
  degree), the starting circle angle (arg1 + arg2), a random radius of 4 to 6 units and the distance along the heading
  (arg3) past which the ranger may leave.
- `galactic_ranger_solo_set_home`: Sets the ranger's home position (pvar +0x2D0).
- `galactic_ranger_solo_copy_settings`: Copies the ranger's target-search settings and home position from a source
  moby, then restarts its standing animation.
- `galactic_ranger_solo_class_value_get`: Returns 0.75.

`gameplay/galactic_ranger_solo_set_sequence.c`:

- `galactic_ranger_solo_set_sequence`: Blends the ranger's legs to a sequence, and the torso with them, unless the
  legs already play it.
- `galactic_ranger_solo_take_damage`: Takes a pending hit on an enemy: scales and applies the damage to its health,
  picks a reaction level (1 light to 3 heavy, 4 dead; 6 replaces 1 to 3 when force_heavy is set), and unless the
  reaction is suppressed applies the knockback and switches to the reaction state.
- `galactic_ranger_solo_knockback_setup`: Sets up the reaction to a hit of the given level: marks the enemy dead for
  levels 4 and 5, works out the knockback velocity from the hit's push (following the level's gravity where it is not
  straight down) and the reaction's timers.
- `galactic_ranger_solo_hover`: Flies the ranger one frame: steers its velocity (pvars +0x110) towards a point
  circling its home position with limited turn and speed, sets the climb rate by state and by the hero's height, moves
  it and records the ground height below.
- `galactic_ranger_solo_jets_draw`: Draw callback for the jet flames under the ranger's points 1 and 2.

`gameplay/galactic_ranger_solo_timers_tick.c`:

- `galactic_ranger_solo_timers_tick`: Counts down the frame timer at pvar +0x2F0 and counts up the moby's time in
  its state, stopping at 0xFFFF.

`gameplay/galactic_ranger_solo_update.c`:

- `galactic_ranger_solo_prelude`: The common first part of the ranger's frame: initializes it, handles hits, keeps
  the torso attached, notes whether the hero is in its two cuboids, joins the enemy roster and looks for a target.
- `galactic_ranger_solo_init`: Initializes the ranger: home position, hit and walker settings, default health and
  the torso moby (class 0x19C1).
- `galactic_ranger_solo_remove`: Removes the ranger and its torso.

`gameplay/galactic_ranger_update.c`:

- `galactic_ranger_update_l04`: Marcadia's build of the Galactic Ranger's update (the legs; the torso is at pvar
  +0x550).

`gameplay/item_presentation_start.c`:

- `item_presentation_start`: Starts the item presentation: stands the hero 2.5 units from the pickup facing it, sets
  up the scripted camera to one side, puts the pickup at the hero in its presentation sequence, starts the hero's
  animation and a voice stream if none is playing, and switches to state 2.

`gameplay/marcadia_auto_aim_find_target.c`:

- `marcadia_auto_aim_find_target`: Auto-aim search: looks along the aim from a point for the best moby to shoot at
  among those with a damage record and class category 5, preferring one close in front of the hero and otherwise the
  nearest inside a narrow angle with a clear line.

`gameplay/pickups/vendor_item_available_marcadia.c`:

- `vendor_item_available_marcadia`: Returns 1 in challenge mode.

### Hero

`hero/hero_change_state_marcadia.c`:

- `hero_change_state_marcadia`: Changes the player's action, initializes its movement parameters and selects
  animation.

`hero/hero_l04_apply_movement.c`:

- `hero_l04_apply_movement`: Moves the hero for this frame: caps his velocity, adds it and any push to his position,
  resolves collision (again after any platform carry) and records how far he actually moved and the speeds and slope
  derived from that.

`hero/hero_state_movement.c`:

- `hero_state_movement`: Sets the hero's speed, heading and turning for the frame according to his state, with
  special handling for the flip (state 0xB) and a general stick-driven case that slows him when no other state
  applies.

`hero/hero_transitions_marcadia.c`:

- `hero_transitions_marcadia`: This level's copy of `hero_transitions`: decides from input, ground and hits which
  state the hero goes to.

`hero/hero_update_state_marcadia.c`:

- `hero_update_state_marcadia`: Marcadia's copy of hero_update_state (`hero_update_state`): runs the hero's current
  state (hero +0x25C4) for one frame, steering him, setting his target speed and velocity, picking animations, posing
  body joints and dealing attack damage as each state needs.

### Movie

`movie/cutscene_update_marcadia.c`:

- `cutscene_update_marcadia`: Per-frame update of the Marcadia cutscenes: sets up color pulses, draw callbacks and
  other fix-ups for the playing scene's mobys by class, and runs an extra effect during scene 5 on level 4.

### Render

`render/light_bridge_is_switched_on.c`:

- `light_bridge_is_switched_on`: Returns 1 if the moby has been switched on: the level moby numbered in its pvars is
  triggered, or its progress flag for the current level is set.
- `light_bridge_segment_index`: Returns how many other mobys of the moby's group lie on the negative side of its own
  x axis, which gives its place in the chain.
- `moby_group_all_on_sequence`: Returns 1 if every moby of the moby's group is on the animation sequence given (the
  byte), and 0 as soon as one is not.
- `light_bridge_draw`: Draw callback for the whole chain.
- `light_bridge_chime`: Plays the segment's sound 0 at one of six pitches picked at random, never the same one twice
  in a row; the pitch is halved in scale while the switched-off blend is non-zero.
- `light_bridge_target_angle`: Returns the angle this segment should lean to: the average of the x angles of the
  segments before and after it (0 for a missing one), plus, while the hero stands on this segment, an amount
  proportional to how far to the side he is.
- `light_bridge_swing_step`: Advances the segment's swing by one frame: a damped spring turns its x angle towards
  the target angle.

### Ui

`ui/unlock_rows_refresh_all_bits_marcadia.c`:

- `unlock_rows_refresh_all_bits_marcadia`: Refreshes the unlocked byte of every entry in a table (ended by a zero
  first word) according to the entry's mode: one progress bit, all of a list of bits, or nothing but challenge mode.

`ui/unlock_rows_refresh_any_bit_marcadia.c`:

- `unlock_rows_refresh_any_bit_marcadia`: Refreshes the unlocked byte of every entry in a second table of the same
  kind (ended by a zero first word): one progress bit, any of a list of bits, or a global byte, according to the
  entry's mode.

`ui/unlock_rows_refresh_override_marcadia.c`:

- `unlock_rows_refresh_override_marcadia`: Refreshes the unlocked byte of every entry in a third table of the same
  kind: all of a list of progress bits, one bit, a global byte, or always set, according to the entry's mode.

### Weapons

`weapons/beam_follower_update.c`:

- `beam_follower_init`: Sets up the beam follower: links the receiver and the other part from its moby group to it,
  sets its walker parameters and attachments, and, if its progress flag is already set, puts it straight at its final
  cuboid.
- `beam_follower_find_target`: Looks for a new place to walk to: while its laser emitter is on and the Refractor is
  deflecting that beam, casts a line from the Refractor along its facing, and takes the wall point it hits if that
  lies on the follower's own surface, inside its allowed cuboid and shape group and near enough.
- `sparking_breakable_throw_sparks`: Throws two sprays of particles from the broken object, one to each side, and
  waits 75 to 150 frames before the next.
- `sparking_breakable_destroy`: Destroys the breakable object: throws debris, glints, smoke, sparks and blast
  pieces, spawns the wreck moby (class 0x1C77), turns off its own collision and drawing, plays a sound and drops
  bolts.

`weapons/laser_l04_beam_trace.c`:

- `qcopy_0035A6E0`: Copies a 16-byte vector as one quadword.
- `laser_l04_beam_trace`: Traces one segment of a laser beam (0 is the emitter's beam and 2 the relay's; 1 and 3
  carry their continuations past the Refractor or a target).

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 505, 511 | `crate_update` | 208, 29, 1, 1, 4, 44 |
| 6630 | `inactive_controller_update` | 158 |
| 5821 | `tyhrranoid_one_eyed_update` | 126 |
| 6629 | `enemy_spawner_update` | 64 |
| 7031 | `func_L01_00329E70` | 45 |
| 5861 | `tyhrranoid_three_eyed_update` | 40 |
| 6627 | `challenge_round_update` | 37 |
| 6476 | `rider_carrier_update` | 32 |
| 6306 | `mecha_tyhrranoid_update` | 21 |
| 4545 | `laser_emitter_update` | 19 |
| 6240 | `laser_receiver_update` | 19 |
| 6800 | `func_L01_003BC530` | 18 |
| 7086 | `destructible_l04_update` | 14 |
| 6886 | `galactic_ranger_update` | 13 |
| 7032 | `actor_script_update` | 12 |
| 2000 | `func_L01_0033D390` | 10 |
| 3171 | `bank_reward_trigger` | 10 |
| 6317 | `tyhrranoid_saucer_update` | 10 |
| 6776, 7303 | `rail_group_update` | 4, 5 |
| 6626 | `challenge_terminal_update` | 8 |
| 6364 | `moby_mover_update` | 7 |
| 6864 | `turret_chain_node_update` | 7 |
| 6576 | `layered_water_update_l02` | 6 |
| 6748 | `area_l04_switch_update` | 6 |
| 2903 | `bolt_crank_update` | 5 |
| 6376 | `progress_mover_update` | 5 |
| 6628 | `mission_result_update` | 5 |
| 805 | `checkpoint_moby_update` | 3 |
| 1134 | `titanium_bolt_update` | 3 |
| 3950 | `cutscene_trigger_update` | 3 |
| 3168 | `teleporter_pad_l02_update` | 2 |
| 3305 | `scenery_color_pulse_update` | 2 |
| 6431 | `func_L01_003A9928` | 2 |
| 6432 | `func_L01_003A9938` | 2 |
| 6869 | `mounted_turret_update` | 2 |
| 11 | `vendor_update` | 1 |
| 1039 | `hazard_cuboids_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 3546 | `area_switch_update` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6725 | `func_L03_00507030` | 1 |
| 6747 | `death_fade_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7949 | `camera_flythrough_check` | 1 |
| 8012 | `item_pickup_update` | 1 |
| 8027 | `camera_steer_zone_update` | 1 |

22 more placed mobys have a class without an update function: scenery and marks for the code.
