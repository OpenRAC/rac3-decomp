# Cheats and codes

The cheats of the pause menu, the button codes, and the passwords that start two hidden games.

Facts come from the C if there is no tag. **(data)** is read from the discs. How menus and screens work is in
[ui.md](ui.md).

## The cheats page

The page Special, Cheats of the pause menu (`cheats_menu_start`, `cheats_menu_update`) can always be opened, but each
row of `cheats_menu_rows` is locked until its `check` says yes. For six rows that is `has_skill_points`: the player
needs that many of the 30 skill points, and keeps them. A row turns a byte of `cheat_option_values` on or off, and two
rows turn on a second one.

| Skill points | Text (NTSC-U) (data) | Bytes | What it does |
|---|---|---|---|
| 5 | Big Head Heroes | 10, 8 | scale of Ratchet's head 1.57, not 0.875, and of Clank's 1.8 |
| 10 | Time Freeze | 12 | the camera turns around the hero while the quick select stops the game |
| 15 | Secret Agent Clank | 13 | another texture for Clank (`clank_texture_load`) |
| 20 | Big Head Enemies | 11, 9 | bigger heads for enemies, mostly 2.5, and for the actors of scenes |
| 25 | Ships to Ducks | 14 | ships that fly in groups become ducks of class 7486, 1.5 times as big |
| 30 | Mirror Universe | 15 | exchanges left and right in the picture and in the controls (`mirror_mode_apply`) |
| the code below | Wrench Replacement | 17 | puts a moby of class 7042 on the wrench (`wrench_blade_update`) |

The save keeps the 19 bytes, and the challenge mode keeps them too.

Two more bytes have code that still reads them, but no row and no other C turns them on. Byte 1 (`mirror_mode_enabled`)
exchanges left and right in the hero's animations and mirrors the models. With byte 2 the hero can take nanotech with
full health too, and each one makes him invincible for 500 frames. RAC2 has both as rows that it never shows,
"Left-handed Ratchet" and "Health gives invincibility at max".

## Button codes

| Where | Buttons | What it does | Function |
|---|---|---|---|
| first page of the pause menu | circle, square, circle, square, up, down, left, left | opens the row Wrench Replacement and turns it on. The same code again turns it off and locks the row | `pause_menu_check_cheat_code` |
| during a vid-comic | up, up, down, down, left, right, circle, square, square | changes Qwark's costume and back (class 7929, not 4963) | `vidcomic_check_costume_code` |

A wrong button starts the code again. In the pause menu only the d-pad, circle and square count. The codes are the same
on the NTSC-U and PAL discs (data). The discs of Japan and Korea have
[two more](../research/asian-discs.md#in-both-asian-versions).

## The password

Square in the vid-comic menu on the Starship Phoenix opens "Enter Password" (`code_entry_screen_update`). It has eight
places, each blank or a letter from A to Z, and Start checks them. The right word loads the
[Insomniac Museum](levels/24_insomniac_museum.md) and starts one of its hidden games there. Start leaves the game and
goes back to the ship.

| Password (`_` is a blank) | Game (data) | Discs |
|---|---|---|
| `_MEGHAN_` | "Pirate vs Ninja, FIGHT!": two fighters seen from the side (`side_fighter_update`, `pad_controlled_exhibit_update`) | NTSC-U and PAL |
| `YING_TZU` | "R and C Timebomb": up to four players drop bombs (`bomb_game_player1_update` and the others) | NTSC-U |

The PAL program still has the first six letters of the second word, `YING_T`, but does nothing after the test.
`code_entry_accepted` says which game starts, and `phoenix_story_scene_update` reads it: 1 for the fight, 2 for the
bombs. On PAL no C sets it to 2. In the museum, teleporters lead to the sets of both games (texts 0x16B6 and 0x16B7).
