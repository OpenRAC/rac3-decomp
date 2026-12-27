# Code index: vehicles

Every file with functions of this system, with one line about the main function of each. How the system works is in
[vehicles.md](../vehicles.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/vehicles/`

| File | Functions | What it has |
|---|---:|---|
| `arena_blade_enemy_is_inactive.c` | 1 | Returns 1 when the moby's state is 1. |
| `arena_hover_enemy_is_inactive.c` | 1 | Returns 1 when the moby's state is 1. |
| `hover_ride_update.c` | 26 | Update for a ride that carries the hero between stops along splines. |
| `hover_vehicle_animate.c` | 1 | Per-frame cosmetics of a vehicle: the hover bob, the animated joints and exhaust, and one more update over 6 entries of a table (purpose unknown). |
| `hover_vehicle_bob.c` | 2 | Makes a vehicle hover: bobs it on a sine wave and adds a slight wobble to its angles. |
| `hover_vehicle_collide_move.c` | 1 | Moves a vehicle by its velocity with collision: pushes it back toward its allowed area, keeps it between its height limits and away from the other vehicle of the pair, slides and bounces it off what it hits, and clamps it to the level bounds. |
| `hover_vehicle_drift.c` | 4 | Physics of a vehicle that is not being flown: damps its velocity and lets it fall (twice as fast when empty; with a gunner aboard the fall is damped instead), moves it, and records whether it is still in motion. |
| `hover_vehicle_driver_is_local.c` | 1 | Returns 1 if the vehicle has a driver who is on this console, else 0. |
| `hover_vehicle_fire_missile.c` | 2 | Fires one of the driver's two alternating shots from a vehicle, aimed along its heading and velocity; does nothing without a driver. |
| `hover_vehicle_gunner_anim_update.c` | 24 | Drives the gunner who rides the hover vehicle: keeps him seated on the vehicle's joint 14 frame and picks his animation from what the vehicle is doing (turning, braking, airborne, a kill, idle fidgets). |
| `hover_vehicle_gunner_update.c` | 1 | Gunner's update of a vehicle for a local player: sets up the scripted camera on the first frame, then orbits it with the stick, moves the bombing reticle, marks whether the point under it can be bombed, and drops bombs (up to 5, one reloaded every 50 frames). |
| `hover_vehicle_init_pvars.c` | 1 | Initializes a vehicle's pvars: clears its motion, sets its maximum health by level (100 to 400), its ammunition and timers, hooks its joint layers and copies its starting position and axes. |
| `hover_vehicle_move.c` | 2 | Per-frame movement of a vehicle: runs the piloted flight model when its driver is on this console (or flagged 4, probably a bot), else the empty-vehicle one, then carries the occupants' hero mobys along and records its position and angles. |
| `hover_vehicle_seat_hero.c` | 4 | Seats the hero in the vehicle: records it as the ridden vehicle, requests camera mode 0x1D and removes his moby's collision. |
| `hover_vehicle_shake_occupants.c` | 3 | Rumbles the pads and shakes the cameras of a vehicle's local occupants and plays the vehicle's sound 6. |
| `hover_vehicle_sync.c` | 1 | Moves a vehicle toward where its record says it should be. |
| `linked_vehicle_flags_update.c` | 1 | Update of a moby that picks one of up to three linked mobys (indices at pVar +0x0, +0x4, +0x8; h0C selects 1..3, or 4 to take the first whose match-setting byte `mp_match_settings_ptr` +0x188/189/18A is set) and sets flags in the target's var block +0x2F8: 0x400 when it sits within 0.2 of its anchor or is in state 7, 8 or 10, and 0x100 or 0x200 from h0E (0 or 1). |
| `mp_hover_vehicle_suspension_update.c` | 6 | Returns the body-space offset of suspension corner idx. |
| `mp_vehicle_view_mode_update.c` | 1 | Sets `local_hero_vehicle_view_mode` to 2 when the hero of index `split_screen_view_index` is in a class 0x107E vehicle or is linked to it through its pvar byte +0x382, and changes that vehicle moby's byte +0x23 and mode bit 0x800 while he is its gunner. |
| `ship_engine_glow_draw.c` | 1 | Draws a set of small glow quads attached to joint 1 of the object (probably the ship's engines), with size and opacity from its byte plus a random flicker. |
| `ship_exhaust_spawn.c` | 4 | Spawns six particles at fixed points of the object, with small random velocities around vertical speed `z_speed`; probably the engine exhaust. |
| `ship_ramp_close.c` | 12 | Raises the ship's ramp by one frame: keeps opening it for a short delay after the close was asked (vars +0xA4), then eases its angle and extension back to 0. |
| `ship_ramp_open.c` | 1 | Lowers the ship's boarding ramp by one frame (probably a ramp): finds the fold angle at which each side of it would reach the ground, eases the ramp towards the smaller of the two, then slides out its second section. |
| `ship_sequence_hero_restore.c` | 1 | Puts the hero back after the departure sequence: at the saved spot (two facings are tried, chosen by the camera setting), or idle when the sequence's halfword is set; then resets the camera and pad history. |
| `ship_sequence_skip.c` | 1 | Asks the playing departure sequence to skip (sets the halfword of its state). |
| `ship_update.c` | 8 | Update function of the object the player boards (probably the ship): pulses the matching marker object, registers its draw callbacks, and when the hero is close and the prompt is accepted, places the camera or hero and requests the next step. |
| `shock_droid_hover_step.c` | 3 | One frame of the Shock Droid's hover movement: slows its velocity (pVar +0x2B0) by 0.0024 (at most 0.16 a frame), moves it, bobs the height with a sine of the phase +0x234 (amplitude +0x238, plus +0x230 over rough ground), stores the clamped (+-0.06) vertical speed in +0x2B8, and pushes it out of a blocking wall found with a probe at 0.8 above. @param moby the droid. |
| `vehicle_align_to_up.c` | 1 | Rebuilds the vehicle's orientation from its new up direction (pvars 0x3C0), keeping the other two axes at right angles to it. |
| `vehicle_bullet_spawn.c` | 7 | Spawns a vehicle bullet (class 0x1B4E) at pos with the given velocity, damage and damage flags on behalf of owner, hidden from normal drawing. |
| `vehicle_camera_init.c` | 2 | Sets up the vehicle camera: reads the followed vehicle's class to choose the follow offset and look height, places the camera behind it clear of walls, and aims it. |
| `vehicle_camera_move.c` | 4 | Moves the vehicle camera each frame: eases it toward the class's follow offset (tilted and pulled by jumping and speed), smooths its height, and keeps it from passing through walls. |
| `vehicle_cancel_seat_requests.c` | 7 | Clears the seat state of every local hero who is in the given state and whose requested vehicle has the given UID. |
| `vehicle_check_fallen.c` | 1 | When the vehicle has fallen arg units below its home height, or under the level's lower height limit, ejects both riders, hides the moby in state 7 and starts a 25-frame respawn countdown. |
| `vehicle_drift_update.c` | 1 | Update of the vehicle while it is left to drift: damps its sideways velocity, applies gravity (twice as strong when the hero is not riding it) and moves it. |
| `vehicle_drive_update.c` | 2 | Drives the vehicle from the pad: stick and buttons change its velocity, roll, pitch and yaw, it is moved and collided, and it banks according to how it turns. |
| `vehicle_exhaust_update.c` | 3 | Spawns the exhaust jets from the vehicle's two engine joints (6 and 7), longer the faster it goes. |
| `vehicle_find_by_moby.c` | 1 | Returns the vehicle whose moby is the given one, or 0. |
| `vehicle_find_exit_position.c` | 1 | Finds where to put a rider who leaves the vehicle and writes it to out: tries up to 12 directions around the vehicle, sweeping the rider's collision sphere out, then down to the ground, and checking that the hero fits there. driver selects which seat's player supplies the size. |
| `vehicle_get.c` | 6 | Returns the vehicle at the given index in the vehicle table (0x340-byte records), or 0 when the index is past the vehicle count. |
| `vehicle_get_moby.c` | 8 | Returns the word of the object, which for a vehicle is its moby. |
| `vehicle_has_local_driver.c` | 1 | Returns 1 when the moby's vehicle has a driver whose byte 0x1A14 is set (probably a local player), else 0. |
| `vehicle_hero_dismount.c` | 2 | Takes the hero off the vehicle: finds a spot beside it, pushes it out of any collision, moves the hero there and turns the vehicle's collision back on. |
| `vehicle_hover_bob.c` | 4 | Idle hover motion of the rideable vehicle: advances a bob phase and offsets the vehicle by up to 0.02. |
| `vehicle_is_ridden.c` | 9 | Returns whether the moby's sub-state is 5, the state in which the hero is riding the vehicle. |
| `vehicle_missile_update.c` | 1 | Update of a homing missile: speeds up, turns towards its target, leaves a smoke and ember trail, and explodes into pieces when it hits something. |
| `vehicle_move_and_collide.c` | 2 | Moves the vehicle by its velocity: applies wind or boundary pushes, limits height (or distance from the planet's center), sweeps a sphere for collisions and slides along what it hits, then clamps it inside the world. |
| `vehicle_pad_event_send_board.c` | 1 | Sends a vehicle pad's "board" event (moby_guber_event_new with the player index as its kind) carrying the player index, a 16-byte position, the facing angle and the has_vehicle word. vehicle_pad_net_event reads it back on every console. @param pad the pad moby @param player_index local player slot @param position where the player stands @param has_vehicle 1 when a vehicle is linked @param facing the player's heading. |
| `vehicle_pad_net_event.c` | 4 | Reads the pad's board event (kinds 0..7; vehicle_pad_event_send_board): when that player slot exists, player_start_vehicle_board starts it boarding the vehicle moby named by the pad's first var, and stores has_vehicle at player +0x1A15. @param pad the pad moby @param event the event to read. |
| `vehicle_release_player.c` | 4 | Detaches a departing client's player from his vehicle and empties his seat. |
| `vehicle_remove_driver.c` | 3 | Takes the driver out of a vehicle's driver seat: restores the hero's normal state (unless he is already in state 0x31 per his encrypted state word) and camera, advances the exit-position counter and links the vehicle moby back to the gunner, if any. |
| `vehicle_remove_gunner.c` | 1 | Takes the player out of a vehicle's gunner seat: restores the hero's normal state and camera, advances the vehicle's exit-position counter, and for a local hero pushes him to a new position. |
| `vehicle_ridden_status.c` | 1 | Returns 0 when the given moby is the one the hero is riding, otherwise 3. |
| `vehicle_set_driver.c` | 1 | Seats a player as a vehicle's driver: links the two, puts the hero in state 0x31, sets the team bit on the vehicle moby, shows the first-time help for the vehicle's class and flags the vehicle as driven locally (4) or remotely (0x20). |
| `vehicle_shot_l18_draw_glow.c` | 1 | Draw callback: draws a glow at the moby's position unless it is being removed. |
| `vehicle_shot_l18_update.c` | 5 | Update of the spiral shot: turns towards its aim point, advances, and tests the path with a damaging line check. |
| `vehicle_shot_predict_impact.c` | 1 | Predicts where the projectile will hit, every 8 frames: casts a ray about 21 frames ahead, skipping up to 4 mobys of classes 0x107C and 0x107E, and stores the hit point and the frames left until impact. |
| `vehicle_shot_spawn.c` | 1 | Spawns a projectile (class 0x1095) at the given position and velocity for an owner, records its damage and ID and predicts its first impact. |
| `vehicle_shot_update.c` | 1 | Update of the projectile: moves it, explodes it with splash damage when it reaches the predicted impact or hits something, removes it when it leaves the world or after 150 frames, and draws it and its trail when in view. |
| `vehicle_system_init.c` | 3 | Resets the 16 vehicle records (no UID, no moby, 40 health and maximum) and clears the five rows of vehicle class callbacks, and zeroes the vehicle count. |
| `vehicle_type0_animate.c` | 1 | Per-frame visuals of the vehicle: while it is wrecked in state 11 it sinks, spins and splashes; it turns the two rear parts by the speed and the passenger's steering, poses the four hover pods and emits damage smoke. |
| `vehicle_type0_hit_shake.c` | 3 | Shakes the camera and starts rumble pattern 18 for each local occupant of the vehicle (driver and passenger); probably run when the vehicle takes a hit. |
| `vehicle_type0_passenger_turret.c` | 1 | The passenger's turret: while a local passenger is aboard it sets up and aims the turret camera from the pad, marks the target and fires alternately from two muzzle joints every 8 frames; without one it eases the turret back to rest. |
| `vehicle_type0_sound_update.c` | 1 | Runs the vehicle's sounds as a three-state machine (unoccupied, driven, wrecked): engine, boost, skid and suspension-bump sounds, with pitch and volume following speed and the start and stop fades. |
| `vehicle_type0_update.c` | 1 | Update of a multiplayer vehicle (guber type 0): on first run registers the type's callbacks, creates the vehicle record and picks the handling table by map; afterwards, with no passenger, it eases the turret view back, and plays the vehicle sounds. |
| `vehicle_type2_animate.c` | 1 | Applies the driven vehicle's yaw and animation values to the moby and its two joint layers, keeps a looping sound running while either of the pvars values at 0x1D0 and 0x1D4 is non-zero, and updates the state at pvars+0x30 from the old and new rotation. |
| `vehicle_type2_camera_update.c` | 1 | Drives the vehicle camera from the driver's pad and, for a local driver, applies it and sets the field of view. |
| `vehicle_type2_fire.c` | 1 | Fires the driver's twin guns while a fire button is held: aims from the current muzzle at the aim point (leading towards the locked target once the lock is at least 0.9), spawns the projectile with rumble, sends the shot event, then switches muzzle and waits 7 frames. 0xA : 0xB' (movn), the u32 -1 argument, sda float with section(".sdata") + .extern 4. |
| `vehicle_type2_release_driver.c` | 1 | Releases the driver from the vehicle: ends the zoomed field of view and the vehicle camera and, unless the driver's scrambled field at 0x19E6 decodes to 0x14, puts the driver back into the world at the seat position. |
| `vehicle_type2_seat_driver.c` | 1 | Keeps the driver seated: places the seat point (a fixed offset turned by the vehicle's orientation) and the vehicle's rotation into the vehicle record and onto the driver, then updates the driver's body there. |
| `vehicle_type2_shot_replay.c` | 1 | Replays a gun shot from a shot event: fires from muzzle joint 0 for event type 10 and joint 1 otherwise, and gives the projectile the sender's object ID when one is supplied. |
| `vehicle_type2_update.c` | 3 | Update of a multiplayer vehicle (guber type 2). |
| `vehicle_type3_aim_and_fire.c` | 1 | Aims and fires the type 3 vehicle's gun: the pad stick turns yaw and pitch within their limits, the gun picks an auto-aim target from joint 2, and a fire button shoots and sends the shot event with a 50-frame cooldown. |
| `vehicle_type3_draw_target.c` | 1 | Draws the target marker for the vehicle's gun when it has an auto-aim target. |
| `vehicle_type3_ground_normal.c` | 3 | Finds the ground's up direction under the vehicle: casts a ray down from each of four corners, sums the hit normals (world up for a miss) and stores the normalized result in pvars+0x100. |
| `vehicle_type3_reset.c` | 1 | Resets a type 3 vehicle: full health (40), no velocity, level up vector, and cleared aim, speed spring, target and fire cooldown. |
| `vehicle_type3_update.c` | 1 | Update of a multiplayer vehicle (guber type 3). |
| `vehicle_update_all.c` | 2 | Per-frame update of all vehicles: keeps riders in the vehicle state, tints by team, sends unused vehicles that strayed from home back after 6000 frames, respawns wrecked ones, runs damage, movement and seat handling, then updates each local gunner. |
| `vehicle_update_damage.c` | 13 | Handles damage and destruction of a vehicle: ignores hits from the riders' own team, and on the console in charge sends the new health (event 15) and the destroy request (event 6). |
| `vehicle_update_motion.c` | 4 | Per-frame movement of a vehicle: when this console drives it, runs the class's drive callback, updates the motion tracker and sends the state when it has moved or turned far enough or a correction is due. |
| `vehicle_update_remote.c` | 1 | Moves a vehicle that another console drives from the received state: feeds new targets to the motion tracker or blends a correction over 25 frames, handles a snap (flag 0x10) by teleporting the moby, then runs the class callbacks. |
| `vehicle_update_riding_hero.c` | 1 | Keeps the hero riding the vehicle: places the hero on joint 8 with the vehicle's rotation and velocity and updates the point the hero structure tracks just above the vehicle. |
| `walker_apply_velocity.c` | 1 | Adds the walker's velocity to the moby's position and pushes it out of the level and its boundary in up to 8 passes; then derives the velocity actually achieved, keeps the moby above the ground and counts blocked frames. |
| `walker_below_zone_height.c` | 1 | Returns 1 when the moby, while above its ground, is more than 0.5 below the height of its zone (probably the water surface). |
| `walker_check_ground.c` | 1 | Ground and state checks after a walker has moved: undoes the step if it leads to too high a rise, too deep a drop, too steep a slope or flagged ground, updates the grounded and airborne counts and status flags, picks the turning animation and animation speed, and kills the moby if it is in deep water or a death zone (probably). |
| `walker_check_ground_short.c` | 1 | The shorter form of walker_check_ground used by walker_move_by: undoes a step onto flagged ground, keeps the moby on the ground, updates the grounded and airborne counts and boundary flags, and applies the water or death-zone kill. |
| `walker_follow_goal.c` | 1 | One walk step towards a goal: returns 0 when within the walker's arrival distance, 8 for a moby without a walker; else, once a frame, runs the walker (`walker_move_and_collide`, steering, speed, collision) and returns its state. @param moby the walking moby @param goal point to walk to @param speed speed factor. |
| `walker_follow_spline_index.c` | 4 | Makes the moby's walker follow spline a1; does nothing for -1 or a missing spline. |
| `walker_frame_move_to.c` | 1 | Calls walker_frame_step with goal and the direction from the moby to it. |
| `walker_frame_step.c` | 11 | One frame of a walker that moves in its own frame and tilts to the surface under it: realigns the moby, then steers, moves, collides and checks the ground. |
| `walker_gravity_check_ground.c` | 3 | Ground checks for a gravity walker, with height measured as distance from `level_gravity_point` (probably the planet's center): undoes bad steps, updates grounded and airborne counts and status flags, and snaps to the ground when snap is set. |
| `walker_gravity_collide_sphere.c` | 2 | One collision pass for a walker whose up axis follows the moby's matrix: tests its body sphere, and on a touch records the contact and pushes the moby out. |
| `walker_gravity_move_to.c` | 2 | Calls the gravity walker step with goal and the direction from the moby to it. |
| `walker_gravity_steer.c` | 2 | The steering half of the gravity walker: turns towards direction, sets the wanted velocity (stopping short of goal) in the moby's gravity frame, accelerates or brakes towards it and applies gravity or the landing. t0 and t1 are unused. |
| `walker_inside_boundary.c` | 1 | Returns 1 when the moby is inside its walker's boundary shape and clear of its edges; otherwise flags the walker as outside and returns 0 (also 0 without a boundary). |
| `walker_jump_step.c` | 1 | Runs a walker's jump against its animation: between the two outer frames it moves and falls, and sets the animation speed so the middle frame meets the apex and the last one the landing. |
| `walker_l04_follow_path.c` | 1 | Walks the moby along a path one node at a time toward its goal node, moving the node index by one when close enough. |
| `walker_lean_into_turn.c` | 1 | Leans the walker's two linked angles into a turn: the yaw still to turn, limited to 90 degrees and shared between those present, is added to each and each is limited again. |
| `walker_move_and_collide.c` | 1 | Moves a walking unit by its velocity and slides it along level collision. |
| `walker_move_to.c` | 1 | Steers a walker towards goal: turns the moby to the yaw, accelerates or brakes its velocity towards the wanted speed (stopping short of the goal, and standing still while facing too far away), then applies gravity and landing. |
| `walker_probe_ground.c` | 1 | Probes the ground under a walker, from its step-up height down to depth below the moby (or to its step-down depth when depth is 0), and records the ground height, moby, material and normal. |
| `walker_save_position.c` | 6 | Saves the moby's position so that walker_restore_position can undo this frame's step. |
| `walker_set_speed_params.c` | 2 | Sets the walker's top speed and its acceleration and braking, and cuts the current velocity down to the new top speed. |
| `walker_step.c` | 1 | Moves a walking moby one frame towards goal, turning to yaw: steering, collision, ground checks and animation. |
| `walker_step_in_place.c` | 3 | Runs walker_step with the moby's own position and yaw as the goal, so it stays where it is. |
| `walker_step_with_params.c` | 1 | Runs one walker_step toward the target with the walker's flags replaced and, for values above zero, its top speed, acceleration and deceleration too; restores them afterwards. |
| `walker_timer_start.c` | 2 | Starts timing a walker update on EE timer 0; on a new game frame it first stores the previous frame's average time. |
| `walker_turn_towards.c` | 5 | Turns the moby's yaw towards yaw at its walker's turn rate and limits. |
| `walker_turn_towards_point.c` | 2 | Turns a walking moby towards a point. |
| `water_plane_draw.c` | 4 | Draw callback of a large scrolling liquid plane (a flat water or lava surface around the arena): first a gradient strip of 6 quads in front of the camera (colours pVar +0x00/+0x04, offset +0x28), then two layers of a 4 x 4 tile grid (tile size +0x18, textures +0x1C + 100 and +101) whose UVs scroll with `water_plane_scroll_offsets` and whose vertex colours fade from +0x0C to +0x10 with the distance from the camera. |

## `src/boot_elf/text/vehicles/`

| File | Functions | What it has |
|---|---:|---|
| `draw_ship_engine_exhaust.c` | 1 | Draws the exhaust of a moby's six engine nozzles: a series of puffs per nozzle drifting along the jet, each drawn as a colored quad and then as a second quad with screen-space texture coordinates, probably a heat haze. |
| `draw_ship_engine_flames.c` | 2 | When the flame strength is above a threshold, draws the animated flames at four points of a moby: layered textured shapes whose length, width, color and alpha change as they travel. |
| `scene_ship_draw_flares.c` | 1 | Draw callback that renders one effect sprite at each of two joints of a moby (probably engine flares). |
| `ship_moby_draw.c` | 4 | Draw callback of the ship moby: draws its particles, its engine exhaust when `ship_screen_scene_has_exhaust` is true, and its flames. |
| `update_ship_moby.c` | 1 | Per-frame update of the player's ship moby and the part mobys attached to it (created on first use): orients and places the ship, eases a value in its animation data toward a rest height (higher while the hero is close by and a line probe from him hits something), then moves every part to follow joint 1 of the ship. |
