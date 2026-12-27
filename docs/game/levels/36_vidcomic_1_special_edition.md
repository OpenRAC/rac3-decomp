# Vid-comic 1 Special Edition (level 36)

A remake of the first vid-comic with its own boss.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/36_vidcomic_1_special_edition/` (15 files: gameplay 11, moby 1, ui 3).
The pvars of its classes are in [`include/pvars/vidcomic_1_special_edition.h`](../../../include/pvars/vidcomic_1_special_edition.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 5575 | `vidcomic_l36_bomb_update` | by code | Update of a thrown bomb: sets its scale and, in state 0, moves it, spins it about two axes and runs `bouncing_bomb_tint` on it. |
| 5736 | `vidcomic_l36_boss_update` | 1 | Update of the vid-comic boss. |
| 5758 | `vidcomic_l36_boss_body_update` | 1 | Update of the boss's robot body, which loses pieces as it is damaged. |
| 6252 | `vidcomic_holo_shield_update` | by code | Updates the vid-comic's Holo Shield. |
| 6403 | `vidcomic_flying_charger_update` | 1 | Updates a flying vid-comic enemy (probably): it waits to be triggered, patrols between random points, pauses facing the hero, charges past him, and is stunned when it hits something; after its last stun it goes back to waiting. |
| 6409 | `vidcomic_particle_jet_update` | 2 | Updates a particle jet that can be switched off by triggering it: it emits, and while triggered it has no collision and winds down over its timer. |
| 6463 | `vidcomic_destructible_emitter_update` | 2 | Updates a destructible spinning particle source (probably): sets up the shared emitter once, spins, and when destroyed (state 0x42) emits for 67 frames while fading out. |

## How the parts work

### Gameplay

`gameplay/aim_cone_target_search.c`:

- `aim_cone_target_search`: Finds the object for the shooter to aim at from a point: one close in front of the hero
  at once, else the nearest one near the given yaw and pitch with a clear line of sight.

`gameplay/pickups/vendor_offers_item_vidcomic_l36.c`:

- `vendor_offers_item_vidcomic_l36`: Returns 1 if `challenge_mode_active` (challenge mode) holds, or if id passes
  its unlock test: id 0x67 needs the byte `tyhrranosis_boss_defeated_flag`, an id in the table needs its entry to
  equal index or that entry's flag in `level_visited` to be set.

`gameplay/vidcomic/unlock_menu_refresh_entries_vidcomic_l36.c`:

- `unlock_menu_refresh_entries_vidcomic_l36`: Recomputes the flag byte of every entry in the level table
  `unlock_menu_entries` by its kind: one bit of `popup_seen_bits`, all the bits of a list, the bit alone, or challenge
  mode (`challenge_mode_active`).

`gameplay/vidcomic/vidcomic_body_piece_joint.c`:

- `vidcomic_body_piece_joint`: Returns the joint point index that the given loose piece flies back to when the body
  reassembles.
- `vidcomic_body_grab_piece`: Finds a one-point loose piece of the body after skipping the first skip of them, marks
  it as held and returns it, or 0 if there are not that many.
- `vidcomic_body_piece_throw`: Throws a held piece: gives both its points the velocity v and marks it as thrown.
- `vidcomic_boss_body_shed_pieces`: Breaks off the parts whose health thresholds lie between old_health and
  new_health: hides each on the body and spawns it as a loose piece flying in a randomized direction.

`gameplay/vidcomic/vidcomic_bomb_fly.c`:

- `vidcomic_bomb_fly`: Moves the bomb by its velocity and applies gravity.
- `vidcomic_bomb_explode`: Explodes the bomb: spawns the explosion, damages what is around it with a push toward the
  hero's side, and removes the moby.

`gameplay/vidcomic/vidcomic_flying_charger_update.c`:

- `vidcomic_flying_charger_post_update`: Common end of that enemy's update: keeps it in the hero's plane, applies
  its yaw and pitch, lets it affect the hero in most states, and puts it back at the center of its cuboid if it leaves
  it.
- `vidcomic_particle_jet_emit`: Emits the jet's particles: a rate scaled by the remaining timer builds up, and each
  whole unit spawns one rising sprite near the moby in the color held in its pvars.
- `vidcomic_destructible_emitter_particle_update`: Particle update for that emitter: places a particle at random in
  a disc above the owner, lets it rise, and sets its color (alpha from its remaining life) and size.
- `vidcomic_destructible_emitter_take_damage`: Applies pending damage to the moby's health (with a hit flash and
  cooldown) and switches it to state 0x42 when health runs out or the hero comes within
  `vidcomic_emitter_trigger_distance_l36`.

`gameplay/vidcomic/vidcomic_holo_shield_update.c`:

- `vidcomic_holo_shield_wall_draw`: Draw callback for the standing Holo Shield: at each of its 28 wall points draws
  two billboards rolled in opposite directions and a quad that distorts the picture behind it.
- `vidcomic_holo_shield_hit_draw`: The same draw as `vidcomic_holo_shield_wall_draw` with a different billboard
  color, used while the Holo Shield reacts to a hit.
- `vidcomic_holo_shield_wall_animate`: Animates the Holo Shield's 28 wall points (turns each 5 degrees about the up
  axis through the shield and bobs it) and queues the draw callback; hit picks the hit-reaction color.
- `vidcomic_holo_shield_flight_draw`: Draws the Holo Shield in flight: six billboards on top of each other, rolling
  at different rates from a phase in its pvars that it advances each call.
- `vidcomic_holo_shield_particles`: Emits the flying Holo Shield's particles: embers every 0.1 units between its old
  and new positions, an occasional fire puff in its first 50 frames, and three sprites on a turning triangle around
  it.
- `vidcomic_holo_shield_distort_quad_draw`: Draws a textured quad of the given size at pos, facing the point
  `camera_position` (probably the camera) and moved lift units towards it, then draws it again with the frame copy as
  its texture to distort what is behind.

`gameplay/vidcomic/vidcomic_l36_boss_body_update.c`:

- `vidcomic_body_piece_spawn`: Spawns a loose piece of the body: a copy of the parent showing only the given mesh
  part, with the given velocity (slightly randomized) and spin.
- `vidcomic_body_piece_update`: Update of a loose piece: fades it by distance to the hero while free, runs its
  physics unless it is being held, and lets it hurt the hero while thrown.
- `vidcomic_body_piece_physics`: Physics of a one-point piece: falls under gravity, and on hitting something bounces
  and rolls, turning speed along the surface into spin until it comes to rest.
- `vidcomic_body_piece_physics_pair`: Physics of a long piece with two end points: each end falls and bounces on its
  own, the distance between them is restored, and the moby follows their midpoint and angle.
- `vidcomic_boss_body_burst`: Blows the destroyed body apart: spawns pieces for parts 6 to 11, stores them in the
  body's piece list and scatters their end points away from the hit.
- `vidcomic_body_piece_update_points`: Reads the joint positions for this piece's part into its one or two points,
  sets its collision radius, and shifts it onto the hero's y plane.
- `vidcomic_boss_body_damage_update`: Handles hits on the body (health, sound, hit reaction, shedding or bursting),
  updates its loose pieces and hurts the hero with its limbs and attacks.
- `vidcomic_boss_body_reset`: Resets the body to whole: all six breakable parts shown, no loose pieces, timers and
  velocity cleared.

`gameplay/vidcomic/vidcomic_l36_boss_update.c`:

- `vidcomic_boss_pick_attack`: Picks the boss's next attack at random by the weights in
  `vidcomic_l36_boss_attack_weights`, never repeating the previous one, and marks it as new.
- `vidcomic_boss_pick_spot`: Picks one of three hover spots in the arena at random and makes it the boss's target.
- `vidcomic_boss_steer`: Steers the hovering boss toward its target, which bobs up and down: turns its velocity
  within a limit and a wavering top speed, braking as it gets close, then moves it.
- `vidcomic_boss_damage_update`: Handles hits on the boss (health, knockback, recoil), tilts it toward where it is
  heading or toward the hero, hurts the hero on contact while it hovers and updates its health bar value.
- `vidcomic_l36_boss_init`: Initializes the boss: saves its position, finds its linked cuboids and mobys, and
  derives the arena's x and z limits from the arena cuboid.

`gameplay/vidcomic/vidcomic_l36_camera_update.c`:

- `vidcomic_l36_camera_update`: Computes the vid-comic camera position for this frame.

### Moby

`moby/moby_l36_rotate_about_point.c`:

- `moby_l36_rotate_about_point`: Turns the moby by the angles (x, y, z) and shifts its position by how far that
  rotation moves the offset from the moby to pivot.

### Ui

`ui/holo_shield_slot_add_vidcomic.c`:

- `holo_shield_slot_add_vidcomic`: Records a value (probably a moby) in the first empty one of the four slots at
  `holo_shield_slots_vidcomic_1_special_edition`; does nothing when all are taken.
- `holo_shield_slots_full_vidcomic`: Returns 1 when all four slots at `holo_shield_slots_vidcomic_1_special_edition`
  are in use, else 0.
- `holo_shield_slot_remove_vidcomic`: Removes a Holo Shield from the four shield slots.

`ui/menu_1c3_refresh_rows_vidcomic_l36.c`:

- `menu_1c3_refresh_rows_vidcomic_l36`: Recomputes the flag byte of every entry in the level table `menu_1c3_rows`
  by its mode: a bit of `popup_seen_bits`, any bit of a list, or the byte D_00142693; challenge mode
  (`challenge_mode_active`) also sets it.

`ui/menu_1c4_refresh_rows_vidcomic_l36.c`:

- `menu_1c4_refresh_rows_vidcomic_l36`: Recomputes the flag byte of every entry in the level table `menu_1c4_rows`
  by its mode: a bit of `popup_seen_bits`, all the bits of a list, or the byte D_00142693, each overridden by
  D_001D9358; other modes are always set.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 6893, 6895, 6934 | `moving_l30_platform_update` | 59, 7, 5 |
| 5618 | `sparkle_vanish_moby_update` | 50 |
| 5735 | `func_L01_00516468` | 29 |
| 5705 | `vidcomic_arc_hazard_update` | 25 |
| 6810 | `vidcomic_l31_enemy_update` | 12 |
| 5718 | `vidcomic_thrower_update` | 11 |
| 5700 | `vidcomic_enemy_update` | 8 |
| 6960 | `vidcomic_triggered_emitter_update` | 5 |
| 6940 | `triggered_swing_update` | 4 |
| 6833 | `placement_delete` | 3 |
| 6389 | `vidcomic_damage_volume_update` | 2 |
| 4963 | `vidcomic_hero_start_update` | 1 |
| 5726 | `vidcomic_boss_update` | 1 |
| 6220 | `vidcomic_level_update` | 1 |
| 6997 | `vidcomic_camera_moby_update` | 1 |

49 more placed mobys have a class without an update function: scenery and marks for the code.
