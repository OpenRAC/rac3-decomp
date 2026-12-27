# Annihilation Nation (level 7)

The arena show. Terminals start the challenges, the hero fights waves of gladiators, the obstacle courses and the
arena bosses, and announcers comment on it. Much of the code runs the arena: groups of enemies, targets, traps, doors
and rewards.

Missions, by their texts on the disc **(data)**:

- Return to Annihilation Nation

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/07_annihilation_nation/` (105 files: animation 1, audio 1, camera 1, effects 3, enemies 9, gameplay 46, hero 1, math 3, moby 5, movie 2, particles 1, render 5, ui 5, vehicles 11, weapons 11).
The pvars of its classes are in [`include/pvars/annihilation_nation.h`](../../../include/pvars/annihilation_nation.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2750 | `cone_wave_update` | by code | Update of the cone-shaped wave attack (class 0xABE): ages it, damages what it reaches and queues its draw callback. |
| 3734 | `arena_spectator_update` | 40 | Update of what is probably an arena spectator. |
| 5993 | `twin_blade_enemy_update` | 9 | Update of an arena enemy with two blades (class 0x1769, or 0x1D8B in some modes): initializes it, handles damage, then runs one frame of its current state: entering the arena, approaching the hero, melee swings (13-16), a thrown shot (17), evasive hops (18-20), taunts and holding back while it has no attack token. |
| 6228 | `agent_of_doom_update` | by code | Update of a deployed helper robot, probably an Agent of Doom: it follows the hero, wanders near him when close, jumps or drops to reach goals, chases any enemy it has found and blows up on reaching it or when its lifetime timer runs out. |
| 6358 | `sound_stream_queue_update` | 1 | Update of the voice-line queue controller: counts down the queued lines' lifetimes and, when the audio stream is free, starts the oldest one still alive, skipping a repeat of the last line in its group. |
| 6494 | `green_gladiator_update` | 8 | Update of the Green Gladiator (and its base class): initializes it, handles damage, then runs one frame of its state: entering, approaching, strafing round the target, either of two attacks, and keeping back while it has no attack token. |
| 6526 | `fire_hazard_update` | 49 | Update of an arena fire hazard: once triggered it cycles through a smoking warning, a burst of flames that damages what stands in it, and a cool-down. |
| 6527 | `triggered_hazard_update` | 50 | Update of a triggered arena object: it waits for its controller's trigger, initializes itself to state 1 and moves to state 2 once it has a key. |
| 6528 | `whip_update` | by code | Update of a whip-like rope moby: in state 3 eases its end point to the target it was given, blends between shape presets, simulates the rope, queues its drawing and runs a hit check when one was requested. |
| 6530 | `arena_sliding_block_update` | 32 | Update of an arena obstacle that slides along its local y axis on a timed schedule while its controller enables it: it sinks 8.5 units, waits, rises back with a cosine ease and waits again, with per-pattern delays kept in pvars. |
| 6589 | `arena_beam_enemy_update` | 10 | Update of the arena's beam-firing enemy. |
| 6590 | `arena_trail_enemy_update` | 4 | Update of the arena's trail-swinging melee enemy. |
| 6610 | `arena_hover_enemy_update` | 24 | Update of the arena's hovering enemy. |
| 6611 | `arena_turret_update` | 1 | Update of a turret, probably a gun turret: when its target is valid it spins up, fires every sixth frame while tracking the target, then spins down and waits before it can spin up again. |
| 6616 | `arena_controller_update` | 1 | Update of the Annihilation Nation challenge controller. |
| 6618 | `beam_turret_update` | 11 | State machine of a turret that wakes when the hero comes near, turns towards him (at most 45 degrees either side of its home yaw), charges for 50 frames and fires a beam, then recovers. |
| 6631 | `enemy_l07_spawner_update` | 6 | State machine of an enemy spawner: state 3 releases the enemies, state 4 swings the lid open, state 2 waits until the opening is clear, state 5 closes the lid and state 6 damages anything still inside before going back to rest (state 1). |
| 6643 | `beam_shot_update` | by code | Updates a beam shot (class 0x19F3). |
| 6678 | `extending_platform_update` | 9 | Updates a trigger-driven mechanism: state 1 waits for the hero to enter its cuboid, state 2 extends it, state 3 holds it open and state 4 retracts it. |
| 6680 | `wheeled_boss_update` | 1 | Main update of a wheeled boss. |
| 6684 | `jumping_boss_update` | 1 | Main update of a jumping boss. |
| 6687 | `arena_boss_update` | 1 | Per-frame update of a large arena enemy with a three-phase health bar, probably a boss: runs setup and damage handling, then its state machine of attacks, leaps and death. |
| 6730 | `hideable_prop_update` | 168 | Update of a simple prop: state 0 sets up its visibility and collision and enters state 1; state 2 stops its sounds, hides it and removes its collision. |
| 6744 | `camera_volume_trigger_update` | 2 | Update of a camera volume trigger: adds a camera volume while the hero is inside its cuboid (and, if a group is set, while that group has mobys left), and removes it otherwise. |
| 6756 | `fx_flash_update` | by code | Update of a short-lived effect moby: fades its color, scales it and optionally stretches its height over its lifetime, fades it out at the end and removes it when the timer runs out. |
| 6758 | `collapsing_platform_update` | 48 | Update of a collapsing platform: once placed, it waits for the hero to stand on it, shakes for a set time, then falls and returns to its original place. |
| 6763 | `arena_l07_controller_update` | 1 | Update of the arena challenge controller: waits for a fade to finish before starting the challenge, then tracks which cuboids the hero is in, runs the announcer, shows help messages and resets the challenge when the hero enters cuboid 7 or 15 of the announcer's list, probably the finish. |
| 6789 | `arena_l07_hover_enemy_update` | 123 | Per-frame update of the hovering arena enemy (class 0x19D2 and its variants): setup, damage, then states for spawning, following paths, approaching, winding up an attack and exploding on death. |
| 6811 | `arena_blade_enemy_update` | 14 | Per-frame update of the bladed arena enemy (class 0x19BE and its variants): setup and damage, then states for spawning, following paths, waiting, closing in, swinging its blades and attack runs. |
| 6815 | `arena_homing_shot_update` | by code | Update of the head of a homing shot chain: state 1 turns toward the target before launch; state 2 flies forward, homes, damages what it touches and is removed after a time or far from its owner. |
| 6863 | `floor_switch_update` | 3 | Update of a floor switch that the hero stands on: standing on it sinks it and changes its color, then it plays a sound and sets bit 0x04 of byte 0xBE in up to two linked mobys. |
| 6865 | `arena_terminal_update` | 1 | Update of the arena challenge terminal, which runs the whole challenge cycle: waiting for the hero, opening the menu, watching the running challenge, showing the result and fading back to the menu or out of the arena. |
| 6875 | `laser_bot_update` | 34 | Update of a walking laser robot. |
| 6927 | `group_gate_update` | 2 | Update of a controller that enables its group of mobys until both of its two linked mobys pass `turret_is_idle`, then disables the group, and switches back if that stops holding. |
| 6966 | `blade_bot_update` | 25 | Update of a bladed fighting robot. |
| 7204 | `moby_turn_motion_update` | by code | Update of a moby that feeds the change in its rotation to `moby_record_motion`, probably so that part of it sways as it turns. |
| 7220 | `pulsing_moby_update` | 40 | Update of a hidden moby that pulses in color; initializes it on the first frame. |
| 7297 | `mortar_shell_update` | by code | Update for a lobbed mortar shell. |
| 7313 | `petal_lift_update` | 1 | Update for a five-segment mechanism that opens and then raises a linked moby. vars->stage is the requested position (1, 2 or 3); states 4 to 7 move progress between the positions 0, 1 and 2. |
| 7364 | `shock_trap_update` | 8 | Update for a flipping electric floor trap. |
| 7394 | `breakable_l07_update` | 5 | Update for a destructible object. |
| 7414 | `enemy_hatch_update` | 1 | Update for a hatch with two sliding doors that sends out enemies. pvars+0x2C is how far the doors are open and pvars+0x28 how far the platform has travelled; states 1 to 7 open, deliver, wait and close. |
| 7487 | `rope_update` | by code | Update for a simulated eight-point rope (whip or tentacle) hanging from a moby's joint. |
| 7500 | `spinning_trap_update` | 8 | Update for a spinning version of the flip-over floor trap. |
| 7531 | `selector_wheel_update` | 5 | Update for a selector wheel, probably part of a puzzle or game. |
| 7718 | `hover_drone_update` | 12 | Update for a hovering drone. |
| 7788 | `moby_bob_update` | 7 | Bobs a moby up and down by up to 0.2 on a sine wave with a random phase and rate. |
| 7796 | `swivel_lamp_update` | 17 | Update for a swiveling lamp or sensor head. |

## How the parts work

### Animation

`animation/joint_effect_spawn.c`:

- `joint_effect_spawn`: Spawns an effect particle attached to a joint of owner, optionally offset along one joint
  axis. size, color, opacity, lifetime and fade come from the arguments.

### Audio

`audio/sound_stream_queue_update.c`:

- `sound_stream_queue_add`: Adds a line to the 8-entry voice queue with its moby, positional flag and lifetime in
  frames.
- `sound_stream_line_group`: Returns the group (0-3) that a voice line number belongs to, or -1 for 98 and above.
- `sound_stream_queue_clear`: Drops every queued voice line, returns the controller to state 1 and tells both stream
  channels to stop unless they are already stopping.
- `sound_stream_queue_idle_frames`: Returns the controller's counter of frames with a free stream when it is in
  state 1 with an empty queue, else 0.

### Camera

`camera/arena_camera_bearing.c`:

- `arena_camera_bearing`: Returns the heading from the arena controller to where the camera's view leaves a circle
  of radius 40 around it, or to the hero if the view does not cross the circle.
- `arena_first_spawner_pick`: Picks where a wave starts spawning: the spawner (0 to 5) facing the camera's view and
  the direction (1 or -1) to go next, after removing from sixteen sectors those listed as having no spawner.
- `arena_wave_type_group`: Returns 1 for enemy type 6, which is counted apart from the others when a wave is split.
- `arena_group_attack_order_next`: Returns the enemy's place in the attack order: -1 in token states 2 and 3 or when
  its group has no limit, its existing place if it has one, else one more than the highest among its class's token
  holders.

### Effects

`effects/arena_trail_enemy_init.c`:

- `arena_trail_enemy_init`: Initializes the trail enemy: scales health and damage by the arena mode (changing class
  in modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks, then resets it.
- `arena_trail_enemy_common`: Per-frame upkeep of the trail enemy: handles hits and explodes it when its health is
  gone, turns the torso towards the target, rolls the lower joint, turns the head to watch its look target and applies
  contact damage.

`effects/arena_trail_enemy_reset.c`:

- `arena_trail_enemy_reset`: Reset callback of the trail enemy: clears its wheel angle and turning flag, resets the
  shared enemy data and returns it to state 1.
- `arena_trail_enemy_activate`: Activate callback of the trail enemy: sets its scale to three quarters of its
  class's, switches it on and puts it in state 2.
- `arena_trail_enemy_set_state`: Puts the trail enemy into a state: picks its animation and walking speed.
- `arena_trail_enemy_approach`: Walks the trail enemy towards the point the given radius from its target at its
  assigned bearing, steering round obstacles (refreshed every eighth frame), and turns it to face the way it moves or
  the reverse, whichever keeps it towards the target.
- `arena_trail_enemy_trail_hit`: Applies damage around each trailing point of the trail enemy and notes in pvars
  +0x566 when the hero is among those hit.
- `arena_trail_enemy_clear_trails`: Empties both of the trail enemy's point trails by zeroing their point counts and
  start indices in pvars.
- `arena_trail_enemy_record_trails`: Appends the current position of each trailing point to its ring of 10 trail
  points, dropping the oldest when the ring is full.
- `arena_trail_enemy_draw_trails`: Draw callback that draws the ribbon for each of the trail enemy's active trails.
- `trail_ribbon_draw`: Draws a camera-facing ribbon about one unit wide through a ring buffer of points, beginning
  at index start, with its color blended along its length.

`effects/fx_flash_update.c`:

- `fx_flash_spawn`: Spawns a class 0x1A64 effect moby at pos that lives delay + duration frames and fades out over
  the last duration frames, going from color from to color to.
- `collapsing_platform_place`: Places a free platform at a position for a challenge, saving where it was;
  shake_frames is how long it shakes before falling and key selects the controller's cuboid flag.
- `collapsing_platform_return`: If the platform is in use, puts it back where it was, frees it and returns it to
  state 0.
- `arena_l07_challenge_start`: Starts a challenge: passes its index to two moby groups and to every object class
  that takes part, clears the controller's counters, sets the hero to full health and enters state 2.
- `arena_challenge_reset`: Ends the challenge: resets every object that takes part, stops the controller's sounds
  and returns it to state 0.

### Enemies

`enemies/arena_blade_enemy_draw_trails.c`:

- `arena_blade_enemy_draw_trails`: Draw callback: draws the trail of each active blade.
- `fx_point_trail_draw`: Draws a ribbon through a ring buffer of points, oldest at start, turned to face the camera
  (flat for animation 7), with color and texture coordinate running along its length.

`enemies/arena_boss_joint_jets_angled.c`:

- `arena_boss_joint_jets_angled`: Sprays three jet particles from a joint of the moby: the direction is the reverse
  of the joint's third axis, turned by angle about its second axis, and the particles start offset units along it.
- `arena_boss_init`: One-time setup of the boss: fills in the tuning values and walker speeds in its pvars, stores
  the reset and start callbacks and resets it.
- `arena_boss_take_damage`: Handles the boss's damage each frame: applies hits, moves to the next phase when health
  falls below 65% and then 30%, enters the death state at zero, updates the health display and probably the camera
  focus.
- `arena_boss_reset`: Resets the boss: removes its attached effect moby, clears the camera's pointer to it and puts
  it back in state 1.
- `arena_boss_start`: Starts the boss: scales its health by the hero's maximum health (fixed at 1000 in challenge
  mode), picks its tint, spawns the attached effect moby and enters state 2.
- `arena_boss_set_state`: Starts the animation that goes with the new state, if it is not already playing, and sets
  the boss's state.
- `arena_boss_drive_joints`: Clamps the angle at pvars +0x218 to 80 degrees either way, then drives the joint layer
  that follows it.
- `arena_boss_face_target`: Turns the boss's yaw toward a point: the position in its controller row, the target or
  its home point, chosen by the flags at pvars +0x298 and whether it is moving.
- `arena_boss_run_travel_callback`: Calls fn if it is set; the first argument is not used.
- `arena_boss_return_and_attack`: Sends the boss into its next attack (state 8, or 9 after the first phase).
- `arena_boss_update_leap_destination`: Travel callback: recomputes the leap destination 7 units from home toward
  the boss and adds the change in distance to the stored total.
- `arena_boss_leap_around_target`: Leaps to a point 20 units from the target, on the side given by the angle from
  home to the target snapped to 45 degrees; state 6 follows.
- `arena_boss_leap_to_cuboid`: Leaps to the position of the cuboid whose index is at pvars +0x284; state 14 follows.
- `arena_boss_leap_near_target`: Leaps to a point 20 units from the target on the boss's side of it, at the target's
  height; state 5 follows.
- `arena_boss_flame_burst`: Throws a burst of 120 flame particles in random directions from above the moby.
- `arena_boss_jets`: Sprays the jet particles from joints 2 and 3.
- `arena_boss_joint_jets`: Sprays three jet particles from a joint of the moby, back along the joint's third axis
  tilted by 45 degrees.

`enemies/arena_enemy_161e_is_inactive.c`:

- `arena_enemy_161e_is_inactive`: Returns whether the moby is in state 7.

`enemies/enemy_group_kill.c`:

- `enemy_group_kill`: Kills an arena enemy with moby_killed (no hit flags, up to 3 bolt coins), then runs the
  removal callback in its group block.
- `arena_enemies_alive`: Returns 1 while any arena enemy is still alive.
- `arena_reset`: Resets the arena: removes its enemies, resets the spawners and obstacles and clears the two
  tracked-moby slots.
- `arena_tracked_mobys_clear`: Clears the two tracked-moby slots at `arena_tracked_mobys` and their count in pvars.
- `arena_enemies_remove_all`: Removes every arena enemy: each enemy group, then the three lone enemies in moby state
  2 or higher.
- `arena_enemy_group_remove`: Runs the removal callback of every member, in moby state 2 or higher, of the
  controller's enemy group i.
- `arena_spawners_reset`: Runs the reset callback of all seven enemy spawners.
- `arena_wave_spawn`: Splits the round's enemy counts (seven types) over idle spawners, using a quarter of the
  larger total (rounded up) per spawner.
- `arena_boss_spawn`: If the round's record has a boss, flags the first of the three kinds in the seventh spawner
  and starts it.
- `arena_spawners_busy`: Returns 1 while any of the seven spawners is busy (not in moby state 1).
- `arena_first_six_spawners_busy`: Returns 1 if any of the first six spawners is not in moby state 1.

`enemies/jumping_boss_aim_joints.c`:

- `jumping_boss_aim_joints`: Pitches two joint layers so the boss aims from joint pvars[0x31D]+2 at its home point.
- `jumping_boss_update_joint_layers`: Updates the joint layers at pvars+0x1B0 and +0x230 (joints 0 and 1).
- `jumping_boss_face`: Turns the boss towards either the tracked target or its home point, picked by bit 0 of
  pvars+0x323 while pvars+0x148 is positive and bit 1 otherwise.
- `jumping_boss_leap_around`: Picks a leap destination 20 units from the target, turned 80 to 160 degrees from the
  current side towards home and snapped to 45-degree steps, then starts the leap (state 19).
- `jumping_boss_leap_to_point`: Leaps to the level point given by the index at pvars+0x30C (probably a cuboid), with
  state 22 to follow.
- `jumping_boss_leap_back`: Leaps to a point 20 units from the target on the side the boss is now, made solid again,
  with state 11 to follow.
- `jumping_boss_start_attack`: Starts attack_set (0 or 1): switching sets restarts the counters, and the set's first
  state is used right after a switch or one time in four, its second state otherwise.
- `jumping_boss_should_switch`: In the first stage, returns 1 when the boss should break off: after four attacks,
  when triggered, or (unless ignore_damage) after losing more than 10 percent health since the set began.
- `jumping_boss_lead_yaw`: Returns the yaw from the moby to point, offset by up to 10 degrees, more the closer it is
  (nothing is left of the offset much past 50 units).
- `jumping_boss_fire_beam`: Fires a beam shot from joint shot+2 towards a point below home (lower the further the
  moby has to turn to face it), lifts the pitch while the timer at pvars+0x31A runs, and flashes four effects at the
  joint.
- `jumping_boss_throw`: For each set bit of mask, throws a projectile from joint bit+6 (the last three in the
  opposite direction); some are randomly flagged as variants.
- `jumping_boss_strike`: Melee hit: applies damage spheres at joints 1, 12 and 13, pushing along the moby's axis and
  upwards.
- `jumping_boss_thrusters`: Emits the three thruster jets, at joints 14, 15 and 16.

`enemies/jumping_boss_set_state.c`:

- `jumping_boss_set_state`: Moves the jumping boss to a new state, starting that state's animation.

`enemies/twin_blade_enemy_update.c`:

- `twin_blade_enemy_init`: Sets up the two-bladed enemy's pvars: scales health and the three attack damages by the
  arena mode's multiplier, switches to class 0x1D8B in modes 1 and 3, sets movement limits and the spawn and reset
  callbacks, then resets it.
- `twin_blade_enemy_upkeep`: Per-frame upkeep of the two-bladed enemy: takes hits and reports lost health to its
  group controller, dies if flagged, advances the blade texture scroll, queues the blade draw callback, aims a body
  joint at its target and damages whatever touches its body.
- `twin_blade_enemy_spawn`: Spawn callback of the two-bladed enemy: resets the common enemy fields and puts it in
  state 1.
- `twin_blade_enemy_activate`: Activation callback of the two-bladed enemy: restores its class scale, wakes the
  common enemy fields and puts it in state 2.
- `twin_blade_enemy_set_state`: Puts the two-bladed enemy into a state: sets the walker's speed limits and starts
  the animation that goes with it, then records the state.
- `twin_blade_enemy_close_in`: Closes in for the chosen attack: if already just inside its maximum range, stops
  (state 8) and faces the target, otherwise walks towards a point at that range.
- `twin_blade_enemy_walk_to_range`: Walks the enemy towards the point at the given distance from its target, on its
  assigned bearing; every eighth frame it recalculates the weave around others in its group.
- `twin_blade_enemy_approach`: Approach state: keeps closing in and, once facing the target within 45 degrees and
  inside the attack's range with its turn to attack, starts the swing (at once when the leeway is positive, via state
  12 otherwise).
- `twin_blade_enemy_hop`: During the given animation and frame window, moves the enemy along one of its own axes
  (forwards or sideways, sign gives the direction) through a hop that rises to the given height at the peak frame.
- `twin_blade_enemy_pick_approach`: Picks how to move into the chosen attack from how far beyond its maximum range
  the target is: state 8 under 4 units, 9 under 8, otherwise 10.
- `twin_blade_enemy_choose_attack`: Picks one of the four melee attacks at random among those whose minimum range
  the target is beyond; when the flag is set it must also differ from the current one and be within maximum range.
- `twin_blade_enemy_try_hop`: Tries the three evasive hops (two sideways, one backwards) in random order and starts
  the first whose landing spot is clear.
- `twin_blade_enemy_taunt`: Starts one of two taunts at random (state 21 or 22).
- `twin_blade_enemy_end_swing`: Handles the end of a swing: at the given animation frame it counts the attack and
  picks what follows: another attack in a combo, a hop, a retreat when it has lost its attack token, or a new attack
  choice.
- `twin_blade_enemy_end_hop`: When a hop's animation finishes: taunts if a hit landed, otherwise returns to state 7
  (may attack) or 6.
- `twin_blade_enemy_taunt_update`: Stands still through a taunt and, when its animation ends, stops the blade trail
  and returns to state 7 (may attack) or 6.
- `twin_blade_enemy_spot_clear`: Asks the group controller whether the enemy can reach a point offset along the
  selected axis by direction times scale times 2.2.
- `twin_blade_enemy_swing_hit_a`: Damages around joints 4 and 5 for the first swing and counts a hit if the hero was
  among those caught.
- `twin_blade_enemy_swing_hit_b`: Damages around joints 8, 7 and 6 for the second swing and counts a hit if the hero
  was among those caught.
- `twin_blade_enemy_blade_hit`: Blade hit test for a swing: traces damaging lines along the blade and, while a trail
  is recorded, along points swept from the previous blade position, counting a hit when the hero is struck.
- `hero_in_hit_list`: Returns 1 if the hero's body moby is among the first n mobys in the last damage hit list, else
  0.
- `twin_blade_target_distance_00353D60`: Returns the horizontal distance from the moby to its target.
- `twin_blade_enemy_trail_reset`: Empties the blade trail's history.
- `twin_blade_enemy_trail_push`: Appends a blade base and tip to the trail's 10-entry ring, dropping the oldest when
  full.
- `twin_blade_enemy_draw_blades`: Draw callback: draws both blades as two layered beams and, while swinging, records
  the first blade in the trail and draws the trail.
- `twin_blade_enemy_draw_trail`: Draws the blade trail as a textured strip from two point rings (bases and tips),
  with color and texture coordinate running by distance along the trail.

`enemies/wheeled_boss_exhaust.c`:

- `wheeled_boss_exhaust`: Emits exhaust flames from joints 14 and 15, two particles each, blown backwards along the
  moby's axis.
- `jumping_boss_init`: One-time setup of the jumping boss: fills its movement and turning parameters, saves the base
  health values, registers the spawn and reset callbacks and resets it.
- `jumping_boss_update_common`: Handles damage and per-frame upkeep for the jumping boss: health and the two stage
  changes at 66 and 33 percent, death, the camera+0x144 slot, the health gauge, target search and nearby ground probe.
- `jumping_boss_reset`: Reset callback: clears the tint, releases the camera+0x144 slot and goes to state 1.
- `jumping_boss_start`: Spawn callback: scales health by challenge mode or by the player's level (probably maximum
  health), clears the fight's progress and starts in state 2.

`enemies/wheeled_boss_fire.c`:

- `wheeled_boss_fire`: Fires one shot from joint 13 along the moby's rotation plus the aim angles at pvars+0x610.
- `wheeled_boss_choose_attack`: Chooses the next attack from the phase byte and the count of attacks made at
  pvars+0x668: a volley (state 9), or a wait leading to the arm sweep (state 6 or 7) with a random timer.
- `wheeled_boss_spin_wheels`: Spins the six wheels: turns each wheel's rotation layer by the distance it moved since
  its old position in ref divided by its radius, with a share of sideways movement, and stores the new wheel
  positions.
- `wheeled_boss_save_wheel_positions`: Stores the positions of joints 0 to 5, the wheels, at pvars+0x330.
- `wheeled_boss_update_pose`: Poses the boss's joint layers: turns the upper body towards the point at pvars+0x80
  (limited to 60 degrees, swaying during the sweep), updates the arm layers and spins one part continuously.
- `math_soft_clamp`: Fold x into [lo, hi]: relative position, absolute value, 0.4/0.5 wrap, sign back.
- `wheeled_boss_arm_muzzle_flames`: Emits two flame particles from the end of arm side (joint side*3+8), shooting
  out along the joint's axis (reversed for side 1).
- `wheeled_boss_flame_jets`: Runs the flame jets of both arms.
- `wheeled_boss_arm_flame`: Emits one flame jet from arm side along its joint axis, sized by amount (0 to 1); at
  full strength it adds a second, short-lived one.

### Gameplay

`gameplay/agent_of_doom_unregister.c`:

- `agent_of_doom_unregister`: Removes the moby from the 8-slot list of deployed robots.
- `agent_of_doom_explode`: Destroys the robot: it leaves a blast (the upgraded version) or an explosion, is removed
  from the deployed list and count, and its moby is deleted.
- `agent_of_doom_find_way`: Looks for a way past an obstacle: if the line to the target is blocked, sweeps to both
  sides in 10 degree steps for a clear point at least the given distance away and stores it as the chosen waypoint;
  meanwhile it remembers the hit point farthest from the robot.
- `agent_of_doom_go_straight`: If nothing but possibly the target is in the way of the goal, makes the goal itself
  the waypoint.

`gameplay/agent_of_doom_update.c`:

- `agent_of_doom_draw_glows`: Draw callback: draws a glow at the robot's points 2 and 3, colored differently while
  it is chasing (state 5).
- `agent_of_doom_seek_enemy`: Looks for an enemy within 20 units and, unless the robot is jumping, switches it to
  chasing that enemy; also sets the animation speed and queues the glow draw callback.

`gameplay/aim_cone_target_search_annihilation.c`:

- `aim_cone_target_search_annihilation`: Auto-aim: from a point and a yaw and pitch, picks the best visible target
  moby, preferring one right beside the hero, otherwise the nearest near the aim direction.

`gameplay/arena_announce_kill_streak.c`:

- `arena_announce_kill_streak`: Queues a random announcer line from 0x43 to 0x46, for a run of quick kills.
- `arena_announce_heavy_damage`: Queues a random announcer line from 0x47 to 0x49, for heavy recent damage.
- `arena_announce_big_total`: Queues a random announcer line from 0x4A to 0x4E, for many kills or much damage since
  the last one.
- `arena_announce_hero_hurt`: Announcer reaction when the hero loses health: below an eighth or a quarter of maximum
  it may say one of the low-health lines (each once), otherwise a line that depends on the class of the moby at
  hero+0x2808.
- `arena_announce_idle`: Fills a silence: the first time one opening line, the next time two more, then half the
  time a random line from 0x62 to 0x69.
- `arena_announce_rules_repeat`: Announces the upcoming round's main rule (time limit, health drain, forced weapon
  or roulette, or per-round rules), else a general line.
- `arena_announce_rules_first_time`: Announces the upcoming round's main rule the first time a challenge is played,
  with the longer set of lines.
- `arena_announce_win`: Queues the announcer's closing line on a win: one of two particular lines a quarter of the
  time each, else a random one from 0x67 to 0x69.
- `arena_announce_weapon_change`: Announcer remark after roulette changes weapon: the line owed for running low, or
  else sometimes a one-time line about the change, certain weapons or the third weapon onwards.
- `arena_hud_create`: Creates the challenge HUD: the segment gauge, its two text elements and their strings.
- `arena_hud_text_update`: Rewrites the HUD's two strings: the round out of the total, and the time left as minutes
  and seconds (or text 0x1921 without a time limit).
- `arena_roulette_hud_update`: Shows the weapon HUD for roulette: the current weapon's icon, shots left and XP, and
  the next weapon's icon.

`gameplay/arena_announcer_track_areas.c`:

- `arena_announcer_track_areas`: Records in pvars +0xA0 which of the 16 cuboids the hero has entered for the first
  time this frame, and adds them to the seen mask.

`gameplay/arena_controller_update.c`:

- `arena_controller_init`: Initializes the challenge controller: links the enemies, obstacles and spawners in its
  groups to itself and raises their update and draw distances to 150, restores ammo left over from a weapon roulette
  round, puts back item 22's stashed ammo and enters state 1.
- `arena_challenge_rules_update`: Applies the current objective's rules each frame while a round runs (states 4 to
  7): the time limit, draining health, blinking the new rule icons, the gradual health refund, weapon roulette or a
  forced weapon, and the no-damage rule.
- `arena_camera_volume_update`: Keeps a camera volume while the controller is in state 2 or higher, with settings
  that depend on whether the round's record has either of two bosses, and frees it in earlier states.
- `arena_announcer_update`: Drives the announcer during a round: comments on kill streaks, heavy damage and many
  kills since the last comment, reacts when the hero loses health and fills long silences.
- `arena_challenge_start`: Starts a challenge: sets round 0, resets the arena, refills the hero's health, clears the
  kill and damage counters, keeps only the record of which opening idle lines have been said and puts the controller
  in state 2.
- `arena_challenge_begin`: Begins play after the introduction: creates the challenge HUD, sets up round 0, requests
  and refills a forced weapon (or shuffles the weapon order for roulette and per-round rules), plays the opening
  sounds and enters state 4.
- `arena_challenge_intro`: Set up while the screen is faded: teleports the hero to the challenge's starting cuboid
  and announces the rules.
- `arena_round_setup`: Advances to the next round.
- `arena_challenge_end`: Ends the challenge: unlocks the weapon, restores item 22's stashed ammo, sets
  `font_colour_codes_enabled_level` and puts the controller in state 8.
- `arena_challenge_cleanup`: Cleans up after a challenge: restores roulette ammo, stops the arena's class sounds,
  removes weapon devices and leftover attack mobys and resets the arena.
- `enemy_group_token_take`: Tries to give a member an attack token from its group's count (-1 is unlimited).
- `arena_group_token_give_back`: Takes back a member's attack token, returning it to the group's count if it held
  one, and clears its token state.
- `arena_enemy_targeting_update`: Per-frame targeting of an arena enemy: updates infection and, from moby state 5
  on, puts it on the enemy roster and retargets it, with token state 3 and another team while infected.
- `arena_share_all_group_tokens`: Shares out attack tokens for enemy groups 0, 1, 2 and 5.
- `arena_group_share_tokens`: Hands attack tokens of one enemy group to the member nearest the hero that is in moby
  state 6 or higher, taking the token from the farthest holder when none is free.

`gameplay/arena_enemy_161e_revive.c`:

- `arena_enemy_161e_revive`: If byte arg1 of the flags at pvars+0x280 is set, brings the moby back: shows it,
  restores its collision, returns it to animation 0 and puts it in state 1.

`gameplay/arena_entry_hints.c`:

- `arena_challenge_can_continue`: Returns 1 for every challenge except the first, for which it returns the byte
  `vidcomic_issue_3_available`[0]; the result screen uses it to decide whether it may move on.
- `arena_entry_hints`: While the terminal is idle, shows a help message and queues a voice line once each, when the
  hero enters the terminal's cuboid and the progress conditions hold.

`gameplay/arena_group_attack_order_release.c`:

- `arena_group_attack_order_release`: Removes an enemy from the attack order, moving every later token holder of its
  class and group up one place.

`gameplay/arena_group_may_attack.c`:

- `arena_group_may_attack`: Returns whether an enemy may attack now: always if its group has no limit or in token
  states 2 and 3, else only if its place in the attack order is below the limit.
- `arena_enemy_deactivate`: Takes a pooled arena enemy out of play ready for reuse: refills its health, clears its
  target data, collision and sounds, hides it and gives up its attack order place and token.
- `arena_enemy_activate`: Brings a pooled arena enemy into play: clears its hit flags, restores its class collision,
  clears the hiding mode flags and zeroes its angles.
- `arena_challenge_result`: Returns the challenge result byte from the controller's pvars: 4 while running, 0 won,
  otherwise why it failed.
- `arena_challenge_rule_icons`: Gives the three rule icons of a challenge (0 for an empty one); all three are 0xEC5B
  when the rules differ by round.

`gameplay/arena_item_machines_init.c`:

- `arena_item_machines_init`: Initializes the arena's eight item machines.

`gameplay/arena_items_dispense.c`:

- `arena_items_dispense`: Asks the item machines for items at the start of a round, if the round's record says so:
  only the half matching the round's parity, spread to make up eight items.
- `arena_item_machines_set_status`: Calls `two_part_target_break` with the given item status on each of the eight
  item machines.
- `arena_obstacles_reset`: Runs the reset callback of every obstacle in the three obstacle groups.
- `arena_obstacles_set_for_round`: Sets the wanted state of the three obstacle groups from the layout in the round's
  record.
- `arena_obstacles_unsettled`: Returns 1 while any obstacle has not yet reached the state its block asks for.
- `arena_roulette_ammo_save`: Saves the ammo of the 16 roulette weapons, fills each to its maximum and notes in
  pvars that ammo is saved.
- `arena_roulette_ammo_restore`: Puts back the ammo saved for the 16 roulette weapons, if any is saved.
- `arena_roulette_order_reset`: Resets the roulette weapon order to 0 to 15.
- `arena_roulette_next_weapon`: Advances weapon roulette: the upcoming weapon becomes the current one and the next
  owned weapon in the shuffled order is picked, reshuffling at the end.
- `arena_obstacles_collision_on`: Gives every active obstacle (moby state not 1) its class collision, so line tests
  can hit it.
- `arena_obstacles_collision_off`: Removes the collision from every obstacle.

`gameplay/arena_l07_announcer_update.c`:

- `arena_l07_announcer_update`: Picks announcer lines for the controller: on losing health, after five counted
  enemies, on reaching a new area and periodically; cooldown timers keep them apart.

`gameplay/arena_prize_bolts.c`:

- `arena_prize_bolts`: Returns the bolt prize for a challenge: the base prize, cut to 33% after one win and 10%
  after more, ten times that in challenge mode, rounded to the nearest 50.

`gameplay/arena_shuffle_bytes.c`:

- `arena_shuffle_bytes`: Shuffles count bytes by swapping each with a randomly chosen one.
- `arena_challenge_seen`: Returns nonzero if the challenge's bit is set in the saved bit array, probably meaning its
  introduction has been seen.
- `arena_challenge_mark_seen`: Sets the challenge's bit in the saved bit array and re-evaluates the level
  objectives.
- `arena_challenge_weapon`: Returns the item a challenge forces you to use, or -1 if none or if its rules differ by
  round.
- `annihilation_scale_curve`: Maps a number onto a piecewise linear curve: 10 to 45 gives 0.8 to 6, 45 to 100 gives
  6 to 40, and above 100 it rises by 18 per 100 from 40.

`gameplay/arena_steer_turn.c`:

- `arena_steer_turn`: Returns the turn an enemy should apply to its heading towards a target, starting from the
  wanted turn angle.

`gameplay/arena_terminal_init.c`:

- `arena_terminal_init`: Initializes the arena terminal.
- `arena_menu_close`: Leaves the arena menu: returns the hero to idle, ends the scripted camera and puts the
  terminal back in its waiting state.
- `arena_menu_open`: Opens the arena challenge menu: fills in the labels, works out which challenges are completed
  and which are open, draws the list and freezes the hero.
- `arena_start_wave_challenge`: Starts a challenge of the first kind by calling `arena_challenge_start` on the
  terminal's second linked moby, then sets state 6. kind is not used.
- `arena_start_course_challenge`: Starts a challenge of the second kind: moves the hero to the terminal's first
  linked moby, starts it with the given variant and sets state 5.
- `arena_next_round`: Moves on from a won challenge: starts its follow-on round if the table names one, otherwise
  sets state 8 to fade out.
- `arena_start_selected_challenge`: Starts the currently selected challenge with the routine for its kind, clears
  the previous result and returns the hero to idle.
- `arena_challenge_masks`: Builds the bit masks of completed and open challenges (31 in all) and their counts.
- `arena_requirement_met`: Tells whether a challenge requirement is met: requirement 0 needs the progress byte
  `annihilation_alt_scale_flag`, any other value always passes.
- `arena_challenge_won`: Records a won challenge: grants its one-off reward or else pays the bolt prize, counts the
  win, awards a skill point and notes when all 31 are done, then shows the result screen.
- `arena_grant_reward`: Grants the one-off reward of the given type if the player does not have it yet, queuing the
  trigger to run when the terminal returns.

`gameplay/arena_wall_turn.c`:

- `arena_wall_turn`: Adjusts a turn angle near the arena wall: if the point is more than 24.8 units from the
  controller, turns further by up to a quarter circle, in proportion to the excess over 10 units, away from the side
  the moby is on.
- `arena_obstacle_turn`: Returns the turn from the target heading that takes a moby past an obstacle: whichever of
  the two tangents to the obstacle's collision circle is closer to the wanted heading.
- `arena_path_is_clear`: Returns whether a moby may go straight to a point: no obstacle blocks the line and the
  point is within 24.8 units of the controller.
- `arena_leftover_remove`: Removes the moby if it is one of classes 0xABE (cone wave), 0x19F3, 0x1A9F or 0x1C81.
- `arena_enemy_retarget`: Looks for a new target for an arena enemy when it has none, its target is gone, force is
  set, or on frames picked by the mask in its group block.
- `arena_record_damage`: Adds damage dealt to an enemy, given its health before and after, to the controller's
  totals, and counts a kill when the health after is zero or less.
- `arena_objective_get`: Returns a challenge's objective record for a round.
- `arena_weapon_exhausted`: Returns 1 once a forced weapon has been useless for a while: out of ammo for more than a
  delay, and for some weapons only after what they placed or spawned is gone.
- `arena_any_moby_of_classes`: Returns 1 if a moby above height 700 and not being removed has one of up to four
  class numbers (-1 ends the list).
- `arena_moby_collision_radius`: Returns a moby's collision radius: the radius in its collision data times its
  scale, divided by 1024.
- `arena_is_obstacle`: Returns 1 for the obstacle classes 0x1C91, 0x1CC4 and 0x1D4C.
- `arena_round_has_boss`: Returns 1 if the record of the given challenge and round has a boss.
- `enemy_group_block`: Returns the enemy group block inside an arena enemy's pvars, at an offset that depends on its
  class, or 0 for other classes.
- `arena_is_group_enemy`: Returns 1 if the moby's class is one of the arena enemy classes that have a group block.
- `arena_target_is_gone`: Returns 1 if a target is gone: a group enemy in moby state 1, or any other moby that is
  null or being removed.
- `arena_obstacle_block`: Returns the pvars block of an obstacle moby, or 0 for other classes.
- `arena_spawner_block`: Returns the pvars block of an enemy spawner (classes 0x19E7 and 0x1CF6), or 0.
- `arena_item_count`: Counts the live class 0xCDB mobys above height 750, probably the items handed out by the item
  machines.
- `arena_special_item_out`: Returns 1 if any of the eight item machines has status 1, its alternative item being the
  one out.
- `arena_track_moby`: If the next of two slots at `arena_tracked_mobys` is free, stores the moby there and clears
  its 0x270-byte buffer; then advances the count in pvars.
- `arena_enemy_group_id`: from rac4-decomp's func_005011A8, renamed, constants adapted
- `arena_lone_enemy_moby`: Returns the moby of lone enemy arg1.
- `arena_controller_target_zone`: Returns the controller's word at pvars+0x78, which enemies pass to their target
  search, or -1 while it is in state 8.
- `arena_call_moby_callback`: Calls the callback with the moby, if both are non-null.
- `arena_pick_weighted`: Picks an index in [start, start + count) by weight: returns the first whose running total
  of p exceeds limit, or -1.
- `arena_group_spread_angle`: Sets the angle an enemy should take around its target, in its group block.

`gameplay/blade_bot_attack_update.c`:

- `blade_bot_attack_update`: Keeps facing the target during an attack and, when the animation ends, chains another
  attack, leaps away or returns to choosing.

`gameplay/blade_bot_can_engage.c`:

- `blade_bot_can_engage`: Returns 1 if the robot may engage: its walker flag at 0x144 is 1 and the optional mobys or
  groups it waits for allow it.
- `byte_lerp`: Returns the byte value b moved toward a by the fraction `blade_bot_trail_color_blend`.

`gameplay/blade_bot_close_in.c`:

- `blade_bot_close_in`: Circles toward the target and, once within the chosen attack's range, joins the group's
  queue and attacks when first.

`gameplay/blade_bot_dodge_end.c`:

- `blade_bot_dodge_end`: When a leaping move's animation ends, taunts if a hit was landed, otherwise returns to
  state 6.
- `blade_bot_taunt_end`: When the animation ends, turns the blade trail off and returns to state 6.

`gameplay/blade_bot_hit_blade.c`:

- `blade_bot_hit_blade`: Damages along the blade, including points swept since the last trail sample, and counts a
  hit when the hero is struck.

`gameplay/blade_bot_hit_joints_low.c`:

- `blade_bot_hit_joints_low`: Applies the damage spheres at joints 4 and 5 and counts a hit if either reaches the
  hero.
- `blade_bot_hit_joints_high`: Applies the damage spheres at joints 8, 7 and 6 and counts a hit if one reaches the
  hero.

`gameplay/blade_bot_start_approach.c`:

- `blade_bot_start_approach`: Picks how to approach for the chosen attack from how far beyond its maximum range the
  target is: walk, run or charge.
- `blade_bot_pick_attack`: Picks a random attack (0 to 4) whose minimum range the target is beyond.

`gameplay/blade_bot_start_taunt.c`:

- `blade_bot_start_taunt`: Starts one of states 21 or 22 at random, probably a taunt after a hit.

`gameplay/blade_bot_try_dodge.c`:

- `blade_bot_try_dodge`: Tries the three leaping moves in random order and starts the first one that
  `debris_mode4_step` accepts.

`gameplay/blade_bot_update.c`:

- `blade_bot_init`: Initializes the bladed robot: sets its class, scales health and damage by the arena mode, fills
  in the walker tuning and resets it.
- `blade_bot_respawn`: Respawns the bladed robot at its saved start position if the slot's enable byte is set.
- `blade_bot_deactivate`: Resets the bladed robot's combat fields and puts it in the inactive state 25.
- `blade_bot_is_inactive`: Returns 1 if the bladed robot is inactive (state 25).
- `blade_bot_common_update`: Per-frame upkeep of the bladed robot: takes hits, explodes when health runs out,
  updates targeting, scrolls the blades and queues their drawing.

`gameplay/breakable_l07_update.c`:

- `enemy_hatch_init`: On the first frame copies this moby's placement to the linked moby, spawns the two door mobys
  (class 0x1CA1, turned opposite ways) and resets the hatch.
- `enemy_hatch_reset`: Resets the hatch: doors closed, platform home, state 1.
- `enemy_hatch_trigger`: Triggers the hatch: spawns its enemies and starts the doors opening (state 4).
- `enemy_hatch_move_doors`: Slides the two doors apart along x by up to 8 units, according to how far open the hatch
  is.
- `enemy_hatch_move_platform`: Places the linked platform from the travel value: the first unit moves it up to 15.01
  along y, the second lowers it by up to 3.
- `enemy_hatch_spawn`: Spawns what the hatch has been asked for, one enemy in the middle or two side by side,
  queuing a voice line the first time, then clears the request bytes.
- `enemy_hatch_place_member`: Places a newly taken group member at the hatch, 1.5 above it and offset sideways by 3
  times offset, and records it in the given pvars slot.
- `enemy_hatch_members_cleared`: Forgets each of the two spawned members for which `arena_target_is_gone` is true or
  that is within 22 units of the moby in pvars word 0.

`gameplay/cone_wave_update.c`:

- `cone_wave_spawn`: Spawns a cone wave (class 0xABE) for parent at pos, raised by 0.5 and heading along the given
  angle, with random jitter values for its draw effect. damage is stored for its hits.
- `cone_wave_damage`: Damages the mobys the wave's front has reached: within 42.5 degrees of its heading, from 2
  below to 0.2 above it, and beyond 95% of the current radius (speed times age).
- `cone_wave_draw`: Draw callback of the cone wave: draws a curved sheet of 5 by 10 quads at the wave's radius with
  a scrolling texture, fading with the fade timer, then three jittering lines of 28 segments along the arc.

`gameplay/count_nonzero_entries.c`:

- `count_nonzero_entries`: Returns how many of the first D_L07_001DD800 entries of D_L07_0028E440 are non-zero, as a
  byte.

`gameplay/floor_switch_update.c`:

- `floor_switch_reset`: Re-arms the floor switch: restores its height and idle color, clears bit 0x04 of the linked
  mobys and passes param to `selector_wheel_start` for each of them.

`gameplay/green_gladiator_update.c`:

- `green_gladiator_init`: Sets up the gladiator's pvars: scales health and damages by the arena mode's multiplier,
  switches to class 0x1D8C in modes 1 and 3, sets movement limits and callbacks, then resets it.
- `green_gladiator_upkeep`: Per-frame upkeep of the gladiator: takes hits, dies if flagged, keeps its held item
  attached, aims a body joint at its target and damages whatever touches its body.
- `green_gladiator_spawn`: Spawn callback: removes both attachments, restores health, resets the common enemy fields
  and enters state 1.
- `green_gladiator_activate`: Activation callback: gives the gladiator whichever of its two attachments the pvars
  allow, restores its class scale and enters state 2.
- `green_gladiator_set_state`: Puts the gladiator into a state: sets walker limits, the strafing flag, state timers
  and the animation, then records the state.
- `green_gladiator_walk_to`: Walks towards a point, or the spot at the given distance from it on the gladiator's
  bearing when the distance is not zero, weaving round others and updating its group position every eighth frame.
- `green_gladiator_strafe`: One frame of sidestepping (side 0 or 1) while turning to face the target; every eighth
  frame records how much room there is on that side.
- `green_gladiator_try_attack`: If facing the target within 45 degrees and allowed to attack, starts the attack for
  the chosen weapon.
- `green_gladiator_choose_weapon`: Chooses which attack to use: 0 without the second attachment, 1 without the held
  item, otherwise either at random.
- `green_gladiator_start_strafe`: Starts a strafe (state base + side) towards the side the target bearing suggests,
  or the other side if that one is blocked.
- `green_gladiator_set_speed`: Sets the walker's top speed and acceleration, and cuts the current velocity down to
  the new top speed.
- `green_gladiator_side_clear`: Returns whether the next step round the target to the given side (about 1.8 units of
  arc) is reachable.
- `green_gladiator_hit`: The gladiator's swing hit: traces damaging lines ahead from joint 0 and along points
  between it and the previous blade position, then adds the current blade to the trail.
- `green_gladiator_trail_reset`: Empties the gladiator's blade trail history.
- `green_gladiator_trail_push`: Appends a blade base and tip to the gladiator's 10-entry trail ring, dropping the
  oldest when full.
- `green_gladiator_draw_trail`: Draw callback that draws the gladiator's blade trail.
- `green_gladiator_draw_trail_strip`: Draws a blade trail as a textured strip from two point rings (bases and tips),
  with color and texture coordinate running by distance along it.
- `fire_hazard_deactivate`: Switches the fire hazard off: moves it back to its saved position, clears the trigger
  key and returns it to state 0.
- `fire_hazard_emit_smoke`: Puffs smoke, at random, from each of the hazard's nine points.
- `fire_hazard_glow`: With the flag set, starts the hazard's 67-frame afterglow timer; otherwise counts it down and
  sizes the nine glow sprites by what is left.

`gameplay/group_gate_update.c`:

- `group_gate_is_met`: Returns 1 if both linked mobys are set and each passes `turret_is_idle`.
- `group_gate_disable`: Disables the controller's single moby and every member of its moby group for which
  `arena_enemy_is_done` returns 0: flags them, clears byte 0x31 and drops their collision.
- `group_gate_enable`: Enables the controller's single moby and every member of its moby group for which
  `arena_enemy_is_done` returns 0: clears the hidden flags and restores collision.

`gameplay/mortar_shell_update.c`:

- `mortar_shell_spawn`: Spawns a mortar shell (class 0x1C81) for owner at pos, launched with velocity dir. kind
  holds its behavior bits and speed is the fall-back speed kept for later.
- `mortar_shell_pick_landing`: Picks the point where a mortar shell will come down and stores it in the shell's
  pvars: the arena center if flag bit 0 is set and the spot is usable, otherwise up to 8 random points near the target
  (or around the center) that are more than 2 units from the shooter.

`gameplay/petal_lift_init.c`:

- `petal_lift_init`: On the first frame (state 0) spawns the five segment mobys (class 0x1C24) in a ring of radius 6
  around the moby, then resets the mechanism.
- `petal_lift_reset`: Resets the mechanism: progress 0, segments posed, the linked moby switched off, requested
  stage 1 and state 1.
- `petal_lift_pose`: Poses the mechanism from pvars progress.

`gameplay/point_on_circle.c`:

- `point_on_circle`: Writes the point at the given angle and radius around in, in the horizontal plane, to out.
- `angle_make_positive`: Adds a full turn to a negative angle in radians.

`gameplay/rope_update.c`:

- `rope_spawn`: Spawns a rope (class 0x1D3F) on a joint of parent. anchor is the point, local to the parent, that
  the rope is pushed away from, floor_z the floor height and damage what it deals on a hit.
- `rope_set_state`: Sets the state of a rope moby, doing nothing if the pointer is null.
- `rope_straighten`: Lays the rope out straight from its joint along the joint's first axis, with no motion
  (previous positions equal the current ones).
- `rope_simulate`: Advances the rope simulation by one frame: verlet motion with gravity, several passes of length
  constraints, then keeps the points above the floor and pushes them out of a sphere around the parent's anchor.
- `rope_constraint`: Pushes two rope points toward a rest distance, moving only the ones flagged as free. rest_sq is
  the rest distance squared; the square root is approximated.

`gameplay/shock_trap_sparks_spawn.c`:

- `shock_trap_sparks_spawn`: Throws one or two short-lived spark particles from a point in random upward directions,
  each drawn as a colored particle with a smaller white one over it.

`gameplay/shock_trap_update.c`:

- `shock_trap_init`: On the first frame builds the index, color and texture coordinate tables shared by the ring
  strips (once), spawns the trap's second half (class 0x1D2D) and resets the trap.
- `shock_trap_reset`: Resets the trap: flip progress 0 (angle pi on both halves), sounds stopped, requested stage 1
  and state 1.
- `shock_trap_spark_point`: Writes to out_ one of the trap's spark points: indices 0 to 5 lie on a ring of radius
  1.2, 6 and up on a ring of radius 2.5, both 0.45 above the trap.
- `shock_trap_draw`: Draws the trap's two electric hexagons, the outer one of radius 2.5 and the inner one of radius
  1.2 turned by 30 degrees.
- `shock_ring_draw`: Draws one jittering electric hexagon around a moby: each of the 6 sides has count points, built
  into a thin strip and a glow strip eight times as wide, both facing the camera.

`gameplay/triggered_hazard_update.c`:

- `triggered_hazard_activate`: Places an idle triggered object at a position and gives it its controller and key,
  saving where it was.
- `triggered_hazard_deactivate`: Switches a triggered object off: moves it back to its saved position, clears the
  key and returns it to state 0.
- `whip_spawn`: Spawns a whip (class 0x1980) on one of the owner's joints with a vector parameter, damage and a
  float parameter, and lays out its rope.
- `whip_set_state`: Changes the whip's state, and so its shape preset, blending to it over the given number of
  frames.
- `whip_request_hit`: Asks the whip to check for hits on its next update.
- `whip_init_rope`: Lays the whip's 20 rope points out straight from its owner's joint, with no velocity, using the
  first shape preset.
- `whip_simulate`: Simulates one frame of the rope: holds the first points rigid along the joint, moves the rest
  with damping and gravity, keeps neighbors at segment length and keeps points off the floor and away from the owner.
- `whip_constrain_points`: Pulls two rope points towards the given squared rest length, moving whichever ends are
  marked as free.

`gameplay/unlock_by_level_visited_annihilation.c`:

- `unlock_by_level_visited_annihilation`: Returns 1 if `challenge_mode_active` is true, or if id passes its unlock
  test: id 0x67 needs one global flag, ids listed in the table need their entry to equal index or its flag to be set.

`gameplay/unlock_entries_refresh_any_annihilation.c`:

- `unlock_entries_refresh_any_annihilation`: Recomputes the flag of every entry in another level table: set by
  challenge mode or, according to type, by one saved bit, by any bit of a list or by a global byte.

`gameplay/unlock_entries_refresh_forced_annihilation.c`:

- `unlock_entries_refresh_forced_annihilation`: Recomputes the active byte of every row in a level table from saved
  flag bits (all bits of a list for type 1), a global override or a single byte, depending on the row kind.

### Hero

`hero/arena_controller_hero_in_area.c`:

- `arena_controller_hero_in_area`: Returns whether the hero is inside the controller's cuboid paired with key; 0
  unless the controller is in state 3.
- `arena_enemy_is_done`: Returns whether an enemy moby is in its class's inactive (or finished) state; other classes
  always count as such.
- `arena_group_is_done`: Returns 1 if every member of the moby group is in its inactive or finished state.
- `arena_enemy_queue_record`: Returns the queue record inside an enemy's pvars (+0x240 or +0x440, by class), or 0
  for other classes.
- `arena_enemy_queue_slot`: Returns the enemy's place in its group's attack queue: the one it already holds, else
  one more than the highest held by the other members.
- `arena_enemy_queue_leave`: Gives up the enemy's place in the attack queue and moves the members behind it up by
  one.
- `moby_stop_all_sound_slots`: Stops whichever of the 52 sound slots are playing for the moby.
- `arena_l07_enemy_activate`: Resets the status bytes of the enemy's damage record and clears mode bits 2 and 4, as
  it is brought into play.
- `arena_l07_enemy_deactivate`: Puts an enemy away: refills its health, clears pulses and sounds, hides it without
  collision and adds one to the arena controller's counter at pvars +0xAC.

### Math

`math/arena_announcer_random_line.c`:

- `arena_announcer_random_line`: Queues one of announcer lines 0x62 to 0x69 at random.
- `arena_announcer_one_off_line`: Queues announcer line 0x41 or 0x42 at random, each only once.
- `arena_announcer_damage_line`: Comments on the hero being hurt: a low-health line at one eighth or one quarter of
  maximum (each once), else a line that depends on the class of the moby at hero +0x2808, probably the attacker.
- `arena_announcer_area_reaction`: Returns the announcer reaction for the lowest area bit set in mask, choosing at
  random between two for some areas, or 255 for none.

`math/rope_params_lerp.c`:

- `rope_params_lerp`: Blends two rope parameter sets into dst by t, copying one of them outright when t is at an end
  or both are the same.
- `rope_hit_targets`: Tests every moby in the target list, except the rope's owner, and then the hero against the
  rope.
- `rope_hit_test`: If a position within reach of the rope's base lies within 1 unit of the rope, queues damage on
  the target, pushing it the way that part of the rope is moving.
- `rope_draw`: Draws the rope: scrolls its texture, draws the glow along each of the seven segments and then a
  ribbon through the points, wider when moby byte 0x95 is 1.

`math/whip_shape_lerp.c`:

- `whip_shape_lerp`: Blends two whip shape presets into dst by t, taking one outright at either end.
- `whip_hit_check`: Checks the whip against every moby except its owner, and against the hero.
- `whip_hit_moby`: Damages one moby if it is close enough to the rope: finds the nearest rope segment and pushes the
  victim along that segment's motion.
- `whip_draw`: Draw callback: draws each rope segment of the whip and an effect along it, scrolling its texture;
  does nothing once the moby is dead.

### Moby

`moby/arena_object_placer_start.c`:

- `arena_object_placer_start`: Starts a placer moby for a challenge: by the kind set for that challenge, moves the
  first free member of one of its three groups to the placer's position, remembers it and enters state 2.
- `arena_object_placer_reset`: Resets a placer moby: returns the object it moved for the current challenge to where
  it was and goes back to state 0.
- `camera_volume_trigger_apply_settings`: Copies the trigger's settings over the camera volume it added; a field
  holding -1 (or 0 for the four bytes) leaves the volume's own value.
- `camera_volume_trigger_reset`: Removes the trigger's camera volume if it has one, sets mode bit 2 and returns to
  state 1.
- `camera_volume_trigger_start`: Turns the trigger on (state 2) if it is flagged for this challenge.

`moby/blade_bot_set_state.c`:

- `blade_bot_set_state`: Changes the bladed robot's state, setting the walker speeds or animation that go with it.
- `blade_bot_circle_step`: Walks the robot around its target toward its assigned angle, at just inside the current
  attack's maximum range.

`moby/moby_anim_leap.c`:

- `moby_anim_leap`: During animation id, while frame x is between lo and hi, moves the moby along one of its axes
  (vector idx, direction n) and raises it up to h above the ground, rising until mid and falling after.

`moby/moby_bob_update.c`:

- `swivel_lamp_init`: Sets up the swivel head: optionally scales it to 0.65, records its rest yaw (facing plus pi)
  and enters state 1.
- `swivel_lamp_draw_glow`: Draws a glow at joints 0 to 2 of the moby, stronger the more its facing lines up with the
  direction to the camera.

`moby/pulsing_moby_update.c`:

- `moby_enable_if_flagged`: If byte i of the moby's private data is set, unhides the moby and restores its
  collision.
- `moby_init_disabled`: Initializes the moby as disabled: no collision, hidden flags set and sounds stopped, then
  state 1.

### Movie

`movie/annihilation_cutscene_screens_update.c`:

- `annihilation_cutscene_screens_update`: Level 7 only: depending on the current challenge mode, sets up what is
  shown on screen for it (probably the timer or target counters); mode 4 registers every moby of one class.

`movie/annihilation_cutscene_update.c`:

- `annihilation_cutscene_update`: Per-frame work for Annihilation Nation: applies flags, glows and draw callbacks to
  mobys by class and, depending on the challenge mode, runs that mode's timed events such as a lightning strike and
  explosion.

### Particles

`particles/two_part_target_stage.c`:

- `two_part_target_stage`: Looks at the two mobys named in the pvars: returns 0 while the first is still in play, 1
  when the first is out and the second is still in play, and -1 when there is nothing left.
- `two_part_target_break`: If the moby's two-part target is at the given stage, bursts the matching part into debris
  and takes it out of play.

### Render

`render/arena_result_draw.c`:

- `arena_result_draw`: Draws the challenge result panel: a centered text box with the outcome (failure message or
  bolts won), plus an extra line when every challenge has been completed.

`render/mortar_shell_draw_marker.c`:

- `mortar_shell_draw_marker`: Draws the landing marker of a mortar shell: textured quads that close in, pulse and
  turn red while the marker state runs, then stay red while the shell is on its way down.

`render/ribbon_chain_draw.c`:

- `ribbon_chain_draw`: Draws a camera-facing ribbon along a chain of 16-byte points as two overlaid strips, one quad
  per segment: a main strip and a second one with its own color, width (half_width x glow_scale) and a third of the
  alpha.
- `sub_003A8538`: Returns a minus b (x, y and z).
- `add_003A8538`: Returns a plus b (x, y and z).
- `add2_003A8538`: Returns a plus b (x, y and z), passing the operands to the vector add in the other order.
- `beam_segment_draw`: Draws a camera-facing beam between two points as two quads: a wide one, then a narrower one
  (half the width) with another texture and color.
- `arena_sliding_block_attach`: Sets up a sliding arena obstacle for its controller: records its current position as
  home, its timing pattern index and the controller moby.
- `arena_sliding_block_reset`: Resets a sliding arena obstacle: moves it back to its home position, clears its home,
  timers, pattern and controller, and returns it to state 0.

`render/ribbon_l07_draw.c`:

- `ribbon_l07_draw`: Draws a camera-facing ribbon through pointCount points as two layered strips, one in each
  color, fading out at the last segment. blend is the fixed alpha of the first strip; the second, width_ratio times as
  wide, uses a third of it.
- `vsub_3DCFF8`: Returns the vector a minus b.
- `vadd_3DCFF8`: Returns the sum of vectors a and b.
- `rope_segment_draw`: Draws one glowing segment from pa to pb as two camera-facing quads, one over the other at
  half the width, with the texture scrolled by the rope's pvars.
- `spinning_trap_init`: On the first frame spawns the trap's second half (class 0x1D2D), sets up the spinning joint
  and resets the trap.
- `spinning_trap_reset`: Resets the trap: flip progress 0 (angle pi on both halves), requested stage 1 and state 1.
- `spinning_trap_hurt_hero`: Damages the hero when within 2 units of the trap horizontally and less than 0.5 from
  its height; in challenge mode the amount depends on the level.
- `selector_wheel_start`: Restarts the selector wheel on entry arg1: clears both linked mobys and picks a target
  angle of whole turns plus 240 degrees for value 1 or 120 for value 2.

`render/textured_quad_init_annihilation.c`:

- `textured_quad_init_annihilation`: Initializes a textured quad: four corners of a 2 by 2 square in the y-z plane,
  their texture coordinates and two GS register values.

### Ui

`ui/arena_menu_add_rows.c`:

- `arena_menu_add_rows`: Adds the challenges set in mask to the menu list in the given color, writing those inside
  the five-row window and recording the one under the cursor. row is the running row count.
- `arena_get_mode`: Returns the arena difficulty mode: 0 or 1 by the progress byte `annihilation_alt_scale_flag`,
  plus 2 in challenge mode.
- `annihilation_mode_scale`: Returns the health and damage multiplier for an arena mode: 2 for modes 1 and 3, 1
  otherwise.
- `arena_unwon_title_text`: Returns the replacement title text for one of the first four challenges while it has
  never been won, or -1 to use the table's title.
- `arena_unwon_desc_text`: Returns the replacement description text for one of the first four challenges while it
  has never been won, or -1 to use the table's description.
- `arena_required_item_text`: Returns the text id that goes with the item needed by the selected challenge
  (`arena_challenge_weapon`), or -1 if there is none.
- `hero_near_and_free`: Returns 1 when the hero is within 5 units of the moby (ignoring height) and two hero fields,
  at 0x25E4 and 0x288C, are zero.
- `arena_menu_enter`: Begins entering the arena menu: stops the running sounds and effects, sets the scripted camera
  and switches the terminal to state 3.
- `arena_reward_trigger_a`: Triggers the reward moby stored at offset 0xC of the terminal's private data.
- `arena_reward_trigger_b`: Triggers the reward moby stored at offset 0x10 of the terminal's private data.

`ui/arena_menu_input.c`:

- `arena_menu_input`: Handles one frame of the arena menu: up and down move the cursor in a five-row window, back
  closes the menu and confirm starts the selection.
- `arena_menu_refresh`: Redraws the arena menu: lists the open then the completed challenges, and shows the selected
  one's name, description, win count, prize, up to three icons and number.

`ui/hit_list_has_hero.c`:

- `hit_list_has_hero`: Returns 1 if the hero's moby is among the first n entries of the hit list
  `sphere_hit_mobys_l07`.
- `moby_target_distance_xy`: Returns the ground-plane distance from the moby to the point at 0x130 of its private
  data (its target).
- `blade_trail_reset`: Empties the blade trail.
- `blade_trail_push`: Appends the blade's two end points to the trail, a ring buffer of 10 samples.
- `blade_bot_blades_draw`: Draw callback for the robot's two blades: two beam layers each, plus a fading trail
  behind the first blade while the trail is on.
- `ribbon_l07_trail_draw`: Draws a textured ribbon through count samples of the two point rings, starting at index
  start, with the color blended along its length.
- `attack_queue_join`: Returns the robot's place in its group's attack queue, giving it one if it has none.
- `attack_queue_leave`: Gives up the robot's place in the attack queue, setting its slot to -1.
- `attack_queue_is_first`: Returns 1 if the robot holds the front place (0) in the attack queue.
- `attack_spread_angle`: Works out the angle around the target that the robot should move to, leaning away from the
  nearer of the other group members on either side.

`ui/pause_menu_confirm_popup_start_annihilation.c`:

- `pause_menu_confirm_popup_start_annihilation`: Sets the flag byte at `pause_menu_popup_open_annihilation` to 1.

`ui/unlock_entries_refresh_all_annihilation.c`:

- `unlock_entries_refresh_all_annihilation`: Recomputes the enabled byte of every entry in a level table from the
  saved flag bits: by one bit, by all bits of a list, or by challenge mode, according to the entry type.

### Vehicles

`vehicles/arena_hover_enemy_bob.c`:

- `arena_hover_enemy_bob`: Bobs the moby up and down: removes last frame's offset from its height, advances the
  phase and adds a new offset of up to 0.2 units.
- `arena_hover_enemy_remove_bob`: Takes the bob offset back off the moby's height, before it is moved.
- `arena_hover_enemy_apply_bob`: Advances the bob and adds it back to the height, then banks the moby from its
  velocity.
- `arena_hover_enemy_bank`: Eases the moby's x and y rotation toward lean angles of up to 20 degrees taken from how
  velocity lies along the moby's axes; t also tips the x rotation.
- `arena_hover_enemy_may_engage`: Returns whether the hovering enemy may attack: it has a target, the moby and group
  it waits on are done, and its queue place is below its limit.
- `arena_hover_enemy_joint_damage`: Deals the enemy's contact damage at joints 0 and 1, with an extra flag while
  infected.
- `arena_blade_enemy_init`: Initialises the walker class, tuning constants and saved transform.
- `arena_blade_enemy_common_update`: Handles the bladed enemy's hits, death, infection, target search and joint
  scaling each frame.
- `arena_blade_enemy_orient`: Tilts the bladed enemy from how far it moved since old_position, turns it toward its
  travel or target direction and drives the joint layer that looks at the target.
- `arena_blade_enemy_start`: Brings the bladed enemy into play if it is flagged for this challenge: restores its
  spawn transform, hooks a joint layer, then waits to be emitted by its spawner or appears at once.
- `arena_blade_enemy_reset`: Releases the bladed enemy's joint layer, puts it away and returns it to state 1.
- `arena_blade_enemy_set_state`: Sets the bladed enemy's state and starts the matching animation.
- `arena_blade_enemy_may_engage`: Returns whether the bladed enemy may engage: it has a target and the moby and
  group it waits on are done.
- `arena_blade_enemy_begin`: Called once the enemy has appeared: clears the blade trails, then starts its attack run
  if it has one, else engages or patrols.
- `arena_blade_enemy_patrol`: Follows the patrol path (state 4) if there is one, else stands (state 5).
- `arena_blade_enemy_disengage`: Follows the path at pvars +0x39C (state 6) if there is one, else patrols.
- `arena_blade_enemy_engage`: Starts engaging: state 11 if there is a path at pvars +0x39C, else state 12, which
  walks to the target point.
- `arena_blade_enemy_swing`: Starts a swing with one blade or the other, chosen at random.
- `arena_blade_enemy_end_swing`: After a swing: starts a 50-frame cooldown, then state 15 if the swing hit the hero,
  else back to approaching.
- `arena_blade_enemy_attack_run`: Starts an attack with both blades: along its attack path (state 16) if it has one,
  else to a random spot around its cuboid (state 17).
- `arena_blade_enemy_blade_damage`: Applies damage at the point of each active blade and notes in pvars if the hero
  was hit.
- `arena_blade_enemy_clear_trails`: Empties both blade trail buffers.
- `arena_blade_enemy_record_trails`: Adds the current point of each active blade to its trail, a ring buffer of 10
  positions.

`vehicles/arena_hover_enemy_charge_step.c`:

- `arena_hover_enemy_charge_step`: Movement step used while charging: weaves towards the point and, one frame in 16,
  updates the spacing data against the other group members.
- `arena_hover_enemy_move`: Moves the hovering enemy for a frame with the given movement function, keeping a sine
  bob of 0.2 units on its height and tilting it with its velocity.
- `hover_tilt_by_velocity`: Eases the moby's roll and pitch towards angles of up to 20 degrees set by its velocity
  across its side and forward axes; the turn speed adds extra roll.
- `arena_hover_enemy_pick_circle_spot`: Picks a new random place for the hovering enemy to circle to: a bearing, a
  radius from 15 (up to 24.8 while `arena_first_six_spawners_busy` is true of the controller, else 30) and a height
  from 0.5 to 6.
- `arena_hover_enemy_ball_hit`: Damages everything in a small ball just above the moby, optionally moved along its
  forward axis by offset, using the damage byte pvars +0x134 + index.

`vehicles/arena_hover_enemy_disengage.c`:

- `arena_hover_enemy_disengage`: Leaves the attack queue, then follows the path at pvars +0x294 (state 6) or goes
  back to patrolling.
- `arena_hover_enemy_engage`: Starts engaging: state 9 if there is a path at pvars +0x294, else state 10, which
  moves toward the target point.
- `arena_hover_enemy_start`: Brings the enemy into play if it is flagged for this challenge: restores its spawn
  transform, then waits to be emitted by its spawner moby or appears at once.
- `arena_l07_hover_enemy_reset`: Puts the enemy away, leaves the attack queue and returns it to state 1.

`vehicles/arena_hover_enemy_reset.c`:

- `arena_hover_enemy_reset`: Reset callback of the hovering enemy: resets the shared enemy data and returns it to
  state 1.
- `arena_hover_enemy_activate`: Activate callback of the hovering enemy: restores its class scale, sets pvars +0x108
  to -1, switches it on and puts it in state 2.
- `arena_hover_enemy_check_token`: Returns 1 while the hovering enemy holds the group's attack token.
- `arena_hover_enemy_circle`: Flies the hovering enemy around the controller towards its chosen bearing, radius and
  height, turning to face the controller; picks a new spot once it is close.

`vehicles/arena_hover_enemy_start_patrol.c`:

- `arena_hover_enemy_start_patrol`: Enters state 5 if the enemy has a path at pvars +0x290, else the idle state 4.

`vehicles/arena_hover_enemy_update.c`:

- `arena_hover_enemy_init`: Initializes the hovering enemy: scales health and damage by the arena mode (changing
  class in modes 1 and 3), sets its movement tuning and its activate and reset callbacks, then resets it.
- `arena_hover_enemy_common`: Per-frame upkeep of the hovering enemy: on losing all health it is either flung along
  the hit's push (state 14) or explodes at once.
- `arena_hover_enemy_set_state`: Puts the hovering enemy into a state: sets its flight tuning, animation and timers
  to match.

`vehicles/arena_l07_hover_enemy_init.c`:

- `arena_l07_hover_enemy_init`: Sets up the hovering enemy: class 0x19D2, stats scaled by the challenge mode, saved
  spawn transform and walker tuning, then resets it.
- `arena_hover_enemy_common_update`: Handles the hovering enemy's hits, death, infection and target search each
  frame.
- `arena_l07_hover_enemy_set_state`: Sets the hovering enemy's state and starts the matching animation.

`vehicles/hover_drone_update.c`:

- `hover_drone_init`: First-frame setup of the drone: records its home position and rotation, randomizes the
  bobbing, sets its movement limits and hides it.
- `hover_drone_check_damage`: When the drone takes damage, knocks it along the hit direction and starts it falling
  (state 4).
- `hover_drone_face_hero`: Bobs the drone up and down, turns it toward the hero and sets the pitch that aims at the
  hero.
- `hover_drone_bank`: Tilts the drone as it moves: pitches and rolls it according to how velocity lines up with its
  own axes, smoothed over frames; turn_rate also pitches it.
- `hover_drone_level_out`: Eases the drone's pitch and roll back toward level.
- `hover_drone_fall`: Moves a shot-down drone under gravity while it spins; when its timer runs out or it hits
  something it explodes, drops bolts and is removed.
- `hover_drone_exhaust`: Emits three exhaust particles from joint arg1 of the moby, pointing back along the joint's
  third axis.
- `hover_drone_activate`: If the pvars byte for arg1 is set, brings the drone back at its home position, visible and
  solid, in state 2.
- `hover_drone_deactivate`: Puts the drone out of play: no collision, hidden, sounds stopped, state 1.

`vehicles/walker_check_gap.c`:

- `walker_check_gap`: Checks for a drop one unit ahead of the moby.

`vehicles/walker_l07_set_path.c`:

- `walker_l07_set_path`: Makes the walker follow path number idx from its current position. mode 0 and 1 pick the
  direction; mode 2 chooses it from which half of the path the nearest point is in.
- `walker_path_fraction`: Returns how far along its path the walker is, from 0 to 1, or -1 if it has no path.
- `path_point_at`: Writes to out the position at parameter t along the path, where the integer part is the point
  number; past the end it gives the last point.
- `laser_beam_advance`: Advances two beam parameters: a grows by da and stops at 1, b grows by db and wraps past 1.
- `laser_bot_is_done`: from rac2-decomp's func_00312E10, renamed
- `laser_bot_charge_effect`: Spawns two ray particles that converge on the current gun joint, a charge-up effect
  that ends no later than the shot timer.
- `laser_bot_beam_sparks`: Spawns up to one pair of short-lived flame particles at the end of the current beam.
- `laser_bot_beam_draw`: Draw callback for the single aimed beam, from the current gun joint to the aim point; its
  width grows over the start of the shot.
- `laser_bot_both_beams_draw`: Draw callback that draws the beams of both sides.
- `laser_bot_side_beam`: Traces and draws the beam of one side, straight out from that side's joint up to 20 units.
- `laser_beam_draw`: Draws a beam between start and end as two camera-facing quads (a wide dim one and a scrolling
  core) with glows at both ends. fraction scales the width and offset scrolls the texture.

### Weapons

`weapons/arena_beam_enemy_beam_hit.c`:

- `arena_beam_enemy_beam_hit`: Deals the beam's damage: casts a line from the firing arm along the current beam,
  shortens the beam to where it hits and notes in pvars when it hits the hero.

`weapons/arena_beam_enemy_charge_sparks.c`:

- `arena_beam_enemy_charge_sparks`: Spawns two charge-up sparks per frame at the firing arm: each starts a short way
  off in a random direction and streaks back into the muzzle before the attack timer runs out.
- `arena_beam_enemy_tip_flames`: Spawns up to one or two flame particles at the tip of the beam, each as a colored
  flame with a smaller white core.
- `arena_beam_enemy_beam_draw`: Draw callback for the beam: two camera-facing quads from the firing arm to the
  beam's tip (the second scrolls its texture), plus glow sprites at both ends.

`weapons/arena_beam_enemy_reset.c`:

- `arena_beam_enemy_reset`: Reset callback of the beam enemy: clears its turning flag and wheel angle, resets the
  shared enemy data and returns it to state 1.
- `arena_beam_enemy_activate`: Activate callback of the beam enemy: sets its scale to three quarters of its class's,
  switches it on and puts it in state 2.
- `arena_beam_enemy_set_state`: Puts the beam enemy into a state: picks the animation, walking speed and timers that
  go with it.
- `arena_beam_enemy_approach`: Walks the beam enemy towards the point the given radius from its target at its
  assigned bearing, steering round obstacles (refreshed every eighth frame), and turns it to face the way it moves or
  the reverse, whichever keeps it towards the target.
- `arena_beam_enemy_pick_aim`: Chooses where the beam will end: 4 to 12 units from the firing arm towards the
  target, within 15 degrees of the torso's facing, pulled back inside 24.8 units of the controller and dropped to
  ground height.
- `arena_beam_enemy_aim_arm`: Points the firing arm's joint layer at the beam's end point, setting its yaw relative
  to the torso and its pitch.

`weapons/arena_beam_enemy_update.c`:

- `arena_beam_enemy_init`: Initializes the beam enemy: scales health and damage by the arena mode (changing class in
  modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks, then resets it.
- `arena_beam_enemy_common`: Per-frame upkeep of the beam enemy: explodes it when its health is gone, reports damage
  to the controller, turns the torso towards the target, rolls the lower joint, turns the head to watch its look
  target and applies contact damage.

`weapons/arena_homing_shot_spawn.c`:

- `arena_homing_shot_spawn`: Spawns a homing shot (class 0x1A9F) and, recursively, the rest of its chain of count
  segments, each fainter than the one before.
- `arena_homing_shot_show_chain`: Clears mode bit 1 on this segment and all that follow, probably making them
  visible.
- `arena_homing_shot_move_chain`: Gives every following segment of the chain the position and rotation of a.
- `arena_homing_shot_remove_chain`: Removes the moby and every segment after it.
- `arena_homing_shot_turn_toward`: Turns the moby's yaw toward the target by at most maxTurn radians; if a direction
  is given, only while the target lies ahead of it.
- `arena_homing_shot_emit_effects`: Emits the shot's flight effects behind it: a flash effect moby, two sparks and,
  one frame in six, an extra sprite particle.
- `arena_homing_shot_animate`: Advances the shot's animation phase, wrapping it back, and registers its draw
  callback.
- `arena_homing_shot_draw`: Draw callback of a homing shot: draws a pair of ribbons for each animation step, ordered
  by which side the camera is on.
- `arena_homing_shot_draw_ribbon`: Draws one curved ribbon trailing along the shot's chain of segments: t sets its
  length, width and fade, mode which side it is on.

`weapons/fire_hazard_activate.c`:

- `fire_hazard_activate`: Arms an idle fire hazard at a position with its delay, burn and period times in frames,
  its controller and trigger key, lays out its 3x3 grid of points and creates their sprites.

`weapons/laser_bot_beam_trace.c`:

- `laser_bot_beam_trace`: Traces the current beam from its joint toward the aim point, damaging what it hits and
  shortening the beam to the hit.

`weapons/laser_bot_update.c`:

- `laser_bot_init`: Initializes the laser robot: sets its class, scales health and damage by the arena mode, fills
  in the movement and walker tuning and resets it.
- `laser_bot_common_update`: Per-frame upkeep of the laser robot: takes hits, explodes when health runs out, updates
  targeting and keeps its looping sound playing during states 24 and up.
- `laser_bot_animate_motion`: Turns the frame's movement from point into a rotation that is accumulated in the
  private data, probably to roll its wheels or legs, then drives three joint layers.
- `laser_bot_respawn`: Respawns the laser robot at its saved start position if the slot's enable byte is set, and
  puts it back into its starting state.
- `laser_bot_deactivate`: Deactivates the laser robot, leaving it in state 1.
- `laser_bot_set_state`: Changes the laser robot's state, blending to the animation that goes with the new state.
- `laser_bot_can_engage`: Returns 1 if the robot may engage: its walker flag at 0x144 is 1, the optional mobys or
  groups it waits for allow it, and (when it has both patrol paths) byte 0x31 of the moby is set.
- `laser_bot_choose_start`: Picks the state to start from: state 7 if it has either route at 0x4B0 or 0x4B8,
  otherwise chase or idle depending on whether it can engage.
- `laser_bot_go_idle`: Goes idle: state 4 if it has an idle path, state 5 otherwise.
- `laser_bot_go_return`: Goes to state 6 if it has a combat path, otherwise goes idle.
- `laser_bot_engage`: Starts engaging: state 10 if it has a combat path, otherwise straight to the attack choice.
- `laser_bot_approach`: Enters the attack approach: state 12 if byte 0x4D6 is set, otherwise state 11.
- `laser_bot_start_shot`: Picks the side to fire from by which side of the robot the target is on, then starts that
  side's attack (state 14 or 18).
- `laser_bot_end_shot`: Finishes a shot: sets the cooldown and, if the beam hit the hero, goes to state 22,
  otherwise back to approaching.
- `laser_bot_start_patrol`: Chooses the patrol state from the robot's routes: state 23 for the route at 0x4B8, state
  26 or 25 for the path at 0x4B0 (26 when there is also a path at 0x4B4).
- `walker_keep_distance`: Walks the moby toward the point at the given distance from its target, along the line from
  the target to the moby.
- `laser_bot_aim_beam`: Picks the aim point of the current side's beam: toward the target, limited to the robot's
  range and to 15 degrees of turn from the joint's facing, and stores it at 0x470 of the private data.
- `walker_face_movement`: If the moby moved since old_pos, turns the angle at 0xF8 toward the direction of travel,
  facing backwards rather than turning more than 90 degrees.
- `laser_bot_spin`: Advances the spin angle at 0x4C8 by 0.063 radians per frame and writes its offset from the yaw
  into two joint angles.
- `laser_bot_look_at`: Turns a joint (angle at 0x2A8) toward the point, relative to the moby's yaw.
- `laser_bot_aim_joint`: Turns the current side's gun joint toward the point, limited to 50 degrees either way.

`weapons/turret_aim_at_target.c`:

- `arena_turret_init`: Sets up the moby in state 0: clears a 0x40-byte block at pvars+0x90, hooks it to joint 0,
  stops the class's sounds and moves to state 1.
- `arena_turret_update_common`: Per-frame bookkeeping for the moby: looks for a target in states 2 and 3 or when
  triggered, queues its effect draw while drawn, and claims the slot at camera+0x144 in states 2 to 5 (releasing it
  otherwise).
- `arena_turret_should_fire`: Returns 1 when the halfword at pvars+0x44 is 1 and the moby is triggered, otherwise 0.
- `arena_turret_spin`: Builds a rotation about axis 1 and multiplies it into the quaternion at pvars+0xA0; the angle
  is probably passed through from the caller.
- `turret_aim_at_target`: Turns the moby's yaw and pitch smoothly towards the point at pvars+0x30, taken 0.75 lower
  than stored.
- `turret_fire_bolt`: Fires one bolt from joint 1 along the joint's axis and draws the muzzle flash: four glows and
  three particle bursts.
- `turret_draw_rings`: Draw callback: scrolls the phase at pvars+0xE0 (wrapping at 7) and draws two rings around the
  moby, scaled 2.2 times.
- `beam_turret_init`: One-time setup in state 0: remembers the current yaw as the home yaw, initializes a few flags
  and counters, then switches the turret off.
- `beam_turret_activate`: If the flag byte at pvars+0x70+a1 is set, switches the turret on: makes it visible and
  solid again and moves it to state 1.
- `beam_turret_deactivate`: Switches the turret off: removes its collision, hides it, stops its sounds, restores the
  home yaw and moves it to state 8.
- `beam_turret_is_inactive`: Returns 1 when the moby is in state 7 or 8.
- `beam_turret_pre_update`: Shared start of the turret's update: initializes it in state 0, and in states 4 and 5
  (charging and firing) lets it be hit, which sends it to state 6.
- `beam_turret_draw_charge`: Draw callback: draws two glows at joint 1 that grow as the charge timer at pvars+0xA0
  runs down from 50.
- `beam_turret_charge_sparks`: Spawns the charge-up sparks: rays starting around joint 1 and flying into it, more of
  them and from farther out as the timer at pvars+0xA0 runs down.
- `beam_turret_smoke`: Every fourth frame, puts out one drifting particle from a random point within half a unit of
  the moby, a little above it; probably smoke.
- `enemy_l07_spawner_init`: One-time setup of the spawner in state 0: spawns its two attached mobys (classes 0x1172
  and 0x1D6D) at joint 0, stores them and the reset and activate callbacks in pvars, then resets.
- `enemy_spawner_set_state`: Moves the spawner to a new state, starting the matching animation and playing or
  stopping its sound.
- `enemy_spawner_follow_parts`: Moves both attached mobys to the spawner's joint 0 and updates their bounds.
- `enemy_spawner_reset`: Resets the spawner: closes the lid and goes to state 1.
- `enemy_l07_spawner_activate`: from rac4-decomp's func_01EEBC54
- `enemy_spawner_release`: Releases the queued enemies from the spawner's group: places each idle one 2 units out
  from a point 2.5 below joint 1 (the second kind 3 higher), turning the direction by 90 degrees each time, faces it,
  and records it in one of two lists in pvars by kind.
- `enemy_spawner_is_clear`: Returns 1 when the spawner may close: the hero is not standing on the attached moby at
  pvars+0x40, no listed enemy stands on it, and no enemy of the second list is within 6 units of joint 1.
- `enemy_spawner_crush`: Damages every enemy still inside the spawner: those within 3.5 units of joint 1 along the
  spawner's axis and 4.4 units across it take their own damage-record amount.
- `enemy_spawner_is_open`: from rac4-decomp's func_L05_004E00A8, renamed, constants adapted
- `beam_shot_spawn`: Spawns a beam shot (class 0x19F3) at position with the given yaw and pitch, owned by parent;
  kind is stored as the damage of the beam.
- `beam_shot_update_blast`: Updates the blast where the beam struck: a damage sphere while the timer at pvars+0x1C
  is below 1.6, and a scroll value.
- `beam_shot_draw`: Draw callback of the beam shot: draws the tapering beam and a ribbon twisting around it while
  they fade, and, if the beam hit something, a flat quad, an upright quad and a scrolling glow at the impact point.
- `extending_platform_place_parts`: Places the three linked mobys from the progress at pvars+0x14: the first rises
  from the base and the other two sit mirrored to either side of it.
- `extending_platform_reset`: Resets the mechanism to retracted and switched off, places its parts and goes to state
  1.
- `turret_is_idle`: from rac4-decomp's func_L01_0045B5D8
- `wheeled_boss_init`: One-time setup of the wheeled boss: fills its movement and turning parameters, saves the base
  health values, registers the spawn and reset callbacks and resets it.
- `wheeled_boss_update_common`: Handles damage and per-frame upkeep for the wheeled boss: subtracts health (with an
  occasional voice line on a big hit), blows it up at zero, and otherwise updates the target, exhaust, health gauge,
  pose and timers.
- `wheeled_boss_reset`: Reset callback: detaches the joint layers, clears the tint, releases the camera+0x144 slot
  and goes to state 1.
- `wheeled_boss_start`: Spawn callback: scales health by challenge mode or by the player's level (probably maximum
  health), hooks up the wheel layers and another at joint 13, and starts the fight in state 2.
- `wheeled_boss_set_phase`: Sets the boss's phase byte and restarts: state 4 (drive in) until it has arrived once,
  then state 5.
- `wheeled_boss_set_state`: Moves the wheeled boss to a new state, setting up that state's animation, speed, timers
  and voice.
- `wheeled_boss_drive`: Drives the boss one step of at most distance around the point at pvars+0x80, turns it to
  face its travel direction (or the reverse, whichever is nearer the point), spins its wheels and damages what it runs
  into.
- `wheeled_boss_sweep_arms`: Advances the arm sweep cycle (period 1.5) and poses each arm, the two moving in
  opposite phase between -9 and 9 units to the sides.
- `wheeled_boss_pose_arm`: Poses one arm (side 0 or 1) so that it reaches towards a point lateral_offset units to
  the side of the target: solves the shoulder's yaw and pitch, then the elbow's in the shoulder's frame, within joint
  limits.
- `wheeled_boss_raise_arms`: For each arm selected by the bits at pvars+0x667, aims the shoulder to -90 degrees and
  emits muzzle flames once it has nearly got there.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 504, 511 | `crate_update` | 32, 5, 8, 22 |
| 6465 | `item_machine_update` | 8 |
| 3171 | `bank_reward_trigger` | 7 |
| 3174 | `floating_attachment_moby_update` | 5 |
| 3305 | `scenery_color_pulse_update` | 4 |
| 3950 | `cutscene_trigger_update` | 3 |
| 1134 | `titanium_bolt_update` | 2 |
| 2000 | `func_L01_0033D390` | 1 |
| 2366 | `layered_water_update` | 1 |
| 3334 | `uv_scroll_update` | 1 |
| 5662 | `flame_enemy_update` | 1 |
| 6576 | `layered_water_update_l02` | 1 |
| 6725 | `func_L01_005195E0` | 1 |
| 6747 | `death_fade_update` | 1 |
| 7328 | `moby_motion_record_update` | 1 |
| 8011 | `item_pickup_update` | 1 |

33 more placed mobys have a class without an update function: scenery and marks for the code.
