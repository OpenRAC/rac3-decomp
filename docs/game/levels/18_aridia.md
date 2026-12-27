# Aridia (level 18)

Outpost X12 on Aridia. The hero helps the Rangers in missions on foot, in the Turboslider and in the Hovership. Nearly
all of its objects are shared.

Missions, by their texts on the disc **(data)**:

- Help the Galactic Rangers

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/18_aridia/` (10 files: gameplay 5, movie 1, ui 4).
The pvars of its classes are in [`include/pvars/aridia.h`](../../../include/pvars/aridia.h).

## How the parts work

### Gameplay

`gameplay/aim_l18_cone_target_search.c`:

- `aim_l18_cone_target_search`: Picks an auto-aim target near *yaw and *pitch as seen from the point `from`: one
  within 2.5 units in front of the hero wins at once, otherwise the nearest one in range, inside the aim cone and in
  clear sight, preferring the shooter's current target (pvar +0x10).

`gameplay/aridia_class_data_get_kind1.c`:

- `aridia_class_data_get_kind1`: Returns D_L18_001DF420 and writes 28 to *a2 when a1 is 1, otherwise returns 0;
  probably a moby class's lookup of a table by kind.

`gameplay/aridia_class_data_get_kind1_b.c`:

- `aridia_class_data_get_kind1_b`: Returns D_L18_001DF4C0 and writes 28 to *a2 when a1 is 1, otherwise returns 0;
  probably a moby class's lookup of a table by kind.
- `aridia_class_19e1_handoff_update`: In state 0, if the word at pvars +0x30 is positive, hands the moby to the
  first routine of class 0x19E1's table 0x6C (marking the pvars so this happens once); otherwise enters state 1.

`gameplay/pickups/vendor_offers_item_aridia.c`:

- `vendor_offers_item_aridia`: Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on the
  saved byte `tyhrranosis_boss_defeated_flag`; an id listed in the table needs its flag index to equal flag_index or
  its flag byte to be set; other ids are not available.

`gameplay/shield_remove_first_only_aridia.c`:

- `shield_remove_first_only_aridia`: Removes the moby with `shield_l12_remove`, with its second step switched off.

### Movie

`movie/cutscene_update_aridia.c`:

- `cutscene_update_aridia`: Per-frame update of the Aridia cutscenes: applies class-specific fix-ups to the playing
  scene's mobys (hidden parts, color pulses, draw callbacks) and triggers a burst effect on two frames of scene 0.

### Ui

`ui/aridia_gui_screen_state_clear.c`:

- `aridia_gui_screen_state_clear`: Sets the screen's state to 0.

`ui/popup_unlock_list_refresh_any_aridia.c`:

- `popup_unlock_list_refresh_any_aridia`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

`ui/popup_unlock_list_refresh_aridia.c`:

- `popup_unlock_list_refresh_aridia`: Refreshes the available flag of each row of a table that ends at a zero id
  (probably the rows of a menu).

`ui/popup_unlock_list_refresh_forced_aridia.c`:

- `popup_unlock_list_refresh_forced_aridia`: Refreshes the available flag of each row of a table that ends at a zero
  id (probably the rows of a menu).

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 6630 | `inactive_controller_update` | 290 |
| 500, 501, 505, 511 | `crate_update` | 89, 15, 16, 28 |
| 6629 | `enemy_spawner_update` | 62 |
| 7086 | `destructible_l04_update` | 50 |
| 7031 | `func_L01_00329E70` | 39 |
| 5821 | `tyhrranoid_one_eyed_update` | 30 |
| 5861 | `tyhrranoid_three_eyed_update` | 30 |
| 6306 | `mecha_tyhrranoid_update` | 30 |
| 6627 | `challenge_round_update` | 29 |
| 6317 | `tyhrranoid_saucer_update` | 20 |
| 7157 | `turret_update` | 20 |
| 6886 | `galactic_ranger_update` | 15 |
| 7032 | `actor_script_update` | 15 |
| 6476 | `rider_carrier_update` | 14 |
| 6776, 7303 | `rail_group_update` | 7, 7 |
| 6969 | `tyhrranoid_four_eyed_update` | 10 |
| 6800 | `func_L01_003BC530` | 8 |
| 6626 | `challenge_terminal_update` | 5 |
| 6628 | `mission_result_update` | 5 |
| 6864 | `turret_chain_node_update` | 4 |
| 803 | `linked_hidden_object_update` | 2 |
| 1134 | `titanium_bolt_update` | 2 |
| 7243 | `machine_gun_turret_update` | 2 |
| 7252 | `func_L18_003E9E50` | 2 |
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
| 6747 | `death_fade_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 7237 | `light_beam_update` | 1 |

44 more placed mobys have a class without an update function: scenery and marks for the code.
