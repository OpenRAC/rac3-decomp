# Enemies that levels share

Enemies, their parts and their shots whose code more than one level can use. An enemy that only one level has is on
the [page of that level](levels/README.md). How an enemy takes damage, picks a target and dies is below, and how a moby
works in general is in [mobys.md](mobys.md).

## What all enemies have in common

Most enemies keep pointers to shared blocks in the first words of their pvars. `Moby.mode_flags` bit 0x20 says that
they are there. The structs are in [enemy.h](../../include/structs/enemy.h).

| Pvar word | Block |
|---|---|
| 0x00 | health and damage: what a hit takes away, and what the enemy drops |
| 0x0C | target: who the enemy looks at and how far away it is |
| 0x10 | reaction to a hit: knock back, flash, spin |
| 0x1C | ground probe: height and slope under the enemy |
| 0x20 | bangles: which parts of the model are still on |

A word is 0 when the class does not use that block. The order in an update function is nearly always the same:

1. State 0 sets the blocks up once and picks the first animation.
2. `enemy_take_hit_l01` or the class's own code reads the hits that weapons left for this moby.
3. When health is gone, the class removes itself, throws its parts and drops bolts.
4. Otherwise a `switch` over `Moby.state` moves it: wait, alert, follow, attack, come back.

Enemies of one group alert each other through the moby group list (`Moby.group`).

## The classes

"Levels" are the levels whose list of moby updates has the class. That says that the code is there, not that one is
placed there. "Placed" is how many stand in the levels at the start, all levels together, as read from the PAL disc.
Others are made while the game runs. The level numbers are in [the levels](levels/README.md).

| Class | Update function | Levels | Placed | What it is |
|---|---|---|---:|---|
| 5861, 7074 | [`tyhrranoid_three_eyed_update`](../../src/levels/shared/enemies/tyhrranoid_three_eyed_update.c) | 4, 9, 12, 13, 16, 18, 22, 26, 29 | 301 | Update of the Three-Eyed Tyhrranoid: runs the setup, hides it and its gun while the mode word `game_mode_current` is 2 or (level 13) the point at `camera_position` is outside its shape group, swaps in a stronger or alternate model on some levels, then runs perception and the state table. |
| 6306 | [`mecha_tyhrranoid_update`](../../src/levels/shared/enemies/mecha_tyhrranoid_update.c) | 1, 4, 9, 12, 18, 26, 29 | 167 | Per-frame update of the Mecha-Tyhrranoid. |
| 6317 | [`tyhrranoid_saucer_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1, 4, 9, 12, 18, 26, 29 | 103 | Per-frame update of the Tyhrranoid saucer. |
| 6334 | [`n60_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1 to 14, 16 to 24, 26 to 36 | 0 | Per-frame update of the N60: places its two muzzle points, finds a target and aims at it, and while the fire button is held spawns bullets with muzzle effects and rumble. |
| 6364 | [`moby_mover_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1, 4, 6, 16, 22 | 12 | Update routine for a moby that moves another moby: initializes it in state 0 and runs it in state 1. |
| 6387 | [`muzzle_flash_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1, 4, 9, 12, 13, 16, 18, 22, 26, 29 | 0 | Update of the muzzle flash: counts frames, queues its draw and removes it after six frames. |
| 6390 | [`tyhrranoid_saucer_shot_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1, 4, 9, 12, 18, 26, 29 | 0 | Update of the saucer's shot: spins two particle trails around its path, moves it and tests for hits, damaging what it strikes. |
| 6457 | [`mecha_beam_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1, 4, 7, 9, 12, 18, 26, 29 | 0 | Update of a beam shot: grows its width and later fades it, extends it from the muzzle, stops it at what it hits and damages that, then sprays sparks at the tip and queues the beam's draw. |
| 6476 | [`rider_carrier_update`](../../src/levels/shared/enemies/tyhrranoid_saucer_update.c) | 1, 4, 9, 12 to 14, 16, 18, 20, 22, 26, 29 | 142 | Update of a carrier that flies between cuboid waypoints with a rider moby on it: handles triggers, waits, attacks and path movement, applies the hover motion and keeps the rider in place. |
| 6559 | [`two_post_ambush_enemy_update`](../../src/levels/shared/enemies/two_post_ambush_enemy_update.c) | 8, 28 | 41 | Update of a level 8 enemy that works from two posts, each with its own path, area and linked object: it moves to a free post, walks toward its target, lobs shots, strikes up close, returns home, and breaks the linked objects when it uses them or dies. |
| 6630 | [`inactive_controller_update`](../../src/levels/shared/enemies/enemy_spawner_tracked_value.c) | 1, 4, 9, 12, 16, 18, 20, 22, 26, 29 | 1119 | Update of an inactive controller moby: sets it up in state 0 and sets mode bit 1 while in state 1. |
| 6715 | [`lobbed_shot_update`](../../src/levels/shared/enemies/enemy_spawner_tracked_value.c) | 1, 4, 9, 12 to 14, 16, 18, 20, 22, 26, 29 | 0 | Update of a lobbed shot in state 1: spins it, moves it by the velocity in its pvars and trails embers and sparks. |
| 6969 | [`tyhrranoid_four_eyed_update`](../../src/levels/shared/enemies/tyhrranoid_four_eyed_update.c) | 13, 16, 18, 22, 26 | 66 | Update of the class 0x1B39 Tyhrranoid, flying with what is probably a jetpack or on foot: a state machine for waiting, path following, moving to attack spots, shooting, melee, retreating and appearing. |
| 7132 | [`zapper_enemy_update`](../../src/levels/shared/enemies/zapper_enemy_update.c) | 5, 6, 17, 21 | 144 | Update for an enemy that shoots zaps from two joints. |
| 7845 | [`tyhrranoid_missile_update`](../../src/levels/shared/enemies/tyhrranoid_missile_update.c) | 13, 16, 18, 22, 26 | 0 | Update of a homing projectile. |
