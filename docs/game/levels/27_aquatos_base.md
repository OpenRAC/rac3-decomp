# Aquatos Base (level 27)

The base in the sea of Aquatos in a later state of the story. A small level with its own version of the hero update.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/27_aquatos_base/` (15 files: animation 1, gameplay 6, hero 3, moby 1, ui 4).
The pvars of its classes are in [`include/pvars/aquatos_base.h`](../../../include/pvars/aquatos_base.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 6769 | `aquatos_controller_update` | 1 | Update of the moby that runs Aquatos Base's scripted sequence and security: steps its states, queues cutscenes and hands over to the two part updates chosen by the sub-state. |

## How the parts work

### Animation

`animation/joint_smoke_puffs_spawn.c`:

- `joint_smoke_puffs_spawn`: Spawns two smoke puffs at one of the moby's joints, thrown along the joint's negative z
  axis with a random speed: a main one and a smaller one of a fixed color, with sizes and lifetime from the settings
  at `joint_smoke_puff_settings_aquatos_base`.

### Gameplay

`gameplay/aim_cone_target_search_l27.c`:

- `aim_cone_target_search_l27`: Picks the moby to aim at from a point: a targetable one (class category 5) either
  right in front of the hero within 2.5 units, or else the nearest within range and within a cone around the given yaw
  and pitch, with a clear line.

`gameplay/alert_group_members.c`:

- `alert_group_members`: Sets the flag at pvars+0x45C of every moby of the same class in this moby's group (probably
  an alert passed to the whole group).

`gameplay/aquatos_base_countdown_active.c`:

- `aquatos_base_countdown_active`: Returns whether the countdown D_L27_001D7D38 is still above zero.

`gameplay/aquatos_base_cutscene_update.c`:

- `aquatos_base_cutscene_update`: Per-frame effects for the mobys of the playing scene, chosen by class (pulsing
  colors, glows, the ship's update).

`gameplay/aquatos_controller_update.c`:

- `aquatos_controller_init`: First-frame setup of the Aquatos Base controller: resets its flags, lowers moby f90 by
  15 units, shows or hides its two other mobys, and restores the later states from the level's progress flags.
- `aquatos_controller_part1_update`: First part of the controller's work (sub-state 1): raises the alert once any
  watched moby is missing or destroyed, sends living creatures to probable door buttons while those are unused, copies
  each button's output to what it operates, raises moby f90 from the floor under a scripted camera, and moves to the
  next state when the hero reaches a cuboid.
- `aquatos_controller_part2_update`: Second part of the controller's work (sub-state 2): links switches to what they
  operate, shows timed help messages and cutscenes while the hero stands in particular cuboids, keeps a camera volume
  while he is in one, and moves to states 5 and 7 as he reaches the later areas.
- `aquatos_controller_part2_enter`: Entry into a new sub-state during the second part: ends the current camera and
  turns the hero into Clank at moby f0, then for state 4 or 6 teleports him to a cuboid and walks him forward.
- `aquatos_controller_part1_enter`: Entry into a new sub-state during the first part: ends the current camera,
  restores Ratchet and spawns his disguise, then for state 5 teleports him to a cuboid and sets him idle, or for state
  7 teleports him and walks him one unit forward.
- `aquatos_controller_start_reactions`: While the sub-state is not 0, checks three watched mobys and, for each one
  that is missing, destroyed or out of health, calls `start_bump_reaction` with it and its partner moby.
- `aquatos_security_update`: Updates the security alarm: it is armed while the hero is outside the safe zone and not
  disguised, counts down before raising the alert, plays the alarm sound while armed, and tints and flags every member
  of the moby group.
- `aquatos_security_beam_draw`: Draw callback for the security beam: draws the jagged curve in the pvars and a
  flickering billboard of random color blend, size and roll at each of its two ends.
- `aquatos_security_markers_draw`: Draw callback for the armed alarm: on every member of the moby group it draws two
  mirrored quads that turn a full circle every 90 frames.

`gameplay/item_available_on_level.c`:

- `item_available_on_level`: Returns whether an item is available on the given level: always in challenge mode, for
  item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's
  byte at `level_visited` is set.

### Hero

`hero/hero_change_state_aquatos_base.c`:

- `hero_change_state_aquatos_base`: Moves the hero to state `action`: records the previous state, sets the new state
  type and movement parameters and, when `animate` is non-zero, starts the matching animation.

`hero/hero_transitions_aquatos_base.c`:

- `hero_transitions_aquatos_base`: This level's copy of `hero_transitions`: decides from input, ground and hits
  which state the hero goes to.

`hero/hero_update_state_aquatos_base.c`:

- `hero_update_state_aquatos_base`: This level's copy of the per-state update of the hero: moves and animates the
  hero for the current state.

### Moby

`moby/enter_state_32_if_flagged.c`:

- `enter_state_32_if_flagged`: When pvars+0x48C is set and the sub-state is not 6, clears the moby's triggered bit
  and switches it to state 0x20.
- `start_bump_reaction`: Pairs two mobys that bumped into each other: the one with the larger +0x96 goes to state 6,
  facing the other and recording it, with a random speed.

### Ui

`ui/floor_button_is_pressed_aquatos_base.c`:

- `floor_button_is_pressed_aquatos_base`: Returns 1 when a floor button (probably) counts as pressed: its saved
  progress flag or a level flag is set, the hero has been on it for two frames, or something touching it is the hero
  or a creature of one of five classes standing on it.

`ui/popup_unlock_list_refresh.c`:

- `popup_unlock_list_refresh`: Refreshes the unlocked flag of each entry in a table ended by a zero first word.

`ui/popup_unlock_list_refresh_any.c`:

- `popup_unlock_list_refresh_any`: Refreshes the unlocked flag of each entry in a table ended by a zero first word.

`ui/popup_unlock_list_refresh_forced.c`:

- `popup_unlock_list_refresh_forced`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500 | `crate_update` | 19 |
| 6752 | `shifted_moby_slide_back_update` | 16 |
| 6798 | `laser_l19_emitter_update` | 15 |
| 6787 | `floor_button_update` | 11 |
| 6775 | `force_field_update` | 9 |
| 6613 | `vidcomic_level31_update_stub` | 8 |
| 6734 | `guise_talker_update` | 8 |
| 6828 | `func_L01_0033D390` | 7 |
| 805 | `checkpoint_moby_update` | 4 |
| 2404 | `gadgebot_update` | 4 |
| 6576 | `layered_water_update_l02` | 4 |
| 6603 | `searchlight_drone_update` | 4 |
| 3305 | `scenery_color_pulse_update` | 3 |
| 6750 | `sliding_door_sounded_update` | 3 |
| 6805 | `sliding_segments_update` | 2 |
| 7375 | `proximity_hazard_update` | 2 |
| 87 | `hero_character_trigger_update` | 1 |
| 1039 | `hazard_cuboids_update` | 1 |
| 2418 | `breakable_container_update` | 1 |
| 3174 | `floating_attachment_moby_update` | 1 |
| 3334 | `uv_scroll_update` | 1 |
| 3833 | `hit_counter_update` | 1 |
| 6704 | `travel_trigger_update` | 1 |
| 6749 | `sliding_door_silent_update` | 1 |
| 6974 | `triggered_riser_update` | 1 |
| 6985 | `moby_hide_by_game_mode` | 1 |
| 7123 | `lure_follower_update` | 1 |

69 more placed mobys have a class without an update function: scenery and marks for the code.
