# Vid-comic 1 (level 31)

The first of Captain Qwark's vid-comics, a side-scrolling game. The hero struct drives Qwark;
`src/levels/shared/gameplay/vidcomic/` has the objects that all issues share.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/31_vidcomic_1/` (7 files: gameplay 4, ui 3).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 7478 | `vidcomic_announcer_update` | 1 | Update of the vid-comic announcer: sets it up in state 0, looks for a new line to say while no speech is busy, and tracks the current one. |

## How the parts work

### Gameplay

`gameplay/vidcomic/vidcomic_announcer_update.c`:

- `vidcomic_announcer_init`: Initializes the announcer: sets its byte to 0xFF and clears two of its said-it flags.
- `vidcomic_announcer_track_line`: Clears the announcer's pending flag once a line numbered 7000 or more is current,
  or after starting the preloaded line in one particular speech state.
- `vidcomic_announcer_pick_line`: Picks an announcer line to request: one the first time the hero's word is set, one
  once he enters the first cuboid or passes its x, and one for the second cuboid.

`gameplay/vidcomic/vidcomic_enemy_1a9a_spawn.c`:

- `vidcomic_enemy_1a9a_spawn`: Spawns a vid-comic enemy of class 0x1A9A at pos with cuboid a1, filling in default
  health and damage, and returns it, or 0 if no moby slot is free.

`gameplay/vidcomic/vidcomic_spawner_init.c`:

- `vidcomic_spawner_init`: Totals a spawner's tables: the number of spawn entries (up to the first weight of 0xFF)
  with the sum of their weights, and the number of delays (up to the first that is not positive) with their sum, the
  period.

`gameplay/vidcomic/vidcomic_spawner_spawn_entry.c`:

- `vidcomic_spawner_spawn_entry`: Spawns what spawner entry idx describes at pos, by class: an enemy (0x1644), a
  shot (0x18C5) with the entry's velocity and acceleration, fired on behalf of the spawner or a named moby, or a class
  0x1A9A enemy.

### Ui

`ui/menu_1c3_refresh_rows_vidcomic1.c`:

- `menu_1c3_refresh_rows_vidcomic1`: Refreshes the unlocked flag of each entry of a table ended by a zero first
  word.

`ui/menu_1c4_refresh_rows_vidcomic1.c`:

- `menu_1c4_refresh_rows_vidcomic1`: Refreshes the unlocked flag of each entry of a table ended by a zero first
  word.

`ui/unlock_menu_refresh_entries_vidcomic1.c`:

- `unlock_menu_refresh_entries_vidcomic1`: Refreshes the unlocked flag of each entry of a table ended by a zero
  first word.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 5618 | `sparkle_vanish_moby_update` | 60 |
| 6893, 6895, 6934 | `moving_l30_platform_update` | 23, 14, 1 |
| 5705 | `vidcomic_arc_hazard_update` | 19 |
| 6810 | `vidcomic_l31_enemy_update` | 14 |
| 5700 | `vidcomic_enemy_update` | 9 |
| 5718 | `vidcomic_thrower_update` | 6 |
| 6833 | `func_L01_00516468` | 5 |
| 5577 | `vidcomic_spawner_update` | 4 |
| 6960 | `vidcomic_triggered_emitter_update` | 4 |
| 5751 | `vidcomic_weapon_pickup_update` | 3 |
| 5726 | `vidcomic_boss_update` | 2 |
| 6389 | `vidcomic_damage_volume_update` | 2 |
| 6940 | `triggered_swing_update` | 2 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6834 | `bobbing_sparkle_object_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |
| 8029 | `vidcomic_titanium_bolt_update` | 1 |

31 more placed mobys have a class without an update function: scenery and marks for the code.
