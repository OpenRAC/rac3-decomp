# Insomniac Museum (level 24)

A museum by the makers of the game. Exhibits show parts that were cut and how some effects work, and terminals change
values of the running game. Two of its games start with a [password](../cheats.md#the-password).

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/24_insomniac_museum/` (57 files: animation 1, collision 1, enemies 1, gameplay 20, math 1, moby 3, network 1, render 1, system 1, text 1, ui 2, vehicles 15, weapons 9).
The pvars of its classes are in [`include/pvars/insomniac_museum.h`](../../../include/pvars/insomniac_museum.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 4887 | `museum_flame_exhibit_update` | 4 | Update of a tweakable flame exhibit. |
| 4942 | `museum_info_point_update` | 26 | Update of a bobbing, glowing museum info point for one of 23 entries (a random one if the index is out of range). |
| 4979 | `chain_arm_walker_update` | 1 | Update of a walking fighter with two chain arms: runs its animation and state machine (turning to face the hero, rising and dropping, reaching out with the arms) and then moves, damages and draws the arms. |
| 5547 | `trailed_projectile_update` | by code | Update of a projectile that drags a curve effect and a growing trail moby: state 1 moves it and, on a hit or after 150 frames, sets off damage or removes it; state 2 explodes. |
| 5551 | `thrown_object_update` | by code | Update of a thrown object. |
| 5588 | `hover_l24_vehicle_update` | 1 | Main update of the rideable hover vehicle. |
| 5595 | `homing_l24_missile_update` | by code | Update of the homing missile: speeds up, steers toward where the target will be, leaves a smoke trail, and explodes when its path hits something or its lifetime ends. |
| 5602 | `lobbed_shell_update` | by code | Update of the lobbed shell: flies under gravity with a smoke trail and explodes with area damage when it hits something; it is removed if it leaves the level bounds. |
| 5620 | `guided_rocket_update` | by code | Update of a rocket steered with the sticks: its horizontal velocity eases toward the direction at pvars+0x10, bent sideways and stretched by the stick input; it leaves a smoke trail, and it explodes with area damage when it hits something; it is removed outside the level bounds. |
| 5646 | `walker_thrower_update` | 1 | Per-frame behavior update of a walking creature that follows paths, leaps between cuboids, picks up and throws nearby objects and attacks its target. |
| 5665 | `side_fighter_update` | 1 | Per-frame update of the player-controlled fighter in a side-view fighting minigame: reads pad 1 for walking, crouching, jumping, blocking and attacks, detects three motion-input special moves, takes hits, and runs the move for the current state. |
| 5697, 7728, 7729, 7730, 7731, 7815, 7946 | `museum_exhibit_update` | 1, 1, 1, 1, 1, 1, 1 | Update of a display exhibit: while the hero is within range it shows a prompt, and each press of triangle moves it to the next of its class's animations, wrapping at the end. |
| 5731 | `hover_enemy_update` | 1 | Per-frame behavior update of a hovering enemy: picks a new behavior as its timers and target sighting change, then runs the current state, covering wandering, aiming, a flying charge at the hero and recovery. |
| 6410 | `museum_anim_exhibit_update` | 1 | Update of an exhibit whose animations can be stepped through: with the hero within the radius at pvars+4, triangle moves on to the class's next animation sequence. |
| 6694 | `pad_controlled_exhibit_update` | 2 | Per-frame update of a museum character that the player of another controller can drive: finds a connected pad, walks and spins it, and turns button presses into its attacks and animations, with a health bar. |
| 7003 | `bomb_game_player1_update` | 1 | Update of one player in the museum's bomb-dropping game (probably the first): waits for the game, then lets its pad walk it and drop bombs, and when a hit arrives shows an explosion and hides it. |
| 7062 | `bomb_game_player2_update` | 1 | Update of player 2 of the bomb-dropping game: sets up in state 0, then lets its pad walk it and drop bombs; when a hit arrives it explodes and is hidden. |
| 7063 | `bomb_game_player3_update` | 1 | Update of player 3 of the bomb-dropping game: sets up in state 0, then lets its pad walk it and drop bombs; when a hit arrives it explodes and is hidden. |
| 7066 | `bomb_game_player4_update` | 1 | Update of player 4 of the bomb-dropping game: sets up in state 0, then lets its pad walk it and drop bombs; when a hit arrives it explodes and is hidden. |
| 7067 | `bomb_game_bomb_update` | by code | Bomb update. |
| 7370 | `randomise_moby_parts` | 26 | In state 0, chooses which of the class's optional parts (bits of +0x7C) this moby shows: one of the first three at random, plus either a part picked by a pvar flag or a random mix of the others. |
| 7520 | `museum_teleporter_update` | 1 | Update of a museum teleporter: within 6 units it offers a prompt, and on triangle fades the screen, moves the hero to the destination cuboid and fades back. |
| 7945 | `show_message_when_near` | 1 | Shows message 0x16AB while the hero is within 3 units of the moby. |
| 7952 | `museum_choice_terminal_update` | 1 | A terminal: near it, triangle opens a two-item choice menu; once the menu closes, choice 0 or 1 calls `level_visit_start` with 0x1E or 0x24. |
| 7955 | `popup_menu_update` | by code | Update of the pop-up menu: up and down move the cursor and scroll the list, cross stores the chosen row's index in that row's variable and closes, triangle or square stores -1 and closes. |
| 7971 | `award_bolts_on_trigger` | 5 | Removes itself at once if already triggered at start; later, when triggered, adds its first pvar word to the word at 0x142660 (the bolt count) and removes itself. |
| 7972 | `museum_info_item_update` | 1 | Update of a floating, bobbing display item: picks its model variant and color at start; while the hero stands on its child moby it offers a prompt, and triangle shows that variant's text panel until triangle is pressed again. |

## How the parts work

### Collision

`collision/coll_line_damage_skip_hero.c`:

- `coll_line_damage_skip_hero`: Traces a line that damages what it meets, pushing along the moby's facing, with the
  hero's moby set to have no collision record for the duration.

### Enemies

`enemies/museum_enemy_set_state.c`:

- `museum_enemy_set_state`: Puts the moby in a behavior state (its state byte) and, unless the sub-state is -1 or it
  is already in sub-state 5, sets the sub-state too.

### Gameplay

`gameplay/aim_cone_target_search_l24.c`:

- `aim_cone_target_search_l24`: Picks the moby to aim at from a point: a targetable one (class category 5) either
  right in front of the hero within 2.5 units, or else the nearest within range and within a cone around the given yaw
  and pitch, with a clear line.

`gameplay/chain_link_place.c`:

- `chain_link_place`: Puts an arm link at the given position and turns it to line up with a joint of the previous
  link; bits of flags negate the joint's axes.
- `chain_arms_draw`: Draw callback of the chain-arm walker: scrolls the beam texture and draws a beam between each
  pair of neighboring links of both arms.
- `vsub_34C8D0`: Returns the VU0 difference of the two vectors (vec_sub_ba).
- `vadd_34C8D0`: Returns the VU0 sum of the two vectors (vec_add_ba).
- `chain_beam_segment_draw`: Draws one beam segment between two points as two camera-facing textured strips, the
  second half as wide in its own color, with the texture scrolled by pvars+0x580.
- `chain_arm_walker_tick_timers`: Ticks the two timers at pvars+0x4B0 and +0x4B4 and counts frames in moby+0x96,
  stopping at 0xFFFF.

`gameplay/exhibit_fighter_adjust_aim.c`:

- `exhibit_fighter_adjust_aim`: Adjusts the aim lift in pvars+0x98C by 0.01 from the held directions (up or left
  raise it, down or right lower it), kept between 0.5 and 0.9.
- `exhibit_fighter_launch_shot`: Launches a projectile from above the moby, along a mix of two of its axes set by
  the aim lift; its size grows with the power level in pvars+0x980.
- `exhibit_fighter_track_target`: Turns the moby's joint layer towards the moby in pvars+0x988, with yaw limited to
  90 degrees either side and pitch to 30, then drives the joint springs.
- `exhibit_fighter_fire_shot`: With a power level of 1 or more, fires a Galactic Ranger style shot from point 1 of
  the moby, aimed along its +0xC0 axis and slightly down, using that level's table entry.

`gameplay/exhibit_fighter_burst.c`:

- `exhibit_fighter_burst`: Bursts the moby into 90 colored particles thrown upwards, probably shakes the screen
  (`camera_transform_museum`) and damages everything within a ball around it.

`gameplay/exhibit_fighter_init.c`:

- `exhibit_fighter_init`: Initialises the controllable exhibit: scale at three quarters of its class's, health 100
  and the starting settings in its pvars.

`gameplay/exhibit_fighter_melee_damage.c`:

- `exhibit_fighter_melee_damage`: Deals the moby's melee damage: damage balls at four points along its forward axis,
  with a radius that grows with the power level.
- `exhibit_fighter_emit_particles`: Per-frame particles of the controllable exhibit: one at joint 0, and at power
  level 1 or more three smoke puffs between points 2 and 1 with that level's colors.
- `exhibit_fighter_glow_draw`: Draw callback: a glow quad just in front of the moby's joint 0.
- `exhibit_fighter_beam_damage`: Sends a damaging line from just in front of joint 0, stronger with the charge in
  pvars+0x95C, and drops a particle at a random spot between its start and end.
- `exhibit_fighter_beam_draw`: Draw callback for the charged beam: traces 10 units from joint 0 (stopping at
  collision), draws the beam with a glow at both ends and throws glares from the far end; all grow with the charge in
  pvars+0x95C.
- `exhibit_fighter_draw_ring`: Draws one spinning, pulsing flattened ring at the moby; the angle in degrees sets its
  spin phase, size and alpha.
- `exhibit_fighter_draw_rings`: Draws three colored rings whose phases follow the moby's timer, offset by 0, 40 and
  160 degrees.

`gameplay/exhibit_fighter_take_hit.c`:

- `exhibit_fighter_take_hit`: Handles hits on the exhibit: runs the shared enemy hit reaction, except in states 10
  and 11 where the pending damage is discarded.
- `exhibit_fighter_tick_timers`: Per-frame housekeeping: the power level expires after 500 frames, the beam charge
  drops one step every 10 frames down to 1, point 2 is stored in pvars+0x960 and the glow is queued for drawing.
- `exhibit_animation_viewer_update`: Static display mode: when the hero is within pvars+0x958 of it, shows a prompt,
  and pressing triangle steps to the next of its class's animations.

`gameplay/mover_step.c`:

- `mover_step`: Moves a moby one frame towards a target point with its mover block: eases the speed, pushes it out
  of walls, keeps it on the ground or lets it fall, and turns it to face the way it goes (or the given angle if it is
  above -1e12).

`gameplay/mover_stop_and_fall.c`:

- `mover_stop_and_fall`: Stops a mover's horizontal motion and lets it drop: snaps the moby to the ground if the
  probe finds it, otherwise applies gravity to the vertical speed.
- `mover_set_limits`: Sets a mover's limits: top speed, acceleration and deceleration, then top turn rate, turn
  acceleration and turn deceleration.
- `mover_collides_with`: Says whether a mover should be pushed away from a touched moby, by filter mode: never for
  the ignored moby; always for no moby or mode 1; mode 0 asks `moby_damageable` (probably whether it can be damaged);
  mode 3 excludes the moby in `hero_moby`.

`gameplay/museum_choice_terminal_update.c`:

- `popup_menu_spawn`: Spawns the pop-up menu moby (class 0x1F13) at the caller, empties the 64-row item table and
  returns the menu, or 0.
- `popup_menu_add_item`: Adds a row to the pop-up menu in the first free slot: the variable it edits, its label and
  its value type.
- `popup_menu_draw`: Draw callback for the pop-up menu: the background box, title, up to 16 visible rows with their
  labels and current values (formatted by row type), and the cursor mark.
- `museum_info_panel_draw`: Draw callback: draws the display item's text for its variant in a text box.

`gameplay/museum_exhibit_update.c`:

- `hover_enemy_init`: Sets up the hovering enemy's pvars on its first frame (damage reaction, hover and movement
  settings, health), records its spawn point and staggers the attack timers of its group.
- `hover_enemy_common_update`: Common part of the hovering enemy's frame: ground probe, first-frame setup, falling
  out of the world, a scripted stun, death, incoming hits and target search.
- `hover_enemy_alert_group`: Sets the alert flag (pvars +0x199) on every moby of the same class in this moby's
  group.
- `hover_enemy_stagger_group`: Gives the living members of the moby's group of the same class staggered attack
  timers, each a random 2 to 4 ticks (at 60 Hz) after the previous one.
- `hover_enemy_reset_attack_timers`: Reloads the moby's two attack countdowns (pvars +0x222 and +0x224) from its
  stagger delay.

`gameplay/museum_flame_exhibit_update.c`:

- `rgba_0034AA48`: Packs four channel values into a color word with red in the low byte.
- `museum_info_description_draw`: Draw callback of the museum info point: draws the description text of its entry.
- `museum_info_title_draw`: Draw callback of the museum info point: draws the title that belongs to its entry's
  category.
- `chain_arm_walker_damage`: Per-frame damage handling of the chain-arm walker, initializing it first in state 0:
  takes hits off its health and switches it to state 0xE when that runs out.
- `chain_arm_walker_init`: Sets up the chain-arm walker: health 100, walking limits, scale, the two arms and its
  first state.
- `chain_arm_walker_kill`: Kills the chain-arm walker and adds all ten arm link mobys to the death list.
- `chain_arms_create`: Builds the two arms: shrinks two of the walker's joints (hooks at pvars+0x500 and +0x4C0)
  almost to nothing and hangs a chain of five link mobys (classes 0x1838 to 0x183C) in their place.
- `chain_arms_points_init`: Computes the starting rest point of each of the first four links of both arms from its
  joint direction and the arm length, and aims the next link at it.
- `chain_arms_targets_update`: Recomputes the target point of each arm segment from its link's joint and the arm
  length, keeping it at least 0.25 above the ground under the current point.
- `chain_arms_points_ease`: Moves the arm points toward their target points, faster the shorter the arm; below the
  threshold length they snap to the targets.
- `chain_arms_place_and_damage`: Places the links of both arms, along the eased points when the arm is extended and
  on their joints otherwise, then damages whatever each segment touches and queues the beam draw.

`gameplay/museum_teleporter_update.c`:

- `museum_teleporter_prompt_draw`: Draw callback: draws text 0x850 using the text box layout at
  `museum_teleporter_prompt_layout`.

`gameplay/museum_unlock_any_entries_refresh.c`:

- `museum_unlock_any_entries_refresh`: same shape as `menu_rows_refresh_unlocked_aquatos` and
  `menu_rows_refresh_unlocked_vidcomic4`

`gameplay/museum_unlock_check.c`:

- `museum_unlock_check`: Returns 1 if challenge mode is active, or if id passes its unlock test: id 0x67 needs the
  flag at 0x14271D, ids listed in the table need their entry to equal index or its flag to be set.

`gameplay/museum_unlock_entries_refresh.c`:

- `museum_unlock_entries_refresh`: Refreshes the unlocked flag of each entry in a table ended by a zero first word.

`gameplay/point_in_level_polygon.c`:

- `point_in_level_polygon`: Tests a point against polygon number a1 of the level's list, in x and y.

`gameplay/read_control_dpad.c`:

- `read_control_dpad`: Reads the directions held on the controlling pad: x is -1 for right and 1 for left, y is 1
  for down and -1 for up.

`gameplay/side_fighter_face_attack_dir.c`:

- `side_fighter_face_attack_dir`: Turns the fighter's yaw toward the side it is attacking: half a turn if the stored
  direction (pvars +0x8E0) is positive, otherwise zero.
- `side_fighter_sweep_hits`: Sweeps the fighter's weapon for hits: casts collision lines carrying damage from joint
  0 to joint 1, to four directions blended toward the previous trail point, and to that trail point.
- `side_fighter_hit_at_joint`: Applies a damaging sphere at one of the moby's joints, with the given damage and
  radius.
- `side_fighter_set_trail_colors`: Sets the fighter's beam and trail colors in its pvars.
- `side_fighter_init`: Initializes the fighter: clears the first special-move input, saves the home position, sets
  its damage and movement settings, gives it 100 health if none is set, and enters state 1.
- `side_fighter_draw_glows`: Draw callback that puts a glow sprite at joint 5 and at points offset from joints 6 and
  7, scaled with the moby.
- `side_fighter_draw_beams`: Draw callback that draws two layered scrolling beams between joints 0 and 1 and between
  joints 2 and 3, then the trail built from the recorded points.
- `side_fighter_reset_position`: Moves the moby back to the home position saved in its pvars.
- `side_fighter_update_trail`: Appends the current joint 1 position to the trail history ring, first adding a
  midpoint curved around the moby once the fighter has existed for two frames.
- `side_fighter_spawn_block_sparks`: Spawns four sparks around joint 7, scattered and drifting along the moby's
  forward axis.
- `hit_reaction_start`: Starts a hit reaction of the given strength: picks and plays a hurt, knockdown or death
  animation and sets the knockback velocity and timing in the record.
- `side_fighter_take_hit`: Takes any queued damage: subtracts it from health, grades the hit, and starts the
  matching hit reaction.
- `side_fighter_is_blocking`: from rac2-decomp's func_00312B58, renamed (constants adapted)
- `side_fighter_check_hits`: Runs the damage check for the fighter with the record at pvars +0x160, flagged as
  blocking when the fighter is in its block state.
- `side_fighter_end_frame`: End of the fighter's frame: advances its frame counters, resets special-move inputs
  whose timer ran out, updates the trail and queues the beam and glow draws.

### Math

`math/pick_random_reachable_point.c`:

- `pick_random_reachable_point`: Looks for a random point to move to: tries up to eight jittered directions from the
  moby and accepts the first that has ground under it and a clear line to it.

### Moby

`moby/thrown_object_spawn.c`:

- `thrown_object_spawn`: Spawns a thrown object for the owner with the given velocity, position, rotation, class,
  gravity and damage.
- `sy_34E370`: Scales a vertical screen measure by `screen_scale_y` and rounds it, adding the offset o when
  `gui_aspect_mode_museum` is 1 (probably the video mode).
- `vehicle_health_bar_draw`: HUD callback drawing the health bar of the vehicle the hero is riding; the shown value
  eases toward the real one.
- `vehicle_aim_marker_draw`: Draw callback of the hover vehicle: draws the green landing marker while a landing
  point for its lobbed shot is known.

### Render

`render/exhibit_fighter_rings_draw.c`:

- `exhibit_fighter_rings_draw`: Draw callback: draws the three rings with a height factor that rises from 1 while
  the timer is up to 90 and falls towards 0 after that.

### Text

`text/font_string_width_scale_one.c`:

- `font_string_width_scale_one`: Calls `font_string_width` on a string and length with a scale of 1.0, and returns
  its result.

### Ui

`ui/start_four_frame_turn.c`:

- `start_four_frame_turn`: Starts a four-frame turn through the given angle, negated when the moby's +0xE0 axis
  points along the vector in pvars+0x1B0.

`ui/unlock_state_rows_refresh_museum.c`:

- `unlock_state_rows_refresh_museum`: Recomputes the unlocked flag of every row of a menu table from its mode: a
  game bit, a list of game bits that must all be set, the byte at D_00142693, or always.

### Vehicles

`vehicles/hover_enemy_can_see_target.c`:

- `hover_enemy_can_see_target`: Returns 1 when the enemy has a sighted target in range and no collision blocks the
  line from just above itself to just above the target.

`vehicles/hover_enemy_charge_step.c`:

- `hover_enemy_charge_step`: Moves the hovering enemy for one frame of its charge: turns its orientation, flies it
  forward, leaves exhaust flames and damages what it touches.

`vehicles/hover_enemy_end_charge.c`:

- `hover_enemy_end_charge`: Ends the charge if the moby is in state 9 or the flag is set: adds the flight velocity
  back onto its position, undoes the hover height shift and clears mode bit 0x100.

`vehicles/hover_enemy_shift_height.c`:

- `hover_enemy_shift_height`: Raises the hover height value at pvars +0x1BC by the given amount and lowers the two
  offsets by the same, so a jump of the moby's position does not disturb its hovering.

`vehicles/hover_enemy_steer_by_anim_frame.c`:

- `hover_enemy_steer_by_anim_frame`: Steers the enemy toward the target point only between animation frames 10 and
  23; otherwise lets it settle without steering.
- `hover_enemy_search_radius`: Returns the enemy's target search radius for its current behavior: pvars +0x18C in
  modes 2 and 3, otherwise +0x184.
- `hover_enemy_can_change_mode`: Returns whether the current animation can be interrupted to change behavior, judged
  by the animation and the frame it is on.

`vehicles/hover_enemy_try_change_mode.c`:

- `hover_enemy_try_change_mode`: When a different behavior is wanted, the delay timer has run out and the animation
  allows it, ends any charge and switches to the wanted behavior.
- `hover_enemy_enter_mode_0035ABD0`: Picks the opening state for a new behavior (random for behaviors 1 and 2) and
  enters it, unless the enemy is in mode 5.

`vehicles/vehicle_camera_end.c`:

- `vehicle_camera_end`: Releases the hover vehicle's chase camera volume if it has one, otherwise ends the current
  scripted camera.
- `vehicle_init`: Initializes the hover vehicle: joint hooks, health 100, scale, zero velocity and timers, then sets
  its first state.

`vehicles/vehicle_camera_update.c`:

- `vaddto_q_34E6F8`: d = a + b (b loaded first) and the value: the result is stored to d from its VU0 register and
  returned
- `vsubto_q_34E6F8`: d = a - b (a loaded first) and the value
- `vehicle_camera_update`: Camera of the hover vehicle.

`vehicles/vehicle_hover_physics.c`:

- `vadd1_ab_34ED28`: Stores a + b (x, y, z) in d1 and returns the sum, loading a first.
- `vadd1_ba_34ED28`: Stores a + b (x, y, z) in d1 and returns the sum, loading b first.
- `vehicle_hover_physics`: Hover physics of the vehicle: moves it by its velocity, pushes it back up when it sinks
  below hover height, applies gravity and wall collisions, ticks the suspension quaternions and clamps it inside the
  level.

`vehicles/vehicle_seat_hero.c`:

- `vehicle_seat_hero`: Carries the hero on the vehicle: copies its position and rotation to the hero moby and the
  hero's own copies.
- `vehicle_unseat_hero`: Puts the hero off the vehicle: returns it to normal control and places it 2.5 units to one
  side, pulled back if a wall is in the way.
- `vadd2_34F1B8`: Stores a + b (x, y, z) in both d1 and d2.
- `vehicle_drive`: Drives the vehicle from the pad: the sticks give thrust, turn rate and camera pitch (ignored
  while the camera watches another moby), then it moves with friction and hover physics and updates the camera.
- `vehicle_bob`: Idle motion of the vehicle: bobs its height on a sine wave and wobbles and spins it, all scaled by
  the engine power at pvars+0x154.
- `lock_on_target_find`: Picks the lock-on target: among live targetable mobys within range and within the yaw and
  pitch limits of the aim angles, with a clear line of sight, returns the one with the best angle and distance score,
  or 0.
- `vehicle_lock_on_update`: Keeps the vehicle's lock-on: when no fire button is held it drops a dead or expired
  target, looks for a new one and marks it with a reticle.
- `vehicle_fire_missile`: Fires a homing missile from the vehicle's muzzle at the locked target and starts the fire
  cooldown.
- `vehicle_fire_shell`: Fires a lobbed shell from the vehicle's muzzle along its aim and starts the fire cooldown.
- `damage_line_test`: Line collision test from a1 to a2 that carries damage: fills a damage record with a push along
  the moby's facing (or its velocity) and returns the result of coll_line.
- `vehicle_flamethrower_fire`: Fires the vehicle's short-range stream, probably a flamethrower: damages along the
  nozzle direction, adds an impact effect where the line hits, and emits particles with extra damage balls along the
  way.
- `vehicle_aim_shell`: Predicts where a lobbed shell fired now would land, storing the point in the pvars for the
  marker and camera; pvars+0x1A4 says whether one was found.
- `vehicle_weapons_update`: Weapon controls of the vehicle while it is ridden: circle or R1 fires a missile, cross
  or R2 the flame stream, holding square or L2 aims a lobbed shell and releasing fires it.
- `vehicle_l24_damage_update`: Damage handling of the vehicle: flashes and subtracts health for each new hit, and
  sets mode 6 (destroyed) when health runs out.
- `homing_l24_missile_spawn`: Spawns a homing missile for the owner at the given position, aimed at the target with
  the given angles, speed and damage.
- `lobbed_shell_spawn`: Spawns a lobbed shell with the given position, owner, velocity, gravity, damage, push, two
  damage record bytes and scale.

`vehicles/walker_find_throwable.c`:

- `walker_find_throwable`: Looks for the nearest free crate or throwable object (class 500 or 0x1663) within 20
  units, roughly level with the walker and inside its allowed area.
- `walker_check_ledge`: Probes the ground one unit ahead of the walker for a drop deeper than pvars +0x7C.

`vehicles/walker_target_line_clear.c`:

- `walker_target_line_clear`: Returns 1 when nothing blocks the line from just above the moby to the point at
  pvars+0x220, or the only thing hit is the moby at pvars+0x230.

`vehicles/walker_thrower_post_update.c`:

- `walker_thrower_post_update`: Late part of the walker's frame: ticks its timers and frame counter, breaks a crate
  it has been touching for 26 frames or more (probably), and probes the ground when the moby is visible and within 24
  units of a reference point, probably the camera.

`vehicles/walker_thrower_pre_update.c`:

- `walker_thrower_pre_update`: Early part of the walker's frame: initializes it, keeps a carried object attached to
  joint 0, handles death and incoming damage, and refreshes its target.
- `walker_thrower_init`: Initializes the walker: fills in its damage reaction, movement and animation settings in
  the pvars, snaps it to the ground, and picks the starting animation and state from its pvar options.

### Weapons

`weapons/bomb_game_player1_update.c`:

- `bomb_game_player1_common_update`: Shared start of the first player's update: runs its set-up in state 0, keeps
  the carried part attached and its trails drawn, eases the two trail lengths by animation, and fixes the height for
  the level.
- `bomb_game_player1_init`: Sets up the first player: health, walker settings, spawns the attached moby of class
  0x1B5C, copies the bomb size and limit, and goes to state 1.
- `bomb_game_player1_beams_draw`: Draw callback for the attached part: two pairs of scrolling beams between its
  points and a trail ribbon behind it.
- `bomb_game_player1_trail_record`: Adds this frame's position to the trail ring in pvars (16-byte points), lagging
  the previous point towards it, and advances the write index.

`weapons/bomb_game_player2_update.c`:

- `bomb_game_player2_init`: Sets up player 2 of the bomb-dropping game: clears two mode bits, sets walker settings,
  bomb limit and size, remembers the start position in pvars+0x150, then goes to state 1.
- `bomb_game_player3_init`: Sets up player 3 of the bomb-dropping game: clears two mode bits, sets walker settings,
  bomb limit and size, remembers the start position in pvars+0x300, then goes to state 1.
- `bomb_game_player4_init`: Sets up player 4 of the bomb-dropping game: clears two mode bits, sets walker settings,
  bomb limit and size, remembers the start position in pvars+0x190, then goes to state 1.

`weapons/bomb_game_player_pad_control.c`:

- `bomb_game_player_pad_control`: Lets a controller drive a minigame character: the d-pad moves and turns it,
  playing the walk or idle animation, and cross spawns an item into a free slot, snapped to the nearest grid cell.

`weapons/bomb_game_spawn_bomb.c`:

- `bomb_game_spawn_bomb`: Spawns a bomb (class 0x1B9B) at the owner's position, with the given blast size, and
  starts it in state 2.

`weapons/trailed_projectile_glow_draw.c`:

- `trailed_projectile_glow_draw`: Draw callback of the trailed projectile: draws its layered, spinning glow
  billboards.

`weapons/trailed_projectile_trail_emit.c`:

- `trailed_projectile_trail_emit`: Leaves a spark trail between the projectile's previous position (pb) and its
  current one (pa): ember particles spaced along its movement and one fire puff at the projectile.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 7906 | `breakable_update` | 99 |
| 500 | `crate_update` | 16 |
| 6880 | `ring_game_update` | 7 |
| 3921 | `teleporter_update` | 6 |
| 7415 | `cuboid_field_update` | 2 |
| 7803 | `death_volume_update` | 2 |
| 805 | `checkpoint_moby_update` | 1 |
| 2366 | `layered_water_update` | 1 |
| 2489 | `rising_glows_update` | 1 |
| 4220 | `hover_vehicle_update` | 1 |
| 4447 | `color_pulse_controller_update` | 1 |
| 5664 | `func_L03_0034AB60` | 1 |
| 6703 | `code_entry_screen_update` | 1 |
| 7947 | `vidcomic_level32_update_stub` | 1 |

48 more placed mobys have a class without an update function: scenery and marks for the code.
