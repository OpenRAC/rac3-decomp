# Holostar Studios (Ratchet) (level 13)

Lot 42 of the film studios, played as Ratchet after an ambush by Tyhrranoids. A launcher throws waiting Tyhrranoids at
him.

Missions, by their texts on the disc **(data)**:

- Escape the Tyhrranoid Ambush

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/13_holostar_studios_ratchet/` (15 files: enemies 2, gameplay 2, weapons 10).
The pvars of its classes are in [`include/pvars/holostar_studios_ratchet.h`](../../../include/pvars/holostar_studios_ratchet.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3119 | `holostar_help_trigger_update` | 1 | Update of a help trigger moby: while the hero is in the cuboid at pvar +0 and item 0x1D is owned, asks once per level for one of two help messages; in the cuboid at pvar +4 it sets D_0014275D. |
| 6615 | `precipitation_box_emitter_update` | 2 | Update of a particle emitter filling a box (the cuboid at pvar +0x10): every 11th frame it drops particles on a jittered grid. |
| 7188 | `holostar_level_event_update` | 1 | Update of a level event moby: on entry it triggers the moby at pvar +0, or moves the hero to the cuboid at pvar +8 if the event's progress flag is already set. |
| 7226 | `tyhrranoid_launcher_update` | 1 | Update of a launcher: while the hero is inside its trigger cuboid it takes a waiting moby from its group and launches it from another cuboid in a slightly random direction, at a rate set by where in the trigger cuboid the hero is. |
| 7753 | `holostar_breakable_update_a` | 23 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 0x3F), sprays particles and sets off an explosion at a point in its own frame, drops the level's bolts and deletes itself. |
| 7819 | `holostar_breakable_update_b` | 14 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 0xF), sprays particles and sets off an explosion at a point in its own frame, drops the level's bolts and deletes itself. |

## How the parts work

### Enemies

`enemies/one_eyed_tyhrranoid_launch.c`:

- `one_eyed_tyhrranoid_find_waiting`: Walks moby group g and returns the first member of class 0x16BD or 0x1BA0 in
  state 0x12, or 0.
- `one_eyed_tyhrranoid_launch`: Launches a moby from start towards target: places it at start facing the target,
  restores its collision, stores both points in its pvars and enters state 0x18.

### Gameplay

`gameplay/pickups/vendor_item_available_holostar.c`:

- `vendor_item_available_holostar`: Returns whether the vendor offers an item on the given level: always in
  challenge mode, for item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or
  once that level's byte at `level_visited` is set.

### Weapons

`weapons/gun_aim_target_holostar.c`:

- `gun_aim_target_holostar`: Aim assist: picks a target near the aim line or close in front of the hero, keeping the
  previous one where it can, writes the aim yaw and pitch to it and returns it, or 0.

`weapons/holostar_menu_b_rows_refresh_enabled.c`:

- `holostar_menu_b_rows_refresh_enabled`: Recomputes the enabled flag of every row of a menu table: set when the
  row's game bit (or any bit in its list) is set, or D_00142693 for the other kinds, and always in challenge mode.

`weapons/holostar_menu_c_rows_refresh_unlocked.c`:

- `holostar_menu_c_rows_refresh_unlocked`: Recomputes the unlocked flag of every row of a menu table from a game
  bit, a list of game bits that must all be set, or D_00142693; other kinds are always unlocked.

`weapons/holostar_menu_rows_refresh_unlocked.c`:

- `holostar_menu_rows_refresh_unlocked`: Recomputes the unlocked flag of every row of a menu table from the row's
  kind: a game bit, a list of game bits that must all be set, or D_00142693; challenge mode unlocks most rows.

`weapons/holostar_scene_screen_setup.c`:

- `holostar_scene_screen_setup`: Resets the screen effect settings and, on level 13 in scene mode 2, sets up that
  mode's screen effect.

`weapons/holostar_scene_update.c`:

- `holostar_scene_update`: Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws
  the player's ship, pulses the color of some classes and queues glow callbacks for others.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 505, 506, 511 | `crate_update` | 185, 10, 1, 1, 16, 1, 14 |
| 5821 | `tyhrranoid_one_eyed_update` | 66 |
| 5861 | `tyhrranoid_three_eyed_update` | 35 |
| 6969 | `tyhrranoid_four_eyed_update` | 17 |
| 3546 | `area_switch_update` | 13 |
| 7911 | `breakable_l13_update` | 11 |
| 6476 | `rider_carrier_update` | 8 |
| 6800 | `func_L01_003BC530` | 8 |
| 7797 | `slot_machine_update` | 8 |
| 7912 | `breakable_l09_debris_update` | 8 |
| 3171 | `bank_reward_trigger` | 6 |
| 7155, 7669 | `rising_block_update` | 4, 1 |
| 803 | `linked_hidden_object_update` | 4 |
| 805 | `checkpoint_moby_update` | 4 |
| 3168 | `teleporter_pad_l02_update` | 4 |
| 11 | `vendor_update` | 3 |
| 1134 | `titanium_bolt_update` | 3 |
| 3950 | `cutscene_trigger_update` | 3 |
| 6576 | `layered_water_update_l02` | 2 |
| 6880 | `ring_game_update` | 2 |
| 7137 | `lift_l13_update` | 1 |
| 7502 | `phoenix_collectible_update` | 1 |

40 more placed mobys have a class without an update function: scenery and marks for the code.
