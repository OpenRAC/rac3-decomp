# Architecture

How the game is split into programs, what lives where in `src/`, and how code finds other code.

## 1. The programs

The game is not one program. A small loader starts the main program, and the main program loads one more for the menu
and for each level ([targets.md](../build/targets.md)).

| Program | What it is | Source |
|---|---|---|
| `i5bootn` | the loader. It unpacks the program that follows | `src/i5bootn/` |
| `boot_elf` | the main program: the core that stays in memory, and the front end of the first start | `src/boot_elf/core/`, `src/boot_elf/text/` |
| `frontbin` | the front end: title screen and main menu | `src/frontbin/` |
| levels | one program for each level, 49 on the PAL disc and 51 on the NTSC-U disc | `src/levels/` |
| multiplayer core | the core that the multiplayer levels run on instead of `boot_elf`'s | `src/mp_core/` |

The core in `boot_elf` holds what everything needs: the kernel calls, the C library, the disc, the graphics library and
the sound link. A level is loaded over the front end. Each level has its **own copy of the whole game code**, built for
that level: the hero, the weapons, the shared enemies and the level's own objects. Code that is the same in many levels is
here once, in `src/levels/shared/`, and is built into each level that has it ([levels.md](../build/levels.md)).

`boot_main` runs the programs one after the other: it installs a program from the loaded image, calls its entry point,
and does the same with the next when that one returns.

## 2. PAL and NTSC-U

Most C is shared by both versions. Where a function differs, `src/us/` has the NTSC-U form in a file of the same name.
[versions.md](../build/versions.md) explains how one source is checked against both discs. The common differences are the
speed (50 or 60 frames a second), the languages, and fixes.

## 3. The folders of a program

Each program is split by system, with the same folder names everywhere:

| Folder | What it has | Page |
|---|---|---|
| `animation`, `moby` | objects, their models and their animation | [mobys.md](mobys.md) |
| `audio` | sounds and music | [audio.md](audio.md) |
| `camera` | cameras | [camera.md](camera.md) |
| `collision`, `math` | tests against the world; vectors, angles, random numbers | [system.md](system.md) |
| `effects`, `particles` | explosions, trails, particles | [effects.md](effects.md) |
| `enemies` | enemies | [shared_enemies.md](shared_enemies.md) |
| `gameplay` | missions, objects, pickups, arenas | [gameplay.md](gameplay.md), [shared_objects.md](shared_objects.md) |
| `hero` | the hero | [hero.md](hero.md) |
| `movie` | scenes and videos | [movie.md](movie.md) |
| `network` | the multiplayer game | [network.md](network.md) |
| `render` | drawing | [render.md](render.md) |
| `save` | memory card | [saves.md](saves.md) |
| `system` | loading, controller, memory | [system.md](system.md) |
| `text`, `ui` | fonts, GUI, HUD, menus | [ui.md](ui.md) |
| `vehicles` | ships and vehicles | [vehicles.md](vehicles.md) |
| `weapons` | weapons and shots | [weapons.md](weapons.md) |

A file is one piece of the original link order, so it can hold functions of more than one subject. Its name says what its
main function does. The [code index](code/README.md) lists every file with one line.

## 4. Dispatch tables: how code finds code

Few functions are called by name across systems. Most calls go through a table that the level's program carries.

**Moby classes.** `moby_class_update_table` has a row for each class of the level: the class number and its update
function. `moby_class_set_update` copies the function when the class is loaded, and `moby_init` stores it in
`Moby.update`. A class that the level does not have is not in its table. The level pages list the rows.

**Class interfaces.** Some classes offer functions to others, for example "take this hit" or "how far is your kill
count". `class_interface_get` returns the entry of a class, and the caller asks it for data of a kind.

**Cameras.** Each camera type has a row with its functions: start, update, end and "may it take over"
([camera.md](camera.md)).

**Particles.** `particle_update_table` has the update function of each particle type ([effects.md](effects.md)).

**Screens.** A GUI screen is a record with functions for start, update, before and after drawing, and stop
([ui.md](ui.md)).

## 5. Where do I look for X

| X | Look at |
|---|---|
| what happens in a frame | `main_loop`, `gameplay_update` |
| why the hero does something | `hero_transitions` (what starts a state), `hero_update_state` (what a state does), `hero_change_state` (what the start of a state sets) |
| what an object does | the class table of the level page, then its update function |
| who may be hurt and how much | `damage_queue_add`, `damage_queue_get`, `moby_take_hit_classify`, `hero_damage` |
| what a weapon does | `struct WeaponRow` for its numbers, its update function for the rest |
| the text of a message | `text_get` with the number in the code; the texts are on the disc |
| what a saved flag means | `story_flags` and `progress_flag_set`, and who tests them |
