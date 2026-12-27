# Code index: moby

Every file with functions of this system, with one line about the main function of each. How the system works is in
[mobys.md](../mobys.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/moby/`

| File | Functions | What it has |
|---|---:|---|
| `append_unique_moby_index.c` | 2 | from rac4-decomp's func_00477A98 |
| `ball_bot_spawner_moby_update.c` | 1 | Moby update of the Ball Bot spawner (class 0x19F6). pVar +0x1B0 is the boot state: 0 new, 1 create message due, 2 running. |
| `checkpoint_moby_update.c` | 1 | Update of a checkpoint moby: once its conditions hold and the hero is in its trigger cuboid, saves a checkpoint just above the ground at the moby, with its rotation. |
| `class_9bb_call_first_handler.c` | 1 | Looks up the handler table of moby class 2491 and calls its first entry with the same five arguments; returns 0 when there is no table. |
| `class_interface_data_none.c` | 1 | Class interface lookup for a class with no data: sets both outputs to 0 and returns 0. |
| `class_interface_get.c` | 2 | Returns the 36-byte interface entry of an object class, or 0 if the class has none; the slot it shares with another class chooses between two index tables. |
| `class_sound_play.c` | 1 | Plays sound `sound_index` from the sound table of moby class `class_id` on `owner` at full volume, and records the sound and class in the slot. |
| `draw_object_ribbon_pair_pal.c` | 1 | Draw callback of the beam: scrolls the texture offset (wrapping every 8 units) and draws the two point strips with their own settings. |
| `find_nearest_class_166f_moby.c` | 2 | Returns the moby of class 0x166F nearest to the given moby, searching the list at `mp_moby_list_head`, or 0 if none is within 9999. |
| `floating_attachment_moby_update.c` | 1 | Update function of a moving moby with attached parts. |
| `megabot_weapons_and_path.c` | 44 | Blends the moby and its part moby (pvars +0x260) into animation sequence a2, unless the moby is already playing it. a3 and a4 are passed on to moby_anim_blend. |
| `moby_aim_point_mp.c` | 2 | Writes a moby's aim point: its position raised along its up axis by the height in its damage record, or the plain position when it has no record. |
| `moby_align_to_ground.c` | 2 | Tilts the moby to match the ground: casts a ray from one unit up its up axis to one unit down and, on a hit, takes the surface normal as its new up axis and rebuilds its rotation. |
| `moby_anim_blend_flags.c` | 9 | moby_anim_blend with a flags argument (1: bit 8 of the pose slot, 2: bit 9, 4: force a new pose slot, 8: skip `moby_play_triggers_until`, 0x10: set b7E bit 4). |
| `moby_anim_frame_number.c` | 7 | Returns the moby's current animation frame number, interpolating between the time stamps of its two keyframes by the blend fraction. |
| `moby_anim_frame_position.c` | 1 | Returns a moby's position in its animation: the value at +4 of the keyframe data, divided by 16 (probably a frame number), interpolated between the previous and current keyframes by anim_time. |
| `moby_anim_layer_add_mp.c` | 1 | Takes a free record of the 24 animation layers, points it at joint list list_index of the moby's class and links it into the moby's layer list. |
| `moby_anim_layer_new.c` | 7 | Takes one of the 16 animation layers for the moby's class point `point`, with `buffer` as its buffer, and links it into the moby's list. |
| `moby_anim_layer_update_mp.c` | 1 | Advances one animation layer by a frame: steps the blend phase through keyframes, unpacks the current and next ones and builds the pose. |
| `moby_anim_process_mp.c` | 1 | Flushes the cache, copies 2 KB of data to scratchpad 0x70003800 and runs the moby animation processor over the current list. |
| `moby_apply_nearest_environment_mp.c` | 1 | Finds the environment point nearest the moby (within 20 units) and applies its settings: the moby's color and +0x38 word, the sound mix, the music track and, when the point has a range, the fog color and distances. |
| `moby_attach_to_joint.c` | 2 | Puts a held moby on a joint of its owner: the part takes the joint's position and axes, flags 1, 2 and 4 negating the first, second and third axis. |
| `moby_axis_vector.c` | 4 | Gives in v a vector of length x along the moby's first matrix axis (probably forward). |
| `moby_bank_to_velocity.c` | 1 | Banks a moby into its sideways motion: moves its x angle toward a lean proportional to the velocity along its left axis, full lean at 0.12 units a frame, after first pushing it against the turn rate. |
| `moby_bearing_to_point.c` | 1 | Returns the angle of a point in the moby's own space, taken from the x and y of the offset to it. |
| `moby_break_apart.c` | 17 | Throws the moby's pieces with crate_debris_spawn, unless byte +0xE of its damage record is 2. |
| `moby_break_explode.c` | 1 | Breaks a moby: plays sound 0 and throws the pieces chosen by piece_mask, then at a point offset along one of its axes and above it spawns glints, sprays particles and sets off an explosion, drops bolts and removes it. |
| `moby_break_with_effects.c` | 1 | Destroys a breakable moby: plays its sound 0, throws its debris, optionally spawns a replacement moby, and adds any of glint pieces, a particle spray and an explosion at a point offset along one axis of its matrix (both offsets scale with the moby). |
| `moby_burn_particles_tinted.c` | 1 | Like `moby_volume_flames`, spawning particles over a moby's volumes, but the ones on volume records are tinted 0xAF8080, rise more slowly and use a random one of three textures. |
| `moby_burst_debris.c` | 1 | Throws the pieces (bangles) of a moby apart: for each piece of the class (`moby_class_bangles`) whose bit is set in piece_mask (and not skip_piece) it throws a drop (drop_spawn) with a random speed in the six-float range (the x and y components may be negative with flags 2 and 4, flags 8 keeps the world frame), size and life from the two ranges; pieces in big_mask become the second kind. |
| `moby_carry_pose.c` | 5 | Carries a position and facing through a platform moby's motion this frame, writing the results to a4 and a5. |
| `moby_change_class.c` | 2 | Changes a moby into another class in place: swaps its class data and collision, keeps its relative scale and restarts animation 0. |
| `moby_change_to_state_2.c` | 1 | Changes the moby to state 2. |
| `moby_class_interface.c` | 1 | Returns the moby's 36-byte class interface entry, chosen by its byte +0x22 and by whether that entry's class id matches the moby's. |
| `moby_class_list_add.c` | 1 | Adds the moby's class to a list of classes unless it is already there. |
| `moby_class_prepare_mp.c` | 1 | Prepares a loaded moby class: turns its offsets (packets, tables, animation sequences) into pointers, remaps its texture indices through remap, writes the CLUT block numbers it needs and builds its texture registers. |
| `moby_color_pulse.c` | 1 | pulses the moby colour: each channel waves by its amplitude around base + amplitude / 2, over a period of frames * 5 / 6 (PAL), then fades the moby's colour (0x78) toward it |
| `moby_color_pulse_rgb.c` | 1 | Pulses a moby's color: a sine over `period` (given in 60 Hz frames, scaled to 50 Hz) swings each channel around the base value plus half the swing, and the moby's color eases 6% of the way there. |
| `moby_colour_pulse_update.c` | 3 | Steps a moby's color pulse: fades from the first color to the second, then back, then stops with the first color. |
| `moby_copy_visibility_from_parent.c` | 1 | Makes a child moby visible exactly when its parent is. |
| `moby_damage_source_id_mp.c` | 2 | Returns a small id for the weapon or source behind a moby: fixed values for some class ids, the value stored in a hero record that holds the moby, or the matching row of a 16-entry class table; 0xFF if none matches. |
| `moby_data_block_get.c` | 2 | Class interface lookup that returns the 8-byte block at pVar +0x20 and its size. @param a0 the moby. @param a1 receives the pointer. @param a2 receives the size 8. |
| `moby_debris_throw.c` | 1 | Throws debris pieces off a moby (`crate_debris_spawn`), unless its damage record has the value 2. |
| `moby_dissolve_update.c` | 5 | Update function of a dissolving effect moby: over a countdown it tints and fades itself, keeps up to four drifting copies of itself alive and draws particles and streaks. |
| `moby_draw_joint_glows.c` | 1 | Draw callback for a moby: draws the effects attached to its joints, first the camera-dependent glow at joint 11, then the three sprites at joint 8. |
| `moby_emit_glare_burst.c` | 4 | Throws count glares from a point offset along one axis of the moby's matrix (offsets scale with the moby), with the point jittered and each velocity along that axis plus a random sideways spread. |
| `moby_emit_smoke_puff.c` | 1 | Emits a puff of drifting smoke-like particles from the moby: from class point 0 while animation 1 plays, otherwise from its bounding sphere center. |
| `moby_empty_update_15.c` | 1 | Does nothing. |
| `moby_empty_update_16.c` | 1 | Does nothing. |
| `moby_empty_update_17.c` | 1 | Does nothing. |
| `moby_empty_update_21.c` | 2 | Does nothing. |
| `moby_empty_update_22.c` | 1 | Does nothing. |
| `moby_empty_update_23.c` | 1 | Does nothing. |
| `moby_enabled_in_game_mode.c` | 1 | Tells whether a map object is used in the current game mode. pVar +0x8C is its mode filter: 0 always, 1 to 3 only when the game mode word (`mp_match_settings_l40` +0x180) is 0 to 2. @param a0 the moby. @return 1 when enabled. |
| `moby_event_pending_kind0.c` | 2 | 1 when the moby has a queued guber event of kind 0 (moby_guber_event_find). @return 1 or 0. |
| `moby_explosion_effects.c` | 6 | Destruction effects for the moby: an explosion at its position, a call to `moby_break_apart` (probably throwing its pieces) with the walker's current step as their velocity, or zero if it is not a walker, and its class sound 3. |
| `moby_fade_effect_update.c` | 25 | Update of an effect that fades another moby in, or out when its mode byte is set. |
| `moby_fade_move.c` | 1 | Fades a moby out by fade_out a frame until the timer runs out, then puts it at a position and rotation and fades it back in by fade_in a frame (up to 0x80) for `frames` more; phase goes 0 (out), 1 (in), 2 (done), and a phase also ends when `moby_shape_sparks_spawn` (given the last two arguments) returns 0. |
| `moby_find_by_uid.c` | 3 | Returns the moby whose halfword (probably its unique id) equals `uid`, or 0. |
| `moby_find_class.c` | 1 | Returns the first moby of the given class in the level's moby array, or 0 if there is none. |
| `moby_frame_rotation_matrix.c` | 1 | Writes to out a rotation matrix made from the data of the moby's current animation frame: `anim_joint_key_unpack` unpacks it and `front_mat3_from_quat` builds the matrix; probably the root joint's orientation. |
| `moby_front_point.c` | 1 | Writes the point at a fixed distance (`moby_front_point_distance`) along the moby's forward row from its position. |
| `moby_get_end_points.c` | 1 | Writes two points on either side of the moby along its forward row, at the distance in `moby_end_point_distance`. |
| `moby_ghost_create.c` | 1 | Creates a ghost copy of a moby for the dissolve effect: same class, relative scale and animation pose, attached to the original and with no collision. |
| `moby_glows_update_mp.c` | 1 | Adds per-frame glow effects to the mobys in the list `scene_player_mp`, choosing the color and pulse rate by class; class 0xE29 instead gets mode bit 0x800. |
| `moby_gravity_up.c` | 3 | Gives the level's up vector at the moby's position; the output and direction flag are passed straight on to `gravity_direction`. |
| `moby_ground_probe_when_near.c` | 1 | While byte +0x31 is set and the moby is within 32 units of D_L13_001E2140 (probably the camera), probes the ground under it and sets byte +0x6F to 30. |
| `moby_group_set_triggered.c` | 1 | Sets or clears the triggered bit on every moby in a moby group. |
| `moby_group_share_lighting.c` | 1 | Applies environment lighting to the first moby of a group and copies its lights word to the others. |
| `moby_guber_event_find.c` | 1 | Returns the pending guber event of the given type for a moby's guber, or 0. |
| `moby_guber_event_send_block.c` | 2 | Queues a kind-0 network event (priority 250) for a moby and writes 8 bytes into it, then flushes its kind-1 event if one is waiting and marked ready. @param id the moby. @param value pointer to the 8 bytes. |
| `moby_guber_event_write_value.c` | 1 | Writes a float and 8 bytes into the moby's kind-2 event (creating it with priority 250 when none is queued) and sets its send priority from the float: 0 when the float is at least 5 percent of the health (pVar +0x34), else 250. @param moby the moby @param bytes the 8 bytes @param value the float |
| `moby_guber_kind.c` | 3 | Gives the kind byte of the unit-table entry at moby +0x90: 1 when this console owns the unit, 0 without an entry or when it does not. @param p the moby. |
| `moby_guber_release.c` | 4 | Switches off the active unit-table entry (of 50) that belongs to the moby at this address and sends its destroy message. |
| `moby_guber_send_two_words.c` | 1 | Queues a network event of kind 250 for a moby (moby_guber_event_new) and writes two 32-bit values into it (guber_event_write). @param a0 the moby. @param a1 first value. @param a2 second value. |
| `moby_has_event_0.c` | 9 | Returns 1 if a network event of type 0 is already pending for the moby. |
| `moby_hero_interact_ready.c` | 2 | Returns whether the moby may act on the nearby hero now: false in certain hero states or cameras, when he is not grounded, or when he is farther than 2r; otherwise true once the counter at `frame_counter` has reached a1. |
| `moby_hero_scene_start.c` | 1 | Starts a scripted scene: fades to black, teleports the hero to a spot in front of the point in the pvars, aims a scripted camera at it, moves this moby to the hero and plays its animation and the hero's, then sets state 2. |
| `moby_hide_by_game_mode.c` | 1 | Hides the moby and turns its collision off while the word at `game_mode_current` is 2, and restores both from its class otherwise. |
| `moby_is_class_cdb.c` | 1 | Returns whether the moby's class is 0xCDB. |
| `moby_is_class_type_9_mp.c` | 1 | Returns 1 if obj is a pointer inside the moby table and its class has type 9 (byte +0x46). |
| `moby_joint14_position.c` | 1 | Writes the world position of the moby's joint 14 to a1. |
| `moby_joint2_glow_draw.c` | 1 | Draw callback: draws a camera-facing glow quad just off the moby's joint 2. |
| `moby_joint_point_local.c` | 2 | Poses the joint chain for class point `point` and writes that joint's position, scaled by the moby's scale, to `out`. |
| `moby_joint_smoke_emit.c` | 2 | For a moby of class 0x1C86 only, emits a smoke puff and a spinning sprite moving down from one of its joints. |
| `moby_jump_anim_update.c` | 1 | Sets the animation speed of a jumping moby so the sequence keeps step with the jump: before frame lo it aims to reach lo by the time vertical speed f1 runs out under gravity f2; after that it stops at hi until the ground is near, timing the rest to the predicted fall. |
| `moby_killed_default.c` | 1 | Reports the moby as killed, with the default arguments 0 and 3. |
| `moby_knockback_step.c` | 17 | Moves a knocked-back moby one frame on an ordinary level: gravity, ground and wall collision, bouncing, turning and animation speed, with a splash by some classes on a surface of material 0 (probably water). |
| `moby_l13_group_alert.c` | 2 | Alerts the moby's group: sets the alert word in the pvars of every member of its own class, of class 0x16BD and of class 0x1B39. |
| `moby_lerp_to_cuboid.c` | 1 | Places a moby part of the way from a start pose to a cuboid's position and rotation. |
| `moby_lights_from_hero.c` | 1 | Copies the eight bytes of lighting from the hero's body moby to this moby. |
| `moby_link_position_get.c` | 1 | Gets the position a linked moby points at: the point-table row w0 (`level_cuboids_l40`, 128 bytes a row, +0x30) when w4 is -1, else the position of the moby with that index (w4); its z is raised to at least the moby's own z. @param moby the linking moby @param position out: where it points. |
| `moby_look_at_hero.c` | 4 | Turns the character's head and neck toward a look target: the point in pvars if forced, else the hero while he has recently moved close in front, else straight ahead. |
| `moby_look_at_update.c` | 1 | Turns two joint layers so a moby looks somewhere: at the point in the look block when one is set, otherwise at the hero when he is close and in view, or in a random direction changed at random intervals. |
| `moby_make_guber.c` | 10 | Always returns 0. |
| `moby_marker_kind_get.c` | 1 | Returns 0 if the word at pvars +0x174 is set. |
| `moby_motion_record_update.c` | 1 | Each frame passes the moby's movement since last frame, with its old and new rotation, to the record at pvars +0x30, probably so that whatever stands on it is carried along. |
| `moby_move_and_collide.c` | 1 | Moves an object by a movement vector and resolves collisions: a line test ahead of the move, up to 6 sphere pushes (radius, raised by height), and a ground line test below it that lifts it by 0.3 of the gap. |
| `moby_move_collide_mp.c` | 5 | Moves a moby towards a target point as a sphere of the given radius, sliding along what it hits, raised by height (plus step) and capped at a ceiling unless that is -1. |
| `moby_offset_along_gravity.c` | 2 | Calls `offset_down_gravity` at the moby's position, passing on the other arguments: probably out = in moved by a distance along gravity, a negative distance moving up. |
| `moby_owned_by_console.c` | 2 | 1 when this console owns the moby (the index modulo the client count is the own client index); for another client's moby, 0 if `mp_client_present` says that client is present, else the answer of `net_client_is_heir`. @return 1 or 0. |
| `moby_owner_guber.c` | 3 | Returns the guber behind a moby: first whatever the +0x20 entry of its class interface gives, otherwise the guber of its topmost parent. |
| `moby_particle_spray.c` | 1 | Sprays count particles from a point on the moby (or a world point), scattered by spread, with the moby's frame applied to the velocity and a downward pull; color_set picks the color range. |
| `moby_pick_end_point.c` | 1 | Picks which of the moby's two end points to use: one that the route check joins to the hero, else one that lies on a route node, else the one nearer the hero. |
| `moby_pvar_point_position.c` | 1 | Gives in vec the world position of the point stored of the moby's pvars. |
| `moby_pvar_set_mode_arg.c` | 2 | Sets two shorts in a record the pVar points to (+0xC = 4, +0xE = the argument). @param t the moby. @param v the value for +0xE. |
| `moby_random_points_in_shapes.c` | 1 | Picks random points inside the collision shapes (spheres, capsules and boxes, up to 20) of a moby's class, weighted by their volume, for effects such as sparks. |
| `moby_reenter_state.c` | 1 | Sets the moby to the state it is already in (sub-state 1), so that the state's entry code runs again. |
| `moby_relative_yaw.c` | 3 | Returns the yaw of a direction as seen in the moby's frame. |
| `moby_remove_on_flag_aquatos.c` | 1 | Removes the moby on level 8 once bit 0x200000 of the word at D_00142C34 is set. |
| `moby_reset_heading.c` | 1 | Records the point ahead of the moby, resets its target yaw to the home yaw and enters state 1. |
| `moby_restore_with_holder.c` | 1 | Brings a moby back into play: clears mode flags 0x41, restores two values from its class, sets state 1 and, for classes 501 and 512, creates the holder that goes with it (probably a nanotech holder). |
| `moby_revive_to_idle.c` | 5 | Puts a structure moby back to its idle, visible state: state 1, class flags and hit mask restored, attached child removed, health at pVar +0x30 set to 1.0; a class 0x1AF2 moby also runs `moby_spawn_attached_child`. |
| `moby_saved_value_store.c` | 1 | from rac2-decomp's func_L06_0039A2F0, renamed |
| `moby_scaled_point_world.c` | 1 | Turns a point in the moby's frame into a world point: rotates (x, y, z) by its matrix, scales by its scale and adds its position. |
| `moby_set_facing_target.c` | 1 | Sets the point at pvars+0x10 to the moby's position plus the offset at pvars+0x20. |
| `moby_set_fully_visible.c` | 1 | Sets the moby's draw distance byte to 0xFF so it is always drawn. @param moby the moby. |
| `moby_set_variant_colors.c` | 1 | Sets the moby's four packed colors and an RGB triple at pvars +0x938 from the variant: 0 red, 1 green, 2 blue, 3 olive, 4 purple, 5 orange, anything else red. |
| `moby_set_xy_to_rect_centre.c` | 1 | Puts a moby's x and y at the centre of a rectangle given as x0, y0, x1, y1. @param a0 the moby. @param r the rectangle. |
| `moby_shape_sparks_spawn.c` | 1 | Gets points from `moby_shadow_shapes_build_to` in the scratchpad and spawns two sprite particles at each, a small one in core_colour and one six times larger in glow_colour. |
| `moby_shapes_spark_burst.c` | 1 | Scatters two sprites of the two colors, count times in each of the moby's shapes (spheres, or segments when the second point's w is set; probably its collision volume). low and high bound the random size, scale stretches their lifetime. |
| `moby_smoke_and_sound_timed_update.c` | 4 | While in state 0, keeps a sound playing and emits a smoke puff from just above the moby, drifting against its facing, every frame; after 250 frames it stops the sound and switches to state 1. |
| `moby_sound_slots_release.c` | 1 | Stops every sound slot, of the first 52, that is playing for the moby. |
| `moby_sound_update_mp.c` | 1 | Keeps a moby's sound slot (+0x6D, 0xFF for none) in step with the sound it asks for: drops a slot taken by another moby, stops the sound when the request changes or the moby's flags forbid it, and otherwise starts the requested one. |
| `moby_sounds_stop_mp.c` | 7 | Stops the sounds attached to a moby; with only_flagged set, only those with flag 4. |
| `moby_spark_burst.c` | 1 | Spawns count sparks from a moby: each starts at a random point in a box in its local space with a random velocity from another box, then falls. |
| `moby_spark_spray.c` | 1 | Sprays 30 moving-ray particles from point 0 of the moby in one random direction with random jitter, using the settings at `spark_spray_settings_zeldrin`. |
| `moby_spawn_attached_child.c` | 1 | Spawns the child moby (glow or fitting) of a structure: does nothing when pVar +0x78 already has one. |
| `moby_spawn_copy.c` | 2 | Spawns a moby of the given class in place of another, copying its relative scale, position, rotation and the 8 bytes. |
| `moby_spawn_copy_random_turn.c` | 1 | Like a plain copy spawn, but half the time the copy is turned 180 degrees about the source's third axis. |
| `moby_spawn_death_copy.c` | 2 | Spawns a class 0x1A94 copy of a moby, with the same model, position, size and animation pose, that remembers the original and lasts for duration frames (a default when -1). |
| `moby_spawn_linked_effect.c` | 1 | Spawns a helper moby of class 0x1AF3 at the position of another moby. |
| `moby_spawn_replacement.c` | 2 | Spawns a moby of the class at the source's position with the same relative scale, angles and color field; with flip set, half the time it is turned half a turn first. |
| `moby_state_table_run.c` | 1 | Runs a table-driven class for one frame: the handler for the AI mode (byte +0x95), then the handler for the state (byte +0x20). |
| `moby_take_hit_classify.c` | 1 | Applies a hit to a moby: scales the damage by the attacker's multipliers, takes it from the health and classifies the hit from 1 (light) to 6 (special) for the reaction callbacks and the knockback state. |
| `moby_target_size.c` | 2 | Returns a moby's target height or size: a fixed value for the hero (a different one in hero state 0xA3), the value of its target record when it has one, else its bounding radius scaled down, and 0.5 for no moby. |
| `moby_tint_red.c` | 1 | Tints the moby red (color word 0x801010FF). |
| `moby_triangle_glare_spawn.c` | 1 | Spawns one glare particle at a random point inside a triangle of three points given in the moby's frame, with a random life and size. |
| `moby_trigger_once.c` | 1 | One-shot flag: when pVar byte +0x14C is 0, clears the short, sets the byte to 1 and returns 1; later calls return 0. @return 1 the first time. |
| `moby_volume_flames.c` | 1 | Spawns a frame's flame particles over a moby: one per collision volume record in the scratchpad, or else up to 8 at random points in its class volumes, living longer where they lie along the direction. |
| `moby_volume_spray.c` | 1 | Sprays sprite particles from a moby's volumes: one per volume record, or else from up to 8 random points inside them. |
| `moby_volume_spray_textured.c` | 1 | Sprays sprite particles from a moby's volumes like `moby_volume_spray`, with the texture picked by index and offset, the random speed scaled by strength, and type as the blend mode (0 picks one at random). |
| `moby_wobble_rows.c` | 1 | Wobbles a moby by tilting its rotation rows: turns rows 1 and 2 about row 0 and rows 0 and 2 about row 1 by small angles taken from two phases, then advances the phases. |
| `mp_class_table_find.c` | 1 | Finds the row of the multiplayer class table (`mp_ammo_pickup_table`, 24-byte rows, ended by id -1) for a moby class id. @param id the moby class id. @return the row, or 0 when the class has none. |
| `mp_moby_copy_hero_light.c` | 1 | Copies the 8 bytes of local hero 0's moby to the given moby, if the hero has one. |
| `mp_moby_draw_gated.c` | 1 | A moby update that draws its moby only when the pVar +0x50 value matches the current global `water_plane_active_id`. |
| `mp_moby_net_state_get.c` | 2 | Gets the moby's network state: stores the pvars pointer in data and the size 16 in size, and returns 0. |
| `mp_moby_target_block_get.c` | 1 | Hands back the moby's 12-byte target block (pvars +0x200) and its size through the two out pointers, and returns 0. |
| `order_start_chase_moby.c` | 34 | As `order_start_chase_target`, aimed at the record cfg +0x60 names (0x100-byte records at `moby_array`) or, with none (-1), at the hero's moby. |
| `phoenix_actor_enter_state_6.c` | 1 | Changes the moby to state 6. |
| `phoenix_actor_item_1e_update.c` | 1 | Update of an animated character present only once item 0x1E is owned: plays the sequence for each state with an occasional idle fidget and hides during cutscenes. |
| `phoenix_actor_story_update.c` | 1 | Update of an animated character: picks its starting place and state from two save flags, plays the sequence for each state with an occasional idle fidget, and hides it during cutscenes. |
| `pool_moby_reset.c` | 5 | Resets a pooled moby for reuse: copies the placement from source (if given), links it to its owner, restores visibility, collision class, animation, health and tint, and enters state 0. |
| `scene_moby_burst_spawn.c` | 1 | Burst effect on entry idx of the moby table at `aquatos_playing_scene`: two clouds of rising drift particles around its position plus an offset, then sparks all over its body in burst_color. |
| `scene_moby_by_class.c` | 1 | Returns the first moby in the scene's list whose class is id, or 0. |
| `scene_moby_exhaust_emit.c` | 2 | Emits a trail of exhaust particles behind the scene moby at moby_index, spread between the nozzle position of the last frame and the current one (`exhaust_trail_restart_marker` = 9999 restarts the trail). scale sizes the particles; a non-zero draw_glow also queues the nozzle glow draw. |
| `shifted_moby_slide_back_update.c` | 1 | Update of a moby that starts hidden, shifted in x or y, and once its trigger moby fires slides back to its placed position at 0.1 a frame. |
| `sparkle_burst_at_moby.c` | 1 | Spawns three sparkle particles at the moby's position with random velocities. |
| `team_can_damage_moby.c` | 1 | Returns 1 if team `team` may damage obj. |
| `tex_upload_object_textures.c` | 1 | Appends an object's draw packets to the render packet list: sets the pixel test register, lets func_L39_005B25C8 write at the list pointer, then moves the pointer back one quadword. |
| `thrown_explosive_move.c` | 2 | Moves the thrown explosive one frame under gravity and bounces it off what it hits (its owner excepted), switching it to state 1. |
| `thrown_explosive_spawn.c` | 1 | Spawns a thrown explosive (moby class 0x1A98) at a position with a velocity, random orientation and the given owner, which its collision ignores. f12 is probably its damage and f13 its gravity. |
| `thrown_explosive_tint.c` | 1 | Ticks the timer at pvars +0x10 and tints the moby by the share left: neutral gray when full, turning red as it runs out. |
| `thrown_explosive_update.c` | 1 | Update of a thrown explosive: in state 0 it flies, tumbles, changes color and trails embers; in state 1 it damages everything nearby, bursts into particles and removes itself. |
| `tie_class_prepare_mp.c` | 3 | Registers and prepares a loaded scenery class, probably a tie class with three levels of detail: records its scale in the class tables, turns its offsets into pointers and writes each texture's GS registers, using the texture entries if given and the preset table otherwise. |
| `tie_class_register.c` | 2 | Registers a tie class: records it under class_id, turns the offsets in its data into pointers, stores its 16 texture indices and fills its GS texture register packets. |
| `tie_follow_moby_mp.c` | 1 | Moves a tie along with a moby (the story levels' copy, with the multiplayer split screens' loops): on the first call it finds the nearest tie (`tie_nearest`), then each frame, when the moby moved or its colour (+0x78..+0x7A) changed, it moves the tie's matrix (`tie_instances`), updates the tie of every split-screen view and sets its colour in the colour tables (`tie_set_colour`). |
| `tie_hide_nearest.c` | 1 | Finds the tie nearest a moby (`tie_nearest_in_group` in its group, else `tie_nearest`), sets bit 4 of its flags and its value to 0x7F80, in the main table and in every extra local player's copy. @param moby the moby. @param group the group. |
| `tie_nearest_in_group.c` | 1 | Finds the tie of a group that is nearest the moby: the group (table `tie_groups`) is a list of tie ids ending at a negative entry; each tie's matrix (64 bytes in `tie_instances`, position) is measured in 3D. @param moby the moby @param group the group index, or -1 @return the tie id, or -1. |
| `tie_place_at_moby_mp.c` | 1 | Finds the tie nearest a moby (`tie_nearest`), makes the moby visible, copies its position into the tie's matrix, sets the tie's colour word to 0x7F80 for every local player and updates its bounds (`instance_update_bounds`). |
| `tie_show_nearest.c` | 1 | Finds the tie nearest a moby (of its group, else of all: `tie_nearest`), clears its hidden flag (+0x1E bit 2) and its colour word (+0x10 = 0x7F80) in the main table and in every split-screen copy. @param moby the moby @param point the model point or group. |
| `unit_hit_linked_moby.c` | 1 | Finds the moby in the 16-entry table `unit_linked_mobys` whose pVar +0x160 is the unit moby (the callers pass the new unit and its class, but the definition only declares the first) and queues a 5.0 hit on it with flag 0x10000 and a white colour (damage_queue_add_unpushed). |

## `src/boot_elf/text/moby/`

| File | Functions | What it has |
|---|---:|---|
| `draw_moby_display.c` | 3 | Draws the mobys, and when `cutscene_playback` holds a scene, renders that object's up to four mobys from its own viewpoint into an offscreen texture and draws the texture on its panels. |
| `is_crate_class.c` | 10 | Returns 1 if the class id is in the range 500 to 540, probably the crate classes. |
| `moby_anim_set.c` | 5 | Cuts the moby straight to keyframe key of sequence seq, without blending. |
| `moby_class_set_update.c` | 1 | Looks class id key up in the `moby_class_update_table` table and records its update function and data index in the next class slot; flag selects the tables used for classes whose model is not loaded. |
| `moby_clear_scratch_table.c` | 4 | Fills 0x3C0 bytes of scratchpad memory at 0x70003A00 with the word 0x40000000 (2.0f). |
| `moby_draw_list.c` | 4 | Draws count mobys starting at the given one through `moby_draw_submit`, restoring the scratchpad block before the call and saving it again afterwards. |
| `moby_first_pvar_word.c` | 2 | Reads an image from disc into `level_toc_buffer`, uploads it to GS memory and stores its texture register value in `boot_pif_tex0`. |
| `moby_get_joint_matrices.c` | 4 | Writes the world-space matrices of count of the moby's joints to out, applying the moby's scale, rotation and position. |
| `moby_get_reaction_values.c` | 1 | Reads the knockback parameters of sequence arg1, converted to per-tick units. |
| `moby_gravity_direction.c` | 5 | Gets the gravity direction at the position of the moby p. |
| `moby_init.c` | 12 | Clears a moby and initializes it as class id: default opacity, tint, scale and light values, plus the class's update function, model data, animation and collision. |
| `moby_pulse_color.c` | 1 | Pulses a moby's color: each channel oscillates around its base value plus half its swing as a sine of the frame counter, and the color moves 6% of the way there on each call. |
| `moby_spawn.c` | 1 | Takes the first free moby slot that may be reused, gives it pvar_size bytes of zeroed pvars and initializes it as class oclass. |
| `moby_start_hit_reaction.c` | 1 | Starts a moby's knockback reaction of the given kind: picks an animation and its speeds from the class data (or the fallbacks in knock), blends to it, and computes the launch velocity from the hit direction, under either gravity type. |
| `moby_update_all.c` | 1 | Runs one tick over the list of live mobys: steps each one's animation, calls its update function and refreshes it with `moby_update_bounds`, each step skippable by a mode flag. |
| `moby_upload_palettes.c` | 2 | Writes the DMA packets for every queued object in the list from `anim_texture_queue` to `anim_texture_queue_end`, uploading one frame (the low 4 bits of the entry) of each of its class's animated textures; probably palettes, at 1 KB a frame. |
| `moby_wobble_init.c` | 1 | Initializes the state of a moby that bobs and tilts on a spring: pivot, base rotation, and per-axis bob amplitude and rate, stiffness, damping, load response, tilt limits and impact response. |
| `moby_wobble_update.c` | 4 | v = a - b (xyz) through VU0: an inlined vector helper; both branches' asm carry its lines, so cross-jumping merges their vsub/sqc2 tails |
| `scene_moby_add_engine_glow.c` | 1 | Adds the glow effect to a scene moby (probably a ship's engine): pulses its color, finds the world position of one of its joints (chosen by class), and queues a glow sprite there whose opacity oscillates. |
| `scene_moby_setup.c` | 7 | Gives a scene moby its update function according to its class (0x19E9 or 0x1D98). |
| `scene_moby_setup_mode_bits.c` | 1 | Sets up one moby of a newly started scene: sets mode bit 2, and also bit 1 on class 0x50A when the armor is number 4 or `skin_get` returns a positive value. |
