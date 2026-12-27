# Tyhrranosis (level 9)

The Korgon Base on the home planet of the Tyhrranoids. The Rangers attack its cannons, the hero blows up large
structures in stages and fights the level's boss. `tyhrranosis_objective_update` counts the objectives.

Missions, by their texts on the disc **(data)**:

- Take the dropship to Tyhrranosis
- Help the Galactic Rangers

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/09_tyhrranosis/` (56 files: audio 1, camera 1, effects 3, enemies 19, gameplay 14, hero 5, movie 2, ui 7, vehicles 1, weapons 3).
The pvars of its classes are in [`include/pvars/tyhrranosis.h`](../../../include/pvars/tyhrranosis.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3115 | `tyhrranosis_objective_update` | 1 | Update for the moby that runs this level's four-part objective. |
| 6623 | `tyhrranosis_boss_update` | 1 | Per-frame update of a large armed enemy, probably the level's boss. |
| 6641 | `one_health_enemy_init` | 1 | Sets up the enemy data of a moby with 1 health and, when it is drawn and near the camera, probes the ground under it. |
| 6681 | `destructible_turret_update` | 4 | Update of a large object that turns between random headings and fires shots until it is triggered, then plays a camera flythrough and blows up in stages, throwing debris. |
| 6714 | `breakable_l09_update` | 3 | Update of a breakable object: in state 1 waits for a hit of the right kind, in state 2 bursts into pieces and deletes itself. |
| 6719 | `slide_into_place_update` | 1 | Update of a moby that starts 20 units to one side of its placed position and, once the moby it watches is triggered, eases back into place over 180 ticks. |
| 6762, 6796 | `enemy_l09_hatch_update` | 5, 2 | Update of a hinged hatch that swings open, activates the mobys of a group and swings shut again once none that are still active remain in its cuboids. |
| 6788 | `rising_platform_update` | 6 | Update for an object that rises 5 units over 60 frames when the hero enters its cuboid or comes within range, and sinks again when neither the hero nor a moby of class 0x1AE6 or 0x19C1 on the level's list is near. |
| 6878 | `destructible_l09_update` | 6 | Update for a destructible object with health in its pvars (scaled up in challenge mode). |
| 6894 | `exploding_structure_update` | 4 | Update for a large object that blows up in stages. |
| 7180 | `homing_l09_shot_update` | by code | Update for a flying shot. |
| 7198, 7199, 7200 | `collapsing_l09_platform_update` | 4, 36, 4 | Update for a collapsing platform. |
| 7278 | `lift_l09_update` | 2 | Update for a lift that moves 10 units with a cosine ease. |
| 7371 | `breakable_prop_large_update` | 18 | When anything hits the prop it plays a sound, throws debris, spawns a moby of class 0x1EE0, sprays particles with an explosion above it, drops bolts and removes itself. |
| 7372 | `breakable_prop_small_update` | 18 | When anything hits the prop it plays a sound, throws debris, spawns a moby of class 0x1EAF, sprays particles with an explosion above it, drops bolts and removes itself. |
| 7399 | `shootable_blast_prop_update` | 32 | Update for an object that a shot (class 0x1C0C) blows up: it throws debris, shakes the camera (probably), hides, damages everything around it, emits dust and debris for 8 frames and is removed. |

## How the parts work

### Audio

`audio/fade_out_with_sound_update.c`:

- `fade_out_with_sound_update`: Plays sound 9 every 5000 ticks and, once a second timer has expired, fades the moby
  out by lowering its opacity, then hides it.

### Camera

`camera/camera_set_class_data_byte_tyhrranosis.c`:

- `camera_set_class_data_byte_tyhrranosis`: Writes value to byte +0x20 of the data of the
  `camera_classes_tyhrranosis` entry that the view record for player currently refers to (probably a setting of the
  active camera).

### Effects

`effects/explosion_l09_burst_spawn.c`:

- `explosion_l09_burst_spawn`: Spawns one explosion burst at a point: flames, sometimes a full explosion (one chance
  in cnt), and count pairs of spinning sprites, all scaled by size.
- `moby_explosions_spawn`: If the point is in view, spawns two explosion bursts at random offsets around a spot near
  the moby and plays a sound.
- `turret_trigger_destruction`: Triggers the moby: stores the given value in its pvars and switches it to state 2 if
  it is not already there.
- `moby_glint_burst_spawn`: Throws count glinting pieces from random points on a circle around the moby, between the
  two heights, flying outwards at about the given speed.

`effects/spawn_dust_ring.c`:

- `spawn_dust_ring`: Spawns ten spinning grey-brown sprites (probably dust or smoke) in a ring around the moby,
  offset along its third matrix axis and scaled with its size.

`effects/spawn_falling_debris.c`:

- `spawn_falling_debris`: Spawns one falling piece of debris at a random point around the moby, always from height
  345, with a random downward speed, color, life and scale.

### Enemies

`enemies/boss_at_health_threshold.c`:

- `boss_at_health_threshold`: Returns 1 when the boss's health has fallen to the current phase threshold (a fraction
  of its maximum).

`enemies/boss_attach_weapon.c`:

- `boss_attach_weapon`: Places the weapon moby on the boss's joint 1 with its first axis flipped, and hides it when
  the boss is hidden in sub-state 0.

`enemies/boss_check_hero_near.c`:

- `boss_check_hero_near`: Checks whether the hero is within 16 units and in a lane about 5 units either side of the
  boss.

`enemies/boss_enter_aim_pose.c`:

- `boss_enter_aim_pose`: Eases the boss into its aiming pose over 50 ticks, moving a joint layer down by up to 6
  units (probably crouching) and turning another towards the given angles.

`enemies/boss_fire_bolts.c`:

- `boss_fire_bolts`: When the cooldown has expired, fires a bolt from one of the weapon's barrels, or both spread 25
  degrees apart, towards the aim point or along the barrel, pitched towards the hero.
- `boss_start_chase`: Starts a move towards the hero: plans the route, sets random reroute and attack timers and, if
  no moby holds the camera focus, gives it to the boss.
- `boss_start_retreat`: Starts a move with the given route mode, marks the boss as retreating, sets random timers
  and, if no moby holds the camera focus, gives it to the weapon.
- `boss_advance_stage`: Ends state 11: moves on to the next fight stage (sub-state plus one) with state 1.
- `boss_chase_update`: Runs one frame of a chase: starts an attack when one is requested, replans when the time
  limit (in units of 50 ticks, -1 for none) or reroute timer runs out, follows the next leg on arrival, and otherwise
  watches for the hero nearby.
- `boss_retreat_update`: Runs one frame of the retreat along the route away from the hero.
- `boss_movement_states`: Runs the movement states 0xE, 0xF and 0x15.
- `boss_attack_states`: Runs the attack cycle: in state 0x10 retreats and then picks one of the attack choices at
  random; in state 10 ends the attack after its repeat count or when a new attack is requested.

`enemies/boss_fire_homing_shot.c`:

- `boss_fire_homing_shot`: Drives the weapon's shooting animation and fires a homing shot from a barrel when it
  reaches frame 2.

`enemies/boss_follow_route.c`:

- `boss_follow_route`: Sends the boss along the next leg of its stored route, replanning first if the hero has moved
  so that another path is now the right destination (mode 0: nearest to him, mode 1: farthest).

`enemies/boss_footstep_dust.c`:

- `boss_footstep_dust`: When the animation passes either of the two footfall frames, throws particles from joint
  0x34 or 0x35 (probably dust under a foot).

`enemies/boss_front_damage_push.c`:

- `boss_front_damage_push`: Damages whatever is in a radius 3.5 sphere just ahead of the boss and pushes it
  forwards.

`enemies/boss_is_hero_close_ahead.c`:

- `boss_is_hero_close_ahead`: Returns 1 if the hero is less than 5 units ahead of the moby along its forward axis,
  or anywhere behind that point.

`enemies/boss_landing_dust.c`:

- `boss_landing_dust`: When the animation passes frame 13.7, shakes the camera and throws 30 gray flame-type
  particles (probably dust) around the boss.

`enemies/boss_leave_aim_pose.c`:

- `boss_leave_aim_pose`: Eases the boss back out of its aiming pose, returning the aim angle to 0.

`enemies/boss_redirect_walker.c`:

- `boss_redirect_walker`: Turns the boss's walker towards the hero mid-route: searches from its position and either
  crosses to the linked path at a path end or walks the current path in the direction of the first search entry.
- `boss_stomp_damage`: Damages what is around ten of the boss's joints, pushing outwards, and a larger sphere just
  ahead of it.
- `boss_front_damage`: Damages whatever is in a radius 3 sphere 2 units ahead of the boss, without a push.

`enemies/boss_set_chase_speed.c`:

- `boss_set_chase_speed`: Sets the boss's walker speed from its distance to the hero, with separate settings under
  20 units, between 20 and 40, and beyond.

`enemies/boss_sweep_aim.c`:

- `boss_sweep_aim`: Sweeps the boss's aim back and forth, between the direction of the hero and the opposite one
  relative to its side, and counts each completed swing in the pvars.
- `boss_chase_camera_update`: Keeps the scripted camera at the boss, turning smoothly to look at the hero, and puts
  the weapon moby beside it, shifted sideways by up to 1.3 units depending on how far the hero is.

`enemies/tyhrranosis_boss_group_activate.c`:

- `tyhrranosis_boss_linked_moby_trigger`: Command to a moby: if it is in state 1, or force is non-zero, clears its
  phase and puts it in state 2 (force 0) or state 3 (force set).
- `tyhrranosis_boss_linked_moby_finish`: Command to a moby in state 3: clears its phase, puts it in state 4 and
  returns 1; otherwise returns 0.
- `tyhrranosis_boss_group_activate`: Walks the moby group named by the word at pvars+0x10 (list entries end at one
  with bit 15 set).

`enemies/tyhrranosis_boss_update.c`:

- `boss_init`: One-time set-up of the boss while its state is still 0: fills its enemy data, walker settings and
  joint layers, scales its health by a percentage (probably chosen by the attempt number) and attaches the weapon.
- `boss_common_update`: Work done every frame before the boss's own states: set-up, camera distance, health gauge,
  incoming hits, item machines and joint layer.
- `boss_defeat`: The boss's defeat: if the hero still has health, removes the weapon with a large explosion, unlocks
  a vendor item, sets a progress flag, awards the kill and switches the boss to sub-state 9.
- `boss_plan_route`: Plans a route for the boss over its paths with an A* search and starts it on the first leg.
- `boss_replan_to_hero`: Plans a new route towards the hero and restarts the reroute timer with a random delay of 5
  to 10 units of 50 ticks.
- `route_seed_open_list`: Seed the route search from nearby path endpoints, or from both directions of the current
  path.
- `route_search_step`: One step of the A* search over the paths: moves the cheapest open entry to the closed list
  and adds or improves its neighbors.

### Gameplay

`gameplay/collapsing_platform_take_damage.c`:

- `collapsing_platform_take_damage`: Takes a pending hit on a collapsing platform.
- `collapsing_platform_trigger`: Arms a collapsing platform: stores the delay in frames (-1 gives the default 125)
  and moves it to state 2.

`gameplay/destructible_l09_update.c`:

- `destructible_take_damage`: Takes a pending hit on the destructible: ignores attackers of class 0xABC and 0x1A17
  and hits while the object is 10 units or more above the hero, subtracts the damage, flashes it and moves it to state
  2 when health runs out.

`gameplay/flag_vendor_item.c`:

- `flag_vendor_item`: Sets byte +0x39 in the data of entry i of D_001DF884 when the halfword of the record
  D_001E2BD0 points at is 0x13.

`gameplay/item_machine_init_if_new_l09.c`:

- `item_machine_init_if_new_l09`: Runs `item_machine_init` while the moby is in state 0; the call takes the same
  moby, still in the first argument register.

`gameplay/key_level_unlocked_tyhrranosis.c`:

- `key_level_unlocked_tyhrranosis`: Returns 1 in challenge mode.

`gameplay/lift_l09_init.c`:

- `lift_l09_init`: On the lift's first frame records its base height and picks the starting state from its variant
  (pvars+0x76) and the current level chunk, placing it 10 units above or below the base where needed.

`gameplay/route_estimate_cost.c`:

- `route_estimate_cost`: Returns the x plus y distance, truncated, between point a1 of path a0 and the goal's target
  point: the search's heuristic.
- `route_store_result`: Writes the found route to `boss_route_legs` by following parent links back from the goal's
  entry, so the goal leg comes first.

`gameplay/spawn_splash_burst.c`:

- `spawn_splash_burst`: Burst effect at a point: a set of cold splash particles, then groups of three-phase
  particles thrown out in random directions that fall under gravity.
- `spawn_random_gas_cloud`: Spawns one gas cloud at a random point within a tuned radius of the given point,
  slightly raised.

`gameplay/tyhrranosis_objective_update.c`:

- `objective_count_add`: Adds one to the count in the first pvar byte of the objective moby.
- `objective_report`: Reports an objective to the objective moby: marks a report pending and records the checkpoint
  cuboid, progress flag and save-byte offset for its update to apply.

### Hero

`hero/hero_change_state_tyhrranosis.c`:

- `hero_change_state_tyhrranosis`: Changes the player's action, initializes its movement parameters and selects
  animation.

`hero/hero_floor_material_tyhrranosis.c`:

- `hero_floor_material_tyhrranosis`: Reacts to the collision material under the hero: clears and then sets the
  per-material flags, hurts him on material 0x11 for an eighth of maximum health, and changes hero state on other
  materials (probably bouncy surfaces and water).

`hero/hero_ground_probe_tyhrranosis.c`:

- `hero_ground_probe_tyhrranosis`: from rac2-decomp's func_L01_002B5218 (the hero's ground probe)

`hero/hero_transitions_tyhrranosis.c`:

- `hero_transitions_tyhrranosis`: This level's copy of `hero_transitions`: decides from input, ground and hits which
  state the hero goes to.

`hero/hero_update_state_tyhrranosis.c`:

- `hero_update_state_tyhrranosis`: This level's copy of the per-state update of the hero: moves and animates the
  hero for the current state.

### Movie

`movie/cutscene_scene_screen_setup_tyhrranosis.c`:

- `cutscene_scene_screen_setup_tyhrranosis`: Resets some cutscene-related settings and, on level 9, passes
  `cutscene_screen_setup` one of three data blocks chosen by the cutscene's scene number and frame.

`movie/cutscene_update_tyhrranosis.c`:

- `cutscene_update_tyhrranosis`: Per-frame update of Tyhrranosis cutscenes: sets up color pulses and draw callbacks
  for the scene's mobys by class, then runs the timed effects (smoke, shots, fire, gas clouds) of the current scene
  and frame.

### Ui

`ui/menu_1c3_refresh_rows_tyhrranosis.c`:

- `menu_1c3_refresh_rows_tyhrranosis`: Like `unlock_menu_refresh_entries_tyhrranosis` for a second table: each
  record's flag is set from one progress bit, from any of a list of bits, or from a global byte, and challenge mode
  always sets it.

`ui/menu_1c4_refresh_rows_tyhrranosis.c`:

- `menu_1c4_refresh_rows_tyhrranosis`: Refreshes a third table of the same kind: one progress bit, all of a list of
  bits, a global byte or always set, with `unlock_state_rows_force_all_holostar_clank` overriding the tests.

`ui/radar_create.c`:

- `radar_create`: Creates the radar's three GUI elements in the bottom-right corner, at (0.865, 0.84) of the screen
  and scaled 1.75, and groups them in one container held in GUI slot 0x15.

`ui/radar_l09_draw.c`:

- `radar_l09_draw`: Draws the radar: the dial, then a blip for the moby in pvar +0x68 (unless the hero is in state
  0x31), one for each live moby of the group in pvar +0x04, and the fixed marker when its flag is set.

`ui/radar_l09_draw_blip.c`:

- `radar_l09_draw_blip`: Draws one radar blip for a moby.
- `radar_draw_marker`: Draws the radar blip of a fixed world point (`radar_marker_position_tyhrranosis`), placed
  like a moby's blip.

`ui/radar_release.c`:

- `radar_release`: Frees GUI slot 0x15, which holds the radar's elements.
- `radar_queue_draw`: Queues the radar drawing (`radar_l09_draw`) for this frame, if the interface of class 0x1ADD
  allows it for the linked moby and neither the game mode nor the flags it tests block it.

`ui/unlock_menu_refresh_entries_tyhrranosis.c`:

- `unlock_menu_refresh_entries_tyhrranosis`: Refreshes the flag of every record in a table (ended by a zero first
  word) from the progress bits: by mode, one bit, all of a list of bits, or a fixed condition.

### Vehicles

`vehicles/ship_set_pose_tyhrranosis.c`:

- `ship_set_pose_tyhrranosis`: Moves the moby held in D_0016C580 to a position and yaw, rebuilds its matrix and
  bounds, and stores the three extra values and the position in that record.

### Weapons

`weapons/homing_l09_shot_update.c`:

- `homing_l09_shot_spawn`: Spawns a shot (class 0x1C0C) at position with the given velocity, owner, target moby and
  damage. homing and strong_homing pick mode 1 or 2; no_turn stops a mode 0 shot from steering.
- `homing_shot_trail`: Emits one jet puff behind a shot, drifting backwards at about the shot's speed with a little
  random sideways motion.

`weapons/spawn_fire_burst.c`:

- `spawn_fire_burst`: Fire burst at a point: throws debris, half the time adds an explosion of the given size, then
  spawns count pairs of spinning fire sprites in orange and red.
- `moby_spawn_fire_bursts`: Spawns two fire bursts around a random center that lies height above the moby, with the
  given spreads and particle size; plays the moby's sound 1 unless it is in state 4.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 505, 511 | `crate_update` | 461, 23, 1, 26, 44 |
| 7768 | `breakable_l09_debris_update` | 111 |
| 7031 | `func_L01_00329E70` | 81 |
| 5861 | `tyhrranoid_three_eyed_update` | 78 |
| 5821 | `tyhrranoid_one_eyed_update` | 75 |
| 6306 | `mecha_tyhrranoid_update` | 33 |
| 6317 | `tyhrranoid_saucer_update` | 20 |
| 3171 | `bank_reward_trigger` | 19 |
| 7303 | `rail_group_update` | 16 |
| 6886 | `galactic_ranger_update` | 12 |
| 7032 | `actor_script_update` | 12 |
| 6465 | `item_machine_update` | 11 |
| 2000 | `func_L01_0033D390` | 10 |
| 6775 | `force_field_update` | 9 |
| 6576 | `layered_water_update_l02` | 8 |
| 13 | `bolt_coin_update` | 7 |
| 3546 | `area_switch_update` | 7 |
| 6626 | `challenge_terminal_update` | 5 |
| 11 | `vendor_update` | 4 |
| 805 | `checkpoint_moby_update` | 4 |
| 3950 | `cutscene_trigger_update` | 4 |
| 6800 | `func_L01_003BC530` | 4 |
| 6476 | `rider_carrier_update` | 3 |
| 1134 | `titanium_bolt_update` | 2 |
| 2871 | `water_surface_update` | 2 |
| 3305 | `scenery_color_pulse_update` | 2 |
| 6431 | `func_L01_003A9928` | 2 |
| 6432 | `func_L01_003A9938` | 2 |
| 6746 | `func_L01_003B84E8` | 2 |
| 8027 | `camera_steer_zone_update` | 2 |
| 803 | `linked_hidden_object_update` | 1 |
| 3793 | `item_machine_init_if_new` | 1 |
| 5745 | `moving_platform_update` | 1 |
| 6433 | `func_L01_003A9948` | 1 |
| 6435 | `func_L01_003A9958` | 1 |
| 6437 | `func_L01_003A9968` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6679 | `hover_vehicle_update` | 1 |
| 6747 | `death_fade_update` | 1 |
| 6877 | `transport_flight_update` | 1 |
| 6951 | `func_L01_003D4C00` | 1 |
| 7046 | `ride_update` | 1 |
| 7509 | `phoenix_collectible_b8_update` | 1 |
| 7549 | `func_L01_005195E0` | 1 |

87 more placed mobys have a class without an update function: scenery and marks for the code.
