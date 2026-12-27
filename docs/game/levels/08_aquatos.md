# Aquatos (level 8)

The Deep Sea Hideout, an underwater base, with the sewers next to it. Splitting Amoeboids of three sizes, sliding
doors and a scripted character who hacks a terminal while the hero guards him.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/08_aquatos/` (56 files: effects 4, gameplay 36, hero 5, moby 3, particles 1, render 1, ui 4, weapons 1).
The pvars of its classes are in [`include/pvars/aquatos.h`](../../../include/pvars/aquatos.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 2943 | `fireball_update` | by code | Update for a flying projectile, probably a fireball. |
| 3114 | `level08_script_update` | 1 | Update for an Aquatos level controller: on the first frame restores state from saved flags, then shows one-time help messages when the hero enters certain cuboids and sets a hero value to 346 or 349 by area. |
| 3704 | `nanotech_carrier_bounce_update_aquatos` | by code | Updates a falling, bouncing moby that carries another moby along. |
| 6271 | `particle_l08_emitter_update` | 5 | Update of a particle emitter moby: on the first frame it copies the orientation of the hero's moby, then it emits every frame while the flag at pvars +0x24 is set. |
| 6272 | `ripple_sheets_update` | 1 | Update of two rippling textured sheets at fixed places in the level. |
| 6499 | `aquatos_scripted_actor_update` | 1 | Update of a controller-driven character. |
| 6503 | `splitter_large_update` | 11 | Update of the large splitting enemy. |
| 6504 | `splitter_medium_update` | 15 | Update of the medium splitting enemy. |
| 6505 | `splitter_small_update` | 20 | Update of the small splitting enemy. |
| 6598 | `amoeboid_update` | 24 | Update of an amoeboid: it waits, hops to its target, attacks, and splits or bursts when it is killed. |
| 6751 | `sliding_door_update` | 29 | Opens a sliding door: it waits for its group's signal (byte +0xBC), or for the hero to come within 7 units when it has no group, then slides for 30 frames. |
| 6786 | `aquatos_pod_update` | 3 | Update of the pod: it offers the ride, takes the hero in and moves along its path. |
| 6956 | `homing_bomb_update` | 6 | Updates a homing bomb: it hums until the hero comes within range, then flies at him with a fuse that blinks red and beeps, and explodes when the fuse runs out. |
| 7354 | `aquatos_destructible_update` | 10 | Updates a destructible object: once hit, it sets off a series of small explosions for 45 frames, then breaks into debris with a large explosion, spawns a class 0x1CBB moby and removes itself. |
| 7356 | `smoke_breakable_update_aquatos` | 25 | Once the moby is hit, breaks it into debris and particles, plays its sound, spawns a class 0x1E90 moby in its place and removes it. |
| 7408 | `aquatos_glare_breakable_update` | 15 | Once the moby is hit, breaks it into debris, sprays glares from two points on it, spawns a class 0x1CF3 moby and removes it. |
| 7654 | `aquatos_teleport_switch_update` | 3 | Updates a switch with a pulsing color, brighter while the hero stands on it. |
| 7824 | `sprite_jet_timed_update` | by code | Updates a timed emitter: in state 1 it throws spinning sprites along the reverse of its +0xD0 axis until its timer of 90 to 170 sixtieths of a second runs out. |
| 7976 | `aquatos_help_terminal_update` | 1 | Updates a terminal the hero can use from one side: it shows a prompt, opens a screen on the button press and then, while waiting, shows the first help message not yet seen. |

## How the parts work

### Effects

`effects/breakable_smoke_puffs.c`:

- `breakable_smoke_puffs_aquatos`: the same shape as `breakable_smoke_puffs` (L23_003BF0C0.c)

`effects/splitter_large_trail.c`:

- `splitter_large_trail`: While visible, randomly leaves small and larger gas cloud puffs at the moby's position.
- `splitter_large_burst`: Death burst of the large splitting enemy: splash particles sent along its up axis, then
  sprays of three-phase particles that fall, all tuned by a block of level globals.
- `splitter_large_death_puff`: Spawns one gas cloud puff at a random point within 1 unit of the moby; used every
  frame while it dies.

`effects/splitter_medium_trail.c`:

- `splitter_medium_trail`: While visible, randomly leaves small and larger gas cloud puffs at the moby's position,
  at 0.7 of the large enemy's size.
- `splitter_medium_burst`: Death burst of the medium splitting enemy: splash particles sent along its up axis, then
  sprays of three-phase particles that fall.
- `splitter_medium_death_puff`: Spawns one gas cloud puff at a random point within 0.7 units of the moby; used every
  frame while it dies.

`effects/splitter_small_trail.c`:

- `splitter_small_trail`: While visible, randomly leaves small and larger gas cloud puffs at the moby's position, at
  half the large enemy's size.
- `splitter_small_burst`: Death burst of the small splitting enemy: splash particles sent along its up axis, then
  sprays of three-phase particles that fall.
- `splitter_small_death_puff`: Spawns one gas cloud puff at a random point within 0.5 units of the moby; used every
  frame while it dies.

### Gameplay

`gameplay/amoeboid_alert_group.c`:

- `amoeboid_alert_group`: Writes 0 to byte +0xBC of the moby's group, then sets the alert word (pvars +0x2D8) on
  every member of the same class.

`gameplay/amoeboid_spit.c`:

- `amoeboid_spit`: Spawns the projectile (class 0xB7F) for owner a0 with velocity a1 at position a2; a4 is kept in
  pvars for steering and a5 is the damage.
- `fireball_draw_glow`: Draws the projectile's two glows, an orange one and a smaller dim one, sized by its scale.

`gameplay/amoeboid_update.c`:

- `rec_of`: Returns the 0x30-byte record selected by the index at pvars +0x334, counting from the second record of
  the table.
- `restore_flags`: Restores the moby's collision word from its class and resets the bits 0x41 and 0x1000 of its mode
  flags to the class's values.
- `amoeboid_destroy_group_minions`: For a moby with a group (pvars +0x324): restores its collision word and mode
  flags from its class, then blows up and removes every live member of class 0x1A79 in that group.
- `amoeboid_tick`: Per-frame damage and targeting for this enemy: initializes it in state 0, takes hits, alerts its
  group when health drops and refreshes its target.
- `amoeboid_init`: Initializes the enemy's pvars (walker settings, joint layer values, health 10 when none is set,
  home position) and starts it in state 13, or in state 1 when pvars +0x2DC is set.
- `amoeboid_die`: Throws the moby's debris pieces and reports it as killed, which awards the kill's rewards.
- `amoeboid_upkeep`: Runs the enemy's per-frame upkeep: counts down its timers, emits two particles at joint point
  1, updates its joint layers and ground probe, and bobs it up and down.

`gameplay/aquatos_actor_init.c`:

- `aquatos_actor_release`: Shuts the character down: sets state 1, detaches its joint layer, removes the helper moby
  it spawned and releases it from its controller.
- `aquatos_actor_init`: Initializes the character: restores flags and collision from the class, fills pvars with its
  movement and joint settings, spawns the helper moby (class 0x1ADF) and sets state 2.
- `aquatos_actor_joints_update`: Per-frame preparation once initialized: clears the pending-hit slot, turns the head
  joints towards the look block at pvars +0x280 (probably) and drives the joint layer.
- `aquatos_actor_command_stand`: Script command: puts the character in state 3, storing the animation blend time and
  whether to report completion to the controller.
- `aquatos_actor_command_play_anim_1`: Script command: puts the character in state 4, storing the animation blend
  time and whether to report completion to the controller.
- `aquatos_actor_command_play_anim_2`: Script command: puts the character in state 5, storing the animation blend
  time and whether to report completion to the controller.
- `aquatos_actor_command_look_at_point`: Script command: puts the character in state 6 (hold, looking at the point
  at pvars +0x4A0), storing the animation blend time and whether to report completion to the controller.
- `aquatos_actor_command_walk`: Script command: puts the character in state 7 (move, with animation speed following
  pvars +0x240), storing the animation blend time and whether to report completion to the controller.
- `aquatos_actor_command_run`: Script command: puts the character in state 8 (move, with animation speed following
  pvars +0x240), storing the animation blend time and whether to report completion to the controller.
- `aquatos_actor_command_turn_to_point`: Script command: puts the character in state 9 (turn towards the point at
  pvars +0x4A0), storing the animation blend time and whether to report completion to the controller.
- `aquatos_actor_command_jump`: Script command: puts the character in state 10 (jump), storing the animation blend
  time and whether to report completion to the controller.
- `aquatos_actor_command_fight`: Script command: puts the character in state 11 (fight), storing the animation blend
  time and whether to report completion to the controller.
- `aquatos_actor_command_move_to_moby`: Script command to move onto the moby named by the linked moby's pvars +0x60:
  copies that moby's position to pvars +0x4A0 and sets state 15 to face it, or goes straight to state 16.

`gameplay/aquatos_actor_look_at_update.c`:

- `aquatos_actor_look_at_update`: Runs the look-at update of two joint layers, with the split argument set when the
  word at look +0x12C is non-zero.

`gameplay/aquatos_destructible_small_blast.c`:

- `aquatos_destructible_small_blast`: Spawns one small explosion at a random spot below the moby, lower for a larger
  frame number, and plays the moby's first sound.
- `aquatos_destructible_debris_burst`: Throws 35 particles from random points around a spot above the moby; spread
  and height are scaled by the moby's size.

`gameplay/aquatos_hide_class_1adf.c`:

- `aquatos_hide_class_1adf`: On level 8, while the scene mode is below 2, hides the first moby of class 0x1ADF.
- `aquatos_show_class_1adf`: On level 8, while the scene mode is below 2, shows the first moby of class 0x1ADF
  again.

`gameplay/aquatos_pod_update.c`:

- `aquatos_pod_prompt`: Handles the hero sitting in the pod: offers the button prompt and, once it is pressed, holds
  the hero's controls.
- `aquatos_pod_ride`: Starts the pod along its path, forward when below the 425 water height and backward when
  above; lock_hero also freezes the hero.

`gameplay/aquatos_scene_update.c`:

- `aquatos_scene_update`: from `zeldrin_scene_update` (the same code in level 10)

`gameplay/aquatos_scripted_actor_update.c`:

- `aquatos_scripted_actor_vars_size_get`: Returns 0x600, probably the size of this class's pvars.

`gameplay/auto_l08_aim_find_target.c`:

- `auto_l08_aim_find_target`: Picks the moby to aim at from a shot origin: a nearby one in front of the hero, or one
  in range and close to the aim direction with a clear line to it, favoring the previous target.

`gameplay/floor_button_is_pressed.c`:

- `floor_button_is_pressed_aquatos`: Returns 1 when this trigger counts as activated: its progress flag or unlock
  byte is already set, the hero has been on it for two frames, or a walking moby of certain classes is standing on it.

`gameplay/glare_spray.c`:

- `glare_spray`: Sprays `glare_spray_count` glare streaks from a point, each in a random direction added to the base
  velocity, with random speed and life scaled from the level's tuning values.

`gameplay/launch_start.c`:

- `launch_start`: Starts a moby flying through the air: sets its velocity from the launch angle and the stored
  horizontal and vertical speeds, resets the launch phase and starts the animation.
- `launch_step`: Steps a launched moby by one frame: gravity, drag, water splash, animation timing, turning, damage
  to what it hits and bouncing off the world.

`gameplay/level_gated_id_is_available.c`:

- `level_gated_id_is_available`: Returns 1 if the pair is satisfied: always in challenge mode; for id 0x67, when
  `tyhrranosis_boss_defeated_flag` is set; otherwise when the id is listed in `level_gated_id_rows_aquatos` with that
  same number or with its `level_visited` byte set.

`gameplay/splitter_large_split.c`:

- `splitter_large_split`: Splits the large enemy: plays two sounds and spawns two mobys of class 0x1968 to either
  side, passing on its target settings, then counts the kill.

`gameplay/splitter_large_upkeep.c`:

- `splitter_large_upkeep`: Per-frame upkeep of the large splitting enemy: initialization, hits, infection and target
  search.
- `splitter_large_init`: Initializes the large splitting enemy's pvars.

`gameplay/splitter_large_visuals.c`:

- `splitter_large_visuals`: Per-frame visuals of the large splitting enemy: ticks its timers, queues its draw
  callback and ground probe when visible, drives a joint layer and pulses its glow color.

`gameplay/splitter_medium_split.c`:

- `scale_0039E8C8`: Scales a damage byte by the level's factor while challenge mode is on.
- `splitter_medium_split`: Splits the medium enemy: spawns two mobys of class 0x1969 to either side, passing on its
  target settings, then counts the kill and clears flag 0x20.

`gameplay/splitter_medium_upkeep.c`:

- `splitter_medium_upkeep`: Per-frame upkeep of the medium splitting enemy: initialization, taking hits (which also
  alerts its group), infection and target search.
- `splitter_medium_init`: Initializes a splitting enemy's pvars for the medium size; also run on newly spawned
  children.

`gameplay/splitter_medium_visuals.c`:

- `splitter_medium_visuals`: Per-frame visuals of the medium splitting enemy: ticks its timers, queues its draw
  callback and ground probe when visible and pulses its glow color.

`gameplay/splitter_small_init.c`:

- `splitter_small_init`: Initializes the small splitting enemy's pvars.

`gameplay/splitter_small_upkeep.c`:

- `splitter_small_upkeep`: Per-frame upkeep of the small splitting enemy: initialization, taking hits (which also
  alerts its group), infection and target search.

`gameplay/splitter_small_visuals.c`:

- `splitter_small_visuals`: Per-frame visuals of the small splitting enemy: queues its draw callback and ground
  probe when visible, pulses its glow color and ticks its timers.

`gameplay/vec4x4_scale.c`:

- `vec4x4_scale`: Scales the four vectors of a 4x4 block by s, in place.
- `fx_l08_billboard_draw`: Draws a textured quad at a point, turned to face a viewpoint (probably the camera).

### Hero

`hero/hero_change_state_aquatos.c`:

- `hero_change_state_aquatos`: Changes the player's action, initializes its movement parameters and selects
  animation.

`hero/hero_ground_material_update.c`:

- `hero_ground_material_update`: Rebuilds the hero's ground material flags from the material under him: slower
  walking, wading in water, puddles, and damage with a knockback action on material 0x11.

`hero/hero_ground_probe.c`:

- `hero_ground_probe_aquatos`: from rac2-decomp's func_L01_002B5218 (the hero's ground probe)

`hero/hero_transitions_aquatos.c`:

- `hero_transitions_aquatos`: This level's copy of `hero_transitions`: decides from input, ground and hits which
  state the hero goes to.

`hero/hero_update_state_aquatos.c`:

- `hero_update_state_aquatos`: Aquatos' copy of hero_update_state: a switch on the hero's state that runs that
  state's movement for this frame (target speed, turning, intended velocity, gravity, effects and hits).

### Moby

`moby/moby_group_alert.c`:

- `moby_group_alert`: Alerts the moby's group: sets the flag at pvars +0x198 on every member of the same class.

`moby/moby_group_alert_small.c`:

- `moby_group_alert_small`: Alerts the moby's group: sets the flag at pvars +0x198 on every member of the same
  class.

`moby/moby_is_in_state_3.c`:

- `moby_is_in_state_3_aquatos`: Returns 1 if the moby is in state 3.

### Particles

`particles/particle_l08_emitter_update.c`:

- `particle_emitter_emit`: On one frame in N (N at pvars +0x20), spawns a drifting particle at a random point of a
  disc around the moby, moving along its axes.

### Render

`render/ripple_sheets_draw.c`:

- `ripple_sheets_draw`: Draw callback for the two rippling sheets: advances each vertex's phase by a random step of
  up to 4 degrees, offsets its screen-based texture coordinate by the ripple, then draws each grid as 7x7 quads.

### Ui

`ui/map_marked_tiles_decode.c`:

- `map_marked_tiles_decode`: from rac2-decomp's func_L00_00308408, renamed

`ui/menu_1c4_refresh_rows.c`:

- `menu_1c4_refresh_rows_aquatos`: Refreshes the flag of every entry of the table `menu_1c4_rows` from its mode: a
  progress bit, a list of bits or the byte D_00142693.

`ui/menu_rows_refresh_unlocked_aquatos.c`:

- `menu_rows_refresh_unlocked_aquatos`: same shape as `menu_rows_refresh_unlocked_vidcomic4` (level 32)

`ui/unlock_menu_refresh_entries.c`:

- `unlock_menu_refresh_entries_aquatos`: Refreshes the flag of every entry of the table `unlock_menu_entries` from
  its mode: a progress bit, a list of bits, the byte D_00142693 or challenge mode.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 505, 511 | `crate_update` | 206, 7, 1, 26, 14 |
| 7031 | `func_L01_00329E70` | 48 |
| 6752 | `shifted_moby_slide_back_update` | 24 |
| 6750 | `sliding_door_sounded_update` | 18 |
| 6576 | `layered_water_update_l02` | 10 |
| 3546 | `area_switch_update` | 8 |
| 6787 | `floor_button_update` | 8 |
| 3171 | `bank_reward_trigger` | 6 |
| 6749 | `sliding_door_silent_update` | 6 |
| 3174 | `floating_attachment_moby_update` | 5 |
| 6913 | `func_L08_003B3E60` | 4 |
| 805 | `checkpoint_moby_update` | 3 |
| 1134 | `titanium_bolt_update` | 3 |
| 11 | `vendor_update` | 2 |
| 430 | `func_L01_003B1350` | 2 |
| 3168 | `teleporter_pad_l02_update` | 2 |
| 3305 | `scenery_color_pulse_update` | 2 |
| 3950 | `cutscene_trigger_update` | 2 |
| 6559 | `two_post_ambush_enemy_update` | 2 |
| 6704 | `travel_trigger_update` | 2 |
| 3334 | `uv_scroll_update` | 1 |
| 6775 | `force_field_update` | 1 |
| 6880 | `ring_game_update` | 1 |
| 7032 | `actor_script_update` | 1 |
| 7239 | `moby_remove_on_flag_aquatos` | 1 |
| 7549 | `func_L01_003B2DC8` | 1 |

190 more placed mobys have a class without an update function: scenery and marks for the code.
