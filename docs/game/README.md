# How the game works

Guide to the game code of Ratchet & Clank 3 (PS2, PAL, SCES-52456; NTSC-U, SCUS-97353), for contributors and for a
native port that uses this C. Every fact here comes from this repository: the C, the data and the disc.

## Where to start

**You are new to the code.** Take the [tour](tour.md): it follows one press of a button through the code until
Ratchet jumps on the screen.

**You want to know how the game works.** Read the [words](#words) below, then [gameplay.md](gameplay.md) (what happens
in a frame), [mobys.md](mobys.md) (the objects) and [hero.md](hero.md) (the player). After that, any
[level page](levels/README.md) shows how the parts work together.

**You want to change code.** Set up the build with [building.md](../build/building.md). Read
[architecture.md](architecture.md) for where things are and [conventions.md](conventions.md) for why the code looks as
it does. [refactor.md](../contributing/refactor.md) says what a clean-up may change.

**You look for one thing.**

| You look for | Go to |
|---|---|
| a level: its enemies, objects, missions | [the levels](levels/README.md) |
| a weapon or a gadget | [weapons.md](weapons.md) |
| bolts, crates, terminals, doors, platforms | [shared_objects.md](shared_objects.md) |
| an enemy that several levels have | [shared_enemies.md](shared_enemies.md) |
| an object of which you know the class number | the table of its level page, or `config/names.tsv` |
| a file by what it does | the [code index](code/README.md) |
| a function whose name you know | `git grep -n NAME -- src include` |

## The one rule

Every C function here compiles with the original compiler to the bytes on the disc, so it behaves as the PS2 game does,
bugs included. Edits to matched code are type, name and comment changes that keep the same bytes. When a comment and the
code disagree, the code is what the game does.

## Words

All pages use these words.

| Word | Meaning |
|---|---|
| moby | any object of the game: the hero, an enemy, a bolt, a crate, a shot, a lift, also unseen things that only run code. One `struct Moby` each. More in [mobys.md](mobys.md) |
| class, oclass | the kind of a moby, a number (`Moby.oclass`). A column "Class" holds this number |
| update | the function that runs once a frame for each moby of a class |
| pvars | the private data of one moby, behind `Moby.pvar`. Each class has a layout of its own. More in [pvars.md](pvars.md) |
| state | `Moby.state`: what the moby does now. Most update functions are a `switch` over it, and state 0 sets the moby up |
| bangle | a part of a model that can be shown or thrown off on its own (`Moby.bangles`) |
| group | a list of mobys of the level, so that code can ask for all of them (`Moby.group`) |
| cuboid | an unseen box in the level. Code asks "is the hero in it?" (`point_in_cuboid`) |
| shape group | several cuboids, spheres, cylinders and polygons that are asked as one (`point_in_shape_group`) |
| path | a list of points in the level that something moves along |
| joint | a movable part of a model. Code turns joints on top of the animation through joint layers |
| tfrag, tie, shrub | the ground and the walls, the large scenery, and the small scenery of a level |
| chunk | one of the parts that a large level is loaded in |
| guber | the network side of a moby in the multiplayer game. More in [network.md](network.md) |
| unit | a robot or soldier of the multiplayer game that a computer moves |
| level number | 1 to 53, in [the levels](levels/README.md). `NN` in names such as `func_LNN_...` is the same number |

## The pages

| Page | What it covers | Code |
|---|---|---|
| [tour.md](tour.md) | one jump, from the button to the picture | |
| [architecture.md](architecture.md) | the programs, the levels, the dispatch tables, where to look | `src/` |
| [conventions.md](conventions.md) | names, types, markers, units | `include/` |
| [data-structures.md](data-structures.md) | the main records and their headers | `include/structs/` |
| [gameplay.md](gameplay.md) | game modes, a frame, time, missions, saves of progress | `shared/gameplay` |
| [mobys.md](mobys.md) | objects: life, animation, damage | `shared/moby` |
| [pvars.md](pvars.md) | the private data of mobys and its shared blocks | `include/pvars/` |
| [hero.md](hero.md) | the hero: a frame, states, movement, items | `shared/hero` |
| [weapons.md](weapons.md) | weapons, shots, upgrades | `shared/weapons` |
| [shared_enemies.md](shared_enemies.md) | enemies of more than one level | `shared/enemies` |
| [shared_objects.md](shared_objects.md) | objects of more than one level | `shared/gameplay` |
| [vehicles.md](vehicles.md) | ships, transports, multiplayer vehicles | `shared/vehicles` |
| [camera.md](camera.md) | the cameras and their blends | `shared/camera` |
| [effects.md](effects.md) | particles, explosions, trails | `shared/particles`, `shared/effects` |
| [render.md](render.md) | how a frame is drawn | `shared/render`, `boot_elf/text/render` |
| [ui.md](ui.md) | the GUI, the HUD, menus, help | `shared/ui`, `shared/text` |
| [cheats.md](cheats.md) | cheats, button codes, passwords | `shared/ui` |
| [audio.md](audio.md) | sounds, music, speech | `shared/audio` |
| [movie.md](movie.md) | videos and scenes | `shared/movie` |
| [saves.md](saves.md) | the memory card and the checkpoint | `shared/save` |
| [system.md](system.md) | start, loading, controller, memory | `boot_elf` |
| [network.md](network.md) | the multiplayer game | `mp_core`, level 39 |
| [protected-values.md](protected-values.md) | the scrambled values of the multiplayer game | |
| [original_bugs.md](original_bugs.md) | mistakes of the original game | |
| [cut-content.md](cut-content.md) | what was cut and is still in the code or data | |
| [beta-disc.md](beta-disc.md) | the beta disc of July 2004 | |
