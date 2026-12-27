# Rilgar (level 12)

Blackwater City on Rilgar, where the hero helps the Rangers against a Tyhrranoid invasion. The level has almost no
code of its own; it is built from shared enemies, vehicles and Ranger missions.

Missions, by their texts on the disc **(data)**:

- Save Blackwater City

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/12_rilgar/` (8 files: gameplay 4, ui 4).

## How the parts work

### Gameplay

`gameplay/aim_assist_pick_target_rilgar.c`:

- `aim_assist_pick_target_rilgar`: Aim assist: picks a target near the aim line or close in front of the hero,
  keeping the previous one where it can, writes the aim yaw and pitch to it and returns it, or 0.

`gameplay/pickups/vendor_item_available_rilgar.c`:

- `vendor_item_available_rilgar`: Returns whether the vendor offers an item on the given level: always in challenge
  mode, for item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that
  level's byte at `level_visited` is set.

`gameplay/rilgar_scene_bolt_fire.c`:

- `rilgar_scene_bolt_fire`: Fires a bolt projectile from a random point near the moby: the offset is picked per axis
  between spread_min and spread_max and added to origin_offset, and the bolt flies roughly back against it.

`gameplay/rilgar_scene_update.c`:

- `rilgar_scene_update`: Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws
  the player's ship, pulses the color of some classes and queues glow callbacks for others.

### Ui

`ui/menu_1c3_refresh_rows_rilgar.c`:

- `menu_1c3_refresh_rows_rilgar`: Recomputes the enabled flag of every row of a menu table: set when the row's game
  bit (or any bit in its list) is set, or D_00142693 for the other kinds, and always in challenge mode.

`ui/menu_1c4_refresh_rows_rilgar.c`:

- `menu_1c4_refresh_rows_rilgar`: Recomputes the unlocked flag of every row of a menu table from a game bit, a list
  of game bits that must all be set, or D_00142693; other kinds are always unlocked.

`ui/rilgar_scene_screen_setup.c`:

- `rilgar_scene_screen_setup`: Resets the screen effect settings and, on level 12 in scene mode 1, sets up that
  mode's screen effect.

`ui/unlock_menu_refresh_entries_rilgar.c`:

- `unlock_menu_refresh_entries_rilgar`: Recomputes the unlocked flag of every row of a menu table from the row's
  kind: a game bit, a list of game bits that must all be set, or D_00142693; challenge mode unlocks most rows.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 505, 511 | `crate_update` | 130, 6, 12, 11 |
| 6630 | `inactive_controller_update` | 87 |
| 7086 | `destructible_l04_update` | 50 |
| 6886 | `galactic_ranger_update` | 42 |
| 7032 | `actor_script_update` | 42 |
| 6629 | `enemy_spawner_update` | 39 |
| 5821 | `tyhrranoid_one_eyed_update` | 30 |
| 5861 | `tyhrranoid_three_eyed_update` | 30 |
| 6306 | `mecha_tyhrranoid_update` | 30 |
| 6317 | `tyhrranoid_saucer_update` | 20 |
| 7157 | `turret_update` | 20 |
| 6476 | `rider_carrier_update` | 17 |
| 6627 | `challenge_round_update` | 17 |
| 7031 | `func_L01_00329E70` | 15 |
| 6800 | `func_L01_003BC530` | 8 |
| 3305 | `scenery_color_pulse_update` | 3 |
| 3950 | `cutscene_trigger_update` | 3 |
| 6626 | `challenge_terminal_update` | 3 |
| 6628 | `mission_result_update` | 3 |
| 6776, 7303, 7572 | `rail_group_update` | 1, 1, 1 |
| 7237 | `light_beam_update` | 2 |
| 7243 | `machine_gun_turret_update` | 2 |
| 2375 | `water_ambusher_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6747 | `death_fade_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7046 | `ride_update` | 1 |
| 7791 | `shield_l12_update` | 1 |

73 more placed mobys have a class without an update function: scenery and marks for the code.
