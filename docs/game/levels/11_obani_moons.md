# Obani Moons (level 11)

Obani Gemini, small moons with their own gravity: the hero walks around them because `level_custom_gravity` is set.
Laser emitters open the force field to the next moon.

Missions, by their texts on the disc **(data)**:

- Destroy the Moon Defense Satellites
- Explore the second moon
- Find Skidd

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/11_obani_moons/` (30 files: camera 2, collision 1, enemies 2, gameplay 14, render 3, system 2, ui 1, vehicles 1, weapons 4).
The pvars of its classes are in [`include/pvars/obani_moons.h`](../../../include/pvars/obani_moons.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2386 | `obani_triggered_moby_update` | 2 | Update of a triggerable moby. |
| 3117 | `obani_gravity_controller_update` | 1 | Update of level 11's controller moby. |
| 3845 | `launch_pad_update` | 1 | Update of a launch pad. |
| 5762 | `obani_laser_emitter_update` | 2 | Update of a laser emitter. |
| 5781 | `blast_on_damage_update_obani` | by code | When the moby takes damage, spawns a blue blast effect at it and removes it. |
| 6374 | `cuboid_save_flag_update` | 1 | A one-shot save flag: removes the moby if its flag bit is already set, and sets the bit when the hero is inside its cuboid. |
| 6971 | `swaying_platform_update` | 28 | Update of a moby that sways like a sprung platform: sets up the sway record on the first frame, steps it, and records this frame's motion for moving collision. |
| 7020 | `flying_enemy_update` | 64 | Update of a flying enemy. |
| 7058 | `obani_gravity_center_visibility_update` | 229 | Hides the moby and stops its sounds unless the gravity center's Y is 200 (probably meaning the hero is on one particular moon); otherwise shows it with its class's collision. |
| 7059 | `obani_moving_platform_update` | 2 | Update of a moving platform: records its motion for moving collision, and awards skill point 0xE while the hero stands on a moby of class 0x1B93. |
| 7080 | `obani_sparkling_sound_update` | 7 | Keeps the moby's looping sound playing and emits two sparkles near it every 8 frames. |
| 7146 | `obani_toppling_object_update` | 1 | Update of a moby that tips over once: it starts when its trigger moby fires, or at once if the save data says it already happened. |
| 7149 | `obani_path_enemy_update` | 4 | Update of an enemy that follows a path. |
| 7158 | `obani_trooper_update` | 18 | Update of the Obani Trooper. |
| 7209 | `obani_look_at_hero_npc_update` | 1 | Update of a standing character that watches Ratchet: it snaps to the ground, then turns two joints towards him while he is close and in front, or towards a random nearby point otherwise, and plays its second sequence every so often. |
| 7233 | `obani_force_field_update` | 1 | Update of a force field dome: keeps its loop sound playing until the moby named at pvar +4 is triggered, then plays the switch-off sound, refreshes the objectives the first time, fades out and deletes itself. |
| 7253 | `obani_trooper_shot_update` | by code | Update of the Obani Trooper's shot: moves it, keeps its sound playing and damages whatever crosses the line between its two ends, which spread apart up to 1.5 units each side. |
| 7892 | `breakable_wreck_1ed5_update` | 59 | Update of a breakable object: once it is hit, breaks it into pieces (mask 7) and leaves a class 0x1ED5 moby in its place. |
| 7894 | `breakable_wreck_1ed7_update` | 33 | Update of a breakable object: once it is hit, breaks it into pieces (mask 3) and leaves a class 0x1ED7 moby in its place. |
| 7900 | `breakable_wreck_1edd_update` | 20 | Update of a breakable object: once it is hit, breaks it into pieces (mask 3) and leaves a class 0x1EDD moby in its place. |
| 8075 | `obani_pulse_domes_update` | 1 | Moby update: keeps the draw distance at its maximum and queues the dome effect while the first two words at `obani_gravity_center` match those at D_L11_001DE3D0. |

## How the parts work

### Camera

`camera/follow_camera_set_lateral_spring.c`:

- `follow_camera_set_lateral_spring`: Sets the follow camera's lateral spring for a player, probably its gain and
  damping; a zero leaves that value unchanged.

`camera/obani_camera_flight_update.c`:

- `obani_camera_flight_update`: Flies the scripted camera from one cuboid to another over 170 frames, interpolating
  position and angles, using the moby's frame counter.

### Enemies

`enemies/flying_enemy_glow_draw.c`:

- `flying_enemy_glow_draw`: Draw callback of the flying enemy: pulses its light color, with a pair of colors chosen
  by alert state and attack, and draws a glow billboard on joint 0.
- `flying_enemy_common_update`: The flying enemy's per-frame housekeeping: runs setup on the first frame, keeps its
  looping sound playing, takes hits and infection, and registers it as an enemy looking for a target.
- `flying_enemy_init`: Sets up the flying enemy's pvars (walker limits, 1 health) and starts it in state 1.
- `flying_enemy_die`: Death of the flying enemy: stops its looping sound, plays the death sound, throws debris and
  records the kill.
- `flying_enemy_frame_end`: End of the flying enemy's frame: ticks its timers and frame counter, queues the glow
  draw, scales a joint, and probes the ground when it is within 32 units of the point at `game_cameras`.

`enemies/obani_trooper_update.c`:

- `obani_trooper_common_update`: Per-frame housekeeping of the Obani Trooper: setup on the first frame, takes hits
  and infection, and registers it as an enemy looking for a target.
- `obani_trooper_init`: Sets up the Obani Trooper: stands it up along gravity on the ground, saves that as its home,
  fills its walker settings (10 health) and picks its first state from whether it has a path.

### Gameplay

`gameplay/auto_aim_target_search.c`:

- `vcopy_3798E8`: Copies the 16-byte vector at src to dst.
- `auto_aim_target_search`: Auto-aim search: looks for the best target from origin near the direction given by yaw
  and pitch, requiring a clear line of fire and preferring the previous target.

`gameplay/breakable_destroy.c`:

- `breakable_destroy`: Destroys a breakable object: plays its first sound, throws the pieces in piece_mask, drops
  the level's bolts and deletes the moby.

`gameplay/obani_cutscene_pulse_domes_draw.c`:

- `obani_cutscene_pulse_domes_draw`: Draw callback: draws ten domes spreading out from a fixed point, each growing
  and fading over 120 frames, 12 frames apart, in a random red to green tint picked anew each cycle.

`gameplay/obani_cutscene_update.c`:

- `obani_cutscene_update`: Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws
  the player's ship, pulses the color of some classes and queues glow callbacks for others.

`gameplay/obani_entry_unlocked_by_level.c`:

- `obani_entry_unlocked_by_level`: the code of `unlock_by_level_visited_daxx`, with level 11's table

`gameplay/obani_gravity_camera_apply.c`:

- `obani_gravity_camera_apply`: Applies a camera volume while its conditions hold (the special gravity flag, or hero
  state 0x86 on level 16): claims the follow camera and sets its distance, height, spring and tilt values, from the
  override cuboid the hero is in, from his movement or vehicle state, or blended by how far he has moved since the
  volume started.
- `obani_gravity_camera_update`: Camera volume update entry: runs `obani_gravity_camera_apply` and returns 0.

`gameplay/obani_menu_rows_refresh_unlocks.c`:

- `bit_4719A8`: An inline helper, as retail keeps the mask and the and: written in one expression, gcc folds the
  test into a shift (srav/andi).
- `obani_menu_rows_refresh_unlocks`: Recomputes the unlocked flag of every row of a menu table from the row's kind:
  a game bit, a list of game bits that must all be set, or D_00142693; challenge mode unlocks most rows.

`gameplay/obani_menu_rows_refresh_unlocks_override.c`:

- `bit_473BE0`: An inline helper, as retail keeps the mask and the and: written in one expression, gcc folds the
  test into a shift (srav/andi).
- `obani_menu_rows_refresh_unlocks_override`: Recomputes the unlocked flag of every row of a menu table from a game
  bit, a list of game bits that must all be set, or D_00142693; other kinds are always unlocked.

`gameplay/obani_path_enemy_update.c`:

- `obani_path_enemy_common_update`: Per-frame housekeeping of the path enemy: setup on the first frame, turns it
  partly towards the hero, takes hits and infection and registers it as an enemy looking for a target.
- `obani_path_enemy_init`: Sets up the path enemy's pvars (walker limits, 100 health) and starts it in state 1.
- `obani_path_enemy_die`: Death effects of the path enemy: debris, death sound and kill record.
- `obani_path_enemy_tick_timers`: Ticks the path enemy's two timers and counts up its frames-in-state counter,
  stopping at 0xFFFF.

### Render

`render/obani_force_field_draw.c`:

- `cutscene_joint_scale_by_class_obani`: In a cutscene with `cutscene_joint_scale_enabled` set (probably the
  big-head cheat), scales joint 0 of the scene's mobys of the same class as this one to 2.75.
- `obani_force_field_draw`: Draw callback of the force field: draws a textured dome around the moby, its axes scaled
  and its alpha taken from pvar +0xC, and scrolls the texture.
- `obani_trooper_fire`: Spawns the Obani Trooper's shot (class 0x1C55) at pos, moved onto any surface found within 3
  units along the up axis, with the given velocity and owner.
- `obani_trooper_shot_draw_glows`: Draw callback of the trooper's shot: at each end of the arc spawns a short spark
  ray and, at random, glow particles.
- `obani_trooper_shot_build_arc`: Builds a new electric arc for the shot: 32 jittered points and their drift
  velocities, smoothed with their neighbors, and four short side branches off random points, then sets how many frames
  the arc lasts and the angles of its frame.
- `obani_trooper_shot_animate_arc`: Animates the arc: while it has frames left, drifts the inner points and the
  branches and keeps each branch attached to its root.
- `obani_trooper_shot_draw_arc`: Draw callback of the arc: draws the main line and its four branches as narrow
  textured ribbons turned towards the camera.

`render/obani_pulse_domes_draw.c`:

- `obani_pulse_domes_draw`: Draw callback: draws ten domes spreading out from a fixed point, each growing and fading
  over 120 frames, 12 frames apart, in a random red to green tint picked anew each cycle.

`render/obani_trooper_post_update.c`:

- `obani_trooper_post_update`: Moby update: ticks the two timers at pvar +0x2D0 and +0x2D4, counts frames at moby
  +0x96 and drives the joint layer at pvar +0x240 towards scale 2.5.

### System

`system/launch_pad_target_position.c`:

- `launch_pad_target_position`: Writes the launch pad's destination point into dst: the position of its linked moby,
  or of its destination cuboid when it has no moby.

### Ui

`ui/popup_unlock_list_refresh_any_obani_moons.c`:

- `popup_unlock_list_refresh_any_obani_moons`: Recomputes the enabled flag of every row of a menu table: set when
  the row's game bit (or any bit in its list) is set, or D_00142693 for the other kinds, and always in challenge mode.

### Vehicles

`vehicles/walker_l11_follow_path.c`:

- `walker_l11_follow_path`: Moves the moby's walker along a path of 16-byte points, stepping to the next point once
  within 0.5 units of the current one.

### Weapons

`weapons/blast_effect_burst.c`:

- `blast_effect_burst`: Emits the opening burst of a blast effect moby: flame puffs, sprays of sprites and smoke
  thrown towards the camera's side, glares, an optional expanding dome and flying blast pieces, with counts, scale and
  color taken from its pvars.
- `distortion_l11_quad_draw`: Draws a camera-facing textured quad at position, then draws it a second time sampling
  screen coordinates, which distorts what is behind it. size scales the quad, f13 moves it towards the camera, f14
  rolls it and f16 is the random jitter of the sample points; with shrink_samples set they are pulled 80% of the way
  towards the center, which magnifies.

`weapons/blast_effect_spawn.c`:

- `blast_effect_spawn`: Spawns a blast effect moby (class 0x11E5) at pos, oriented towards the camera, and emits its
  first burst of particles.

`weapons/laser_beam_trace.c`:

- `vcopy_0034C8A0`: Copies the 16-byte vector at src to dst.
- `laser_beam_trace`: Traces one of a laser emitter's four beam segments for this frame.

`weapons/obani_laser_emitter_update.c`:

- `obani_laser_beam_draw`: Draws and traces the laser from the emitter towards its target, up to 16 segments.
- `refractor_glow_draw`: Draws a blue glow billboard at the point `hero_pickup_point`, on the hero.
- `redirected_beam_spawn`: Spawns the moby (class 0x1695) that carries a redirected laser segment: its pvars get the
  first row of the matrix and the segment's two end points.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 505, 511 | `crate_update` | 23, 6, 1, 1, 15 |
| 2489 | `rising_glows_update` | 27 |
| 4545 | `laser_emitter_update` | 12 |
| 6240 | `laser_receiver_update` | 12 |
| 3171 | `bank_reward_trigger` | 10 |
| 3174 | `floating_attachment_moby_update` | 8 |
| 3168 | `teleporter_pad_l02_update` | 4 |
| 3305 | `scenery_color_pulse_update` | 3 |
| 7176 | `machine_gun_enemy_update` | 3 |
| 11 | `vendor_update` | 2 |
| 805 | `checkpoint_moby_update` | 2 |
| 1134 | `titanium_bolt_update` | 2 |
| 3950 | `cutscene_trigger_update` | 1 |
| 7415 | `cuboid_field_update` | 1 |

50 more placed mobys have a class without an update function: scenery and marks for the code.
