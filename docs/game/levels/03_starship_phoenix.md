# Starship Phoenix (level 3)

The ship that the hero returns to between missions. It has no enemies in its story part, but the VR deck runs enemy
waves for training and rewards, the vid-comic console starts the vid-comics, and the crew walk, talk and look at the
hero. Many objects only stand here after a story flag is set.

Missions, by their texts on the disc **(data)**:

- Play vid-comic Episode Five
- Get to the bridge

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/03_starship_phoenix/` (83 files: camera 1, collision 1, enemies 7, gameplay 64, hero 1, moby 3, system 1, ui 2, weapons 2).
The pvars of its classes are in [`include/pvars/starship_phoenix.h`](../../../include/pvars/starship_phoenix.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 6336 | `beam_emitter_update` | 12 | Update of a moving beam emitter: aims at its target moby and fires or draws its beam, then moves itself along a spline or towards a cuboid, either looping or easing back and forth. |
| 6346 | `moby_motion_and_light_update` | 4 | Keeps data in pvars in step with a moving, turning moby: passes its movement and old and new rotation to `moby_record_motion` and `tie_follow_moby`, then remembers the current position and rotation. |
| 6366 | `patroller_update` | 6 | Update of a patrolling character that carries a second moby: walks its path, turns back to keep clear of a watched moby, keeps order with another patroller, and pauses when something is in its way. |
| 6370 | `vidcomic_console_update` | 1 | Update of the vid-comic console (probably): pays out bolts and first-time rewards after an issue, then runs the states for using it, its messages, the issue menu and starting a level. |
| 6372 | `fade_out_on_trigger_update` | 1 | Update of a moby that fades away when triggered: once faded out it loses collision, is hidden and its sounds stop. |
| 6380 | `challenge_spawner_update` | 8 | Update of an enemy spawner platform: it sinks into the floor, is loaded, rises with the new enemies and shows electric arcs and flashes. |
| 6436 | `phoenix_trigger_relay_update` | 2 | Once the moby is triggered, sets the word at pvars+0xC of the moby it names (index in its own pvars) to 1. |
| 6438 | `phoenix_story_update` | 1 | Update of a Starship Phoenix controller, probably its story director. |
| 6454 | `vr_course_update` | 1 | Update of the controller that runs the Starship Phoenix challenge courses (probably VR training): fades, spawns each enemy wave, waits for it to be cleared, then pays the reward, shows the result and puts the hero back. |
| 6468 | `phoenix_follower_update` | 1 | Update of a character that either follows the hero around (idle, walk, run) or goes round a path, now and then stopping to perform animations or climbing up and down at the first nodes. |
| 6522 | `sprayer_enemy_update` | 21 | Update for an enemy with a held spray weapon. |
| 6523 | `lunger_enemy_update` | 21 | Update for an enemy that lunges. |
| 6524 | `lobber_enemy_update` | 21 | Update for an enemy that lobs bombs. |
| 6535 | `vr_course_pad_update` | 1 | Update for a pad the hero stands on: offers a prompt (message 0xA24) and on the confirm press probably fades the screen out and back around moving the hero; state 6 runs `vr_course_return_to_start` on a linked moby. |
| 6591 | `phoenix_hinged_cover_update` | 2 | Update for a hinged cover. |
| 6605 | `teleporter_pad_update` | 1 | Update for a teleporter pad, its color pulsing. |
| 6742 | `phoenix_help_controller_update` | 1 | Level help controller: shows tutorial messages as the hero enters marked cuboids, depending on which were seen and on progress flags. |
| 7000 | `crew_leader_update` | 1 | Update for a crew member on the ship: hidden during cutscenes, removed on state 0 unless a progress flag is set. |
| 7012 | `crew_member3_update` | 1 | Update for a second ship character: hidden in mode 2 or during cutscenes, removed on state 0 unless a progress flag is set. |
| 7029 | `crew_member5_update` | 4 | Update for a further ship character: removed on state 0 unless pvars+0x12C or a progress flag is set. |
| 7186 | `phoenix_idle_character_update` | 1 | Update of a character that idles, plays one of two fidget animations every 10 to 20 seconds and turns to look at things. |
| 7510 | `phoenix_story_flag_b9_display_update` | 1 | Keeps the moby shown only while the flag byte `story_flag_b9` is set: it restores the draw flags and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. |
| 7511 | `phoenix_story_flag_ba_display_update` | 1 | Keeps the moby shown only while the flag byte `story_flag_ba` is set: it restores the draw flags and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. |
| 7512 | `phoenix_story_flag_bb_display_update` | 1 | Keeps the moby shown only while the flag byte `story_flag_bb` is set: it restores the draw flags and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. |
| 7513 | `phoenix_story_flag_bc_hide_once` | 1 | On its first update, hides the moby and stops its sounds if the flag byte `story_flag_bc` is clear; afterwards it does nothing. |
| 7514 | `phoenix_story_flag_bd_hide_once` | 1 | On its first update, hides the moby and stops its sounds if the flag byte `story_flag_bd` is clear; afterwards it does nothing. |
| 7515 | `phoenix_story_flag_be_display_update` | 1 | Keeps the moby shown only while the flag byte `story_flag_be` is set: it restores the draw flags and +0x98 from the moby's class, otherwise hides the moby and stops its sounds. |
| 7650 | `phoenix_announcer_update` | 1 | Update of what is probably the ship's announcer. |
| 7743 | `phoenix_use_prompt_spot_update` | 1 | Update of a usable spot: removes itself unless the flag at `story_flag_20` is set. |
| 7795 | `phoenix_path_walker_update` | 1 | Update of a character that walks a path (removed unless the flag at `item_owned_1e_us` is set). |
| 7891 | `phoenix_message_prompt_update` | 1 | Shows prompt 0xF06 while the hero is in the moby's cuboid, any of the bytes `story_flags`[0xB0..0xBE] is 1 and no message is busy; pressing triangle pushes game mode 3. |
| 7920 | `phoenix_breakable_wreck_1e9d_update` | 2 | If the moby has a pending hit, breaks it apart with `moby_break_with_effects`, leaving class 7837. |
| 7969 | `phoenix_pacer_update` | 1 | Update of a walking character (removed while the flag at `item_owned_1e_us` is set). |

## How the parts work

### Camera

`camera/vr_course_camera_update.c`:

- `vr_course_camera_update`: Keeps a camera volume claimed, with its three settings, while the course is in states 5
  to 8, and frees it otherwise.

### Collision

`collision/announcer_try_play_line.c`:

- `phoenix_announcer_check_skill_points`: Awards three skill points from the level's update: index 2 when five
  counters are all at least 100 and five flag bits are set, index 3 when the hero reaches the cuboid at pvars+0x7C
  within 2500 ticks spent in the one at pvars+0x8C, and index 4 while armor 4 is worn.
- `phoenix_announcer_update_state`: Picks the moby's state from where the hero is: 4 inside the cuboid at
  pvars+0x8C, else (only with the flag at `item_owned_1e_us`) 2 or 3 inside the cuboids or +0x88, else 1.
- `announcer_try_play_line`: Starts speech line (a1 & 0x3FFF) + 2000 if the game is in play and no message is busy;
  returns 1 if it did, 0 if not. a0 is unused.
- `phoenix_announcer_start_preloaded_line`: Calls `stream_voice_play_preloaded` when the message state is at kind 3
  with its counter below 7000, probably to end the line being spoken. a0 is unused.
- `phoenix_alarm_fog_apply`: Blends seven view settings from their saved values towards the alarm look by t (0 to
  1): probably the fog color, turning red (240, 30, 20), and the fog distances.
- `phoenix_alarm_fog_restore`: Restores the seven view settings that `phoenix_alarm_fog_apply` tints to their saved
  values and rebuilds the view projection. a0 is unused.

### Enemies

`enemies/enemy_group_attack_order_release.c`:

- `enemy_group_attack_order_release`: Removes an enemy from the attack order, moving every later token holder of its
  class and group up one place.

`enemies/enemy_group_share_tokens.c`:

- `enemy_group_share_tokens`: Hands attack tokens of one enemy group to the member nearest the hero, taking the
  token from the farthest holder when none is free.

`enemies/enemy_l03_group_token_take.c`:

- `enemy_l03_group_token_take`: Gives an enemy an attack token from its group's count.
- `enemy_group_token_give_back`: Clears an enemy's token state, returning its token to the group count if it held
  one.
- `enemy_group_spread_angle`: Sets the angle an enemy should take around its target.
- `enemy_group_attack_order_next`: Returns the enemy's place in the attack order: -1 in token states 2 and 3, its
  existing place if it has one, else one more than the highest among its class's token holders in the group.

`enemies/lobber_enemy_approach.c`:

- `lobber_enemy_approach`: Walks the lobber towards a point 'distance' units from the target, facing the target when
  bit 0x10 of pvars+0x188 is set, and staying near its squad moby.
- `lobber_enemy_aim_landing`: Finds the lobber's landing spot: a ground point 4 to 6 units from the weapon towards
  the target.
- `lobber_enemy_draw_marker`: Draw callback: draws the pulsing landing marker just above the spot at pvars+0x2F0.
- `lobber_enemy_draw_ring`: Draw callback: draws a ring on the ground under the lobber, scrolling its texture;
  opacity follows the counter at pvars+0x312.
- `vr_course_pad_init`: First-frame setup for that pad: if the player has item 0xB or 0x14 (outside a finished
  progress flag), takes both away, equips item 9 and may start at state 5; otherwise state 1.
- `teleport_hero_to`: Puts the hero at moby 'a' in state 0x74.
- `teleport_exit_transform`: Writes where the hero should appear at moby 'a': position 'b' is the moby's position
  raised 0.2, rotation 'c' is zero but for a yaw facing opposite to the moby's.
- `hero_ready_on_moby`: Returns 1 if the hero (as Ratchet) is standing on the given moby and can interact with it,
  with no speech or other hold-up in progress.

`enemies/lobber_enemy_set_state.c`:

- `lobber_enemy_set_state`: Enters a lobber state: sets its animation and movement speeds (state 10 also starts a
  random 50-99 frame timer), then stores the state.

`enemies/lunger_enemy_set_state.c`:

- `lunger_enemy_set_state`: Enters a lunger state: sets its animation and movement speeds; state 11 also aims a
  destination 6 units ahead and starts the dash trail.
- `lunger_enemy_approach`: Walks the lunger towards a point 'distance' units from the target, facing the target when
  bit 0x10 of pvars+0x188 is set, and staying near its squad moby.
- `lunger_enemy_lunge_damage`: Damages whatever is in a sphere just ahead of the moby and returns how many mobys
  were hit; sets pvars+0x45A if the hero's body was one of them.
- `lunger_enemy_draw_ring`: Draw callback: draws a ring on the ground under the lunger, scrolling its texture;
  opacity follows the 0-15 counter at pvars+0x45B.
- `lobber_enemy_init`: On the moby's first frame (state 0), fills in the lobber's pvars: walker settings, activate
  and reset callbacks and movement limits.
- `lobber_enemy_tick`: Per-frame housekeeping for the lobber: ground ring, hit reactions, death, the held weapon,
  upper-body aim and ground probe.
- `lobber_enemy_reset`: Reset callback for the lobber: removes its weapon moby, resets the shared enemy state and
  goes to state 1.
- `lobber_enemy_activate`: Activate callback for the lobber: spawns its weapon (class 0x18FB) as an attached moby,
  plays a spawn sound and goes to state 2 (fade in).

`enemies/sprayer_enemy_update.c`:

- `sprayer_enemy_init`: On the moby's first frame (state 0), fills in the enemy's pvars: walker settings, activate
  and reset callbacks and movement limits.
- `sprayer_enemy_tick`: Per-frame housekeeping for the sprayer: draws the ground ring while pvars+0x228 is 1, takes
  hits and dies when health runs out, keeps the weapon on the hand joint, turns the upper body towards the target and
  probes the ground.
- `sprayer_enemy_reset`: Reset callback for the sprayer: removes its weapon moby, resets the shared enemy state and
  goes to state 1.
- `sprayer_enemy_activate`: Activate callback for the sprayer: spawns its weapon (class 0x18F9) as an attached moby,
  plays a spawn sound and goes to state 2 (fade in).
- `sprayer_enemy_set_state`: Enters a sprayer state: picks the animation and movement speeds that go with it, then
  stores the state.
- `sprayer_enemy_approach`: Walks the sprayer towards a point 'distance' units from the target along the angle at
  pvars+0x264, turning its yaw to face the target and staying near its squad moby.
- `sprayer_enemy_spray`: Sprays from the weapon's first joint: emits particles and traces a damaging line whose
  length grows over the first 8 frames.
- `sprayer_enemy_spray_particles`: Emits the spray particles from 'src' along 'dir'; 'reach' (0 to 1) sets how many
  and how far.
- `sprayer_enemy_draw_ring`: Draw callback: draws a ring on the ground under the moby, scrolling its texture each
  frame; opacity follows the 0-15 counter at pvars+0x308.
- `lunger_enemy_init`: On the moby's first frame (state 0), fills in the lunger's pvars: walker settings, activate
  and reset callbacks and movement limits.
- `lunger_enemy_tick`: Per-frame housekeeping for the lunger: ground ring, hit reactions (a hit drops its trail and
  place in the attack queue), death, the held weapon, upper-body aim and ground probe.
- `lunger_enemy_reset`: Reset callback for the lunger: removes its weapon moby, clears the dash trail, resets the
  shared enemy state and goes to state 1.
- `lunger_enemy_activate`: Activate callback for the lunger: spawns its weapon (class 0x18FE) as an attached moby,
  plays a spawn sound and goes to state 2 (fade in).

### Gameplay

`gameplay/aim_cone_target_search_l03.c`:

- `aim_cone_target_search_l03`: Picks the moby the hero's aim should lock on to: the nearest one inside an aim cone
  with a clear line from the start point, or one at very close range.

`gameplay/challenge_animate_sections.c`:

- `challenge_animate_sections`: Animates the arena sections towards the open mask: four sliding door pairs and a
  ring of four pieces, with their sounds.

`gameplay/challenge_clear_enemies.c`:

- `challenge_clear_enemies`: Removes the live enemies of all three enemy groups.
- `challenge_remove_group_enemies`: Calls the callback at offset 8 of the challenge record for every enemy of one
  group whose state is 2 or more.
- `challenge_group_item_machines_init`: Calls `item_machine_init` on every moby of the group whose index is at
  pvars+0xC0.

`gameplay/challenge_enemy_kill.c`:

- `challenge_enemy_may_attack`: Returns nonzero if this challenge enemy may act: its type (record byte 0x1D) has no
  limit, its state is 2 or 3, or its place in line (0x1A) is below the limit in `challenge_enemy_attack_limits`.
- `challenge_enemy_damage_flags`: Returns the constant 0x10001.
- `challenge_enemy_damage_type`: Returns arg1 while the moby's challenge record is in state 3 (the state an infected
  enemy gets), otherwise 10.
- `challenge_enemy_steer_around`: Adjusts a heading for self so that it goes round other: if the point 2 units from
  other towards goal is more than 20 units (flat) from self, turns heading a quarter turn to the side goal lies on.
- `challenge_enemy_death_burst`: Spawns an explosion at the moby, raised by the height in pvars+0x40, then calls
  `moby_debris_throw` on the moby.
- `challenge_enemy_kill`: Kills a challenge enemy: reports it killed and calls the callback stored at offset 8 of
  its challenge record.
- `challenge_kill_strays`: Kills every live enemy of the console's three enemy groups (pvars+0xA8) that is outside
  the sphere given by pvars+0xC4.
- `challenge_out_of_ammo`: Returns 1 once a challenge limited to one weapon can no longer be won: the weapon has no
  ammo and, for some weapons, none of its deployed objects are left, for more than a per-weapon number of calls.
- `challenge_arena_has_class`: Returns 1 if a live moby with x above 450 has one of the (up to three) classes in the
  list, which ends at -1.
- `challenge_award_prize`: Ends a won challenge: works out the bolt prize, adds it to the player's bolts, counts the
  win and records what the result message should show in pvars+0x108.
- `challenge_reveal_prize_moby`: When flag is 0 and D_001BBB30 is clear, clears the two low mode bits of the moby
  whose index is at pvars+0xDC and returns 1; otherwise returns 0.
- `challenge_load_spawner`: Gives one spawner its share of the round: draws up to n enemies (one more while the
  remainder lasts) at random from what is left of the three types, then loads the spawner with them.
- `challenge_set_open_sections`: Sets which arena sections are to be open (pvars+0xF6) and records in pvars+0xF7 the
  ones that have just been opened.
- `challenge_spawn_round`: Spawns the current round: shares its enemies of three types among the eight spawners,
  taken in random order.
- `challenge_group_apply`: Calls `item_machine_request_item` with 0 on every moby of the group whose index is at
  pvars+0xC0.
- `challenge_arena_reset`: Resets the challenge arena: sections shut, spawners at rest, enemies and the pvars+0xC0
  group reset.
- `challenge_close_sections`: Puts the arena sections back to shut: clears their openness and speed, moves each of
  the four door pairs back to its closed spot and the four ring pieces to the center.

`gameplay/challenge_enemy_think.c`:

- `challenge_target_zone`: Returns the console's word at pvars+0xC8, or -1 while it is in state 9.
- `challenge_enemy_think`: Per-frame targeting of a challenge enemy: updates infection, registers a draw callback
  and searches for a target.
- `challenge_enemy_retire`: Takes a challenge enemy out of play: restores its health, hides it, stops its sounds and
  gives up its place in line and its token.
- `challenge_enemy_revive`: Brings a hidden challenge enemy back into play: clears its damage flags and hiding mode
  bits and restores collision and scale from its class.
- `challenge_menu_update`: Handles input for the challenge menu: up and down move the cursor and scroll the five
  visible rows, cross starts the chosen challenge and triangle (probably) leaves.
- `challenge_menu_open`: Opens the challenge menu: sets the fixed texts, computes which challenges are won and open,
  puts the cursor at the top and fills the list.
- `challenge_menu_refresh`: Refreshes the challenge menu: lists the open challenges and then the won ones, and shows
  the selected one's texts, win count, prize and rule icons.
- `challenge_hud_open`: Sets up the in-challenge HUD: texts, the clock icon for a timed challenge, and the first
  round and time values.
- `challenge_l03_hud_update`: Updates the HUD's round counter (current of total) and, for a timed challenge, the
  time left.
- `challenge_menu_list_rows`: Writes the names of the challenges set in mask into the menu rows that are in view,
  counting rows in c, and stores the one under the cursor in pvars+0xFF.
- `challenge_draw_result`: Draws the result message box of a finished challenge: the bolt prize, or another text
  when pvars+0x108 is -2 or 0.
- `left_003307D0`: corner i of the quad: 0 and 1 on the left, 1 and 3 at the top
- `challenge_draw_scrolling_plane`: Draws a large flat four-cornered surface centered on the moby (corners 75 units
  out along x and y): a still layer and then a scrolling one.
- `challenge_draw_opening_fx`: Draw callback for the section-opening effect: draws both beam sets, growing with the
  effect timer and fading during its second half.
- `challenge_draw_beam_set`: Draws one beam set (n is 0 or 1) over the sections that have just opened.
- `challenge_draw_beam_arch`: Places a beam's two end points at offsets c and d along axis i from the source
  position and draws the arch at angle b times a quarter turn, plus its mirror image while b is not 1.
- `challenge_draw_beam_quad`: Draws a beam quad twice, with its two edges offset from the end points by a vector at
  angle c around the beam axis: first at radius b, then 0.66 of it.
- `coin_00330EC8`: 0 or 1 at random
- `rsign_00330EC8`: 1 or -1: the sign sg, or a random one when sg is -1
- `pick_00330EC8`: the axis ax, or a random one (x or y) when ax is -1
- `rand_len_00330EC8`: a random length between lo and hi, with sign s
- `challenge_opening_sparks`: Throws random sparks along the sections that have just opened: four per door section
  and eight for the ring, fewer in height as the effect ends.

`gameplay/challenge_find_by_item.c`:

- `vr_course_is_running`: Returns 1 while the moby's state is 4 to 11.
- `challenge_find_by_item`: Returns the challenge-table row from 9 to 26 whose word at 0x18 equals item (probably an
  item id), or -1.
- `challenge_enemy_record`: Returns the challenge record at pvars+0x250 of an enemy of class 0x197A, 0x197B or
  0x197C, or 0 for any other moby.
- `challenge_run_enemy_callback`: Calls fn with a.
- `pick_unused_value`: Picks the v-th value (from 0) that is not in the sorted list of n used values, inserts it
  into the list and returns it.
- `bucket_index`: Treats the n bytes as bucket sizes and returns the bucket that unit number limit (from 0) falls
  in, or -1 if it is past them all.
- `challenge_spawner_on_screen`: Returns nonzero if a sphere at the second object's x and y, at the first's height,
  is not rejected by the view frustum test, that is, probably on screen.
- `challenge_menu_masks`: Builds the challenge menu state: the mask of won challenges, the mask of unlocked but
  unwon ones and the number unlocked.
- `challenge_unlock_condition_met`: For condition 0 returns the byte `tyhrranosis_boss_defeated_flag`; any other
  condition is always met.
- `challenge_prize`: Returns the bolt prize for a challenge, rounded to a multiple of 50: 0.33 of it after one win,
  0.1 after two or more, and 20 times that in challenge mode.
- `challenge_count_win`: Counts a win of one of the first nine challenges, stopping at 255.
- `challenge_win_count`: Returns how often one of the first nine challenges has been won, or 0 for others.
- `challenge_rule_icons`: Gives the two rule icons of a challenge: 0xEC5A if it has a time limit (word 0x14 not -1)
  and 0xEC58 if its word 0x18 (probably a required weapon) is not -1, else 0.

`gameplay/challenge_reset_spawners.c`:

- `challenge_reset_spawners`: Resets all eight enemy spawners of the challenge console.

`gameplay/challenge_return_lent_item.c`:

- `challenge_return_lent_item`: Takes back the item lent for a challenge (id at `story_flags`+0xD6): removes it from
  the inventory, empties its ammo, puts it back in the vendor's stock and clears the loan.

`gameplay/challenge_spawner_dust.c`:

- `angle_dir_00399D30`: the unit vector at angle ang in the xy plane
- `challenge_spawner_flame`: Spawns one rising flame particle around the moby.
- `challenge_spawner_dust`: Spawns three particles around the foot of a rising spawner, taller the further it has
  risen.
- `challenge_spawner_glow`: Spawns a short glow particle most of the way from the moby towards the camera
  (probably), just above it.
- `challenge_spawner_draw`: Draws the spawner's glow and, for each of four arcs not yet latched (pvars+0x80), a
  crackling bolt that wanders around it.
- `challenge_spawner_draw_floor_bolts`: Draws a bolt down to the floor for each arc that is latched and has not yet
  released its flash.
- `draw_lightning_bolt`: Draws a jagged five-point lightning bolt between two points with a glow at the far end.
- `rsign_0039A780`: -1 or 1 at random
- `spawn_blue_burst`: Spawns a flash and twenty pairs of blue sparks at a point.

`gameplay/crew_chatter_pick.c`:

- `crew_chatter_pick`: Chooses the next exchange: a speaker and a listener from the present characters, favoring
  those not used recently, and four unused lines for them.

`gameplay/crew_leader_follow_seat.c`:

- `crew_leader_follow_seat`: Keeps the moby attached to the moby indexed at pvars+0x15C: copies its yaw and places
  this one at a fixed offset in its space.

`gameplay/crew_leader_set_look_target.c`:

- `crew_leader_queue_state6`: Gesture command: if pvars+0x140 is set, changes straight to state 6; otherwise queues
  it at pvars+0x13C and goes to the transition state 3.
- `crew_leader_queue_state4`: Gesture command: if pvars+0x140 is set, changes straight to state 4; otherwise queues
  it at pvars+0x13C and goes to the transition state 3.
- `crew_leader_start_state8`: Gesture command: changes the moby to state 8.
- `crew_leader_start_state5`: Gesture command: changes the moby to state 5.
- `crew_leader_queue_state7`: Gesture command: if pvars+0x140 is set, changes straight to state 7; otherwise queues
  it at pvars+0x13C and goes to the transition state 3.
- `crew_leader_set_look_target`: Sets the moby's forced look target to the position of 'b', or clears it when 'b' is
  0.
- `crew_hide_absent_members`: On setup, uses progress flags to drop absent characters from the chatter mask and to
  hide their mobys.
- `crew_say_line`: Plays speech line 'b' (+2000) if no cutscene or other speech is running, from the character moby
  listed at pvars+0x160+4*c (no source when c is -1).
- `crew_speech_play_preloaded`: Calls `stream_voice_play_preloaded` when the speech record is in status 3 with less
  than 7000 left and nothing.
- `crew_member_ready_to_speak`: Returns whether character 'x' is ready to speak.
- `crew_gesture`: Runs gesture command 'j' for character 'i', if that character is present, through a table of five
  entries per character; for character 0, commands 4 and 5 call its own two gestures.
- `crew_look_at_member`: Tells character 'i' to look at character 'j' (at nobody when j is negative or absent)
  through entry 4 of its command table.
- `crew_companion_look_at`: Points the companion object of character 'i' (listed at pvars+0x178) at character 'j',
  or clears its target when j is negative or absent.
- `crew_chatter_possible`: Returns whether chatter is possible: character 0 or 1 is present along with at least two
  of characters 2 to 5.
- `crew_chatter_update`: Runs the idle chatter while the hero is in the trigger cuboid: picks a four-line exchange
  between a speaker and a listener, plays the lines in turn with gestures and glances, then waits 300-700 ticks before
  the next.
- `move_to_front`: Moves element 'n' of the array to the front, shifting the ones before it up, and returns it.
- `shuffle_words`: Shuffles an array of 'arg1' words by making that many random swaps.
- `pick_least_recent_in_set`: Searches 'a' from the back for a value that is also in 'b', skipping the first 'k'
  matches; moves it to the front and returns it, or -1.
- `pick_least_recent_in_range`: Searches 'a' from the back for a value between 'lo' and 'hi', skipping the first
  'skip' matches; moves it to the front and returns it, or -1.
- `crew_chatter_shuffle`: Fills six queues of 30 entries with 0-29 and shuffles them, then shuffles the speaker and
  listener queues.

`gameplay/crew_leader_update.c`:

- `crew_leader_queued_animation`: Returns the animation that goes with the queued state at pvars+0x13C (4 for state
  4, 3 for state 6), or -1.

`gameplay/crew_look_at.c`:

- `crew_look_at`: Turns the character's head and upper body.

`gameplay/crew_member1_gesture0.c`:

- `crew_member1_gesture1`: Gesture command: changes the moby to state 4.
- `crew_member1_gesture0`: Gesture command: changes the moby to state 3.

`gameplay/crew_member1_set_look_target.c`:

- `crew_member1_gesture2`: Gesture command: changes the moby to state 5.
- `crew_member1_set_look_target`: Sets the moby's look target (pvars+0x270) to the position of 'src', or clears it
  when 'src' is 0.

`gameplay/crew_member2_attach.c`:

- `crew_member2_attach`: Keeps the moby attached to the moby indexed at pvars+0x120: copies its rotation and places
  this one at a fixed offset in its space.

`gameplay/crew_member2_set_look_target.c`:

- `crew_member2_gesture1`: Gesture command: changes the moby to state 5.
- `crew_member2_gesture0`: Gesture command: changes the moby to state 4.
- `crew_member2_gesture3`: Gesture command: changes the moby to state 3.
- `crew_member2_gesture2`: Gesture command: changes the moby to state 6.
- `crew_member2_set_look_target`: Sets the moby's look target to the position of 'src', or clears it when 'src' is
  0.

`gameplay/crew_member3_gesture3.c`:

- `crew_member3_gesture1`: Gesture command: changes the moby to state 5.
- `crew_member3_gesture0`: Gesture command: changes the moby to state 4.
- `crew_member3_gesture3`: Gesture command: changes the moby to state 3.

`gameplay/crew_member3_set_look_target.c`:

- `crew_member3_set_look_target`: Sets the moby's forced look target to the position of 'b', or clears it when 'b'
  is 0.

`gameplay/crew_member4_set_look_target.c`:

- `crew_member4_gesture1`: Gesture command: changes the moby to state 3.
- `crew_member4_gesture0`: Gesture command: changes the moby to state 4.
- `crew_member4_gesture3`: Gesture command: changes the moby to state 2.
- `crew_member4_gesture2`: Gesture command: changes the moby to state 5.
- `crew_member4_set_look_target`: Sets the moby's look target to the position of 'src', or clears it when 'src' is
  0.

`gameplay/crew_member5_attach.c`:

- `crew_member5_attach`: Keeps the moby attached to the moby indexed at pvars+0x120: copies its rotation and places
  this one at a fixed offset in its space.

`gameplay/crew_member5_set_look_target.c`:

- `crew_member5_gesture1`: Gesture command: changes the moby to state 4.
- `crew_member5_gesture0`: Gesture command: changes the moby to state 3.
- `crew_member5_gesture3`: Gesture command: changes the moby to state 2.
- `crew_member5_gesture2`: Gesture command: changes the moby to state 5.
- `crew_member5_set_look_target`: Sets the moby's look target to the position of 'src', or clears it when 'src' is
  0.

`gameplay/crew_member_look_at.c`:

- `crew_member_look_at`: Turns the character's head and upper body towards a forced point, the hero when close and
  in front, or a random point picked every few seconds, within angle limits.

`gameplay/crew_set_present.c`:

- `crew_set_present`: Sets (arg1 non-zero) or clears bit arg0 of the mask of characters present.

`gameplay/fade_out_on_trigger_update.c`:

- `challenge_spawner_init`: First-frame setup of a spawner: stores its raised height and the lowered one 6.8 units
  below and picks a random effect angle.
- `challenge_spawner_release`: Places the loaded enemies on the spawner in growing rings and activates them.
- `set_random_clear_bit`: Sets a random one of the clear bits among the low n of the mask and returns its number, or
  -1 if all are set.
- `challenge_spawner_load`: Loads an idle spawner with the given numbers of the three enemy types and starts its
  cycle.
- `challenge_spawner_reset`: Puts an initialized spawner back to its raised, idle state.

`gameplay/navigation/path_measure_segments.c`:

- `path_measure_segments`: For a closed path (a point count, then 16-byte points from +0x10), writes the length of
  each segment into its start point's w and returns the total length; returns -1 for a null path.

`gameplay/patroller_init.c`:

- `patroller_init`: First-frame setup of the patroller: removes it and its passenger when `story_flag_08` selects
  the other variant, otherwise puts it on the first node of its path with walking parameters.
- `patroller_carry_passenger`: Keeps the passenger moby attached to the patroller's point 0 and turned with it, and
  ground-probes both when they are near the camera.
- `patroller_set_anim`: Changes the animation of both the patroller and its passenger, unless the patroller already
  plays it.
- `patroller_other_ahead`: Returns a value that is positive when the other patroller (pvars+0x148) is ahead in the
  walking direction, and 0 when there is none.
- `patroller_avoid_watched`: If the watched moby is on the patroller's stretch of path, turns the walk direction
  away from it, tells the other patroller and returns 1.
- `patroller_watched_on_path`: Tests whether the watched moby is within a 4-unit-wide band around the patroller's
  path segment and returns its signed distance along that segment from the patroller, or 0.
- `patroller_set_direction`: For a moby of class 0x18DE with a path, sets its walk direction and node and the
  matching goal point, if the direction differs.
- `vidcomic_play_issue`: Starts vid-comic issue idx (probably) by going to its level, once flag 0x80000 of
  D_00142C10 is set.
- `vidcomic_issue_found`: Returns 1 if vid-comic issue i (probably) is available, going by `item_owned_flags` for
  its level.

`gameplay/phoenix_collectible_b2_glow_draw.c`:

- `phoenix_collectible_b1_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `phoenix_collectible_b2_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.
- `phoenix_collectible_b2_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_b2_camera_move`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_collectible_b3_glow_draw.c`:

