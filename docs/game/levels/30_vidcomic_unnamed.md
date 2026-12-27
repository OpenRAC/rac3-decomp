# Vid-comic (unnamed) (level 30)

A level in the style of a vid-comic that the level list has without a name. Its code draws and moves its own objects,
so it is probably a test level for the vid-comics (assumed).

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/30_vidcomic_unnamed/` (19 files: effects 1, gameplay 14, ui 3).
The pvars of its classes are in [`include/pvars/vidcomic_unnamed.h`](../../../include/pvars/vidcomic_unnamed.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 4945 | `platform_rider_update_vidcomic_unnamed` | by code | Update of a moby carried by a platform: state 0 sets it up; state 1 finds how far the platform's motion would take it sideways, turns that into its animation speed and feeds a forward vector of that size to `moby_record_motion` to adjust its rotation. |
| 5015 | `vidcomic_beam_walker_update` | 15 | Update of a vid-comic enemy that patrols back and forth along x: after waiting in state 1 it walks, turning round at walls and ledges. |
| 5016 | `vidcomic_bomber_update` | 9 | Update of a vid-comic enemy that patrols, attacks and then rushes the hero, exploding when close (state 4). |
| 5570 | `vidcomic_crusher_update` | 20 | Update of a crusher that rises and falls on a fixed clock: sets it up in state 0, then picks the current part of the cycle and runs it. |
| 5625 | `vidcomic_turret_boss_update` | 1 | Update of a vid-comic boss that carries turrets and bomber droppers: waits for the hero to enter its cuboid, then fights in three phases that keep one, two and three attacks running, moving on as its health drops, and finally explodes and sets the byte at `vidcomic_level_request`. |
| 5626 | `vidcomic_leaping_boss_update` | 1 | Update of a vid-comic boss that fights from two sides of an arena: it waits for the hero to enter, shoots, leaps across to the other side and turns round, reacts to hits and is removed after its death animation. |
| 5633 | `vidcomic_shooter_update` | 9 | Update of a vid-comic shooting enemy: it turns to the side the arena lies on, sometimes switches between its two stances, winds up, fires on a set animation frame and recovers. |
| 5637 | `vidcomic_turret_update` | 29 | Update of one of the boss's turrets: state 1 or 3 fires at a fixed angle, state 2 tracks the hero, and state 4 is knocked out, after which it recovers with full health and returns to its set state. |

## How the parts work

### Effects

`effects/smoke_ring_spawn.c`:

- `smoke_ring_spawn`: Spawns n smoke particles flying outwards in an even ring in the x-y plane from pos. radius is
  their outward speed, spread a random addition to it, lo and hi the size range.

### Gameplay

`gameplay/aim_l30_cone_target_search.c`:

- `aim_l30_cone_target_search`: from this repo's `aim_cone_target_search` (its twin)

`gameplay/pickups/vendor_offers_item_vidcomic_unnamed.c`:

- `vendor_offers_item_vidcomic_unnamed`: from `unlock_entry_available_crash_site`

`gameplay/vidcomic/vidcomic_beam_spawn.c`:

- `vidcomic_beam_spawn`: Spawns a class 0x11AC moby (probably a beam) stretched between two points, which it keeps
  by pointer, with its owner, colors, sizes and random angles.

`gameplay/vidcomic/vidcomic_beam_walker_update.c`:

- `vidcomic_beam_walker_run_beam`: Runs the enemy's beam: damages along the line between joints 2 and 3 and in a
  small ball at joint 4, and recreates the beam moby when `vidcomic_beam_walker_rebuild_beam` is set.

`gameplay/vidcomic/vidcomic_bomber_fall.c`:

- `vec_load`: vec_load(): lqc2 into a "j" register, the value left for vec_sub_r() / vec_store2()
- `vec_sub_r`: vec_sub_r(): vsub.xyz of two loaded values, result left in a register
- `vec_store2`: vec_store2(): two sqc2 in one statement (retail stores a copy and an op's result back to back)
- `vec_add_l1`: vec_add_l1(): d = a + b; a loaded alone, b loaded and added in one statement, then sqc2
- `vidcomic_bomber_fall`: Moves the dropped bomber for one frame: applies gravity to its z velocity (stopping the
  fall on the ground), limits its x and z speeds, pushes it back out of whatever its collision sphere runs into, and
  moves it by the result.

`gameplay/vidcomic/vidcomic_bomber_snap_to_ground.c`:

- `vidcomic_bomber_snap_to_ground`: Probes for the ground with the moby's collision sphere.
- `vidcomic_bomber_burst`: The bomber's landing burst: spawns a ring of 48 smoke particles flying out from the moby
  in the x-y plane and, for about one in nine of them, a glare streak thrown upwards from nearby.
- `vidcomic_bomber_spawn`: Spawns a moby of class 0x1398 (probably the vid-comic bomber enemy) at pos with the given
  velocity, with its class scale multiplied by scale and value stored in its pvars.

`gameplay/vidcomic/vidcomic_bomber_update.c`:

- `vidcomic_beam_walker_take_hit`: Hit handling for the beam enemy: a hit sends it to state 3 (dying), otherwise it
  is kept on the roster and target search; finally locks its y to the hero's, keeping it on the side-scrolling plane
  (probably).
- `vidcomic_beam_walker_init`: Sets up the beam enemy: hit reaction and walker settings scaled by its size, its home
  position, and the beam between joints 2 and 3.
- `vidcomic_beam_walker_spin_joint`: Hooks a joint layer on the moby's point 0 once and spins it about axis 2 by 10
  degrees a frame.
- `vidcomic_beam_walker_damage_point`: Damages everything within 1 unit of the given point on the moby's behalf,
  with the strength taken from the byte at pvars +0x44.
- `vidcomic_bomber_take_hit`: Damage handling for the exploding enemy: a hit takes its damage from the health at
  pvars +0 and flashes it, exploding it at zero.

`gameplay/vidcomic/vidcomic_camera_zone_position.c`:

- `vidcomic_camera_zone_position`: Computes the camera position one vid-comic camera zone asks for. x and z are
  fixed, frame the hero or the ground under him, or follow his progress across a cuboid, by the zone's modes; the
  distance from the hero's plane is raised to fit the zone's cuboid.

`gameplay/vidcomic/vidcomic_crusher_run_state.c`:

- `vidcomic_crusher_run_state`: Runs the crusher's current state: 1 rests at the top, 2 comes down (damaging what is
  below), 3 lies at the bottom with a looping sound, 4 eases back up and turns its collision back on once the hero is
  not inside it.
- `vidcomic_crusher_cycle`: Works out where the crusher is in its cycle from the frame counter and its phase offset,
  stores the progress through that part (0 to 1) and switches state when a new part begins.
- `vidcomic_crusher_damage`: Damages whatever is under the descending crusher, pushing it down.

`gameplay/vidcomic/vidcomic_crusher_update.c`:

- `vidcomic_crusher_init`: Initializes the crusher: converts its five timings from 60 Hz to 50 Hz frames, takes its
  current z as the top of the travel and clears its sound slot.

`gameplay/vidcomic/vidcomic_turret_boss_pick_idle_aim.c`:

- `vidcomic_turret_boss_pick_idle_aim`: In phases 3 to 5, chooses what the boss's head does between attacks and for
  how long: a weighted random pick of the kind, and for kind 2 one of the running attack slots.
- `vidcomic_turret_boss_aim_at`: Sets the head joint's target angles so that the head points at target.
- `vidcomic_turret_boss_aim_direction`: Writes the unit direction the head currently points in, in the x-z plane, to
  out.
- `vidcomic_turret_boss_attack_progress`: Returns how far the attack in slot has got, from 0 to 1, or 0 outside
  phases 3 to 5.
- `vidcomic_turret_boss_part_position`: Writes the position of one of the boss's parts to out: joint 3 for part 0,
  else the moby of one of its turrets or bomber droppers (parts 1 to 4).
- `vidcomic_turret_boss_take_hits`: Handles hits on the boss.
- `vidcomic_turret_boss_init`: Initializes the boss: clears its attack slots and timers, resets the droppers, puts
  the four turrets into state 4 and hides the moby named by pvars +0x90 (probably an arena barrier).
- `vidcomic_turret_boss_attack_busy`: Returns 1 while the attack in slot is running.
- `vidcomic_turret_boss_start_dropper_attack`: Starts a bomber dropper attack (slot 3 or 4): picks its kind from the
  phase's weight table and restarts that dropper's timer and drop count.
- `vidcomic_turret_boss_start_head_attack`: Starts a head attack: picks kind 4 (sweep, in a random direction), 5 or
  6 from the phase's weight table and restarts the head's timer.
- `vidcomic_turret_boss_start_turret_attack`: Starts an attack of a turret pair (slot 1 or 2): picks a kind from the
  phase's weight table; kinds 1 and 2 put both turrets into that turret state with their start angles and start the
  slot's timer.
- `vidcomic_turret_boss_start_random_attack`: Picks one of the five attack slots that is not busy, weighted by the
  phase's table, starts its attack and returns the slot, or -1 if none can be picked.
- `vidcomic_turret_boss_drop_bomber`: Drops a bomber with zero velocity from just above the given boss part.
- `vidcomic_turret_boss_set_camera`: Sets the value of the camera controller (class 0x1B55) to 1 or 0, probably a
  camera zone's weight, and turns the clamp that keeps the hero in view off when flag is set, on otherwise.
- `vidcomic_leaping_boss_contact_damage`: Queues contact damage around the boss, a little above its origin, pushing
  what it touches towards the middle of the arena.
- `vidcomic_leaping_boss_fire`: Fires the boss's two shots from the joints of the side it faces.
- `vidcomic_leaping_boss_take_hits`: Handles hits on the boss unless it is invulnerable: takes off health and
  switches to the flinch state (7), or the death state (8) when none is left.
- `vidcomic_leaping_boss_set_camera`: Sets the value of the camera controller (class 0x1B55) to 1 or 0, probably a
  camera zone's weight, and turns the clamp that keeps the hero in view off when flag is set, on otherwise.
- `vidcomic_shooter_take_hits`: Handles hits on the shooting enemy.
- `vidcomic_shooter_face_side`: Turns the shooter towards the side its center point is on, and scales its matrix's
  second axis by how far round it has turned.
- `vidcomic_shooter_fire`: Fires the shooter's projectile from joint 0 to the left or right, higher in its second
  stance.
- `vidcomic_shooter_init`: Initializes the shooter: its height offset for the explosion, its turning rates from
  per-degree settings, and enters state 1.
- `vidcomic_turret_aim_joint`: Turns the turret's joint towards its aim angle, falling back to straight left or
  right when the angle is too low.
- `vidcomic_turret_fire`: While the hero is within range, fires one shot along the aim angle at the start of each of
  the turret's firing periods.
- `vidcomic_turret_take_hits`: Handles hits on a turret: flashes it, takes off health (pvars +0x50) and knocks it
  out (state 4) when none is left.
- `vidcomic_turret_setup`: Sets up a turret: restores its health and gives it an aim angle, a state to be in and a
  firing period, switching to the state at once if it is already initialized.
- `vidcomic_turret_track_hero`: Turns the turret's aim angle in the x-z plane towards the hero by at most its turn
  step (pvars +0x224), going the shorter way round.

`gameplay/vidcomic/vidcomic_turret_boss_rest_turrets.c`:

- `vidcomic_turret_boss_rest_turrets`: For each pair of the boss's turrets whose attack timer has run out, puts both
  back into turret state 4.

`gameplay/vidcomic/vidcomic_turret_boss_update.c`:

- `vidcomic_turret_boss_beam`: Fires the boss's beam for one frame: from joint 4 along the head's current aim, in
  the hero's depth plane.
- `vidcomic_turret_boss_update_droppers`: Runs the boss's two bomber droppers while their attacks are timed: moves a
  value in each dropper's pvars with the attack's progress and drops up to two bombers from each over its length.
- `vidcomic_turret_boss_steer_head`: Steers the boss's head.

### Ui

`ui/popup_unlock_list_refresh_any_vidcomic_unnamed.c`:

- `popup_unlock_list_refresh_any_vidcomic_unnamed`: Refreshes the unlocked flag of each entry of a table ended by a
  zero first word.

`ui/popup_unlock_list_refresh_forced_vidcomic_unnamed.c`:

- `popup_unlock_list_refresh_forced_vidcomic_unnamed`: Refreshes the unlocked flag of each entry of a table ended by
  a zero first word.

`ui/popup_unlock_list_refresh_vidcomic_unnamed.c`:

- `popup_unlock_list_refresh_vidcomic_unnamed`: Refreshes the unlocked flag of each entry of a table ended by a zero
  first word.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 5618 | `sparkle_vanish_moby_update` | 88 |
| 6361 | `vidcomic_conveyor_carry_hero` | 34 |
| 5559 | `moving_l30_platform_update` | 21 |
| 5587 | `vidcomic_crawler_update` | 12 |
| 5751 | `vidcomic_weapon_pickup_update` | 6 |
| 5661 | `func_L01_003B1350` | 3 |
| 6833 | `func_L01_00516468` | 3 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6389 | `vidcomic_damage_volume_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |

135 more placed mobys have a class without an update function: scenery and marks for the code.
