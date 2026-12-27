# Kerwan Ranger Missions (level 26)

Ranger missions in Metropolis: fights with the Rangers and flights in the Hovership.

Missions, by their texts on the disc **(data)**:

- Hovership Larceny
- Air Invasion

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/26_kerwan_ranger_missions/` (6 files: gameplay 3, ui 3).
The pvars of its classes are in [`include/pvars/kerwan_ranger_missions.h`](../../../include/pvars/kerwan_ranger_missions.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 7541 | `ranger_update_l26` | 6 | Update: runs set-up in state 0, then hit handling; while the moby is drawn and within 32 units of the point at D_L26_001E2840 it also probes the ground under it. |

## How the parts work

### Gameplay

`gameplay/aim_cone_target_search_l26.c`:

- `aim_cone_target_search_l26`: Picks the moby to aim at from a point: a targetable one (class category 5) either
  right in front of the hero within 2.5 units, or else the nearest within range and within a cone around the given yaw
  and pitch, with a clear line.

`gameplay/navigation/ranger_update_l26.c`:

- `ranger_init_l26`: Sets up the pvars (health defaults to 100) and returns 1 after entering state 1.
- `ranger_handle_hit_l26`: Runs the shared enemy hit reaction; on a killing reaction (4 or 5) it throws debris and
  an explosion, plays a sound, counts the kill and hands the moby on to `ranger_dispose_l26`.
- `ranger_dispose_l26`: If pvars+0x130 is set, calls the class 0x19E1 handler's first method (and its second when
  the flag is set); otherwise removes the moby.
- `anim_restart_random_frame`: Blends the moby to animation 0 starting at a random frame from 0 to 6.

`gameplay/pickups/vendor_offers_item_l26.c`:

- `vendor_offers_item_l26`: Returns 1 if challenge mode is active, or if id passes its unlock test: id 0x67 needs
  the flag at 0x14271D, ids listed in the table need their entry to equal index or its flag to be set.

### Ui

`ui/menu_1c3_refresh_rows_l26.c`:

- `menu_1c3_refresh_rows_l26`: Recomputes the unlocked flag of every row of a menu table from its mode: a game bit,
  any of a list of game bits, or the byte at D_00142693; challenge mode always passes.

`ui/menu_1c4_refresh_rows_l26.c`:

- `menu_1c4_refresh_rows_l26`: Recomputes the unlocked flag of every row of a menu table from its mode: a game bit,
  a list of game bits that must all be set, the byte at D_00142693, or always.

`ui/unlock_menu_refresh_entries_l26.c`:

- `unlock_menu_refresh_entries_l26`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 6630 | `inactive_controller_update` | 172 |
| 6629 | `enemy_spawner_update` | 62 |
| 6627 | `challenge_round_update` | 26 |
| 6476 | `rider_carrier_update` | 24 |
| 6886 | `galactic_ranger_update` | 24 |
| 7032 | `actor_script_update` | 21 |
| 5861 | `tyhrranoid_three_eyed_update` | 20 |
| 6306 | `mecha_tyhrranoid_update` | 20 |
| 6317 | `tyhrranoid_saucer_update` | 20 |
| 7157 | `turret_update` | 15 |
| 7344 | `breakable_l16_update` | 14 |
| 7086 | `destructible_l04_update` | 12 |
| 6969 | `tyhrranoid_four_eyed_update` | 10 |
| 6800 | `func_L01_003BC530` | 8 |
| 6626 | `challenge_terminal_update` | 6 |
| 6628 | `mission_result_update` | 5 |
| 7031 | `func_L01_00329E70` | 2 |
| 7791 | `shield_l12_update` | 2 |
| 1134 | `titanium_bolt_update` | 1 |
| 3950 | `cutscene_trigger_update` | 1 |
| 4222 | `vehicle_update` | 1 |
| 4909 | `lens_flare_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6747 | `death_fade_update` | 1 |
| 6869 | `mounted_turret_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7046 | `ride_update` | 1 |

23 more placed mobys have a class without an update function: scenery and marks for the code.
