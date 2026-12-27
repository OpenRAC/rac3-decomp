# Code index: network

Every file with functions of this system, with one line about the main function of each. How the system works is in
[network.md](../network.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/network/`

| File | Functions | What it has |
|---|---:|---|
| `ball_bot_spawner_net_create.c` | 1 | The Ball Bot spawner class's (0x19F6) network create callback: attaches the moby (moby_guber_attach with the message's index), then sets it up, keeping the pVar's +0x1C4/+0x1C8/+0x1CC/+0x1D0 values across a clear of +0x1A4.. (0x48 bytes) and a minimum of 0xFA in +0x1CC. @param create_msg the create message @return the moby, or 0. |
| `base_core_net_event.c` | 2 | Handles a base structure's guber events (the team base, health at pVar +0x30). |
| `crank_net_event.c` | 1 | Handles the crank's guber events. |
| `draw_match_loading_screen_mp.c` | 2 | Draws one frame of the match loading screen: the scrolling map, the four-part map preview, the panel lines, rules, caption, tip and weapon icons. |
| `droid_spawner_net_think.c` | 1 | The Shock Droid spawner's network think. |
| `front_end_rpc_init.c` | 2 | Binds the front end's RPC client to IOP server 0x11, retrying until the server answers, then calls its function 2. |
| `gatling_net_vars.c` | 1 | A net-sync callback: returns the turret's network block (pVar +0x220: target UID, event time, flags; 16 bytes) in *out_vars and its size in *out_size. @return 0. |
| `guber_event_exists.c` | 1 | Tells whether a guber has an event of the given kind queued (guber_event_find). @param a0 the guber. @param a1 the kind. |
| `guber_event_find.c` | 16 | Returns the first active event of the given type for the guber whose id is at key, or 0. |
| `guber_find.c` | 19 | Returns the guber with the given UID, or 0. |
| `guber_group_send.c` | 1 | Queues a type-3 network message for a group UID carrying a list of count member UIDs (ranger_bot_squad_send_create sends the five units it just made). @return the group UID, or -1 for a negative count or no message buffer. |
| `guber_owned_add.c` | 2 | Adds a guber to the owned records: takes a free record of its type, links it into the used list, copies the UID and runs its init; with `flag` set also runs the vtable entry at +8. |
| `guber_owned_find.c` | 1 | Returns the owned record of a guber UID, or 0: tries the pool entry at the UID's index, then the type's used list. |
| `guber_owned_pool_init_type0.c` | 8 | Initializes the owned-record pool of a guber type (called with 0): sets the pool base, empties the used list and chains every record, with this type's vtable, into the free list. |
| `guber_owned_pools_init.c` | 3 | Initializes the 8 owned-record pools, one per guber type. |
| `guber_owned_update_all.c` | 1 | Calls the per-frame function of every owned record in use, of all 8 types. |
| `guber_ref_notify_moby_mp.c` | 4 | Looks up the moby for the reference's object ID, takes the handler of its class interface and, if there is one, calls it with 1. |
| `guber_type5_entry_reset.c` | 1 | Resets an entry of the 0x48-byte table at `guber_pool_type5`: stores its own index, zeroes two words and sets +0x44 to -1. |
| `guber_type7_accept_event.c` | 1 | Decides whether a type-7 control event is current: one from a different client that is present changes the deciding client and is accepted, one from the same client only if its sequence byte is newer, allowing for wrap-around. |
| `guber_type7_channel_create.c` | 1 | Creates the special type-7 guber kept in `guber_type7_channel`, which carries the type-7 control events; it takes no part in elections. |
| `guber_type7_client_left.c` | 4 | Repairs type-7 control after client id leaves: its deciding role passes to another player's client, and on the deciding console a grant to or from the leaver is redone or cleared. |
| `guber_type7_dispatch_event.c` | 1 | Delivers a guber event to a type-7 guber: the special channel guber handles control events itself, any other passes it to its moby's class interface. |
| `guber_type7_elect_client.c` | 3 | Picks the client that decides a guber's controller: counts the players with a connected client and whose encrypted state is not 0x92, then takes the one at the UID's index modulo that count and returns its client index. |
| `guber_type7_gain_control.c` | 3 | Handles a control grant: if the event is current, records its sequence and, if not already holding it, makes this console the guber's owner. |
| `guber_type7_owned_here.c` | 1 | Tells whether this console owns a moby's guber. |
| `guber_type7_send_grant.c` | 4 | Sends a grant event (type 1) to client a1 with the guber's UID, the sequence number and the sender, and records the event's time on the guber. |
| `guber_type7_update.c` | 4 | Per-frame update of a type-7 guber: runs its timed class callback and hook, and on the deciding console picks which client should control it from player distances, sending grant, release or hand-over events. |
| `guber_unit_find_free_slot.c` | 1 | Finds the first free entry of the 50-entry unit table `unit_table` (the byte +0x31 is 0). @return the index, or -1. |
| `guber_unit_moby.c` | 1 | Returns the moby of a unit-table entry (struct GuberUnit +0x1C). @return the moby pointer. |
| `guber_unit_uid_of_moby.c` | 10 | Searches the 50-entry unit table (`unit_table`, struct GuberUnit) for an active entry (+0x31 is 1) attached to the moby. @param moby a moby address @return the unit's UID, or -1. |
| `match_enabled_player_count.c` | 1 | Counts the set bits of the match settings byte `mp_match_settings_l40` +0x199 (one bit per player slot). @return the number of enabled players. |
| `message_box_draw.c` | 2 | Dims the screen and draws a centered message box: the string with number r combined with string 0xCD5, over a rounded box sized from the measured text. |
| `message_box_draw_mp.c` | 2 | Draws a message box: its background, the corner and edge models around it and its lines of text. |
| `message_box_init_mp.c` | 1 | Initializes a message box: allocates its position, size and color blocks from the pool, sets up its two corner models and clears its text. |
| `message_box_layout_mp.c` | 1 | Places a message box at (x, y) and breaks its text into lines at bytes of value 1, recording the line count and widest line width. mode picks how width is measured (split screen scales it); a4 is stored, probably a display time. |
| `message_box_show_text_mp.c` | 1 | Copies a string into message box a1 and lays it out, centered and scaled for split screen. a3 is the duration, with -1 meaning 150. |
| `message_show_from_table.c` | 1 | Shows message i from a table of 38 text numbers: with flag set, through message_show for the default time; otherwise, when the entry is not 0, in message slot 0 (owner 15) for 150 frames. |
| `mp_auto_aim_search.c` | 1 | Finds what the hero is aiming at. |
| `mp_gameplay_update.c` | 1 | One frame of multiplayer gameplay: opens another game mode when a player asks for it, updates the local players and the network, drops the session if the network timer passes 1250, then updates mobys, particles, sound and the rest of the world. |
| `mp_heroes_visibility_update.c` | 4 | Updates, for every multiplayer hero, whether his body and held-item mobys are drawn (mode bit 0 of +0x34, probably "hidden"). |
| `mp_is_valid_target.c` | 17 | Returns 1 when the moby can be targeted by a shot from the given team: a live moby of class category 5 with a damage record whose byte +0xE is not 3, not of class 0x10AA or 0x1080. |
| `mp_kill_feed_add.c` | 4 | Adds a kill message for killer arg0 and victim arg1 with verb arg2, replacing the entry with the least time left. |
| `mp_l39_match_hud_update.c` | 1 | Updates the multiplayer match HUD for the game mode (settings +0x180): mode 1 shows the two team scores (probably Capture the Flag), mode 0 two team health bars that flash when the value changes (probably Siege), and other modes the player's score against a limit. |
| `mp_l39_match_update.c` | 1 | Runs one frame of the multiplayer match unless it is held (probably paused): waits for all expected players before starting, updates every local hero through its class vtable, then the other multiplayer systems (gubers among them), announces newly joined players and handles players who are no longer present. |
| `mp_match_controller_update.c` | 2 | On its first frame, takes the match time limit in milliseconds from the network settings (5 minute steps) or the match rules (minutes), -1 for none, and passes it on with its pvars, probably to set up the match clock; on later frames it runs `mp_l39_match_update`. |
| `mp_match_hud_close.c` | 2 | Closes the match HUD: clears its open flag and releases GUI slot 25. |
| `mp_match_hud_open.c` | 1 | Opens the match HUD screen: creates its elements, sets their positions, sizes, colors and texts, draws the node markers and links everything under the screen's groups. |
| `mp_match_hud_set_team_bars.c` | 1 | While the match HUD is open, stores the two teams' bar fractions and flash amounts for its update and shows the screen. |
| `mp_match_hud_update.c` | 2 | Per-frame update of the match HUD: lays out the elements, switches groups by player count and game state, colors the node markers for the viewing player's team, and updates the bars and the two scores. |
| `mp_match_settings_loop_empty.c` | 1 | Has no visible effect: runs an empty eight-step loop when match settings exist. |
| `mp_match_state_receive.c` | 1 | Handles a match message: 0x82 is the final state, which is copied in before the match is ended; 0x80 sets a byte in D_001A64A4; 0x81 is ignored; anything else is the current match state to adopt. |
| `mp_match_state_send.c` | 1 | Sends the current match state, including statistics and the eight team slot states, to peer arg0 (-1 for all). |
| `mp_match_timer_keep_alive.c` | 1 | Keeps the match timer on screen for the given number of frames. |
| `mp_match_timer_start.c` | 2 | Start callback of the match timer HUD: creates its frame, bars, clock sprite and time text, laid out differently for two players. |
| `mp_match_timer_stop.c` | 1 | Stop callback of the match timer HUD: clears its open flag and releases GUI slot 22. |
| `mp_morph_creature_update.c` | 4 | Update of the moby that stands in for a morphed multiplayer player (probably the Morph-O-Ray creature). |
| `mp_option_rows_refresh.c` | 1 | Rewrites the labels of the two on/off option rows of the current screen's menu, when they are shown (row index not negative): the first follows the help message setting `mp_help_messages_enabled`, the second D_001A5816. |
| `mp_player_hud_start.c` | 2 | Opens the per-player in-game HUD screen for the current player: creates and colors its elements, including a row of 17 icon slots, applies the one-view or two-view layout and clears its three text lines. |
| `mp_player_menu_open_set.c` | 2 | Sets byte `index` of the 8-byte array `mp_player_menu_open` to `value`. |
| `mp_profile_flag_test.c` | 12 | Tests bit flag of the local player's profile flags. |
| `mp_quick_select_open.c` | 1 | Opens a player's quick select menu: picks the page from the held button, fills the entries and resets the menu's animation fields. |
| `mp_rating_penalty_apply.c` | 1 | Decides once per match whether it counts for ratings (at least two players and two teams, with other conditions) and, if it does, subtracts a penalty from the rating in advance and requests a report, so leaving early keeps the loss. |
| `mp_rating_penalty_refund.c` | 1 | If the match is rated and a penalty is pending, adds it back to the rating and requests a report. |
| `mp_source_enabled.c` | 1 | Returns the bit of the match settings byte for the source code passed in the first argument register; 1 when there are no settings. |
| `mp_spawn_point_choose.c` | 4 | Chooses a spawn point for a player and writes its position and rotation. |
| `mp_splitscreen_filler_show_2p.c` | 2 | Shows the split-screen filler pictures used with two players (the first two of the three) and records the frame count passed in. |
| `mp_splitscreen_filler_start.c` | 1 | Start callback of the split-screen filler screen: creates the three pictures that cover unused parts of the display, puts them in one container in GUI slot 0 and marks the screen ready. |
| `mp_splitscreen_filler_stop.c` | 11 | Stop callback of the split-screen filler screen: clears its open flag and releases GUI slot 25. |
| `mp_team_name_get.c` | 1 | Looks up, with text_get, the i-th entry of the text number table at `mp_team_name_text_ids`, probably the team color names. |
| `mp_tuning_checksum.c` | 1 | Returns a CRC, starting from -1, of the 16-byte-aligned part of the 0x1D4 bytes at `mp_weapon_tuning`. |
| `net_class_register.c` | 1 | Registers a class's network callbacks (update, think, create) in the first free row of the 10-row class table `net_class_table` (struct NetClassRow). @return 2 when the class is already there, -1 when the table is full, else 1. |
| `net_client_is_heir.c` | 7 | Decides whether this console inherits from the given client: 0 while that client is present, else 1 if, going round the 8 client indices after it, this console comes before any other present client. |
| `net_msg_cancel_create.c` | 4 | Drops the pending create message (type 0) for the given UID from the received list, if there is one. |
| `net_msg_from_console.c` | 1 | Tells whether a network message came from this console (its sender word +4 is the own client index). @param arg0 the message. |
| `net_msg_handlers_register_mp.c` | 12 | Fills the table of network message handlers at `net_msg_handlers_mp` with this level's handlers. |
| `net_msg_send_destroy.c` | 1 | Queues a destroy message (type 2) for a UID. |
| `net_smooth_reset.c` | 6 | Resets a position smoothing track to rest at `position` at network time `now`: zeroes velocity and acceleration, copies the position into the samples and output, and back-dates the two sample times by a few frames. |
| `overlay_set_respawn_message_mp.c` | 6 | Sets whether the scoreboard shows the respawn message, or calls the map screen's counterpart, whichever screen the match uses. |
| `quad_packet_init.c` | 1 | Fills a textured quad packet with defaults: a unit square's four corners, matching texture coordinates, clamp 0 and the alpha word 0xFF9000000260. |
| `route_network_init.c` | 5 | Initializes a route network moby in state 0: builds its node graph from the path ids at the start of its pvars and goes to state 1. |
| `shock_droid_net_create.c` | 3 | The Shock Droid class's (0x1A1B) network create callback: attaches the moby, takes its position from the message, clears the pVar from +0x1F0, sets state 0 and mode 2 and registers the class callbacks. @return the moby, or 0. |
| `shock_droid_net_send_create.c` | 1 | Asks every console to create a Shock Droid (class 0x1A1B) for the spawner moby: queues a create message (UID from net_next_object_id(2), 500 ticks ahead) with the moby index and a 3-word position, registers the class's callbacks (net_class_register), and keeps pVar +0x2AC through a clear of +0x1F0.. (0x10C bytes). @param moby the spawner @param position where the droid appears @return the UID, or -1 without a message buffer. |
| `staging_player_row_count_get.c` | 2 | Returns the word at D_L01_001DB8D8, which the multiplayer staging screen uses as the number of player rows. |
| `unit_net_send_value.c` | 1 | Queues a type-4 network message for unit uid, 500 ticks ahead, carrying the s32 at pVar +0x26C; arg goes into the header's fourth word. @param uid the unit's UID @param arg header word @param moby the unit moby. |

## `src/boot_elf/text/network/`

| File | Functions | What it has |
|---|---:|---|
| `depth_blur_build_downsample_packet.c` | 5 | Builds the fixed packet in D_001D3650 that shrinks the screen into a 256 pixel buffer and blurs it twice, and stores its length in `depth_blur_downsample_packet_size`. |
| `depth_blur_build_downsample_packet_and_fx_quad_setup.c` | 8 | Fills the register values of an effect quad: the texture register of effect texture tex, a fixed TEX1 value, a zero clamp value and the ALPHA value of blend mode blend with fixed alpha fix. |
| `draw_framed_message.c` | 1 | Draws a centered-on-request message in a framed, shaded box. |
| `message_box_draw_text_box.c` | 3 | Draws a message box: the shaded rectangle, the mirrored copies of the two frame pieces around its edges, and then its lines of text. |
| `message_box_update.c` | 4 | Per-frame update of a message box: fades its alpha in while frames remain and out otherwise, applies it to all its colors, and for styles 0 and 1 recomputes the box size and stretches the frame pieces to match. |
| `message_moby_quad_draw.c` | 1 | While the `scene_caption_state` record is active, draws a gray textured quad at the moby, turned to face the camera position in `camera_eye_position`. |
| `message_screen_scene_update.c` | 3 | Per-frame update of the message screen: updates the mobys and advances the scene, and near the end of the closing scene shrinks and fades the screen's mobys. |
| `message_screen_update.c` | 2 | Per-frame update of the text message screen: waits while black, fades the message in over 12 frames, holds it for at least 75 frames and until asked to leave, then fades out. |
| `packet_add_irq_tag.c` | 1 | Appends an empty DMA cnt tag with the interrupt bit set, for `qwords` quadwords of following data. |
| `packet_buffers_set_size.c` | 17 | Sets the size of each display-list (DMA packet) buffer from a table indexed by `level_current` (entry 0 when out of range) and a 0x1E000-byte reserve, then recomputes the buffer limits. |
