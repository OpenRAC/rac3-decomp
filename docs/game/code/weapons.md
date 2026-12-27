# Code index: weapons

Every file with functions of this system, with one line about the main function of each. How the system works is in
[weapons.md](../weapons.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/weapons/`

| File | Functions | What it has |
|---|---:|---|
| `ammo_crate_gun_allowed.c` | 7 | Returns 0 for the items that ammo crates never supply, else 1. |
| `ammo_pad_update.c` | 3 | Moby update of a pad that refills the weapons of a player standing on it (a guess from the loop over 15 weapons that writes their scrambled count at hero +0x1A52 + weapon). |
| `ammo_pickup_update.c` | 2 | the ammo pickup's moby update: state 0 drops it to the ground, scales it and copies the row of the pickup table (`mp_class_table_find`), then makes its guber; state 1 floats and spins it, and in range of a local player that can take it (`pickup_player_can_take`) hides it and goes to state 2; state 2 waits 0x4C frames then shows it again; state 3 waits for the animation. @param moby the pickup moby |
| `arcing_shot_impact_burst.c` | 1 | Impact burst: five smoke puffs and two glows near position. |
| `auto_turret_find_target.c` | 4 | Runs a target search for the turret with the attack settings when attacking is nonzero, otherwise with the idle search settings. |
| `auto_turret_update.c` | 2 | Update for a small automatic turret: it idles (state 2), spins up (3), sweeps to random yaws while searching (4) and, with a target (6), aims at it and fires when the animation reaches its middle. |
| `battledrone_has_clear_shot.c` | 1 | Returns 1 if the line from joint 0 to the target position is clear, or the only thing in the way is the target moby itself. |
| `beam_effect_spawn.c` | 20 | Spawns a beam effect (class 0xDC1) running from pos to the far end given by the second argument, lasting life frames, with four ABGR-style colors plus one for the far tip and four half-widths along its length. |
| `beam_l30_effect_update.c` | 2 | Update function of a beam effect moby: follows the point in its pvars, builds and draws the beam, and removes itself when it leaves the world bounds (2 to 1021) or its lifetime at pvars+0x2C reaches 0 (-1 lasts for ever). |
| `beam_piece_corners.c` | 6 | Builds the four corners of a beam piece between a and b: corner i lies at fraction corners[2i] along it and is offset along dir by the width there (lo to hi), to the side given by p[2i+1]. |
| `beam_piece_draw_lod.c` | 3 | Draws one piece of a beam with detail by camera distance: within params' near distance several layers, beyond the far distance a single one, and in between the near layers fade out as the far one fades in. |
| `beam_ribbon_draw.c` | 1 | Draws a camera-facing ribbon along a list of points in two textured layers. |
| `blast_damage_apply.c` | 1 | Deals a blast's damage to the mobys in a list, each pushed out from the blast by `push_out` and up by `push_up` (open-rac-engine docs/research/weapons.md: the RY3NO V1 blast 4 out and 6 up, the explosive crate's 1 and 1 on the hero). |
| `blast_pieces_spawn.c` | 1 | Spawns the effects and damage of an explosion at position (the moby's own if none): area damage, fire puffs, debris, fireballs, smoke, domes, camera shake, sound and a light, each switched by its argument. channels swaps the color channels, and a high frame load shortens the particles. |
| `bomb_launcher_update_mp.c` | 9 | Per-frame update of the held bomb launcher: finds a target, shows the throwing arc to the local player, throws a bomb when the shot event arrives and handles rumble and the reload timer. |
| `bomb_spawn_mp.c` | 1 | Spawns a thrown bomb (class 0x108E) at position with velocity direction, random spin rates, the thrower's body moby and hero, and returns it. |
| `burst_jet_emitter_update.c` | 1 | Update for an emitter with a limited number of bursts: entering the state gives it 10, and each time its timer runs out while the byte is set it fires the next one. |
| `charge_orb_mesh_draw.c` | 3 | Draws the four-sided glowing mesh that faces the camera, as eight flipped copies of two vertex sets, fading with opacity: rac2's mesh_draw_four_signs_pal (rac2 src/pal/levels/shared/ L00_003B7FC0-cc-g8.c), with PAL's x1.2 scroll rate. |
| `delayed_blast_prop_update.c` | 1 | Update of a prop that blows up after being hit: state 0 counts its linked parts (pVar +0x8, four entries); a first hit sets a timer (pVar +0x0 = net time + `blast_prop_fuse_ticks`) and sends it to the other consoles with dme_send_app (channel 0x40 / id). |
| `drone_shot_draw.c` | 1 | Draw callback for the enemy shot: a trail beam one unit back along its velocity and a billboard at its head. |
| `drone_shot_spawn.c` | 1 | Spawns an enemy shot (class 0x1AEA) at pos with a velocity, a target, an owner and a homing kind, expiring 100 frames from now. |
| `drone_shot_update.c` | 1 | Update of the enemy shot. |
| `ember_shot_update.c` | 2 | Update of a fiery shot moby (a copy of the campaign's shot, `campaign_ember_shot_update`): state 1 moves it by its velocity, frees it past the map edge (2 to 1021) or when its curve ends, and on a hit (coll_line) moves it to the hit point, sets state 2 and applies area damage (ball_damage, 0.3 against units, 0.6 otherwise). |
| `energy_shot_draw.c` | 1 | Draw callback of the energy shot: draws its layered glow quads and advances their spin angle. |
| `energy_shot_trail.c` | 1 | Emits the energy shot's trail between its previous and current positions: a line of sparks, an occasional puff of fire, and three particles from offsets that rotate around it. |
| `energy_shot_update.c` | 1 | Update of an energy shot: flies, damaging what it hits, keeps a light on itself, and ends in an explosion after a hit or when it leaves the world or gets too old. |
| `eruptor_blast_spawn.c` | 1 | Spawns the Eruptor's blast (class 0x1888) at a position, with the ground point and the charge's pvars (open-rac-engine symbols.toml; its timer counts from 105). |
| `eruptor_blast_update.c` | 18 | Updates the Eruptor's blast through four phases: gathering, then the explosion (particles, rumble, camera shake and fragments thrown at nearby damageable mobys and at random), a short shower of sparks, then growing rings that damage what they touch while the damage timer runs, and finally removal. |
| `fire_burst_spark_spawn.c` | 3 | Spawns one particle (through `particle_spawn_ash_flake`) near a point, moving outward with an extra vertical kick and a random life. |
| `fireball_projectile_update.c` | 1 | Update function of a fiery projectile: moves it by its velocity with a looping sound, leaves a trail of flame particles and sparks, and explodes it when it hits something. |
| `first_allowed_weapon_mp.c` | 6 | Returns the first of eight listed weapon ids that the match allows, or 10 when none is. |
| `flux_scope_beam_draw.c` | 2 | Draw callback for a Flux Rifle beam: advances its spin phase by one degree and draws the beam line from the shared start and end points and ring settings. |
| `flux_scope_beam_rings.c` | 1 | Draw callback for the Flux Rifle beam from V4: draws scrolling rings from the beam's start point, turned towards where the beam is now, with their alpha taken from the ring timer. |
| `galactic_ranger_shot_update.c` | 7 | Update of a beam bolt: each frame the tail advances along the bolt's direction and the head is placed a growing distance ahead of it, with the tail moving faster after 15 frames. |
| `gatling_turret_muzzle_step.c` | 1 | Steps the turret's muzzle effect: waits out the timer at pVar +0x270, then takes joint 3's matrix, moves 0.3 along its second row and runs `gatling_draw_beam`. @param obj the turret moby. |
| `gatling_turret_range_ring_draw.c` | 1 | Draw hook of a gatling turret: draws two spinning rings round it (fx_ring_fan) that fade in while it is idle or has no target (pVar +0x2A0, +0x230) and fade out otherwise. |
| `gatling_turret_take_hit.c` | 1 | Takes the queued hit on a turret (mask 0x10000) and applies its damage; when the shooter is not on the turret's team the turret flashes (`moby_hit_flash_start_front`). |
| `gatling_turret_think.c` | 1 | The gatling turret's think (it does nothing when skip is set). |
| `gatling_turret_update.c` | 1 | The gatling turret's moby update (class 0x1AD6). |
| `gun_aim_target.c` | 1 | The guns' aim assist: returns the best target in a cone around the aim direction, or 0. |
| `gun_aim_target_mp.c` | 3 | The multiplayer levels' gun aim assist: collects mobys inside a yaw and pitch cone and within range, scores them by angle and distance and returns the best one with a clear line of sight. |
| `gun_target.c` | 4 | The gun's target: the live lock-on target, else none in the lock-strafe camera, else gun_aim_target's pick (never the classes listed at 0x1D7C30). |
| `homing_l39_projectile_spawn.c` | 1 | Spawns a projectile (class 0x15A5) for owner at position that steers toward target_point, with the given yaw, pitch, speed and damage, then plays its sound. |
| `homing_rocket_blast_particles.c` | 4 | Spawns the three bursts of explosion sprites around the rocket, thrown in a fan toward the camera; how many of each comes from the level's tuning values. |
| `homing_rocket_explode.c` | 1 | Starts the rocket's explosion: hides it, sets state 4, plays a sound, frees the trail, turns it to face the camera and shakes the view or flags a screen flash when the blast is on screen and close. |
| `homing_rocket_spawn.c` | 1 | Spawns a homing rocket (class 0x1C17) owned by owner, aimed at target from pos with the given velocity and damage, and returns it, or 0 if no moby could be spawned. |
| `homing_rocket_trail.c` | 3 | Spawns the rocket's exhaust for one frame: a smoke puff behind it and a second, grey puff halfway along the distance it travels. |
| `homing_rocket_update.c` | 2 | Per-frame update of a homing rocket: adjusts its speed toward the value for its state, steers it, and explodes it when it hits the world, is damaged or runs out of time, queuing damage on everything within the blast radius. |
| `is_bomb_glove_ammo_cc_de_3ee_d6_e1_d5_or_df.c` | 1 | Returns 1 when the moby's class is one of the eight vid-comic platform classes, else 0. |
| `items_refill_ammo.c` | 11 | Refills the ammo of every owned item to the maximum of its current weapon-table row. |
| `items_refill_ammo_callback.c` | 1 | Calls `items_refill_ammo` without arguments. |
| `jagged_beam_build_strips.c` | 5 | Rebuilds the beam's two point strips for this frame: one randomly jittered along the moby's direction, and a second that adds a traveling wave around it. |
| `jagged_beam_strip_draw.c` | 1 | from rac2-decomp's func_0030D5B8 |
| `jittery_beam_update.c` | 1 | Animates a beam from the moby to the point held in its pvars: jitters two control points at one and two thirds of the way, stores five points of the curve through them, and spawns two glow particles at the end point. |
| `laser_bolt_spawn.c` | 1 | Spawns a bolt (class 0x1B35) at pos with the given velocity and returns it, or 0. owner is the moby its collision skips, color_count and colors are used for impact debris, max_step caps the movement per frame and damage is what a hit deals. |
| `laser_bolt_update.c` | 3 | Update of the bolt: moves it, tests the path ahead for a hit (with damage and impact effects, timing its remaining life to the hit point), queues its ribbon draw and removes it when its time is up or it leaves the world. |
| `laser_emitter_model_update.c` | 6 | Update for a laser emitter's model: follows its parent's transform, plays animation 1 while the parent is switched on and 0 otherwise, and probes the ground when near the camera. |
| `laser_emitter_move.c` | 5 | Moves the emitter and its aim point for this frame: mode 0 swings them between two path points each on a sine, mode 1 turns them about a center point, modes 2 and 3 snap them on state entry. |
| `laser_emitter_update.c` | 8 | Update of a laser emitter: sets the draw distance tunables for levels 11 and 19, and while its chunk is current runs the state 0 setup or the state 1 beam update and queues the beam draw. |
| `laser_gadget_get_surface.c` | 1 | Gets the beam-catching point of the held laser gadget (0.2 units in front of its origin) and its facing direction. |
| `laser_gadget_is_deflecting.c` | 5 | Returns 1 when the laser gadget is deflecting the beam of this emitter and has been active for at least 7 frames. |
| `laser_l19_emitter_update.c` | 1 | Update of a path-driven laser emitter. |
| `laser_receiver_mount_update.c` | 8 | Update for a receiver mount: follows its parent receiver's position and heading, plays a sound once when the parent is triggered, spins its moving part and stretches its strut to the floor, or to the ceiling when upside down. |
| `laser_receiver_update.c` | 8 | Update for a laser receiver: initializes it, then each frame, while on screen, queues its lit glow if triggered, or its unlit glow unless its mount kind (+4) is 6. |
| `laser_register_gadget_hits.c` | 10 | Reports the beams that hit the gadget's sphere: clips the first beam, and the redirected one when there is a relay, and registers each with its hit point and style. |
| `laser_relay_init.c` | 3 | Initializes a laser relay: 1.5 times its class scale, animation speed 2.5, state 1. |
| `laser_relay_spawn.c` | 1 | Spawns the glowing relay (class 6239) at a point where a laser beam is redirected and returns it, or 0 if it could not be spawned. |
| `lava_gun_align_16.c` | 1 | Returns x rounded up to a multiple of 16. |
| `lava_gun_glow_draw.c` | 2 | Draws one glow quad a quarter of the way from pos to the player's camera position, turned toward it with a random roll, in the given color and scale. |
| `lava_gun_update.c` | 1 | Update of the Lava Gun: while the fire button is held and there is ammo, the stream's strength springs up, ammo drains, a damage ball acts at the nozzle and a stream point is added each frame, aimed along the barrel or at the lock-on target. |
| `lava_l39_gun_update.c` | 4 | Per-frame update of the held moby of multiplayer weapon 7, probably the Lava Gun. |
| `lobbed_item11_shot_draw.c` | 1 | Draw callback of the item 0x11 projectile. |
| `lure_follower_update.c` | 3 | Per-frame update of a walking creature that reacts to the hero and to the object the hero has (probably bait): it idles, notices the hero, walks to a goal point or along a path, jumps on and off that path, takes and consumes the object, and recovers from knockback. |
| `machine_gun_enemy_alert_group.c` | 2 | Walks the moby's group list and sets the word at pvars +0x2F8 to 1 on every member of the same class as the moby. |
| `machine_gun_enemy_alert_group_2.c` | 1 | Alerts every moby of the same class in this moby's group by setting the word at pvars +0x2F8. |
| `machine_gun_enemy_fire.c` | 1 | Fires one projectile (class 0xD1B) for an enemy, copying the owner's lighting and storing the two vectors and two parameters in its pvars. |
| `machine_gun_enemy_turn_to_target.c` | 1 | Turns the moby about its own up axis towards the target point at pvars +0x220, easing the turn rate kept at pvars +0x124. |
| `machine_gun_enemy_update.c` | 5 | Update for the Machine Gun Enemy. |
| `machine_gun_turret_aim.c` | 1 | Points the turret's joint layer at its target, with pitch limited to 30 degrees either way. |
| `machine_gun_turret_update.c` | 2 | Update of what is probably a gun turret. |
| `megabot_cannon_aim.c` | 1 | Aims one turret cannon at a point: works out the angles from its muzzle to the target in the turret's frame, clamps them, stores them as the joint layer's target and drives the layer towards it. |
| `megabot_cannon_clamp_angles.c` | 1 | Clamps a cannon's three aim angles: zeroes the first, limits the second to 60 degrees either way, and limits the third to -45..28 degrees for side 0 (mirrored for side 1). |
| `megabot_cannon_muzzle.c` | 1 | Gets the muzzle of one turret cannon (side 0 or 1): the cannon's joint matrix, with two axes flipped for side 0, a muzzle position offset from the joint, and the direction the cannon points. |
| `megabot_place_turret.c` | 1 | Moves the turret part moby (pvar +0x260) onto the Megabot's joint 0, with the joint's orientation, turned further by the turret yaw at pvar +0x370. |
| `megabot_turret_aim.c` | 12 | Turns the turret towards the target. |
| `megaturret_turret_draw.c` | 5 | Draw callback of the upgraded turret: draws the muzzle flash while its timer runs. |
| `mine_aim_marker_draw.c` | 5 | Draw callback: shows the landing marker of a shot still in the hand, only in the view of the player holding it. |
| `mine_aim_predict.c` | 1 | While a shot is still in the hand (state 0) of a local player, works out where the throw would land, stores the point and surface direction in the shot's pvars, and queues the aim marker. |
| `mine_blast_spawn.c` | 1 | Spawns a class 0x1C9E moby at pos and fills its pvars; returns it, or 0 if none is free. |
| `mine_find_surface.c` | 1 | Looks for the surface under pos along the shot's up direction. |
| `mine_flatten_velocity.c` | 1 | Removes from the shot's velocity its component along the shot's up direction. |
| `mine_height_of_point.c` | 1 | Returns the height of point above the shot moby, measured along the shot's up direction. |
| `mine_launcher_update_mp.c` | 4 | Per-tick update of the held weapon of item 6 (class 0x1098): keeps a shot in the player's hand, throws it when the player fires, follows the player's state and animation events, and removes the held shot when the weapon is put away. |
| `mine_offset_up.c` | 1 | Moves point by distance along the shot's up direction: world z unless the shot is on a magnetic surface (pvars +0x36 is -1). |
| `mine_spawn_lobbed.c` | 1 | Spawns a shot moby (class 0x1099, probably a mine) for player at position pos and returns it, or 0 if no moby is free. |
| `mine_throw.c` | 1 | Throws the shot moby from position pos: adds a little random spread to its velocity (and the player's velocity on moving ground), sets its gravity direction and arming timer, and puts it on a wall it would otherwise pass through, reflecting and damping the velocity. |
| `mine_thrown_update_mp.c` | 7 | Per-tick update of a hand-thrown shot (class 0x1099, probably a mine), from the hand through flight, sinking in water or sticking to a surface (state bit 4), arming when its timer ends (bit 2) and homing on a nearby enemy (bit 0x10) to detonation. |
| `mine_update_mp.c` | 5 | Per-tick update of a shot (class 0x1099, probably a mine). |
| `mine_water_blast_fx.c` | 3 | from rac1-decomp's mine detonation effect (mine_bomb_and_debris.c): cr/cg/cb colour locals, loop order |
| `miniturret_turret_update.c` | 10 | Update of the Miniturret turret. |
| `mp_blast_debris_chunk.c` | 2 | Throws one tumbling chunk of debris from a1, launched upwards in a0's local frame and colored to suit the current level. |
| `mp_blast_dome_outer_draw.c` | 9 | Draws the outer shock dome of an explosion: 64 textured quads, scaled to twice the pvars radius, faded by the pvars alpha and aligned to the moby and the local up direction. |
| `mp_blast_draw.c` | 1 | Draw callback of the explosion moby: removes it if its entity slot is no longer held. |
| `mp_blast_effects.c` | 1 | Spawns the visuals of an explosion at blast_pos. |
| `mp_blast_spawn.c` | 1 | Spawns a class 0x108F explosion moby at a0 for owner a3, storing a1, a2 and the surface normal a4 in its pvars and turning it to face along that normal. |
| `mp_blast_update.c` | 1 | Update of a multiplayer explosion (class 0x108F, probably). |
| `mp_dome_blast_draw.c` | 1 | Draw callback of the dome explosion: removes it if its entity slot is no longer held, otherwise draws the two shock domes when the moby is in view. |
| `mp_dome_blast_effects.c` | 1 | Spawns the visuals of the dome explosion at pos: debris, fireballs, a flash of light and sparks, in amounts that depend on how close the camera is and whether the blast is in view. |
| `mp_dome_blast_spawn.c` | 1 | Spawns a class 0x1091 explosion moby at pos for owner a3, storing dir and a2 in its pvars and turning it to match the gravity up direction at that point. |
| `mp_dome_blast_update.c` | 1 | Update of the second kind of multiplayer explosion (class 0x1091): as `mp_blast_update`, but with half the damage radius and no line-of-sight test, and it draws its shock dome. |
| `mp_homing_shot_update.c` | 2 | Update function of a homing projectile. |
| `mp_laser_bolt_impact_embers.c` | 1 | Spawns 15 ember particles at origin, with random speeds spread around the heading towards the point at a1+0x23A0. |
| `mp_laser_bolt_update.c` | 3 | Update function of a launched object: moves it by its velocity and, on the first collision, marks it as hit, sets a countdown from the distance left and spawns an impact effect. |
| `mp_node_beam_draw.c` | 1 | Draw callback of a multiplayer node: draws a scrolling light beam from the node up to height 500, turned toward the camera, as a wide soft quad and a narrower bright one. |
| `mp_trail_projectile_update.c` | 1 | Update of a projectile with a trail: moves it by its velocity, does a line test for damage and impact (with an explosion when it hits a surface), and removes it when it times out or leaves the world. |
| `nitro_blast_spawn.c` | 1 | Spawns the Nitro blast (class 0x1858) and sets the Nitro's acid mod (item_flags bit 3) from V2 (its weapon row's level above 0). |
| `nitro_blast_update.c` | 28 | Updates a Nitro blast: the implosion while its timer runs, a flash with smoke particles, then the detonation (camera shake, rings, bursts and, from V2, sparks), and a damage ball that grows each frame until its timer ends and the moby is removed. |
| `projectile_1c33_emit_trail.c` | 1 | Emits a few randomly jittered particles just above a position, shifted horizontally with respect to the camera. |
| `projectile_1c33_update.c` | 4 | Update for the class 0x1C33 projectile: moves it by its velocity, checks for hits, emits a trail and removes it when its lifetime runs out. |
| `projectile_explode_mp.c` | 1 | Spawns an explosion at pos. |
| `projectile_fx_init_mp.c` | 1 | Clears the pools of the projectile effects, spawns their helper moby hidden from update and collects the class 0x135F mobys. |
| `projectile_impact_burst.c` | 1 | Impact burst at `pos` on a surface with normal `dir`: plays the moby's sound 0, throws 24 particles in a ring around the normal and 24 more along it, and stores a tiny copy of the normal at the start of the moby's pvars. |
| `projectile_path_trace.c` | 1 | Simulates a projectile from from with velocity dir under gravity step and tests the path for collision, ten steps at a time. |
| `projectile_spawn_trail_impact.c` | 2 | Spawns a shot (class 0x3A6) at pos with velocity dir, aimed along it, fired by parent and carrying damage; it lives 200 frames. |
| `projectile_streak_draw.c` | 4 | Draws one short-lived flare streak on the projectile moby: a textured quad along its velocity (random length 4 to 4.5), turned to face the current view's camera (random half-width 0.45 to 0.7). |
| `projectile_trail_ember.c` | 2 | Spawns one drifting ember behind a projectile, at a random point along its last movement; half the time dark and fast, otherwise colored. |
| `projectile_trail_free.c` | 1 | Frees the projectile's 17 trail particles. |
| `projectile_update_trail_impact.c` | 1 | Update of a shot: moves it by its velocity, sheds sparks and embers (every other frame only when the load gauges are high), and on hitting something, or when its lifetime ends, damages what is there, throws blast pieces and removes itself. |
| `rift_fire_flame_draw.c` | 1 | Draws one of the Rift Inducer's firing flames: a quad that starts at the point in the moby's pvars, runs back along its aim direction and faces the camera, with a random width and length. |
| `rift_fire_flash_draw.c` | 4 | Draws the Rift Inducer's muzzle flash (two flames, sparkles, a glow and a star) until the timer in its pvars has run out. |
| `rocket_explode_mp.c` | 2 | Explodes a rocket: gathers the mobys within 4 units and applies blast damage, with the splash radius from the weapon table. remote_forced non-zero clears bit 0 of the damage flags. |
| `rocket_incoming_check_mp.c` | 2 | For a rocket aimed at a local hero: when the rocket is about to reach him, with a clear line, sends status 2 to the other players so that the owner's copy homes hard. |
| `rocket_launcher_fire_mp.c` | 4 | Spawns the homing rocket described by a shot event (target UID, launch values and aim direction) from the launcher's muzzle, and records the launcher and a replay handle on it. |
| `rocket_launcher_smoke_fx_mp.c` | 9 | While the launcher's counter is running, counts it down and puffs smoke and flashes out of the muzzle. |
| `rocket_spawn_mp.c` | 12 | Spawns a homing rocket at pos aimed at target (or along the given direction), registers it under the owner's rocket id and returns it. |
| `rocket_status_receive_mp.c` | 1 | Receives a rocket status message (rocket id, status, player index): stores the status on that rocket if it is still alive and has none yet. |
| `rocket_trail_fx_mp.c` | 1 | Spawns flame particles along the stretch the rocket moved this frame, from from_pos to its position. detail 2 and 3 thin them out for rockets far from the camera. |
| `shock_blaster_ray_spawn.c` | 4 | Spawns a Shock Blaster ray (class 0x1862) ending at `end`, with its tail starting behind `muzzle` and creeping along `direction`; it lasts 12 frames. |
| `shock_blaster_update.c` | 27 | Update for the Shock Blaster. |
| `shock_cannon_update.c` | 20 | Updates the Shock Cannon. |
| `shot_event_alloc.c` | 2 | Moves the first record of the free list to the head of the active list and returns it. |
| `shot_event_find.c` | 1 | Returns the active shot event whose ID is id, or 0. |
| `shot_event_pool_init.c` | 2 | Initializes the pool of 50 shot event records: clears their state, links them into a free list and empties the active list. |
| `shot_event_replay.c` | 2 | Replays a remote player's shot from its event record: launches the projectile or calls the firing routine that matches the event kind, aiming kinds 6 and 7 ahead of the target when there is one. |
| `shot_event_send.c` | 2 | Records a shot event for shooter: resolves the object ID of the target moby (player, vehicle or unit, 0 if none) and passes it on as a local shot with the shot's moby and aim vector. |
| `shot_tracer_spawn_mp.c` | 11 | Spawns a shot tracer (class 0x1093) that runs from the muzzle to hit_pos along dir and fades over 17 frames, with impact sparks at hit_pos. |
| `small_blast_spawn.c` | 1 | Spawns a small explosion at pos: three fireballs, and with a moby two domes and its sound; a non-zero light_radius also spawns a light (13 if negative). |
| `small_carrier_remove_no_hook.c` | 2 | Calls `small_carrier_remove` on the moby with flag 0: it releases the moby together with the linked moby and group it holds, probably as on death, skipping the extra step that a non-zero flag adds. |
| `small_missile_draw.c` | 19 | from rac2-decomp's func_L00_003CA650, renamed |
| `small_missile_spawn.c` | 1 | Spawns a class-0xA82 small missile, the Decimator's seekers and the missiles of the V5 agents and the Megaturret (open-rac-engine docs/research/weapons.md). |
| `sniper_beam_init_mp.c` | 3 | Sets up the beam of a new shot in its trail slot: head at the shot's position, tail one velocity step ahead, its axes from the flight direction and a timer of 33 ticks. |
| `sniper_shot_collide_mp.c` | 7 | Collides the shot's step from its previous position to its current one. |
| `sniper_shot_effects_update_mp.c` | 3 | Advances the shot's trail and beam and queues their drawing; once both have faded and the shot has ended (state 2), removes the moby. |
| `sniper_shot_spawn_mp.c` | 2 | Spawns a shot (class 0x1097, probably the sniper rifle's) at a start point with a velocity, for a hero and an optional locked target, with an optional end point it may not pass. |
| `sniper_trail_draw_mp.c` | 1 | Draws the shot's trail as two camera-facing ribbons, a narrow one and one three times wider, with colors graded along the length and alpha fading with the trail's timer. |
| `sniper_trail_place_point_mp.c` | 1 | Places one trail point's offset position: the recorded position plus its radius, straight up for the first point or a near-zero angle, else sideways from the segment to the previous point and turned by the angle. |
| `sniper_trail_update_mp.c` | 1 | Spins every point of the shot's trail by its own rate and scrolls the trail texture, wrapping within 4 units. |
| `spawn_lobbed_projectile.c` | 1 | Spawns a class 0x184D projectile at pos with velocity vel and a random orientation and returns it (0 if no moby slot is free). owner, if nonzero, goes to moby +0xB8; the float goes to pvars +0x20 (probably the damage). |
| `thrower_projectile_trail_draw.c` | 3 | Draw callback of the thrown projectile: sets the two edges of its trail 1.5 units to either side, horizontally, and draws the trail from the recorded history. |
| `tracer_shot_update.c` | 3 | Update for a fast shot moby. |
| `triple_beam_update.c` | 11 | While the moby plays animation 5, casts and draws three beams from its joints 1 to 3, aiming at the target point when it faces its target within 10 degrees. pvars+0x3DC gets the moby all hitting beams agree on, or 0. |
| `turret_chain_node_init.c` | 2 | Initializes a chain node: finds the next node in its moby group, then, unless it is an end marker (-1 or -2), spawns its control object (class 0xB57) and an automatic turret. |
| `turret_copy_search_settings.c` | 1 | Copies the two target search settings from the source moby's pvars into this moby's (positive radii only) and restarts animation 0. |
| `turret_copy_spawn_settings.c` | 1 | Copies the turret's settings (zones, ranges, team, cuboid and side) from the pvars of source into those of moby, probably when a spawner creates it, and restarts animation 1. |
| `turret_damage_update.c` | 1 | Update for the mountable object: handles its wrecked state (5), then incoming hits. |
| `turret_destroy.c` | 8 | Destroys the mountable object: stops its sound, spawns an explosion and changes its animation and state. |
| `turret_event0_pending.c` | 4 | Tells whether a moby has an unsent kind-0 network event. @param a0 the moby. |
| `turret_fire.c` | 2 | Fires a projectile from joint 1 of the turret at its target, with the damage taken from pvars byte +0x44. |
| `turret_init.c` | 1 | Sets up a mountable object (probably a turret): default health 50 and a byte of 9, both scaled in challenge mode, then picks its starting state. |
| `turret_l12_aim_joints.c` | 3 | Drives the turret's two joint layers toward its aim angles each frame, twice as strongly while the target is the hero in the class 0x1A17 vehicle, and probes the ground when drawn and near the camera. |
| `turret_l12_destroy.c` | 1 | Kills the turret. |
| `turret_link_is_base_light.c` | 10 | Returns 1 when the moby's class is 0xCBE (Base Light). |
| `turret_muzzle_flash_draw.c` | 1 | Draw callback for the muzzle flash: while the timer at pvars +0x198 runs, draws a randomly sized textured quad at joint 3, turned towards the camera around the barrel axis. |
| `turret_remove_unflagged.c` | 1 | Runs the shared moby teardown `turret_remove` with its flag clear: it removes the moby's attached mobys, then hands the moby to its handler or removes it. |
| `turret_take_hits.c` | 4 | Handles hits on the turret for one frame and puts it on the enemy roster. |
| `turret_update.c` | 3 | Per-frame update of a turret: waits for a target (state 1), opens (2), scans in random directions (4), tracks and counts down (5) and fires (6). |
| `update_impact_projectile.c` | 1 | Update of a projectile: flies it by its velocity, explodes it with area damage when it hits something or after 240 frames, spins it, and in state 1 leaves sparkles and removes it. |
| `weapon_enabled_mp.c` | 1 | Returns 1 if the weapon is enabled in the match settings (mask byte), or if there are no settings. |
| `weapon_hand_moby_hook.c` | 1 | If the weapon row of the item at hero +0x1228 has byte +1 set and the first item slot has a moby, calls `moby_empty_update_19` with that moby and the body moby (the shared level-1 version is empty). |
| `weapon_level_up.c` | 17 | Clears the halfword D_L01_001EA744 (+0x84 of the screen state). |
| `weapon_menu_draw_icon_xp_bars.c` | 3 | Draws the experience bar under each owned item in the 10 by 2 grid and hides the others. |
| `weapon_menu_item_at.c` | 6 | Returns the item in the weapon grid at column and row. |
| `weapon_menu_page.c` | 1 | Fills the weapon menu's info panel for the selected cell: name, ammo, level, strength, experience towards the next level and the description for that level. |
| `weapon_menu_screen.c` | 5 | Returns the weapon menu's screen record, setting up its callbacks on the first call. |
| `weapon_menu_start.c` | 1 | Start callback of the weapon menu: builds the frame, the info panel, the weapon preview, the 10 by 2 grid of item icons with their experience bars, and the image loader for the description pictures. |
| `weapon_menu_update.c` | 1 | Update callback of the weapon menu: handles closing and switching pages, moves the cursor around the 10 by 2 grid, selects an owned weapon to equip, and refreshes the bars, markers, highlight, info panel and description picture. |
| `weapon_muzzle_blast_fx_mp.c` | 3 | Spawns the muzzle blast of a multiplayer weapon fired by the hero in pvars+0x50: a fan of 20 smoke puffs and embers along the aim, then two particles thrown out at random angles. pos is the muzzle position. |
| `weapon_override_int.c` | 33 | Applies an override to a weapon's integer stat: subtracts the weapon's class ID from v and stores the result if it is positive and either lower than the current value or within half of it. |
| `weapon_pickup_handle_event.c` | 7 | Handles a network event for a weapon pickup. |
| `weapon_upgrade_frame_mp.c` | 1 | from `weapon_upgrade_frame` (src/levels/shared/L01_004C6618.c), the single-player levels' copy |
| `weapon_upgrade_fx_draw.c` | 33 | Draw callback of the held-weapon effect: during its first 12 frames or so lays a fading white quad over the screen, then draws the glows. |
| `weapon_upgrade_fx_glows_draw.c` | 1 | Draws every glow owned by owner, at its offset from the owner's position, as two camera-facing quads: a white one and a half-opacity colored one. |
| `weapon_upgrade_fx_sparks_spawn.c` | 5 | Spawns five pairs of particles at random points around the hero's held object, colored by the current weapon row's type. |

## `src/boot_elf/text/weapons/`

| File | Functions | What it has |
|---|---:|---|
| `weapon_panel_init.c` | 1 | Initializes one weapon HUD panel from pool `pool`: the ammo, weapon XP and bolt readouts, the quick-select wheel with its 8 slices and icons, the weapon swap prompt, and the tweens that animate them. |
| `weapon_panel_set_highlight.c` | 2 | Updates the quick-select highlight: gives it the pulsing color from `color_pulse_blend` and animation time `time`, and shows it when `visible` is set. |
