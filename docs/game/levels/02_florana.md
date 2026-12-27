# Florana (level 2)

The Nabla Forest, a jungle with a swamp. The hero looks for Captain Qwark on the Path of Death, past vents, tipping
platforms and Swamp Monsters, and fights an armed enemy with a projectile that comes back to its hand. That fight has
its own scripted states in `florana_thrower_update`.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/02_florana/` (33 files: audio 1, enemies 2, gameplay 22, hero 5, moby 2, movie 1).
The pvars of its classes are in [`include/pvars/florana.h`](../../../include/pvars/florana.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3108 | `florana_help_trigger_update` | 1 | Update of the level 2 helper moby that watches which cuboid the hero is in and asks for the matching help messages (some only after two deaths in an area, or not too soon after the last time). |
| 5805 | `florana_enemy_update` | 53 | Update of the enemy of Florana: it waits, walks to its target, attacks, and is knocked back or killed. |
| 5835 | `florana_thrower_update` | 2 | Update of the armed enemy that throws a returning projectile, probably Florana's boss. |
| 5849 | `moby_random_idle_anim_update` | 70 | Idle animation shuffler: on the first frame blends into one of sequences 0 to 3 at random, then picks another at random whenever the current one finishes. |
| 5882 | `swamp_monster_update` | 4 | Update of the Swamp Monster: waits hidden in the swamp until woken, surfaces with rings and splashes, walks toward its target, attacks with a melee swing or spit, and dies when hit hard enough. |
| 5980 | `florana_enemy_projectile_update` | by code | Update of a thrown projectile that homes on its target and then flies back to its owner. |
| 6309 | `swamp_monster_spit_update` | by code | Update of the Swamp Monster's spit: flies with a two-color ember trail, damages what it strikes (or a Holo Shield in the way) and then bursts into a shower of particles before removing itself. |
| 6310 | `tipping_platform_update` | 9 | Update of a tipping platform. |
| 6319 | `swinging_structure_update` | 5 | Update of a two-pose moving structure: waits for the hero to enter a shape group (or for a moby group to be cleared, or a saved progress flag), then over 100 frames swings 90 degrees, optionally dropping or rising 10 units. |
| 6333 | `lunging_head_trap_update` | 6 | Update of a trap that waits to be triggered, shoots a head out 4.6 units along its facing, damages what is in front of it, holds, and draws back. |
| 6338 | `florana_vent_update` | 37 | Update of a fire or steam vent with four nozzles, probably: it idles with small puffs, gives a warning, erupts with damage and a looping sound, then settles and waits for its timer, its trigger or the hero standing on it before going again. |
| 6342 | `florana_swaying_platform_update` | 5 | Update of a swaying platform. |
| 6518 | `florana_flame_hazard_update` | 1 | Update of the Florana hazard (class 0x1976) that falls, bounces and throws flames. |
| 6540 | `florana_area_group_switch_update` | 7 | While the hero is inside the switch's shape group, clears mode bit 2 on the other mobys of its group, sets a flag on those of classes 0x18BD and 0x18C2 and keeps a light on; on leaving, restores them and removes the light. |
| 6546 | `florana_flame_spawner_update` | 2 | Update of the hazard spawner: while the hero is inside its shape group, each time its timer runs out it spawns a hazard at one of three points, never the same point twice running. |
| 6955 | `florana_moby_remove_passthrough` | 1 | Removes the moby passed in by the caller. |
| 7138 | `breakable_wreck_1c51_update` | 6 | Update of a breakable object: once hit it plays its sound, throws debris and glinting pieces, leaves a moby of class 0x1C51 in its place and removes itself. |
| 7748 | `florana_breakable_update_a` | 11 | Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops bolts and removes itself. |
| 7750 | `florana_breakable_small_update` | 11 | Update of a breakable object: once hit it plays its sound, throws debris (part mask 7), drops bolts and removes itself. |
| 7752 | `florana_exploding_breakable_update` | 19 | Update of an exploding breakable: once hit it damages what is within 1.4 units, plays its sound, throws debris, two times in three leaves a moby of class 0x1CE1, drops bolts and removes itself. |
| 7758 | `florana_breakable_update_b` | 12 | Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops bolts and removes itself. |
| 7817 | `music_zone_update` | 1 | Music switcher: an invisible moby that watches which cuboid the hero is in and requests that area's track. |
| 7841 | `explosive_breakable_update` | 36 | Update of an explosive breakable: once hit it plays its sound, throws debris and particles, spawns an explosion at its position, drops bolts and removes itself. |

## How the parts work

### Audio

`audio/music_zone_update.c`:

- `music_zone_hide_moby`: In state 0, clears the word, sets mode flag bits 0x41, clears 0x1000 and stops the moby's
  sounds.

### Enemies

`enemies/florana_enemy_projectile_update.c`:

- `florana_enemy_projectile_trail_draw`: Draw callback of a thrown projectile: sets the two edges of its trail 1.5
  units to either side, horizontally, and draws the trail from the 16-entry history.
- `florana_enemy_projectile_trail_record`: Records the projectile's position in the next slot of the 16-entry trail
  history in its owner's pvars, with an identity rotation.
- `florana_enemy_projectile_trail_reset`: Empties the 16-entry trail history that the thrown projectile keeps in its
  owner's pvars: resets the head, count and timer and zeroes the positions at the old head and in slot 0.

`enemies/florana_enemy_update.c`:

- `florana_enemy_pre_update`: Common start of the level 2 enemy's frame: sets it up on state 0, handles hits,
  infection, debris and target search.
- `florana_enemy_init`: Sets up the level 2 enemy: hit and walker parameters, its held moby of class 0x175C, a
  starting state from its path or flags, and optionally snaps it to the ground.
- `florana_enemy_die`: Removes the enemy's held moby and that moby's two attachments, then reports the enemy as
  killed.
- `florana_enemy_post_update`: End of the level 2 enemy's frame: ticks its timers, advances the counter, drives its
  joint layers and updates the bounds of its linked moby.

### Gameplay

`gameplay/drop_ahead_check.c`:

- `drop_ahead_check`: Looks for a drop just ahead of the moby: returns 0 when the ground 1 unit along its yaw is not
  lower than it by more than the pvar limit.
- `florana_thrower_pre_update`: Shared start of frame for the enemy with the thrown projectile: initializes it on
  its first frame, keeps its attached mobys in place, takes hits (hits from classes 0x18BE and 0x184F are cut to three
  quarters), looks for a target and draws the health bar in sub-states 2 and 3.
- `florana_thrower_init`: Sets up the enemy's pvars (health, hit reaction, walker limits), spawns its class 0x1743
  projectile on joint 0 and hides it if its pvars ask for a delayed entrance.
- `florana_thrower_die`: Death of the enemy: reports the kill with at most 3 bolt coins and moves its projectile
  onto the dying list, clearing the reference.
- `florana_thrower_post_update`: Shared end of frame for the enemy: counts down two timers, counts frames in the
  state, drives a joint spring, probes the ground when it is within 24 units of the camera, and turns its head and
  torso toward the hero except in state 3.

`gameplay/florana_aim_assist_find_target.c`:

- `florana_aim_assist_find_target`: Aim assist: searches the level's targetable mobys for the one to aim at from
  `from`, inside a cone around the given yaw and pitch (or close in front of the hero) with a clear line of fire.

`gameplay/florana_area_group_switch_update.c`:

- `area_group_switch_init`: First-frame setup of the area switch: marks its light slot empty, sets the byte to 0xFF
  and moves it to state 1.

`gameplay/florana_flame_hazard_update.c`:

- `florana_flame_hazard_init`: Initialises a hazard still in state 0: random spin speed, radius, gravity, 50 frames
  without collision, 7 bounces, a 100-frame removal timer, then state 1.
- `florana_flame_hazard_spawn`: Spawns a hazard (class 0x1976) already in state 2 at one of three fixed points. arg1
  picks which of two sets of points and, when 1, a larger version (radius 0.98, scale x 1.5).
- `florana_flame_spawner_init`: Initialises the hazard spawner on its first frame: clears the last spawn point (-1)
  and moves to state 1.

`gameplay/florana_scene_screen_setup.c`:

- `florana_scene_screen_setup`: Resets a set of level globals; on Florana when the playing scene's kind is 3 it also
  flips the value at D_001D6B44 to -1 and passes `florana_scene_screen_record` to `cutscene_screen_setup`.

`gameplay/florana_thrower_group_show.c`:

- `florana_thrower_groups_hide`: Hides the class 0x16AD and 0x19DB members of the two moby groups named at pvars
  +0x92C and +0x930: draw and collision off, sounds stopped.
- `florana_thrower_group_show`: Shows again the class 0x16AD and 0x19DB members of one of the two moby groups: the
  group at pvars +0x92C when `which` is 1, otherwise the one.

`gameplay/florana_thrower_head_aim.c`:

- `florana_thrower_head_aim`: Turns the enemy's head and torso joints.

`gameplay/florana_thrower_projectile_trail_clear.c`:

- `florana_thrower_projectile_trail_clear`: Empties the 30-entry trail history that the thrown projectile keeps in
  its owner's pvars: resets the head, count and timer and zeroes the positions at the old head and in slot 0.

`gameplay/florana_unlock_id_check.c`:

- `florana_unlock_id_check`: Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on a
  saved byte; an id listed in the table needs its flag index to equal extra_flag or its flag byte to be set; other ids
  are not available.

`gameplay/florana_unlock_list_refresh.c`:

- `florana_unlock_list_refresh`: Refreshes the unlocked flag of each entry in a table ended by a zero first word.

`gameplay/florana_unlock_list_refresh_any.c`:

- `florana_unlock_list_refresh_any`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

`gameplay/florana_unlock_list_refresh_override.c`:

- `florana_unlock_list_refresh_override`: Refreshes the unlocked flag of each entry in a table ended by a zero first
  word.

`gameplay/florana_vent_update.c`:

- `florana_vent_init`: First-frame setup of the vent: places the four nozzle points around it at quarter turns
  (tilted with the moby), picks state 2 or 1 by the byte at pvars +0xB, and loads the first timer.

`gameplay/rail_find_near_point.c`:

- `rail_find_near_point`: Searches the level's table of splines (probably grind rails) for one passing close to
  position: within 1.7 units across and 1.5 in height.

`gameplay/swamp_monster_init.c`:

- `swamp_monster_upkeep`: Per-frame upkeep of the Swamp Monster: initializes it, handles death and hits, sometimes
  spawns a ripple on the water, and every eighth frame looks for a target.
- `swamp_monster_init`: Sets up a Swamp Monster: hidden with no collision, hit reaction and walker limits, 5 health
  unless the level gave some, and state 1.

`gameplay/swamp_monster_post_update.c`:

- `swamp_monster_post_update`: End of frame for the Swamp Monster: counts down two timers, counts frames in the
  state, drives a joint spring and probes the ground when it is within 24 units of the camera.

`gameplay/swamp_monster_spit_update.c`:

- `swamp_monster_spit`: Spawns the Swamp Monster's spit (class 0x18A5) at `position` with the given velocity and
  damage, owned by the monster.
- `tipping_platform_init`: First-frame setup of the tipping platform: moves to state 1 and scales the shake time by
  the hero's deaths in this area (capped at 3).
- `swinging_structure_init`: First-frame setup of the two-pose structure: remembers its height and resets its joint
  spring.
- `lunging_head_trap_init`: First-frame setup of the trap: saves its home position, sets the start delay (0, 30 or
  60 frames by its kind) and moves to state 1.

### Hero

`hero/hero_change_state_florana.c`:

- `hero_change_state_florana`: Changes the player's action, initializes its movement parameters and selects
  animation.

`hero/hero_floor_material_florana.c`:

- `hero_floor_material_florana`: Florana's floor material check: clears the per-frame material flags, sets those for
  the material under the hero, hurts him on material 0x11 for an eighth of the value at `hero_max_health` (probably
  maximum health), and changes his state for liquid or hazard surfaces.

`hero/hero_tick_florana.c`:

- `hero_tick_florana`: Florana's per-frame hero update: movement, floor material, ledge and target searches, state
  transitions, camera and effects.

`hero/hero_transitions_florana.c`:

- `hero_transitions_florana`: This level's copy of `hero_transitions`: decides from input, ground and hits which
  state the hero goes to.

`hero/hero_update_state_florana.c`:

- `hero_update_state_florana`: Runs one frame of the hero's current state on Florana: depending on the state number
  it picks animations, turns and accelerates him, applies gravity and slopes, and spawns effects.

### Moby

`moby/moby_group_flag_same_class.c`:

- `moby_group_flag_same_class`: Walks the moby's group (byte +0x21, 0xFF for none) and, for each member of the same
  class, sets the word at pvars +0x2D8 to 1.

### Movie

`movie/florana_cutscene_update.c`:

- `florana_cutscene_update`: Per-frame hook for Florana's cutscenes: applies class-specific effects to the scene's
  mobys (glow pulses, draw callbacks, hidden parts), and for particular scenes adds smoke puffs or sets a color
  (probably fog).

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 511 | `crate_update` | 219, 10, 1, 1, 21 |
| 6619 | `florana_flyer_update` | 47 |
| 1564 | `path_critter_update` | 23 |
| 3171 | `bank_reward_trigger` | 9 |
| 5988 | `splash_emitter_update` | 6 |
| 805 | `checkpoint_moby_update` | 5 |
| 11 | `vendor_update` | 4 |
| 2000 | `func_L01_0033D390` | 3 |
| 6465 | `item_machine_update` | 3 |
| 1134 | `titanium_bolt_update` | 2 |
| 2329 | `camera_volume_update` | 2 |
| 3168 | `teleporter_pad_l02_update` | 2 |
| 3174 | `floating_attachment_moby_update` | 2 |
| 6557 | `camera_zone_update` | 2 |
| 6576 | `layered_water_update_l02` | 2 |
| 6704 | `travel_trigger_update` | 2 |
| 2375 | `water_ambusher_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 4909 | `lens_flare_update` | 1 |
| 6725 | `func_L01_003B2DC8` | 1 |
| 7501 | `glow_collectible_florana_update` | 1 |
| 7816 | `func_L02_003BBA80` | 1 |
| 8027 | `camera_steer_zone_update` | 1 |

8 more placed mobys have a class without an update function: scenery and marks for the code.
