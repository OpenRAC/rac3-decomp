# Vid-comic 4 (level 32)

The fourth vid-comic. It has the most own code of the vid-comics: a boss with an iris, bombs, blobs and objects that
drop.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/32_vidcomic_4/` (63 files: audio 1, camera 3, enemies 26, gameplay 15, moby 1, ui 4, vehicles 2, weapons 11).
The pvars of its classes are in [`include/pvars/vidcomic_4.h`](../../../include/pvars/vidcomic_4.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 6516 | `vidcomic4_ring_boss_update` | 5 | Update of the boss with six orbiting mobys: runs the handler for its moby state, then the one for its ring state (pvars +0x21C), then the part common to all. |
| 6609 | `vidcomic4_boss_update` | 1 | Update of the level's other boss, the one with a health bar and many attacks. |
| 7196 | `lobbed_bomb_update` | by code | Update of a lobbed projectile. |
| 7270 | `ride_platform_update` | 1 | Update of a large moving platform the hero can ride: runs the handler for its state (0 init, 1 falling, 2 to 4 moving, 5 waiting), then applies this frame's movement to what travels with it. |
| 7299 | `vidcomic_enemy_spawner_update` | 13 | Update of a vid-comic enemy spawner. |
| 7318 | `enemy_flock_update` | by code | Update of an enemy flock controller: forgets members that have been removed and counts the rest, removes itself once it is empty and no longer being fed, and otherwise pulls the members together. |
| 7554 | `flame_jet_update` | by code | Update of a flame jet: initializes it, then runs its warm-up (state 1) or burning (state 2) handler and queues its draw callback. |
| 7703 | `voice_line_controller_update` | 1 | Update of a voice-line controller: initializes it, starts the next requested line when no voice stream is busy and none of its own is playing, and watches the current one. |
| 7835 | `homing_orb_update` | by code | Update of a glowing orb that homes in on the hero: state 0 initializes it, 3 is its launch, 2 the chase and 1 its explosion. |

## How the parts work

### Audio

`audio/voice_line_controller_update.c`:

- `voice_line_controller_init`: Initializes the voice-line controller: clears its five request flags and the playing
  flag.
- `voice_line_controller_watch`: Clears the controller's playing flag once the voice stream is done, and starts a
  preloaded voice that is waiting.
- `voice_line_controller_request`: Asks the voice-line controller to play one of its lines: kinds 0 to 3 and 6 set a
  request flag, 4 and 5 do nothing.
- `voice_line_controller_play_next`: Plays the first pending voice line and marks the controller busy.

### Camera

`camera/ride_platform_streak_update.c`:

- `ride_platform_streak_update`: Particle update for a streak (two end points) on the platform: placed around the
  moby's point 0 on the first frame, then carried in x while its ends close in, with colors pulsing on the frame
  counter.

`camera/ride_platform_travel.c`:

- `ride_platform_fall`: State 1 of the platform: it falls under its own gravity, pitching with the fall, while
  effects continue.
- `ride_platform_travel`: States 2 to 4 of the platform.

`camera/ride_platform_wait_for_rider.c`:

- `ride_platform_wait_for_rider`: State 5 of the platform: it bobs in place with its idle sound and starts off
  (state 2) when the hero stands on it.

### Enemies

`enemies/enemy_flock_cohesion.c`:

- `enemy_flock_cohesion`: Pulls every flock member toward the members' average position, more strongly the further
  away it is, up to the flock's strength.

`enemies/enemy_flock_spawn.c`:

- `enemy_flock_spawn`: Spawns an empty enemy flock controller (class 0x1C96) at pos with the given pull strength and
  pull radius (defaults are used for values of 0 or less), and returns it.

`enemies/enemy_flock_update.c`:

- `enemy_flock_add`: Adds a member to the flock in its first free slot of 32; nothing happens if the flock is full.

`enemies/ride_platform_spawn_enemies.c`:

- `ride_platform_random_passed_mark`: Picks at random one of the platform's 16 x marks already passed.
- `ride_platform_smoke_particle_update`: Particle update for the platform's flying sparks or smoke.
- `ride_platform_spawn_enemies`: Every few frames, at a rate set by how far in x the platform is, spawns a vid-comic
  enemy in a free one of its 48 slots at the moby's point 1, using one of a spawner's path sets shifted by how far the
  platform has moved.

`enemies/vidcomic4_boss_pick_jump_target.c`:

- `vidcomic4_boss_pick_jump_target`: Picks the x the boss jumps towards (pvars +0xE0): the hero's x or a spot near
  one end of the arena, depending on the current mode, and notes its own height and the ground height.
- `vidcomic4_boss_pick_retreat_target`: Picks the x the boss walks to (pvars +0xE0), away from the hero: in mode 1 a
  random spot behind itself on the far side from him, otherwise the arena end opposite him.

`enemies/vidcomic4_boss_projectiles_draw.c`:

- `vidcomic4_boss_projectiles_draw`: Draw callback for the boss's thrown projectiles: forgets removed ones from the
  list of 32, then draws the rest in two passes with different textures and blending.
- `vidcomic4_boss_update_common`: Everything the boss does each frame whatever its state: takes hits and updates the
  three health bar sections and the phase, chooses the reaction, keeps the hero from walking through it, spawns a
  pickup on a timer, and records the hero's deaths so a retry gets an easier boss.
- `vidcomic4_boss_init`: Sets up the boss: its health from three sections (each reduced for earlier deaths), arena
  bounds, ground height, the linked mobys of classes 0x1B55, 0x184C and 0x1E17, two platform mobys, a particle emitter
  and an empty projectile list.
- `vidcomic4_boss_set_state`: Puts the boss into a state and starts the animation and animation speed that go with
  it.
- `vidcomic4_boss_iris_update`: Drives the iris transition moby at pvars +0x164: closes it gradually during the
  intro (mode -3) and opens it again in mode 1.
- `vidcomic4_boss_choose_attack`: Chooses the boss's next attack mode (pvars +0xF4) by weighted chance for the
  health phase, with separate weights for repeating the last one, and enters the first state of that attack according
  to where the hero is.

`enemies/vidcomic4_boss_sense_hero.c`:

- `vidcomic4_boss_sense_hero`: Refreshes the boss's view of the fight in its pvars: whether it is vulnerable, which
  way it faces, whether the hero is on that side and whether he is within melee range in x and height.

`enemies/vidcomic4_boss_state_leap_away.c`:

- `vidcomic4_boss_state_leap_away`: Boss state 4: a long leap to the far end of the arena, fading out on the way up
  and back in on the way down, with particles.
- `vidcomic4_boss_state_knockback`: Boss state 5, knocked back: slides away for a time set by the speed, then goes
  into a melee swing, early if the hero is already in range.
- `vidcomic4_boss_state_recover`: Boss state 6: waits for its timer while moving with collision.
- `vidcomic4_boss_state_jump`: Boss state 7, jump take-off: at a set animation frame it computes the vertical and
  horizontal speeds needed to reach the target x.
- `vidcomic4_boss_state_rise`: Boss state 8, rising: moves under gravity and goes to state 9 at the top of the jump
  or on a collision.
- `vidcomic4_boss_state_fall`: Boss state 9, falling and landing: falls with the animation matched to the height,
  damaging what it hits on the way.
- `vidcomic4_boss_state_projectile_sweep`: Boss state 11: fades in two mobys either side of it, then lobs
  projectiles from one of them in a sweep across the arena, fades them out and goes to state 12.
- `vidcomic4_boss_state_walk`: Boss state 13: walks to its target x, playing one of two walk animations by direction
  at a matching speed, and switches to the current attack's next state when the hero crosses over, comes into range or
  the target is reached.
- `vidcomic4_boss_state_chase`: Boss state 14: runs at the hero.
- `vidcomic4_boss_state_melee`: Boss states 15 and 16, the two melee swings: the entry state decides how many swings
  follow.
- `vidcomic4_boss_state_taunt`: Boss state 17, taunt: on entry it flags lines on the moby at pvars +0x184 (always
  the first time, later by chance), then waits out the animation, swinging if the hero comes into range.
- `vidcomic4_boss_state_turn`: Boss state 18: turns towards the hero or the arena's middle, braking as it goes, and
  once facing that way picks the state the current attack continues with.
- `vidcomic4_boss_state_intro`: Boss state 19, the intro: once the hero enters the cuboid at pvars +0xD8 it switches
  the camera weights, puts the hero in state 0x74, resets the health bar, starts the music and, after a delay, drops
  in (state 9).
- `vidcomic4_boss_state_bomb_row`: Boss state 21: spawns a row of class 0x1D82 mobys (probably delayed explosions)
  stepping across the arena, then goes to state 0x11 or chooses the next attack.
- `vidcomic4_boss_particle_update`: Update callback for the boss's particle emitter: on the first frame it places
  the particle at a random point on the boss's body with a random color and size, then drifts it with the boss's
  velocity, fades it out near the end of its life and pulses its alpha byte.

`enemies/vidcomic4_boss_state_wind_up.c`:

- `vidcomic4_boss_state_wind_up`: Wind-up states: moves the boss with collision and changes to the given state when
  the animation ends.
- `vidcomic4_boss_state_drop_object`: Boss state 1, the start of a new health phase: on entry it marks the phase as
  used and spawns a class 0x1E9B moby above the middle of the arena.
- `vidcomic4_boss_state_stand`: Boss state 2: stands and moves with collision until the animation ends, then chooses
  the next attack.
- `vidcomic4_boss_state_defeat`: Boss state 3, defeat: on entry it is thrown back in the direction it was hit, jumps
  in step with the animation, and once landed or finished freezes the animation and goes to state 0x42.

`enemies/vidcomic4_ring_boss_arc_particle_update.c`:

- `vidcomic4_ring_boss_arc_particle_update`: Particle update for an arc between two of the ring boss's orbiters.

`enemies/vidcomic4_ring_boss_draw.c`:

- `vidcomic4_ring_boss_draw`: Draw callback of the ring boss: draws the beam ribbons once
  `vidcomic4_ring_boss_beam_state_frames` minus pvars +0x78 is below `vidcomic4_ring_boss_beam_fire_frames`, then the
  strike effects.

`enemies/vidcomic4_ring_boss_glow_particle_update.c`:

- `vidcomic4_ring_boss_glow_particle_update`: Particle update for the ring boss: a new particle is tied to one of
  the six orbiters or to the boss itself, then each frame it is placed there with a color and size that change as it
  ages.

`enemies/vidcomic4_ring_boss_move_towards.c`:

- `vidcomic4_ring_boss_move_towards`: Moves the ring boss towards a point: splits the speed between the x and z
  velocity (pvars +0x60 and +0x68) by the direction to the target, then moves its sphere with collision.

`enemies/vidcomic4_ring_boss_pick_move_point.c`:

- `vidcomic4_ring_boss_pick_move_point`: Chooses the ring boss's next movement point (pvars +0x22A) among the four
  in pvars +0x90, avoiding the point and, with three or more, the current one.

`enemies/vidcomic4_ring_boss_pick_strike_point.c`:

- `vidcomic4_ring_boss_pick_strike_point`: Chooses the point the ring boss will strike and stores it at pvars
  +0x1C0.

`enemies/vidcomic4_ring_boss_set_orbiter_mode.c`:

- `vidcomic4_ring_boss_set_orbiter_mode`: Sets a mode and value in the pvars of each of the six orbiting mobys and
  points each one's direction vector towards the boss.
- `vidcomic4_ring_boss_place_orbiters`: Places the six orbiters evenly around the ring boss after advancing the
  ring's spin by a.
- `vidcomic4_ring_boss_ground_wave_step`: Advances the shock wave that spreads along the ground from the beam's
  strike point, one step each time its timer ends.
- `vidcomic4_ring_boss_cone_glow_draw`: Draws a two-layer glow cone at pos pointing along dir: a fan of length a and
  radius b in one color, then an inner one scaled by d in another.
- `vidcomic4_ring_boss_spark_burst`: Sprays a burst at a point: one flash moving roughly along dir, then count
  spinning sprites with randomized velocities and lifetimes.
- `vidcomic4_ring_boss_wave_front`: Draws and applies one front of the ground wave: if it is in view, damages
  whatever is there and throws several spark bursts from just above the point.
- `vidcomic4_ring_boss_strike_draw`: Draws the effects of the beam strike: a fading upward glow at the strike point
  for the first frames, then the ground-wave fronts moving out along x on the sides still going, each with a glow cone
  behind it.
- `vidcomic4_ring_boss_strike_light_spawn`: Spawns a light moby at a position from a template with fixed colors and
  falloff values.
- `vidcomic4_ring_boss_beam_update`: Computes the end points of the beam's three ribbons for this frame: they spread
  from the boss towards the strike point, clipped by collision, and narrow during the first and last parts of the
  attack (t runs from 0 to 1).
- `vidcomic4_ring_boss_beam_draw`: Draws the beam as three textured ribbons from the points computed for this frame,
  with texture coordinates scrolled by pvars +0x1D0 and stretched by each ribbon's length.
- `vidcomic4_ring_boss_strike_sparks`: Spawns sprite particles at the beam's strike point (pvars +0x1C0), scattered
  over a half disc and thrown upwards, faster nearer the middle.

`enemies/vidcomic4_ring_boss_set_ring_state.c`:

- `vidcomic4_ring_boss_set_ring_state`: Switches the ring boss's ring state (pvars +0x21C) and sets that state's
  timer and sound.

`enemies/vidcomic4_ring_boss_set_state.c`:

- `vidcomic4_ring_boss_set_state`: Puts the ring boss into a moby state.

`enemies/vidcomic4_ring_boss_state_beam.c`:

- `vidcomic4_ring_boss_state_beam`: Ring state 2, the beam attack: lengthens the beam towards its target, records
  where it strikes and spreads the ground wave from there, loops the beam's sound while it lasts and queues the
  drawing.

`enemies/vidcomic4_ring_boss_state_die.c`:

- `vidcomic4_ring_boss_state_die`: Ring boss death: on entry it triggers the orbiters that are on screen and removes
  the others, restores the camera weights, clears the two linked mobys' trigger flags and removes the boss.
- `vidcomic4_ring_boss_state_brake`: Ring boss moby state 1: brakes from full speed to zero over
  `vidcomic4_ring_boss_brake_frames` frames while heading for its movement point, and changes to moby state 2 once the
  ring is at rest (pvars +0x229).
- `target_pos_003A22E0`: Returns the position of the cuboid that is the ring boss's current movement point.
- `vidcomic4_ring_boss_state_fly`: Ring boss moby state 2: flies to its movement point.
- `vidcomic4_ring_boss_state_wait_for_hero`: Ring boss waiting state: once the hero enters the cuboid at pvars +0xEC
  it sets the camera weights, triggers the two linked mobys and starts flying.
- `elem_003A2468`: Returns entry n of a table of 0x20-byte records as a float pointer.
- `vidcomic4_ring_boss_set_camera_weights`: Switches the float weights in the pvars of the moby at pvars +0x218
  (probably the camera's): with a nonzero flag the entry whose index is is 1 and the entries named by the four indices
  are 0, and with zero the reverse.

`enemies/vidcomic4_ring_boss_state_orbit.c`:

- `vidcomic4_ring_boss_state_orbit`: Ring state that holds the six orbiters at full spin and radius.
- `vidcomic4_ring_boss_particle_update`: Particle update for one of the ring boss's emitters.

`enemies/vidcomic4_ring_boss_state_slow_spin.c`:

- `vidcomic4_ring_boss_state_slow_spin`: Ring state 1 of the boss with six orbiting mobys: slows the ring's spin as
  the state timer (pvars +0x220) runs down, keeping the radius, zeroes the orbiters' mode value, updates one particle
  emitter, and returns to ring state 0 when the timer ends.

`enemies/vidcomic4_ring_boss_state_spin_up.c`:

- `vidcomic4_ring_boss_state_spin_up`: Ring state 0: spins the ring up as the state timer runs, keeps the orbiters
  in their spinning mode, updates two particle emitters and then goes to ring state 3.

`enemies/vidcomic4_ring_boss_state_wind_up.c`:

- `emitter_003A09F0`: Updates the ring boss's particle emitter for the given moby.
- `vidcomic4_ring_boss_state_wind_up`: Ring state 3: over the state timer, moves the ring's spin and radius towards
  the beam attack's settings, updates the emitters and then starts ring state 2.

`enemies/vidcomic4_ring_boss_update_common.c`:

- `vidcomic4_ring_boss_update_common`: Per-frame update shared by the ring boss's states: keeps the orbiters tinted
  like the boss, and, while the camera weight is full, keeps the hero inside the view (resetting the fight if he drops
  out of the bottom).
- `vidcomic4_ring_boss_init`: Sets up the ring boss: fills its health from pvars +4, removes it if any linked point
  is missing (-1), clears the beam point tables, spawns the six orbiters, finds the moby of class 0x1B55 and registers
  its three particle emitters once per level.

### Gameplay

`gameplay/aim_l32_cone_target_search.c`:

- `aim_l32_cone_target_search`: from this repo's `aim_cone_target_search` (its twin)

`gameplay/flame_jet_burn.c`:

- `flame_jet_burn`: The burning state of the flame jet: plays its sound, damages along three upward lines, fills the
  column with fire particles, spins the base sprites and removes the moby when the timer ends.

`gameplay/flame_jet_warmup.c`:

- `flame_jet_warmup`: The warm-up state of the flame jet: spins the base sprites, keeps a sound looping and switches
  to burning when the timer runs out.

`gameplay/follow_coordinate_delta.c`:

- `follow_coordinate_delta`: Adds to *value the change in a followed coordinate since last time, and remembers the
  new coordinate in *last.

`gameplay/homing_orb_update.c`:

- `homing_orb_draw`: Draw callback of the homing orb: a sprite sized and rotated from its pvars.
- `homing_orb_init`: Initializes the homing orb: clears pvars, sets its size, marks no light or sound and sets up
  the shared particle emitter the first time.
- `homing_orb_spawn`: Spawns a homing orb (class 0x1E9B) at pos and returns it, or 0 if there is no free moby.
- `homing_orb_explode`: State 1 of the orb, its explosion: damages around it, stops its sound and light, and removes
  it after a short timer.

`gameplay/navigation/path_l32_point_at.c`:

- `path_l32_point_at`: Writes the point at t (0 to 1) along a smooth curve through a path's points to out, making up
  the missing neighbors at either end.

`gameplay/ride_platform_move.c`:

- `ride_platform_move`: Moves the platform for one frame: accelerates its vertical velocity toward a bobbing target
  height, braking as it nears it, pitches the model by the height error and moves it with collision.
- `ride_platform_effects_update`: Keeps the platform's particle emitters and looping sounds going according to how
  far in x it has travelled: one set past the first damage mark, another inside certain x ranges, and the default
  otherwise.
- `ride_platform_init`: Initializes the platform: reads the x positions of its marker cuboids into pvars, clears
  velocity and the carried mobys, remembers the start position and sets up the three particle emitters the first time.

`gameplay/ride_platform_update.c`:

- `ride_platform_damage_particle_update`: Particle update for the platform's exhaust or debris.

`gameplay/vidcomic/vidcomic_edge_bands_draw.c`:

- `vidcomic_edge_bands_draw`: Draws a textured band along the top and the bottom edge of the vid-comic view, just in
  front of the hero's plane; their height grows with the value at pvars +0xD0.

`gameplay/vidcomic/vidcomic_enemy_1946_init_vars.c`:

- `vidcomic_enemy_1946_init_vars`: Initializes the variables of a vid-comic enemy: random speeds, timers and size,
  and, when a pair of path shapes is given, 32 points blended between the two by a random wave.

`gameplay/vidcomic/vidcomic_enemy_1946_spawn.c`:

- `vidcomic_enemy_1946_spawn`: Spawns a vid-comic enemy of class 0x1946 at pos following the given path shapes,
  optionally overriding two settings.

`gameplay/vidcomic/vidcomic_enemy_spawner_init.c`:

- `vidcomic_enemy_spawner_init`: Initializes the enemy spawner.

`gameplay/vidcomic/vidcomic_enemy_spawner_update.c`:

- `ride_platform_carry_and_explode`: Carries the platform's enemies, and their paths, along by this frame's movement
  (in state 1 they are destroyed instead), then makes explosions and kicks the platform vertically as it crosses its x
  marks.

`gameplay/vidcomic/vidcomic_enemy_spawner_upkeep.c`:

- `vidcomic_enemy_spawner_upkeep`: Per-frame upkeep of the enemy spawner: color flash and hit cooldown timers,
  registers it in the list of mobys in view, and applies queued damage, switching to state 0x42 when health runs out.

`gameplay/vidcomic/vidcomic_l32_camera_update.c`:

- `vidcomic_l32_camera_update`: Computes the vid-comic camera position for this frame.

### Moby

`moby/moby_anim_reach_frame.c`:

- `moby_anim_reach_frame`: Eases the moby's animation speed towards the rate that would reach animation frame f in
  a1 ticks, limited to 0 to 2.

### Ui

`ui/menu_rows_refresh_unlocked_vidcomic4.c`:

- `menu_rows_refresh_unlocked_vidcomic4`: Sets the available flag of every entry in the table at `menu_rows`: true
  when its unlock bit (or any bit of its list) or flag is set, or in challenge mode.

`ui/menu_rows_refresh_unlocked_vidcomic4_forceable.c`:

- `menu_rows_refresh_unlocked_vidcomic4_forceable`: Sets the available flag of every entry in the table at
  `menu_rows_vidcomic4_forceable`: by one unlock bit, by all bits of a list, by a global flag or always, with
  D_001D9358_sda forcing it on.

`ui/unlock_entry_available_vidcomic_4.c`:

- `unlock_entry_available_vidcomic_4`: from `unlock_entry_available_crash_site`

`ui/unlock_menu_entries_refresh_unlocked_vidcomic4.c`:

- `unlock_menu_entries_refresh_unlocked_vidcomic4`: Refreshes the available flag of every entry in the table at
  `unlock_menu_entries` from its unlock condition: single bits, bit lists or other flags, mostly overridden by
  challenge mode.

### Vehicles

`vehicles/flame_jet_spawn.c`:

- `flame_jet_spawn`: Spawns a flame jet (class 0x1D82) at pos with a warm-up of the given number of frames, or the
  default when that is 0 or less, and returns it.

`vehicles/flame_jet_update.c`:

- `flame_jet_ribbons_draw`: Five fading ribbons of 16 vertices (positions, alpha gradient, scrolling UVs), each sent
  with `fx_strip`.
- `flame_jet_draw`: Draw callback of the flame jet: draws its ground sprites and, while it is burning, its ribbons.

### Weapons

`weapons/bomb_target_note.c`:

- `bomb_target_note`: Records id in the four-entry list of this frame's targets: first frees entries left from
  earlier frames, then takes the first empty one.

`weapons/flame_jet_ember_update.c`:

- `flame_jet_base_sprites_draw`: Draws the three spinning sprites at the base of the flame jet; during warm-up
  (state 1) they grow as the timer runs down.
- `flame_jet_ember_update`: Particle update for the flame jet's rising embers: starts near the moby with random
  upward and sideways speed, then slows, stops drifting sideways, spins and fades.
- `flame_jet_init`: Initializes the flame jet: random angles for the base sprites, no sound yet, and the ember
  emitter set up the first time.

`weapons/homing_orb_chase.c`:

- `homing_orb_chase`: State 2 of the orb, the chase: pulses its size, keeps its sound and light, accelerates toward
  the hero and moves with collision.

`weapons/homing_orb_spark_update.c`:

- `homing_orb_launch`: State 3 of the orb, its launch: on entry sets a timer and emits particles, pulses the size,
  keeps its sound and light, and starts the chase when the timer ends.
- `homing_orb_spark_update`: Particle update for the sparks swirling around the homing orb.

`weapons/lobbed_bomb_arc_point.c`:

- `lobbed_bomb_arc_point`: Writes the point of the projectile's arc at *progress: a straight line from start to end
  plus a parabolic rise in y and z.
- `lobbed_bomb_init`: Initializes the projectile: resets progress and spin, picks one of two colors at random, hides
  and silences the moby, and sets up the two shared particle emitters the first time.

`weapons/lobbed_bomb_burst_particle_update.c`:

- `lobbed_bomb_burst_particle_update`: Particle update for the burst made when the projectile lands.

`weapons/lobbed_bomb_landing_marker_draw.c`:

- `lobbed_bomb_landing_marker_draw`: Draws a spinning sprite at the end point of the projectile's arc, probably a
  landing marker.

`weapons/lobbed_bomb_trail_draw.c`:

- `lobbed_bomb_trail_draw`: Draws the projectile's trail: a 16-point ribbon along the last stretch of its arc,
  tapering round at the head, with a color that fades along it and a scrolling texture.
- `lobbed_bomb_offset_trail_draw`: Draws a second ribbon along the projectile's trail, offset in y by
  `lobbed_bomb_offset_trail_y_offset`, with its own width and texture coordinates that do not scroll.

`weapons/lobbed_bomb_trail_particle_update.c`:

- `lobbed_bomb_trail_particle_update`: Particle update for the projectile's trail.

`weapons/lobbed_l32_bomb_spawn.c`:

- `lobbed_l32_bomb_spawn`: Spawns a lobbed projectile (class 0x1C1C) that flies from start to end with the given arc
  height, and returns it, or 0 if there is no free moby.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 5618 | `sparkle_vanish_moby_update` | 40 |
| 6583, 6585 | `moving_l30_platform_update` | 18, 10 |
| 6833 | `func_L01_00516468` | 8 |
| 5751 | `vidcomic_weapon_pickup_update` | 7 |
| 3174 | `floating_attachment_moby_update` | 6 |
| 6960 | `vidcomic_triggered_emitter_update` | 6 |
| 6940 | `triggered_swing_update` | 2 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6834 | `bobbing_sparkle_object_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |
| 8029 | `vidcomic_titanium_bolt_update` | 1 |

1 more placed mobys have a class without an update function: scenery and marks for the code.
