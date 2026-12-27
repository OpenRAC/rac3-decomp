# Code index: gameplay

Every file with functions of this system, with one line about the main function of each. How the system works is in
[gameplay.md](../gameplay.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/gameplay/`

| File | Functions | What it has |
|---|---:|---|
| `actor_script_update.c` | 2 | Update of a controller moby that drives another moby (the actor) through scripted behaviors, one per state, using the actor class's callback table. |
| `aim_l31_cone_target_search.c` | 1 | Auto-aim search: picks the damageable moby to aim at from a point, taking a very close one in front of the hero at once and otherwise the nearest visible one inside a narrow cone around the current aim. |
| `align_up_16.c` | 1 | Rounds `value` up to the next multiple of 16. |
| `always_true.c` | 1 | Returns 1. |
| `aquatos_pulsing_prop_update.c` | 1 | Update of a moby that pulses in color and, once D_001D558C is set while its pvars word +4 is non-zero, spawns a class 0x1BBE moby 3 units behind itself and switches to animation 3. |
| `aquatos_scaled_prop_update.c` | 1 | Ticks two timers and a frame counter, drives a joint scale layer and, while the moby is drawn and within 32 units of the point at `camera_position` (probably the camera), probes the ground under it. |
| `arc_burst_update.c` | 6 | Update for a short-lived electric burst: each frame it damages the mobys within 10 units and sends lightning arcs to those it can hurt and to one random spot. |
| `area_l04_switch_update.c` | 3 | Update for an area switch: turns on while the tested point (hero position, or a second point when +0x7E is set) is inside any of four shape groups, or as forced by the substate, and on a change applies that to up to 13 moby groups and 14 mobys. |
| `arithmetic_series_sum.c` | 2 | Sum of count terms of an arithmetic series: count * first + (count-1) * count * step / 2. |
| `armor_buy.c` | 3 | Runs the armor purchase steps for the selected row: confirm prompt, then on accepting takes the bolts, records the armor bought and closes the vendor. |
| `armor_change.c` | 4 | Changes the hero's armor: loads and installs its textures and mesh, attaches the mesh to the hero's class and records the armor number. |
| `auto_l06_aim_find_target.c` | 1 | Auto-aim target search: looks for the best enemy to aim at from the point from, within a maximum distance and angle and with a clear line of sight. |
| `ball_bot_pick_waypoint.c` | 1 | Picks the Ball Bot's next waypoint (pVar +0x260) on its way to the goal (pVar +0x270): when a line to the goal (raised by pVar +0x78) is clear and shorter than 30 it goes straight; otherwise it casts lines (coll_line, mask 0x10) to points swung 10 to 100 degrees either side of the direct heading, and takes the first clear one. |
| `ball_bot_spawner_handle_messages.c` | 4 | Handles the network messages that have arrived for a Ball Bot spawner. |
| `ballistic_launch_vz.c` | 3 | Gives the vertical launch speed that carries a projectile from a to b's height under gravity e, traveling horizontally at speed d; the flight time goes into out if given. |
| `bangle_break_off.c` | 1 | Breaks part idx off the moby: clears its bit, lowers the count of attached parts and throws it out as a spinning drop in a random direction and speed. |
| `bangle_debris_update_mp.c` | 1 | Update of a loose piece: it falls with drop physics until it lands (or, late on, at random), then fades out by 2 opacity a tick and removes itself. |
| `base_structure_update.c` | 3 | Moby update of a destructible base structure, removed when the game setting `mp_staging_match_roster` +0x190 is 0. pVar +0x8C is the index of the Base Light whose team it takes. |
| `battledrone_release_reserve.c` | 4 | Wakes one reserve member of the dying moby's group: the first of the same class that is waiting is told who died, stops waiting and is made visible. |
| `battledrone_shot_update.c` | 1 | Update of an enemy shot: flies along its velocity and damages what it hits other than its owner, then explodes; it also explodes after 240 frames. |
| `battledrone_tick.c` | 1 | Housekeeping each frame: ticks two timers and the moby's age counter, drives the joint layer, and if the byte at 0x31 is set and the moby is within 32 units of the point at `camera_transform_koros`, probes the ground and sets the byte at 0x6F to 30. |
| `bits_write.c` | 8 | Writes the low n bits of val into a bit stream, most significant first, starting at bit bitpos, and advances *bitpos. |
| `bobbing_path_object_update.c` | 1 | Update of a bobbing, color-pulsing object. |
| `bobbing_sparkle_object_update.c` | 1 | Update of a bobbing object that waits to be triggered: it floats around its start point and, once triggered, plays a sound, bursts into sparkles and hides. |
| `bouncer_bomblet_spawn.c` | 22 | (position, velocity, index, heavy, annihilator): one of the Bouncer's bomblets (class 0xECE), or of the Annihilator's V2-V4 mines (model class 0x1897 at 0.275 of its scale, 0.55 heavy): a life of 240-360 frames and armed after 70 plus its index (both x 5/6 for PAL's 50 Hz, rounded), at a random roll, spinning 3.6-7.2 degrees a frame. |
| `breakable_container_update.c` | 3 | Update of a breakable container (the one Gadgebots appear from, probably). |
| `breakable_l09_debris_update.c` | 1 | Update of a breakable object: on any hit it plays its sound, throws debris pieces, drops bolts and removes itself. |
| `breakable_l13_update.c` | 2 | Update of a breakable object: any damage plays its break sound, throws debris, particles and an explosion, drops bolts and removes it. |
| `breakable_l16_update.c` | 1 | Update of a breakable object: any damage plays its break sound, throws debris, particles and an explosion, drops bolts and removes it. |
| `breakable_prop_update.c` | 1 | Update of a small breakable prop: on its first frame sets the draw distance from `breakable_prop_draw_distance`; a hit of at least 5 damage, when it is on screen, plays a sound and throws pieces (crate_debris_spawn), then spawns class 0x1E43 at its place (moby_spawn_at_moby) and removes the prop; other hits are cleared. @param moby the prop. |
| `breakable_update.c` | 1 | Update for a breakable object: when it takes a hit it plays its sound, throws debris, leaves a class 0x1EE3 moby in its place, explodes, drops bolts and removes itself. |
| `breakable_wreck_1e9f_update.c` | 3 | If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart with `moby_break_with_effects`, leaving class 7839. |
| `breakable_wreck_1eae_update.c` | 1 | If the moby has been hit, breaks it with `moby_break_explode` using this object's piece mask, offsets and color. |
| `breakable_wreck_1edf_update.c` | 1 | If the moby has been hit, breaks it with `moby_break_explode` using a second set of piece mask, offsets and color. |
| `build_aspect_blit_strips.c` | 2 | Builds the packet of 16 vertical strips that copies the drawn frame to the display buffer, at full height or squeezed to 0x73/0xA0 of it. |
| `challenge_advance_round.c` | 3 | Advances after a successful round: ends it, then starts the next round, or, if the next moby is the class 0x19E4 end moby, reports success to it. |
| `challenge_hud_build.c` | 1 | Builds the on-screen widgets of a timed round: the bars, labels and clock text, plus a second set on level 26. |
| `challenge_hud_release.c` | 1 | Releases the round's HUD (GUI slot 0) if the round has a time limit. |
| `challenge_hud_update.c` | 1 | Refreshes a timed round's HUD: writes the time left as minutes and seconds, rounding up, and on level 26 also the remaining count (total minus done) of the member that spawns class 0x1D75. |
| `challenge_message_draw.c` | 2 | Builds a message from the text number and the optional amount, item name and extra phrase, then draws it in a framed box near the bottom center of the screen. |
| `challenge_message_update.c` | 3 | Shows the challenge text for this frame: the round's intro message for its first 250 frames, then an optional reminder that repeats on a period, otherwise any freshly queued message. |
| `challenge_mode_active.c` | 9 | Returns whether challenge mode is active. |
| `challenge_next_round.c` | 4 | Returns the next moby in the round chain, whose index is the first word of the moby's pvars. |
| `challenge_round_enemy_total.c` | 1 | Totals `enemy_spawner_total_enemies` over the round's group members that are not failure members and whose spawned class is of kind 5 or 0x194C. |
| `challenge_round_failed.c` | 1 | Returns 1 as soon as any of the round's failure conditions holds: a time limit passed, a failure member or total reaching its goal, the hero inside a shape group, or mobys triggered or gone. |
| `challenge_round_start.c` | 3 | Starts a round: makes it the current one, records the start frame, activates every member of its group, builds the HUD and enters state 2. |
| `challenge_round_succeeded.c` | 1 | Returns 1 if the round's success conditions all hold: minimum times elapsed, member goals and totals reached, the hero inside the required shape group, and the listed mobys triggered or gone. |
| `challenge_round_update.c` | 2 | Update of a challenge round: every 5 frames it tests the success conditions, then the failure conditions, and otherwise refreshes the on-screen counters. |
| `challenge_start.c` | 1 | Starts the challenge from its terminal: records the start frame, then either requests a level change or runs the class 0x19E1 scene, moves the hero, and activates the first round. |
| `challenge_terminal_activate.c` | 1 | Activates a terminal: depending on the class 0x19E1 interface and the controller flag, goes to the prompt, loading or linked-moby states, or starts the challenge at once. |
| `challenge_terminal_init.c` | 1 | Initializes a terminal: links the chain of rounds that starts at its first-round moby back to the terminal, sets the update distance byte and enters state 1. |
| `challenge_terminal_reset.c` | 6 | Resets a terminal: clears its challenge start frame and enters state 1. |
| `challenge_terminal_show_help.c` | 1 | On levels 4 and 12, shows a one-time help message when the terminal qualifies, enough play time has passed and the hero camera check returns 0. |
| `challenge_terminal_update.c` | 2 | Update of a challenge terminal: runs the confirmation, loading and fade states that lead into the challenge, using the class 0x19E1 interface, and drives the screen fade from a frame timer. |
| `charge_orb_arcs_draw.c` | 1 | Draws each active lightning arc as a glowing ribbon, its opacity scaled by the arcs' shared fade. |
| `charge_orb_arcs_update.c` | 2 | Animates the four five-point lightning arcs around the moby. |
| `check_cache_lookup_a.c` | 4 | Looks a request id up in one of the two cache tables, by its low six bits (`check_cache_table` below 16, `check_cache_table_second` above). |
| `check_event_handler.c` | 3 | Handles a network event of the consistency check between consoles (they ask each other for the value at a random place in the game data and compare the answers; it reads like a tamper check). |
| `check_pick_request.c` | 6 | Picks a request for the consistency check between consoles, which ask each other for the value at a random place in the game data and compare the answers (it reads like a tamper check). |
| `check_update.c` | 2 | Per-frame work of the consistency check. |
| `check_value_is_new.c` | 5 | Decodes a second-kind request code into a position and size and checks that it is not already in the 16-entry ring `check_value_ring`. |
| `checkpoint_restore.c` | 1 | Restores the saved checkpoint: hero position, rotation and settings, the level chunk, the hero's character and the patched moby variables, then resets the camera. |
| `checksum_queue_step_mp.c` | 2 | Does one step, at most 0x800 bytes, of the oldest queued checksum request: IOP memory is fetched into `checksum_iop_fetch_buffer_mp` first, EE memory is read in place. |
| `checksum_regions_init_mp.c` | 1 | Builds the two lists of memory regions that are checksummed: asks the IOP for its regions over RPC, appends two EE regions, word-aligns every region and totals each list. |
| `coil_ball_burst.c` | 6 | Bursts `count` pairs of blue and gray sparkles at `pos`, thrown mostly toward the camera within 60 degrees of it about the up axis. |
| `coil_rays_release.c` | 15 | Frees every lightning ray that belongs to the owner. |
| `coil_rays_update.c` | 1 | Advances the lightning rays of one owner: scrolls their texture, and when a ray's time is up gives it a new random direction, life, spin sign and length. |
| `collectable_sparkle.c` | 2 | Sparkle effect of a collectable moby: sometimes throws a few drifting particles and draws four pulsing glows in a line beside it. |
| `colour_from_floats.c` | 10 | Packs four color channels given as 0 to 1 floats into an RGBA word, red in the lowest byte. |
| `compute_region_route_heading.c` | 4 | Breadth-first search from the target's node back to the position's node over unblocked neighbors. |
| `controller_apply_pending_order.c` | 1 | Switches the controller to its pending order (state = vars +0x5C plus 5), after first passing through state 16 if the new orders' +0x8F asks for it. |
| `controller_update_target.c` | 8 | Updates the actor's target search, with the orders' first area and radius while the alert timer (vars +0x64) is zero and the second pair otherwise. |
| `controllers_init_mp.c` | 1 | Initializes the controllers: multitap and pad libraries, then the 8 pad records (two ports of four slots) and the active pad pointers. |
| `corkscrew_shot_l18_update.c` | 1 | Update of a projectile that corkscrews around a point moving towards its aim point, trailing smoke. |
| `count_expired_mobys.c` | 8 | from rac2-decomp's func_L00_00310048 |
| `crank_event_send_progress.c` | 2 | Sends the crank's progress event (kind 0): the progress float, a value word, the owner slot (pVar +0x50) and a type byte. @param crank the crank moby. |
| `crank_platform_update.c` | 1 | Update of a moving platform driven by a crank: state 0 sets its two end points (its start, and a point pVar +0xBC away along its heading, turned 90 or 270 degrees) and the starting fraction from the crank moby's progress (the crank's pVar +0x4); state 1 moves it with limited acceleration, speed and a stopping distance test (quadratic_solve) towards the target fraction of the crank, plays its moving sound while it travels and stops it at rest. @param moby the platform. |
| `crew_member3_attach.c` | 1 | Attaches the moby to the moby whose index is at pvars+0x120: copies that moby's rotation and places this one at a fixed offset in its frame. |
| `ctf_flag_update.c` | 3 | Moby update of a Capture the Flag flag (class 0x1C2F is team 1's, else team 0's; only when the game mode word `mp_match_settings_l40` +0x180 is 1, otherwise it removes itself). |
| `cycle_phase_curve.c` | 5 | Evaluates a repeating curve: the phase (time mod period) / period, reversed when invert is 1, is passed through a shape (0 linear, 1 cosine ease, 2 quadratic ease, 3 to 5 other sine and quadratic curves) and then an output mapping (0 as is, 3 to -1..1, 1 and 2 through `angle_wrap_front` over a full or quarter turn). |
| `damage_event_add.c` | 1 | Adds damage to a moby's damage event: rewrites the pending kind-1 event's float and 8 per-player bytes, or makes a new one (delay 250); the event goes out at once when the damage is at least a tenth of the moby's health maximum (s16 at pVar +0x34), else after 250 ticks. (The caller passes the accumulated values.) @param moby the moby @param by_player 8 bytes @param damage the damage so far. |
| `damage_event_take.c` | 1 | Takes the moby's pending damage event (kind 1): rewinds its read cursor and returns the damage float and, in out_by_player, the 8 bytes of per-player damage. |
| `death_volume_update.c` | 1 | Update function of an invisible trigger that kills the hero. |
| `deploy_canister_spawn_mp.c` | 1 | Spawns a lobbed canister (class 0x1090) at position with velocity direction and random spin rates, and returns it. |
| `deploy_canister_update_mp.c` | 1 | Per-frame update of a lobbed canister: moves it under gravity and tests for collisions; in state 2 it spawns the class 0x1091 moby where it landed and removes itself. |
| `deployable_10a9_spawn_mp.c` | 5 | Spawns a deployable (class 0x10A9) for a hero at a position with a velocity, oriented like the hero's body and starting almost flat; a nonzero flag starts it already landed (state 1). |
| `depth_blur_init_mp.c` | 1 | Sets up the depth blur: assigns its two video memory buffers, builds both DMA chains and sets bit 1 of `screen_effect_ready_flags_mp`. |
| `depth_rect_read_mp.c` | 1 | Reads a rectangle of the depth buffer back from video memory into dest; x, y, width and height give the rectangle. |
| `destructible_hit_get.c` | 1 | Returns the hit a destructible has queued (damage_queue_get, any mask) when its damage is at least 3 and the attacker is a class 0x108F projectile that passes a line test 0.25 above and below it, replacing the hit position by the contact point; hits of less than 3 damage are dropped. @return the hit block, or 0. |
| `destructible_l04_remove.c` | 1 | Removes a destroyed object: if pvar +0x150 is nonzero, hands it to class 0x19E1's handlers (the second only when b is set), otherwise deletes the moby. |
| `destructible_l04_update.c` | 1 | Update for a destructible object: sets its health up on the first frame, then applies hits, scaling those from mobys of its own class. |
| `dir_turn_towards.c` | 2 | From turned towards to by a share (by) of the angle between them, about their cross product (the whip rope's lag); unit says both are unit length already. |
| `direction_clamped_to_cone.c` | 1 | Writes to out the direction from v to the object's point, limited to an angle of y radians from its axis, with length x. |
| `disc_read_start_mp.c` | 1 | Starts an asynchronous disc read of the given sectors into buffer if no read is in progress. |
| `dispatch_mpeg_cb_nodata.c` | 6 | Sets the enabled draw layers to 0x100FF and draws a frame of view 0. |
| `dmac_vif1_disable.c` | 1 | Disables the VIF1 DMA interrupt and removes the two handlers installed by `dmac_vif1_enable`. |
| `droid_spawner_handle_messages.c` | 1 | Handles the messages queued on a Shock Droid spawner's guber (list) that are due: type 1 with argument 0 goes to state 2 and stores the target position (pVar +0x2D0), argument 1 stores the path point; type 2 destroys the spawner (debris, sounds, moby_guber_destroy, target_registry_remove, state 0x25). @param a0 the spawner's guber UID. @param self the spawner moby. |
| `droid_spawner_tick.c` | 2 | One frame of a Shock Droid spawner (called by droid_spawner_net_update). |
| `droid_spawner_update.c` | 2 | Update of the Shock Droid spawner moby: when its network state (pVar +0x2A0) is 0 it removes itself if the match setting `mp_match_settings_l40` +0x18D is off, otherwise it makes its guber, registers the spawner and droid classes (net_class_register 0x1A91 and 0x1A1B), puts the mobys it links (the table `moby_group_table`) into the autoaim table, and, on the host, sends its create message. |
| `drop_piece_update.c` | 2 | Update of a loose piece: carries it along with the platform moby in `carry_platform`, if any, and runs drop physics. |
| `drop_spawn.c` | 1 | Spawns a debris moby broken off parent: takes its lights and color, places it at pos and rot, gives it a random spin (spin_degrees per second) and sets its flight variables. |
| `elevator_update.c` | 2 | Update of an elevator that travels between two heights: it sets off when the hero stands on it, counting the use in the saved counters, and can be called over when the hero is at the other end. |
| `emit_depth_rectangle_mp.c` | 1 | Appends a rectangle at depth z that writes only the alpha channel of the frame, under a depth test, to the packet at pp. |
| `emit_depth_to_alpha_mp.c` | 2 | same code as `front_emit_depth_to_alpha` in src/boot_elf/text/3D80E8.c (the steps are long locals kept in registers, as there) |
| `energy_bolt_burst.c` | 1 | Spawns the burst where an energy bolt ends: sprite particles thrown towards the camera, a few glares and five colored particle bursts. color_a to color_e are particle colors and size is the burst size. |
| `energy_bolt_draw_trail.c` | 4 | Draws an energy bolt's streak: a scrolling quad behind the head, two colored quads with the given colors, a narrower one trailing and a glow billboard. |
| `energy_bolt_update.c` | 1 | Update of an energy bolt: moves it, damages what its path hits, and after 100 frames blows up whatever is around it. |
| `energy_l04_bolt_spawn.c` | 2 | Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it; returns the moby, or 0. |
| `energy_l39_bolt_update.c` | 2 | Update of an energy bolt: moves it, damages what it hits (skipping its owner when a shooter id is set), bursts in state 1, and removes it after 57 frames. |
| `entity_slots_pool_init_a.c` | 1 | Initializes the particle pool at `entity_slots`, freeing all 512 entries. |
| `entity_slots_pool_init_b.c` | 2 | Initializes the particle pool at `entity_slots`, freeing all 512 entries. |
| `environment_apply_nearest_point.c` | 9 | Applies the nearest environment sample point within 20 units to the moby: its light color and lights word, and outside cutscenes the global tint and sound too; fog settings are applied when the point gives a near/far range. |
| `fade_to_black.c` | 4 | Fades the screen to black over the given number of frames, drawing and presenting each one, and leaves the next frame started. |
| `find_aim_target.c` | 1 | Picks a target to aim at from the level's target list: anything close in front of the hero, else the nearest visible one within a cone around the current aim, favoring the previous target. |
| `flag_event_pending_pickup.c` | 12 | 1 when the flag moby has a queued pickup event (kind 0). @return 1 or 0. |
| `flame_burst_spawn.c` | 2 | Spawns one to three pairs of flame particles near a point, shot in a random upward direction: a tinted one and a white one on top. |
| `flame_enemy_update.c` | 2 | Update of the class 0x161E enemy (probably): patrols and chases along its path, sprays a damaging stream of particles when its target is close, otherwise lobs shots, and reacts to hits and death. |
| `florana_flyer_update.c` | 4 | Per-frame update of a flying enemy: removes it when its setup or hit check says so, bursts it into particles when its health runs out, then runs its behavior sub-state and movement state: wandering, approaching a point, circling back and attacking. |
| `flutter_piece_spawn.c` | 2 | Spawns a small yellow piece (class 0x1AC) a little above pos, thrown along vel, with random tilt, spin and lifetime. |
| `flutter_pieces_update_mp.c` | 1 | Update function for a burst of up to 10 pieces: each flies out with drag, then flutters down swaying, fades for 50 frames and ends. |
| `fonts_init_mp.c` | 1 | Loads the two fonts into slots 0 and 1 and selects font 0. |
| `force_field_update.c` | 4 | Updates a force field filling a cuboid: it charges up (state 3), stays on with sparks, sound and collision (state 2), and fades out while it is triggered (state 1). |
| `format_grouped_number.c` | 3 | Writes a number to buf with a thousands separator chosen by language (k mod 6), up to millions. |
| `format_number_grouped.c` | 1 | Writes a number into buf as text, with thousands separators when the menu word is 0 (probably the English language setting), otherwise as plain digits. |
| `frames_to_minutes_seconds.c` | 3 | Converts a frame count at 50 frames a second, rounded up to whole seconds, into minutes and seconds. |
| `gadgebot_liftable_update.c` | 1 | Update of an object that Gadgebots lift. |
| `gadgebot_list_add.c` | 1 | Appends the pointer to a list of up to 64 entries; further ones are dropped. |
| `gadgebot_set_target_height.c` | 1 | Stores a height in the moby's pvars; the caller passes the difference between two z positions. |
| `gadgebot_side_point.c` | 1 | Writes to out a point along the moby's local x axis, on the side (ahead or behind) where target lies. |
| `gadgebot_socket_accept_bot.c` | 3 | Counts one hit: remembers the moby that made it, decrements the hits left and plays sound 0, 1 or 2 as 2, 1 or 0 remain. |
| `gadgebot_update.c` | 23 | Main update of a Gadgebot. |
| `game_mode_6_quarter_turn_update.c` | 1 | Turns the moby's rotation by up to -90 degrees, with an eased motion, while the game is in mode 6, and back again afterwards. pvars +0 is the progress (0 to 1) and +8 the starting angle. |
| `game_mode_apply_pending_mp.c` | 1 | Applies the pending game mode: runs the leaving mode's teardown, then the new mode's setup, stores it as current and sets the caller's done flag. |
| `game_mode_in_cutscene.c` | 5 | Returns 1 if the value at `game_mode_requested` or the game mode `game_mode_current` is 2 (cutscene), otherwise 0. |
| `game_mode_push_mp.c` | 2 | Asks for a change of game mode. |
| `game_mode_stacked.c` | 4 | Returns the game mode on top of the mode stack, or -2 when the stack is empty. |
| `gameplay_update.c` | 6 | The per-frame update of normal play: opens the pause menu, quick select and the other menus from pad input when the hero's state allows it, then updates sound, mobys, particles, the camera and the HUD. |
| `gatling_aim_step.c` | 2 | Tracks the target with the turret's barrel: takes the target's position (a player aimed at slightly ahead, or at the player's lowered hit point when he is in the state 4 or +0x24FD set), smooths it from the last frame's (faster with the team's node share `siege_match_state` +0x00) and sets the aim angles pVar +0xE0 (pitch, clamped to +-0.61 rad) and +0xE8 (yaw), then drives the joint layer. |
| `gatling_choose_target.c` | 2 | Chooses the gatling turret's target: with force 0 returns -1 when it already has one; scans the players (gatling_scan_players) and maps the found one to its guber: a player of another team who is not dead (+0x19E6 is not 0x14) nor in the vehicle state (+0x19E4 is not 0x31) gives his UID; a vehicle gives its UID when a rider of the other team sits in it (and it is not in state 7 or 10). |
| `gatling_event_send_kind2.c` | 1 | Queues the turret's damage event (kind 2, delay 250) with nothing written; gatling_turret_event reads it back. @param turret the turret moby. |
| `gatling_event_send_set_target.c` | 6 | Sends the gatling turret's "set target" event (kind 0, delay 250) with the target UID (-1 for none). gatling_turret_event reads it. @param turret the turret moby @param target_uid the new target. |
| `gatling_scan_players.c` | 1 | Finds the nearest player of another team within the turret's range (pVar range) that is visible from the muzzle position (`sight_line_blocked_hit` line test, with the turret's own collision hidden). @return the player's position pointer, or 0. |
| `glint_pieces_spawn.c` | 1 | Throws count glint debris pieces (class 0x1C32) from random points within radius of origin, each with a random velocity added to the base velocity, random rotation unless one is given, random size in [low, high] and the given color. |
| `gravity_apply_mp.c` | 2 | Applies one step of gravity to a velocity: finds up at the point for the hero and subtracts t times it from v. |
| `gravity_height_at.c` | 2 | Returns the point's height under the level's own gravity: its distance from the point at `level_gravity_point`, or, when `gravity_cylinder_mode` is set, 100 less its distance from `level_gravity_axis_point`. |
| `gravity_turns_check.c` | 56 | Returns 1 while gravity can point away from straight down, probably: the cylinder gravity mode (`gravity_cylinder_mode`) is set or the hero halfword at `hero_on_gravity_boots` is non-zero (probably gravity boots). |
| `gravity_up_at_mp.c` | 1 | Writes the world up direction (0, 0, 1) to out, negated when up is 0. |
| `gravity_up_mp.c` | 2 | Writes the up direction at a point into a2: the hero's body up while he is on a magnetic surface and that surface is still below the point, otherwise straight up (0, 0, 1). |
| `ground_height_under.c` | 16 | Returns the ground height under a point, probably with collision mask 32. |
| `ground_l04_height_below.c` | 1 | Casts a line from 64 units above pos down to half a unit below it and returns the hit height, or the top of the line if nothing is hit. |
| `ground_l30_height_below.c` | 3 | Returns the z of the ground hit by a ray cast h units down from p, or p's own z when nothing is hit. |
| `ground_l31_height_below.c` | 2 | Casts a line downwards from dz above a point and returns the height of the collision it hits, or 0 if there is none. |
| `guise_talker_can_start.c` | 3 | Returns 1 when a conversation can start: the hero moby is the disguise, the target is within 5 units and playing sequence 18 or 23, and, while the creature still has phrases to give, the hero is within 120 degrees of the direction the creature will face. |
| `guise_talker_frame_end.c` | 1 | End-of-frame bookkeeping for the talking creature: counts down two pvars timers, advances the frames-in-state counter (stopping at 0xFFFF), scales a joint layer outside level 0x1B, and probes the ground when the moby's byte is set and it is within 24 units of the point at `game_camera` (probably the camera). |
| `guise_talker_init.c` | 1 | Initializes the talking creature: sets its draw and collision values, fills its pvars (turning, movement, damage and conversation settings), marks it already beaten if the level's kill table says so, creates the moby it holds when one is asked for, and picks the starting state. |
| `guise_talker_update.c` | 2 | Update function of a creature (probably a Tyhrranoid) that the disguised hero can talk to. |
| `guise_talker_walk_to.c` | 1 | Sends the talking creature walking to a point: if forced, or if it is in state group 1, ends any conversation view, stores the point and the final yaw in its pvars and switches it to state 30. |
| `hand_slots_update_mp.c` | 6 | Multiplayer form of hand_slots_update: runs the six item slots (0x50 bytes each from +0x450). |
| `hash_method_digest_size.c` | 1 | Returns the word at +8 of the given record. |
| `hazard_cuboids_update.c` | 1 | Update of a hazard volume moby. |
| `heading_hits_circle.c` | 3 | Returns 1 if a heading from one point would run into a circle of the given radius at another: up close, when it is within 90 degrees of it; farther off, when it lies between the two tangent-like directions around a widened circle. |
| `hermite_interpolate_mp.c` | 1 | Cubic Hermite interpolation at t between two values with their tangents. |
| `hinge_flap_trigger_occupied.c` | 2 | Returns 1 when the trigger cuboid at pvars +0 is occupied: by the hero, or by any moby of the group at pvars +4. |
| `hinge_flap_update.c` | 1 | Updates a hinged part that swings open to 50 degrees while its trigger area is occupied and shut again when it is left, with sounds. pvars +8 is how far open it is, 0 to 1. |
| `id_lists_publish.c` | 1 | Copies up to n (pVar +0xC0) ids from two lists in the moby's var block (12 each) to the globals `published_id_list_first` and `published_id_list_second`, and the count to `published_id_count`. @param moby the moby holding the lists. |
| `infector_blob_remove.c` | 3 | Frees the blob's projectile curve slot, if it has pvars, and removes the moby. |
| `infector_throw_spray.c` | 1 | The spray as the Infector throws: globs, smoke and drops fanning along `vel`, which is jittered again for each particle. |
| `info_slideshow_memory_setup_mp.c` | 1 | from rac2-decomp's func_00278EB0 |
| `info_slideshow_update_mp.c` | 2 | Runs one frame of a slideshow of 17 text pages over 13 pictures, a state machine in `info_slideshow_state_mp`: loads the current language's text, then keeps loading the next picture into the spare buffer while the pages play. |
| `int_approach.c` | 3 | Moves a value at most `step` towards `target` and returns how far it still is. |
| `intermittent_emitter_update.c` | 1 | Update of an emitter moby: in state 1 it releases drifting particles along its axis while in view and plays a sound at random intervals; in state 2 it only plays a sound at random intervals. |
| `item_entry_colors_mp.c` | 1 | Picks the colors for an item's entry: color depends on whether bit arg1 of the player's scrambled 16-bit mask is set, and the two other outputs are orange only if the item's table byte at +8 is set, else 0. |
| `item_machine_draw_helix.c` | 1 | Draw callback of the item machine: draws the helix ribbon in its color and then as a thinner white core. |
| `item_machine_draw_helix_ribbon.c` | 4 | Draws a helix ribbon rising around the machine as far as the current progress, with a glow at its tip. |
| `item_machine_init.c` | 2 | Initializes the item machine: resets its effect values, scales it from its class, puts away both item mobys, rewinds the animation and enters state 1. |
| `item_machine_init_if_new.c` | 1 | Initializes the item machine while it is still in state 0. |
| `item_machine_pose_item.c` | 1 | Poses the item being produced at progress t: interpolates the width and height scales of its axes and a height offset, and places it over the machine. |
| `item_machine_request_item.c` | 2 | Asks the machine to produce an item (the alternative one if bit 0 of the second argument is set). |
| `item_machine_update.c` | 1 | Update function of a machine that produces one of two item mobys. |
| `item_pickup_update.c` | 4 | Update for a collectible that gives an item, chosen by class (0x1F4B to 0x1F4F). |
| `lava_pools_update.c` | 50 | The Lava Gun's 10 burning pools: each one's flames keep to what they stand on and their textures scroll; its strength springs to 0.5 (game_spring 0.0024, 0.00024, at most 0.024 a frame: NTSC's x 1.2), holds 50 frames and springs back to 0. |
| `layered_water.c` | 8 | Update function of what is probably a water surface. |
| `level24_message_setup.c` | 2 | Set-up state: goes on to state 1 when the current level is 24 or 1337, and removes the moby otherwise. |
| `level_bar_widget_construct.c` | 1 | Constructor of a widget subclass: runs the base constructor, installs this class's vtable and returns the object. |
| `level_bar_widget_destroy.c` | 1 | Destructor of a widget subclass: restores this class's vtable, then runs the shared destructor. |
| `level_build_data_block.c` | 1 | Expands a keyframe stored for another class into one for this layer's class: zeroes the rotations, copies the extra data and places each source joint's 8-byte rotation at the joint named by the remap table. |
| `level_change_load.c` | 1 | Leaves the current level: fades to black, stops the sound and unloads its banks, resets the view context, then loads the requested level's archive, drawing frames until it is done. |
| `level_data_load.c` | 1 | Unpacks the level's data image into the level heap and sets up everything it describes: header settings, help text, ties, shrubs, mobys and their private data, paths, rails, trigger volumes and groups. |
| `level_find_key_in_pair_table.c` | 1 | Searches the current level's slice of a value table for the given value. |
| `level_gui_behavior_destroy_b.c` | 4 | Calls `gui_behavior_destroy` and nothing else. |
| `level_is_special_mode_active.c` | 9 | Returns 0. |
| `level_l01_sound_play.c` | 4 | Plays sound `sound_index` of the level's sound table, counted from the level's base index, on `owner` at full volume. |
| `level_load_core.c` | 7 | Loads the level core: when fresh_load is set, unpacks the core data, sets up textures and collision, registers every moby, tie and shrub class and reads the other tables of the core header. |
| `level_main_loop_mp.c` | 1 | The level's main loop: sets up the level and its starting game mode, then each frame reads input, updates and draws according to the current mode until an exit is requested, and tears down afterwards. |
| `level_movie_audio_send.c` | 2 | Feeds the movie's audio decoder (the one at `movie_audio_decoder`), sending its buffered audio on to playback. |
| `level_mpeg_restart_dma_callback.c` | 2 | Movie decoder callback: restarts the video input ring's DMA (the decoder at `movie_video_decoder`, ring) and returns 1. |
| `level_request_mp.c` | 1 | Records a level change request for the given level and saves the current level as the previous one. |
| `level_run_slot_callback.c` | 1 | Runs the callback of the HUD widget slot given by the low four bits of a0, if it has one. |
| `level_sprite_widget_construct.c` | 1 | Constructor of a widget subclass: runs the base constructor, installs this class's vtable and returns the object. |
| `level_state_reset_mp.c` | 1 | from rac2-decomp's func_00290758 |
| `level_text_widget_construct.c` | 1 | Constructor of a widget subclass: runs the base constructor, installs this class's vtable and returns the object. |
| `level_text_widget_destroy.c` | 1 | Destructor of a widget subclass: restores this class's vtable, then runs the shared destructor. |
| `level_text_widget_set_text.c` | 1 | Stores a value of a widget; callers pass a text buffer to some widgets. |
| `level_transition_begin_mp.c` | 3 | Starts a level transition: stops sound and banks, picks the transition type for the (from, to) level pair from a rule table, installs its callbacks, resets fog and view defaults, loads the destination's table of contents and calls the type's init callback. |
| `level_vendor_seen_set.c` | 4 | Sets bit `kind` of the byte in `story_flags` that belongs to `level` (looked up by `vendor_level_slot_find`); does nothing for a level that is not in the table. |
| `level_video_dec_end_put.c` | 2 | Tells the video input ring of the video decoder how many bytes were written; the count passes through in the argument registers. |
| `level_video_dec_input_count.c` | 1 | Calls `vi_buf_count` for the video input ring of the video decoder, which counts the bytes it holds; the count is left in the return register. |
| `level_visit_start.c` | 1 | Records the current level number, clears a set of per-visit counters and flags, and requests a change to the given level. |
| `level_widget3d_construct.c` | 1 | Constructor of a widget subclass: runs the base constructor, installs this class's vtable and returns the object. |
| `level_widget_get_position.c` | 4 | Returns a widget's first field, the pointer to its position (x, y). |
| `lift_l13_update.c` | 1 | Update of a lift between its starting height and the ground below. |
| `linked_hidden_object_update.c` | 3 | Updates a moby that is hidden while a progress flag is set and its linked moby is alive; once shown it spins (for some classes) and draws an energy effect when near the view. pvars +0x30 is the flag index (-1 for none) and +0x3C the linked moby's index. |
| `load_level_chunk_from_disc.c` | 1 | Reads the level's chunk from disc into a page-rounded buffer just below `mp_level_chunk_buffer_end`; the buffer's first word, preset to 0x60, is the offset the data is read to. |
| `marcadia_effect_record_setup.c` | 1 | Fills in part of the record at D_L04_002E7220 (a pointer to D_L04_001D6AB0 and an enable word), sets D_L04_001D6AF4 to 1.0 and clears the byte at D_L04_001D6AA5. |
| `matrix3_difference_sum.c` | 1 | Returns the sum of the element differences a - b over the 3x3 parts of two matrices (rows 4 floats apart). |
| `megabot_idle_update.c` | 13 | Idle update. |
| `megabot_init.c` | 1 | Sets up a new Megabot: finds its path, spawns the turret part moby (class 0x169B), fills in health (150 by default), hit reaction and movement settings, and chooses the starting state and animation. |
| `megabot_update.c` | 1 | Per-frame update of the Megabot: initializes it in state 0, runs its table-driven state code, then places its turret, handles the stomp and runs two more of its effects. |
| `megabot_walk_update.c` | 33 | Walking update: heads for a point up to 5 units ahead on the path (or the destination), choosing forward or backward gait by where the target is, and aims or relaxes the guns. |
| `megaturret_barrel_point.c` | 3 | Rotates the upgraded turret's barrel joint so that it points along the given direction. |
| `megaturret_turn_step.c` | 1 | Turns the upgraded turret's barrel one step from its old direction towards the new one, with an ease-out curve. |
| `miniturret_barrel_point.c` | 25 | Rotates the Miniturret's barrel joint so that it points along the given direction. |
| `miniturret_turn_step.c` | 1 | Turns the Miniturret's barrel one step from its old direction towards the new one, with an ease-out curve. |
| `mission_controller_update.c` | 68 | Update of what is probably the mission controller moby: a state machine (state byte) that waits for the hero in its area, shows the mission menu with a scripted camera and a screen fade, starts the chosen mission and handles it while it runs. |
| `mission_is_unlocked.c` | 17 | Returns non-zero when a mission is unlocked: its progress flag (pvars +4) or its table entry's flag at +8 is set, or it has neither condition. |
| `mission_list_scroll_advance.c` | 1 | Advances the list's scroll offset for the scroll state in `mission_screen_scroll_state`: 1 and 3 move it negative, 2 and 4 positive, with 3 and 4 four times as fast. |
| `mission_list_scroll_finish.c` | 1 | When the scroll offset has passed one row, moves the first visible row by one, clamped to the list, and ends the scroll. |
| `mission_result_init.c` | 5 | Sets up the mission result controller: sets its byte to 255 and enters the idle state 1. |
| `mission_result_update.c` | 1 | Update of the mission result controller, run after a mission ends. |
| `mission_screen_get.c` | 6 | Returns the mission screen's record, constructing it with its callbacks on first use. |
| `mission_screen_list_build.c` | 3 | Walks up to four lists of (level, index) byte pairs and fills `entries` with an entry for each visible record, optionally only those of one level. |
| `mission_screen_move_cursor.c` | 2 | Moves the mission cursor within the three rows of the window with up and down, starting a scroll when it would leave them, and places the pulsing highlight on the cursor row. |
| `mission_screen_set_mode.c` | 13 | Stores the mode and the level filter of the mission screen (probably a mission log). |
| `mobys_sort_along_direction.c` | 1 | Sorts up to five mobys (does nothing for six or more) by how far each lies from the origin along the given direction, ignoring height, farthest along first. |
| `morphed_critter_burst_mp.c` | 1 | Bursts a morphed animal into particles and debris with a sound, takes it off the critter list and removes it. |
| `morphed_critter_spawn_mp.c` | 1 | Turns a moby into an animal: spawns a class 0x10AE moby with the 0x10AD model at its position, random size and heading, records the player responsible, adds it to the critter list and hides or removes the original. |
| `morphed_critter_update_mp.c` | 1 | Update of the animal (class 0x10AE) that a non-player object was turned into: it idles, wanders, runs from the player who changed it and settles onto the ground, and bursts when damaged or on some surfaces. |
| `moving_l30_platform_update.c` | 1 | Update function of a moving platform: initializes it in state 0, runs the movement mode selected in its pvars, applies the new position and carries whatever rides on it. |
| `mp_level_has_class_106a.c` | 1 | Returns 1 if the current level id is 0x1A0A, -1 or 0x27, or class 0x106A is in the level's list; otherwise 0. |
| `mp_node_handle_event.c` | 3 | Applies one network event to a multiplayer node: event 0 sets the flag at pvar +0x40, event 1 keeps the value of the earliest such event (probably the winning team), and event 2 rebuilds the node's turret group and counts the rebuild. |
| `mp_session_dropped_notice_draw.c` | 1 | Draws a framed box holding text 0x1280 with a drop shadow, sized and placed differently when there are two or more views. |
| `n60_bullet_spawn.c` | 3 | An N60 Storm bullet (class 0x1851) at pos with velocity, the row's damage and the gun as attacker; in the aiming camera modes it bends toward the aim point. |
| `n60_bullet_tracer.c` | 1 | the N60 Storm bullet's tracer, a quad from the bullet back along its velocity |
| `navigation/nav_box_contains.c` | 3 | Tests whether a point is inside the unit box of a placed shape (shape rows of 128 bytes in `level_cuboids_l40`: position, rotation). @param pos the point. @param idx the shape index. @return 1 when /x/, /y/ and /z/ of the local point are 1 or less. |
| `navigation/nav_debug_draw_nodes.c` | 2 | Debug draw: a green marker on each navigation node and a line to each of its higher-numbered neighbours. |
| `navigation/nav_debug_draw_update.c` | 2 | Runs the debug draw hooks of the navigation network that are switched on (`nav_debug_draw_paths_enabled` paths, `nav_debug_draw_nodes_enabled` nodes, `nav_debug_draw_links_enabled` links). |
| `navigation/nav_find_waypoint.c` | 11 | Finds a waypoint towards the goal that avoids walls: keeps the direct line when it is clear, else tries headings 10 to 90 degrees to either side, optionally requiring suitable ground below. |
| `navigation/nav_network_setup_update.c` | 1 | Moby update that builds the bots' navigation network from the map's data. |
| `navigation/nav_next_point.c` | 3 | Chooses the next point to walk to on the way to target. |
| `navigation/nav_node_link.c` | 2 | Links two navigation nodes both ways, with their distance, in the first free neighbor slot of each (8 per node). |
| `navigation/nav_nodes_link_visible.c` | 4 | Builds the links of the navigation graph: every pair of nodes closer than 40 on the plane whose line (and two side lines 0.5 to each side) is clear is linked (nav_node_link). |
| `navigation/nav_region_add.c` | 1 | Adds a region to the list `nav_region_table` (64 entries): its position, a tag and the lists of boxes, spheres and cylinders that make it up, then records up to 8 navigation nodes that lie inside it. tag is stored. |
| `navigation/nav_region_contains_point.c` | 1 | Tests whether a point is inside any shape of a navigation region: its boxes, cylinders and spheres (nav_box_contains, nav_cylinder_contains, nav_sphere_contains). @param a0 the point. @param a1 the region index in `nav_region_table`. @return 1 when inside. |
| `navigation/nav_zone_add.c` | 1 | Adds a circular zone to the list `nav_zone_table` (128 entries; `options_menu_open_stub` is called when it is full): a position and three floats. |
| `navigation/node_assign_defenders.c` | 9 | Hands a captured node's defenders to the new team: for the counts in pVar +0x30 (Siege Rangers, class 4255), +0x38 (Ball Bot spawners, 6646) and +0x34 (Shock Droids, 6683) it finds waiting linked units (node_find_linked_unit), sets them to state 39 (0x27, go) and gives them the team (and the respawn delay or health they carry). @param moby the node @param team 0 Blue or 1 Red. |
| `navigation/node_crank_poll.c` | 1 | The node's check of its crank (the moby whose index is at pVar +0x3C): when the crank's progress is exactly 0.0 or 1.0 and that team is not already the node's owner in the table, and no capture event is queued, calls `moby_guber_send_two_words` to start the capture for team 0 or 1 by the player that finished the crank (crank pVar +0x5C). |
| `navigation/node_net_event_capture.c` | 1 | Handles a node's capture event (kind 0): the event carries the new owner team (0 Blue, 1 Red) and the capturing player slot. |
| `navigation/node_notify_linked_mobys.c` | 1 | Calls a class interface handler on each of the 8 mobys a node links to (pVar starts with 8 moby indices, -1 for none): key 0x4027572 when a2 is not 0, else 0x4027571. |
| `navigation/node_owner_arm_update.c` | 1 | Update of a pivoting arm that shows who owns a node: pVar +0x0 is the node moby, +0x4 the team this arm stands for; the node's index (its pVar +0x2C) looks the owner up in the table `team_code_table`, and the arm tilts (rotation +0xF0, 0.1 degree a frame) to -25 degrees when its team owns the node and back to 0 otherwise. @param moby the arm. |
| `navigation/node_release_linked_units.c` | 2 | Sets every unit linked to a spawner or node (the list in `moby_group_table` for the group at pVar +0, plus the eight direct indices from +0x10) that is in state 37 (0x25, waiting) to state 38 (0x26, ready). @param moby the group moby. |
| `navigation/node_turret_aim.c` | 1 | Computes the turret's aim yaw and pitch towards its target, leading a moving hero by his velocity scaled by distance over shot speed; turrets with pvars +0x230 set (probably the anti-vehicle ones) have their pitch clamped. |
| `navigation/node_turret_choose_target.c` | 2 | Chooses the turret's target and returns its guber UID, or -1. |
| `navigation/node_turret_event.c` | 2 | Handles the turret's guber events. |
| `navigation/node_turret_missile_spawn.c` | 1 | Spawns a homing projectile (class 0x1B1E) at pos with velocity vel and returns it. |
| `navigation/node_turret_scan_players.c` | 1 | Finds the nearest player of another team within the turret's range and line of sight, using the second range for players in a class 0x107E vehicle, and returns his moby (or vehicle moby); 0 if none or the turret has no team. |
| `navigation/node_turret_update.c` | 3 | Moby update of the node turret (0x1A63) and anti-vehicle turret (0x1BBD): creates its guber and head moby, then runs the state machine (idle, aim, fire, destroyed, restore) and tints both with the owning team's color. |
| `navigation/node_update_colour.c` | 1 | Colours a node and the mobys linked to it from its owner value. |
| `navigation/path_centroid.c` | 1 | Writes the average of the first n points of a path, or the vector in `zero_vector` when there is no path or no points. |
| `navigation/path_critter_update.c` | 1 | Update of a moby that circles a spline path, playing a sound when the hero is near. |
| `navigation/path_distance.c` | 1 | Returns the signed distance along the path from from_offset in from_segment to to_offset in to_segment, negative when the destination is behind. |
| `navigation/path_l39_point_at_distance.c` | 1 | Finds the point a distance `distance` along a path whose segments are taken to be `segment_len` long: stores the segment index, the distance into that segment and the point, clamped to the first or last point. |
| `navigation/path_nearest_point.c` | 1 | Returns the index of the point in list closest to pos, or -1 for no list. |
| `navigation/path_project_point.c` | 2 | Finds the place on the path nearest to pos: takes the nearest path point, then projects onto the segment before or after it. |
| `navigation/path_table_init.c` | 2 | Sets up the level's path table `nav_path_table`: for each of the path_count paths stores the point list and its length, sets every point's w to 5.0, and computes the path's highest and lowest z (`points_bounding_sphere`). |
| `navigation/ranger_bot_check_players_near.c` | 2 | For each local player (hero_local_get) of the unit's team that stands within 3 (xy) and 5 (z) of the unit and is not at the decoded value 20, flags the player's entry in D_L40_003AA6E0 (value 6), queues a draw callback, shows help messages 0x15 and 0x10, plays class sound 10 and marks vars +0x33E; then sends unit_net_send_value. @param moby the unit moby (class 0x109D) @param uid the unit's UID. |
| `navigation/ranger_bot_height_spring.c` | 1 | Springs the unit's height (pos.z) towards the target height at pVar +0x268 (rate +0x2E8); undoes it when the new position is blocked (`unit_position_is_clear`). |
| `navigation/ranger_bot_init_state.c` | 1 | Sets a new computer-controlled unit up: stores its position and colour, walker limits (speed, turning), health 5, hit flash colour 0x80 and puts it in state 1. @return 0. |
| `navigation/ranger_bot_net_think.c` | 1 | The think step of a computer-controlled unit (class 0x109D family): a small state machine in pVar +0x300 that decides, then sends type-1 messages (kind in the header word). |
| `navigation/ranger_bot_spawner_update.c` | 1 | Update of the squad spawner moby (class 0x109D squads): the first frame registers the unit class callbacks (net_class_register, with ranger_bot_net_think) for each of the 5 slots, puts the spawn mobys of its group into the autoaim table and sets the respawn delay (+0x84, default 30 s). |
| `navigation/ranger_bot_squad_send_create.c` | 1 | Asks every console to create a squad of five computer-controlled units (class 0x109D): one at the centre and four on a circle of radius 2 around it (30 degrees apart), each with its own UID (net_next_object_id(2)), 500 ticks ahead, the shared group UID, the code 0x539, the two extra arguments and the index of one of the spawn mobys of the spawn group (the list in `moby_groups`). |
| `navigation/ranger_legs_update.c` | 21 | Moby update of the Ranger legs (class 0x109F). pVar +0x348 is the boot state: 0 new, 1 create message due, 2 running. |
| `navigation/squad_bot_die_effects.c` | 8 | Ends a squad bot's presence: if it led the squad the next member takes over (squad_promote_next_leader), it leaves the squad table, spawns debris, plays its class sound and hides itself (+0x98 = 0, sounds stopped). @param self the bot moby. |
| `navigation/squad_bot_hop_target.c` | 3 | Computes the point a squad bot would hop to next: its velocity direction (pVar +0x110), turned by angle, with the length chosen by `arithmetic_series_sum`, on the ground plane, offset by the body height. @param a0 the bot moby. @param out receives the point. @param angle the turn in radians (0 for straight on). |
| `navigation/squad_bot_idle_animation.c` | 1 | Picks the next idle animation of a squad bot when the current one has ended: usually animation 0, now and then animation 1. @param a0 the bot moby. |
| `navigation/squad_bot_near_hero.c` | 1 | When a squad bot is within a set horizontal distance of the hero's moby, writes the flat unit vector pointing from the bot towards the hero and returns 1; else returns 0. |
| `navigation/squad_bot_net_create.c` | 1 | Create callback of the squad bot class 0x109D (registered with net_class_register by the group maps): takes or spawns the moby the message names, clears its pVar (0x3E0 bytes), sets team colour, position, pointer table, leader flag (0x539 from the message), team and the follow data, adds it to the target registry and hides it unless it is the leader. @param a0 the new guber's UID. @param a1 not used. @param msg the create message. @return the squad bot moby, or 0. |
| `navigation/squad_bot_pre_update.c` | 1 | First part of the squad bot's frame: boot in state 0, set the draw flag, probe the ground when the bot is within 16 of `mp_game_cameras`, take damage and handle messages. @param self the bot moby. @param a1 its guber UID. @return 1 when squad_bot_update must stop for this frame. |
| `navigation/squad_bot_set_team_colour.c` | 2 | Tints a squad bot with its team color from the table `squad_bot_team_colours` (RGB per team), only while the halfword at pVar +0x160 is 0. team is 0 or 1; a negative value gives black. |
| `navigation/squad_bot_steer_to.c` | 6 | Moves a squad bot one frame towards its destination at pVar +0x2E0. |
| `navigation/squad_bot_update.c` | 1 | Update callback of the squad bot class 0x109D (registered with net_class_register next to `ranger_bot_net_think` and the create callback). |
| `navigation/squad_check_cramped.c` | 1 | Tests whether the squad is hemmed in: probes four directions 2 units from the anchor and stores the result at pvars +0x140 (1 blocked, 0 open). |
| `navigation/squad_check_hero_climbed.c` | 2 | Watches the hero for the squad: once he is in state 7 (protected value +0x19E4) with +0x14B8 above 6, remembers where he was; when that state ends, returns 1 if he is now more than 6 higher than the remembered point. |
| `navigation/squad_controller_update.c` | 3 | Per-frame update of the moby that controls the hero's squad of bots. |
| `navigation/squad_find_leader.c` | 4 | Looks up the squad leader among the members listed in the controller's pvars: returns the first member of the given class whose pvar word +0x264 is 1337 (the leader mark), else 0. |
| `navigation/squad_leader_send_release.c` | 1 | When this console holds the player a squad leader follows, and that player is in state 2, sends the type-1 update with argument 6, which makes every console release the squad (see squad_bot_handle_messages). |
| `navigation/squad_member_is_crowded.c` | 2 | Returns 1 if another listed squad member is closer (horizontally) to the given one than the crowding distance, else 0. |
| `navigation/squad_place_ranger_home.c` | 5 | Sets a 0x109F bot's home point: its anchor point moved backwards along the hero's facing by the first entry of the current squad distance table. |
| `navigation/squad_reorder_when_ready.c` | 2 | Reorders the squad when the formation-ready word is set and either it has five members or the hero is in a tight spot (pvars +0x140 is 1). |
| `navigation/squad_steer_apart.c` | 2 | For a group of class 0x109F mobys whose first two are closer than `squad_ranger_min_separation`, turns each one that is heading towards the other aside: by 90 degrees, or by 120 when very close, choosing the side nearer its current heading. |
| `navigation/squad_steer_class_listed.c` | 1 | Returns 1 if the value is one of the five words at `squad_steer_classes` (moby classes, going by the caller), else 0. |
| `navigation/squad_table_add_member.c` | 6 | Adds a squad bot to the squad whose id (the followed player's UID) is given. |
| `nitrogen_ice_update.c` | 4 | Update of the ice around a frozen enemy: fades in over 30 frames, then counts the same timer back down and shatters, playing its sound 0, throwing debris and removing itself. |
| `option_toggle_widescreen.c` | 8 | Options row handler: on left, right or Cross toggles the widescreen setting and recomputes the view projection. |
| `order_pick_wander_point.c` | 1 | Picks a new wander point in data +0x4A0: a random spot 2 to 10 units from the average of the points of the area's first path (area orders +0x70), or that center if the spot is outside the area. |
| `overlay_close_mp.c` | 1 | Closes the overlay: unless `screen_is_pending`(3) is nonzero, resumes the paused sound groups and pumps the sound system, then clears the pad history and sets the overlay state to 0. |
| `overlay_open_mp.c` | 1 | Opens the overlay in the given state with argument arg: resets its step and timers, pauses sound groups and usually the music, and clears the two four-word arrays. |
| `overlay_update_mp.c` | 1 | Per-frame update of the overlay: counts down its timers and acts on the current state. |
| `owner_axis_effect_update_mp.c` | 1 | Update of an effect attached to a class 0xA5D moby: it travels along the owner's local axis, keeps the owner's rotation, grows, fades past distance 8 and is removed at 8.8, on timeout or when the owner is gone. |
| `pack_angles_mp.c` | 2 | Packs three angles in radians into bytes of one word, mapping -pi..pi onto 0..255. |
| `pack_position_mp.c` | 1 | Packs a position into one word: x and y in half units (11 bits each) and z in whole units (10 bits). |
| `pads_update_all.c` | 1 | Updates all eight pad structures. |
| `phoenix_attached_moby_update_124.c` | 1 | Attaches the moby to the moby whose index is at pvars+0x124: copies that moby's rotation and places this one at a fixed offset in its frame. |
| `phoenix_attached_moby_update_290.c` | 1 | Attaches the moby to the moby whose index is at pvars+0x290: copies that moby's rotation and places this one at a fixed offset in its frame. |
| `phoenix_collectible_b2_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b2` records that this one was taken. |
| `phoenix_collectible_b3_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b3` records that this one was taken. |
| `phoenix_collectible_b4_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b4` records that this one was taken. |
| `phoenix_collectible_b5_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b5` records that this one was taken. |
| `phoenix_collectible_b6_update.c` | 3 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b6` records that this one was taken. |
| `phoenix_collectible_b7_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b7` records that this one was taken. |
| `phoenix_collectible_b8_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `story_flag_b8` records that this one was taken. |
| `phoenix_collectible_update.c` | 1 | Updates one of a set of spinning, bobbing collectibles that are also put on show on the Starship Phoenix (level 3), probably trophies; `phoenix_collectible_taken_flag` records that this one was taken. |
| `phoenix_flythrough_station_update.c` | 5 | Updates a station the hero can use: a prompt (text 0x8BB) near it, then he is walked into place, the worn skin is removed and screen 5 (page 3) opens. |
| `pickups/bolt_coin_spin_init.c` | 42 | Builds, once only, the two spin quaternions of each of the 10 bolt-coin kinds: one turning by the kind's spin step about axis 0 and one by its negative. |
| `pickups/bolt_crank_update.c` | 4 | The bolt crank's update (shared by levels 04, 16, 18, 22 and 29): rac2's matched bolt_crank_update_pal (rac2 src/pal/levels/06_notak/L06_0041DED0-sw.c) is the same code, with rac3's extra states 0, 6 and 7, the hero state at its rac3 offsets and the crank's variables 0x40 further on. |
| `pickups/bolt_draw_mp.c` | 1 | Draws the bolt between its two points as two camera-facing quads, a wide colored one and a thinner pale one, with random width flicker that fades late in its life. |
| `pickups/bolt_impact_effect_mp.c` | 1 | Spawns the bolt impact explosion at a if it is in view, with less detail the farther away it is. |
| `pickups/bolt_shot_update.c` | 17 | Update of the projectile spawned by `bolt_shot_spawn`: each frame adds the velocity to its position and tests the move for a hit, and removes it once its frame timer has run out. |
| `pickups/bolt_spawn_mp.c` | 1 | from rac2-decomp's func_L11_004349F8 |
| `pickups/crate_break.c` | 1 | Breaks a crate: plays its sound, unlinks it from its stack, throws dust and pieces, then hides it. |
| `pickups/crate_debris_spawn.c` | 1 | Throws up to 15 pieces off a broken moby, one for each set bit of the mask, each with a random heading and a speed and rise from the given ranges (in units of 0.02 per frame). |
| `pickups/crate_drop.c` | 1 | Gives out what a broken crate holds: bolts, the 0x1F7 crate's doubled-bolts timer and its effects, or ammo pickups for a gun chosen at random, preferring the one in pvars +0xFB. |
| `pickups/crate_init.c` | 1 | Sets up a crate: drops links to stack neighbors that no longer exist, snaps it to the ground along its up axis on curved-gravity levels (probably), settles its stack and prepares class extras such as the nanotech holder. |
| `pickups/crate_remove.c` | 5 | Removes a crate, or, if vars+0xB0 is nonzero, resets it through its class functions so it can be used again. |
| `pickups/crate_skill_point_12_count.c` | 1 | On level 8, counts calls made with a crate below height 330 and awards skill point 12 from the 46th one on. |
| `pickups/crate_stack_settle.c` | 1 | Settles a crate or its whole group into stacks: probes the ground under each one, links each crate to the one below and passes a moving surface up the stack. |
| `pickups/crate_stack_update.c` | 1 | Once a frame, updates a whole stack of crates from the bottom up: breaks a crate that lands on the hero, moves crates riding a platform, and lets the others fall until they rest on the floor or the crate below. |
| `pickups/crate_update.c` | 2 | Update of crates (classes 0x1F4 to 0x200): breaks them on damage or contact, runs the lit fuse of 0x1F9, the explosive blast over 18 frames, a cooldown, and the respawn that puts a broken crate back on its stack. |
| `pickups/nanotech_hero_line_clear.c` | 1 | Returns 1 when nothing blocks the line from just below the moby to the hero point at `hero_pickup_point`. |
| `pickups/nanotech_holder_dismiss.c` | 1 | Frees the holder's eight orb particles, then removes the holder, except the first holder, which goes to state 4 and stays. |
| `pickups/nanotech_holder_draw.c` | 1 | Draw callback of a nanotech holder: draws its rolling billboard glow and, while it rides a crate, four quads over the crate whose texture coordinates follow the direction to the camera, like a reflection. |
| `pickups/nanotech_holder_spawn.c` | 2 | Spawns the nanotech holder (class 0x326) inside a crate, with a color variant and three health amounts; when all three are 0 they default to a third, a quarter and a fifth of maximum health. |
| `pickups/nanotech_holder_update.c` | 1 | Update of a nanotech holder: it rides its crate, falls once the crate is gone, and when the hero is near and can use health sends its eight orbs flying to the hero, then adds the health (or fills the Nano-pak). |
| `pickups/nanotech_orb_position.c` | 1 | Writes to out the position of nanotech orb idx: its shared offset turned about the holder's axis (and scaled to the orb's radius in state 2), added to the holder's anchor and raised by the bob height. |
| `pickups/nanotech_pickup_update.c` | 4 | Update of a nanotech health pickup, probably the orbs from a health crate: animates its particle strands, and once the source moby is gone and the hero can use them, flies them to the hero and adds health as each arrives. |
| `pickups/nanotech_sparkle_spawn.c` | 2 | Throws two drifting particles from the moby, in a random direction around the line to the camera, colored by the holder's variant. |
| `pickups/pickup_event_pending.c` | 11 | Tells whether an item pickup has an unsent network event of kind 1 (moby_guber_event_find). @param a0 the pickup moby. |
| `pickups/pickup_event_send_take.c` | 6 | Sends the pickup moby a network event (moby_guber_event_new, kind 1, delay 0, 250 ticks) that tells every console it was taken. @param moby the pickup moby. |
| `pickups/pickup_give_to_player.c` | 2 | Gives a pickup's content to a player. |
| `pickups/pickup_glow_draw.c` | 2 | Draws four layered, pulsing glow sprites around the moby, sized by its scale relative to the class scale. |
| `pickups/pickup_spawn_allowed.c` | 2 | Whether a pickup moby may exist in this match: its pVar +0xC (struct S_003D5710_V) is a mode code, 0 = always, 1..3 = only when the staging roster field `mp_staging_match_roster` +0x180 equals mode-1 (a game setting). |
| `pickups/pickup_take_event_pending.c` | 11 | Returns whether a kind 0 network event (a player taking the pickup) is pending for this moby. |
| `pickups/pickup_update.c` | 3 | Moby update of an item pickup. |
| `pickups/shiny_drop_piece_update.c` | 1 | Update of a shiny loose piece: falls with drop physics and fades out like other pieces, and tints itself from the color word at pvar +0x50 toward white by how squarely it faces `camera_forward` (probably a camera axis), with an occasional 20-frame glint (timer at moby +0x96). |
| `pickups/vendor_buy.c` | 1 | Runs the weapons-mode purchase steps: opens the confirm prompt, lets Left and Right choose how many rounds to buy, then charges the bolts and gives the ammo, weapon or Mega upgrade. |
| `pickups/vendor_close.c` | 1 | Closes the vendor. |
| `pickups/vendor_confirm.c` | 1 | Carries on a purchase once a row has been accepted, calling the buy step for the current mode. |
| `pickups/vendor_discount_messages.c` | 26 | Runs the ordinary weapon vendor's message sequence: checks the memory cards, probably for an earlier game's save, applies the vendor bonus and shows whether the discount applies, using the popup box. |
| `pickups/vendor_draw_weapon_strip.c` | 1 | Draws the weapons-mode item strip: a highlight box for the selected entry and a row of icons that scrolls sideways and fades toward the edges, with a label over special-row and rounds entries. |
| `pickups/vendor_flag_item_rows.c` | 19 | Sets the flag on every vendor row for the given item. |
| `pickups/vendor_input_update.c` | 4 | Runs the button handling for the vendor's current mode. |
| `pickups/vendor_level_slot_find.c` | 1 | Looks a0 up in a key/value table ended by a negative key; -1 when absent. |
| `pickups/vendor_list_buttons.c` | 2 | Handles buttons on the vendor list in the weapons, Ship Upgrades and armor modes: Right and Left move the selection (repeating while held), Cross starts a purchase if it is affordable, Square on some weapon rows closes the vendor with a follow-up request, and Triangle leaves. |
| `pickups/vendor_message_draw.c` | 1 | Draws the vendor's scrolling message line, advancing it each frame. |
| `pickups/vendor_offers_item_l06.c` | 1 | Returns 1 if `challenge_mode_active`(id, a1) holds. |
| `pickups/vendor_open.c` | 1 | Opens the vendor menu. |
| `pickups/vendor_popup_show.c` | 1 | Opens the popup with a vendor message, choosing the box size for the text id; 0x1B8 and 0x17F4 take no button and show no prompt. |
| `pickups/vendor_preview.c` | 1 | Shows the selected row in the vendor's preview. |
| `pickups/vendor_render.c` | 1 | Draws one frame of the vendor screen. |
| `pickups/vendor_set_message.c` | 1 | Copies a message into the vendor's scrolling text line and restarts the scroll from the beginning. |
| `pickups/vendor_ship_list.c` | 1 | Builds the vendor's Ship Upgrades list from the 38-entry upgrade table, keeping the entries whose skill point requirement is met. |
| `pickups/vendor_shutdown.c` | 1 | Shuts the vendor menu down: stops its sounds, restores the camera and hero, moves the hero to a spot in front of the vendor (or removes a temporary vendor), and resumes normal play. |
| `pickups/vendor_weapon_list.c` | 1 | Rebuilds the vendor's list: ammo rows for items short of ammo, a special row, then weapons not yet owned and, in challenge mode, upgrades. |
| `pickups/vendor_weapon_panel_animate.c` | 1 | Animates the weapon screen's panels open or, when `closing` is set, shut: from the frame count in `vendor_fade_frame` it slides and stretches the frame elements and fades the element table in or out. |
| `pixel_queries_clear.c` | 5 | Clears the 32 screen-region pixel queries and their count. |
| `placement_new.c` | 3 | Placement new: ignores the size and returns the memory it was given. |
| `plasma_whip_update.c` | 7 | Update of the Plasma Whip's moby. |
| `platform_apply_transform.c` | 5 | Applies the platform's scale and position: scales its three matrix axes by the pvars factors, places the moby from the pvars point minus its box offset, shifts a hero standing on it by the change in x, and updates its bounds. |
| `platform_slide_step.c` | 2 | Eases the platform along its track: turns its current point into a fraction between the start and end points, moves that towards 1 or 0 according to the pvars flag, clamps it and applies it. |
| `players_scan_unused.c` | 1 | An empty loop over the eight players (`squad_table`) and the entries of their +0x68 block; compiled code with no effect. |
| `point_in_cylinder.c` | 4 | Returns 1 if the point is inside the level's cylinder volume number idx; a negative index gives 0. |
| `points_extend_last.c` | 11 | Overwrites the last of the first i points with a straight extension of the two before it: p[i-1] = p[i-2] + (p[i-2] - p[i-3]). |
| `points_extrapolate_last_vu0.c` | 1 | Sets the last of n points by continuing the step between the two before it. |
| `points_within_radius.c` | 1 | Returns 1 when points a and b are no farther apart than r (compares squared distances in x, y and z on VU0). |
| `pool_init.c` | 1 | Initializes a pool of fixed-size elements over size bytes at memory: nothing used, empty free list. |
| `probe_ground_when_near.c` | 1 | When the moby is drawn and within 24 units of the point at `camera_position` (probably the camera), probes the ground under it and sets byte +0x6F to 22. |
| `progress_ease_in.c` | 3 | Returns how far n has counted down from total as a 0..1 fraction, eased by k (at most 2): linear for k = 0. |
| `progress_mover_update.c` | 2 | Update of a moby moved by another moby: state 0 sets it up, state 1 reads a 0 to 1 progress from the controlling moby's class table (1 once the progress flag is set) and places the moby that far along its stored offset and rotation from the start pose. |
| `proximity_hazard_update.c` | 1 | Update of a destructible hazard. |
| `quad_set_rect.c` | 3 | Sets up a four-vertex quad. |
| `qwack_duck_v4_egg_lay.c` | 1 | Lays one egg from a Qwack-O-Ray V4 duck: spawns it just above the duck along the level's up, thrown in a random backward direction, and sets the delay of 60 to 120 frames (at 60 per second) before the next. |
| `qwack_update.c` | 43 | a held beam weapon's update (level-dependent tint, aim from the camera or the hero, lock-on via `qwack_beam_target`, the drain on the locked target and its kill, the beam light slot in `light_slots`) |
| `rail_nearest.c` | 1 | The nearest point of any rail in the level's list to `from`, within 0.9 u horizontally (0.3 while standing or walking, 0.5 more and 10 u vertically while +0x1F6 is set) and 1.5 u vertically, with something solid under it unless no_probe; `ignored` skips one rail, `required` takes only that one, and as the disguise (body kind 5) rails whose two ends are level in x are skipped. |
| `range_fraction_clamped.c` | 1 | m2c3 |
| `recharge_station_update.c` | 7 | Update of a recharge pad: removed when the match setting +0x190 is off; state 1 watches the local players standing on it (player +0x2CC is the pad), and for one whose current value (a scrambled float) is under the maximum it sets the current to the maximum, starts its refill delay (+0x2514 = 300), plays a sound and goes to state 2 (a flash drawn by recharge_station_draw until +0.85). |
| `replay_entry_available.c` | 9 | Returns 1 if challenge mode is not active or unlocked is nonzero, else 0. |
| `resolve_lookup_record.c` | 4 | Looks up the record's id in the -1 terminated table at `lookup_record_table` and stores the entry's index and value in the record; an unknown id gets the terminator's. |
| `reticle_markers_clear.c` | 2 | Empties the queue of screen markers. |
| `ribbon_l07_quad_init.c` | 1 | Fills the fixed parts of a ribbon quad packet: the four corner positions, their texture coordinates and two GS register words. |
| `rig_update_lean_and_jets.c` | 25 | Leans the joint in the rig settings according to how far the moby moved forward since prev_position (scaled by 60), clamped to the settings' range. |
| `rising_block_update.c` | 4 | Update of something that rises out of the ground, set off by the hero coming close, a moby group being cleared or a signal, and that may sink again once the hero is far. |
| `rising_glows_set_pixel_test.c` | 1 | Queues a write of 0x513F1 to the GS register 0x47 (TEST_1), the pixel test settings used before drawing the glows. |
| `rising_glows_update.c` | 3 | Update of a level object with four traveling glows. |
| `round_to_places.c` | 1 | Rounds x to the given number of decimal places, halves going away from zero. |
| `scatter_jet_emitter_update.c` | 1 | Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run out and the byte is set (probably when drawn), emits two bursts in random directions of particles, which restarts the timer. |
| `scatter_table_next.c` | 1 | Returns the next value from a table of 44 numbers, stepping and wrapping the index; used to scatter the explosion particles. |
| `scene_arc_update.c` | 1 | Moves one curve's ends to points 0 (jittered) and 1 of the moby (kept when moby is null), resets its colors and re-randomizes its wobble handles. |
| `scene_arcs_init.c` | 2 | When the target at `scene_arc_curve_params_zeldrin` is set and moby is not null, initializes three wobbling curves of 176 bytes each with fixed colors. |
| `scoutbot_zap.c` | 5 | Spawns a zap (class 0x1B6F) at *a0 aimed at *a3 for the owner a1, following the owner's joint t0 and using path slot t1. |
| `scripted_scene_update.c` | 2 | Per-frame update of an in-engine scene: handles fading, skipping and the end, loads the next chunk, and poses every scene object from its keyframes. |
| `searchlight_drone_common_step.c` | 1 | Common per-frame step of the enemy: initializes it in state 0, registers it on the enemy roster, takes hits, records its position and the ground below, and keeps or finds a target. |
| `searchlight_drone_init.c` | 1 | Initializes the searchlight enemy's pvars: walker speeds, health (100 unless preset), cleared timers and sound slot, its starting position and a joint layer, then enters state 1. |
| `searchlight_drone_update.c` | 1 | Update of a hovering searchlight enemy. |
| `segment_clear_of_walls_mp.c` | 3 | Tests the segment a-b against both kinds of wall (outlines and single edges). |
| `segment_clip_positive.c` | 1 | If any of to's x, y or z is not positive, pulls it back along the line from from to just short of where the first of them reaches zero. |
| `segment_clip_vertical_cylinder.c` | 1 | Clips a segment against a vertical cylinder of radius r around c (distances measured in x and y). |
| `sequence_span_set_at_frame.c` | 1 | On the sequence frame matching arg0, stores the length of the span to arg1 in D_001A4DEE. |
| `service_level_archive_load.c` | 2 | from rac2-decomp's func_00293A60 |
| `sharpshooter_bolt_update.c` | 6 | Update for the Sharpshooter's bolt. |
| `shield_charger_points_get_alt.c` | 1 | Returns the float stored at `shield_charger_points_alt`. |
| `shield_l12_remove.c` | 1 | Removes the moby: if the word at pvars +0x30 is set, hands it to class 0x19E1's routines (the second only when b is non-zero), else deletes it. |
| `shield_l12_update.c` | 2 | Update of the shield (class 0x1E6F). |
| `shield_spawn_mp.c` | 3 | Spawns the shield moby (class 0x1B37) for a player, clears the trail and lightning arc state, takes its axes from the moby's orientation and returns it. |
| `shield_still_active_mp.c` | 2 | Returns 1 while the shield should stay up: points is positive, the player's two encoded state bytes do not decode to 0x31 or 0x14, and the encoded value is positive. |
| `shock_arc_add.c` | 1 | Takes the first free of the 48 shock arcs and sets it from source to target, with a point offset at each end, random wobble, the frames it takes to reach the target, the frames it then lingers, and whether it deals damage on arrival. |
| `shock_arcs_update.c` | 22 | Per-frame update of the arcs that belong to owner: places each end on its moby, advances the wobble (100 times faster while the arc is still reaching), extends the tip toward the target and, on arrival, queues the damage hit and throws sparks. |
| `shock_bolt_draw_callback.c` | 2 | Draw callback for the Shock Droid bolt: draws four glow strips (one of 50 by 50 and three of 15 by 15 samples) from the points table `shock_bolt_strand_points` with `lightning_strand_draw`. |
| `shock_bolt_spawn.c` | 2 | Spawns a Shock Droid's bolt moby (class 0x1B3A) at position, owned by the shooter, aimed at target_pos: it lives (`shock_bolt_lifetime` x 5/6 PAL-scaled) frames, gets random spin angles, a damage value and flags, and resets the three light slots D_L40_002499C0. |
| `shockwave_update.c` | 1 | Update of a shockwave effect moby: state 1 grows the wave (pVar +0x4C up to 1) and draws it (`lightning_arc_draw`); at 1 it spawns an explosion at pVar +0x20 and goes to state 2, which fades it and then removes the moby. @param m the effect moby. |
| `shotgun_damage_ranges.c` | 11 | Gives the two distance limits of the shotgun's damage falloff for a target moby: 4 and 7 when its guber is a player, else 7 and 15. |
| `shuttle_fly_path.c` | 2 | Flies the moby one frame along its current path towards a stop, easing speed and turning and banking it, and matching the stop cuboid's rotation at the ends. |
| `side_heading_to.c` | 2 | Returns the side-view heading from the moby towards pos: 0 if pos has the larger x, pi otherwise. |
| `side_jet_emitter_update.c` | 1 | Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run out and the byte is set (probably when drawn), emits two jets of particles, which restarts the timer. |
| `skill_points_earned_count.c` | 1 | Counts the set entries among the first 32 skill point flags and returns the total. |
| `skin_unlock.c` | 6 | Sets the unlocked bit of a skin entry: entries 0-7 and 8-15 are kept in two separate bytes. |
| `sliding_door_sounded_update.c` | 2 | Like `sliding_door_silent_update`, but opening it plays the class's sound 0, and opening by the signal also alerts its group; signal value 2 opens it with neither. |
| `sliding_segments_extend.c` | 4 | If the sliding segments are in state 1, moves them to state 3, which extends them. |
| `sliding_segments_place.c` | 1 | Places each segment moby according to the extension progress: they slide back along the line of the first two positions, and the ones not yet out are hidden and lose their collision. |
| `soldier_bot_face_point.c` | 27 | Keeps the bot where it stands while turning it towards the point; with pvars +0x3DA set it only holds its position through the walker. |
| `soldier_bot_is_flying.c` | 9 | Returns 1 when the moby is in animation 18 or 19 and neither current nor next animation is 20. |
| `sparkle_burst_spawn.c` | 10 | Throws a burst of count pairs of sparkle particles from just in front of pos (toward the camera), fanned within 60 degrees of the camera direction and rising. |
| `splash_emitter_draw.c` | 1 | Draw callback of the effect emitter: draws the splashes held in the moby's pvars. |
| `splash_emitter_flame_spawn.c` | 2 | Spawns one rising flame particle at a random spawn point, fading its color toward 0 beyond three quarters of the range. |
| `splash_emitter_random_point.c` | 2 | Picks a random spawn point for the emitter, inside its cuboid or around its own position. |
| `splash_emitter_splash_spawn.c` | 2 | Starts a splash in a free slot of the emitter's pool, with a random size and animation speed. |
| `splash_emitter_splashes_draw.c` | 1 | Draws each live splash as an upright, camera-facing strip of two quads, with its width and the two heights interpolated over the current animation stage. |
| `splash_emitter_update.c` | 1 | Update function of an effect emitter (probably splashes on a liquid surface). |
| `splitter_medium_glows_draw.c` | 1 | For two of the moby's points, offsets the point in the joint's frame and passes it to `fx_billboard_draw` with that point's settings. |
| `splitter_small_die.c` | 1 | Death handling: plays the moby's sound 0, clears the word, records the kill and clears flag 0x20. |
| `splitter_small_glows_draw.c` | 1 | For two of the moby's points, offsets the point in the joint's frame and passes it to `fx_billboard_draw` with that point's settings. |
| `spring_step_mp.c` | 1 | One step of a damped spring from current towards target, with *velocity as its state; returns the new value. |
| `spring_step_scalar.c` | 1 | Advances a damped spring one frame: damps the velocity, accelerates it towards the target and moves the value. c scales the damping around 1 and b is a frequency in units of 6 degrees. |
| `ssl_want.c` | 1 | Returns the word of an SSL connection: what it is waiting on (2 write, 3 read, 4 certificate lookup, as the error classification reads it). |
| `start_loading_splash_mp.c` | 1 | Starts the loading splash: stores the scene number, sets the fade to 1.0, the timer to 75 frames and the phase to 0, and picks a random background from 0x1A to 0x23. |
| `store_callback_result.c` | 1 | from rac2-decomp's func_002B6770, renamed |
| `strand_holder_update.c` | 3 | Update of a holder that carries a child moby. |
| `strand_obstacle_build_points.c` | 2 | Rebuilds the points of the obstacle's four strands each frame, from paths (optionally bending toward the hero) or as straight lines, then makes a second copy with random jitter and traveling waves added. |
| `strand_obstacle_draw.c` | 1 | from rac2-decomp's func_L03_0038AA20 |
| `strand_obstacle_init.c` | 1 | Fills the strand obstacle's pvars with defaults and colors, and converts its phase times from 60 to 50 frames a second. |
| `strand_obstacle_update.c` | 2 | Update of an obstacle made of four waving strands that blocks a route node. |
| `strand_paths_recenter.c` | 1 | Moves each of the obstacle's four paths so that its center sits at the offset stored in pvars. |
| `swingshot_anchor_update.c` | 2 | Unscrambles the byte-keyed value stored at q: gathers 8 bytes from a table picked by the key byte and the address, XORs them with the address and returns the second word; 0 when the key byte is 0. |
| `swingshot_claw_spawn.c` | 2 | Spawns the swingshot's claw moby (class 6369) for the weapon, at its attach point 0 and with its orientation, storing the weapon and f in the pvars. |
| `takeover_handler_call_first.c` | 1 | Calls the first handler of class 6625 with the argument. |
| `target_find_base_unit.c` | 11 | Fallback search of target_find for the Siege bases. |
| `target_registry_add.c` | 2 | Adds a unit (UID, team code) to the 40-entry target registry; the team sets the unit's +0xBE bits (0x10 for team 0, 0x08 for team 1, none otherwise). |
| `target_search_level.c` | 1 | Of the mobys it may look at, the closest to `ref_yaw` within range (the score `target_l01_score` gives); `enemies_only` skips the ones that aren't enemy targets. |
| `teleport_fade_spawn.c` | 1 | Teleports a moby with a fade, run by a new effect moby (class 0x1B10): turns the target's collision off, then fades it out, moves it to pos and rot and fades it in; a hidden target only fades in. vanish marks a fade that ends hidden. a4 to a7 are fade frame counts and a8 and a9 colors. |
| `teleporter_pad_l02_update.c` | 1 | Update function of what is probably a teleporter pad. |
| `teleporter_show_prompt.c` | 7 | Shows the prompt of a teleporter pad. |
| `teleporter_update.c` | 3 | Updates a teleporter pad. |
| `tfrag_occlusion_remap.c` | 4 | Sets each terrain fragment's occlusion index: translates it through the occlusion state's table, or, when the state's flag is clear, sets every fragment to 0x7F80 (probably always visible). |
| `tie_nearest.c` | 1 | Returns the index of the entry nearest to the object, taken from group idx; when that gives nothing (or idx is -1) it searches every group. |
| `tilt_towards_direction_mp.c` | 1 | Tilts an orientation by a damped spring: measures the angle between the matrix's up axis and the given direction, springs towards it around the matching axis and writes the result to angles, keeping its z value. |
| `timed_spawn_think.c` | 1 | A think that fires a random event, one console at a time: the shared time is cut into 10000 ms slices, one per client (up to 8); in its own slice, during the first 5000 ms, when none is running (pVar +0x10), at least 45000 ms have passed since the last (+4) and a 1 in 250 draw hits, it runs `check_send_request` (unless `check_event0_pending` says no). |
| `tipping_l03_platform_update.c` | 2 | Update of a tipping platform (probably): on the first frame records its facing and a point ahead of it; afterwards it turns toward that point and tips under the hero. |
| `titanium_bolt_count_pickup.c` | 1 | Counts one more pickup, then totals two per-level values over all 36 levels; the first time the first total reaches the second (probably collected against available) it sets a flag and shows message 4784. |
| `titanium_bolt_glow_draw.c` | 5 | Draws the bolt's four glow sprites on a line pointing away from the camera, turning each one and pulsing its color between two values. |
| `titanium_bolt_update.c` | 2 | Update function of what is probably a Titanium Bolt. |
| `tracer_impact_embers.c` | 1 | Bursts 15 ember particles from a point, thrown in random directions on the side facing (probably) the camera. |
| `transition_scene_load_mp.c` | 1 | Loads and sets up the level transition scene: reads and unpacks its data block for the transition type, uploads textures, registers the sky, moby classes, particle and effect textures, clears scratch tables and applies the scene's fog and view settings. |
| `transition_timed_step_mp.c` | 1 | Step callback of a transition screen: ticks its timer and sets the screen fade for the current frame of a 250-frame sequence with 12-frame fades. |
| `transport_update.c` | 11 | Updates a transport that carries the hero between its start position and y = 325. |
| `travel_trigger_update.c` | 1 | Update of a travel trigger. |
| `trigger_linked_light_enabled.c` | 1 | Returns whether the Base Light linked to this object (moby index in pVar +0x50) lets it work (base_light_targetable); 0 when it has no link. @param a0 the moby. |
| `trigger_set_conditions_met.c` | 2 | Tests the trigger conditions of set 0 or 1 (sel) in the moby's pvars: the tracked point is inside a shape group, a linked moby has been triggered or was killed within 7 units of the point, or a second linked moby is gone (its index is then cleared). |
| `triggered_blocker_update.c` | 2 | An invisible blocker that follows the moby's triggered flag: hidden with no collision at first, solid while triggered, and passable again once the flag clears. |
| `triggered_riser_update.c` | 1 | Update function of a triggered riser: it moves between its placed position and a lowered one near the ground, rising while its trigger is set and sinking otherwise, with a looping sound while it travels. |
| `two_heading_swivel_update.c` | 1 | Update of a moby that turns between two headings: state 1 swings back to its home yaw, state 2 swings to the yaw at pvars+8 and sets pvars+4 once there. |
| `uid_matches_local_target.c` | 1 | 1 when the second word of pair is the UID stored in `net_local_uid` (the target this console follows), or is -1 while `net_unowned_owner_uid` holds that UID; 0 when none is set. @return 1 or 0. |
| `unit_ref_refresh.c` | 3 | Keeps a cached pointer to a unit-table entry valid: clears it when the entry no longer has the UID, or is not active (+0x31 = 0, then the UID is cleared too); when the pointer is empty and the UID is set it looks the entry up again (guber_find_unit). @param p the cached entry pointer. @param id the UID. |
| `update_loading_splash_mp.c` | 1 | Per-frame update of the loading splash: fades in over 75 frames, holds until the timer ends, then fades out over 25 frames. |
| `utf8_next_char.c` | 1 | Decodes the UTF-8 character at str[*pos], advances *pos past it and returns it as 16 bits. |
| `uv_scroll_update.c` | 1 | Moby update that scrolls entry state->index of the table `uv_scroll_entries` (probably texture offsets) by the two speeds in its pvars each frame, wrapping the offsets. |
| `velocity_limit_damp.c` | 1 | Slow a velocity faster than `max`: scale it by 1 - `damp`, then shorten it by `drop` (to zero when it is shorter). |
| `vi_buf_begin_put_mp.c` | 8 | Returns, as up to two pointer and length pairs, the free space of the video input buffer, keeping two blocks in reserve. |
| `vi_buf_create_mp.c` | 1 | Creates the video input buffer over data (block_count blocks of 2 KB) with its DMA tag list and timestamp array, creates its semaphore and resets it. |
| `vi_buf_put_timestamp_mp.c` | 3 | Queues a timestamp entry for a span of video input data, skipping one with neither a PTS nor a DTS. |
| `vidcomic/thrower_projectile_update.c` | 2 | Update function of a thrown projectile that homes on its target and then flies back to its owner. |
| `vidcomic/vidcomic_aim_angle.c` | 1 | Returns the aim angle in radians of the vid-comic hero's current aiming sequence (0, +-pi/4 or +-pi/2, only in state 0xA3), mirrored when he faces the other way. |
| `vidcomic/vidcomic_arc_hazard_init.c` | 1 | Initialises the arcing hazard: saves its start and target points, resets the cycle and progress history, spawns the trail segments, fills the particle color and coordinate tables and sets up the emitter. |
| `vidcomic/vidcomic_arc_hazard_trail.c` | 1 | Places the hazard's trail segments at older points of its arc with fading opacity, then spawns particles from the emitter while it is in view. |
| `vidcomic/vidcomic_arc_history_push.c` | 1 | Shifts the hazard's history of progress values along by one and stores value as the newest. |
| `vidcomic/vidcomic_arc_particle_update.c` | 1 | Particle update for the hazard's emitter: a new particle starts at a random spot round the hazard and drifts towards an older point of the arc; every tick it moves, fades, spins and changes size. |
| `vidcomic/vidcomic_arc_point.c` | 1 | Computes the point at progress t on the hazard's arc: x and z are interpolated from start to target with a parabolic rise, and the first angle of out2 swings with t. |
| `vidcomic/vidcomic_attached_glow_update.c` | 1 | Particle update callback that keeps a sprite on the emitting moby: it sets the position from that moby, grows the size as the particle ages and fades the color. |
| `vidcomic/vidcomic_award_time_skill_point.c` | 1 | Awards the current vid-comic level's time-trial skill point when the final time (in frames) is within that level's limit; levels 31-35 have one. |
| `vidcomic/vidcomic_ball_damage.c` | 4 | Builds a damage record for the attacker and applies ball damage at the given joint, or at the given position (the moby's own when none), then reports any hits. |
| `vidcomic/vidcomic_body_move.c` | 1 | Moves a body with velocity mv under gravity along axis: checks for ground, damps sideways and falling speed past their limits, collides a sphere with the world and the moby touched, and updates pos. |
| `vidcomic/vidcomic_bomb_find_target.c` | 1 | Finds what the bomb should home on: the nearest visible one of four recently noted targets, else the nearest visible class 0x1946 moby in range. |
| `vidcomic/vidcomic_bomb_move.c` | 1 | Moves the bomb: homes on a target until its first bounce, spins, and on contact either explodes (when the moby hit is not a platform or class 0x1B1C) or bounces off with damping; without contact gravity pulls it down. |
| `vidcomic/vidcomic_bomb_spawn.c` | 9 | Spawns a vid-comic bomb (class 0x1678) lobbed at the given angle. |
| `vidcomic/vidcomic_bomb_update.c` | 1 | Update of the vid-comic bomb. |
| `vidcomic/vidcomic_boss_init.c` | 1 | Initializes the boss: resets its timers, sound slot and path state, finds the arena moby (class 0x1B55) and records its own position as the body's center. |
| `vidcomic/vidcomic_boss_next_path.c` | 1 | Picks the boss's next path from one of two groups of splines, alternating between the groups: a random one, or the group's last one on the final pass of the cycle. |
| `vidcomic/vidcomic_boss_path_heading.c` | 2 | Returns the wrapped heading from one point to another in the x-z plane, measured with the orientation flipped according to the direction of the current path (`vidcomic_boss_path_runs_rightwards`). |
| `vidcomic/vidcomic_boss_rain_attack.c` | 1 | The boss's rain attack: over a fixed time it drops projectiles from the top of the arena into up to eight randomly ordered columns, more of them as the attack goes on, while a sound plays. |
| `vidcomic/vidcomic_boss_remove.c` | 2 | Removes the boss: detaches its 31 joint layers and forgets the thrown-off pieces. |
| `vidcomic/vidcomic_boss_select_arena_parts.c` | 1 | Swaps which entries of the arena moby's part table are on: with reset set, the entry at iE0 gets 1 and the others (iE4, 8 and 14) get 0; otherwise the reverse. |
| `vidcomic/vidcomic_boss_spline_point.c` | 2 | Writes to out the point at fraction t (0 to 1) along the moby's current spline, using a cubic through the four surrounding points. |
| `vidcomic/vidcomic_boss_wriggle_point.c` | 5 | Writes to out the point at fraction t of the boss's path, pushed sideways by a sine wave that varies with the distance along the path, so that the body wriggles. |
| `vidcomic/vidcomic_camera_moby_update.c` | 1 | Update of the vid-comic camera controller moby: in state 0 clears its smoothing state and the 32 camera zone offsets, turns on the clamp that keeps the hero in view, and moves to state 1. |
| `vidcomic/vidcomic_camera_position.c` | 1 | Computes the vid-comic camera position: blends the positions of the camera zones the hero is in by depth and weight, springs towards the result, keeps the hero within the view's margins, applies an optional override moby and one-shot x and z limits, and writes it to both vectors. |
| `vidcomic/vidcomic_camera_set_basis.c` | 4 | Sets a camera's rotation matrix from the two stored direction vectors: row 0 from `vidcomic_camera_row0_dir`, row 2 from `vidcomic_camera_row2_dir`, both normalized, and row 1 as their cross product. |
| `vidcomic/vidcomic_cast_and_push.c` | 1 | Casts a ray from h above the position along dir for len (plus a margin). |
| `vidcomic/vidcomic_collect_token.c` | 9 | Collects a token moby: a class 0x1B30 bundle counts as ten tokens, any other as one. |
| `vidcomic/vidcomic_conveyor_carry_hero.c` | 2 | While the hero stands on this moby, sets his x carry for the frame to `vidcomic_conveyor_speed` per second (1/50 s step), positive when the moby's angle is within 90 degrees of `vidcomic_conveyor_heading` and negative otherwise; probably a conveyor. |
| `vidcomic/vidcomic_conveyor_platform_update.c` | 2 | Update of a one-way platform on a clock: it travels from start to end (state 0x11), moves on the end point while shrinking to nothing (0x12), then grows back at the start (0x10). |
| `vidcomic/vidcomic_crawler_effects.c` | 5 | Common crawler step: in view it emits effects chosen by level (flame on levels 30 and 34, debris on 35), damages what it touches while searching or crawling, and switches to state 0x42 once it leaves the view if flag bit 0 at pvars+0x68 is set. |
| `vidcomic/vidcomic_crawler_push_out.c` | 1 | If the crawler's sphere overlaps the world, pushes it out to its radius from the contact point and points its heading at the contact. |
| `vidcomic/vidcomic_crawler_spawn_flames.c` | 1 | Emits two flame particles at the crawler with jittered positions and random velocities, using a second set of tuning values when it is in state 3. |
| `vidcomic/vidcomic_debris_burst.c` | 1 | Bursts a landed lump into a random number of smaller ones, thrown back against its velocity and spread to either side. |
| `vidcomic/vidcomic_debris_fly.c` | 1 | Falling/moving prop: advances its height by its speed, drops itself when it leaves the world, turns toward its heading and, on hitting the ground/hit target, snaps to the hit point and switches state. |
| `vidcomic/vidcomic_debris_spawn.c` | 2 | Spawns a lump of debris (class 6948) with a velocity, damage, a delay before it can hit, an owner it ignores, gravity, a collision radius and a spin, with a random starting angle. |
| `vidcomic/vidcomic_debris_update.c` | 2 | Update of a falling lump of debris: flies until it lands, then does area damage, starts the dust emitter and fades out before removing itself. |
| `vidcomic/vidcomic_enemy_debris_spawn.c` | 1 | Throws the moby's debris pieces, with a velocity of 0.75 times the one at the start of its pvars. |
| `vidcomic/vidcomic_enemy_explode_effects.c` | 2 | Spawns the explosion of a vid-comic enemy: a light flash of debris, a glow, `vidcomic_enemy_explode_sprite_count` random sprites, and a burst on each of the moby's collision shapes (spheres when the second vector's w is 0, otherwise a random point between the two ends). |
| `vidcomic/vidcomic_enemy_glow_spawn.c` | 1 | Draws the glow at an offset point of the moby: two particles whose size, opacity and color grow as the offset points towards negative y (probably towards the camera). |
| `vidcomic/vidcomic_enemy_goal_x.c` | 1 | Returns the x a walking enemy should head for (its patrol target, or the hero's x when chasing), stopped short of another enemy of class 0x1644 found in the way. |
| `vidcomic/vidcomic_enemy_init_patrol.c` | 2 | Initializes the enemy's movement: records its spawn point as the target, looks up its two cuboids, and places the two patrol end points on the ground at the left and right edges of the first one. |
| `vidcomic/vidcomic_enemy_knocked_update.c` | 1 | State 6 of the vid-comic enemy (knocked flying): moves it as a colliding sphere while it spins, and kills it on a wall hit or when its random timer runs out. |
| `vidcomic/vidcomic_enemy_left_area.c` | 2 | Returns 1 if the moby is more than r outside its cuboid in x or z, but never during the level's first six frames. |
| `vidcomic/vidcomic_enemy_patrol_x.c` | 1 | Returns the x the enemy should patrol to next: a random point between it and the left or right side of its cuboid, chosen by which way it faces (its own x if it has no cuboid). |
| `vidcomic/vidcomic_enemy_resume_behavior.c` | 1 | Returns the enemy to the state for its behavior mode: 0 walks (state 2), 1 goes to state 8 and 2 idles (state 9). |
| `vidcomic/vidcomic_enemy_run_to_target.c` | 1 | Eases the enemy's x velocity towards its target x, aiming a little past the target (0.9 times overshoot, on the far side) so that it does not slow down before reaching it. |
| `vidcomic/vidcomic_enemy_sees_hero.c` | 1 | Returns 1 if the hero is within range of the moby in x and z and the moby is facing that way. |
| `vidcomic/vidcomic_enemy_set_state.c` | 1 | Puts the vid-comic enemy into a state and blends in that state's animation unless it is already playing; states 0x42, 4, 5 and 7 also set the word to 1.0. |
| `vidcomic/vidcomic_enemy_shot_spawn.c` | 1 | Spawns a moby of class 0x15AD (a projectile) at the given position, flying along the given direction and facing it, on behalf of owner, with a lifetime of 333 frames. |
| `vidcomic/vidcomic_enemy_spawn.c` | 5 | Spawns a vid-comic enemy (class 0x1644, 1.5 times size) at pos with cuboid a1 and returns it, or 0 if no moby slot is free. |
| `vidcomic/vidcomic_enemy_switch_patrol_end.c` | 2 | Retargets the enemy to whichever of its two patrol end points is farther from its current target. |
| `vidcomic/vidcomic_enemy_update.c` | 3 | State machine of a vid-comic enemy: it sleeps until triggered, falls and lands, waits, turns, patrols within its cuboid, chases the hero along x, attacks, reacts to hits and dies. |
| `vidcomic/vidcomic_enemy_wait_update.c` | 1 | States 0 and 4 of the vid-comic enemy: on entry gives the moby class 0x1C1A and its scale, then turns it to face according to the word at pvars+0x4C (0 by velocity, 1 by the hero's side, 2 along its heading) and switches to state 0x42 when triggered. |
| `vidcomic/vidcomic_exit_child_spawn.c` | 3 | Spawns a class 0x1E79 child moby with the parent's position, rotation and color, sets up its pvars and puts it in state 4; returns it, or 0 if none is free. |
| `vidcomic/vidcomic_exit_fade_hero.c` | 1 | State 2: fades out the hero, his attached moby and itself while the timer runs, updating the particle emitter. |
| `vidcomic/vidcomic_exit_sparkle_update.c` | 2 | Particle callback for the sparkles on the hero: a new particle is placed on the hero's model with a random rise speed, lifetime and size; each tick it then advances, rises once its delay is over, fades out and grows. |
| `vidcomic/vidcomic_exit_update.c` | 1 | Update of the vidcomic moby that fades the hero out and in (probably a teleporter or level exit): runs the handler for its state, and in state 0 initializes it and moves to state 5. |
| `vidcomic/vidcomic_exit_wait_hero.c` | 2 | State 5: spawns a child every few ticks and updates the particle emitter. |
| `vidcomic/vidcomic_explosion_flash.c` | 6 | Spawns the flash of an explosion at a point: `vidcomic_explosion_sprite_count` scattered sprites and five layered fading sprites. |
| `vidcomic/vidcomic_explosion_particle_update.c` | 2 | Particle update callback for the burst left by the exploding shot. |
| `vidcomic/vidcomic_explosion_spawn.c` | 1 | Spawns the explosion effect moby (class 0x1D71) a little below the position (by `vidcomic_explosion_spawn_y_offset` in y), with its four starting alphas and the given value in pvars+2. |
| `vidcomic/vidcomic_falling_bomb_update.c` | 1 | Update of a falling explosive: state 0 applies gravity and moves it until it strikes something while moving towards the contact point, or leaves the view; state 1 damages what is around, spawns an explosion and removes it. |
| `vidcomic/vidcomic_find_ledge.c` | 1 | Looks for a ledge in front of the vid-comic hero: probes ahead for a grabbable surface, checks there is room, then steps along it to find the edge. |
| `vidcomic/vidcomic_fireball_explode.c` | 2 | Fireball explosion state: on entry it starts a countdown and plays a sound; each frame it deals ball damage and emits particles, and removes the moby when the countdown ends. |
| `vidcomic/vidcomic_fireball_init.c` | 1 | Initialises a fireball: staggers the timers of its 16 trail parts across the trail life, gives them random colors, and sets up its two particle emitters once. |
| `vidcomic/vidcomic_fireball_move.c` | 3 | Moves the fireball by its velocity and acceleration (unless `vidcomic_fireball_frozen` is set) and tests a sphere against the world. |
| `vidcomic/vidcomic_fireball_spawn.c` | 3 | Spawns a vid-comic fireball (class 0x15C6) at a position, flying at the given angle in the x-z plane. |
| `vidcomic/vidcomic_fireball_trail_draw.c` | 1 | Draw callback for the fireball's 16-part trail: each part is placed back along the velocity by how long ago it was born, and drawn as two billboards plus a screen-distorting quad, sized and colored by its age. |
| `vidcomic/vidcomic_fireball_update.c` | 1 | Update of the vid-comic fireball. |
| `vidcomic/vidcomic_flame_particle_update.c` | 1 | Particle update callback for a flamethrower flame. |
| `vidcomic/vidcomic_flame_trail_particle_update.c` | 2 | Particle update callback for the particles a flame leaves behind. |
| `vidcomic/vidcomic_flamethrower_fire_puff.c` | 2 | Every tenth frame, spawns a fire puff near the nozzle, thrown in a random direction. |
| `vidcomic/vidcomic_flamethrower_nozzle_effects.c` | 1 | Emits the puffs and sparks at the flamethrower's nozzle from a spawn position and a flame velocity, offset to a random side. |
| `vidcomic/vidcomic_flamethrower_remove.c` | 1 | Shuts the flamethrower down: stops its sound if the slot still belongs to the hero and is playing, then removes the moby. |
| `vidcomic/vidcomic_flamethrower_spawn.c` | 1 | Spawns the flamethrower moby at the given moby's position, runs its first update and returns it (0 if no moby slot is free). |
| `vidcomic/vidcomic_flamethrower_update.c` | 2 | Update for the moby that runs the vid-comic flamethrower while it is firing: sets it up on the first frame, then counts frames and emits the flames. |
| `vidcomic/vidcomic_hero_segment_damage.c` | 1 | Damages the hero if he is within f13 (plus his height term) of the line segment between two points on moby a0. |
| `vidcomic/vidcomic_hero_start_update.c` | 1 | Update function that acts once, in state 0: calls `vidcomic_camera_start` with the up and Y axes and a value of 15, starts sound or event 154 (mode 5), records the moby numbered by pvars[0] in the hero data, and moves to state 1. |
| `vidcomic/vidcomic_hud_create.c` | 3 | Builds the vid-comic HUD as GUI elements under the root 0x100011: the weapon and ammo panel, the token counter, three bars, the health bar with ten segments and the timer. |
| `vidcomic/vidcomic_hud_update.c` | 1 | Refreshes the vid-comic HUD from the current state: weapon icon and ammo, token counts, the three bars, health segments and the level time, with short pop animations when ammo or the token count changes and time colored against the level's targets. |
| `vidcomic/vidcomic_is_facing_hero.c` | 2 | Returns 1 if the moby's yaw is within c of the direction towards the hero's side along x (b when the hero is to its right, else a). |
| `vidcomic/vidcomic_l30_enemy_update.c` | 7 | Update of a vid-comic enemy (classes 0x1946 and 0x1C1A): places the moby one radius from its collision center along its tilt, runs the handler for its state, then handles hits and the hero. |
| `vidcomic/vidcomic_l31_camera_update.c` | 1 | Computes the side-view camera position for a vid-comic level: x and z are fixed, follow the hero or hold according to the settings' modes, the distance in y widens with the cuboid, and the result is eased from the previous position with a dead zone. |
| `vidcomic/vidcomic_l31_enemy_set_state.c` | 1 | Puts a vid-comic enemy into state a1 and starts the matching animation, speed and sound. |
| `vidcomic/vidcomic_l31_shot_spawn.c` | 1 | Spawns a vid-comic shot (class 0x18C5) at a position with a velocity, an acceleration taken from x and z of accel, four colors, a primary flag, a damage value, a fragment speed and a scale. |
| `vidcomic/vidcomic_l31_shot_update.c` | 1 | Update of the vid-comic shot (class 0x18C5): flies under its acceleration, damaging what it passes, and bursts when it hits something or its timer runs out. |
| `vidcomic/vidcomic_level31_arena_update.c` | 1 | Level 31 event: when the hero enters a cuboid, locks him into the screen for a timed section (a warning, then 600 frames) by cancelling movement past the view's edges and re-weighting entries in another moby's pvars (probably the camera), then releases him. |
| `vidcomic/vidcomic_level31_init.c` | 1 | Level 31 start-up: plays the level's opening scene unless its seen bit is already set, and marks the controller as waiting for it. |
| `vidcomic/vidcomic_level32_init.c` | 1 | Level 32 start-up: resets the level's event state, then plays the level's opening scene unless its seen bit is already set, and marks the controller as waiting for it. |
| `vidcomic/vidcomic_level32_update.c` | 1 | Level 32 events: triggers one moby after another has been gone for 100 frames, shows a help message in a cuboid, plays a sound while the hero is in state 0xAD, and hands him weapon 3 with 20 ammo if he is in a second cuboid during the first frames. |
| `vidcomic/vidcomic_level33_update.c` | 2 | Level 33 events: while the hero is in one of four cuboids, copies that cuboid's value to D_L30_001DDAE0; shows a help message in another cuboid. |
| `vidcomic/vidcomic_level34_update.c` | 2 | Level 34 event: when the hero enters the cuboid at pvars +0x44, shows a help message once. |
| `vidcomic/vidcomic_level35_init.c` | 1 | Level 35 start-up: triggers the moby named at the start of pvars if there is one, then plays the level's opening scene unless its seen bit is already set. |
| `vidcomic/vidcomic_level35_update.c` | 1 | Level 35 event: during the first 30 frames, if the hero is within 10 units of the moby named at pvars +4, hides it and stops its sounds. |
| `vidcomic/vidcomic_level36_check_targets.c` | 2 | Level 36 event: when either watched moby reaches state 0x42 for the first time, flags that event and starts a 500-frame iris transition. |
| `vidcomic/vidcomic_level36_iris_update.c` | 1 | Level 36 routine for controller state 1, the iris transition after a target is destroyed. |
| `vidcomic/vidcomic_level_check_pickups.c` | 3 | Per-frame interactions of the hero with a vid-comic level: collects tokens within reach, triggers a moby once all are collected, gives the level's health upgrade on touch and saves a checkpoint when the hero enters its cuboid. |
| `vidcomic/vidcomic_level_init.c` | 1 | Initialises a vid-comic level for its controller moby: resets the hero's health, numbers the tokens and checkpoints, restores the last checkpoint if there is one, finds the special mobys and resets the HUD state. |
| `vidcomic/vidcomic_level_take_request.c` | 1 | Takes a pending level request from the byte at `story_flags` + 0x52 and clears it: 1, 2 or 3 put the controller in state 5 (completion), 4 or 2. |
| `vidcomic/vidcomic_level_update.c` | 1 | Update for the moby that runs a vid-comic level (levels 30-36). |
| `vidcomic/vidcomic_light_update.c` | 2 | Keeps a dynamic light on an object: in view it allocates the light if needed and updates its position, size and color; out of view it frees it. |
| `vidcomic/vidcomic_melee_hit.c` | 1 | Runs the hit of the vid-comic hero's melee attack while he is in state 0x9D (or the object at hero +0x1AC0 has 0x21): plays sound 7 on a cue frame and, while the animation frame is inside the attack row's window, damages what is at the point beside his hand. |
| `vidcomic/vidcomic_melee_window_active.c` | 11 | Returns 1 while the vid-comic hero's melee attack (state 0x9D, or the object at hero +0x1AC0 in mode 0x21) is inside the hit window of its attack row, else 0. |
| `vidcomic/vidcomic_menu_start.c` | 1 | Start callback of the five-entry selection screen with best times (probably the vid-comic menu): builds the frame, five framed pictures from class 0x18E2's table, the preview and text lines, and preselects the first entry that is available but not yet marked in `story_flags` +0x54. |
| `vidcomic/vidcomic_menu_update.c` | 1 | Per-frame update of the five-entry selection screen (probably the vid-comic menu). |
| `vidcomic/vidcomic_missile_move.c` | 1 | Moves the shot by its velocity and checks it against the world with a sphere. |
| `vidcomic/vidcomic_missile_remove.c` | 1 | Releases the shot's light (the handle at pvars +0x10) and removes the moby. |
| `vidcomic/vidcomic_missile_trail.c` | 2 | Spins the flying shot and emits its trail: two particle streams, each fed by its own accumulator so that the rate can be fractional. |
| `vidcomic/vidcomic_missile_update.c` | 1 | Update for a vid-comic exploding shot. |
| `vidcomic/vidcomic_motion_reset.c` | 1 | Resets a motion record: position copied from the moby, velocity zeroed and the flags word cleared. |
| `vidcomic/vidcomic_muzzle_point.c` | 1 | Writes to out the point the vid-comic hero's shot starts from: a fixed distance from his position along the aim angle, raised by a height that differs in state 0xA3. |
| `vidcomic/vidcomic_periodic_timer.c` | 1 | Periodic trigger on the frame counter: returns 1 when the frame is in the first a2 frames of a period of a0 (offset a1) and a2 frames have passed since the last firing kept in *a3, which it updates. |
| `vidcomic/vidcomic_pickup_glow_draw.c` | 1 | Draw callback for a pickup: a spinning camera-facing glow at its attachment point in the color of its type. |
| `vidcomic/vidcomic_pickup_glow_point.c` | 2 | Writes the world position of a pickup's glow point, which model point being chosen by its type (pvars+0x14). |
| `vidcomic/vidcomic_pickup_sparkle_update.c` | 1 | Update for a pickup's sinking sparkle particles: starts just above the glow point, then drifts down, cycles its frame and fades out. |
| `vidcomic/vidcomic_pickup_streak_update.c` | 1 | Update for a pickup's streak particles: a line segment pointing out from the glow point at a random angle, whose ends move outward with age and are colored by their distance from the center. |
| `vidcomic/vidcomic_piece_group_spawn.c` | 1 | Spawns a class 7383 moby at the first of a list of mobys and stores the count and settings in its pvars; for filled slots, entries of the list are appended to its own list by random chance. |
| `vidcomic/vidcomic_platform_glow_draw.c` | 1 | Draw callback for a platform's glow: builds a rectangle around the platform facing the camera, draws it once with effect texture 0x3B and then as a 7 by 7 grid that resamples the screen with a ripple, probably a heat-haze or hologram distortion. |
| `vidcomic/vidcomic_platform_init.c` | 1 | Initialises a vid-comic platform: stores its start point and end point (the cuboid at pvars+0x16C), enters the first state for its kind (pvars+0x168), adds it to the platform list when pvars+0x1B2 is set, and sets up the two shared particle emitters once. |
| `vidcomic/vidcomic_platform_particle_update.c` | 2 | Update for the platform's swirl particles: each sits at a random angle and radius around the platform's center, turns as it ages, and fades in until pvars fraction f14 of its life and then out. |
| `vidcomic/vidcomic_platform_post_update.c` | 1 | Common per-frame update of a vid-comic platform: applies its transform, fires the one-shot trigger at pvars+0x19C once the hero stands on it, clears or sets bit 0 of pvars+0x6C from the hero's x relative to the platform's two edges, and records whether the hero is on it (pvars+0x1B8). |
| `vidcomic/vidcomic_point_in_view.c` | 1 | Returns 1 when a point is inside the vid-comic camera's view, allowing the given margin (1 is the screen edge). |
| `vidcomic/vidcomic_projectile_spawn.c` | 1 | Spawns the projectile moby (class 0x1F01) at a position with a velocity and a life of `vidcomic_projectile_life` frames. |
| `vidcomic/vidcomic_projectile_update.c` | 1 | Update of a vid-comic projectile: moves it by the velocity in its pvars and damages what it touches, with a radius that goes from one tuning value to another over its life; removes it when its timer ends. |
| `vidcomic/vidcomic_push_hero_out.c` | 1 | Keeps the hero from overlapping an upright body at pos (height a, half-width tapering from b): pushes him along x, stopping at walls, at most once per frame. |
| `vidcomic/vidcomic_respawn_or_remove.c` | 2 | Handles a defeated vid-comic actor: removes it if bit 1 of its motion flags is set or bit 0 is clear (returns 1); otherwise puts it back at its saved position, hidden and silent, and returns 0. |
| `vidcomic/vidcomic_ripple_screen_uv.c` | 1 | Projects a world point to screen texture coordinates, adds a ripple that depends on the point's grid position and on time and dies out as progress reaches 1, and clamps both coordinates to 0..1. |
| `vidcomic/vidcomic_rocket_platform_update.c` | 1 | Update of a platform that shakes when stood on (state 8), accelerates to its end point (6), explodes and disappears (7), grows back at the start (10) and waits for the hero again (9). |
| `vidcomic/vidcomic_rocket_trail_effects.c` | 1 | Calls `vidcomic_rocket_fire_trail`, `vidcomic_rocket_sparks` and `vidcomic_rocket_glow` on the same moby. |
| `vidcomic/vidcomic_shot_emit_particles.c` | 1 | Emits the shot's trail: sprite particles at the rate accumulated in pvars+0x2C, and on random frames a pair of counter-rotating sparkles. |
| `vidcomic/vidcomic_shot_init.c` | 2 | Initializes a shot: sets its scale (smaller for secondary shots, which also lose their collision and sounds) and two parameters of its pvars. |
| `vidcomic/vidcomic_shot_light.c` | 1 | Keeps the light that travels with a shot at its position, pulsing its color between two of the shot's colors. |
| `vidcomic/vidcomic_shot_light_update.c` | 1 | Pulses the shot's light color between its two colors and keeps the light at the shot. |
| `vidcomic/vidcomic_shot_particles.c` | 1 | Emits the shot's two particle streams while it is in view: sparks scattered along and across its path, and a second puff around it that drifts with its velocity. |
| `vidcomic/vidcomic_shot_spawn.c` | 1 | Spawns a vid-comic shot (class 0x1614) at a position with the given velocity, shooter, two light colors and damage, facing the way it flies. |
| `vidcomic/vidcomic_shot_update.c` | 1 | Update of a vid-comic shot: flies along its velocity until it hits the world or its timer runs out, damages what it hits unless that is its shooter or a moby of class 0x15F9, then removes itself and its light. |
| `vidcomic/vidcomic_shuttle_platform_update.c` | 1 | Update of a platform that shuttles between its two end points. |
| `vidcomic/vidcomic_spawner_choose.c` | 1 | Returns the index of the spawner entry to use next, by mode: 0 cycles through the entries, repeating each by its weight; 1 is a weighted random pick; 2 picks at random among the entries on one side of the hero or the other. |
| `vidcomic/vidcomic_spawner_update.c` | 2 | Update of a vid-comic spawner: while the hero is inside its trigger shape, spawns entries on a repeating schedule with per-entry delays. |
| `vidcomic/vidcomic_steer_towards_x.c` | 1 | Steers a velocity along x towards a point short of target x by a standoff scaled by y, on the moby's side of the target. |
| `vidcomic/vidcomic_target_on_level.c` | 1 | Returns 1 if the point's height is below the moby's z plus a margin, so the hero is not far above it. |
| `vidcomic/vidcomic_thrower_init.c` | 1 | Initialises the throwing enemy's variables: scaled radius default, health, motion record and default throw speeds. |
| `vidcomic/vidcomic_thrower_set_state.c` | 2 | Puts the throwing enemy into state arg and starts the matching animation and playback speed; hurt and dying states also push the animation on by one step. |
| `vidcomic/vidcomic_thrower_update.c` | 2 | State machine of a throwing vid-comic enemy: waits, turns to face the hero, throws a projectile on a timer, flinches when hit and dies, after which it is removed or reset. |
| `vidcomic/vidcomic_thrower_upkeep.c` | 1 | Per-frame upkeep of the throwing enemy: applies hits (class 0x15C6 kills at once) with knockback, cancels a held throw, drives its joint layers and pushes the hero out of its body. |
| `vidcomic/vidcomic_thrown_bomb_update.c` | 2 | Update of a thrown or rolling explosive in a vidcomic level (probably). |
| `vidcomic/vidcomic_timed_platform_update.c` | 1 | Update of a platform on a fixed clock: it travels out over the move time, holds, travels back and holds again, offset by its own phase (pvars+0x188). |
| `vidcomic/vidcomic_titanium_bolt_follow_hero.c` | 2 | Holds the object at an orbiting position next to the hero, easing its angle, distance and size, and emits sparkle particles around it. |
| `vidcomic/vidcomic_token_bolt_reward.c` | 1 | Returns the bolts earned for a number of tokens collected in this level. |
| `vidcomic/vidcomic_trail_shot_step.c` | 3 | Moves the moby one step by the x and z velocity in its pvars, while three values at pvars +0x10 grow towards their limits. |
| `vidcomic/vidcomic_trail_shot_update.c` | 1 | Update of a moving vidcomic moby: state 0 sets it up, state 1 moves it until it hits something, and state 2 fires an effect on entry and then runs `annihilator_v5_update`. |
| `vidcomic/vidcomic_triggered_emitter_particle_update.c` | 2 | Per-particle update callback of the vid-comic 1 emitter (particle, emitter state): on a particle's first frame places it at the anchor with a random outward velocity and colour; every frame fades its alpha with age/life, moves it and sets its size. |
| `vidcomic/vidcomic_turn_to_hero.c` | 2 | Turns a moby's yaw towards a or b, whichever faces the hero's side along x; returns 1 once it is within tolerance f. |
| `vidcomic/vidcomic_update_piece_lights.c` | 3 | Keeps each of up to 8 piece lights on its moby, and removes the light when the moby is gone or hidden. |
| `vidcomic/vidcomic_vanishing_platform_update.c` | 1 | Update of a disappearing platform. |
| `vidcomic/vidcomic_weapon_fire.c` | 7 | Fires the vid-comic hero's weapon: marks him as firing, starts the firing animation for his state, animates the held moby and creates the shot for the current weapon type. |
| `vidcomic/vidcomic_weapon_pickup_init.c` | 1 | Initialises a weapon pickup: sets up the two particle emitters once, sets model and scale from its type (removing it for a bad type or no ammo), scales the respawn time by 5/6 and sets its angles. |
| `vidcomic/vidcomic_weapon_pickup_spawn.c` | 1 | Spawns a class 0x1677 moby at the given position, stores the four settings in its pvars and plays its first sound. |
| `vidcomic/vidcomic_weapon_pickup_update.c` | 1 | Update of a vid-comic weapon pickup. |
| `vr_course_moby_is_ready.c` | 1 | Returns whether the byte of the moby is 1. |
| `vu1_add_vif_code.c` | 1 | Appends an empty DMA tag to the packet at `dma_packet_cursor` whose last word is the given VIF code. |
| `water_ambusher_splash_spawn.c` | 1 | Spawns a splash at a position: sixteen falling drops and sixteen ripples at the height `water_ambusher_splash_height` + 0.05. |
| `water_ambusher_update.c` | 1 | Update of a creature that probably lurks in water: it wanders under its path points, leaps up when the hero is at its height, takes hold of him, and drags him under, ending in his death. |
| `water_splash_spawn.c` | 1 | Spawns a water splash below a moby at ground height: a ring, five ripples and forty falling drops. |
| `water_surface_update.c` | 12 | Update of a water surface moby: unless the camera is outside its optional cuboid, sets it up on the first frame and queues its draw, except while the camera is inside either of two excluding cuboids. |
| `water_tile_find.c` | 68 | Returns the index of the water tile under the point (x, y, z), or -1. |
| `whip_link_hit_sparks.c` | 1 | Throws three embers from position, fanned around the bearing towards the camera, with a texture picked by the Plasma Whip's level. |
| `zap_paths_update.c` | 1 | Rebuilds the zap's lightning paths when their timers expire: a 10-point curve from the zap to its target, and three randomly jittered copies of it. |
| `zapper_common_update.c` | 5 | Common per-frame work of the zapper enemy before its state logic: setup, looped sound, hit reactions, infection and target search. |
| `zoom_scaled_distances_set.c` | 1 | Sets three distances (probably level-of-detail limits) from the zoom: 0.62 divided by the field of view, held between 1 and 4, or 1 when `ignore_zoom` is nonzero. |

## `src/boot_elf/text/gameplay/`

| File | Functions | What it has |
|---|---:|---|
| `game_mode_is_pending.c` | 1 | Returns whether the pending game mode change is to the given mode. |
| `game_mode_push.c` | 3 | Requests a change to game mode new_mode with two arguments for it; push 1 keeps the current mode on a stack to return to. |
| `level_frame_count.c` | 3 | Per-frame counters: counts how long the sticks and buttons have been idle, advances the frame count, adds a frame to this level's bolt-rate total while the rate is on and the player was active in the last 750 frames, and resets D_001D9110 when a frame was skipped. |
| `level_load_past_step_2.c` | 2 | Returns 1 when the flag at `transition_load_started` (set when a level transition starts) is nonzero and the background load has reached step 2. |
| `level_name_format.c` | 9 | Returns 0. |
| `mission_changed_get.c` | 5 | Returns the flag that records whether a mission state changed (`mission_changed_flag`). |
| `mission_slot_empty.c` | 18 | Returns whether a mission list slot is empty (its first byte, level plus one, is 0). |
| `mission_table_select.c` | 3 | Makes the level's mission table the current one (`mission_table_current`). |
| `new_game_keep_progress.c` | 1 | Restarts the game while carrying progress over (probably Challenge Mode): copies the items, XP, mods, ammo tables, skill points, shop stock and settings that are kept, reloads the new-game data, then writes them back. |
| `request_level_change.c` | 1 | Requests a change to the given level, after remapping it. |
| `savegame_reset_to_new_game.c` | 1 | Resets progress for a new game: reads the initial save image from disc and unpacks it, keeping the 0xBC bytes at `display_is_50hz` (probably the player's settings). |
| `scene_chunk_start_actors.c` | 2 | Decompresses a scene block and creates or reuses one moby for each actor in it (class 0 uses an existing moby), then points each moby and its class at that actor's animation data. |
