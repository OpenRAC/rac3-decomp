# Code index: save

Every file with functions of this system, with one line about the main function of each. How the system works is in
[saves.md](../saves.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/save/`

| File | Functions | What it has |
|---|---:|---|
| `acquire_entity_slot.c` | 10 | Claims one of the two shared entity slots for the moby's class, reusing one the class already holds (out is then 1). |
| `fill_save_slot_info.c` | 4 | Fills the menu's summary of one save entry (slot, entry) from the save image at src: a damaged flag from the section checksum, four values and an 8-byte time stamp. |
| `gravity_slot_alloc.c` | 1 | Claims a free one of 128 gravity slots for owner, stores the three factors and the up direction at pos (or at the owner's position), and returns its index, or -1 if all are in use. |
| `memcard_icon_draw_mp.c` | 3 | Draws the spinning icon in the corner for memory card activity and manages the prompts around it: opens a memory card dialog when the card state calls for one, and keeps the icon up for 25 frames after the card stops being busy. |
| `memcard_l39_update.c` | 2 | Runs the current step of the memory card: checks, formats, loads, saves and shows what happened. |
| `mp_card_dialog_draw.c` | 2 | Draws the memory card dialog for the current state: a message and up to two button prompts. |
| `mp_card_dialog_update.c` | 2 | Runs the memory card dialog: sets it up, then draws it, accepting button presses after 30 frames. |
| `mp_request_slot_claim.c` | 2 | Asks for request slot idx. |
| `mp_request_slot_hold.c` | 1 | Looks up the slot number of local hero `hero_index` (word +0x2544 of the record) and sets that entry of `mp_request_slots` to type 5 with `value`. |
| `mp_source_to_stat_slot.c` | 2 | Maps a damage source code to its statistics slot, 0 to 8; -1 if unknown. |
| `rift_slot_add.c` | 5 | Records a rift in the first free of the six open-rift slots; does nothing when all are taken. |
| `save_card_create_in_slot_0.c` | 2 | Asks the save system to create the save data in slot 0, restarting the save screen afterwards, and sets D_L01_001D8390. |
| `save_card_names_init.c` | 1 | Builds the memory card save folder name from the game's serial string starting at info+8, turning region letter 'P' into 'I', and copies it into each of the save file paths. |
| `save_card_state_check.c` | 19 | Save screen state 4: cancels any queued card job and goes on to check the card (state 6). |
| `save_card_state_load_wait.c` | 1 | Waits for the load to finish (save screen state 23): goes to the load failed message (22) on an error, otherwise to state 2. |
| `save_card_state_reset.c` | 3 | Save screen state 0: clears the card's last info result and goes to state 4. |
| `save_card_state_save_wait.c` | 1 | Waits for the save to finish (probably save screen state 25): goes to the save failed message (24) on an error, otherwise to state 1, and runs the after-save callback once. |
| `save_card_state_warn_no_save.c` | 4 | Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes back to the no-save state. |
| `save_card_state_warn_unformatted.c` | 1 | Save screen state 26, warning about an unformatted card: either answer (flags 0x2020) goes back to the unformatted state. |
| `save_l39_card_state_no_room.c` | 1 | Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. |
| `save_l39_screen_update.c` | 1 | Runs the level's save screen once per frame: notes card trouble, moves to the failure states when a save or load has failed, calls the current state's handler and counts the frames spent in that state. |
| `save_request_load.c` | 1 | Requests a load from a slot: stores the two load callbacks, sets the load flag (4) and clears the save, message and overwrite flags. |
| `save_request_recheck.c` | 1 | Flags a re-check of the card (0x800) and clears the card word. |
| `save_screen_callback_2_then_step_4.c` | 1 | Runs the one-shot callback at `save_screen_one_shot_callback_2`, if any, and clears it; then sets `save_card_step_veldin` to 4 unless bit 0x40 of `save_screen_flags_veldin` is set. |
| `save_screen_callback_then_step_4.c` | 2 | Runs the one-shot callback at `save_screen_one_shot_callback`, if any, and clears it; then sets `save_card_step_veldin` to 4 unless bit 0x40 of `save_screen_flags_veldin` is set. |
| `save_screen_flags_set_2000.c` | 2 | Writes `save_screen_flags_veldin` with bit 0x2000 added to `save_screen_flags`. |
| `save_screen_is_step_3.c` | 1 | Returns whether `save_card_step_veldin` is 3. |
| `save_screen_set_flag_20.c` | 1 | Writes `save_screen_flags_veldin` with bit 0x20 added to `save_screen_flags`. |
| `save_screen_set_step_4_copy.c` | 1 | from rac2-decomp's func_002988F0, renamed (constants adapted) |
| `save_screen_set_step_6_copy.c` | 2 | Sets `save_card_step` to 6 and resets the two fields of `memory_card_state` to -1. |
| `save_sequence_update.c` | 2 | Steps a sequence held in `save_sequence_step`, one step per call: step 0 asks for a save to slot 0 and, like step 1, requests a change to screen 4; step 2 clears D_L01_001D81F0. |
| `save_slot_screen.c` | 1 | Returns the save slot screen's record, setting up its callbacks on the first call. |
| `slot_machine_explode.c` | 1 | Effects of the slot machine breaking: a sound and debris, and when the explode flag is set also a damaging blast and an explosion. |
| `slot_machine_init.c` | 1 | Sets up the slot machine: copies the five base prize weights into the working table, picks a random color-pulse speed and remembers the moby's color. |
| `slot_machine_pay_out.c` | 1 | Pays out the slot machine's prize: 0 gives nothing, 1 a small shower of bolts, 2 the jackpot (25000 bolts and a skill point the first time, 1500 afterwards), 3 marks the machine to blow up and 4 drops ammo. |
| `slot_machine_pick_prize.c` | 1 | Picks the prize (0 to 4) for this spin by weighted random choice, then moves the working weights so the prize just drawn becomes less likely and the others drift back to their base values. |
| `slot_machine_set_reel_targets.c` | 1 | Turns the chosen prize into a final symbol for each of the three reels (all matching for a win, never all matching for a loss) and sets each reel's target angle a few whole turns plus that symbol ahead. |
| `slot_machine_update.c` | 1 | Update of what is probably a slot machine. |
| `slot_value_is_positive.c` | 1 | Tells whether the float that the pointer at index a1 (0x230-byte records) points to is above 0. @param a0 the base. @param a1 the index. |
| `transport_passenger_slot.c` | 20 | Writes the position and yaw of passenger slot idx of the transport, from one of two offset tables, relative to the transport or to its set cuboid in the alternate chunk. |
| `unit_team_slot_word.c` | 1 | Reads word 0x22 of a table row chosen by the unit's pVar from the table at `team_code_table`[0]. |
| `update_nanotech_ball_slot_offsets.c` | 1 | Turns each of the eight shared nanotech orb offsets a step about its own axis and resets its length to the orb radius. |

## `src/boot_elf/text/save/`

| File | Functions | What it has |
|---|---:|---|
| `card_load_done.c` | 2 | Card prompt callback that carries on without the save operation: then either calls `request_level_1` or requests screen 6 with `level_current` as argument. |
| `card_request_write.c` | 2 | Starts a save: reads and converts the clock, packs the game state into `save_data` and queues memory card operation 0x13 for `slot` unless one is already queued. |
| `card_screen_load.c` | 5 | Front-end task 3: starts the card prompt with `card_load_from_slot_0` and `card_load_done` as its two callbacks, requests screen 4, then finishes. |
| `card_screen_recheck.c` | 1 | Front-end task 4: flags a re-check of the memory card and sets `save_card_is_load`, requests screen 4, then finishes on the next frame. |
| `card_screen_save.c` | 4 | Front-end task 2: starts the memory card check with `card_save_to_slot_0` (save) as its callback, requests screen 4, then finishes. |
| `memcard_build_save_paths.c` | 2 | Builds the memory card paths for this disc from the boot path at boot_info+8: the save directory name takes its region letter and product number from the executable's file name, and is then copied to the front of each file path inside it. |
| `memcard_prompt_draw.c` | 1 | Draws the memory card prompt for the current state `save_card_step`: the message centered on screen and up to two button hints below it. |
| `memcard_prompt_input.c` | 1 | Handles button presses for the memory card prompt according to its state `save_card_step`: cross (0x40), triangle (0x10) or circle (0x20) sets request bits in `save_screen_flags`, moves to the next task step or calls `request_level_1`. |
| `memcard_request_load.c` | 1 | Asks the memory card state machine to load the given save file from the first card: stores the number as that card's selected save and queues request 13 unless another request is already pending. |
| `memcard_request_save.c` | 1 | Packs the current game into save_buffer and queues a full save of it (request 0x13) to the selected save file. |
| `memcard_update.c` | 1 | Per-frame update of the memory card worker. |
| `save_block_unpack.c` | 1 | Unpacks a saved data block into the destinations listed in table (ended by a null destination): each chunk is matched to a row by its id and copied to the row's buffer plus index times the row size. |
| `save_card_answer_no.c` | 5 | Sets bit 5 of the flags `save_screen_flags`, probably the memory card menu's request to leave the current screen. |
| `save_card_run_state.c` | 24 | Runs the save screen once per frame: notes card trouble, moves to the failure states when a save or load has failed, calls the current state's handler and counts the frames spent in that state. |
| `save_card_state_format_failed.c` | 2 | Save screen state 19, format failed message: returns to state 4 once the message is dismissed. |
| `save_card_state_load_failed.c` | 1 | Save screen state 22, load failed message: runs the after-load callback once and returns to state 4 when the message is dismissed. |
| `save_card_state_loading.c` | 1 | Save screen state 23: clears the load request and, once the card is free, shows the load failure message if the load hit an error. |
| `save_card_state_no_room.c` | 1 | Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. |
| `save_card_state_save_failed.c` | 1 | Save screen state 24, save failed message: returns to state 4 once the message is dismissed. |
| `save_card_state_saving.c` | 12 | Save screen state 25: waits for the save to finish, then shows the failure message or returns to state 1, and runs the after-save callback once. |
| `save_card_take_trouble_flag.c` | 1 | Returns the card trouble flag and clears it. |
| `save_load_done_in_game.c` | 2 | Finishes a load in one flow (the screen probably opened from the pause menu): on a card error restores the old data; otherwise applies the settings and travels to the loaded level, or starts a new game if the data is that of a fresh one. |
| `save_restore_backup.c` | 5 | If the memory card error flag is set, restores the game data from the backup taken when the screen opened. |
| `save_screen_alloc_buffers.c` | 2 | Takes work buffers from the pool for the save screen, aligned to 16 bytes. |
| `save_screen_build_frame.c` | 1 | Builds the save screen's frame with the title for its mode and two footer texts. |
| `save_screen_build_rows.c` | 1 | Builds the four save slot rows (name, date, play time, bolts, picture, panels and counter) and the selection highlight. |
| `save_screen_draw_message.c` | 2 | Draws the message box for the current step of the memory card save screen (`save_card_step`): picks the body text and the confirm and cancel labels for that step and draws them in a box. |
| `save_screen_enter.c` | 2 | Enter callback of the save slot screen: gives each of the four preview players two buffers, builds the screen and sets its state to 0. |
| `save_screen_exit.c` | 3 | Exit callback of the save slot screen: releases its GUI slots, shuts down the four preview players, waits for disc work and returns the buffers to the pool. |
| `save_screen_get.c` | 1 | Returns the save slot screen object, constructing it with its callbacks on first use. |
| `save_screen_refresh_slots.c` | 1 | Refreshes the text and picture of all four save slots: location name, date, play time as hours and minutes, bolts and the counter. |
| `save_screen_start_card_work.c` | 3 | Starts the card work the save screen needs, chosen from `save_card_step` and the screen's mode, then sets the screen to state 2. |
| `save_screen_text_buffer.c` | 6 | Returns the text buffer for column i (0 to 3) of the save slot list, or 0 if i is out of range. |
| `save_screen_update.c` | 1 | Update callback of the save slot screen: runs the handler for its state (slot list, start card work, card dialog, return to list, close) and closes early if `save_screen_close_requested` asks for it. |
| `save_slot_action_new_game.c` | 7 | Slot action of mode 2: starts a card operation that writes a new game to the chosen slot. |
| `save_slot_actions_assign.c` | 1 | Marks all four save slots selectable and gives each the action for the screen's mode; in load mode an empty slot gets the sound-only action. |
| `save_slot_load_begin.c` | 1 | Run before loading a slot: saves the current game data into the buffer so it can be restored, records whether no game is under way, then requests the read of the chosen slot. |
| `update_boot_card_check.c` | 22 | Updates and draws the boot screen's memory card check, one step per frame: it waits for the card status, shows a warning for a missing or unsuitable card, and continues on a button press or after a time limit. |

## `src/frontbin/save/`

| File | Functions | What it has |
|---|---:|---|
| `save_data_build.c` | 1 | Initializes the memory card library. |
