# Saves

## What a save holds

The game's lasting values are spread over many globals. A table lists where each block lies and how long it is.
`card_request_write` copies all blocks into one buffer with the date, and `save_block_unpack` puts them back after a load.
There are: items, ammo and experience, bolts, visited levels, flags of story and progress, skill points, options, the maps
that were seen, and how far the player got in arenas and vid-comics.

## The memory card worker

Reading a card takes many frames, so it runs as a machine of steps. `memcard_update` runs once a frame and does the next
step: find the card, look at its folder, open, read or write a part, close. Other code asks with `memcard_request_load` and
`memcard_request_save` and later looks at the result.

## The save screen

The screen that talks to the player is a second machine. `save_card_run_state` calls one function for each step
(`save_card_step`):

| Step | Function | What it is |
|---|---|---|
| 0 | `save_card_state_reset` | start |
| 4 | `save_card_state_check` | is there a card, and is it good? |
| 19 | `save_card_state_format_failed` | the card could not be formatted |
| 21 | `save_card_state_no_room` | not enough room |
| 22 | `save_card_state_load_failed` | loading failed |
| 23 | `save_card_state_loading` | loading |
| 24 | `save_card_state_save_failed` | saving failed |
| 25 | `save_card_state_saving` | saving |
| 26 | `save_card_state_warn_unformatted` | the card is not formatted |
| 27 | `save_card_state_warn_no_save` | the card has no save |

## Autosave and checkpoint

`autosave_request` asks for a save without the screen, and a turning icon shows it (`memory_card_icon_update`). A
checkpoint is not on the card: `checkpoint_save` keeps it in memory for the next death ([gameplay.md](gameplay.md#progress)).

## Multiplayer

The multiplayer programs have their own code for the card (`src/mp_core/card/`) with dialogs named `mp_card_*`. It also
keeps the profiles and the network settings.

## Code

`src/boot_elf/text/save/`, `src/levels/shared/save/`; see the [index](code/save.md).
