# Gameplay: modes, frames, missions

## Game modes

`game_mode_current` says what the program does now. `main_loop` has a branch for each mode:

| Mode | What runs |
|---|---|
| 0 | normal play: `gameplay_update`, or `split_screen_loop` with more than one view |
| 2 | a scene made with the game's own models: `scripted_scene_update` |
| 3 | the pause menu: `pause_menu_frame_update`. The first argument picks the page |
| 4 | a small screen over the game, such as the quick select or the save screen: `overlay_screen_draw_frame` |
| 5 | the vendor: `vendor_frame` and `vendor_render` |
| 6 | a flight or a departure: `ship_sequence_update` and `ship_sequence_draw` |
| 7 | a mode with a handler of its own: `game_mode_7_update`; the world stands still and the picture is dark |
| 8 | a weapon goes up a level: `weapon_upgrade_frame` |
| 9 | a screen of text: `text_screen_update` and `text_screen_draw` |
| 14 | normal play that draws only some layers |
| 1, 10 to 13, 15 to 19 | short steps between others, and the wait of a multiplayer level (17) |

Code never sets the mode itself. It asks with `game_mode_push`, which can keep the old mode on a stack to come back to,
and `game_mode_apply` makes the change at the end of the frame. A request is refused while another waits, when the hero is
dead, or when `game_mode_blocked_table` forbids the mode.

## One frame of normal play

`gameplay_update` does this, in this order:

1. Opens a menu if a button asks for one and the hero may stop now: quick select (Triangle, held for two frames), pause
   menu (Start), map (Select). It does not while he is dead, held in a scene or on some vehicles.
2. Starts a flight if one was asked for.
3. Runs all mobys, then the emitters of sound, the hero, the particles and the camera ([tour.md](tour.md)).
4. Runs sound and lights, limits the bolts to 99,999,999, and updates HUD, GUI and help.

## Time

The PAL game runs 50 frames a second and the NTSC-U game 60. Times in the code are counts of frames. Many values were
written for 60 and are converted when they are used, so a comment says "in 60 Hz frames" where that is so. Where a value is
not converted, the PAL game behaves a little differently.

When a frame takes too long, `frame_end_paced` lets the game run at half the rate. `frame_load_ratio` is the part of a
frame that the work took; effects read it and spawn less when it is high.

## Progress

What the player has done is kept in bytes that go to the memory card ([saves.md](saves.md)):

- **Progress flags** belong to a level. `progress_flag_set` sets one, and many mobys have the number of a flag in their
  pvars: "only be here when this flag is set".
- **Story flags** (`story_flags`) belong to the whole game.
- `level_visited` says which levels were entered. The first visit often plays a scene.
- `item_owned` says which items the player has.

A checkpoint (`checkpoint_save`) keeps the place and the settings of the hero, the camera and the level. After a death
`level_restart` loads the level again and goes back to it.

## Missions

A mission of a story level is a goal with a text and a flag. The Ranger missions have a system of their own:

| Part | What it does |
|---|---|
| `mission_controller_update` | waits for the hero in its area, shows the list of missions, starts the chosen one and runs it |
| `challenge_terminal_update` | a terminal that leads into a challenge, with its question, loading and fades |
| `challenge_round_update` | one round: every five frames it tests the conditions to win, then those to lose |
| `enemy_spawner_update` | brings the enemies, in waves, and counts the kills |
| `inactive_controller_update` | a part that waits for its turn |
| `mission_result_update` | pays bolts and items, shows the result and leaves |
| `mission_complete` | sets the flag, raises the completion byte and saves a checkpoint |

`mission_voice_queue_update` plays the lines of speech that belong to a mission, up to 16 waiting at a time.

## Skill points, trophies and other counts

Skill points are given where the deed is done: for example `mecha_tyhrranoid_die` and `tyhrranoid_die` count certain
kills on levels 4, 12 and 18. `death_list_update` and the kill count table keep which enemies of a level stay dead.

## Code

The files are in `src/levels/shared/gameplay/`. Its folders `pickups` and `vidcomic` hold pickups and crates, and the
objects of the vid-comics; `navigation` has paths and the way-finding of units. See the
[index of the folder](code/gameplay.md).
