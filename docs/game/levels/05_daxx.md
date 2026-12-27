# Daxx (level 5)

The Research Facility on Daxx, a weapons base over the sea. The hero gets in past turrets and collapsing structures,
finds the video of Courtney Gears and fights a flying boss on the way out.

Missions, by their texts on the disc **(data)**:

- Infiltrate the Weapons Facility
- Explore the Docks

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/05_daxx/` (34 files: camera 3, effects 1, enemies 6, gameplay 13, moby 3, movie 3, particles 1, ui 2, weapons 2).
The pvars of its classes are in [`include/pvars/daxx.h`](../../../include/pvars/daxx.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2800 | `camera_l05_zone_update` | 5 | Update of a camera zone moby. |
| 3111 | `help_zone_update` | 1 | Update of a help message trigger. |
| 5623, 5761 | `triggered_explosive_update` | 95, 30 | Update of an explosive moby. |
| 5653 | `swaying_spinner_update` | 1 | Update of a swaying moby with a spinning joint. |
| 5694 | `breakable_spinner_update` | 12 | Update of a breakable spinning moby. |
| 5723 | `breakable_bolt_crate_update_daxx` | 12 | Update of a breakable object: when hit it plays its sound, throws debris, drops bolts and is removed. |
| 5734 | `teleporting_shooter_update` | 4 | Update of an enemy that teleports in and fires sweeping shots while moving along the spline at pvars+0x54. |
| 5764 | `toppling_structure_update` | 13 | Update of a structure made of this moby and up to five linked pieces that topples when triggered. |
| 5765, 5766, 5767, 5769 | `four_attachment_moby_update_daxx` | 13, 13, 13, 13 | Update of a moby with four attachments: on its first frame it builds their transforms, sets a byte on each and moves to state 1. |
| 5788 | `lobbed_l05_shot_update` | by code | Update of the lobbed shot (class 0x169C): it flies along a cubic curve to its end point, trailing smoke and testing for collisions. |
| 5823 | `tether_link_update` | 6 | Update of a moby placed between the two mobys linked in its pvars. |
| 5839 | `moby_rise_update` | 1 | Update of a rising moby: in state 2 it accelerates its height toward the goal while holding a looping sound, then stops the sound and moves to state 3. |
| 6675 | `orbit_boss_update` | 1 | Update of a flying boss (class 0x1A13, probably Daxx's) that circles the arena: it starts the fight when the hero enters its cuboid, cycles between beam sweeps and volleys of lobbed shots, gains phases as its health drops, and on death explodes, sets its progress flag and saves a checkpoint. |
| 7274 | `level_voice_triggers_update` | 1 | Plays the level's voice lines and help messages: fixed lines when the hero first enters some cuboids, a rotating set of five with a cooldown in another, and a help message after repeated deaths. |
| 7744 | `breakable_wreck_1e42_update` | 14 | Update of that breakable object: destroys it when a hit is queued on it. |
| 7760 | `breakable_wreck_1e51_update` | 8 | Update of that breakable object: destroys it when a hit is queued on it. |
| 7773 | `breakable_wreck_1e5e_update` | 28 | Update of a breakable object: when hit it throws debris, spawns a moby of class 0x1E5E, sprays particles, explodes at a point on the object, drops bolts and is removed. |
| 7812 | `breakable_wreck_1e85_update` | 12 | Update of another breakable object: when hit it throws debris, spawns a moby of class 0x1E85, sprays particles, explodes, drops bolts and is removed. |
| 7846 | `daxx_wreck_update` | 3 | State machine of a destructible moby: waits for a hit and blows up, adds the smoke cloud on the next step and is removed on the one after. |
| 7847 | `daxx_wreck_point_smoke_update` | by code | In state 0, smokes from three points on the moby, each for its own time, then moves to state 1. |
| 8057 | `item_l05_pickup_update` | 1 | Update of the pickup for item 0x1D: it hovers and turns until the hero comes within 3 units, runs the pickup scene, gives the item and shows the messages, then is removed. |
| 8073 | `linked_hidden_collision_update_daxx` | 1 | Keeps this hidden moby's collision in step with the moby its first pvars word names: off while that moby's byte +0xBC is set, otherwise the class default. |

## How the parts work

### Camera

`camera/camera_request_state.c`:

- `camera_request_state`: Requests a new camera state for one view.

`camera/camera_status_flags.c`:

- `camera_status_flags`: Returns status bits for the camera of one view: 1 when its requested change has finished or
  it has settled on the goal point, 4 when it has stopped short of the goal during a blend, and 2 added while a blend
  is running with byte +0x89 set.

### Effects

`effects/explosion_l05_burst_spawn.c`:

- `explosion_l05_burst_spawn`: Spawns the flames, the explosion and the sparks of a burst at `position`.

### Enemies

`enemies/orbit_boss_beams_draw.c`:

- `green_003B21A8`: Returns the green byte of a random number from lo to hi, in place.
- `blue_003B21A8`: Returns the blue byte of a random number from lo to hi, in place.
- `colour_003B21A8`: Returns color c with random green and blue parts from the two ranges added.
- `orbit_boss_beams_draw`: Draw callback: draws each switched-on boss beam from its joint to the stored end point,
  with flickering colors.
- `orbit_boss_thrusters_emit`: Emits the boss's five thruster flames from offsets in its own frame, mirrored left to
  right.
- `thruster_l05_flames_spawn`: Spawns 4 to 8 flame particles at p, heading within 30 degrees of the given yaw and of
  level, with sizes multiplied by size_scale.

`enemies/orbit_boss_death_glow_draw.c`:

- `orbit_boss_death_glow_draw`: Draw callback for the boss's death: two fading glow squares around it that grow as
  the progress value at pvars +0x29C approaches 0.95.
- `orbit_boss_death_glow_square_draw`: Draws one textured square of half-size scale, turned by rx and ry relative to
  the moby's orientation and set back 1.8 units along its third axis.
- `orbit_boss_death_flash_draw`: Draw callback for the final flash of the boss: a quickly growing, fading square
  with a rotating texture, followed by a second additive-looking layer.
- `orbit_boss_pick_attack`: Picks the boss's next attack at random and switches to its state (9, 12 or 15).
- `floor_button_is_pressed`: Returns 1 once this moby counts as pressed: its saved progress flag or save byte is
  set, the hero is standing on it, or a walker of one of five classes rests on it.

`enemies/orbit_boss_frame_update.c`:

- `orbit_boss_frame_update`: Per-frame work of the orbiting boss: keeps its loop sound on while it is shown, takes
  hits, updates targeting and joint layers, shows its health gauge during the fight and emits its thruster flames.
- `orbit_boss_init`: First-frame setup of the orbiting boss: initial orbit radius and height, health, phase 1 and
  timers; hides it and its third child moby without collision, then moves to state 1.
- `orbit_boss_take_damage`: Applies a queued hit to the orbiting boss: flashes it, lowers its health (not for hit
  type 10), records how many thrusters sputter, raises the phase at each quarter of health lost and switches to the
  death state at zero.

`enemies/orbit_boss_in_view.c`:

- `orbit_boss_in_view`: Returns 1 if either the orbiting boss or the point on its orbit that it is heading for is
  within half the camera's field of view, seen from above.
- `orbit_boss_move`: Moves the orbiting boss one frame: turns it around the arena center toward its goal angle,
  eases radius and height, banks it into the turn and faces it at the center.

`enemies/orbit_boss_pick_goal.c`:

- `orbit_boss_pick_goal`: Picks where the orbiting boss flies next: a random direction inside the camera's view is
  followed to the orbit circle, falling back to a random angle.

`enemies/orbit_boss_snap_to_goal.c`:

- `orbit_boss_snap_to_goal`: Puts the orbiting boss's radius, height and angle straight at their goals and faces it
  at the arena center.

### Gameplay

`gameplay/aim_l05_cone_target_search.c`:

- `aim_l05_cone_target_search`: from this repo's `aim_cone_target_search` (its twin)

`gameplay/breakable_spinner_update.c`:

- `teleporting_shooter_step_passed`: Returns whether the hero has passed trigger step a1 of the moby: he is in the
  step's cuboid, he has left the step's moby after being attached to it in state type 0xE, or it is his ground moby.
- `teleporting_shooter_face_target`: Sets the moby to half its class scale and turns its yaw smoothly towards the
  point at pvars+0x30.
- `teleporting_shooter_is_preferred_target`: Returns 1 for a moby of class 0x1684, or of class 0x15F7 whose
  pvars+0x70 is not -1; otherwise 0, also for a null pointer.
- `teleporting_shooter_find_target`: Searches the moby group at pvars+0x50 for something to aim at near the point.
- `teleport_flash_draw`: Draw callback for the teleport flash: a spinning quad facing the camera that swells and
  fades with the timer at pvars+0xBE.
- `thruster_flames_spawn`: Spawns the moby's thruster flames from five points across its back, mirrored left and
  right, each with its own size.
- `thruster_flame_burst`: Spawns 4 to 8 orange flame particles at the point, thrown within 30 degrees of the yaw,
  scaled by size.

`gameplay/breakable_wreck_1e51_destroy.c`:

- `breakable_wreck_1e51_destroy`: Destroys a breakable object: sound, debris, a moby of class 0x1E51 in its place,
  falling particles, an explosion and bolts, then removes the original.
- `side_jet_emitter_spray`: Sprays particles to both sides of the moby along its own axes, then stores a random wait
  of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word.

`gameplay/breakable_wreck_1e5e_update.c`:

- `jet_emitter_spray`: Sprays particles to both sides of the moby from a point above its origin, then stores a
  random wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word.

`gameplay/toppling_structure_update.c`:

- `toppling_structure_init`: On the first frame (state 0) of the toppling structure: sets mode bit 0x100, clears the
  six burst counts, marks all five pieces as standing and moves to state 1.
- `toppling_piece_move`: Turns a falling piece's three basis rows by the angle about the structure's spin axis
  (pvars+0x30) and moves it by the step vector.
- `toppling_piece_burst`: Throws up one burst of debris from a falling piece, with a sound before the first.
- `toppling_structure_debris_spray`: Spawns 80 to 110 particles just ahead of a piece along its third basis row,
  flung out and upward at random; some are a larger, dimmer gray kind.
- `toppling_structure_smoke_puffs`: Spawns 12 to 15 gray flame-type particles around the piece, drifting slowly
  outward, at a fixed height of 20.85.

`gameplay/unlock_by_level_visited_daxx.c`:

- `unlock_by_level_visited_daxx`: Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on a
  saved byte; an id listed in the table needs its flag index to equal extra_flag or its flag byte to be set; other ids
  are not available.

`gameplay/unlock_entries_refresh_any_daxx.c`:

- `unlock_entries_refresh_any_daxx`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

`gameplay/unlock_entries_refresh_forced_daxx.c`:

- `unlock_entries_refresh_forced_daxx`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

### Moby

`moby/moby_group_find_near_point.c`:

- `moby_group_find_near_point`: Walks the moby group named in the boss's pvars and returns the first member that
  exists, is not dead or triggered and lies within 2.2 units of the point horizontally, or 0.
- `orbit_boss_beams_trace`: For each of the boss's two beams that is switched on, casts a 30-unit line from the
  joint, stops it at what it hits, damages the hit moby if it is shown on screen, and stores the end point for
  drawing.
- `orbit_boss_joint_index`: Returns the joint index for one of the boss's sides (0 or 1) and a joint kind: kind * 2
  + side.
- `orbit_boss_warp_draw`: Draw callback for the boss's warp shimmer: a distortion disc that fades in and out over
  the timer.

`moby/moby_spawn_wreck_copy.c`:

- `moby_spawn_wreck_copy`: Spawns a moby of class arg1 at the source's position with matching relative scale and the
  source's rotation, half the time flipped about its first axis.
- `breakable_wreck_1e42_destroy`: Destroys a breakable object: sound, debris, a copy of class 0x1E42 left in its
  place, a spray of particles, an explosion and bolts, then removes the original.
- `scatter_jet_emitter_spray`: Sprays two particles from a random offset of up to half a unit in x and z, then
  stores a random wait of 90 to 180 sixtieths of a second (in 50 Hz frames) in the first pvars word.

### Movie

`movie/daxx_cutscene_screens_update.c`:

- `daxx_cutscene_screens_update`: Sets up the screen quads for the scenes of level 5: depending on which of three
  scenes is playing and its current frame, chooses the picture and noise to show and hands them to the quad routine.

`movie/daxx_cutscene_update.c`:

- `daxx_cutscene_update`: Per-frame hook for the level's cutscenes: applies class-specific effects to the scene's
  mobys (flags, color pulses, draw callbacks) and runs an extra lighting step in scene 4 of level 5.

`movie/daxx_wreck_blow_up.c`:

- `daxx_wreck_blow_up`: Blows up a moby: sound, debris pieces chosen by the mask, a copy of class wreck_class if not
  0, an explosion above its origin scaled with the moby, and bolts.
- `daxx_wreck_smoke_burst`: Puts up a cloud of smoke puffs around a point above the moby; their number (100 times
  the scale) and spread grow with its scale.

### Particles

`particles/particle_spawn_rippling_drift_daxx.c`:

- `particle_spawn_rippling_drift_daxx`: Spawns a particle that drifts, grows from size_start to size_end and steps
  its alpha from alpha_start toward alpha_end over its lifetime, which is rounded to whole alpha steps.

### Ui

`ui/unlock_entries_refresh_all_daxx.c`:

- `unlock_entries_refresh_all_daxx`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

### Weapons

`weapons/fire_bursts_near_moby.c`:

- `fire_bursts_near_moby`: When the spot is in view, sets off two fire bursts around a random point near the moby.

`weapons/lobbed_l05_shot_update.c`:

- `lobbed_shot_spawn`: Spawns a lobbed shot from start to end that takes flight_frames frames, shaping the two
  control points of its curve from the horizontal and vertical offsets.
- `lobbed_shot_marker_draw`: Draw callback of the lobbed shot: draws a spinning square around its end point, whose
  size is fixed and whose color blends as the shot gets closer.
- `moby_links_init`: On the first frame, turns the two moby indices in the pvars into moby pointers at +8 and +0xC
  (0 for index -1) and moves to state 1.
- `moby_rise_init`: First-frame setup of the rising moby: the goal height is the current height plus the rise in its
  pvars, with no speed and no sound yet; moves to state 1.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 505, 511 | `crate_update` | 323, 16, 1, 1, 42, 21 |
| 5690, 7553, 7558 | `container_update` | 2, 30, 21 |
| 5669 | `soldier_bot_update` | 42 |
| 6619 | `florana_flyer_update` | 38 |
| 7132 | `zapper_enemy_update` | 26 |
| 758, 803 | `linked_hidden_object_update` | 6, 15 |
| 5639 | `timed_lowering_switch_update` | 15 |
| 3174 | `floating_attachment_moby_update` | 13 |
| 5675 | `sharpshooter_update` | 13 |
| 5770 | `galactic_ranger_shot_expire` | 13 |
| 7906 | `breakable_update` | 12 |
| 5677, 5692, 5693 | `breakable_parts_update` | 4, 3, 3 |
| 7176 | `machine_gun_enemy_update` | 9 |
| 3171 | `bank_reward_trigger` | 8 |
| 3546 | `area_switch_update` | 8 |
| 5656, 5738, 5741 | `cuboid_mover_update` | 5, 2, 1 |
| 7572 | `rail_group_update` | 7 |
| 2000 | `func_L01_0033D390` | 6 |
| 805 | `checkpoint_moby_update` | 4 |
| 3168 | `teleporter_pad_l02_update` | 4 |
| 11 | `vendor_update` | 3 |
| 3950 | `cutscene_trigger_update` | 3 |
| 6787 | `floor_button_update` | 3 |
| 6880 | `ring_game_update` | 3 |
| 1134 | `titanium_bolt_update` | 2 |
| 3305 | `scenery_color_pulse_update` | 2 |
| 2366 | `layered_water_update` | 1 |
| 2375 | `water_ambusher_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 4447 | `color_pulse_controller_update` | 1 |
| 4909 | `lens_flare_update` | 1 |
| 5670 | `hover_ride_update` | 1 |
| 5745 | `moving_platform_update` | 1 |
| 7507 | `phoenix_collectible_b6_update` | 1 |
| 7549 | `func_L01_003B2DC8` | 1 |
| 8027 | `camera_steer_zone_update` | 1 |

52 more placed mobys have a class without an update function: scenery and marks for the code.
