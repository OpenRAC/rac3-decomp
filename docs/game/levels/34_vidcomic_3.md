# Vid-comic 3 (level 34)

The third vid-comic.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/34_vidcomic_3/` (17 files: gameplay 14, ui 3).
The pvars of its classes are in [`include/pvars/vidcomic_3.h`](../../../include/pvars/vidcomic_3.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 5799 | `vidcomic_flying_bomber_update` | 3 | Update of a flying vid-comic enemy that drops shots straight down. |
| 5874 | `vidcomic_gunner_update` | 21 | Update of an armed vid-comic enemy: it waits for its trigger or the hero (states 1 and 2), may follow a spline (3), walks toward the hero (4), takes aim (6) and fires (7), turns to the hero once (9), flinches (8) and is removed once dead (0x42). |
| 5875 | `vidcomic_launcher_update` | 5 | Update of a launcher that fires bursts of shots following a table of burst sizes and pauses. |
| 5877 | `vidcomic_gunship_update` | 2 | Update of a flying vid-comic craft: it comes down to its attack height (state 1), moves into the hero's y plane (2), then strafes along its spline, firing bursts of three shots when the hero is close ahead (3). |
| 5920 | `vidcomic_flame_jet_update` | 9 | Update of a flame jet on a timed cycle: between the two points of its period it is on (state 2), ramping up; afterwards it dies down (state 1). |
| 5998 | `vidcomic_lift_update` | 1 | Update of a lift: standing on it sends it up toward height 144.5 (state 2), it moves only while the hero's x is between two limits, and returns to its start height (state 3) when the hero drops below it. |
| 7286 | `vidcomic_gunship_spawner_update` | 1 | Update of a spawner of flying craft: once the hero is in its cuboid it keeps up to two of them in the air until its supply runs out, then triggers a linked moby when the last is gone. |
| 7671 | `drop_once_object_update_vidcomic_3` | 1 | Update of an object that drops once: when the hero is in its cuboid and at least 2.5 away in x, it falls with rising speed to its target height, plays a sound and probably shakes the camera. |
| 7922 | `vidcomic_narrator_update_l34` | 1 | Update of the level's voice line moby: sets itself up in state 0, picks the next line to play while the voice stream is idle and none is pending, and then watches the stream. |

## How the parts work

### Gameplay

`gameplay/level_gated_entry_available_vidcomic_3.c`:

- `level_gated_entry_available_vidcomic_3`: from `unlock_entry_available_crash_site`

`gameplay/vidcomic/vidcomic_bolt_spawn.c`:

- `vidcomic_bolt_spawn`: Spawns a class 0x16F4 shot from the given moby and returns it, or 0.
- `vidcomic_gunship_upkeep`: Destroys the craft when it has been hit (stops its sound, explodes and removes it);
  otherwise runs its joint layer.
- `vidcomic_gunship_spawn`: Spawns a flying craft (class 0x16F5) from the given moby and returns it, or 0.
- `vidcomic_gunship_spin_joints`: Spins the craft's three animated joints, adding their layers the first time.
- `vidcomic_gunship_strafe`: One tick of strafing: eases the x speed toward the maximum in the current direction,
  turns to face it, moves and bobs the craft and updates its joints.
- `vidcomic_gunship_explode`: follows `delayed_effect_fire`'s call of `explosion_spawn`
- `vidcomic_gunship_strafe_init`: Sets up the craft's strafing: direction, a random top speed around 0.1, a random
  bob phase and its current height as the base.
- `vidcomic_flame_jet_spawn_particles`: Emits this frame's particles of the flame jet at the given position: fire
  puffs, sparks and two layers of spinning sprites, each at its own rate.

`gameplay/vidcomic/vidcomic_flame_jet_emit.c`:

- `vidcomic_flame_jet_emit`: Runs the flame jet for a frame: with the moby drawn, damages along five points up or
  down from it; with a positive strength also emits its flame particles.

`gameplay/vidcomic/vidcomic_flying_bomber_update.c`:

- `vidcomic_flying_bomber_upkeep`: Common upkeep of the flying enemy: counts down its shot and hit timers, takes
  damage (state 4, or 0x42 when its health runs out), damages whatever it touches and, for respawning ones, retires it
  once it leaves the view.
- `vidcomic_flying_bomber_init`: Sets up the flying enemy: saves its start position, clears its timers, converts the
  shot interval from 60 Hz to 50 Hz frames and turns it to face -y.
- `vidcomic_flying_bomber_entry_arc`: Places the flying enemy on its entry path, a quarter arc from the start point
  sized by pvars+0x68 in x and +0x78 in z, at the progress held in pvars+0x7C.
- `vidcomic_flying_bomber_fly_straight`: Moves the flying enemy straight along x at its speed; it explodes (state
  0x42) if a wall is in the way.
- `vidcomic_flying_bomber_weave`: Moves the flying enemy along its weaving path: x swings about the start point
  while z changes steadily with progress.

`gameplay/vidcomic/vidcomic_gunner_alert_group.c`:

- `vidcomic_gunner_alert_group`: Sets the triggered word (pvars+0x270) on every member of the moby's group that has
  the same class.

`gameplay/vidcomic/vidcomic_gunner_init.c`:

- `vidcomic_gunner_turn_to_hero`: Turns the walking enemy toward the side the hero is on (+x or -x) and returns the
  turn's result.
- `vidcomic_gunner_fire`: Fires a projectile from the enemy's point 0, offset toward the camera and to the side it
  faces, flying along +x or -x.
- `vidcomic_gunner_init`: Sets up the armed enemy: health and walker settings, moves it and its spline into the
  hero's y plane, then enters state 1 (hidden, waiting for a trigger) or state 2.

`gameplay/vidcomic/vidcomic_gunner_take_hit.c`:

- `vidcomic_gunner_take_hit`: Hit handling of the armed enemy: picks its aim target, then applies any damage taken.

`gameplay/vidcomic/vidcomic_gunner_update.c`:

- `vidcomic_gunner_should_wake`: Returns 1 once the enemy should wake: it has been triggered, or the hero is level
  with it and within the range at pvars+0x264 along x.

`gameplay/vidcomic/vidcomic_launcher_update.c`:

- `vidcomic_launcher_upkeep`: Advances the launcher's frame counter and destroys it, with an explosion and debris,
  when it is hit by a moby of class 0x15C6, 0x1363 or 0x1EF9.

`gameplay/vidcomic/vidcomic_narrator_update_l34.c`:

- `vidcomic_narrator_reset_l34`: Clears the voice line moby's pending flag and its record of which lines have
  played.
- `vidcomic_narrator_track_stream_l34`: Clears the pending flag once the voice stream is busy with a sound numbered
  7000 or higher, and starts a preloaded voice line when one is waiting and ready.
- `vidcomic_narrator_pick_line_l34`: Requests at most one voice line that is due, checking in order: entering
  various cuboids, a watched moby reaching state 2, follow-ups to earlier lines, and a low value of the hero's word
  (probably health).

### Ui

`ui/menu_1c4_refresh_rows_vidcomic_3.c`:

- `menu_1c4_refresh_rows_vidcomic_3`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

`ui/menu_rows_refresh_unlocked_vidcomic3.c`:

- `menu_rows_refresh_unlocked_vidcomic3`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

`ui/unlock_menu_refresh_entries_vidcomic_3.c`:

- `unlock_menu_refresh_entries_vidcomic_3`: Refreshes the unlocked flag of each entry in a table ended by a zero
  first word.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 5618 | `sparkle_vanish_moby_update` | 40 |
| 6361 | `vidcomic_conveyor_carry_hero` | 29 |
| 5988 | `splash_emitter_update` | 13 |
| 6576 | `layered_water_update_l02` | 13 |
| 5751 | `vidcomic_weapon_pickup_update` | 6 |
| 6960 | `vidcomic_triggered_emitter_update` | 6 |
| 6833 | `func_L01_00516468` | 5 |
| 5587 | `vidcomic_crawler_update` | 3 |
| 3174 | `floating_attachment_moby_update` | 2 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6389 | `vidcomic_damage_volume_update` | 1 |
| 6834 | `bobbing_sparkle_object_update` | 1 |
| 6940 | `triggered_swing_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |
| 7801 | `vidcomic_exit_update` | 1 |
| 8029 | `vidcomic_titanium_bolt_update` | 1 |

88 more placed mobys have a class without an update function: scenery and marks for the code.
