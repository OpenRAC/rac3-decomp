# Zeldrin Starport (level 10)

The starport in the Joraal Nebula where Nefarious' starship docks. Lifts, moving platforms and lasers lead into the
ship, and its self-destruct starts the escape.

Missions, by their texts on the disc **(data)**:

- Go to the Zeldrin Starport
- Find Nefarious
- Escape the starship!

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/10_zeldrin_starport/` (24 files: collision 1, gameplay 11, hero 1, moby 4, movie 2, render 2, ui 2, vehicles 1).
The pvars of its classes are in [`include/pvars/zeldrin_starport.h`](../../../include/pvars/zeldrin_starport.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 5678 | `cuboid_platform_update` | 1 | Update for a platform that travels between its starting pose and the cuboid at pvars+0x90. |
| 5681 | `animated_cuboid_platform_update` | 1 | Update for an animated platform that travels between its starting pose and a cuboid's pose. |
| 5713 | `lift_update` | 3 | Update for a lift with a rise of 5 units. |
| 5714 | `linked_breakable_update` | 1 | Update for an object tied to another moby (index at pvars+0). |
| 5830 | `breakable_vent_update` | 8 | Update for a breakable object that vents when damaged: it throws debris, drops bolts, is probably hidden, and then emits jets from two points above and below it with a looping sound until its timer runs out, when it deletes itself. |
| 5978 | `starport_weapon_character_update` | 1 | Update for a character who, when the hero comes within 2.5 units, queues the weapon menu screen and popup 0x9A, hides during the cutscene that follows, then teleports the hero to a cuboid and is removed. |
| 7279 | `starport_countdown_controller_update` | 1 | Update for the moby that runs the level's chunk transitions and timed escape: handles the terminal prompts and teleports, music and voice lines, and the countdown with its beeps, restoring nearby enemies when it starts. |
| 7280 | `item_l10_pickup_update` | 1 | Update for a collectable: it spins in place until the hero comes within 5 units, then follows the hero while it is collected, gives items 0x1A and 7, saves the game and finally shows a help message and removes itself. |
| 7304 | `escape_alarm_update` | 1 | Alarm ambience during the escape: keeps a looping sound, pulses a red fog and now and then shakes the camera (probably) with a rumble. |
| 7311 | `escape_explosions_update` | 10 | While the escape is under way, sets off effects around the moby at random intervals when it passes a view or range check: sometimes an explosion, always a spray of falling colored sparks. |
| 7338 | `breakable_l10_prop_update` | 4 | Update for a breakable prop: on any damage it plays its sound, throws its pieces, drops its bolts and removes itself. |
| 7850 | `breakable_prop_remains_1eab_update` | 35 | Update for a breakable prop: on damage it throws debris, leaves a class 0x1EAB moby in its place, sprays particles, sets off a small explosion, drops bolts and removes itself. |
| 7857 | `breakable_leave_remains_update_zeldrin` | 21 | Update for a breakable prop: on damage it throws debris, leaves a class 0x1EB2 moby turned at random in its place, sets off a small explosion above it, drops bolts and removes itself. |
| 7859 | `explosive_prop_update` | 14 | Update for an explosive prop: on damage it throws debris, damages everything within 1.4 units, drops bolts and removes itself. |
| 7861 | `sprite_jet_update` | by code | A spinning-sprite emitter with a limited life: picks a base velocity on its first frame, then emits from a point offset along its third axis until the timer runs out, and idles after that. |
| 7863 | `spraying_breakable_update` | 29 | Update for a breakable that sprays when broken: on damage it throws debris, hides itself and drops bolts, then emits spinning sprites in a random horizontal direction until its timer ends and removes itself. |
| 7865 | `breakable_swap_explode_update` | 20 | Update for a breakable prop: on damage it throws debris, leaves a class 0x1EBA moby in its place, sprays particles, sets off a small explosion, drops bolts and removes itself. |
| 7867 | `breakable_prop_remains_1ebe_update` | 11 | Update for a breakable prop: on damage it throws debris, leaves a class 0x1EBE moby in its place, sprays particles, sets off a small explosion, drops bolts and removes itself. |
| 7869 | `breakable_prop_green_burst_update` | 13 | Update for a breakable prop: on damage it throws debris, bursts into green rising sprites around itself, drops bolts and removes itself. |
| 7878 | `spinning_breakable_forward_update` | 13 | Update for a spinning breakable: keeps a looping sound and turns about its second axis with increasing angle. |
| 7879 | `spinning_breakable_reverse_update` | 15 | Update for a spinning breakable: keeps a looping sound and turns about its second axis with decreasing angle. |
| 7881 | `spinning_debris_forward_update` | by code | Update for a short-lived spinning object: picks a spark direction facing the hero's side, then tumbles about its second axis with increasing angle, slowing as its 200 to 400 frame life (at 60 Hz) runs out and throwing sparks early on. |
| 7882 | `spinning_debris_reverse_update` | by code | Update for a short-lived spinning object: picks a spark direction facing the hero's side, then tumbles about its second axis with decreasing angle, slowing as its 200 to 400 frame life (at 60 Hz) runs out and throwing sparks early on. |
| 7883 | `exploding_breakable_starport_update` | 14 | Update for a breakable prop: on damage it throws debris, sprays particles from a point on it, sets off a small explosion, drops bolts and removes itself. |
| 7990 | `cutscene_turning_moby_update` | 1 | In game mode 2 (probably a cutscene), turns the moby during frames 276 to 300 of cutscene 2. |

## How the parts work

### Collision

`collision/animated_cuboid_platform_update.c`:

- `lift_init`: Sets up the lift on its first update: the top height is 5 units above where it stands.
- `lift_group_cleared`: Returns 1 if the lift has a moby group (pvars+0x10) and that group has no members left.
- `linked_breakable_init`: Moves a newly spawned moby from state 0 to state 1.

### Gameplay

`gameplay/auto_aim_find_target.c`:

- `auto_aim_find_target`: Picks the moby to aim at from aim_origin, starting from the angles in yaw and pitch.

`gameplay/breakable_prop_green_burst_update.c`:

- `breakable_prop_spray_downward`: Sprays two particle bursts from random points on the moby's plane of its first
  two axes, with random downward velocities, then stores a random delay of 75 to 150 frames at pvars+0.

`gameplay/breakable_prop_remains_1eab_update.c`:

- `breakable_prop_spray_first_axis`: Sprays two particle bursts from random points along the moby's first axis,
  moving roughly along its third, then stores a random delay of 75 to 150 frames at pvars+0.

`gameplay/escape_alarm_update.c`:

- `escape_alarm_set_active`: If the word at pvars+0x20 is positive, sets the word at pvars+0x80 to 0 when active is
  1 and to 1 when active is 0.

`gameplay/navigation/nav_area_list_has_value.c`:

- `nav_area_list_has_value`: Returns 1 if value appears among the non-zero entries of record n's list (8 bytes per
  entry, entry count in byte 4 of the record), after rebuilding the target list of zone n; returns 0 if n is out of
  range or the list is empty.

`gameplay/navigation/path_platform_hero_side.c`:

- `path_platform_hero_side`: Says which end of the platform's run the hero is nearer: 1 the start, 0 the far end.

`gameplay/spinning_wreck_throw_sparks.c`:

- `spinning_wreck_throw_sparks`: Throws two glare particles from the moby along the direction at pvars+0, turned by
  a random angle of up to 45 degrees about the moby's second axis and jittered.

`gameplay/zeldrin_scene_update.c`:

- `zeldrin_scene_update`: Level 10's per-frame scene hook: fixes up and draws effects for particular classes among
  the playing scene's mobys, then, in level 10, runs the timed effects of the scene selected by the mode word
  (explosions, sparks, exhaust trails) according to its frame counter.

### Hero

`hero/hero_state_get.c`:

- `hero_state_get`: Returns the hero's current state.

### Moby

`moby/moby_emit_jet.c`:

- `moby_emit_jet`: Emits one frame of a jet from pos along direction, sized and sped by scale: several spinning
  sprites with randomized velocity and, one time in six, a glare streak.

`moby/moby_knockback_start.c`:

- `moby_knockback_start`: Starts a knockback reaction of the given grade: picks an animation and its speeds (class
  data, or the fallbacks in knock), starts the hit flash and computes the launch velocity and facing from direction.
- `armed_walker_has_line_of_fire`: Returns 1 if the line from the weapon moby to the target point is clear, or what
  it hits is the target itself.

`moby/moby_process_hit.c`:

- `moby_process_hit`: Applies the moby's queued damage to its health and grades the hit: 0 none, 1 minor, 2 light, 3
  heavy, 4 fatal, 6 with use_alt_scale set.

`moby/moby_spawn_remains_random_turn.c`:

- `moby_spawn_remains_random_turn`: Spawns a moby of class class_id as a stand-in for src: same position, relative
  scale and color, turned about its own up axis by a random multiple of 45 degrees.

### Movie

`movie/cutscene_big_head.c`:

- `cutscene_big_head`: from rac2-decomp's func_L19_0042AF70

`movie/cutscene_burst_emitters_update.c`:

- `vcopy_3B5B48`: Copies all 16 bytes of the vector s to d with one quadword load and store.
- `cutscene_burst_emitters_update`: Cutscene effect.
- `armed_walker_update`: Update for an enemy that carries a separate weapon moby.
- `armed_walker_common_update`: Per-frame upkeep for the armed enemy: initializes it on state 0, handles the
  electric stun effect and its sound, keeps the weapon moby attached and facing with the body, applies hits and
  infection, and updates target search.
- `armed_walker_init`: Initializes the armed enemy: fills in its movement, targeting and collision parameters,
  spawns the weapon moby (class 0x1611) as its child and picks the starting state, hiding both when it waits to be
  spawned.
- `armed_walker_remove_weapon`: Removes the enemy's weapon moby.
- `armed_walker_tick`: Ticks the armed enemy's two timers in pvars, counts the frames spent in the current state
  (saturating) and updates the joint layer at pvars+0x240.

### Render

`render/gfx_set_clamped_view_distance.c`:

- `gfx_set_clamped_view_distance`: from rac2-decomp's func_L00_002E54E0, renamed

`render/sprite_jet_update.c`:

- `particle_burst_pair_emit`: Sprays two particle bursts from a fixed point on the moby with random velocities
  biased upward and along its first axis, then stores a random delay of 75 to 150 frames at pvars+0.

### Ui

`ui/list_of_four_append.c`:

- `list_of_four_append`: Appends value to the list of up to four words held by the block that obj points to at +4.

`ui/screen_fade_to_white.c`:

- `screen_fade_to_white`: Takes over the frame loop to fade the screen to white over fade_frames frames, then holds
  solid white for hold_frames frames.
- `starport_transition_start`: Prepares a transition: starts a fade to black, requests level chunk 2, sets the value
  at `screen_fade_level` to 1.5 (probably a delay before the checkpoint save) and stores a near-black, very distant
  fog setting that the alarm moby applies later.
- `countdown_draw_digit`: Draws HUD icon 0xED1C + digit (the countdown's digit glyphs) stretched between two rows
  and two columns, in one color.
- `countdown_timer_draw`: Draws the countdown from the frame count at `starport_countdown_frames` as seconds and
  hundredths (capped at 99 seconds), two digits each side of a two-dot separator, on a dark box.

### Vehicles

`vehicles/armed_walker_anim_blend.c`:

- `armed_walker_anim_blend`: Blends the armed enemy and its weapon moby to the same animation sequence, unless the
  body is already playing it.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 511 | `crate_update` | 543, 11, 1, 31 |
| 5669 | `soldier_bot_update` | 75 |
| 5657 | `ninjabot_update` | 17 |
| 3546 | `area_switch_update` | 16 |
| 7558 | `container_update` | 15 |
| 7308 | `intermittent_emitter_update` | 14 |
| 3171 | `bank_reward_trigger` | 11 |
| 3174 | `floating_attachment_moby_update` | 11 |
| 5782 | `breakable_parts_update` | 8 |
| 7874 | `breakable_l09_debris_update` | 8 |
| 2000 | `func_L01_0033D390` | 6 |
| 5988 | `splash_emitter_update` | 6 |
| 3305 | `scenery_color_pulse_update` | 5 |
| 5675 | `sharpshooter_update` | 5 |
| 3950 | `cutscene_trigger_update` | 4 |
| 11 | `vendor_update` | 2 |
| 758, 803 | `linked_hidden_object_update` | 1, 1 |
| 1134 | `titanium_bolt_update` | 2 |
| 3168 | `teleporter_pad_l02_update` | 2 |
| 7239 | `moby_remove_on_flag_aquatos` | 2 |
| 805 | `checkpoint_moby_update` | 1 |
| 2366 | `layered_water_update` | 1 |
| 4447 | `color_pulse_controller_update` | 1 |
| 6576 | `layered_water_update_l02` | 1 |
| 7123 | `lure_follower_update` | 1 |

30 more placed mobys have a class without an update function: scenery and marks for the code.