- `phoenix_collectible_b2_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `phoenix_collectible_b3_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.
- `phoenix_collectible_b3_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_b3_camera_move`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_collectible_b4_glow_draw.c`:

- `phoenix_collectible_b3_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `phoenix_collectible_b4_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.
- `phoenix_collectible_b4_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_b4_camera_move`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_collectible_b5_glow_draw.c`:

- `phoenix_collectible_b4_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `phoenix_collectible_b5_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.
- `phoenix_collectible_b5_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_b5_camera_move`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_collectible_b6_glow_draw.c`:

- `phoenix_collectible_b5_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `pal_time_003C5190`: Converts a time in 60 Hz frames to 50 Hz frames, rounding.
- `pulse_003C5190`: Returns ring j's color blend weight (0 to 0.5): a triangle wave over an 8-bit phase of the frame
  counter, offset by 20 per ring and scaled to 50 Hz time.
- `ring_scale_003C5190`: Returns ring j's sprite size: a base plus a step per ring, scaled by the moby's scale over
  its class's scale.
- `vstep_003C5190`: Adds the step vector to the position in place.
- `ring_alpha_003C5190`: Returns ring j's alpha from the low byte of the frame counter: rings 2 and 3 cycle twice as
  fast and odd rings run backwards.
- `phoenix_collectible_b6_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.

`gameplay/phoenix_collectible_b7_glow_draw.c`:

- `phoenix_collectible_b6_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `phoenix_collectible_b7_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.
- `phoenix_collectible_b7_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_b7_camera_move`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_collectible_b8_glow_draw.c`:

