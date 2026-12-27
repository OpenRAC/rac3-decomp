# Code index: camera

Every file with functions of this system, with one line about the main function of each. How the system works is in
[camera.md](../camera.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/camera/`

| File | Functions | What it has |
|---|---:|---|
| `camera_aim2_spring.c` | 63 | Springs the follow block's third point towards this frame's vertical-mode position. |
| `camera_arm_drag_blend_set.c` | 1 | Sets a player's entry of the float table at `camera_arm_drag_blends` (camera setup puts 0.85 there) and returns the entry's address. |
| `camera_arm_length_limit_mp.c` | 1 | Recomputes the camera arm vector to a target and limits how it changes: keeps the old length when it grew (unless a2 is set), raises very short arms to 0.2, and returns a3 or 1. |
| `camera_arm_sweep_mp.c` | 2 | Steps along the camera arm testing collision spheres and pushes the arm in where it hits scenery, shortening it for sharp walls. |
| `camera_blend_back_exit_mp.c` | 1 | Leaves the camera: unless the hero's ride is in state 5 or 3, stages a 0.018 blend back to the previous camera, clears the player's counter in the camera's settings and restores the default field of view. |
| `camera_boom_collide_mp.c` | 2 | Places the camera behind the pivot: finds where the offset puts it, pulls in at once when level geometry is in the way, eases back out when clear and sweeps a sphere so it does not clip through a wall. |
| `camera_class5_set_floats.c` | 1 | Sets two floats in the variables of a viewport's class 5 camera, using the current camera if it already is one. |
| `camera_class_20_check_mp.c` | 1 | Condition of a camera mode: returns 1 when camera class 0x20 is requested, the current camera is class 0 and the game mode is 0. |
| `camera_class_check.c` | 1 | Calls the function of the camera object's class-table entry (index) with the object, if the class has one. |
| `camera_class_init.c` | 3 | Calls the function at +8 of the camera object's class-table entry (index) with the object, if the class has one; probably its initializer. |
| `camera_collider_at.c` | 2 | Looks up the point's cell in the 64 x 64 grid of level volumes (16 units to a cell) and returns the first volume record there that a sphere of the given radius at the point touches, or 0. |
| `camera_collision_flags_update_mp.c` | 1 | Builds the player camera's collision flag words for this frame (probably masks for the collision queries), adding bits for certain hero states, a region in level 6 and five hero flags. |
| `camera_current_end.c` | 1 | Asks the player's current camera object to end: sets its ending flag and clears its asked_for flag. |
| `camera_end_current.c` | 1 | Ends the player's current camera in one of five ways. |
| `camera_find_by_class.c` | 1 | Returns the player's camera object of the given class, searching the 48 objects of 0xB0 bytes in that player's block, or 0 if there is none. |
| `camera_flythrough_ending.c` | 1 | Returns 1 unless the halfword of the first record of `current_camera_aquatos` is 0x13; in that case follows entry index of the table at `level_cameras_aquatos` to a record and returns 1 when its +0x14 is 3, or is 1 while `screen_fade_level` is 1.0. |
| `camera_flythrough_reset.c` | 1 | Resets a path camera record so it can play again: clears its started and finished bytes, sets every point's w on its spline to -1, and does the same for the camera chained after it. |
| `camera_follow_settings_mp.c` | 2 | Adjusts the camera's height, distance, springs and steering each frame to suit the player's current state, and notes whether a damageable enemy is within 15 units. |
| `camera_follow_update_mp.c` | 1 | Update function of the follow camera: eases the follow point with springs on the horizontal and vertical parts, places the look offset, then casts lines above and below to keep the view point clear of floors and ceilings. |
| `camera_follow_vertical_mp.c` | 1 | Moves the camera up or down after the hero, more softly while the hero jumps. |
| `camera_fov_update_mp.c` | 1 | Advances a player's field-of-view transition for one frame (spring, linear or cosine ease towards the target) and, with a single player, updates the projection from it. |
| `camera_help_follow_selection.c` | 3 | When the selected row changes, updates the name and description texts and, 30 frames later, the entry's picture. |
| `camera_help_image_loader_start.c` | 1 | Takes two pooled buffers and configures image loader 0 with them and the image table at `disc_toc` +0x5628. |
| `camera_help_list_create.c` | 1 | Sets up the list widget for the camera-dependent help list: one row per table entry, at most six visible, with each entry's name. |
| `camera_help_screen_get.c` | 1 | Returns the screen record of the list that depends on the camera option (probably controls help), setting it up on first use. |
| `camera_help_screen_start.c` | 1 | Start callback of the camera-dependent help list (probably controls help): picks the entry table for the camera option (third person, lock-strafe or first person), builds the frame and elements and attaches the image loader to the picture. |
| `camera_help_screen_update.c` | 4 | Per-frame update of the camera-dependent help list: handles closing, updates the list and the selected entry's details, and leaves when a close has been requested. |
| `camera_hero_position.c` | 22 | Copies the hero's position, from the camera record of the player whose index is at camera+0x94, to out. |
| `camera_l39_follow_update_mp.c` | 1 | Per-frame update of the follow camera: looks up the player's camera speed setting, moves the camera's platform height towards the carry height by a limited step, runs the follow-camera stages, then eases the orientation from the old one while a blend counter is running. |
| `camera_look_cond_mp.c` | 1 | Condition of the look camera (mode 4): returns 1 when it should take over. |
| `camera_look_update_mp.c` | 1 | Update of the free-look camera: copies the free-look position and matrix from the player's camera. |
| `camera_match_start_init_mp.c` | 5 | Initialises the camera of class 0x21 (probably an overview shot) for player 0: picks one of its settings' cuboids at random, takes position and angles from it and starts a 25-frame fade-in timer. |
| `camera_moby_hide_update_mp.c` | 2 | Update of the class 0x21 camera: hides a fixed list of moby classes (sets mode bit 1), slowly turns, applies the fade-in or fade-out level and rebuilds the camera basis from its angles. |
| `camera_mode_eligible_mp.c` | 1 | Decides whether a camera mode object may take over from the current camera for a player: returns 1 if so. |
| `camera_mode_index.c` | 8 | Returns the index of a camera class in the camera class table; for an id that is not there, returns the index of the table's end marker (-1). |
| `camera_offset_to_goal.c` | 3 | Writes the offset vector at src plus a base point to dst: the hero's position in vertical mode 1, otherwise the camera's follow point. |
| `camera_options_handle_input.c` | 6 | Handles the camera options screen's buttons, with auto-repeat: the slider row, stepping the selected value, closing the menu (Start or Select) or going back to the pause options menu (Triangle). |
| `camera_options_list_layout.c` | 2 | Builds the five-row, two-column option list of the camera options screen and writes its labels. |
| `camera_options_screen_get.c` | 1 | Returns the camera options screen record of one GUI context (0 to 3), constructing all four on first use. |
| `camera_options_screen_start.c` | 1 | Start callback of the camera options screen: reads the player's camera mode and settings, builds the titled frame, the menu elements, the option list and the speed slider, and lays out the button labels. |
| `camera_options_screen_update.c` | 1 | Update callback of the camera options screen: reads the player's pressed buttons, updates the list, handles input, refreshes the value texts, labels and slider, and closes the screen if a close was flagged. |
| `camera_options_step_value.c` | 1 | Cross, Left or Right on a row: steps that row's value (except the slider row 3), then copies all the camera choices into the player settings and the per-slot camera arrays. |
| `camera_place_above_hero_mp.c` | 1 | Places a camera object 1.6 units from the hero along the up axis of the moby held by the camera, and builds its basis from that axis and the previous camera object's first row. |
| `camera_place_behind_hero_mp.c` | 1 | Builds the camera's position and axes for a player. |
| `camera_position_update_mp.c` | 2 | Moves the camera position: springs the arm length, keeps the arm's angle to the up axis and its sideways swing smooth, then pushes the camera out of collisions and shifts the follow state by the same amount. |
| `camera_read_look_input_mp.c` | 2 | Reads the player's look stick into x and y, applying the invert options, and substitutes stored automatic turn values when the stick is idle or locked out. |
| `camera_reset_follow_mp.c` | 2 | Makes a player's follow camera current again: clears the old camera object, looks up the class 0 one, runs its class initializer, snaps the camera to it and resets the field of view. reset_timer also clears the word at camera +0x454. |
| `camera_scripted_attach_update_mp.c` | 1 | Runs the camera object's common update; while the owner stored in its data is set, clears the object's byte and moves the player's camera to its position with a swept sphere of radius 0.5. |
| `camera_scripted_init.c` | 70 | Init for the scripted camera (mode 5): sets the default spring settings for position and angles, sets the camera's matrix from its angles and clears its ending state. |
| `camera_scripted_set_mp.c` | 1 | switches player's camera to the scripted camera (mode 5) at a position and facing; kind 3 starts from the old pose aimed at the hero; no_look_timer = 2 |
| `camera_scripted_set_tuning.c` | 1 | Writes six tuning values into the data of entry i of `game_camera` (probably a camera): a, b and c into the block at its moby's +0x70, and d, e and f into the part of that block starting. |
| `camera_select_mp.c` | 1 | Picks the player's camera for this frame: runs the current mode's check, switches to any eligible mode object, runs the chosen mode's update, remembers its position and runs the queued callbacks. |
| `camera_steer_zone_update.c` | 1 | Update of a cuboid zone: while the hero is inside, steers the camera along the cuboid and sets the hero's +0x238 to 10; after hero state 0x11 inside it, re-initializes the first-person camera. |
| `camera_timed_blend_start.c` | 1 | Starts a timed blend on entry i of `camera_transform_holostar` (probably a camera) unless one is already running: records the mode, sets the progress to 1 and the per-frame step to 1 / duration. |
| `camera_timed_effect_start.c` | 1 | If the player's camera has no timed effect running (+0x13C is zero), starts one: stores a1 and the rates 1 / first_duration and 1 / second_duration (probably the reciprocals of durations in frames). |
| `camera_vehicle_init_mp.c` | 1 | Sets up a camera that tracks a moby: the thing the hero is riding or controlling (probably a vehicle), or else the hero's own. |
| `camera_vehicle_move_mp.c` | 2 | Per-frame position of the vehicle camera: takes the offset for the target's type (tilted or adjusted for some vehicle classes), eases towards it in the target's frame and keeps the camera out of walls. |
| `camera_vertical_modes_mp.c` | 1 | the follow point's vertical mode (follow +0x144) by the hero's state: 1 falls, 2 jump hold, 3 heli (15), 5 rocket and double jump (13, 14), 6/7 flip (11), 8 crouch flip (12), 9/10 jump attack (20); 3, 5, 6 and 7 are timed rises. |
| `camera_view_callback_add_mp.c` | 2 | Adds a callback to one of the two per-index callback queues, unless it is already there or the queue holds 16. |
| `camera_view_publish_mp.c` | 2 | Publishes a player's finished camera: sets the projection scale in split screen, builds the view matrix from the camera's rows and copies position, angles and rows to the shared view record. |
| `camera_volume_apply.c` | 1 | Applies a camera volume while its conditions hold: counts the frames active and sets this frame's camera steering, distance, height, tilt and spring values, by the volume's kind. |
| `camera_volume_hero_inside_mp.c` | 1 | Tests whether a volume camera should be active: returns 1 when the current camera is the follow camera and the hero is inside the cuboid, cylinder or sphere named in the camera's settings. |
| `camera_volume_reframe_update_mp.c` | 1 | Update of a volume camera that reframes the follow camera from its own record: on entry it derives distance, height and look height from the record's position and angles, then each frame sets those targets on the follow camera. |
| `camera_volume_triggered.c` | 1 | Returns 1 when the camera volume's conditions hold: the hero is in one of its cuboids, its cylinder, sphere or polygon, or a mission condition forces it. |
| `camera_volumes_clear.c` | 5 | Frees all 32 volume slots of a player and sets the active volume to -1. |
| `fps_cam_init.c` | 1 | Initializes the first-person camera: its turn speeds, accelerations, target-assist factors and pitch limits (radians), the yaw and pitch given, and its eye position. a2 is the moby its collision tests skip. |
| `fps_cam_reset.c` | 7 | Resets the first-person camera to the eye position and angles given: clears its speeds and target, places the camera and clamps the pitch to its limits. |
| `fps_cam_update_mp.c` | 1 | Updates a first-person camera for one frame: reads the sticks (or the d-pad) with the player's speed and inversion settings, eases the yaw and pitch speeds, applies aim assist toward the current target, then turns the camera and places it. |
| `point_in_view.c` | 2 | Tells whether a point is inside the view (sphere_in_view_mp with w = 1). @param p the point. |
| `ride_camera_update.c` | 45 | Runs the scripted camera for the ride. |
| `ride_update.c` | 8 | Update of a Veldin-style interactive object: a 12-state machine (0 init, 1 wait for its trigger, 2 arm and check the hero's zone, 3-9 activation and cool-down phases, 10 a looping sound while the hero rides it, 11 wait for the linked spot, 12 shut down). |
| `sparkle_burst_to_camera.c` | 8 | Throws count pairs of sparkle particles from a position, fanned out around the direction of the camera and tossed upward. |
| `update_camera_offset_effect_state.c` | 4 | Resets the player's camera look-up data and stores `camera_look_up_apply` as its callback. |
| `view_anchor_park_moby.c` | 1 | Places the moby at the anchor of entry +0xBC in `camera_transform` (probably a per-view camera record), then either parks it at (15, 15, 15) or shifts it along that record's axis to the record's position; without an anchor it sits at (5, 5, 5). |
| `view_fov_reset.c` | 1 | Sets the view's horizontal half-angle tangent back to the standard 0.62 and rebuilds the projection. |
| `view_fov_save.c` | 2 | Saves the view's horizontal half-angle tangent (`view_half_fov_tangent`) once, so it can be restored later. |
| `view_layout_apply.c` | 1 | Sets up the screen for view layout idx: the viewport size and rectangle, the scissor, and the view's center, half sizes and zoom. |
| `view_projection_setup_mp.c` | 2 | Rebuilds the view's projection: the vertical field of view from the horizontal one (PAL and widescreen change the ratio), the clip scales, the fog constants and the three projection matrices, and copies the results into the VU constant tables. |
| `volume_camera_swing_check.c` | 1 | Per-frame update of a camera swing volume: checks the one-shot, mission and hero-state restrictions of its kind, then applies it. |

## `src/boot_elf/text/camera/`

| File | Functions | What it has |
|---|---:|---|
| `camera_blend_step_world.c` | 5 | the engine's quadword copy (rac2-decomp's qcopy) |
| `camera_blend_to_hero_relative.c` | 4 | Re-expresses a player's blend target position (camera+0x360) relative to the hero: takes the hero object's three rotation axes, stores its forward and up, and turns the position into yaw, pitch and distance around the hero (camera+0x310). |
| `camera_publish_view.c` | 5 | Builds the camera-to-view axis matrix from the player's camera axes, then copies the camera position, angles and three axis rows to the global view record at `camera_eye_position`. |
| `camera_track_hero_update.c` | 3 | Updates the player's camera tracking data from the hero: a smoothed down direction, the hero's movement since last frame split into parts along and across it, a smoothed height, and a five-frame history of one hero value. reset snaps the down direction instead of smoothing it. |
| `draw_camera_facing_quad.c` | 1 | Draws an additively blended square of texture 11 facing the camera, centered distance units from pos toward it; color tints all four corners and scale sets the size. |
| `run_camera_callbacks.c` | 2 | Calls every callback queued for camera view a0, passing the view index, then empties the queue. |
| `scene_apply_camera_key.c` | 1 | Sets the camera from the current scene's camera track: copies the position of the 32-byte key selected by the scene frame, builds the orientation from its three angles and stores the key's fourth float (probably the field of view). |
| `switch_camera.c` | 5 | Makes camera the active camera of its view. |
| `update_view_projection.c` | 2 | Recomputes the view's derived values from its field of view, screen size and fog range: the vertical field of view (adjusted for PAL and widescreen), the clip scales, the fog ramp and the projection matrices. |
| `view_matrices_update.c` | 2 | Rebuilds the renderer's view matrices from the camera position and axes at `view_matrices`: makes the view rotation, combines it with the projection matrices, applies the screen offset, and saves the rotation and scaled camera position to `saved_view_transform`. |
