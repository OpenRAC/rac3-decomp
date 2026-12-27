# Tyhrranosis Ranger Missions (level 29)

Ranger missions on Tyhrranosis, fought with the Rangers and in the Turboslider.

Missions, by their texts on the disc **(data)**:

- Special Delivery
- Buying Time
- Coup de Grace

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/29_tyhrranosis_ranger_missions/` (6 files: gameplay 2, ui 3, weapons 1).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 6947 | `linked_slider_update` | 4 | Update of a moby that slides along a straight track (probably a platform or door). |

## How the parts work

### Gameplay

`gameplay/linked_slider_update.c`:

- `linked_slider_configure`: Copies a settings moby's values into a sliding moby's pvars: track length (a negative
  value reverses the direction, -1 leaves it alone), acceleration (default 0.01), top speed (default 1.75) and the
  driver moby's index.

`gameplay/pickups/vendor_l29_offers_item.c`:

- `vendor_l29_offers_item`: Returns whether the vendor offers an item on the given level: always in challenge mode,
  for item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's
  byte at `level_visited` is set.

### Ui

`ui/menu_1c3_refresh_rows_ranger_missions.c`:

- `menu_1c3_refresh_rows_ranger_missions`: Recomputes the flag byte of every entry in the table at
  `menu_1c3_rows_ranger_missions` (probably whether each menu entry is unlocked), up to the entry with id 0.

`ui/menu_1c4_refresh_rows_ranger_missions.c`:

- `menu_1c4_refresh_rows_ranger_missions`: Recomputes the flag byte of every entry in the table at
  `menu_1c4_rows_ranger_missions` (probably whether each menu entry is unlocked), up to the entry with id 0.

`ui/unlock_menu_refresh_entries_ranger_missions.c`:

- `unlock_menu_refresh_entries_ranger_missions`: Recomputes the flag byte of every entry in the table at
  `unlock_menu_entries_ranger_missions` (probably whether each menu entry is unlocked), up to the entry with id 0.

### Weapons

`weapons/weapon_find_aim_target.c`:

- `weapon_find_aim_target`: Picks a target to aim at from the level's target list: a moby within 2.5 units and
  roughly in front of the hero, else the nearest one in line of sight inside a narrow cone around the given yaw and
  pitch (probably weapon auto-aim).

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 6630 | `inactive_controller_update` | 326 |
| 500, 501, 502, 505, 511 | `crate_update` | 100, 10, 1, 19, 18 |
| 6629 | `enemy_spawner_update` | 104 |
| 7031 | `func_L01_00329E70` | 75 |
| 5821 | `tyhrranoid_one_eyed_update` | 50 |
| 7768 | `breakable_l09_debris_update` | 41 |
| 6476 | `rider_carrier_update` | 31 |
| 6627 | `challenge_round_update` | 31 |
| 6886 | `galactic_ranger_update` | 20 |
| 7157 | `turret_update` | 20 |
| 5861 | `tyhrranoid_three_eyed_update` | 15 |
| 6306 | `mecha_tyhrranoid_update` | 15 |
| 7032 | `actor_script_update` | 15 |
| 6317 | `tyhrranoid_saucer_update` | 10 |
| 6800 | `func_L01_003BC530` | 8 |
| 6626 | `challenge_terminal_update` | 6 |
| 7791 | `shield_l12_update` | 6 |
| 6628 | `mission_result_update` | 5 |
| 7243 | `machine_gun_turret_update` | 4 |
| 7237 | `light_beam_update` | 2 |
| 2871 | `water_surface_update` | 1 |
| 2903 | `bolt_crank_update` | 1 |
| 4222 | `vehicle_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6679 | `hover_vehicle_update` | 1 |
| 6747 | `death_fade_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7046 | `ride_update` | 1 |

1 more placed mobys have a class without an update function: scenery and marks for the code.
