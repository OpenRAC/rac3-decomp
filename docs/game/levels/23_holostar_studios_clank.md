# Holostar Studios (Clank) (level 23)

Lot 43 of the film studios. Clank is an actor here and the player fights as him in a film, so the level has its own
hero, camera, weapons and enemies.

Missions, by their texts on the disc **(data)**:

- Film a Secret Agent Clank Episode

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/23_holostar_studios_clank/` (49 files: effects 1, enemies 2, gameplay 10, hero 15, math 2, moby 1, movie 4, particles 5, ui 4, weapons 5).
The pvars of its classes are in [`include/pvars/holostar_studios_clank.h`](../../../include/pvars/holostar_studios_clank.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 637 | `hero_body_enter_trigger_update` | 1 | When the hero is playing as body kind 0 and comes within 4 units of the moby, hands control to that moby as body kind 2. |
| 1523 | `charge_shot_update` | by code | Update of the class 0x5F3 shot. |
| 7016 | `holostar_fight_update` | 1 | Update of the fight controller moby (probably a boss fight): runs the intro, the two phases with their voice lines, health bars and arena events, and the ending that sets the progress flags and changes level. |
| 7018 | `wave_enemy_update` | 8 | Update of the fight's walking enemy: wanders, approaches, circles, surrounds and shoots at the hero, reacts to knockback, and after dying waits for the wave to respawn it at a free point away from the hero. |
| 7034 | `moby_spin_update_holostar` | 3 | Spins the moby about its vertical axis: on the first frame converts the pvars turn speed from degrees per second to radians per frame and sets the starting yaw from degrees. |
| 7049 | `spline_flyer_update` | 13 | Update of a moby that flies along a spline at a constant step, easing toward the point on it and facing that way, and loops at the end. |
| 7065 | `moby_spin_pitch_update` | 1 | Sets the moby's pitch from the frame counter, so that it turns a full circle every `moby_pitch_spin_period` frames. |
| 7078 | `swing_gate_positive_update` | 1 | Update of a swinging part: once the moby is triggered it turns its yaw to +80 degrees, playing sound 0 as the turn starts, then sets bit 2 of the flags. |
| 7079 | `swing_gate_negative_update` | 1 | Like `swing_gate_positive_update`, but turns the yaw to -80 degrees and plays no sound. |
| 7082 | `flap_lower_update` | 1 | Update of a flap that holds its pitch at 90 degrees until the moby is triggered, then plays sound 0, turns it down to 0 and stays there. |
| 7083 | `breakable_shrubs_update` | 1 | Update of a pair of destructible shrub groups. |
| 7084 | `hanging_prop_update` | 144 | Update of a breakable hanging prop that takes the place of a tie. |
| 7094 | `homing_shooter_update` | 8 | Update of a stationary enemy that fires homing shots: it waits until it has a clear line to the hero, turns to face him, fires, and pauses before aiming again. |
| 7095 | `straight_shooter_update` | 11 | Update of a second kind of stationary enemy, the same as `homing_shooter_update` except that it holds its saved position while idle and fires shots that do not home. |
| 7111 | `blade_enemy_update` | 11 | Update of an armed enemy that approaches the hero, draws and sheathes its blades and picks among melee, leaping, throwing and dodging attacks. |
| 7112 | `holostar_projectile_update` | by code | Updates the projectile: a homing one bends its velocity towards the hero, more strongly the older it is. |
| 7124 | `breakable_scenery_update` | by code | Updates the hit-taking moby that stands in for a destructible scenery instance (class 0x1CCC). |
| 7129 | `holostar_boss_update` | 1 | Main update of a multi-stage enemy, probably the level's boss: reacts to the hero, then runs its state machine (moby state) covering approach, circling, attack choice, the individual attacks, knockback and death. |
| 7130 | `arc_prop_update` | 26 | Updates a destructible object (class 0x1D21) tied to a scenery instance. |
| 7139 | `enemy_1be3_update` | 11 | Main update of the class 0x1BE3 enemy: applies orders from its group, then runs its states: idle, wandering, keeping its distance, jumping, attacking, knockback and death. |
| 7167 | `bobbing_platform_update_holostar` | 2 | Updates a bobbing platform: it rides a sine wave around its starting height and carries whatever stands on it. |
| 7168 | `bobbing_platform_twin_update_holostar` | 1 | Updates a bobbing platform: it rides a sine wave around its starting height and carries whatever stands on it. |
| 7170 | `path_slider_update_holostar` | 1 | Updates an object that slides back and forth along a path, turning to follow it. |
| 7171 | `path_slider_flipped_update_holostar` | 2 | Updates an object that slides back and forth along a path, turning to follow it. |
| 7203 | `breakable_l23_prop_update` | by code | Updates a breakable prop tied to the group in its pvars. |
| 7206 | `falling_prop_update` | 18 | Updates a prop that falls into a surface at height vars->x4. |
| 7207 | `falling_prop_b_update` | 21 | Variant of the falling prop update for the class 0x1CCF group: it breaks loose when hit, falls with smoke, splashes at the surface height and then hides itself and flags its group members. |
| 7210 | `breakable_prop_b_update` | by code | Updates another breakable prop, keyed on its group's class 0x1CF8 member. |
| 7235 | `glow_l23_shot_update` | by code | Updates a glowing shot: emits particles in its first frames, moves by its velocity, and explodes and is removed if it hits something (unless the hit moby has class 0x1B6A). |
| 7405 | `breakable_update_a` | 4 | Breakable object update: once anything has damaged it, plays its sound, throws debris and smoke puffs, drops its bolts and removes itself. |
| 7406 | `breakable_update_b` | 6 | Same as `breakable_update_a` with a wider spread of smoke puffs. |
| 7407 | `breakable_update_c` | 22 | Breakable object update like `breakable_update_a`, with larger debris and its own smoke spread. |
| 7409 | `moby_hide_in_game_mode_2` | 4 | While `game_mode_current` is 2, hides the moby, zeroes its word and stops its sounds. |

## How the parts work

### Effects

`effects/ribbon_trail_draw.c`:

- `ribbon_trail_draw`: Draws a ribbon trail as count - 1 quads between two ring buffers of edge points, starting at
  entry idx and going backwards, with each edge's alpha fading linearly to 0. a8 is the effect texture; a4 is not
  used.

### Enemies

`enemies/blade_enemy_update.c`:

- `blade_enemy_sense`: Per-frame sensing of the blade enemy: initializes it in state 0, takes hits (flash, health,
  knockback velocity and the hit state), treats a fall of more than 10 below its home as death, and records the hero
  as its target.
- `blade_enemy_init`: Sets up the blade enemy's pvars: health (75 unless preset, scaled for the stronger variant),
  walker settings, home position and counters.
- `blade_enemy_trail_update`: Advances the blade trails: grows the blade length while the blades are out and shrinks
  it otherwise, records the base and tip of the blades at joints 1 and 3 in a ring buffer, and queues the draw
  callback while the length is above 0.
- `blade_enemy_blade_hit`: Checks the line of a blade for a hit during an attack, passing a damage record; when it
  meets something new it spawns a small burst at the contact point.
- `blade_enemy_die`: The blade enemy's death: plays sound 0, throws its pieces along the knockback, starts the
  respawn timer, sheathes the blades, awards the kill when no respawns are left and spawns an explosion.
- `moby_group_wake`: Moves every member of moby group idx that is in state 1 to state 2, waking the group.
- `blade_enemy_walk`: Walks the blade enemy toward goal by way of its area's nodes.
- `area_waypoint_find`: Picks where to walk next toward a goal within an area: the goal itself if the line to it is
  clear (unless flag is set), else the visible area node nearest the goal, written back to out.
- `blade_enemy_blades_draw`: Draw callback of the blade enemy: draws each blade as two layered beams with a
  scrolling texture, then the ribbon trail behind each.

`enemies/enemy_wave_set.c`:

- `enemy_wave_set`: Sets the enemy wave: how many are left to spawn, how many may be alive at once, and an
  aggression factor that scales their speed and changes how they attack.
- `wave_enemy_upkeep`: Common per-frame work for the enemy: initializes it, handles hits, keeps the count of enemies
  in state 2, and sends it back to wandering once the moby at `holostar_boss_moby` has no health left.
- `wave_enemy_init`: Initializes the enemy: scale, walker and knockback settings, cleared variables and wave
  counters, then puts it in state 7 to wait for spawning.
- `wave_enemy_post_update`: End-of-update housekeeping: probes the ground when the moby is drawn and near
  `camera_transform_holostar` (probably the camera), ticks a timer and advances the saturating counter.
- `wave_enemy_fire`: Fires a projectile from each of the moby's joints 1 and 2, along the joint's first axis.

### Gameplay

`gameplay/aim_l23_cone_target_search.c`:

- `aim_l23_cone_target_search`: Auto-aim search: picks the damageable moby to aim at from a point, taking a very
  close one in front of the hero at once, otherwise the nearest one inside the aim cone with a clear line.

`gameplay/auto_l23_aim_find_target.c`:

- `auto_l23_aim_find_target`: Finds the moby to auto-aim at from `from` along `aim_dir`.

`gameplay/breakable_l23_prop_update.c`:

- `group_has_class_1d51`: Returns 1 if group `index` has a member whose class is 0x1D51, otherwise 0.
- `breakable_prop_spawn`: Spawns a moby of class 0x1C23 for group `group`, placed and scaled from the cuboid of the
  group's class 0x1D51 member, and writes color 0x80404080 into that class's data.
- `breakable_prop_draw_glow`: Draws a billboard at the moby's position plus a fixed offset scaled by the second pvar
  word, with a size that pulses on an 8-frame cycle.
- `vec_add_copy_003B9B88`: vec_add_copy_003B9B88(): d = a + b, then cd = *cs through the register b was loaded into
- `vec_sub_bq_003B9B88`: vec_sub_bq_003B9B88(): d = a - b, b loaded first through a TImode operand
- `falling_prop_init`: Initializes the falling prop from the cuboid of its group's class 0x1CCE member: copies its
  position and rotation, scales the moby by the cuboid's larger side, sets the surface height to 400.11 and enters
  state 1.
- `group_has_class_1cce`: Returns 1 if group `index` has a member whose class is 0x1CCE, otherwise 0.
- `vec_add_copy_003BA670`: Sets d to a + b (xyz) and copies the vector at `cs` to `cd`.
- `vec_sub_bq_003BA670`: Sets d to a - b (xyz), loading b first.
- `falling_prop_b_init`: Initializes the second kind of falling prop from the cuboid of its group's class 0x1CCF
  member: position, rotation, size, surface height 400.11, then state 1.
- `group_has_class_1ccf`: Returns 1 if group `index` has a member whose class is 0x1CCF, otherwise 0.
- `group_has_class_1cf8`: Returns 1 if group `index` has a member whose class is 0x1CF8, otherwise 0.
- `breakable_prop_b_spawn`: Spawns a moby of class 0x1C2A for group `group`, taking position, rotation and scale
  from the cuboid of the group's class 0x1CF8 member.
- `breakable_prop_b_draw_glows`: Draws five billboards at fixed local offsets on the moby, scaled by the second pvar
  word.
- `glow_l23_shot_spawn`: Spawns a glowing shot (class 0x1C43) at `pos` with velocity `velocity`, owned by `owner`
  and lasting 300 frames.
- `glow_l23_shot_draw`: Draws the glowing shot: four spinning billboards at its position and a beam along its
  velocity.

`gameplay/breakable_update_a.c`:

- `breakable_smoke_puffs`: Spawns 30 smoke puffs around the moby: `spread` is the horizontal radius, `height` the
  half-range of their height and `base` its center above the moby.

`gameplay/floor_switch_pressed.c`:

- `floor_switch_pressed`: Returns 1 when this moby (probably a floor switch) counts as pressed: its saved or unlock
  flag is already set, the hero has stood on it for two frames, or the hero or one of a few walker classes is touching
  it.

`gameplay/homing_shooter_update.c`:

- `homing_shooter_check_destroy`: Damage and proximity check of the homing shooter: it is destroyed when the hero or
  the moby in `holostar_boss_moby` comes within 4 units at about its height, or when hits use up its health at
  pvars+8.
- `homing_shooter_init`: Sets up the homing shooter: drops it to the ground, gives it 40 health, clears its timers,
  saves its position and moves to state 1.
- `homing_shooter_fire`: Fires a homing projectile at the hero from just above the shooter, along its yaw, and
  starts the pause before the next shot.
- `homing_shooter_explode`: Spawns the shooter's destruction explosion and plays its sound 0.
- `homing_shooter_mark_draw`: Draw callback: draws a flat quad at the destroyed shooter's position, turned with it
  and fading out between 32 and 40 units from the camera.
- `straight_shooter_check_destroy`: Damage and proximity check of the straight shooter: it is destroyed when the
  hero or the moby in `holostar_boss_moby` comes within 4 units at about its height, or when hits use up its health at
  pvars+8.
- `straight_shooter_init`: Sets up the straight shooter: drops it to the ground, gives it 40 health, clears its
  timers, saves its position and moves to state 1.
- `straight_shooter_fire`: Fires a straight projectile toward the hero's chest from just above the shooter, with a
  spray of ten particles, and starts the pause before the next shot.
- `straight_shooter_explode`: Spawns the straight shooter's destruction explosion and plays its sound 0.
- `straight_shooter_mark_draw`: Draw callback: draws a flat quad at the destroyed straight shooter's position,
  turned with it and fading out between 32 and 40 units from the camera.

`gameplay/navigation/path_measure_lengths.c`:

- `path_measure_lengths`: Measures a path: stores each segment's length and the total.
- `path_point_at_distance`: Writes to out the point distance units along the path, using the measured segment
  lengths.

`gameplay/unlock_by_level_visited.c`:

- `unlock_by_level_visited`: Returns 1 if `challenge_mode_active` does.

`gameplay/unlock_entries_refresh_any_holostar.c`:

- `unlock_entries_refresh_any_holostar`: same source as `menu_rows_refresh_unlocked_aquatos`

`gameplay/wave_enemy_path_target.c`:

- `wave_enemy_walk`: Walks the enemy towards target, taking a detour over path points when the direct line is
  blocked, turns it towards heading and tilts its body with its motion.
- `wave_enemy_die`: Kills the enemy: throws off its detachable parts, plays a sound, spawns an explosion and returns
  it to state 7 to await respawning.
- `wave_enemy_path_target`: Finds where to walk to reach *out: keeps it if the line is clear, otherwise replaces it
  with the visible point of path idx nearest to it, or with the last clear target.

### Hero

`hero/clank_holostar_flag_set.c`:

- `clank_holostar_flag_set`: Stores `value` in the byte D_L23_001DB8A4.

`hero/giant_clank_rider_update.c`:

- `giant_clank_rider_update`: Outside level 23, seats the hero's own moby on joint 5 of the controlled body and
  advances its animation 0x65; hides it while that body is hidden.
- `giant_clank_weapons_update`: Handles the weapons of body kind 2 (probably Giant Clank): triangle fires a special
  attack with a cooldown, and holding circle raises an arm animation layer and fires two shots at the auto-aim target
  every few frames.
- `hero_frame_update`: Runs one frame of the hero in this level: the shared animation, movement and camera steps
  plus the extra work for the body being controlled (1 is Clank, 2 probably Giant Clank).

`hero/giant_clank_shot_spawn.c`:

- `giant_clank_shot_spawn`: Spawns a class 0x100 moby that follows src, copying its rotation (or a fixed matrix
  while the hero state is 1) and placing it at pos at twice the computed scale, with a 125 timer.

`hero/hero_change_state_holostar_clank.c`:

- `hero_change_state_holostar_clank`: Puts the hero into a new state (action): sets its state type and movement
  values and, when animate is non-zero, starts its animation sequence.
- `hero_change_to_idle_holostar_clank`: Returns the hero to the idle state of the body he currently has (hero
  +0x25E4: 0, 1, 2 or 3; other values do nothing).

`hero/hero_collision_size_update.c`:

- `hero_collision_size_update`: Sets the target sizes of the hero's collision shape for the body and state, then
  eases the current values toward them.

`hero/hero_enter_body.c`:

- `hero_enter_body`: Switches control to another body: `body_kind` is the body kind, `moby` the moby to control and
  `state` the state to start in.

`hero/hero_handle_hit.c`:

- `hero_handle_hit`: Processes a hit on the hero moby: scales and applies the damage, picks a hurt state for the
  body being controlled and adds knockback.

`hero/hero_l23_wall_slide.c`:

- `hero_l23_wall_slide`: Stops the hero moving into walls: casts two lines ahead at different heights and, on a
  steep hit or material 8 or 12, removes the part of the velocity that points into the surface.

`hero/hero_leave_body.c`:

- `hero_leave_body`: Returns control to the hero's own body: removes the extra mobys of the body being left,
  restores the saved item, moves the hero moby to the hero position and normally restarts its state.

`hero/hero_rest_anim.c`:

- `hero_rest_anim`: Returns the animation id the hero should play at rest, which depends on the body being
  controlled, the held item (when `use_item_anim` is set) and whether health is low.

`hero/hero_transitions_clank.c`:

- `qcopy_4EAE60`: Copies one quadword (a 16-byte vector) from src to dst.
- `hero_transitions_clank`: This level's copy of `hero_transitions`: decides from input, ground and hits which state
  the hero goes to.

`hero/hero_update_state_holostar.c`:

- `hero_update_state_holostar`: Holostar Studios' copy of hero_update_state (`hero_update_state`), with extra states
  0x5A to 0x63 that are probably this Clank section's moves: runs the hero's current state (hero +0x25C4) for one
  frame, steering him, setting his target speed and velocity, picking animations, posing body joints and dealing
  attack damage as each state needs.

`hero/hero_update_timers_holostar_clank.c`:

- `hero_update_timers_holostar_clank`: The hero's per-frame upkeep: advances his frame counters, counts down his
  timers (Inferno Mode and the bolt multiplier among them, with warning beeps), and watches for a few conditions such
  as getting stuck or sinking out of the level.

`hero/unlock_state_rows_refresh_holostar_clank.c`:

- `unlock_state_rows_refresh_holostar_clank`: Refreshes the flag of every entry in the table at `unlock_state_rows`
  by its mode: all bits of a list, one bit, a global byte, or always on.

### Math

`math/group_random_moby_nearby.c`:

- `holostar_boss_move`: Moves the boss towards target in one of four movement modes, facing yaw.
- `holostar_boss_pick_path_goal`: Picks where to head on the way to goal.
- `holostar_boss_pick_point_off_hero`: Chooses a point to move to: the path node within max_dist of from, more than
  min_hero_dist from the hero and visible from the hero, nearest to from.
- `holostar_boss_reset_stage`: Resets the moby's fight stage (pvars+0x390) to 0.
- `holostar_boss_advance_stage`: Advances the boss fight by one stage when the current stage's condition is met:
  health falling below a fraction of the maximum, or the stage's enemy group being wiped out.
- `holostar_boss_debug_lines_draw`: Draws debug lines from the boss: to the hero (colored by whether it has line of
  sight), to its movement goal, to its aim point, and along its knockback direction.
- `arc_prop_init`: Sets up the destructible object: moves it onto the class 0x1D21 scenery instance of its group,
  takes its size, attaches its parts and enters state 1.
- `group_random_moby_nearby`: Returns a random moby from the given moby's group that is in a state below 3, is not
  skip and whose squared horizontal distance from it is under max_dist_sq; 0 if there is none.
- `arc_prop_arc_update`: Every 8 frames picks a new pair of nearby objects for the electric arc (usually continuing
  from the last end point) and sets up its curve and colors.
- `group_has_class_1d21`: Returns 1 if the placement group holds a scenery instance of class 0x1D21, else 0.
- `arc_prop_arc_draw`: Draw callback for the electric arc: draws the jagged curve and a flickering glow of random
  size and angle at each end.
- `arc_prop_diamond_draw`: Draw callback: draws a textured diamond just above the moby's position, turned with the
  moby.
- `enemy_1be3_stand`: Keeps the enemy standing where it is at its current heading (movement mode 0).
- `enemy_1be3_jump_step`: Moves the enemy along its jump arc towards the goal at pvars+0x320; progress is the
  fraction of the jump done, from 0 to 1.
- `enemy_1be3_sense`: Per-frame senses and damage for the class 0x1BE3 enemy: initializes it in state 0, handles
  hits, alerts the group, and looks for a target, dropping it again if the first sight line to it is blocked.
- `enemy_1be3_init`: Initializes the class 0x1BE3 enemy's pvars (default health 2, movement settings, home position)
  and starts it in state 4.
- `enemy_1be3_move`: Moves the enemy in the given mode: 0 turns in place to yaw, 1 and 2 walk towards target, 3
  follows a parabolic jump from where the mode began to pvars+0x320, with progress from 0 to 1.
- `enemy_1be3_attack_damage`: During frames 10 to 16 of the attack, applies damage along the line between joints 1
  and 2.
- `enemy_1be3_tick_timers`: Counts the enemy's age and ticks its three timers.
- `enemy_1be3_die`: Kills the enemy: scatters debris, records the kill, plays a sound, spawns an explosion and
  removes the moby.
- `enemy_1be3_group_alert`: For a moby with order 2, puts every class 0x1BE3 moby of its group into state 6, so the
  group reacts together.
- `enemy_1be3_group_release`: Puts every class 0x1BE3 moby of the group whose order byte is 1 into state 4.

`math/spline_flyer_update.c`:

- `spline_point_at_distance`: Writes to out the point at distance dist along spline idx.
- `spline_length`: Returns the total length of spline index, and stores the lengths of its first max segments in
  lengths when that is not null.
- `scorch_mark_draw`: Draw callback: draws a flat textured quad at the moby's position, lifted 0.02 and turned with
  the moby.
- `explosion_at_point`: Makes an explosion of the given scale at a position: starts a sound there (with
  `sound_set_pitch` applied to it when scale is over 1.5) and spawns the explosion, adding more to it for larger
  scales.
- `breakable_shrubs_init`: Finds the two shrub groups the moby manages, the first holding at least four shrubs of
  class 0xDB6 and the second at least four of class 0xD9D, stores their indices (or -1) in pvars and moves to state 1.
- `shrub_debris_spawn`: Spawns the loose moby that replaces a knocked-over shrub (class 0x1BD6 or 0x1BD7, chosen by
  the shrub's class), placed, scaled and colored, and throws it as debris with the given velocity and a small spin.
- `breakable_shrubs_draw`: Draw callback for the two shrub groups: a flat quad on each broken shrub of the first
  group, and a camera-facing quad in front of each still standing shrub of the second, colored by its class.
- `hanging_prop_init`: Sets up a breakable hanging prop: takes size, rotation and position from the highest tie of
  its group whose class is in the prop table, picks health by height, finds the shrub group lying around it and builds
  the list of attached objects.
- `tie_group_has_prop`: Returns 1 if tie group idx has a tie whose class is in the breakable prop table, else 0.
- `hanging_prop_dust_draw`: Draw callback for a falling or landed prop: draws a ring of tilted translucent quads
  around its rest position, just above the ground, with the alpha in pvars+0x2C.

### Movie

`movie/cutscene_beam_draw.c`:

- `cutscene_beam_draw`: Draws a beam of random width between the two points at `cutscene_beam_point_second_holostar`
  and `cutscene_beam_point_first_holostar`.

`movie/cutscene_effects_update.c`:

- `cutscene_effects_update`: Per-frame effects for the level's cutscene: adjusts the cutscene mobys by class (color
  pulses, flags, draw callbacks) and, in level 23, drives the joint trails, sparks and beam by cutscene time.

`movie/cutscene_joint_trails_update.c`:

- `cutscene_joint_trails_update`: Keeps a six-point position history for each of the moby's first nine joints.
- `cutscene_joint_trails_draw`: Draws a glowing arc along each of the nine joint position histories while the
  cutscene time is in [0x8E, 0xFA).

`movie/cutscene_screen_init_holostar.c`:

- `cutscene_screen_init_holostar`: Sets up cutscene globals; in level 23, when the word at D_L23_001E5DB0 is 0, it
  also calls `cutscene_screen_setup` on the data at `cutscene_screen_data_holostar`.

### Particles

`particles/particle_spawn_droplet.c`:

- `particle_spawn_droplet`: Spawns a type 0x32 particle at `position` moving with `velocity`, with a random starting
  rotation and spin.

`particles/particle_spawn_growing_holostar.c`:

- `particle_spawn_growing_holostar`: Spawns a type 5 particle at `pos` with color (r, g, b) that lasts `count`
  steps; `total` is divided evenly over those steps and `size` is its starting scalar.

`particles/particle_spawn_moby_link_holostar.c`:

- `particle_spawn_moby_link_holostar`: Spawns a type 0x1F particle that starts a quarter of the way from the
  target's position to `pos`, keeps `pos` and the target, and takes `color` as its color.

`particles/particle_spawn_on_joint_holostar.c`:

- `particle_spawn_on_joint_holostar`: Spawns a type 0x1A particle tied to `moby`, at joint `joint` pulled 0.4 units
  toward the point at `camera_position` (probably the camera), or at the moby's position if `joint` is -1.

`particles/particle_spawn_phased_spin_holostar.c`:

- `particle_spawn_phased_spin_holostar`: Spawns a type 0x7B particle at `position` with velocity `velocity` and size
  `size`, whose life is split into three phases of `phase1_frames`, `phase2_frames` and `phase3_frames` frames.

### Ui

`ui/fight_hud_create.c`:

- `holostar_fight_setup`: Sets the fight up: moves the mobys of four groups to the points chosen by the level's
  condition checks, empties the first group, resets the controller's variables and creates the HUD.
- `holostar_fight_enter_body1`: Gives the player control of the first linked moby (body kind 1, action 0x3F) and
  teleports the hero to it.
- `holostar_fight_enter_body2`: Gives the player control of the second linked moby (body kind 2, action 0x5A) and
  teleports the hero to it.
- `holostar_fight_hold_hero`: Puts the player into action 0x74 (probably a held, no-control state) and sets the
  controller's hold timer to the given number of frames.
- `holostar_fight_release_hero`: Ends the hold: if the player is in action 0x74, returns them to action 0x3F or 0x5A
  by the controller's phase, and clears the timer.
- `holostar_fight_camera_update`: Maintains the fight's camera override: creates it while the hero is in state 0x5F
  or the opponent is in its mode 3, fades its settings to -1 otherwise, and removes it once unused.
- `holostar_fight_voice_update`: Chooses the fight's voice lines from the hero's position, group progress, the
  opponent's state and the health difference, then starts the queued line when the voice stream is idle.
- `holostar_fight_timer_update`: Counts the controller's frame counter and hold timer, and ends the hold when the
  timer runs out.
- `fight_hud_create`: Creates the fight HUD: container 0x730000 with the two health panels and a third counter
  panel, with their models, sprites and number texts.
- `fight_hud_show`: Shows or hides the fight HUD.

`ui/fight_hud_update.c`:

- `fight_hud_update`: Per-frame update of the fight HUD: fills the bars and numbers from the hero's and the
  opponent's values, fades the opponent panel, and shows the third counter only while the opponent's count at
  pvars+0x388 is above zero.

`ui/fight_moby_set_destination.c`:

- `fight_moby_set_destination`: Gives the moby a new destination: stores pos in its pvars, sets the value to 2 and
  raises the flag.

`ui/unlock_entries_refresh_all_holostar.c`:

- `unlock_entries_refresh_all_holostar`: Refreshes the flag of every entry in the table at `unlock_entries_all` by
  its kind: a single bit or a list of bits in `popup_seen_bits`, or a value derived from `challenge_mode_active`
  (which also overrides the bit tests of kinds 0 and 1).

### Weapons

`weapons/charge_shot_cancel.c`:

- `charge_shot_cancel`: Releases owner's shot: stops the looping sound if owner is the hero, and removes the shot
  and its light if it is still in state 0 (charging).
- `charge_shot_exists`: Returns whether the owner has a live shot: the hero uses the slot
  `charge_shot_hero_moby_slot`, any other owner `charge_shot_other_moby_slot`.

`weapons/charge_shot_spawn.c`:

- `charge_shot_spawn`: Spawns the single moby of class 0x5F3 (probably a chargeable shot) for owner at pos, with a
  light, and records it in `charge_shot_hero_moby_slot`.
- `charge_shot_hold`: Spawns the shot if there is none, storing variant in its pvars, then moves it to pos and marks
  it as still being charged this frame.

`weapons/charge_shot_update.c`:

- `vec_add_ab_q`: vec_add_ab/vec_add_ba that also return the sum in its VU0 register, so that the caller stores it a
  second time with a plain vu0_q assignment, which the compiler emits as its own sqc2 (and may put in a delay slot, as
  retail's 0x30A1DC bc1t slot has it).

`weapons/holostar_projectile_spawn.c`:

- `blade_enemy_tick`: Per-frame housekeeping for a moby: while its byte is set and it is within 32 units of the
  point at `camera_transform_holostar` (probably the camera), probes the ground and sets byte +0x6F to 30.
- `holostar_projectile_spawn`: Spawns a projectile (class 0x1BC8) at pos with the given velocity, set to expire 150
  frames from now.
- `holostar_projectile_draw`: Draw callback for the projectile: a beam trailing back along its velocity and a glow
  at its position.
- `group_has_class_1ccc`: Returns 1 if the placement group holds a scenery instance of class 0x1CCC, else 0.
- `breakable_scenery_spawn`: Spawns the hit-taking moby (class 0x1BD4) for the class 0x1CCC scenery instance in the
  placement group: copies the instance's position and size, gives it full health and takes its color from the hero
  moby.
- `breakable_scenery_glow_draw`: Draw callback: draws a glow sprite above the moby, offset by the vector at
  `breakable_scenery_glow_offset` scaled by the moby's size.
- `holostar_boss_upkeep`: Per-frame upkeep of the boss: initializes it in state 0, takes damage (with a short
  immunity between hits), starts knockback after enough damage and death at zero health, notes whether the hero is in
  line of sight, and advances the fight stage.
- `holostar_boss_tick`: Per-frame counters for the boss: probes the ground while it is within 96 units of the point
  at `camera_transform_holostar` (probably the camera), counts its age and pvars+0x31C, and ticks the timer at
  pvars+0x330.
- `holostar_boss_init`: Initializes the boss: health (reduced by 10% per step of `holostar_fight_phase2_entries`,
  down to a quarter), movement and animation settings and its saved positions, then sets state 1.

`weapons/projectile_spawn.c`:

- `projectile_spawn`: Spawns a projectile moby (class 0xF5D) at pos with velocity dir, the damage read from arg and
  the given scale, oriented along its flight and the local up direction.
- `projectile_hit_test_holostar`: Projectile hit test for the segment from the given point to the moby's position,
  once it has travelled at least 1 unit.
- `projectile_draw_holostar`: Draw callback for the projectile: advances the trail's scroll phase and the distance
  travelled, draws three glows, and after 1 unit of travel three trail quads.
- `projectile_explode`: Spawns the projectile's small explosion at a point, with a random size between 0.8 and 1.2
  times scale.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 7797 | `slot_machine_update` | 42 |
| 7911 | `breakable_l13_update` | 15 |
| 6798 | `laser_l19_emitter_update` | 8 |
| 6828 | `func_L01_0033D390` | 7 |
| 7410 | `func_L01_003B1350` | 6 |
| 2404 | `gadgebot_update` | 4 |
| 7088 | `sliding_segments_switch_update` | 4 |
| 6787 | `floor_button_update` | 3 |
| 87 | `hero_character_trigger_update` | 1 |
| 3305 | `scenery_color_pulse_update` | 1 |
| 3833 | `hit_counter_update` | 1 |
| 6775 | `force_field_update` | 1 |
| 6816 | `lure_follower_update` | 1 |
| 6974 | `triggered_riser_update` | 1 |
| 6985 | `moby_hide_by_game_mode` | 1 |

1 more placed mobys have a class without an update function: scenery and marks for the code.
