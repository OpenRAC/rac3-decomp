# Aquatos Sewers (level 28)

The sewers under Aquatos, a maze with 1,100 placed mobys, most of them Sewer Crystals and Amoeboids. A character buys
the crystals.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/28_aquatos_sewers/` (22 files: enemies 2, gameplay 13, moby 3, network 1, ui 3).
The pvars of its classes are in [`include/pvars/aquatos_sewers.h`](../../../include/pvars/aquatos_sewers.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 613 | `water_current_update` | 2 | Water current along a spline: while the hero is within range and swimming, adds velocity towards a point 2 units further along the path and carries him with it, optionally pulling him towards the path. |
| 2547 | `collectible_counter_update` | 1 | Ps2EeAs uses $gp for these only if it knows they are small before the first use; `level_frame_count` stays unknown, so its delay-slot copy is the only $gp read of it. |
| 4339 | `crystal_buyer_update` | 1 | Update of the character who buys sewer crystals: greets the hero, tells him how many are left, and buys all he carries for 2000 bolts each (10 times that with the flag at `player_bolts`+0x32) on a Triangle press. |
| 6594 | `ambush_enemy_update` | 16 | Update of a sewer enemy that may wait hidden behind a linked moby: when triggered it breaks that moby, comes out along a path, chases its target, lobs projectiles or strikes at close range, and goes back home when the target leaves its area. |
| 6814 | `two_hit_breakable_update_aquatos_sewers` | 44 | Update of a breakable that takes two hits. |
| 6959 | `aquatos_sewers_arrival_update` | 1 | Once, while the byte +0x73 of `story_flags` is clear, moves the hero to a fixed position in this level and sets the moby to state 1. |
| 7005 | `amoeboid_small_update` | 321 | Update of the small amoeboid (the enemy that splits when killed; the identification is probable). |
| 7006 | `amoeboid_medium_update` | 236 | Update of the medium amoeboid (the enemy that splits when killed; the identification is probable). |
| 7007 | `amoeboid_large_update` | 120 | Update of the large amoeboid (the enemy that splits when killed; the identification is probable). |

## How the parts work

### Enemies

`enemies/ambush_enemy_trigger_met.c`:

- `ambush_enemy_trigger_met`: Returns 1 when any of the moby's selected conditions is met: the point at pvars +0x220
  is inside a shape group, a named moby has been triggered, or a named moby is gone (that reference is then cleared to
  -1).
- `ambush_enemy_point_in_wake_area`: Returns 1 if the point at pvars +0x220 is inside the shape group named at pvars
  +0x310 (`which` non-zero) or +0x2F8 (zero); -1 means no group.

`enemies/ambush_enemy_update.c`:

- `ambush_enemy_check_hit`: Per-frame shared enemy handling: initializes on state 0, takes hits and infection, and
  looks for a target.
- `ambush_enemy_init`: Sets up the enemy's pvars (reaction block, walker speeds, health) and starting state.
- `enemy_die_drop_crystal`: Kills the enemy.
- `ambush_enemy_tick`: End-of-frame upkeep: counts down the timers at pvars +0x32C and +0x33C, advances the state
  frame counter up to 0xFFFF, and updates the joint layer at pvars +0x260.

### Gameplay

`gameplay/aim_l28_cone_target_search.c`:

- `aim_l28_cone_target_search`: Picks an auto-aim target near *yaw and *pitch as seen from `origin`: a very close
  moby in front of the hero at once, otherwise the nearest inside the aim cone with a clear line.

`gameplay/amoeboid_large_update.c`:

- `fmin_0039F2C0`: Returns the smaller of two floats.
- `fmin2_0039F2C0`: Returns the smaller of two floats.
- `amoeboid_large_take_hit`: Hit and infection handling for the large amoeboid: runs the shared enemy hit reaction
  and alerts the group when hit, then infection, roster and target upkeep.
- `amoeboid_large_init`: Sets up a large amoeboid: saves its home position, movement and collision settings and 10
  health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if it is waiting on
  linked mobys.
- `spawn_003A0B60`: Spawns one medium amoeboid from a splitting one, offset `side` units sideways and a little
  upward, with the parent's orientation and target settings, and initializes it.
- `amoeboid_large_split`: Death of a large amoeboid: plays two sounds, spawns two medium ones to its left and right,
  records the kill and clears flag 0x20.
- `amoeboid_large_tick`: Per-frame upkeep of the large amoeboid: counts frames in the state, probes the ground when
  visible and within 32 units of the point at `camera_position` (probably the camera), queues its extra draw callback
  unless dormant, and pulses its color.
- `amoeboid_large_alert_group`: Walks the moby's group list (group number) and sets the word at pvars +0x300 to 1 on
  every listed moby with the same value (probably the same class), which sends an idle large amoeboid to state 5
  (probably alerting the group).

`gameplay/amoeboid_medium_alert_group.c`:

- `amoeboid_medium_alert_group`: Walks the moby's group list (group number) and sets the word at pvars +0x1D0 to 1
  on every listed moby with the same value (probably the same class), which sends an idle medium amoeboid to state 5
  (probably alerting the group).

`gameplay/amoeboid_medium_update.c`:

- `fmin_0039D530`: Returns the smaller of two floats.
- `fmin2_0039D530`: Returns the smaller of two floats.
- `amoeboid_medium_take_hit`: Hit and infection handling for the medium amoeboid: a hit takes its damage from the
  health at pvars +0x30, flashes the moby and knocks it back (state 8); a hit on itself, or running out of health,
  bursts it (state 9).
- `amoeboid_medium_init`: Sets up a medium amoeboid: saves its home position, movement and collision settings and 10
  health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if it is waiting on
  linked mobys.
- `spawn_0039EDB8`: Spawns one small amoeboid from a splitting one, offset `side` units sideways and a little
  upward, with the parent's orientation and target settings, and initializes it.
- `amoeboid_medium_split`: Death of a medium amoeboid: plays two sounds, spawns two small ones to its left and
  right, records the kill and clears flag 0x20.
- `amoeboid_medium_tick`: Per-frame upkeep of the medium amoeboid: counts frames in the state, probes the ground
  when visible and within 32 units of the point at `camera_position` (probably the camera), queues its extra draw
  callback unless dormant, and pulses its color.

`gameplay/amoeboid_small_alert_group.c`:

- `amoeboid_small_alert_group`: Walks the moby's group list (group number) and sets the word at pvars +0x1C0 to 1 on
  every listed moby with the same value (probably the same class), which sends an idle small amoeboid to state 5
  (probably alerting the group).

`gameplay/amoeboid_small_tick.c`:

- `amoeboid_small_tick`: Per-frame upkeep of the small amoeboid: counts frames in the state, probes the ground when
  visible and within 32 units of the point at `camera_position` (probably the camera), queues its extra draw callback
  unless dormant, and pulses its color.

`gameplay/amoeboid_small_update.c`:

- `fmin_0039BA28`: Returns the smaller of two floats.
- `fmin2_0039BA28`: Returns the smaller of two floats.
- `amoeboid_small_take_hit`: Hit and infection handling for the small amoeboid: any hit knocks it back facing
  against the push (state 8), or bursts it at once (state 9) if it hit itself.
- `amoeboid_small_init`: Sets up a small amoeboid: saves its home position, movement and collision settings and 1
  health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if it is waiting on
  linked mobys.

`gameplay/collectible_held_count.c`:

- `collectible_held_count`: Returns how many of the level's collectible the player is carrying: the sewer crystals
  on level 28, a second count on level 19, 0 elsewhere.
- `collectible_icon_frame`: Returns the frame of the collectible counter's HUD icon for the current level: 2 on
  level 19, otherwise 1.
- `collectible_counter_draw`: HUD draw callback for the collectible counter: grows the icon in, then draws it with
  the number held (pvars +0) beside it.

`gameplay/crystals_remaining_count.c`:

- `crystals_remaining_count`: Counts the crystals still to be had in the level (live mobys of classes 0x1A9E and
  0x8C4, plus enemies of classes 0x199F and 0x19C2 that have never been killed), stores it in
  `sewer_crystals_remaining` and returns it.

`gameplay/pickups/vendor_offers_item.c`:

- `vendor_offers_item`: Returns whether the vendor offers an item on the given level: always in challenge mode, for
  item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's
  byte at `level_visited` is set.

### Moby

`moby/moby_count_of_class.c`:

- `moby_count_of_class`: from rac2-decomp's func_L08_003289D0

`moby/moby_group_alert_same_class.c`:

- `moby_group_alert_same_class`: Walks the moby's group (index) and sets the word at pvars +0x314 to 1 in every
  member of the same class; probably an alert passed round the group.

`moby/moby_group_alert_same_class_aquatos_sewers.c`:

- `moby_group_alert_same_class_aquatos_sewers`: Walks the moby's group list (group number) and sets the word at
  pvars +0x334 to 1 on every listed moby with the same value (probably the same class).

### Network

`network/message_show_formatted.c`:

- `message_show_formatted`: Looks up a text by number, formats it with the following arguments and shows the result
  on screen; does nothing if the lookup returns 0.

### Ui

`ui/menu_1c3_refresh_rows_aquatos_sewers.c`:

- `menu_1c3_refresh_rows_aquatos_sewers`: Recomputes the flag byte of every entry in the table at `menu_1c3_rows`
  (probably whether each menu entry is unlocked), up to the entry with id 0.

`ui/menu_1c4_refresh_rows_aquatos_sewers.c`:

- `menu_1c4_refresh_rows_aquatos_sewers`: Recomputes the flag byte of every entry in the table at `menu_1c4_rows`
  (probably whether each menu entry is unlocked), up to the entry with id 0.

`ui/unlock_menu_refresh_entries_aquatos_sewers.c`:

- `unlock_menu_refresh_entries_aquatos_sewers`: Recomputes the flag byte of every entry in the table at
  `unlock_menu_entries` (probably whether each menu entry is unlocked), up to the entry with id 0.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 501, 511 | `crate_update` | 59, 153 |
| 430 | `func_L01_003B1350` | 53 |
| 6559 | `two_post_ambush_enemy_update` | 39 |
| 6576 | `layered_water_update_l02` | 13 |
| 11 | `vendor_update` | 7 |
| 3546 | `area_switch_update` | 6 |
| 803 | `linked_hidden_object_update` | 5 |
| 3168 | `teleporter_pad_l02_update` | 5 |
| 3171 | `bank_reward_trigger` | 5 |
| 1134 | `titanium_bolt_update` | 2 |
| 805 | `checkpoint_moby_update` | 1 |
| 2000 | `func_L01_0033D390` | 1 |
| 2366 | `layered_water_update` | 1 |
| 3174 | `floating_attachment_moby_update` | 1 |
| 6704 | `travel_trigger_update` | 1 |
| 6725 | `func_L01_003B2DC8` | 1 |
| 6913 | `func_L08_003B3E60` | 1 |

21 more placed mobys have a class without an update function: scenery and marks for the code.
