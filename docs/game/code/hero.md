# Code index: hero

Every file with functions of this system, with one line about the main function of each. How the system works is in
[hero.md](../hero.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/hero/`

| File | Functions | What it has |
|---|---:|---|
| `clank_fidget.c` | 10 | Gives the back pack and Clank an idle fidget: when the pack is on sequence 1, picks a random row for sequence 0 and blends both to it over 6 ticks. |
| `clank_texture_load.c` | 1 | Clank's texture n (0 on a new game), from the pairs after the armor entries, to the GS: palette, then pixels, then the TEX0 Clank draws with. |
| `clank_throw_update.c` | 2 | When the hero's body kind is 1, previews a throw: aims from the hero's facing (or the camera in action 1) and traces where it would land. |
| `crank_release_player.c` | 3 | Lets the player gripping the crank go: clears its flag, puts it back in its normal state unless it is already in the vehicle state (decoded value 0x31), returns the crank to state 1, restores the local camera, and, with announce set on a local player, sends crank_event_send_progress (and a second one when the crank is the held kind). @param crank the crank moby @param announce non-zero to send the progress events. |
| `gadget_install.c` | 5 | Sends a gadget's texture to its GS slot, unpacks its class into the class buffer and registers it with that texture as its texture 0. |
| `gadget_page_build.c` | 2 | Builds the pause menu's gadget page (probably): sets up its image loaders, then creates the title, button prompts, description panel, preview images and the two rows of five and four item cells. |
| `gadget_page_icon_id.c` | 21 | Returns the GUI element id of the icon in a gadget page slot (0xF001B onwards). |
| `gadget_preload_sync.c` | 1 | Loads a gadget's data into a buffer slot and waits for the disc before and after. |
| `heli_pack_update.c` | 1 | Update of the heli-pack moby: while the hero is in state 8 (the glide) it blends into sequence 6, the spinning rotor. |
| `hero_add_forward_mp.c` | 2 | Writes in plus a step of length distance along the hero's facing direction to out. |
| `hero_aim_at_camera_target_mp.c` | 3 | Casts 10 units from the camera along its view; on a hit, stores the yaw and pitch from the hero's hand point to it and returns 1. |
| `hero_aim_pitch_update_mp.c` | 1 | Sets the pitch at which the hero holds his weapon (+0xDF4, with a sideways value) when the current item aims: from the ground slope, a wall or object ahead, or the hero's own pitch, clamped. |
| `hero_ammo_use_mp.c` | 7 | Spends `amount` ammo of an item (-1 means the held item) on a local hero. |
| `hero_anim_advance_mp.c` | 1 | Advances the hero's moby animation by one frame: steps the keyframe time at the hero's rate (or a blend curve), moves to the next keyframes, loops or jumps as asked, plays the sequence's sound events and updates the moby's voice sound and its frame position. |
| `hero_anim_layer_create_mp.c` | 8 | Creates the hero moby's animation layer i if it does not exist yet, with weight 0, the given sequence and keyframe and its two pose buffers; with masked set it also takes the layer's bone mask. |
| `hero_anim_layer_needed_mp.c` | 1 | Returns flags saying whether the hero's body animation layer idx is needed while the moby plays sequence k: 0 no; 0x40, 1 or 0x20 are the reasons, which `hero_body_layers_update_mp` treats differently. |
| `hero_anim_layer_play.c` | 1 | Plays a sequence on one of the hero's two animation layers, making the layer first if the slot has none; an existing layer is blended over 3 ticks, a new one starts at the given keyframe. |
| `hero_anim_passed_frame_mp.c` | 11 | Returns 1 if the hero's animation frame has just passed the given frame: it is greater, by no more than the step. |
| `hero_anim_set_mp.c` | 1 | Starts an animation sequence on the hero's moby from a given keyframe, blending over blend ticks from the pose it was in (a negative blend picks a blend curve), and resets the hero's animation speed. |
| `hero_anim_snap_mp.c` | 4 | Puts the hero's moby on a keyframe of a sequence at once, with no blend; the next keyframe is clamped to the sequence's length. |
| `hero_anim_speed_to_frame_mp.c` | 1 | Sets the hero's animation speed so that the sequence reaches a given frame position in the given number of ticks, wrapping round the loop if that frame is already past; smoothing -1 sets the speed at once, otherwise it is approached. |
| `hero_apply_gravity_mp.c` | 3 | Applies gravity of the given strength to the velocity in, writing to out: straight down world z, against the ground normal in gravity mode 1, or along the down direction in mode 2. |
| `hero_apply_movement.c` | 1 | Applies the hero's movement for the frame: caps the velocity, moves and resolves him against the ground, adds the platform's carry, and records the speed actually achieved (total, across and along his up axis, forward) and the slope. |
| `hero_arm_layers_update.c` | 1 | Updates the hero's two arm animation layers (weapon sequence, blend weight, removal when done), then recomputes his facing matrix, forward vector and aim angles with the current twist. |
| `hero_attack_buttons_aquatos.c` | 1 | Hero button checks for the aquatos levels (08, 27). |
| `hero_attack_input_mp.c` | 23 | Turns attack button presses into hero state changes, according to the weapon in the first hand slot (ids 10, 11, 6 and 12 are handled) and the hero's current state and state type. |
| `hero_body_collide_vidcomic.c` | 1 | from `hero_body_collide_thran` (src/levels/19_thran_asteroid_belt/hero/hero_body_collide_thran.c) |
| `hero_body_enter.c` | 1 | Puts the hero in control of another body: stops firing and sounds, hides Ratchet's state, makes obj the body moby for the given body mode, snaps the collision capsule and changes to the given hero state. |
| `hero_body_restore.c` | 1 | Returns the hero to Ratchet's own body: restores the quick-select ring, frees the other body's extra moby, puts Ratchet at the hero position with his animation frames reloaded and resets his state. |
| `hero_body_wobble_update.c` | 1 | In hero states 0x81 and 0x50, wobbles the body moby from side to side (moby_wobble). |
| `hero_camera_from_history_mp.c` | 1 | Places the camera pivot above the hero and its aim from the aim history, taking the entry as many frames old as the pad's input delay. |
| `hero_camera_update_mp.c` | 7 | Multiplayer hero camera update. |
| `hero_can_change_state_mp.c` | 5 | Probably decides whether the multiplayer hero may change to state new_state, returning 1 if so: states 0x39, 0x8E (or 0x90 with either as the byte) single out 0x7A, 0x7E and 0x76; state type 0x14 allows only 0x63, and only when a2 is 2; game modes 2 and 6 require a2 to be 2; with zero health, state types 2 and 7 accept only a fixed list. |
| `hero_change_state_mp.c` | 21 | Changes a multiplayer hero's state: unless skip_check is set, first asks whether the change is allowed, then records the old state in the history, stores the new one and sets up its state type, movement values, sounds and (when mode is non-zero) animation. |
| `hero_change_state_vidcomic.c` | 2 | Changes the player's action, initializes its movement parameters and selects animation. |
| `hero_character_trigger_update.c` | 1 | When hero byte +0x25E4 is clear and the hero is within 1.7 units of the moby, calls hero_set_character(1, 63, moby). |
| `hero_collide_or_rewind_mp.c` | 1 | Runs the hero's collision pass, and while it fails (up to 16 tries) steps back through his position history and tries from there. |
| `hero_collide_world.c` | 1 | Resolves the hero's position against the world by pushing his collision capsule out, up to eight times. |
| `hero_collision_capsule_update.c` | 1 | Sets the hero's target collision capsule (top, bottom, radius) for his state and eases the current one toward it; with snap set, or when nothing blocks, the change applies. |
| `hero_collision_pass_mp.c` | 4 | One collision pass for the hero: raises him by his probe height, pushes him out of the world up to 8 times, lowers him again and notes the contact point and ground. |
| `hero_collision_size_update_mp.c` | 2 | Sets the targets of the hero's three collision sizes (probably) from the table, adjusted for special states, and eases the current values towards them. |
| `hero_construct_base_mp.c` | 3 | Base constructor shared by the hero records: installs the base method table and returns the record. |
| `hero_count_crouch_near_players_mp.c` | 1 | Run when a multiplayer hero crouches, against every other player. |
| `hero_critter_body_tick.c` | 1 | Per-frame hero update while he controls another body: runs the usual animation, camera, sound and scale updates on it, stopping early if the body is left. |
| `hero_crouch_jump_check_mp.c` | 1 | Checks for a jump out of the current state and starts it: state 0xB when R1 is held and jump and the second button mask are pressed close together, otherwise state 7 for a recent jump press once the state is 6 frames old. |
| `hero_damage_flash.c` | 38 | While in states 0x82, 0xB1 or 0x84, for the first 25 frames, flashes the hero's body moby black with a light blue tick every fourth frame and copies the color to the item mobys; afterwards restores the saved color. |
| `hero_decay_momentum_mp.c` | 2 | Shortens the horizontal momentum kept at +0x190 by decel and adds what is left to the velocity; once it is under 0.001 the vector is cleared. |
| `hero_die_mp.c` | 38 | Kills the hero: does nothing if he is already in state 0x90, otherwise (on his own console) tells the other machines who killed him and how, starts the respawn timer and enters state 0x90. keep_weapons is stored and stops the respawn from leaving his weapons behind. |
| `hero_eye_height_set_mp.c` | 10 | Sets the hero's eye height at once from the camera mode and hero state: 2.0 in lock-strafe, 0.6 when low (state 4 or 0x15 in first person, or +0x24FD), 1.75 in state type 3, else 1.15. |
| `hero_eye_update.c` | 1 | Moves the first-person camera's eye: eases its height above the hero toward the target for the character and camera mode, places the eye along his up, keeps it above the water height while swimming and shifts it forward when looking down. |
| `hero_face_camera_mp.c` | 1 | Turns the multiplayer hero towards the camera's yaw: makes it his move angle with the camera's forward row as move vector, runs hero_turn_towards_mp, and counts the frames with no turn error left. |
| `hero_find_rail.c` | 60 | Looks each frame for a rail the hero can get on, when the grind boots are owned and his state allows it. |
| `hero_fire_anim_start_mp.c` | 8 | Starts the firing animation of an item (-1 means the held one) from its weapon table row: on the whole body when the hero is standing freely, otherwise layered on the upper body, on a second layer too for one item kind. |
| `hero_floor_material_marcadia.c` | 1 | from `hero_floor_material_thran` (rac3), `hero_ground_material_update` and `hero_floor_material_tyhrranosis` |
| `hero_frame_marcadia.c` | 1 | The hero's frame routine on this level: the general hero update, floor material and ledge detection, then animation, attachments, items and camera. |
| `hero_ground_ahead_mp.c` | 3 | Returns 1 if the moving hero faces the way he is going (within 30 degrees) and there is ground just ahead, less than 0.37 above and less than 1 below him. |
| `hero_ground_settle_mp.c` | 1 | Settles the multiplayer hero onto the ground: close to it, his height (or in other gravity modes his position) is snapped or sprung onto the ground point. |
| `hero_ground_state_choose_mp.c` | 1 | Picks the multiplayer hero's next ground state from the pad and his motion: R1 (state 4), a stick push (state 2, rewriting the protected byte +0x19E5 and starting its animation), sliding to a halt (state 3), or back to idle (state 0). |
| `hero_guise_anim_remap.c` | 15 | Translates a hero animation id to the matching sequence of the disguise body in use (moby classes 0x1A4E and 0x173B). |
| `hero_hand_item_show_settled_mp.c` | 2 | Shows the hand item moby only when its animation has settled on a sequence of 3 or more and the hero has no moby; otherwise hides it. |
| `hero_hand_smooth_mp.c` | 1 | Smooths a held item's orientation: pushes attach_matrix into a 16-entry history and, when apply is set, writes to the moby's angles the average of the last few entries, leaving out outliers. |
| `hero_handle_hit_vidcomic.c` | 1 | Handles a hit queued on the hero's body: lets shields and armor reduce it, then, when react is set, changes state and knocks him back by body kind, otherwise only starts the invulnerability timer. |
| `hero_held_item_mp.c` | 3 | Records the hero's position in its 32-entry position trail (next index, count). |
| `hero_hit_check.c` | 1 | Handles a hit on the hero. |
| `hero_idle_anim.c` | 1 | Picks the hero's standing animation: special ones for hero forms 1 and 3, one from the held item's row when a0 allows it, 74 at low health, otherwise 0. |
| `hero_in_front_within.c` | 1 | Returns 1 if the hero is within r of the moby in x and h in z and on the side it faces (bearing below 90 degrees). |
| `hero_init_mp.c` | 1 | Initializes a multiplayer hero for player id: binds his moby (obj, or the current one), puts it at the position and rotation snapped to the ground, sets up collision, camera, joint springs and sound handles, and fills in the default values. |
| `hero_item_request.c` | 5 | Asks for an item in the slot its weapon table row gives (hand, or one of the three worn slots); a hand item also has its class loaded if it is not ready. |
| `hero_item_slot_remove_mp.c` | 1 | Empties one of the hero's item slots: marks it leaving, calls the item moby's update once, clears the slot and deletes its mobys (the second moby of slot 3 is kept). |
| `hero_joint_and_point_effects.c` | 8 | Per-frame extras for the hero: hides joint springs 4 and 5 while something is in item slot 1, turns springs 4 to 7 from the values when any is noticeably nonzero, and emits the pending bursts of particles from two points (22 and 23) of his moby. |
| `hero_joint_lean_mp.c` | 3 | Sets the lean and twist targets of four of the hero's body joints according to his state: from the turn rate, the stick and the vertical speed. |
| `hero_joint_spring_update_mp.c` | 1 | Updates one joint spring of the hero: eases its rotation towards the target and applies it and the scale to the joint of its moby, or detaches it once it is back at rest; then resets the target and scale. |
| `hero_joint_springs_init_mp.c` | 1 | Sets up the hero's twelve joint springs: each one's joint number, moby slot, gain, damping and scale. |
| `hero_joint_springs_update_mp.c` | 2 | Updates the hero's twelve joint springs and clears the reset flag. |
| `hero_l02_apply_movement.c` | 1 | Moves the hero for this frame: adds velocity, platform carry and external push, probes the ground, then records how far he actually moved and the speeds derived from it. |
| `hero_l02_idle_sequence.c` | 1 | Returns the sequence the hero should stand in: 1 in disguise, the held weapon's sequence when use_weapon is set and a weapon is ready, 74 at low health, 85 when +0x1474 is set, else 0. |
| `hero_l02_take_hit.c` | 1 | Handles a hit queued on the hero: returns 0 if he cannot be hurt now or nothing hits. |
| `hero_l04_ground_probe.c` | 1 | Probes the ground under the hero each frame: records the floor material, height above ground, normal, slope, water height and ground moby, updates the down direction, and probes both sides for foot tilt. |
| `hero_l08_state_movement.c` | 1 | Sets the hero's speed, heading and turning for the frame according to his state, with special handling for the flip (0xB) and a general stick-driven case that slows him when no other state applies. |
| `hero_l30_collision_size_update.c` | 1 | Sets the target height, center height and radius of the hero's collision body for his body kind and state, then eases the current values towards them; snap jumps straight there first (not for body kind 5). |
| `hero_l30_idle_sequence.c` | 1 | Returns the animation sequence the hero should idle in: depends on the body kind, the weapon held (only when allow_weapon is set), low health, and the byte at hero+0x1474. |
| `hero_l39_ground_probe_mp.c` | 2 | Finds the ground under the multiplayer hero with a line cast along his up axis, and records its height, distance, normal and slope, water level and the moby stood on. |
| `hero_l39_update_state_mp.c` | 18 | Per-frame state update of a multiplayer hero: handles death, falling below the level and opening the quick-select menu, then switches on the current state and changes it according to the pad, the time in the state and the surroundings. |
| `hero_ledge_search.c` | 4 | Looks for a ledge the hero can grab: probes ahead for walkable ground, checks its height and the wall below it, then sweeps along for the edge. |
| `hero_ledge_search_mp.c` | 3 | Looks for a ledge the hero can grab, probably: finds a walkable top ahead, checks the room above and the wall in front, then follows the edge. |
| `hero_local_get.c` | 14 | Returns local player i's hero block (0x4500 bytes each). |
| `hero_lower_along_up.c` | 3 | Lowers a point by depth along the hero's up: out gets the up component of point minus depth times up, and keeps its own position across it. |
| `hero_marker_spawn_mp.c` | 1 | Spawns a marker moby (class 0x1935) for a hero, colored by his team, and returns it; returns 0 for a local hero when `mp_last_local_player_index` is 0, or when no moby is free. |
| `hero_marker_update_mp.c` | 1 | Update of the hero marker: removes it when its hero's +0x2558 is 0, otherwise keeps it 2 units above him, registers its draw callbacks and runs the per-frame one. |
| `hero_moby_hide.c` | 2 | Sets bit 0 of the hero moby's flags, which probably hides him. |
| `hero_mobys_hide_mp.c` | 1 | Hides the hero's body and item mobys (sets mode bit 0 of +0x34, probably "hidden"). |
| `hero_mobys_show_mp.c` | 1 | Shows the hero's body and item mobys again (clears mode bit 0 of +0x34) and restores the body's +0x98 (cleared in state 0x90). |
| `hero_morph_end_send_mp.c` | 3 | For a local hero, queues an end-of-effect event (type 8 when `alternate` is set, else 6) carrying two bytes, unless one of that type is already queued. |
| `hero_morph_event_mp.c` | 2 | Handles a received hero event. |
| `hero_nametags_queue_mp.c` | 1 | Queues `mp_player_nametags_draw` as a draw callback on the hero's body moby, once, when the byte is set. |
| `hero_neck_spring_set_gains_mp.c` | 4 | from rac2-decomp's func_00343028, renamed, constants adapted |
| `hero_orbit_camera_update.c` | 1 | Places the scripted camera 5 units from the hero and 1 up, facing back at him. |
| `hero_orientation_update_mp.c` | 3 | Updates the multiplayer hero's tilt. |
| `hero_pad_button_for.c` | 10 | Maps a default button mask to the one in use: with a non-zero camera setting and Ratchet as the hero, R1 becomes R2, L1 becomes L2 and X also accepts L1. |
| `hero_pad_button_for_mp.c` | 1 | Remaps a button mask for a player whose setting byte is set: X becomes X or L1, L1 becomes L2 and R1 becomes R2. |
| `hero_part_moby_mp.c` | 1 | Returns one of the hero's mobys by slot: 0 his own, 1 the one, 2 the held item; 0 for any other slot. |
| `hero_place_mp.c` | 1 | Places the multiplayer hero at a position (clamped into 2..1021 on each axis) and rotation and resets his matrices, trails, camera and movement; new_state other than -1 is entered through the hero's vtable. |
| `hero_play_sound_mp.c` | 10 | Plays a sound on the multiplayer hero's moby with the given flags. |
| `hero_point_in_front.c` | 31 | Builds a point at a distance and angle in the hero's frame, at the given height, rotates it by his matrix and, if add_position is set, adds his position. |
| `hero_probe_forward_mp.c` | 1 | Tests a line at the given height from just inside the hero's radius to reach ahead of him. |
| `hero_probe_wall_and_drop.c` | 20 | Probes the surroundings ahead of the hero. |
| `hero_proximity_help_mp.c` | 3 | Every 64 frames, until profile flag 8 is set, looks through a list of up to 32 mobys for a visible one close to the hero (within 17 units across and no more than 3 below) and shows a help message for it. |
| `hero_push_direction_mp.c` | 2 | Returns which way the hero pushes the stick relative to where he faces: 0 and 1 the two sides (probably left and right), 2 ahead, 3 behind. |
| `hero_remote_apply_pad_mp.c` | 1 | Loads the next received input into a remote player's stand-in pad: saves the previous button words, clears the current ones and applies the 20 bytes held in his player data. |
| `hero_remote_camera_mp.c` | 17 | Updates a remote player's camera from his current network packet: takes the frame's packed aim when the packet carries one, then places the pivot above the hero, at a height that depends on his state and state type, and behind him along the aim in some states. |
| `hero_remote_force_state_mp.c` | 8 | Forces a remote hero into the received state cmd. |
| `hero_remote_input_mp.c` | 1 | Reads a remote player's input for one of the four frames in his current network packet: takes the position, rotation and state on the first frame, feeds the recorded pad data into his stand-in pad, nudges him toward the received position and updates his stick input. |
| `hero_remove_up_component_mp.c` | 1 | Copies in to out with the component along the hero's up axis removed; the axis is world z, the ground normal or the down direction, by gravity mode. |
| `hero_reset.c` | 30 | Resets the hero: restores kept armor, clears the hero block, finds the moby of class 0 and drops it onto the ground, then restores defaults (wrench in hand, full health of at least 10, empty joint springs and sound slots) and copies him into camera 0. |
| `hero_reset_body_mp.c` | 13 | Resets the multiplayer hero's body and state: sets his collision heights and radius, clears the protected state byte, enters state 0, publishes him to the camera and records his moby's color. |
| `hero_reset_state.c` | 1 | Puts the hero back into his resting state: state 0 for body kind 0, state 81 for body kind 3, and nothing for other bodies. |
| `hero_rotate_about_center_mp.c` | 3 | Rotates the hero by the angles passed in the float argument registers about a point 0.6 above his origin. |
| `hero_rotate_about_point_mp.c` | 1 | Rotates the hero by the extra angles (x, y, z) while keeping the point at offset pivot from his origin fixed in place. |
| `hero_scale_velocity_mp.c` | 1 | Scales the hero's motion by factor: the four velocity vectors and the speed. |
| `hero_sequence_relocate.c` | 1 | Relocates one animation sequence of the hero's class, which is kept outside the class data: its offsets count from the sequence's own start. |
| `hero_set_character_vidcomic.c` | 1 | Changes the hero's body to the given kind and moby if it differs: stops firing and sounds, sets up health and per-body values (Clank, or the vid-comic form with its movement limits), then enters the given state. |
| `hero_shadow_update_mp.c` | 35 | Updates the hero moby's ground shadow: eases its direction, casts lines towards the ground around him and sets the shadow's height and depth. |
| `hero_shape_knockback_mp.c` | 3 | Shapes a knockback vector relative to the hero's up axis: with big set, scales its horizontal and up parts by the two numbers; otherwise sets the horizontal length and the up component to them. |
| `hero_size_update.c` | 1 | Chooses the hero's body dimensions from his form and state, then moves the live values toward them. |
| `hero_slide_off_steep_mp.c` | 1 | For an airborne hero near the ground and against a surface steeper than 50 degrees, removes the velocity heading into it and adds a little downward speed. |
| `hero_slope_angle_mp.c` | 12 | Returns the angle of v away from the hero's up axis, which for a surface normal is its slope. |
| `hero_spawn_local_mp.c` | 4 | Spawns the hero of local player idx at the start of a multiplayer match: builds the record and its moby, places it, sets up camera, pad, health and network data, and hands out the starting weapons. |
| `hero_spawn_remote_mp.c` | 10 | Spawns the hero of a remote player from his shared player data: builds the record and its moby, places it at the received position and rotation, and sets up health, weapon settings, model and camera. |
| `hero_squash_stretch_mp.c` | 1 | While the flag is set, applies the hero's scale vector in his own frame to his body moby and his attached mobys, then eases the scale back to 1 and clears the flag once it arrives. |
| `hero_stand_transitions.c` | 1 | Ground movement checks for the standing hero: changes to the state for a button press, stick movement or sliding speed, and otherwise picks the idle state and animation. |
| `hero_state_attack_mp.c` | 1 | State handler for a melee attack step: lunges at the target with a speed that depends on the distance and the attack's row in the attack table, turns towards the target or stick, and moves the hero. |
| `hero_state_float_mp.c` | 1 | State handler for hero states 0x7E and 0x90: spawns a class 0x52A moby once, fades it in while keeping it on the hero's moby, damps the hero's horizontal speed and runs `hero_float_height_update_mp`, which bobs him at water height. |
| `hero_state_history_push_mp.c` | 12 | Records the hero's current state in his history: shifts the 8 saved states, state types and state timers down, stores the current ones in front, and updates the previous and second-previous state fields. |
| `hero_state_movement_florana.c` | 1 | Steers the hero's velocity and turning for his current movement state: air control, gliding and the other special states each have their own limits; the default turns toward the stick and slows him by ground type and slope. |
| `hero_state_movement_vidcomic.c` | 1 | Computes the hero's velocity for his current state in the vid-comic levels: turning, speeding up and slowing down, with special handling for jumps, flips, strafing, wall jumps, ledge checks and sliding. |
| `hero_state_stand_mp.c` | 9 | State handler for the standing and crouching states: faces the hero along the camera or stick, plays the turn-on-the-spot or idle animation, brakes to a stop (or accelerates in state 3) and moves the hero. |
| `hero_state_swing_mp.c` | 2 | State handler for swinging from a target moby: turns and tilts the hero towards it, lets the stick pump the swing, keeps him on the rope length, which springs towards its set value, and picks the swing animation at each turn of the arc. |
| `hero_stick_move_tilt_scaled.c` | 1 | Applies stick movement and, when the resulting speed is positive, replaces it with a tuned speed scaled by the value at hero +0x2838 (probably stick tilt). |
| `hero_stick_move_vidcomic.c` | 1 | Sets the hero's move angle, move vector and target speed (max_speed times the stick length) from the left stick; mode 1 zeroes a small stick axis. |
| `hero_stop_at_ledge_mp.c` | 1 | Ledge guard: probes downward a little ahead of the moving hero (at least min_distance away) and, when there is no walkable ground there, stops him and returns 1. |
| `hero_stop_motion_mp.c` | 1 | Stops the multiplayer hero: zeroes his motion vectors and speeds, calling `mp_hero_clear_move_speeds` along the way. |
| `hero_strafe_buttons_update_mp.c` | 29 | Keeps the count of held strafe buttons: L2 and R2 presses raise it and releases lower it. |
| `hero_strafe_update_mp.c` | 1 | Saves the previous move vector and angle, ticks the two strafe timers, scales the hero's speed by the result for the current strafe side, turns him towards the camera's yaw (`hero_face_camera_mp`) and clears the turn rate and error. |
| `hero_surface_bob_mp.c` | 6 | In state 0x7E, or in state 0x90 entered from 0x7E, bobs the hero's body moby using the phase values. |
| `hero_take_hit_mp.c` | 11 | Handles the hit pending on the hero's moby: ignores it when he is dead or protected, otherwise damages him, changes his state and adds the knockback to his velocity. |
| `hero_target_score_mp.c` | 7 | Scores a moby as a target for the hero; lower is better. |
| `hero_teleport_mp.c` | 1 | Places a multiplayer hero at a position and rotation while keeping its current state, then restarts its position smoothing at the new position with the current network time. |
| `hero_teleport_particles_mp.c` | 1 | Spawns the smoke-like particles of the hero's teleport at position, `hero_teleport_particle_count_mp` of them, half rising and half falling; for a local player in first person it also puts 50 in front of the camera. |
| `hero_timers_update_vidcomic.c` | 1 | The hero's per-frame upkeep in the vid-comic levels (30 on): runs down his timers, ends timed effects (sooner when his health is gone), damages some mobys near him, detects that he is stuck while falling and ends that as a death, and refreshes a few points and values that depend on which body he has. |
| `hero_transitions.c` | 2 | Decides from input, ground and hits which state the hero goes to. |
| `hero_transitions_vidcomic.c` | 2 | The hero's per-frame state dispatcher in the vid-comic levels. |
| `hero_try_jump_mp.c` | 1 | Starts a jump if the jump button was pressed within the last window ticks: a flip jump (state 0xB) with R1, or when strafing and pushing sideways or back, otherwise the normal jump (state 7). |
| `hero_update_joints_mp.c` | 5 | Builds the hero moby's joint matrices in world space and keeps three of them (the joints depend on the item held); for items 6 and 12 it also keeps a fourth. |
| `hero_update_l30.c` | 1 | from `hero_update` (src/levels/shared/hero/hero_joint_and_point_effects.c) |
| `hero_update_mp.c` | 6 | Runs one hero's per-frame update: saves the old position, calls the class update, records yaw and position trails, rebuilds its matrices, updates collision size and ground, and for a local hero checks the movement line for a collision that puts him into state 0x76. |
| `hero_update_state.c` | 1 | Runs the hero's current state (hero +0x25C4) for one frame: a switch over the state that steers, sets the target speed and velocity, applies gravity, picks animations, poses body joints and deals attack damage as each state needs. |
| `hero_update_state_mp.c` | 7 | Multiplayer hero state update: switches on the hero state and runs its movement, directly or through the state's handler. |
| `hero_update_state_vidcomic.c` | 1 | The vidcomic levels' copy of hero_update_state (`hero_update_state`): one frame of the hero's movement, switched on his state (hero +0x25C4), setting his turn, speed, velocity, animation and effects, with extra states 0x9A-0xAE for these levels. |
| `hero_update_timers.c` | 1 | The hero's per-frame upkeep: advances his frame counters, counts down his timers (Inferno Mode and the bolt multiplier among them, with warning beeps), and watches for a few conditions such as getting stuck or sinking out of the level. |
| `hero_update_timers_mp.c` | 8 | Per-tick upkeep of a multiplayer hero: advances his counters and timers, hurts him when a fast class 0x107C moby (probably a vehicle) runs into him, counts how long a falling hero has barely moved, and kills him below height 1. |
| `hero_update_vidcomic.c` | 1 | Per-frame hero update of the vid-comic levels: runs the shared hero systems and, for body kind 5 (probably the vid-comic Qwark), keeps him in the depth plane, handles hits and landing, flashes him while invulnerable and turns him to face left or right from the stick. |
| `hero_velocity_steer.c` | 1 | Steers the hero's velocity toward his goal speed and direction, changing it by at most amount per frame, with up to three times that when reversing. |
| `hero_vertical_velocity_mp.c` | 3 | Updates the multiplayer hero's vertical velocity for the current state: applies gravity along the gravity mode's up axis, and runs the jump, where holding the jump button raises the target height and so adds upward speed. |
| `hero_walk_anim.c` | 12 | Sets the hero's walk animation and playback rate from his speed. |
| `hero_walk_anim_update_mp.c` | 6 | Updates the hero's walking animation: the backpedal sequence while strafing backwards, otherwise one of two gaits chosen by speed (keeping the stride's phase when switching), and sets the animation speed from his speed. |
| `hero_walk_in_from_behind.c` | 1 | Finds the ground 0.75 units behind the hero and, if it is within 0.3 of his height, moves him there and sends him walking back to where he stood. |
| `hero_wall_collide_mp.c` | 2 | Casts two lines ahead of the moving multiplayer hero. |
| `hero_wall_push_out.c` | 1 | While the hero moves, probes ahead at two heights for a steep wall (50 degrees or more) and removes the part of his velocity going into it. use_facing probes along his facing instead of his velocity. |
| `hero_wall_slide.c` | 39 | Probes along the direction of the hero's intended velocity and, against a surface steeper than 50 degrees or of material 8 or 12, removes the part of the velocity that points into it. |
| `hero_wall_slide_vidcomic.c` | 1 | Probes ahead along the hero's intended velocity and, when it meets a surface steeper than 50 degrees or of material 8 or 12, removes the part of the velocity going into it. force probes along his facing instead. |
| `hook_gadget_hook_spawn.c` | 1 | Spawns a moby of class 0xD1 attached to owner: it takes owner's matrix and the position of owner's point 0, keeps owner and a float in its pvars and starts in state 0. |
| `hook_gadget_hook_update.c` | 1 | Update of the class 0xD1 moby that a class 0xD0 owner holds: it removes itself once the owner is gone or no longer points back at it, and otherwise picks its animation sequence from the owner's state. |
| `hook_gadget_update.c` | 1 | Update of the hero's hook gadget, probably the Hypershot: shows target markers, throws the hook moby at a swing or pull target and reels it back, and, for a marked target, damages it and starts electric arcs to it. |
| `layered_water_draw_l02.c` | 1 | Draw callback of the path-shaped water surface. |
| `layered_water_init_l02.c` | 1 | Initializes the path-shaped water surface: sets up the layer count and scroll offsets, converts the spin period, scale and drift to their per-frame forms, stores the center of the path's bounding box and sets flags 0x41 on the linked moby. |
| `layered_water_scroll_layers.c` | 1 | Scrolls the texture offsets of each water layer by one frame: the layer's base speed, plus the drift and an optional swirl, wrapped to the fractional part. |
| `layered_water_update_l02.c` | 1 | Update function of what is probably a water surface shaped by a path: initializes it, scrolls its layers and queues the draw callback. |
| `morphed_player_list_add.c` | 1 | Adds a moby to the player animal list; when the list is full, ends a random one and takes its slot. |
| `morphed_player_list_clear.c` | 3 | Empties the 16-slot list of player animals. |
| `movement/hero_move_mp.c` | 3 | Moves the hero for one tick: limits his intended velocity, adds it and the carry to his position, resolves collision (again after any extra push) and records the resulting velocity, speeds and slope. |
| `movement/hero_move_to_with_vector.c` | 1 | Stores a goal position, a second vector and a flag in the hero's move-to block, and puts him into state 0x66 unless he is already in one of the states 0x66 to 0x69. |
| `mp_hero_clear_move_speeds.c` | 1 | from rac4-decomp's func_00162968 |
| `mp_hero_marker_draw.c` | 1 | Draw callback of the hero marker: when `mp_last_local_player_index` is set and the current view (`split_screen_view_index`) is its owner's own, calls the moby removal routine on it; otherwise clears its flags 0x41 so that it shows. |
| `mp_hero_state_jump.c` | 2 | State handler for the multiplayer hero's jump states: turns and moves him with the stick, applies the jump's forward step and height tracking, marks when he starts to fall, records the afterimage history for some states and, in state 0x10, damages what is in front of him. |
| `mp_player_find_by_moby.c` | 3 | Finds the multiplayer player whose moby field is this moby, stores it in `player_out` and its UID in the moby's +0x90. |
| `mp_player_nametags_draw.c` | 5 | Draw callback for a player's view: draws the hero's queued sprites and timed screen flash, then the names (and tags) of the other players who are on screen, on the same side of a height split and in sight, in team colors and faded when they are out of health or in some states. |
| `mp_player_remove_client.c` | 3 | Removes the multiplayer player who belongs to a departing client: marks his slot, shows a message with the client's name, frees his hero and attachments, releases his vehicle seat and hands over the units and level gubers that console owned. |
| `platform_hero_side.c` | 5 | Says which end of the platform's run the hero is nearer: 1 the start, 0 the far end (cuboid at pvars+0x90, or pvars+0xAC above the moby), 2 if it has neither. |
| `player_callback_add.c` | 1 | Adds a callback to the player's list of up to 16, unless it is already there. |
| `player_moby_list_add.c` | 3 | Puts a moby in the first free one of the player's four slots in `player_moby_lists_mp`; does nothing when all are taken. |
| `player_moby_lists_coll_off.c` | 1 | Removes collision from every moby in the per-player lists (8 players, 4 each). |
| `player_start_vehicle_board.c` | 1 | Starts a player boarding a vehicle: stores the spot and heading, clears +0x13D0, and, unless the scrambled state byte already says state 100, 0x65 or 0x66, switches the player to state 0x66 through its vtable, sets +0x13D4 and records the vehicle moby and the kind (+0x13D8, 0x32). @param player the player record @param position where it stood @param vehicle the vehicle moby @param board_kind 0x32 from the pad @param facing heading. |
| `point_near_local_hero_in_view_mp.c` | 1 | Returns 1 when the point passes the camera view test and lies within 6 units of any local player's hero; returns 0 if the moby's byte is clear. |
| `triggered_swing_update.c` | 1 | Update of a triggered swinging part: when triggered it eases its angle from rest to the open angle, holds it there while the trigger stays, then swings back, playing a sound while it moves. |
| `unit_spawn_hit_linked_player.c` | 1 | After a unit (Ball Bot, Shock Droid or Ranger legs) is created, finds the slot in the 16-entry table `unit_link_player_mobys_mp` whose pVar +0x70 points at the new unit and queues a damage entry for the pair (damage_queue_add_unpushed, flag 0x10000, white colour, 5.0). |
| `wrench_line_shorten_mp.c` | 1 | Shortens a wrench hit vector by its angle off the hero's facing: full length straight ahead, falling evenly to 70% at 105 degrees and beyond. |
| `wrench_spark_burst_mp.c` | 1 | Emits a burst of spark pairs at a point, each pair with a random direction, size and spin. |
| `wrench_sparks_mp.c` | 1 | Sparks for a wrench hit: sprays 20 streaks from the collision hit point towards the hero's camera and 10 short flashes around it, plus extra bursts during swing sequence 0x27. |
| `wrench_swing_trail_draw_mp.c` | 1 | Draws the glowing swing trail of the multiplayer wrench (class 0x18AB) as textured quads from the table for the current swing sequence (hero animation 0x17 to 0x19 or 0x27). |
| `wrench_sync_anim_mp.c` | 1 | Keeps the wrench's animation in step with the hero's. |
| `wrench_update.c` | 1 | Update of the wrench: it follows the hand, hits what a swing reaches, and flies and comes back when thrown. |
| `wrench_update_mp.c` | 7 | Per-frame update of the multiplayer wrench. |

## `src/boot_elf/text/hero/`

| File | Functions | What it has |
|---|---:|---|
| `clank_ring_draw.c` | 2 | Draws Clank's four-slot command ring. |
| `clank_ring_init.c` | 1 | Initializes Clank's four-slot ring widget: four slots, the first page, and the same size and fade state as the quick-select ring. |
| `clank_ring_update.c` | 1 | Updates Clank's four-slot ring: picks a slot with the stick or d-pad, stores the choice when the button is released (dropping options that are not available) and closes the widget. |
| `gadget_buffers_init.c` | 2 | Clears the gadget buffer area and marks its three resident-gadget slots empty (-1). |
| `gadget_preload.c` | 6 | Looks up the gadget with this id and reads it into the given slot, unless the slot already holds it. |
| `gadget_read.c` | 1 | Starts reading a gadget into buffer for a slot, its sound data first unless skip_sounds is set. |
| `gadget_sounds_read.c` | 1 | Disc read callback for a gadget's sound data: sends it to the sound processor's buffer for the slot, waits for the transfer, then reads the gadget's own data. |
| `hero_gear_invalidate.c` | 1 | Sets the words at D_001D4B60 (probably the current armor), `wrench_current_look`, `clank_texture_state` and +0x18 and +0x30 of D_0016C580 to -1. |

## `src/frontbin/hero/`

| File | Functions | What it has |
|---|---:|---|
| `clank_ring_draw.c` | 1 | Screen y in the HUD's scale, rounded; the video-mode test (`gui_widescreen_enabled` == 1) picks one of two offsets that are both zero, which leaves retail's li 1 / lw `gui_widescreen_enabled` before each rounding. |