- `phoenix_collectible_b7_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.
- `phoenix_collectible_b8_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles
  at a point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen
  from the camera, scaled with the moby.
- `phoenix_collectible_b8_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_b8_camera_move`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_collectible_b8_sparkle_burst.c`:

- `phoenix_collectible_b8_sparkle_burst`: Throws count pairs of yellow sparkles from a point, each pair flying
  within 60 degrees of the horizontal direction towards the camera with some upward speed, the two spinning opposite
  ways.

`gameplay/phoenix_collectible_glow_draw.c`:

- `phoenix_collectible_glow_draw`: Draws the collectible's glow: now and then a burst of four drifting sparkles at a
  point fixed in the moby's frame, and every frame four pulsing ring sprites stacked behind that point as seen from
  the camera, scaled with the moby.
- `phoenix_collectible_pickup_start`: Starts picking up the collectible: moves the hero 2.5 units in front of its
  resting spot, facing it, in hero state 0x74, sets a scripted camera off to one side, puts the moby on the hero and
  switches it to state 2 with a 50-tick timer.
- `phoenix_collectible_pickup_camera`: Moves the scripted camera during the pickup, driven by the moby's animation
  frame out of 170 (the end position when it is not playing sequence 1).

`gameplay/phoenix_cutscene_screens_update.c`:

- `phoenix_cutscene_screens_update`: Per-frame screen effects for the scenes on level 3: picks which effect records,
  picture and noise to use from the scene number and frame, then hands them to `cutscene_screen_setup` or
  `cutscene_screen_setup_corners`.

`gameplay/phoenix_follower_update.c`:

- `phoenix_follower_init`: First-frame setup of the character: walking parameters and an idle timer, then starts it
  on its path or standing, depending on `story_flag_08`.
- `phoenix_follower_events_update`: Per-frame events of the character: triggers a one-time scene when the hero
  enters its cuboid, switches it to its path when flagged, probes the ground and reacts to hits.
- `phoenix_follower_idle_start`: Stops the character: picks one of two idle animations, clears its speed and goes to
  state 1.
- `phoenix_follower_walk_start`: Makes the character walk after the hero (state 3).
- `phoenix_follower_run_start`: Makes the character run after the hero (state 2).
- `phoenix_follower_path_start`: Puts the character at the start of its path in state 6, or, if bit 0x200000 of
  D_00142C14 is set, at a fixed spot in state 12.
- `phoenix_follower_walk_to`: Walks the character towards a point.

`gameplay/phoenix_hinged_cover_init.c`:

- `phoenix_hinged_cover_init`: On the moby's first frame, clears the opening amount at pvars+4 and goes to state 1.
- `phoenix_hinged_cover_flags_complete`: Returns 1 if all progress flags 0xB0 to 0xBE are set.

`gameplay/phoenix_idle_character_look_at.c`:

- `phoenix_idle_character_look_at`: Drives the character's two look-at joint layers (pvars and pvars+0x80).

`gameplay/phoenix_pacer_init.c`:

- `phoenix_pacer_init`: Sets up the walking character's walker block: its flags, tuning values and its speed and
  turn limits.

`gameplay/phoenix_path_walker_update.c`:

- `phoenix_path_walker_take_hit`: Takes a pending hit on the walking character once its hit cooldown at pvars+0x2D0
  has run out, noting at pvars+0x2D4 whether it came from class 0x47 with the hero not in state 0x15, and switches to
  state 2.
- `phoenix_path_walker_init`: Sets up the walking character: its walker block's flags and tuning values, speed and
  turn limits, a path direction of 1, and `level_spline_length_get` on the two words at pvars+0x2A0.

`gameplay/phoenix_scene_exhaust_spawn.c`:

- `phoenix_scene_exhaust_spawn`: Emits particles at a point in the frame of joint 1 of a moby in the playing scene's
  list: two large ones plus two smaller, randomly tinted ones, all scaled with the joint matrix.
- `phoenix_scene_exhaust_pair_spawn`: Runs `phoenix_scene_exhaust_spawn` on a scene moby at two points mirrored
  either side of it, probably its two engines.

`gameplay/phoenix_scene_update.c`:

- `phoenix_scene_update`: Per-frame extras for the scenes on level 3: gives the scene's mobys their color pulses and
  draw callbacks by class, then, depending on the scene number and frame, clears a few bytes on some of them and runs
  the particle and squash effects.

`gameplay/phoenix_story_update.c`:

- `phoenix_music_update`: Picks the music track from the controller's pvars (one while a course is running, another
  while the hero is in a cuboid, else the default) and requests it if it is not already the wanted one.
- `phoenix_area_help_update`: Shows the area help messages: each plays when the hero is inside its cuboid and its
  help slot has not been shown yet.
- `phoenix_story_start_moby`: Starts the moby at the given index: marks it triggered, sets its byte +0x30 to 0xFF
  (probably so it always updates), runs its update once, then puts the controller in state 4.

`gameplay/phoenix_unlock_id_check.c`:

- `phoenix_unlock_id_check`: Returns 1 when `challenge_mode_active` (challenge mode) holds.

`gameplay/phoenix_unlock_list_refresh.c`:

- `phoenix_unlock_list_refresh`: Recomputes the available flag of every entry in the table `unlock_list_entries`, up
  to the entry with id 0.

`gameplay/recent_guns_remove.c`:

- `recent_guns_remove`: Removes an item from the eight recently chosen weapons, moving the later ones up, and clears
  the equipped gun if it is that item.

`gameplay/unlock_entries_refresh_any_phoenix.c`:

- `unlock_entries_refresh_any_phoenix`: Refreshes the flag of every entry in the table at `unlock_entries_any`: set
  when any of the bits it lists in `popup_seen_bits` is set (types 0 to 2), when D_00142693 is set (types 3, 4 and
  others), or whenever challenge mode is active.

`gameplay/vidcomic/vidcomic_console_update.c`:

- `vidcomic_console_init`: Sets up the console.
- `vidcomic_find_playable`: Rebuilds the mask and count of playable vid-comic issues: an issue must be found and,
  after the first, the one before it completed.
- `vidcomic_hero_can_use`: Returns 1 if the hero is inside the console's cuboid and free to use it.
- `vidcomic_play_reward_scene`: Plays the scene moby of the given index: marks it triggered, runs its update once,
  lets go of the hero and puts the console in state 3.
- `vidcomic_grant_reward`: Grants the one-time reward of the finished issue (level id in pvars+0x1C) if it has not
  been given.
- `vidcomic_set_finished_issue`: Stores a in the console's pvars+0x1C, the finished-issue slot.

`gameplay/vr_course_init.c`:

- `vr_course_init`: On the first update, resets the course controller's pvars, points every enemy in its three
  groups back at the controller and sets each group's attack token count.
- `vr_course_frame_update`: Per-frame work of the course controller: the countdown with a beep in each of the last
  five seconds (50 frames a second), ending the course when it runs out, holding the course's forced item in the
  hero's hands, and drawing.

`gameplay/vr_course_return_to_start.c`:

- `vr_course_return_to_start`: Puts the hero back at the controller's start cuboid, switches to the scripted camera,
  clears two result fields and sets state 2.
- `vr_course_enter_for_item`: Teleports the hero to the controller's start cuboid and begins the course that belongs
  to the item.
- `vr_course_begin`: Begins course number course_index: sets the time limit (table frames scaled by 5/6, probably 60
  to 50 frames a second), lends the course's item, refills health and resets the hero and camera.
- `vr_course_finish`: Ends a course, won or failed: plays the sound for the outcome, restores the stashed item ammo
  and starts the 200-frame result state (9).
- `vr_course_update_tokens`: Shares out attack tokens in all three enemy groups; returns 1 while any group still has
  a member.

`gameplay/vr_course_start_for_item.c`:

- `vr_course_data_get`: When the second argument is 0, stores 16 through the third and returns the address of
  D_001DD118; otherwise returns 0.
- `vr_course_start_for_item`: Starts the course for the given item: records whether to reopen the menu afterwards,
  shows a help message once per level for item 0x7F, then moves the hero in and begins.
- `vr_course_consume_reopen_menu`: Returns 1 and clears the flag `vr_course_reopen_menu` if it was set, else returns
  0.

### Hero

`hero/hero_alpha_step.c`:

- `hero_alpha_step`: Adds 'd' to the opacity of the hero's body and attached mobys, keeping it at 12 or more (a
  value that goes negative as a signed byte becomes 0x7F).
- `hero_alpha_restore`: Restores the hero and his attached mobys to full opacity and clears bit 0x2000 of the body's
  mode flags.
- `teleport_ring_effect`: Teleport effect for one frame: sparks at eight points on two turning rings around the pad,
  which shrink.

### Moby

`moby/moby_set_heading_target.c`:

- `moby_set_heading_target`: Gives the moby a target point: stores it at pvars+0x10, sets the angle at pvars+8 to
  0.6 times the direction towards it plus 0.4 times the angle at pvars+0xC (a plain weighted sum, probably a heading),
  and switches to state 2.

`moby/moby_store_facing_point.c`:

- `moby_store_facing_point`: Copies the vector 'b' into the moby's pvars.

`moby/tie_follow_moby.c`:

- `tie_follow_moby`: Moves a tie along with a moby: on the first call finds the nearest tie (giving up for good if
  there is none), then moves the tie when the moby moves or turns and recolors it when the moby's color (+0x78)
  changes.

### System

`system/teleporter_pad_update.c`:

- `teleport_hero_sparks`: Emits 24 rising sparks in two colors from random points on the hero's body; the strength
  at pvars+0x10 ramps up to 1.

### Ui

`ui/quick_select_remove.c`:

- `quick_select_remove`: Removes an item from every slot of both quick select rings.

`ui/unlock_state_rows_refresh_starship_phoenix.c`:

- `unlock_state_rows_refresh_starship_phoenix`: Refreshes the flag of every entry in the table at
  `unlock_state_rows`: type 1 needs every bit it lists in `popup_seen_bits`, types 0 and 2 the one bit they name, type
  3 D_00142693 and type 4 nothing; `unlock_state_rows_force_all_starship_phoenix` being non-zero sets the flag of
  types 0 to 3 regardless.

### Weapons

`weapons/beam_emitter_update.c`:

- `beam_emitter_init`: On the first frame stores the start position, the offset to the end cuboid, the twist per
  segment and the movement speed.
- `beam_draw_strands`: Draws the beam: a straight core and pvars+0x3C twisted strands spaced evenly around it.
- `beam_draw_twisted_strand`: Draws one twisted strand from the moby to its target as a chain of textured quads,
  starting at the given angle: a white layer and a wider green one.
- `beam_draw_core`: Draws a straight scrolling beam quad of half-width r from the moby to its target.
- `beam_hit_sparks`: Spawns the particles where the beam hits: two flashes and twenty pairs of sparks.
- `beam_draw_arc`: Draws the other beam style: a jagged eight-point strip from the moby to its target.

`weapons/lobbed_bomb_spawn.c`:

- `lobbed_bomb_spawn`: Spawns a thrown projectile (class 0x1960) at 'from', launched at horizontal speed 'speed'
  with the vertical speed that makes it arc onto 'to', with a random spin.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 7830 | `breakable_wreck_1e91_update` | 47 |
| 7840 | `breakable_no_wreck_update` | 32 |
| 3950 | `cutscene_trigger_update` | 18 |
| 758, 803 | `linked_hidden_object_update` | 11, 5 |
| 5690 | `container_update` | 13 |
| 7833 | `breakable_wreck_1e9a_update` | 11 |
| 6416 | `hinge_flap_update` | 10 |
| 6345, 6377 | `moby_motion_record_update` | 8, 1 |
| 5639 | `timed_lowering_switch_update` | 8 |
| 6365, 6379 | `vidcomic_level32_update_stub` | 6, 2 |
| 7831 | `breakable_wreck_1e98_update` | 8 |
| 3305 | `scenery_color_pulse_update` | 6 |
| 6417 | `func_L01_003D4C00` | 6 |
| 7836 | `breakable_wreck_1e9d_update` | 6 |
| 7631, 7632, 7633, 7634, 7635 | `tipping_l03_platform_update` | 1, 1, 1, 1, 1 |
| 7887 | `breakable_wreck_1ed0_update` | 5 |
| 511 | `crate_update` | 4 |
| 2000 | `func_L01_0033D390` | 4 |
| 6465 | `item_machine_update` | 4 |
| 6474, 6475 | `game_mode_6_quarter_turn_update` | 2, 2 |
| 6560 | `cuboid_flame_bursts_update` | 4 |
| 7838 | `breakable_wreck_1e9f_update` | 4 |
| 8027 | `camera_steer_zone_update` | 4 |
| 6880 | `ring_game_update` | 3 |
| 1134 | `titanium_bolt_update` | 2 |
| 3174 | `floating_attachment_moby_update` | 2 |
| 6775 | `force_field_update` | 2 |
| 7501 | `glow_collectible_florana_update` | 2 |
| 11 | `vendor_update` | 1 |
| 3546 | `area_switch_update` | 1 |
| 3921 | `teleporter_update` | 1 |
| 6371 | `transport_update` | 1 |
| 6404 | `cuboid_mechanism_update` | 1 |
| 6431 | `func_L01_003A9928` | 1 |
| 6432 | `func_L01_003A9938` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6495 | `func_L01_003B2DC8` | 1 |
| 6497 | `func_L01_005195E0` | 1 |
| 6703 | `code_entry_screen_update` | 1 |
| 6747 | `death_fade_update` | 1 |
| 7013 | `func_L03_003B19E0` | 1 |
| 7014 | `func_L03_003B1E38` | 1 |
| 7030 | `two_heading_swivel_update` | 1 |
| 7121 | `func_L03_003B2570` | 1 |
| 7502 | `phoenix_collectible_update` | 1 |
| 7503 | `phoenix_collectible_b2_update` | 1 |
| 7504 | `phoenix_collectible_b3_update` | 1 |
| 7505 | `phoenix_collectible_b4_update` | 1 |
| 7506 | `phoenix_collectible_b5_update` | 1 |
| 7507 | `phoenix_collectible_b6_update` | 1 |
| 7508 | `phoenix_collectible_b7_update` | 1 |
| 7509 | `phoenix_collectible_b8_update` | 1 |
| 7547 | `phoenix_flythrough_station_update` | 1 |
| 7577 | `phoenix_spray_station_update` | 1 |
| 7586 | `func_L01_00516468` | 1 |

21 more placed mobys have a class without an update function: scenery and marks for the code.
