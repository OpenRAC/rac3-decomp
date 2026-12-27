# Mylon (level 22)

The Command Center on Mylon, on the way to the last fight. It has few objects of its own: homing turrets, breakables
and a conveyor.

Missions, by their texts on the disc **(data)**:

- Get inside command center
- Access big gun control panel
- Battle your way to the launch site

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/22_mylon/` (18 files: gameplay 5, moby 2, render 2, ui 1, weapons 8).
The pvars of its classes are in [`include/pvars/mylon.h`](../../../include/pvars/mylon.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2674 | `homing_projectile_update` | by code | Update of a homing projectile: turns toward its target (dropped once dead), sweeps a collision line to the new position and trails flame particles. |
| 3121 | `mylon_help_trigger_update` | 1 | Update of a trigger moby: the first time the hero is inside its cuboid it shows help message 0xD04 (once per level). |
| 3657 | `UpdateJobaPulseController` | 1 | from rac2-decomp's func_L11_0045B5C8 |
| 6792 | `mylon_turret_update` | 4 | Update of a turret-like moby: it wakes while the hero is in its cuboid, turns a joint toward the hero, fires a homing projectile after a delay and goes back to idle when the hero leaves. |
| 7775 | `conveyor_record_motion_mylon` | 5 | Takes a point 0.12 units behind the moby along its matrix row and passes that offset and the moby's rotation to `moby_record_motion` on pvars +0x30. |
| 7862 | `moby_l22_breakable_update` | 5 | If damage is queued on the moby, breaks it apart with a fixed set of effects, leaving a class 0x1EC0 moby. |
| 7872 | `moby_l22_flame_jet_update` | by code | Update of a flame jet: in state 0 emits one flame particle per frame for 292 frames, then moves to state 1. |
| 7886 | `breakable_wreck_1edb_update` | 4 | Breaks the moby (probably a breakable prop) once a hit of any kind is pending on it. |

## How the parts work

### Gameplay

`gameplay/aim_target_search.c`:

- `aim_target_search`: from this repo's `aim_cone_target_search` (its twin)

`gameplay/item_available_on_level_mylon.c`:

- `item_available_on_level_mylon`: Returns 1 if `challenge_mode_active` (the challenge-mode check) passes, or if key
  is found in this level's table with a matching index or with the `level_visited` byte for the table's index set.

`gameplay/update_joba_pulse_controller.c`:

- `joba_pulse_ring_draw`: Draw callback: draws a ring of 0x30 steps of textured quads around the moby.

### Moby

`moby/moby_group_flag_same_class_mylon.c`:

- `moby_group_flag_same_class_mylon`: Walks the moby group named by byte +0x21 and sets the word at pvars +0x45C to
  1 on every member of the same class as this moby.

`moby/moby_l22_spawn_copy.c`:

- `moby_l22_spawn_copy`: Spawns a moby of class oclass copying the parent's relative scale, position, rotation and
  the eight bytes, and returns it (0 if no slot is free).
- `moby_l22_break_apart`: Breaks an object apart: plays its sound, throws debris, glints, particles and an
  explosion, drops its bolts, optionally spawns a replacement moby and removes it.

### Render

`render/mylon_begin_dma_section.c`:

- `mylon_begin_dma_section`: Calls `begin_dma_section` (the per-frame effects reset) with 0.

`render/mylon_screen_effect_setup.c`:

- `mylon_screen_effect_setup`: Sets up the record at D_L22_002E83A0 and, on level 22 while D_L22_001E6E70 is still
  0, starts the screen effect described at D_L22_002E83F0.

### Ui

`ui/floor_button_is_pressed_mylon.c`:

- `floor_button_is_pressed_mylon`: Returns 1 when the moby counts as activated: its progress flag or an item flag is
  set, the hero is riding or touching it (which may set the flag and save a checkpoint), or one of certain creatures
  stands on it.

### Weapons

`weapons/laser_l22_beam_trace.c`:

- `laser_l22_beam_trace`: Traces laser beam k of an emitter from its start point, following hits: it passes through
  some mobys, lights receivers, is redirected by others and stops at walls.

`weapons/mylon_scene_update.c`:

- `mylon_scene_update`: Per-frame effects for the mobys of the record at `mylon_playing_scene` (probably the playing
  cutscene's actors): updates the ship and registers its reflection, pulses the colors of some classes, registers glow
  draws for others, and on level 22 spawns two particle bursts while the record's +0x30 value is 0x2900000000.

`weapons/mylon_turret_update.c`:

- `mylon_turret_warning_flash_draw`: Draw callback: ramps a counter between 0 and 25 and back, and uses its sine to
  set the strength of a full-screen overlay (probably a warning pulse).
- `mylon_turret_init`: Initializes the turret: clears its active flag, sets mode flag 0x4000, stores a raised point
  from joint 1 and zeroes two 0x80 byte blocks in pvars (probably joint layers).

`weapons/mylon_unlock_list_refresh.c`:

- `mylon_unlock_list_refresh`: Recomputes the flag byte of every entry in the table at `mylon_unlock_list` (probably
  whether each menu entry is unlocked).

`weapons/mylon_unlock_list_refresh_forced_entry.c`:

- `mylon_unlock_list_refresh_forced_entry`: Recomputes the flag byte of every entry in the table at
  `mylon_unlock_list_forced_entry` (probably whether each menu entry is unlocked).

`weapons/mylon_unlock_list_refresh_override.c`:

- `mylon_unlock_list_refresh_override`: Recomputes the flag byte of every entry in the table at
  `mylon_unlock_list_override` (probably whether each menu entry is unlocked).

`weapons/projectile_l22_impact_burst.c`:

- `projectile_l22_impact_burst`: Spawns an explosion burst of 20 smoke puffs and ember sparks at pos, thrown away
  from a fixed target; with big set to 1 it also adds two glare sprites.
- `homing_projectile_spawn`: Spawns a homing projectile (class 0xA72) from parent at a position, aimed along a
  velocity, with the given damage, flame color, target, scale and turn rate.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 511 | `crate_update` | 285, 5, 1, 17 |
| 7849 | `breakable_wreck_1eae_update` | 35 |
| 5834 | `battledrone_update` | 22 |
| 5861 | `tyhrranoid_three_eyed_update` | 22 |
| 7553 | `container_update` | 15 |
| 6969 | `tyhrranoid_four_eyed_update` | 12 |
| 6776, 7303 | `rail_group_update` | 3, 5 |
| 7476 | `rising_block_update` | 6 |
| 7877 | `breakable_wreck_1edf_update` | 5 |
| 3174 | `floating_attachment_moby_update` | 4 |
| 3305 | `scenery_color_pulse_update` | 4 |
| 6787 | `floor_button_update` | 4 |
| 7415 | `cuboid_field_update` | 4 |
| 4545 | `laser_emitter_update` | 3 |
| 6240 | `laser_receiver_update` | 3 |
| 6626 | `challenge_terminal_update` | 3 |
| 803 | `linked_hidden_object_update` | 2 |
| 805 | `checkpoint_moby_update` | 2 |
| 6734 | `guise_talker_update` | 2 |
| 7485, 7538 | `cuboid_mover_update` | 1, 1 |
| 11 | `vendor_update` | 1 |
| 1134 | `titanium_bolt_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 2903 | `bolt_crank_update` | 1 |
| 3171 | `bank_reward_trigger` | 1 |
| 3950 | `cutscene_trigger_update` | 1 |
| 5639 | `timed_lowering_switch_update` | 1 |
| 6364 | `moby_mover_update` | 1 |
| 6376 | `progress_mover_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 6880 | `ring_game_update` | 1 |
| 7315 | `bobbing_path_object_update` | 1 |
| 7506 | `phoenix_collectible_b5_update` | 1 |
| 7803 | `death_volume_update` | 1 |

15 more placed mobys have a class without an update function: scenery and marks for the code.
