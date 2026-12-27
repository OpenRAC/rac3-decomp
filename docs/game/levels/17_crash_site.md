# Crash Site (level 17)

The place on Zeldrin where Nefarious' starship went down. The hero searches the wreck for Qwark's data disk; pieces of
the ground break away as he comes near.

Missions, by their texts on the disc **(data)**:

- Fly to Planet Zeldrin
- Explore the crash site
- Return to Phoenix

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/17_crash_site/` (17 files: animation 1, camera 1, collision 2, effects 1, gameplay 5, moby 1, movie 2, ui 4).
The pvars of its classes are in [`include/pvars/crash_site.h`](../../../include/pvars/crash_site.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 7367, 7368 | `cuboid_break_apart_update` | 10, 10 | Update of a moby that breaks apart when the hero enters the cuboid in its pvars, at once or after the delay stored there (in 60 Hz frames). |
| 7378 | `moving_l17_platform_update` | 1 | Update of a moving platform that travels along its path and back. |
| 7466 | `breakable_health_update_crash_site` | 6 | Update of a breakable moby with health in its pvars: takes queued damage (the hero's scaled by a pvar factor), waits out a cooldown after each hit, breaks off bangles as health falls, and at zero throws its pieces and is deleted. |
| 7714 | `cuboid_burst_update_crash_site` | 1 | Update of a moby that bursts apart when the hero enters the cuboid in its pvars. |
| 7852 | `breakable_wreck_1ead_update` | 22 | When the moby has queued damage, destroys it with its effects: piece mask 0x7F, wreck class 0x1EAD and all three effects. |
| 7853 | `spark_burst_countdown_update` | by code | In state 0, counts down and then sprays sparks; after each spray it usually waits a random 30 to 250 frames for another, and one time in ten moves on to state 1. |
| 7875 | `breakable_wreck_1ec1_update` | 7 | When the moby has queued damage, destroys it with its effects: piece mask 0x3F, wreck class 0x1EC1 and all three effects, with its own colors and a larger blast. |
| 7935 | `hero_set_up_toward_cuboid_line` | 1 | Writes to the hero's vector (probably his up direction) the unit vector from his position toward the line through the two cuboids named in the moby's pvars, with w set to 1. |
| 8058 | `nanopak_pickup_update` | 1 | Update of a one-time pickup, removed at once if already collected. |

## How the parts work

### Animation

`animation/pose_lerp_to_cuboid.c`:

- `pose_lerp_to_cuboid`: Writes a pose blended from the given position and angles toward those of cuboid i, by the
  fraction the caller passes in the float register.

### Camera

`camera/rail_camera_update.c`:

- `rail_camera_setup`: Sets up a rail camera from its settings: initializes its spring parameters and, once for mode
  2, converts both marker splines so that each point holds the nearest segment on its path and the length travelled
  from the previous marker.
- `cam_view`: Returns the record of view i, 0x460 bytes each.
- `rail_camera_update`: Per-frame update of a rail camera.

### Collision

`collision/cuboid_burst_explode_crash_site.c`:

- `cuboid_burst_init_crash_site`: Setup for the controller above: enters state 1, sets byte +0x30 to 0xFF and clears
  the hidden flag.
- `cuboid_burst_explode_crash_site`: Bursts the moby: throws its pieces and spawns spinning sprites with random
  drift over a grid around it (size, counts and speeds come from level settings), then hides it, removes its collision
  and enters state 2.

### Effects

`effects/rail_camera_activate.c`:

- `rail_camera_activate`: Activates a rail camera: takes over the current view's position and axes, picks which of
  the hero's splines to follow, stores segment lengths in its path, notes in mode 3 whether the camera is ahead of the
  hero along the path, and runs the setup.
- `rail_camera_check_exit`: Checks whether a rail camera still applies: it stays while the hero's camera id matches
  and, when it has a route, he is on that route's spline with no flag set.

### Gameplay

`gameplay/aim_l17_cone_target_search.c`:

- `aim_l17_cone_target_search`: Picks an auto-aim target near *yaw and *pitch as seen from the point `from`: one
  within 2.5 units in front of the hero wins at once, otherwise the nearest one in range, inside the aim cone and in
  clear sight, preferring the shooter's current target (pvar +0x10).

`gameplay/crash_site_marker_setup.c`:

- `crash_site_marker_setup`: Setup for a moby in state 0: sets byte +0x30 to 0xFF (probably so that it is updated at
  any distance), clears the first word of its pvars and enters state 1.

`gameplay/moving_l17_platform_update.c`:

- `crash_site_break_apart`: Breaks the moby: throws its first four pieces upwards, plays sound 0 of its class, and
  leaves it hidden and without collision in state 3.
- `moving_l17_platform_nearer_end`: Tells which end of a moving platform's travel the hero is closer to: returns 1
  for the start and 0 for the far end.
- `moving_l17_platform_measure_path`: Measures a platform's path, from its home position through the seven cuboids
  in its pvars, and stores for each point the fraction of the total length travelled on reaching it.
- `moving_l17_platform_place_on_path`: Places a platform along its path from its progress (clamped to 0..1), eased
  with a cosine: finds the segment holding that fraction of the length and blends position and angles between its two
  ends.

`gameplay/nanopak_pickup_update.c`:

- `moby_spray_glares_along_up`: Sprays count glare particles from a point offset along the moby's up axis.

### Moby

`moby/moby_explode_and_drop_bolts.c`:

- `moby_explode_and_drop_bolts`: Destroys a moby with effects: plays its sound 0, throws the pieces in piece_mask,
  spawns a wreck moby of wreck_class (if nonzero) and, as the three switches ask, glint debris, a particle spray and
  an explosion at a point offset along its up axis.

### Movie

`movie/crash_site_cutscene_screens_update.c`:

- `crash_site_cutscene_screens_update`: Per-frame screen effects for level 17: resets the effect records and, in
  scene 2, passes one of two of them to `cutscene_screen_setup` depending on the scene frame.

`movie/cutscene_update_crash_site.c`:

- `cutscene_update_crash_site`: Per-frame update of the level 17 cutscenes: applies class-specific fix-ups to the
  playing scene's mobys (hidden parts, color pulses, draw callbacks) and, early in scene 2, adds smoke puffs to one of
  them.

### Ui

`ui/crash_site_unlock_list_refresh.c`:

- `crash_site_unlock_list_refresh`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

`ui/crash_site_unlock_list_refresh_any.c`:

- `crash_site_unlock_list_refresh_any`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

`ui/crash_site_unlock_list_refresh_override.c`:

- `crash_site_unlock_list_refresh_override`: Refreshes the available flag of each row of a table that ends at a zero
  id (probably the rows of a menu).

`ui/unlock_entry_available_crash_site.c`:

- `unlock_entry_available_crash_site`: Returns 1 if entry id is available: always in challenge mode; id 0x67 depends
  on the saved byte `tyhrranosis_boss_defeated_flag`; an id listed in the table needs its flag index to equal
  flag_index or its flag byte to be set; other ids are not available.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 505, 511 | `crate_update` | 102, 8, 1, 1, 26, 11 |
| 7132 | `zapper_enemy_update` | 72 |
| 5669 | `soldier_bot_update` | 67 |
| 1564 | `path_critter_update` | 15 |
| 7176 | `machine_gun_enemy_update` | 8 |
| 5639 | `timed_lowering_switch_update` | 4 |
| 758, 803 | `linked_hidden_object_update` | 2, 1 |
| 805 | `checkpoint_moby_update` | 3 |
| 3305 | `scenery_color_pulse_update` | 3 |
| 11 | `vendor_update` | 2 |
| 3950 | `cutscene_trigger_update` | 2 |
| 7584 | `jagged_beam_update` | 2 |
| 1134 | `titanium_bolt_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 3123 | `func_L17_0031D3F8` | 1 |
| 6576 | `layered_water_update_l02` | 1 |
| 7504 | `phoenix_collectible_b3_update` | 1 |

2 more placed mobys have a class without an update function: scenery and marks for the code.
