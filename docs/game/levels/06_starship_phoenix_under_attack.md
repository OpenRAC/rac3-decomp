# Starship Phoenix Under Attack (level 6)

The Phoenix again, while Nefarious' forces attack it. The hero fights his way to the bridge. It has little code of its
own; most of its objects are shared with level 3.

Missions, by their texts on the disc **(data)**:

- Get to the bridge

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/06_starship_phoenix_under_attack/` (3 files: gameplay 2, weapons 1).
The pvars of its classes are in [`include/pvars/starship_phoenix_under_attack.h`](../../../include/pvars/starship_phoenix_under_attack.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 7205 | `phoenix_attack_controller_update` | 1 | Update of a level controller moby: until its progress flag is set it runs a repeating timer that plays a sound once per cycle outside cutscenes. |

## How the parts work

### Gameplay

`gameplay/phoenix_attack_position_voice_update.c`:

- `phoenix_attack_group_remove`: Removes the live mobys of classes 0x1699, 0x1619 and 0x1BDC whose group byte
  matches the pvars word; for class 0x1699 the moby stored in its pvars +0x260 is removed too.
- `phoenix_attack_armor_skill_point`: Awards skill point 4 if the hero is wearing armor 4.
- `phoenix_attack_position_voice_update`: Plays up to three voice lines, one each as the hero's y position passes
  150, 215 and 280, until the saved flag at `story_flag_14` is set.

### Weapons

`weapons/laser_l06_beam_trace.c`:

- `vcopy_00347370`: Copies a 16-byte vector from s to d.
- `laser_l06_beam_trace`: Traces one segment of a laser emitter's beam for this frame.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 505, 506, 511 | `crate_update` | 87, 4, 2, 1, 1, 1, 8 |
| 7830 | `breakable_wreck_1e91_update` | 47 |
| 5657 | `ninjabot_update` | 42 |
| 7840 | `breakable_no_wreck_update` | 32 |
| 5690 | `container_update` | 16 |
| 7031 | `func_L01_00329E70` | 14 |
| 7833 | `breakable_wreck_1e9a_update` | 11 |
| 7132 | `zapper_enemy_update` | 9 |
| 3546 | `area_switch_update` | 8 |
| 6365, 6379 | `vidcomic_level32_update_stub` | 6, 2 |
| 7831 | `breakable_wreck_1e98_update` | 8 |
| 7836 | `breakable_wreck_1e9d_update` | 8 |
| 6560 | `cuboid_flame_bursts_update` | 7 |
| 7631, 7632, 7633, 7634 | `tipping_l03_platform_update` | 1, 1, 1, 2 |
| 7887 | `breakable_wreck_1ed0_update` | 5 |
| 6416 | `hinge_flap_update` | 4 |
| 6474, 6475 | `game_mode_6_quarter_turn_update` | 2, 2 |
| 3305 | `scenery_color_pulse_update` | 3 |
| 6886 | `galactic_ranger_update` | 3 |
| 758 | `linked_hidden_object_update` | 2 |
| 3174 | `floating_attachment_moby_update` | 2 |
| 7032 | `actor_script_update` | 2 |
| 7838 | `breakable_wreck_1e9f_update` | 2 |
| 11 | `vendor_update` | 1 |
| 2000 | `func_L01_0033D390` | 1 |
| 3950 | `cutscene_trigger_update` | 1 |
| 4545 | `laser_emitter_update` | 1 |
| 5785 | `megabot_update` | 1 |
| 6240 | `laser_receiver_update` | 1 |
| 6364 | `moby_mover_update` | 1 |
| 6371 | `transport_update` | 1 |
| 6377 | `moby_motion_record_update` | 1 |
| 6404 | `cuboid_mechanism_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6495 | `func_L03_00507030` | 1 |
| 6497 | `func_L04_00523E58` | 1 |
| 6576 | `layered_water_update_l02` | 1 |
| 7030 | `two_heading_swivel_update` | 1 |
| 7547 | `phoenix_flythrough_station_update` | 1 |
| 7567 | `func_L01_003D4C00` | 1 |
| 7577 | `phoenix_spray_station_update` | 1 |

20 more placed mobys have a class without an update function: scenery and marks for the code.
