# Cut content

What is still in the game's code or data although a player never sees it, or sees it only in the museum.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the texts, the class tables, the
placed mobys and the item table. **(tried)** was seen in the running PAL game. **(assumed)** is a guess. Other
leftovers have their own pages: two [cheats without a row](cheats.md#the-cheats-page) and the
[beta disc](beta-disc.md).

**All pictures and GIFs are from our PC port (OpenRAC)** with the PAL data. The stills are 4K. To show a thing that the
game hides, it was made or moved with a debugger, and the camera was free. The one exception is the Sly 2 demo,
which was taken in PCSX2. The two maps with paths are drawings made from the level data. Sounds, videos and textures are
only described here, not uploaded.

## How it was found

- **Text:** the English texts have 4,521 entries. Each text number was looked for in the code and the data of all 51
  level programs. 570 numbers appear nowhere. For 17 of them the same number is in `boot_elf` or `mp_core`, maybe by
  chance. A number that does appear can be there by chance too, so more texts may be unused.
- **Objects:** the class tables say which classes a level loads, and the gameplay data says which mobys it places.
- **Paths and boxes:** the long paths and the trigger boxes of all levels were compared with the place of the scenery,
  to find the ones that hang far away from the level.
- **Functions:** a function counts as dead when no call and no pointer to it was found in any program.
- **Releases:** the PAL, USA, Japanese and Korean discs were compared: see [below](#the-other-releases).
- **Sounds:** every music track and voice line of the level files, and all English help lines, were matched with what
  asks for them.
- **Scenes and videos:** every scene and video number was matched with the triggers, the menus and the C.
- **Textures:** all mission and movie menu pictures were matched with their lists. The other menu pictures and the 137
  HUD icons were only looked at. Level textures that no model uses were not searched.

"Text only" below means that a name or a help text is left and no code for the thing was found.

## Turboslider races

Florana and Crash Site had a race each. The Insomniac Museum still has the track of Florana and an early test track.
Its texts say that there was no time for the races, and that you can still drive on "the only race track ever to be
created" (0x16B9) **(data)**. What is left:

- texts for the two missions, for the prompt to enter and for a skill point in each race **(data)**
- on Crash Site the first prize was the Nano-pak: "It would seem that the starship went down over a Turboslider track.
  The prize for first place is a Nano-pak." (0xD83) **(data)**. In the final game it is a pickup there
  (`nanopak_pickup_update`)
- a line of Sasha for Crash Site: "someone has set up a race track near the wreck" (0xCFE) **(data)**. No path or model
  of that track was found in the level
- in Florana the prize was the Refractor, against Skidd, says
  [The Cutting Room Floor](https://tcrf.net/Proto:Ratchet_&_Clank:_Up_Your_Arsenal/May_26,_2004_build/Cutscenes) from
  the build of May 26. A text of the final disc fits: "It looks like there is a Refractor somewhere on Planet Florana."
  (0xBA1) **(data)**
- **the race line of Florana.** Two closed paths of 88 points each hang at height 794, about 450 above the level (paths
  21 and 26). They are 1875 and 1932 units long, run side by side and make one lap. They were probably for the
  computer racers **(assumed)**. A box as wide as a road (cuboid 68) lies across them, right in front of the buggies,
  probably the start line **(assumed)**. A short third path (85) links two parts of the lap **(data)**
- **the track of Florana, in the museum.** The ground under these paths is not in Florana any more. It is in the museum
  (level 24, its extra map part; "Go to the Florana Turboslider track", 0x16B8). Moved by about 226 and 242 units, both
  paths lie on that ground for the whole lap **(data)**
- names for two shortcuts, "Florana Buggy Race" and "Crashed Leviathan Buggy Race" **(data)**
- six mobys of class 7056 in Florana, near (215, 434), high above the map. The class has a model and no update
  function **(data)**. It is a black buggy with skis in front and big wheels behind. Ratchet cannot get in and walks
  through it **(tried)**

![The black Turboslider that is left above Florana](../assets/cut-content/turboslider-florana.webp)

*The Turboslider of the Florana race, moved down to the ground.*

![The race paths above Florana, drawn over the level](../assets/cut-content/florana-race-paths.webp)

*The two race paths, the buggies and the box in front of them, seen from above.*

## Space combat

The third game was to have space combat too, says the
[Ratchet & Clank Wiki](https://ratchetandclank.fandom.com/wiki/Star_Explorer). No code for it was found, but Zeldrin
Starport (level 10) still has what looks like its arena, high above the part that is played **(data)**:

- a space station and the starship of Nefarious in open space, with no collision
- a box of 800 units on each side around them (cuboid 9), and eight more boxes in its corners (12 to 15, 17 to 20)
- six long paths around the station (7 to 12). Five are loops, up to 2800 units long. Four more run around the starship
  and to the station (21 to 24)

The space levels of the second game are built the same way. Its level 5 has one box of 600 units around the middle of
the map, at (512, 512, 512), and one long path through it. Zeldrin's box is around (512, 512, 662). In the rest of the
third game only level 26 has a box in the middle, as large as the whole map **(data)**. So a space fight at Zeldrin was
very likely planned **(assumed)**. No placed object was found that follows these paths. If a scene of the level
shows the station was not checked.

![The station and the starship above Zeldrin Starport](../assets/cut-content/zeldrin-space.webp)

*The station and the starship, with the fog of the level switched off.*

![The paths and the box above Zeldrin Starport](../assets/cut-content/zeldrin-paths.webp)

*The flight paths and the big box.*

Other leftovers:

- the unused scene names "Starfighter" (0xEBF) and "Space Victory" (0xEC0) **(data)**. The Cutting Room Floor thinks
  that this mission was between Aquatos and Tyhrranosis
- the help line "Head's up, Ratchet! There's an attack ship closing in on you at twelve o'clock!" (0xCF4). It is
  stored in the file of Daxx (level 5) **(data)**
- in the build of May 26, 2004, two unused scenes in space, and lines in which Sasha thanks Ratchet as a pilot after a
  fight for the Phoenix, [say](https://ratchetandclank.fandom.com/wiki/Ratchet_%26_Clank_Wiki:Bulletin_board/Up_Your_Arsenal_unused_dialogue)
  others
- texts like "Ship Weapons" (0x486) and "Star Explorer combat model" (0x4D6), left from the second game **(assumed)**

## Upgrader Crate

A crate (class 506) with a pickup that raises a weapon by one level. `crate_init` still puts the pickup in
it (`upgrade_pickup_spawn`), and `crate_drop` still gives it and shows its help. But the first lines of `crate_update`
remove every crate of this class.

Two are still placed **(data)**: one on the Phoenix Under Attack (level 6) at (189, 260, 120), and one in Holostar
Studios with Ratchet (level 13) at (258, 349, 100). Only these two levels have its model.

Without that removal the crate works **(tried)**. It breaks, and the game says "You have broken an Upgrader Crate. Your
weakest weapon has been automatically upgraded one level." That text is not right: `level_up_sparkle_update` upgrades
the weapon in Ratchet's hand (`held_item`). With only the wrench in hand the green pickup stays there and waits.

![The Upgrader Crate in Holostar Studios](../assets/cut-content/upgrader-crate.webp)

![Ratchet breaks the Upgrader Crate](../assets/cut-content/upgrader-crate.gif)

*The crate at its own place in Holostar Studios.*

## Weapons and gadgets

These items have a row in the item table `weapon_table_l01`, but no vendor, mission or pickup was found that gives
them.

| Item | Class | What is left **(data)** |
|---|---|---|
| 0x0A | 192 | the Bomb Glove of the older games. No name, 40 ammo. The model is in all 34 story levels and the code is complete (`bomb_launcher_update`, `bomb_update`) |
| 0x0C | 2653, 3757 | probably the Sheepinator as a story weapon (assumed). No model. Unused names go up to "Black Sheepinator". The multiplayer game kept a weapon that turns players into animals (`morph_ray_update`) |
| 0x0D | 173 | Gravity Boots. The model is in all 34 story levels, no update function |
| 0x08 | 2412 | Levitator. No model, but some code still asks for its class |
| 0x0F | 2309 | Glider. No model, but some code still asks for its class |
| 0x1B | 3027 | no name, the row only |
| 0x1C | 2675 | a second row for the Grindboots, with a model |

Two of them were given to Ratchet **(tried)**:

- **0x0A** is the Bomb Glove. It works fully: it throws bombs that explode, and it uses its 40 ammo. Its icon is a
  plain bolt with an "R".
- **0x0D**, the Gravity Boots, can be worn. They do nothing.

![Ratchet with the Bomb Glove and the Gravity Boots on Veldin](../assets/cut-content/bomb-glove.webp)

![Ratchet throws bombs with the Bomb Glove](../assets/cut-content/bomb-glove.gif)

*The Bomb Glove and the Gravity Boots on Veldin.*

Text only **(data)**:

| Name | What the text says |
|---|---|
| Bullhorn | gives orders to troopers: attack, wait, follow. Some enemies give up when they hear it |
| Hydrogen Gun | has a "you got it" text. Probably the Hydrogenator that old museum texts describe, a tool that blows things up like a balloon (assumed) |
| Quantum Rifle, Rocket RPG, Mini-mech | "you got it" texts |
| Tresspasser 2, Omnipack | the name only |
| Tetra Damage, Quantum Shield | two power-ups |
| Mega, Giga and Omega RYNOCIRATOR | names for more levels of the RY3NO. Its rows end at level 5 |

## Vehicles

- **The tank.** `vehicle_type3_update` (class 4223) is a complete multiplayer vehicle: driving, turning the gun,
  firing and damage. Its model is in all 15 multiplayer levels, but no level places it and no code makes one
  **(data)**. A help text tells of a slow, heavy vehicle for a crew of four. Another text calls a vehicle "APC".
  Made with a debugger in a local match on Bakisi Isles, it works **(tried)**: the "Drive" prompt shows, Ratchet gets
  in, it hovers over the ground, and its gun shoots. It shows a counter of 5 shots and has its own icon.
- **The story tank.** One museum text tells of an early tank that Ratchet could drive around the levels. The
  teleporter to the "Tank Room" is still in the museum's code **(data)**.
- **The walker.** Two texts say that a team that holds every node of the map gets a Walker robot **(data)**. The
  museum shows it and says that it was too complex.

![The cut tank on Bakisi Isles](../assets/cut-content/multiplayer-tank.webp)

![Driving the cut tank and shooting](../assets/cut-content/multiplayer-tank.gif)

*The tank in a match on Bakisi Isles.*

![The blue walker in the museum](../assets/cut-content/walker-blue.webp)

![The blue walker moves](../assets/cut-content/walker-blue.gif)

![The grey walker in the museum](../assets/cut-content/walker-grey.webp)

*The two walkers of the museum (classes 6410 and 6412).*

## Levels

- **Two vid-comics.** Level 30 is [the first vid-comic that was made](levels/30_vidcomic_unnamed.md), and level 36 is
  [the uncut vid-comic 1](levels/36_vidcomic_1_special_edition.md) with Captain Blackstar as its boss. Only a terminal
  in the museum starts them (`museum_choice_terminal_update`). Both can be played **(tried)**.
- **Gaps in the numbers.** There are no levels 15, 25, 37 and 38. Level 38 still has a sound file, but it is used: it
  holds the 14 songs of the multiplayer game, 4 of them from the second game **(data)**.

![Qwark in the unnamed vid-comic](../assets/cut-content/vidcomic-unnamed.webp)

![The unnamed vid-comic](../assets/cut-content/vidcomic-unnamed.gif)

*Level 30, the first vid-comic that was made.*

![Captain Blackstar, the cut boss of vid-comic 1](../assets/cut-content/captain-blackstar.webp)

![The fight with Captain Blackstar](../assets/cut-content/captain-blackstar.gif)

*Level 36, the fight with Captain Blackstar.*

## Scenes and videos

- **An unfinished ending film.** Video 23 is an early version of the film at the end of the game (video 22), the
  premiere of the Secret Agent Clank movie. It is 85 seconds long. The stage and the seats are plain grey, and the snow
  and the trees are plain blue. The characters are already animated. It has subtitles in English only, and it
  ends when Clank and the monkey stand in the snow. No code or menu was found that plays it. It is on the PAL and USA
  discs, and gone from the Japanese and Korean ones **(data)**.
- **Films that are gone.** The Movies menu has 25 rows, and two numbers are missing in it, 11 and 24. Their names are
  still in the texts: "Back to Bogon" and "Qwark's Back!". A third unused name is "Meet the Galactic Rangers". The video
  numbers 6, 7, 17, 20 and 24 to 27 are empty on all four discs. Video 7 still has a place in the scene list of Veldin,
  and video 17 in the list of Aquatos **(data)**.
- **A scene on Marcadia.** Scene 138, the fifth of level 4, is on the disc with its sound. It is in the level's list,
  but no trigger asks for it, and neither does the C **(data)**.

## Pictures

Three menu pictures are notes that the artists left for themselves. Nothing shows them **(data)**:

| Where | What is in the picture |
|---|---|
| mission picture 37 | "We need a 256x256 texture here Clank...", with Ratchet, Clank and the word "PLACEHOLDER" |
| mission picture 15 | "Shot of the opening view of the gauntlet." in white on black |
| movie picture 24 | "18 I'm thinking with sand.", written by hand. It is the picture of "Qwark's Back!" |

- The picture of "Back to Bogon" is finished: Ratchet and Clank talk on a grey platform in a city.
- Seven more mission pictures have no mission: a base with a red beam, a tower in the rocks, a room with a
  round pool, a dark ship, a soldier in front of a big glass tube, a second Courtney Gears and a second Qwark comic.
- One of the HUD icons is a chicken in a "forbidden" sign, and another is a page of small green debug letters. If
  something still draws them was not checked.

The Cutting Room Floor [has more](https://tcrf.net/Ratchet_&_Clank:_Up_Your_Arsenal), with images: a Turboslider texture
in Florana, a hidden moon, and HelpDesk icons of Skidd and Skrunch. These were not checked here.

## Sounds

The Ratchet & Clank Wiki has a
[list of unused dialogue](https://ratchetandclank.fandom.com/wiki/Ratchet_%26_Clank_Wiki:Bulletin_board/Up_Your_Arsenal_unused_dialogue),
also from the older builds.

**Help lines that were recorded, and whose text nothing asks for (data):**

| Text | About |
|---|---|
| 0x82D | the Mapper |
| 0xA1E | Qwark must be in his cage before the meeting on the bridge |
| 0xB8E | a double tap switches between the last two items |
| 0xB95 | the Double Jump upgrade that was put into Clank |
| 0xC95 | a teleporter is jammed: clear the enemies from the pad |
| 0xCD9 | strafing |
| 0xCE5 | SELECT shows the controls of the Turboslider |
| 0xCE7 | SELECT shows the controls of the APC, probably the [tank](#vehicles) (assumed) |
| 0xCE8, 0xCE9, 0xCEA | the team with every node gets a Walker robot, and one line for each side when it comes |
| 0x1047 | the Hyper-Strike |
| 0x1065 | the Tetra Damage booster makes the weapons four times as strong |
| 0x106F | the virtual reality training room |
| 0x15D2 | four power generators and a warp point |

So the Turboslider, the tank and the Walker were cut late, after their lines were recorded (assumed). The lines of
0xCE7, 0xCE9 and 0xCEA were matched by their order in the sound file **(assumed)**.

**Music (data):**

- Every whole song of the story levels is asked for by something. Only six short bridges between two parts of a song are
  not: two on level 5, two on level 19, and one each on levels 13 and 14. One of level 19 is from the first game.
- 12 multiplayer maps have an own song that never plays, because matches take their songs from the shared set of
  level 38. Levels 41, 49 and 51 have the glider song of the second game. Levels 40, 42, 43, 46, 47, 48, 50, 52 and 53
  have one that is also in the file of Marcadia.

**Voice lines (data):** in every level file, each group of lines belongs to a placed object. If the object really
says all of them was not checked.

## The Sly 2 demo

This is not cut, but hidden: the PAL and USA discs hold a playable demo of Sly 2: Band of Thieves, in the folder `SLY2`.

- **How to start it:** hold L1, L2, R1 and R2 together on the title screen (`frontend_run_boot`). The game writes
  "Congratulations! You have accessed the Sly 2 demo." (text 0x1700), waits 150 frames and starts `SLY2.ELF` with
  `front_end_exec_program`. There is no way back but a reset (assumed).
- **What is in it:** the museum break-in in Cairo **(tried)**. After it come four jobs in Paris, says the
  [Sly Cooper Wiki](https://slycooper.wiki.gg/wiki/Band_of_Thieves/Demos).
- **Files:** `SLY2.ELF` is 2.5 MB, and `SLY2.WAL` with the data is 206 MB on the PAL disc and 147 MB on the USA disc.
  The PAL one lets the player pick a language **(data)**.
- **Japan and Korea:** the demo is gone and the folder `SLY2` is empty **(data)**. The Japanese disc has another
  advert in its place: video 32, a 30 second film for the game "Kizna".

![Sly in the museum in the Sly 2 demo](../assets/cut-content/sly2-demo.webp)

*The museum in the Sly 2 demo of the PAL disc, in PCSX2. The emulator showed it too dark, so it was made brighter.*

## The Shortcuts menu

A menu to start a part of the game directly. Its code is there (`replay_menu_refresh_unlocks`,
`replay_menu_activate_row`, `replay_entry_available`), but no screen opens it. `replay_menu_rows` has ten rows:
Marcadia, Annihilation Nation, Tyhrranosis, Blackwater City, Aridia, Metropolis, the Aquatos sewers, the Aquatos deep
sea hideout, the Insomniac Museum, and the battle with the Terror of Talos **(data)**.

The code knows ten more that have no row: Secret Agent Clank, the Leviathan, Veldin City, the Veldin battlefield, Qwark
on Florana, the attack on the Phoenix, Momma Tyhrranoid, Klunk and Courtney Gears **(data)**. The texts also have
"Robot Base Battlefield" and "Sandshark Battlefield".

## Functions that nothing calls

About 940 functions are dead. Most are small helpers and library code. The interesting ones:

| Function | What it is |
|---|---|
| `armed_walker_update` | an enemy for Zeldrin (level 10) that walks and carries a gun. It is complete: it aims, shoots, takes hits and falls back. Its gun is class 5649, which the level does not load **(data)** |
| `replay_menu_activate_row` | the [Shortcuts menu](#the-shortcuts-menu) |
| `font_draw_string_gradient` | draws text with a colour that changes from top to bottom |
| `level_display_name_format` | writes the name of a level |
| `sky_build_gif_textured`, `sky_build_gif_gouraud` | an older way to draw the sky (assumed) |

## Cheats

The menu has seven rows (`cheats_menu_rows`). The texts have more names **(data)**: Big Head Mode, R and C Jukebox,
Ratchet Goes Topless, Ape Escape Mode, Enter the Ninja, Jak Needs a Shave Mode, Robot Mode, Tickle Me Ratchet,
Tyhrranoid Mode, Blarg Mode, Frosty Mode.

## Skill points

The game has 30. These are in the texts and not in the list **(data)**:

- a time to beat in each of the two Turboslider races
- destroy 15 floating ice chunks
- destroy the healing chamber of Dr. Nefarious
- one about Qwark's fan club
- kill 20 enemies on the ground with the Hovership
- make all weather generators snow
- raise the nanotech to 200

## Menus and dialogue

All of this is text only **(data)**:

- "Use temporary thingy", "REMOVED!" and the names of two modes, a laser sword and "Hunter Hide n' Seek"
- **missions** that are not in the mission list of any of the four discs: "Explore the wild area" (0xB60), taken over by
  "Ape-like creatures", probably on Daxx; "Take the dropship to Tyhrranosis" (0xD42); and one to destroy Wall Walker
  turrets, whose name is still `ms_16_destroyTurrets_label` (0xD7E)
- **Monsterpedia**, a list of the enemies with toughness, health, armor, damage, size and home planet, and with poses
- a screen with the player's statistics
- a menu of extra games, with joke titles such as "Clash of the Ghost Ninja Pirate Robots"
- a conversation with the Tyhrra-Guise, in which Ratchet asks a guard to let him in for the doctor's birthday
- the menu of a demo: go to Marcadia, play a vid-comic, battle in Hoven Gorge
- many texts of the older games, such as ship upgrades, Raritanium, hoverbike races and platinum weapons (assumed)
- placeholders: 16 texts have the word "placeholder" in them

## Objects with code that no level uses

A level loads each of these classes and has its code, but no story level places one, and its class number was not
found in the code that makes mobys. A class number that the code works out, or a scene, could still make one, so
"unused" is **(assumed)**.

| Class | Function | Levels **(data)** |
|---|---|---|
| 2401 | `gadgebot_liftable_update` | 19, 23, 27 |
| 2538 | `elevator_update` | 32, 34, 35 |
| 4945 | `platform_rider_update_vidcomic_unnamed` | 30 |
| 5547 | `trailed_projectile_update` | 24 |
| 5658 | `koros_six_glow_update` | 14 |
| 5696 | `vidcomic_trail_shot_update` | 32, 34, 35 |
| 6217 | `campaign_ember_shot_update` | 1 |
| 6231 | `arc_burst_update` | 5, 7, 14, 16 |
| 6582 | `vidcomic_falling_bomb_update` | 35, 36 |
| 7643 | `glow_collectible_update` | all 34 story levels |
| 7861 | `sprite_jet_update` | 10 |

## Debug menus

### A hidden level select

It still works in the final game **(tried)**. On the title screen, or on the logos before it, hold L3 and R3 and press
R1, L1, L2, R2, one after the other. The name of a level shows at the top left. R1 goes to the next one and L1 goes
back. There are four: Florana, Outer Space, Marcadia and Station Q9 (levels 2, 3, 4 and 7).

There is no button to start the level. When the title screen ends, the game goes to the level that is shown, but only if
it was visited before (`level_visited`). So it needs a loaded save. With a new game nothing changes **(tried)**, and
with a save it was not tried. The code is in `frontend_run_boot`, with `boot_level_select_code` and
`boot_level_select_entries`. The buttons and the four levels are the same on all four retail discs **(data)**.

![The hidden level select on the title screen](../assets/cut-content/level-select.webp)

*"Florana" at the top left is the hidden level select.*

### The rest of the I-5 menu

The debug menu of the first game, the I-5 menu, is gone. Only the values that its rows could have are left
**(data)**, in all 51 level programs, `boot_elf` and `mp_core`:

- off, on
- normal, camera, cam+chr, volume
- off, bars, render, mobys, ties, shrubs, cpu/gpu, occl
- off, freeze, active
- normal, split 2, split 3, split 4, small
- ntsc, prog, pal
- names for the time that each part of a frame takes, such as "tfrag draw" and "hero update"

The names of its rows are not on the disc, and no code that points at these lists was found in level 1. So it cannot
be opened, and to bring it back the menu itself would have to be written again.

The [Shortcuts menu](#the-shortcuts-menu) and the `tweak_menu_update` of the museum are two more menus of this kind.

## Debug code

Each of these waits for a word that is 0, and no C was found that sets it.

| Function | What it draws | Word |
|---|---|---|
| `nav_debug_draw_update` | the paths, nodes and links of the navigation network | `nav_debug_draw_paths_enabled` and two more |
| `launcher_aim_debug_draw` | the aim of a launcher, level 19 | `launcher_show_aim_debug` |
| `holostar_boss_debug_lines_draw` | lines for the boss, level 23 | `holostar_boss_debug_draw` |

`tweak_menu_update` is a menu to change values while the game runs. The final game uses it in the museum.

## What the museum says was cut

The [museum](levels/24_insomniac_museum.md) shows some cut things and tells why they were cut. The texts are in
`museum_info_description_ids`. In short **(data)**:

| Exhibit | Why it was cut or changed |
|---|---|
| the first vid-comic level (level 30) | the ideas did not work |
| Captain Blackstar, the first boss of vid-comic 1 (level 36) | too complex |
| Qwark's first mask on Florana | too silly |
| Hound of Doom, a robot dog as a weapon | made for RAC2 |
| the multiplayer walker | too complex |
| enemies for the ape area of Daxx | too complex |
| a swarm enemy for Daxx | the fireflies that took its place had fewer bugs |
| the Turboslider races | no time |
| an early Turboslider with jets | wheels feel better on jumps |
| an early sandshark for the first game | not the look they wanted |
| an early Hovership | no reason given |

![The early Turboslider with jets](../assets/cut-content/turboslider-early.webp)

*The early Turboslider (class 7520).*

![The early Hovership](../assets/cut-content/hovership-early.webp)

*The early Hovership (class 6799).*

![Two Hounds of Doom, one without textures](../assets/cut-content/hounds-of-doom.webp)

*The Hound of Doom, with and without textures (classes 7947 and 7946).*

![An enemy for the ape area of Daxx](../assets/cut-content/daxx-ape.webp)

*An enemy for the ape area of Daxx (class 5646).*

![A swarm enemy for Daxx](../assets/cut-content/daxx-swarmer.webp)

*The swarm enemy for Daxx (class 5731).*

![The early sandshark](../assets/cut-content/sandshark-early.webp)

*The early sandshark (class 5697).*

![The first mask of Qwark](../assets/cut-content/qwark-mask.webp)

*Qwark's first mask (class 7108). Florana still loads another one, class 7296, and never places it **(data)**.*

Older museum texts that nothing uses tell of more exhibits **(data)**: an early Hacker, a laser sword in place of the
wrench, a dance game, enemies that play hide and seek, a music jukebox and a gallery of concept art.

## The other releases

The [four retail discs](../build/versions.md) were compared **(data)**. Nothing cut from PAL is alive on another one.

| Release | What differs from PAL |
|---|---|
| USA, `SCUS-97353` | the same objects in every level and the same cut texts. Only words differ: vid-comic 1 is "Pirate Booty!", PAL has "Booty is in the Eye of the Beholder" |
| Korea, `SCKA-200.37` | four more multiplayer skins: Sumo, Ninja, Santa and Ape. 18 breakable props are gone from Tyhrranosis (class 7371, `breakable_prop_large_update`). No Sly 2 demo |
| Japan, `SCPS-150.84` | the same as Korea. Also no online game |

- **Four skins that PAL lost.** PAL still has the names and the descriptions of Sumo, Ninja, Santa and Ape, but only 10
  skins. The Asian discs have 14: see [the Asian discs](../research/asian-discs.md).
- **The split-screen maps.** Levels 54 (Metropolis) and 55 (Blackwater City) are on all four discs, PAL too.

### Older builds

These are known, but were not searched here. The list is from Hidden Palace, and [our beta](beta-disc.md).

| Build | What others found in it |
|---|---|
| [2004-05-26](https://hiddenpalace.org/Ratchet_%26_Clank:_Up_Your_Arsenal_(May_26,_2004_prototype)) | the [most differences](https://tcrf.net/Proto:Ratchet_%26_Clank:_Up_Your_Arsenal/May_26,_2004_build/Differences_by_level): five early armors, the Bomb Glove, Plasma Storm and Qwack-O-Ray, a Levitator that works, and Qwark with four guns. It has the whole [debug menu](https://tcrf.net/Proto:Ratchet_%26_Clank:_Up_Your_Arsenal/May_26,_2004_build/Debug_Mode): press up, down, up, down, left, right, left, right, square. One of its rows is "Space Combat", which does nothing |
| [2004-06-20](https://hiddenpalace.org/Ratchet_%26_Clank:_Up_Your_Arsenal_(Jun_20,_2004_prototype)), [2004-06-23](https://hiddenpalace.org/Ratchet_%26_Clank:_Up_Your_Arsenal_(Jun_23,_2004_prototype)), [2004-06-29](https://hiddenpalace.org/Ratchet_%26_Clank:_Up_Your_Arsenal_(Jun_29,_2004_prototype)) | the one of June 23 is a demo |
| 2004-07-12, PAL | [our beta](beta-disc.md). Its levels were not unpacked yet |
| [2004-08-11](https://hiddenpalace.org/Ratchet_%26_Clank:_Up_Your_Arsenal_(Aug_11,_2004_prototype)) | two builds of the same day |
| [2004-09-13](https://hiddenpalace.org/Ratchet_%26_Clank:_Up_Your_Arsenal_(Sep_13,_2004_prototype)), PAL | has the Shortcuts menu |
| USA public beta 1.0 | the online test |

## Reported by others

[The Cutting Room Floor](https://tcrf.net/Ratchet_&_Clank:_Up_Your_Arsenal) lists more. Checked on the PAL disc
**(data)**:

- **Gravity Bomb pickup under Bakisi Isles:** true. Class 6300 is at (294, 291, 200), below the one that the player
  gets, class 6301.
- **A taxi driver on Zeldrin:** not in the placed objects. The site says that it is in a scene file. The taxi office,
  said to be at (0, 0, 0), is not a placed object or tie there either.
- **An enemy that drops Ameboids in vid-comic 2, out of view:** three such objects (classes 5983 and 5984) are placed
  far from the path of level 33, at (114, -194, 83).
- **A hidden room in the museum:** an object of class 2489 with moving lights is placed there, at (137, 245, 23),
  below the museum. It is probably its jump pad (assumed).
- **Florana garage:** the room of the race has crates and one bolt multiplier crate, at (540, 583, 316).
- **An unused boss song:** not quite. Level 31 has a song named `rc3_l31_boss`. One music trigger asks for it, right
  before the room of the boss, so it can be heard for a moment. The fight itself has the song of level 36.

Not checked: HelpDesk icons, the Plasma Whip placeholder, and a hidden moon texture.
