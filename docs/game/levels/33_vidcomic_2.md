# Vid-comic 2 (level 33)

The second vid-comic, with its own enemies and spawners.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/33_vidcomic_2/` (33 files: gameplay 28, render 2, ui 3).
The pvars of its classes are in [`include/pvars/vidcomic_2.h`](../../../include/pvars/vidcomic_2.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 5962 | `vidcomic_spitter_update` | 13 | Update for the vid-comic spitter, an enemy that walks side to side, charges up and sprays globs (class 0x174B) along its facing direction. |
| 5963 | `vidcomic_glob_update` | by code | Update for the glob projectile (class 0x174B): state 0 bursting, 1 flying, 2 bouncing. |
| 5983, 5984, 5985 | `vidcomic_blob_update` | 4, 1, 7 | Update for the vid-comic splitting blob in its three sizes (classes 0x1761 large, 0x1760, 0x175F small; probably the comic's amoeboids): waits to be woken, emerges or drops in, wanders, chases and hops at the hero, takes hits, and on death splits into two of the next size down. |
| 6407 | `vidcomic_breakable_update_l33` | 42 | Update of a breakable moby: state 0 switches to the class in pvars+0 if it differs, state 1 waits to be triggered or hit by the hero or the hero's weapon, and state 2 throws debris and then changes to the class in pvars+4, or hides when that is negative. |
| 6533 | `vidcomic_triggered_explosion_update` | 6 | Update of a moby that waits to be triggered, then sets off an explosion where it is and hides itself for good. |
| 7125 | `vidcomic_electric_arc_update` | 15 | Update of an electric arc hazard between two points. |
| 7704 | `vidcomic_narrator_update_l33` | 1 | Update of the level's voice line moby: sets itself up in state 0, picks the next line to play while the voice stream is idle and none is pending, and then watches the stream. |

## How the parts work

### Gameplay

`gameplay/aim_l33_cone_target_search.c`:

- `aim_l33_cone_target_search`: from this repo's `aim_cone_target_search` (its twin)

`gameplay/infector_splash_gas.c`:

- `infector_splash_gas_l33`: Spawns one gas cloud at a random spot within 0.6 units around pos, with random start
  size, end size and life.

`gameplay/level_gate_passed_l33.c`:

- `level_gate_passed_l33`: from `unlock_entry_available_crash_site`

`gameplay/vidcomic/vidcomic_blob_budget_change.c`:

- `vidcomic_blob_budget_change`: Adds or takes away a splitting blob's weight (1 small to 3 large, from its class)
  in the running total.
- `vidcomic_blob_goal_x`: Returns the x a blob should head for: its target x, or a point just short of another blob
  that is in the way.
- `vidcomic_blob_pick_wander_target`: Picks a blob's next wander target: a fixed distance ahead when it has no
  patrol cuboid, else a random x between it and the cuboid's edge in the direction it faces.

`gameplay/vidcomic/vidcomic_blob_common_update.c`:

- `vidcomic_blob_common_update`: Per-frame upkeep of a splitting blob: timers, hits (damage, knockback, hit or death
  state; globs do no harm), keeping on the hero's depth, stopping the hero walking into it, and removal once off
  screen and no longer needed.
- `vidcomic_blob_ledge_ahead`: Returns 1 if the ground at the point where a blob would come to a stop (ahead at its
  top speed) is at least as far below it as that point is away, probably a ledge.

`gameplay/vidcomic/vidcomic_blob_droplet_particle_update.c`:

- `vidcomic_blob_droplet_particle_update`: Particle update for droplets coming off a splitting blob: on the first
  frame starts around its joint 2, taking the blob's motion when it is hit or dying or flying outward when it bursts;
  then falls, fades in with age, rolls and shrinks.

`gameplay/vidcomic/vidcomic_blob_set_state.c`:

- `vidcomic_blob_set_state`: Sets a splitting blob's state and starts the animation, at the speed for its size, that
  goes with it.
- `vidcomic_blob_init`: Sets up a splitting blob's pvars with health, damage and random speeds and accelerations for
  its size, and registers its four particle emitters the first time.

`gameplay/vidcomic/vidcomic_blob_spawn.c`:

- `vidcomic_blob_spawn`: Spawns a splitting blob of the given size index (0 large) at pos with a starting velocity,
  if the weight budget allows or force is set; it starts dormant when it has a jump cuboid or is a small one with a
  moby to trigger.

`gameplay/vidcomic/vidcomic_blob_trail_update.c`:

- `vidcomic_blob_goo_particle_update`: Particle update for goo thrown off a splitting blob: flies with gravity until
  it hits something, then sticks, shrinks and fades, follows the moby it stuck to and creeps towards a point above its
  origin.
- `vidcomic_blob_trail_update`: Particle update for the slime trail a moving splitting blob leaves (probably): a
  two-ended strip on the floor that stretches behind the blob until it is too long or the blob stops, then settles and
  narrows.

`gameplay/vidcomic/vidcomic_camera_update_l33.c`:

- `vidcomic_camera_update_l33`: Computes the side-view camera position for a vid-comic level: x and z are fixed,
  follow the hero or hold according to the settings' modes, the distance in y widens with the cuboid, and the result
  is eased from the previous position with a dead zone.

`gameplay/vidcomic/vidcomic_electric_arc_draw.c`:

- `vidcomic_electric_arc_draw`: Draw callback of the electric arc: animates it, then wobbles and draws the jagged
  curve.

`gameplay/vidcomic/vidcomic_electric_arc_update.c`:

- `vidcomic_electric_arc_animate`: Animates the arc's look for this frame: copies the end points into the curve
  record, then pulses its widths and colors along repeating curves, each with its own random phase.
- `vidcomic_electric_arc_is_on`: Returns 1 when the current point in the arc's cycle (level time modulo the period
  at pvars+0x114) falls inside one of its four on windows.
- `vidcomic_electric_arc_damage`: Traces a line between the arc's end points and queues damage on a moby it crosses.
- `vidcomic_electric_arc_init`: Sets up the arc: hides the moby itself, takes the end points from the two cuboids in
  the settings (or the moby's position and 2 units along x), picks random animation phases and, the first time, fills
  the shared curve style.

`gameplay/vidcomic/vidcomic_enemy_spawner_run_entry.c`:

- `vidcomic_enemy_spawner_run_entry`: Carries out entry i of the moby's table of 0x30-byte actions, chosen by class
  id: 0x174A marks another moby as triggered, 0x174B spawns something with a fixed velocity, and 0x175F to 0x1761
  spawn one of three variants with a random velocity.

`gameplay/vidcomic/vidcomic_faces_left.c`:

- `vidcomic_faces_left`: Returns 1 if the moby's yaw is nearer the angle for facing -x (left) than the one for
  facing +x.
- `vidcomic_blob_rising_particle_update`: Particle update for a rising particle around the owner (used by the effect
  a blob shows after a class 0x173F hit): starts on a random point of a disc, accelerates along z and animates size,
  color, alpha and roll.

`gameplay/vidcomic/vidcomic_glob_burst_update.c`:

- `vidcomic_glob_burst_update`: State 0 of a glob, the burst: on entry deals area damage (only if it can split) and
  plays a sound, then keeps emitting particles and fades out until its timer ends and it is removed.

`gameplay/vidcomic/vidcomic_glob_fly_update.c`:

- `vidcomic_glob_fly_update`: State 1 of a glob, flying: moves under gravity and spins; on running into something
  other than its owner or a splitting blob it damages the hero if that is what it hit, splits and bursts.
- `explode_003505D8`: the target was reached: stop the looping sound if it is still this moby's, then burst
- `vidcomic_glob_bounce_update`: State 2 of a glob, bouncing: falls with gravity, loops a sound and reflects off
  floors.

`gameplay/vidcomic/vidcomic_glob_spawn.c`:

- `vidcomic_glob_trail_particle_update`: Particle update for the drops trailing a flying glob: on the first frame
  starts at a random point of the glob with a velocity that does not point along the glob's motion, then falls, fades
  in alpha with age, rolls and shrinks.
- `vidcomic_glob_spawn`: Spawns a glob (class 0x174B) at pos with the given velocity, owner, opacity, gravity,
  radius, size and spin; returns it or 0.

`gameplay/vidcomic/vidcomic_glob_split.c`:

- `vidcomic_glob_split`: Breaks a glob into a random number of smaller ones, thrown back against its velocity and
  out to either side, using the splitting settings in its pvars.

`gameplay/vidcomic/vidcomic_glob_update.c`:

- `vidcomic_remove_if_off_screen`: Removes the moby when it is outside the vid-comic camera's view by more than the
  margin `vidcomic_glob_view_margin`.
- `vidcomic_glob_set_split`: Stores a glob's splitting settings in its pvars: the speed, gravity, count range,
  class, radius, size and sideways spread of the smaller globs it breaks into.

`gameplay/vidcomic/vidcomic_narrator_update_l33.c`:

- `vidcomic_narrator_init`: Sets up the voice line moby: records the current number of set bits in
  `vidcomic_health_upgrade_bits` and marks no line as pending.
- `vidcomic_narrator_watch_stream`: Clears the pending flag once the voice stream is busy with a sound numbered 7000
  or higher, and starts a preloaded voice line when one is waiting and ready.
- `vidcomic_narrator_request_line`: Requests the next voice line that is due: one when the hero first enters the
  cuboid at pvars+0x20, one once at the start, and one each time the number of set bits in
  `vidcomic_health_upgrade_bits` changes.

`gameplay/vidcomic/vidcomic_spitter_splatter.c`:

- `vidcomic_spitter_splatter`: Splatter burst of the vid-comic spitter: puffs gas where rays cast downward along its
  forward axis hit the ground, then sprays sprites and sparks from pos in randomly turned and scaled copies of
  velocity (which is modified).

`gameplay/vidcomic/vidcomic_spitter_spray_particle_update.c`:

- `vidcomic_spitter_spray_particle_update`: Particle update for a jet of damaging droplets: on the first frame
  launches from the owner's joint 1 in a random direction within a narrow spread, then flies, deflects off what it
  hits, damages the hero while still bright enough, and animates color, size and roll.
- `vidcomic_spitter_charge_particle_update`: Particle update for the spitter's charge-up effect (probably): starts
  on a small ring round joint 1, drifts with acceleration along z while shrinking and fading, and rolls.

`gameplay/vidcomic/vidcomic_spitter_streak_particle_update.c`:

- `vidcomic_spitter_streak_particle_update`: Particle update for a streak shot from the owner's joint 1: the head
  flies at a fixed angle until it hits something, then stays stuck to that moby and follows it, while the tail trails
  behind at a limited length.

`gameplay/vidcomic/vidcomic_spitter_take_hits.c`:

- `vidcomic_spitter_take_hits`: Handles hits on the vid-comic spitter (damage, flash, knockback, then the hit or
  dying state), pushes the hero out of its body while it is not dying, and keeps it on the hero's depth plane.
- `vidcomic_spitter_init`: Sets up the vid-comic spitter's pvars (3 health if none was set, motion record, default
  activation ranges) and, the first time only, its three particle emitters.
- `vidcomic_spitter_set_state`: Sets the spitter's state and starts the matching animation; state 7 and state 10
  pick one of two idle animations at random.

`gameplay/vidcomic2_spawner_init_l33.c`:

- `vidcomic2_spawner_init_l33`: Initializes a moby with two weighted lists of up to eight entries: finds each list's
  length (ended by weight 0xFF and by a weight of 0 or less) and total weight, then hides and silences the moby.

### Render

`render/color_pack_dithered.c`:

- `color_pack_dithered`: Packs four float color channels into a 32-bit color, clamping each to 0..128.

`render/color_unpack_floats.c`:

- `color_unpack_floats`: Unpacks a packed 32-bit color into four floats in the order red, green, blue, alpha (0 to
  255).

### Ui

`ui/menu_rows_refresh_unlocked_vidcomic2.c`:

- `menu_rows_refresh_unlocked_vidcomic2`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

`ui/menu_rows_refresh_unlocks_l33.c`:

- `menu_rows_refresh_unlocks_l33`: Refreshes the unlocked flag of each entry in a table ended by a zero first word.

`ui/unlock_menu_refresh_entries_l33.c`:

- `unlock_menu_refresh_entries_l33`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 5618 | `sparkle_vanish_moby_update` | 60 |
| 5957 | `moving_l30_platform_update` | 42 |
| 5923 | `vidcomic_spawner_update` | 21 |
| 5751 | `vidcomic_weapon_pickup_update` | 5 |
| 6833 | `func_L01_004E6D10` | 5 |
| 6960 | `vidcomic_triggered_emitter_update` | 4 |
| 3174 | `floating_attachment_moby_update` | 3 |
| 6940 | `triggered_swing_update` | 2 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6834 | `bobbing_sparkle_object_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |
| 7801 | `vidcomic_exit_update` | 1 |
| 8029 | `vidcomic_titanium_bolt_update` | 1 |

1 more placed mobys have a class without an update function: scenery and marks for the code.
