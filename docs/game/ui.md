# Menus, HUD and text

## The GUI

Menus and most of the HUD are made of elements: containers, sprites, texts, text boxes and models. Each has a number, and
an element holds its place inside its parent. The code is written like C++ classes: an element has a table of functions
for "where am I", "draw" and "destroy", and for the type test that each access makes first.

- `gui_setup` starts it with its memory pools. There are contexts (pages) with a table of elements, 35 root slots and 16
  places for screens.
- `gui_create_from_table` builds many elements from a table of numbers, places and colours.
- `gui_page_update` runs the screens and then the elements; `gui_page_draw` draws them.

A **screen** is a record with functions: start, update, before drawing, after drawing, stop. A page runs one screen in each
place and can have the next one waiting. The pause menu, the weapon menu, the map, the help log, the save slots and the
small HUD boxes are all screens. Names in the code follow this: `weapon_menu_start`, `weapon_menu_update`.

## The HUD

`hud_update` runs the player's part. The parts show for a time and fade: `hud_health_show(300)` shows the health for 300
frames, `hud_bolts_show(150)` the bolts. L3 shows both. `hud_weapon_fill` draws the ammo and the experience of the gun.
There are 26 widgets for a player.

## Menus

| Menu | Functions |
|---|---|
| pause menu | `pause_menu_open`, `pause_menu_frame_update` |
| planet map | `galaxy_map_*`: the list of planets and the flight there |
| level map | `map_*`: `map_reveal_around` clears the fog round the hero |
| weapons, items, gadgets | `weapon_menu_*`, `items_screen_*`, `gadget_page_*` |
| quick select | `quick_select_*`: the ring in the game, and the page on which the player fills it |
| vendor | `vendor_*` |
| missions | `mission_screen_*` |
| save slots | `save_screen_*` ([saves.md](saves.md)) |
| camera options | `camera_options_*` |
| cheats and codes | `cheats_menu_*`, `code_entry_screen_update` |

The pause menu goes to a screen saver after 1,500 frames without a button (`pause_menu_idle_timed_out`, assumed).

## Help and messages

`help_queue_add` puts a message in a ring of nine, and `help_update` shows them one after the other: the box opens over 8
frames, stays 7 frames for each unit of its length, and closes over 8. Triangle skips it. A message with speech waits for
its line. Many levels have one unseen moby that watches cuboids and asks for the help of the level
(`veldin_events_update`, `florana_help_trigger_update`).

`message_show` shows one line for a time, without a queue.

## Text

A text is a number. `text_get` gives the string in the chosen language. Two fonts are loaded (`fonts_upload`), and the draw
functions take a place, a colour, a scale and a string. Bytes below 0x20 in a string are orders: a new line, a colour, a
button picture.

## The front end

The title screen and the main menu are in `frontbin`, and a copy in `boot_elf` for the first start: language, video mode,
loading a save, starting a game.

## Code

`src/levels/shared/ui/`, `src/levels/shared/text/`, `src/frontbin/ui/`; see [ui](code/ui.md) and [text](code/text.md).
