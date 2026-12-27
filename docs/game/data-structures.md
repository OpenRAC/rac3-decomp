# The main records

Where the layouts of the game's records are. A header says in its top comment where its facts come from.

## The game

| Header | Records |
|---|---|
| [`moby.h`](../../include/structs/moby.h) | `Moby` (0x100 bytes), a hit in the damage queue, the class data and its sounds |
| [`enemy.h`](../../include/structs/enemy.h) | the blocks that many pvars share: damage, target, hit reaction, joint layers |
| [`hero.h`](../../include/structs/hero.h) | `Hero`: the hero of the story levels |
| [`mp_hero.h`](../../include/structs/mp_hero.h) | `MpHero`: a player of the multiplayer game |
| [`weapon.h`](../../include/structs/weapon.h) | `WeaponRow`: one level of an item |
| [`camera.h`](../../include/structs/camera.h) | the view of a player, the camera slots, the camera behind the hero |
| [`level_file.h`](../../include/structs/level_file.h) | `LevelIndex`: what is where in the core file of a level ([system.md](system.md#loading-a-level)) |
| [`particle.h`](../../include/structs/particle.h) | `Particle` and the data of each type |
| [`spline.h`](../../include/structs/spline.h) | paths |
| [`sound.h`](../../include/structs/sound.h) | `SoundSlot`: one sound that plays ([audio.md](audio.md)) |
| [`gui.h`](../../include/structs/gui.h) | the elements of the GUI: container, sprite, frame, model, text and text box ([ui.md](ui.md)) |
| [`mp_widgets.h`](../../include/structs/mp_widgets.h) | the widgets of the multiplayer menus |
| [`sprite.h`](../../include/structs/sprite.h) | records of drawn effects |
| [`guber.h`](../../include/structs/guber.h) | the network side of mobys, and units |
| [`include/pvars/`](../../include/pvars) | the private data of each moby class ([pvars.md](pvars.md)) |

## Which function gives which record

| Function | Gives |
|---|---|
| `moby_spawn` | `struct Moby` |
| `damage_queue_get` | `struct MobyHit` |
| `moby_damage_record` | `struct DamageRecord` |
| `moby_reaction_vars` | `struct HitReaction` |
| `moby_get_walker` | `struct WalkerRecord` |
| `challenge_enemy_record` | `ChallengeEnemyRecord` |
| `hero_local_get`, `guber_find_player` | `struct MpHero` |
| `particle_spawn_*` | `struct Particle`. Each spawner makes one type, so only one member of its `data` counts |

Use these instead of a new struct in the file.

## Globals

`globals_<system>.h` has one struct for each global that several files use, such as
[`MpMenuManager`](../../include/structs/globals_ui.h) for `mp_menu_manager`. The comment above a struct names the global. A
struct has the fields that the code reads and writes, and `unk_XX` for the bytes between them.

A few files still have a struct of their own for such a global. They copy it by value or take its address in a way that gives
other bytes with the shared struct.

## Types of one system

`<system>_types.h` has small types that three or more files of a system use, such as the message headers of the kernel files.

## By folder

`<folder>_records.h` has the records that the code of one folder uses and that have no better place yet. For example
[`shared_ui_records.h`](../../include/structs/shared_ui_records.h) goes with `src/levels/shared/ui/`. Move a record to a
header of its own when you find out what it is.

## Core programs

`kernel_*.h` are the kernel's records. `mp_*.h` belong to the multiplayer core, each to one of its folders: `mp_dme.h`,
`mp_net.h`, `mp_medius.h`, `mp_voice_*.h` and so on.

## Globals worth knowing

| Name | What |
|---|---|
| `hero` | the hero's record |
| `moby_array`, `moby_dynamic_start` | the mobys, and where the spawned ones start |
| `game_mode_current` | the mode ([gameplay.md](gameplay.md#game-modes)) |
| `level_current` | the level number |
| `player_bolts` | the bolts |
| `item_owned`, `item_ammo`, `item_xp`, `item_weapon_rows` | one entry for each item |
| `progress_flags`, `story_flags` | what was done |
| `weapon_table` | the rows of all items |
| `level_custom_gravity`, `gravity_cylinder_mode` | how gravity works on this level |
| `level_frame_counter` | frames since the level started |
