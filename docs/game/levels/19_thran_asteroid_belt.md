# Thran Asteroid Belt (level 19)

Qwark's Hideout, an icy fortress on an asteroid. Soldiers, launchers that throw enemies, weather around the camera,
and a section that Clank plays alone.

Missions, by their texts on the disc **(data)**:

- Find Captain Qwark
- Unlock the Forcefield

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/19_thran_asteroid_belt/` (52 files: audio 1, camera 2, collision 1, effects 2, enemies 1, gameplay 17, hero 15, moby 1, movie 1, particles 1, system 3, ui 4, weapons 3).
The pvars of its classes are in [`include/pvars/thran_asteroid_belt.h`](../../../include/pvars/thran_asteroid_belt.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 1400 | `weather_update` | 1 | Per-frame update of the falling-particle weather around the camera: spawns drops in front of it and close to it, carried by the current drift and slower farther out, skipping those inside a shelter cuboid, and on most levels adds two further sets of particles. |
| 3330 | `lightning_barrier_update` | 12 | Update of a damaging beam between two points, each a moby or a cuboid: draws jagged curves and sparkles between them, loops a sound, and tests a collision line whose damage grows with the hero's maximum health, with a sound at most every 17 frames on a hit. |
| 3943 | `thran_skill_point_breakable_update` | 1 | Update of a destructible moby: once unlocked and hit by a suitable damage, from an attacker that is far away, unknown or in clear sight, it bursts into pieces and particles, awards skill point 0x16, and after 400 ticks restores the global it changed and is deleted. |
| 4732 | `camera_volume_trigger_update_thran` | 2 | Update for a camera-volume trigger: while the hero is inside the cuboid named in its pvars it adds a camera volume and fills it, and removes the volume once the hero leaves. |
| 6492 | `thran_weapon_character_update` | 1 | Update for a character the hero can talk to: interacting opens the weapon screen, a cutscene wait ends with the hero and the character moved to set points, and while idle it turns its head to the hero or to random points. |
| 6840 | `soldier_update` | 45 | Main update of an enemy soldier: after damage handling, reacts to being triggered and runs its state machine (waiting, following paths and patrol points, jumping, chasing, shooting and melee). |
| 7187 | `launched_enemy_update` | 60 | Main update of the class 0x1C13 enemy: waits dormant, is launched and lands, idles or patrols, approaches the target, strikes and leaps, and dies or returns home when its health is gone. |
| 7189 | `launcher_update` | 4 | Update of the launcher that fires enemies: waits to be activated, turns to its next aim point, fires a waiting group member with smoke, and when its health is gone smokes, changes color and explodes. |
| 7330 | `clank_section_controller_update` | 1 | Update of the controller of what is probably a Clank section. |
| 7331 | `floating_platform_update` | 11 | Update of what is probably a floating platform that hangs from supports. |
| 7351 | `breakable_hit_burst_update_thran` | 13 | When the moby takes a hit it throws debris along two of its matrix axes, plays its sound and is removed. |
| 7416 | `shuttle_platform_update` | 1 | Update of a moby that shuttles between its starting point and the cuboid in pvars+0x130, pausing at each end and looping a sound while it moves. |
| 7417 | `triggered_slider_update` | 2 | Update of a moby that slides between its placed position and a second one (a cuboid's, or a point below derived from the ground height) as it is triggered, over a set number of seconds, with a looping sound while moving and a motion record for whatever rides it. |
| 7521 | `breakable_wreck_swap_update_thran` | 18 | Update of a breakable enemy or object with health in pvars+0x30. |
| 7555 | `scripted_sequence_controller_update` | 1 | Update of the controller of a scripted sequence. |
| 7559 | `turret_l19_update` | 6 | Update of what is probably a turret that carries the moby named in pvars+0x114. |
| 7583 | `rotating_laser_update` | 18 | Update of a rotating laser emitter with up to four beams (pvars+8). |
| 7588 | `path_laser_update` | 3 | Update of a laser beam that steps along the point path in pvars+0: it spans one pair of consecutive points while on, for pvars+0x24 seconds each, and after the last pair goes off for pvars+0x28 seconds. |
| 7648 | `shot_update` | by code | Update of the shot: moves it by the velocity at the start of its pvars, tests for hits and removes it once it has hit or its timer at pvars+0x10 runs out. |
| 7655 | `bolt_purchase_point_update` | 1 | Update of a purchase point: while the hero stands in front of it, it offers something for 250,000 bolts and on confirmation triggers the moby named in its pvars. |
| 7696 | `platform_debris_update` | by code | Update of a piece broken off the platform. |
| 7776 | `teleport_pad_update` | 2 | Update of what is probably a teleport pad. |
| 7822 | `thran_breakable_update` | 36 | When the moby takes a hit it plays its sound, throws debris and particles, sets off a small explosion and is removed. |
| 7868 | `swivel_tracker_update` | 29 | Update of a swiveling moby: it sweeps left and right within a limit, and while the hero is near turns to face him as far as the limit allows, looping a sound whenever it turns. |
| 7917 | `thran_breakable_remains_update` | 34 | When the moby takes a hit it plays its sound, throws debris and particles, leaves a class 0x1EEE moby behind, sets off a small explosion and is removed. |
| 7964 | `level19_script_update` | 1 | Update of the level's script controller. |
| 8048 | `gadget_pickup_update` | 1 | Update of the pickup for item 0x23. |

## How the parts work

### Audio

`audio/soldier_voice_line.c`:

- `soldier_voice_line`: Plays a soldier's voice line unless the voice stream is busy: mode 0 alternates its two
  lines (at most every 1000 frames), mode 2 cycles through the five shuffled ones (every 500 frames), mode 1 plays
  nothing.
- `aim_L19`: Springs the moby's yaw toward the target position in its pvars, with the given spring gain and damping.
- `soldier_init`: Initializes a soldier: shuffles its five voice lines, sets its movement, health and reaction
  values, drops it to the ground, spawns its child moby (class 0x1D62) and picks the starting state.

### Camera

`camera/teleport_camera_request_exit.c`:

- `teleport_camera_request_exit`: from rac4-decomp's func_L00_0058E210

### Collision

`collision/cuboid_l19_random_edge_point.c`:

- `vsub_3C9F00`: Returns the VU0 difference of the vectors at a and b.
- `vadd_3C9F00`: Returns the VU0 sum of the vectors at a and b.
- `cuboid_l19_random_edge_point`: Writes to out a random point on a random edge of one of the faces of cuboid number
  cuboid_index.
- `cuboid_faces_draw`: Draws the six faces of the cuboid named in pvars+0 as textured quads. pvars+4 sets the alpha
  and how far the texture coordinates spread, pvars+0x10 is their rotation angle and pvars+0x1C their color.

### Effects

`effects/lightning_barrier_update.c`:

- `lightning_barrier_draw`: Draw callback for the beam above: draws the jagged curve stored at pvars +0x70.

### Enemies

`enemies/enemy_awaits_launch.c`:

- `launched_enemy_fly`: Moves the walker in mode 3: ballistic, using the velocity in its pvars and gravity.
- `launched_enemy_hits_and_target`: Per-frame hits, death and targeting for the class 0x1C13 enemy: handles damage,
  drops a target that is gone, and takes its assigned target or searches for one, losing it again if the first sight
  line to it is blocked.
- `launched_enemy_init`: Initializes a class 0x1C13 enemy: movement and reaction values, default health of 1, saved
  start and home positions, and a starting state chosen from the flags in its pvars.
- `launched_enemy_move`: Moves the enemy in a walker mode: 0 turns in place to heading, 1 and 2 step toward goal, 3
  flies with gravity.
- `launched_enemy_melee_hit`: Applies the melee hit: once the animation has reached the strike frame, damages what
  lies around the midpoint of a pair of joints chosen by pvar +0x41C.
- `launched_enemy_end_frame`: End-of-frame bookkeeping: probes the ground when near the point `game_cameras`
  (probably the camera), counts the state's age and ticks three timers.
- `launched_enemy_remove`: Ends a dead enemy: one flagged to respawn goes back to its home position in state 1, any
  other is removed.
- `launched_enemy_die`: Kills the enemy and adds it to the death list.
- `launched_enemy_wake_group`: Wakes the other class 0x1C13 enemies in the moby's group.
- `enemy_awaits_launch`: Returns 1 for a class 0x1C13 enemy in animation state 1, that is, one still waiting to be
  launched.
- `enemy_launch`: Launches a waiting enemy from a position with a velocity: resets its health and hit flags,
  restores its scale and collision, and sets state 5.
- `launcher_init`: Initializes the launcher: default health of 10, picks the first aim point, hooks its two turning
  joints and sets state 1.
- `launcher_next_aim`: Takes the next point of the launcher's path as its aim: sets the yaw toward it relative to
  the moby and a random pitch between 30 and 60 degrees.
- `launcher_count_waiting`: Counts the enemies in the launcher's group (pvar +0x80) that are still waiting to be
  launched.
- `launcher_find_waiting`: Returns the first enemy in the launcher's group that is still waiting to be launched, or
  0.
- `launcher_aim_debug_draw`: Debug-style draw callback for the launcher: colored beams for the wanted and current
  yaw and pitch, and one to the aim point.

### Gameplay

`gameplay/apply_spatial_trigger_object_settings.c`:

- `apply_spatial_trigger_object_settings`: Applies a spatial trigger's on or off actions to the moby at index.

`gameplay/auto_aim_find_target_thran.c`:

- `auto_aim_find_target_thran`: Picks the moby to aim at from a point: one close in front of the hero with a clear
  line, otherwise the nearest one within the range and cone limits.

`gameplay/catmull_rom.c`:

- `catmull_rom`: Catmull-Rom spline: the value at t (0 to 1) between p1 and p2, with p0 and p3 as the neighboring
  control points.
- `catmull_rom_vec3`: Catmull-Rom interpolation of the x, y and z of four points at t, written to out.
- `turret_l19_init`: First-frame setup of the turret: fills its health and pulse settings, snaps it to the ground
  along its up axis, finds where its aim point sits on that axis and hooks the two joint layers used for aiming.
- `turret_aim`: Aims the turret.
- `turret_update_mount`: Places the moby named in pvars+0x114 at an offset from joint 1 of the turret, turned to
  face the aim point, and marks the turret triggered while it is in state 4.
- `rotating_laser_init_curve`: Sets the jagged-curve settings (from pvars+0x300) used to draw the laser beams.
- `laser_end_sparks_spawn`: If the point is in view, spawns a sparkle there with a random size between min_size and
  max_size, and a second, smaller-starting one spinning the other way when second_life and second_colour are non-zero.
- `rotating_laser_draw`: Draw callback of the rotating laser: draws each beam when its end or the emitter is in view
  and throws sparks at its far end, less often the farther the hero is.
- `rotating_laser_cast_beams`: Computes the end of each laser beam: 10 units from the moby, each beam turned
  pvars+0xC degrees further than the last, cut short where it hits the world.

`gameplay/impact_burst_spawn_alt.c`:

- `impact_burst_spawn_alt`: Impact effect at a point: sparks thrown within 60 degrees of the direction to the
  camera, puffs of dark smoke and two glows.

`gameplay/level_unlock_available_thran.c`:

- `level_unlock_available_thran`: Returns 1 in challenge mode.

`gameplay/navigation/path_laser_update.c`:

- `path_laser_draw`: Draw callback of the path laser: draws its jagged beam.
- `damage_scale_for_armor`: Divides an amount of damage by a factor picked by the armor worn (0.33, 0.5, 0.67 or
  0.8; unchanged without armor), probably so that armor does not reduce it.

`gameplay/rain_drop_spawn.c`:

- `rain_drop_spawn`: Lands one drop, probably of rain, near pos: casts a ray down from the height map (or from pos)
  and spawns a ripple if it hits material 0, 3 or 4, otherwise a small splash whose alpha grows with the distance from
  the camera.

`gameplay/soldier_damage_update.c`:

- `soldier_late_update`: Late update of a soldier: keeps the child moby on it, leans three joints according to its
  velocity (or releases them when still), ticks timers and queues its glow drawing.
- `soldier_damage_update`: Per-frame damage and targeting for a soldier: takes hits, reacts to lost health with
  sounds, voice and parts breaking off, handles death, and finds a target.
- `soldier_pick_move_state`: Chooses the soldier's next movement state from its pvars (follow a path, patrol a
  route, or walk to a point) and switches to it.
- `soldier_path_to_target_clear`: Casts a line 3 units level toward the target from dz above the moby.
- `vadd_3B2370`: Returns the vector sum a + b.
- `soldier_smash_moby_ahead`: Looks 3 units ahead for a class 0x1CB7 moby (probably a crate) and smashes it into
  debris.
- `soldier_fire_shot`: Fires a projectile at the target, with occasional scatter, when the animation reaches frame 4
  and frame 12 in turn.
- `soldier_explode`: Destroys the soldier: explosion at joint 4, sound, gives up the firing turn, removes the child,
  throws off the remaining parts and counts it as killed.
- `soldier_line_of_fire_clear`: Returns 0 if the line from either of joints 2 and 3 to the target hits a class
  0x1AB8 moby other than the target, 1 otherwise.
- `soldier_break_off_part`: If part idx is still shown in the moby's part mask, hides it and throws it off as a
  debris moby with a random velocity.
- `soldier_break_off_all_parts`: Throws off every part still attached.
- `soldier_throw_off_most_parts`: Throws off every attached part except parts 0, 8, 9 and 10.
- `soldier_throw_off_random_part`: Throws off one randomly chosen part among the first count attached ones and plays
  a level sound; part 3 takes part 2 with it, and losing part 1 turns part 8 on.
- `soldier_break_parts_by_health`: Breaks off one random part for each of six health thresholds, spaced 13.3% of
  full health apart, that the drop from old to new health crosses.
- `soldier_wreck`: Lets a soldier survive a killing blow in a wrecked form: throws off most parts with an explosion,
  restores a tenth of its health and switches to state 0x1E.
- `soldier_glow_draw`: Draw callback: two billboard glows at the moby's joint 1.

`gameplay/thran_skill_point_breakable_update.c`:

- `thran_breakable_burst_particles`: Saves D_L19_001D7EC4, sets it to 0.99, and spawns 200 particles at random
  points above and around the moby, each with a random upward velocity.

`gameplay/update_spatial_trigger.c`:

- `update_spatial_trigger`: Update of a spatial trigger.

`gameplay/weather_pick_gust.c`:

- `weather_pick_gust`: Picks a new random horizontal drift and hold time for the level's falling-particle weather,
  and a particle count that grows with the drift's strength.
- `weather_ground_height`: Returns the height of the ground at position p: casts a collision line straight down from
  z = 400 to z = 90 and returns the hit's z, or 90 when nothing is hit.

`gameplay/weather_update.c`:

- `ScaleCount_00307548`: Reduces a particle count in proportion to the larger of the two fractions, weighted by
  `weather_thinning_weight`.

### Hero

`hero/clank_section_controller_update.c`:

- `clank_section_controller_init`: Clears the camera volume pointer and the two timers in the controller's pvars.
- `clank_section_start`: Starts the section: makes the hero Clank at the moby in pvars+0, teleports him to the
  cuboid in pvars+8, clears the trigger on the moby in pvars+0x20 and sends him one unit forward along the cuboid's
  yaw.
- `clank_section_finish`: Ends the section: restores the hero's character, loads level chunk 0, teleports him to the
  cuboid in pvars+0x1C and puts him in his idle state.

`hero/clank_section_moby_place_thran.c`:

- `clank_section_moby_place_thran`: Moves a moby to the given position and rotation and calls `lure_follower_init`
  on it; also restarts the state of the moby held at hero +0x1A50 and drops that reference.

`hero/gadget_pickup_update.c`:

- `gadget_pickup_start`: Begins the pickup sequence: places the hero 2.5 units in front of the saved point facing
  back at it, sets up the scripted camera to one side, moves the moby onto the hero and switches to state 2.

`hero/hero_body_collide_thran.c`:

- `hero_body_collide_thran`: Pushes the hero out of the world: moves him up by an offset that depends on his state,
  runs up to 8 sphere or capsule collision passes and moves him back.

`hero/hero_change_state_thran.c`:

- `hero_change_state_thran`: Changes the player's action, initializes its movement parameters and selects animation.

`hero/hero_floor_material_thran.c`:

- `hero_floor_material_thran`: Reacts to the floor material under the hero: clears the per-frame material flags,
  sets those for the current material (water, puddle, slide, lava, hazard and others), and changes his state where the
  material calls for it, hurting him on material 0x11 for an eighth of his maximum health.

`hero/hero_ground_probe_thran.c`:

- `hero_ground_probe_thran`: from rac2-decomp's func_L01_002B5218 (the hero's ground probe)

`hero/hero_handle_hit_thran.c`:

- `hero_handle_hit_thran`: Handles a pending hit on the hero.

`hero/hero_standing_on_moby_thran.c`:

- `hero_standing_on_moby_thran`: from rac2-decomp's func_L00_00324120, renamed, constants adapted

`hero/hero_time_to_land.c`:

- `hero_time_to_land`: Predicts how many frames the airborne hero has left before reaching a height or surface under
  the given gravity, and returns frames unchanged when it cannot tell.

`hero/hero_transitions_asteroid.c`:

- `qcopy_4F9D80`: Copies one 16-byte quadword from src to dst.
- `hero_transitions_asteroid`: This level's copy of `hero_transitions`: decides from input, ground and hits which
  state the hero goes to.

`hero/hero_update_collision_capsule_thran.c`:

- `hero_update_collision_capsule_thran`: Picks the target size of the hero's collision capsule from his body kind
  and state, then eases the capsule's top, bottom and radius towards it.

`hero/hero_update_state_thran.c`:

- `hero_update_state_thran`: Thran's copy of hero_update_state (`hero_update_state`), without some of its states:
  runs the hero's current state (hero +0x25C4) for one frame, steering him, setting his target speed and velocity,
  picking animations, posing body joints and dealing attack damage as each state needs.

`hero/launched_enemy_stand.c`:

- `launched_enemy_stand`: Moves the walker in mode 0: in place, turned to its current heading.

`hero/thran_weapon_character_update.c`:

- `thran_weapon_character_big_head`: In phase 2 with the cheat byte `cutscene_joint_scale_enabled` set (probably big
  heads), attaches a joint layer scaled 2.75 on joint 1 to a listed moby of the same class as this one, using one
  static layer record.
- `aim_3A9788`: hb is the hero base, passed in so that it stays one short-lived temp (retail rebuilds it as the
  position pointer minus 0x80) instead of folding into the position pointer's offsets.

### Moby

`moby/moby_burst_debris_thran.c`:

- `moby_burst_debris_thran`: Throws the pieces (bangles) of a moby apart: clears its bangle mask and spawns a debris
  drop for each piece set in piece_mask except skip_piece, with a random velocity, spin and gravity taken from the
  given ranges.

### Movie

`movie/cutscene_noise_effect_setup_thran.c`:

- `cutscene_noise_effect_setup_thran`: Sets up this level's in-scene screen effect.

### Particles

`particles/particle_spawn_type_60_thran.c`:

- `particle_spawn_type_60_thran`: Spawns a particle of type 0x60 at position with the given velocity, a random size
  and roll, and a lifetime of life frames scaled by 5/6.

### System

`system/teleport_dissolve_update.c`:

- `teleport_hero_fade_add`: Adds delta to the byte (probably opacity) of the hero's moby and of up to 21 other mobys
  referenced from the hero block, in seven groups of three.
- `teleport_dissolve_update`: Spawns two particle sprites on each sample point taken from the hero's moby.
- `teleport_dissolve_draw`: Draw callback: a scrolling beam from the hero's position 2 units upward and, in phase 2,
  three quads of the pvar half-size around the hero, two of them turning in opposite directions.

`system/teleport_pad_draw_beams.c`:

- `teleport_pad_draw_beams`: Draw callback of the pad: two scrolling beams rising from it along the level's up
  direction.
- `teleport_pad_draw_fans`: Draws two counter-turning fans of strips around the pad, brighter the longer it has been
  active.
- `swivel_apply_yaw`: Rebuilds the moby's matrix axes by turning the direction about its up axis by the yaw, in
  degrees.
- `thran_particle_burst_spray`: Sprays two bursts of particles from a point of the moby in random directions below
  its up axis, counts down pvars+4 and sets a new random delay of 90 to 180 ticks (at 60 a second) in pvars+0.

### Ui

`ui/floor_button_pressed.c`:

- `floor_button_pressed`: Tells whether a floor button counts as pressed: by its saved progress flag or a global
  flag, by the hero standing on it, or by one of a few moby classes using it as its ground.

`ui/menu_unlock_rows_refresh_any_bit_thran.c`:

- `menu_unlock_rows_refresh_any_bit_thran`: Refreshes the unlocked flag of each entry in a table ended by a zero
  first word.

`ui/menu_unlock_rows_refresh_override_thran.c`:

- `menu_unlock_rows_refresh_override_thran`: Refreshes the unlocked flag of each entry in a table ended by a zero
  first word.

`ui/menu_unlock_rows_refresh_thran.c`:

- `menu_unlock_rows_refresh_thran`: Refreshes the unlocked flag of each entry in a table ended by a zero first word.

### Weapons

`weapons/laser_l19_beam_trace.c`:

- `qcopy_0035A178`: Copies a quadword (16 bytes) from src to d.
- `laser_l19_beam_trace`: Traces beam k of a laser emitter for this frame: clips it against the Refractor's sphere
  and follows it through collision hits, lighting laser receivers, shutting off relays, passing through some targets
  and hurting others.

`weapons/shot_update.c`:

- `shot_spawn`: Spawns a shot (class 0x1DE0) at pos flying along dir, with its muzzle particles.
- `shot_hit_test`: Tests the shot's path from its old position for a hit.
- `shot_draw`: Draw callback of the shot: three camera-facing quads at random rolls and, once it has flown more than
  one unit, three scrolling trails.
- `impact_burst_spawn`: Impact effect at a point: sparks thrown within 60 degrees of the direction to the camera,
  puffs of dark smoke and two glows.

`weapons/soldier_may_fire.c`:

- `soldier_may_fire`: Returns 1 when the moby holds its group's firing turn (byte +0xBC is 0) and its shot cooldown
  (pvar +0x38C) has run out.
- `soldier_take_fire_turn`: Takes the firing turn for the moby's group: flags every member through
  `alert_group_e81e0`, then clears the moby's own byte +0xBC.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 502, 503, 505, 511 | `crate_update` | 223, 13, 28, 1, 64, 12 |
| 6798 | `laser_l19_emitter_update` | 31 |
| 6828 | `galactic_ranger_shot_expire` | 12 |
| 805 | `checkpoint_moby_update` | 7 |
| 2000 | `func_L01_003B1350` | 7 |
| 6752 | `shifted_moby_slide_back_update` | 7 |
| 6775 | `force_field_update` | 7 |
| 4545 | `laser_emitter_update` | 6 |
| 6576 | `layered_water_update_l02` | 6 |
| 6787 | `floor_button_update` | 6 |
| 2404 | `gadgebot_update` | 5 |
| 3546 | `area_switch_update` | 4 |
| 758, 803 | `linked_hidden_object_update` | 2, 1 |
| 3168 | `teleporter_pad_l02_update` | 3 |
| 6603 | `searchlight_drone_update` | 3 |
| 7088 | `sliding_segments_switch_update` | 3 |
| 7350 | `cuboid_mover_update` | 3 |
| 11 | `vendor_update` | 2 |
| 2418 | `breakable_container_update` | 2 |
| 3833 | `hit_counter_update` | 2 |
| 7415 | `cuboid_field_update` | 2 |
| 87 | `hero_character_trigger_update` | 1 |
| 258 | `UpdateSpatialTrigger` | 1 |
| 1134 | `titanium_bolt_update` | 1 |
| 1322 | `func_L01_0033D390` | 1 |
| 2871 | `water_surface_update` | 1 |
| 3305 | `scenery_color_pulse_update` | 1 |
| 3950 | `cutscene_trigger_update` | 1 |
| 5670 | `hover_ride_update` | 1 |
| 6805 | `sliding_segments_update` | 1 |
| 6952 | `proximity_hazard_update` | 1 |
| 7123 | `lure_follower_update` | 1 |
| 7137 | `lift_l13_update` | 1 |
| 7503 | `phoenix_collectible_b2_update` | 1 |
| 7549 | `func_L01_005195E0` | 1 |
| 7586 | `vidcomic_level31_update_stub` | 1 |
| 8027 | `camera_steer_zone_update` | 1 |

77 more placed mobys have a class without an update function: scenery and marks for the code.
