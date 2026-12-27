# Vid-comic 5 (level 35)

The fifth vid-comic, the one that the characters of the story say was never made.

Missions, by their texts on the disc **(data)**:

- Play vid-comic Episode Five

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/35_vidcomic_5/` (21 files: gameplay 18, ui 3).
The pvars of its classes are in [`include/pvars/vidcomic_5.h`](../../../include/pvars/vidcomic_5.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 6635 | `vidcomic_breakable_block_update` | 128 | Update of a breakable vid-comic block: intact (state 1), breaking with debris and sparks (2), gone (3) and growing back (4). |
| 6636 | `vidcomic_rocket_shooter_update` | 15 | Update of a vid-comic enemy that cycles through up to four attacks: each state is run by its own handler, followed by the common hit and movement upkeep. |
| 6651 | `vidcomic_rocket_update` | by code | Rocket update. |
| 6682 | `vidcomic_hazard_update` | 1 | Update of the rising hazard (probably acid or lava): runs the init, waiting or rising state, then rebuilds the surface and checks whether the hero is in it. |
| 7702 | `vidcomic_falling_piece_update` | by code | Update of the falling piece a rocket leaves: it spins and falls until it lands or leaves the view, then explodes with a sound, damage, sparks and debris and is removed. |
| 7705 | `vidcomic_l35_announcer_update` | 1 | Update of the level's line announcer (probably voice-over): initializes it, plays the next due line when nothing else is playing, and drops its own line when it has to. |

## How the parts work

### Gameplay

`gameplay/aim_l35_cone_target_search.c`:

- `aim_l35_cone_target_search`: from its matched twin `aim_cone_target_search` (itself from the draft of
  `aim_l28_cone_target_search`)

`gameplay/pickups/vendor_offers_item_vidcomic5.c`:

- `vendor_offers_item_vidcomic5`: Returns whether the vendor offers an item on the given level: always in challenge
  mode, for item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that
  level's byte at `level_visited` is set.

`gameplay/vidcomic/vidcomic_block_chain_break.c`:

- `vidcomic_block_dispose`: Disposes of a broken block: drops the hero's references to it, then removes it, or moves
  it to state 3 when pvars+0x98 says it grows back.
- `vidcomic_block_intact_update`: Upkeep of an intact block: a timed one breaks after the hero has stood on it long
  enough; a hit takes health and changes the model to a more damaged class, breaking it (state 2) at zero.
- `vidcomic_block_init`: Sets up a block: stand timer, health and model by variant, its linked moby and, the first
  time, the shared particle emitter.
- `vidcomic_block_chain_break`: Probes a short line to each side of the block in +x, -x, +z and -z and breaks any
  intact block of class 0x1D64 to 0x1D66 found there.

`gameplay/vidcomic/vidcomic_block_hit_sparks.c`:

- `vidcomic_block_hit_sparks`: Sprays sparks from a hit breakable block in both directions along an axis of the
  hero's weapon, more weakly when the hit did not come from that weapon.

`gameplay/vidcomic/vidcomic_breakable_block_update.c`:

- `vidcomic_block_particle_update`: Particle update for the block's effect: a new particle is placed around the
  block (drifting outward while it breaks); each tick it fades, drifts and shrinks.

`gameplay/vidcomic/vidcomic_camera_follow.c`:

- `vidcomic_camera_follow`: Computes the vid-comic camera position for this frame: x and z are fixed, follow the
  hero or follow the ground depending on the settings' modes, the pull-back distance grows to fit the linked cuboid,
  and small movements are ignored.

`gameplay/vidcomic/vidcomic_falling_piece_update.c`:

- `vidcomic_falling_piece_spawn`: Spawns a falling piece (class 0x1E16) with the given velocity, scale and gravity
  and a random spin.

`gameplay/vidcomic/vidcomic_hazard_area_settings.c`:

- `vidcomic_hazard_area_settings`: Looks up which of the moby's four trigger areas contain the hero.
- `vidcomic_hazard_rise`: Rising state of the hazard: eases the rise speed toward the area's value, raises the
  surface, keeps it from lagging too far behind the camera (probably) and caps it at the maximum.
- `vidcomic_hazard_wait`: Waiting state of the hazard: starts rising once the hero is in one of its areas and the
  moby has been triggered.

`gameplay/vidcomic/vidcomic_hazard_build_surface.c`:

- `vidcomic_hazard_build_surface`: Rebuilds the hazard's shape for this frame across the camera's view: its box
  matrix and inverse, the two mobys that follow the camera, and the strip of point pairs for the surface and front
  face.

`gameplay/vidcomic/vidcomic_hazard_init.c`:

- `vidcomic_hazard_init`: Initializes the rising hazard: scales its four rise speeds by 0.02, sets the start height,
  activates the linked moby, resolves its linked cuboid and second table entry, and moves to state 1.

`gameplay/vidcomic/vidcomic_hazard_touch_hero.c`:

- `vidcomic_hazard_touch_hero`: When the hero is in the hazard's area: puts him into state 0xA0 if he is deep below
  the surface, or damages him if he is just below it.

`gameplay/vidcomic/vidcomic_l35_announcer_update.c`:

- `vidcomic_l35_announcer_init`: Initializes the announcer: clears its progress and once-only trigger flags.
- `vidcomic_l35_announcer_cancel_line`: Clears the announcer's pending flag when the line state at
  `sound_stream_state` shows a line numbered 7000 or more, or cancels the line through `stream_voice_play_preloaded`
  in one particular state of it.
- `vidcomic_announcer_play_next`: Plays the announcer's next due line: first the five opening lines in order, then
  lines tied to the hero entering cuboids, his state, the hazard reaching him and similar events, each once.

`gameplay/vidcomic/vidcomic_rocket_fire_trail.c`:

- `vidcomic_rocket_fire_trail`: Emits the rocket's fire trail: one orange or pale yellow puff behind it each call
  and, one time in eight, a second larger one.
- `vidcomic_rocket_sparks`: Emits one spark particle of the rocket's trail, yellow or cyan at random.
- `vidcomic_rocket_glow`: Emits the rocket's glow: a small drifting particle and a large still one at the rocket's
  position.

`gameplay/vidcomic/vidcomic_rocket_shooter_init_attacks.c`:

- `vidcomic_rocket_shooter_pick_attack`: Chooses the enemy's next attack (random or in turn), works out the angles
  from its point 2 to the attack's two target cuboids and sets the delay before it.
- `vidcomic_rocket_shooter_upkeep`: Common upkeep of the enemy: flashes and takes damage (dying in state 0x42, else
  flinching with a push), dies if it falls below its home height, stays in the hero's y plane and keeps the hero from
  overlapping it.
- `vidcomic_rocket_shooter_init_attacks`: Sets up the enemy's attacks: counts the usable entries and records the
  angles from its point 2 to each one's two target cuboids.

`gameplay/vidcomic/vidcomic_rocket_spawn.c`:

- `vidcomic_rocket_spawn`: Spawns a rocket at pos flying at angle ang in the x/z plane, with its starting velocity,
  acceleration and lifetime.
- `vidcomic_hazard_raise_entries`: Raises the height (+8) of every active 0x20-byte entry in the moby's pvars by
  rise, capped at max_height.

`gameplay/vidcomic/vidcomic_shooter_set_state.c`:

- `vidcomic_shooter_set_state`: Puts this rocket-firing enemy into a new state and starts that state's animation,
  setting the playback speed where the state needs its own.
- `vidcomic_shooter_attack_aimed`: Aimed attack of the rocket enemy: waits out the pause before a burst, then fires
  rockets at an interval, sweeping or randomizing the aim between the action's two angles.
- `vidcomic_shooter_attack_level`: Level-shot attack of the rocket enemy: like the aimed attack, but each rocket
  flies straight left or right, on the firing frame of animation 4.
- `vidcomic_rocket_shooter_flinch`: State 1 of the rocket enemy: falls under gravity and, once the animation has
  played far enough, goes to wait, walk or turn depending on whether it is at its post and facing the right way.
- `vidcomic_shooter_wait`: Waiting state of the rocket enemy: turns when the hero is on its other side, and starts
  an attack once the pause is over, the enemy is in view and the hero is inside its attack area.
- `vidcomic_shooter_walk`: Walking state of the rocket enemy: steers toward its post along x, scales the walk
  animation with its speed, and returns to waiting on arrival.
- `vidcomic_shooter_turn`: Turning state of the rocket enemy: rotates its yaw toward left or right (facing the hero
  when it is at its post, the post otherwise), then goes on to wait or walk.

`gameplay/vidcomic/vidcomic_spark_spray.c`:

- `vidcomic_spark_spray`: Sprays count yellow spark sprites from around a point, thrown roughly along the given
  direction with random spread.

### Ui

`ui/menu_rows_refresh_unlocked_vidcomic5.c`:

- `menu_rows_refresh_unlocked_vidcomic5`: Refreshes the flag of each entry in the table (probably which menu entries
  are unlocked): set by one bit of `popup_seen_bits`, any bit of a list, D_00142693, or challenge mode, according to
  the entry's kind.

`ui/unlock_menu_refresh_entries_vidcomic5.c`:

- `unlock_menu_refresh_entries_vidcomic5`: Refreshes the flag of each entry in the table (probably which menu
  entries are unlocked).

`ui/unlock_refresh_rows_forced_vidcomic5.c`:

- `unlock_refresh_rows_forced_vidcomic5`: Refreshes the flag of each entry in the table (probably which menu entries
  are unlocked).

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 5618 | `sparkle_vanish_moby_update` | 50 |
| 5587 | `vidcomic_crawler_update` | 26 |
| 6833 | `func_L01_00516468` | 6 |
| 5751 | `vidcomic_weapon_pickup_update` | 5 |
| 6960 | `vidcomic_triggered_emitter_update` | 5 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 5988 | `splash_emitter_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6389 | `vidcomic_damage_volume_update` | 1 |
| 6576 | `layered_water_update_l02` | 1 |
| 6834 | `bobbing_sparkle_object_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |
| 7801 | `vidcomic_exit_update` | 1 |
| 8029 | `vidcomic_titanium_bolt_update` | 1 |

23 more placed mobys have a class without an update function: scenery and marks for the code.
