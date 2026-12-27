# Veldin (level 1)

The first level. Tyhrranoids invade the Kyzil Plateau, the home of Ratchet and Clank, and the hero fights his way
through with the Galactic Rangers. Two sizes of carriers bring more Tyhrranoids. The level also teaches the controls:
`veldin_events_update` queues the help messages as the hero enters marked cuboids.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/01_veldin/` (29 files: effects 2, enemies 5, gameplay 8, moby 5, ui 3, vehicles 1, weapons 5).
The pvars of its classes are in [`include/pvars/veldin.h`](../../../include/pvars/veldin.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3107 | `veldin_events_update` | 1 | Update for Veldin's scripted-events moby: queues help messages when the hero enters given cuboids, gives two items once their flags are set, wakes a moby group when a moby's interface flag is set, and repeatedly launches something (`strip_shot_spawn`) from `veldin_launch_origin` toward a point swept between two positions. |
| 4912 | `veldin_ship_flight_update` | 1 | Update for a moby that runs a ship flying along a spline during a camera flythrough: spawns the ship moby and its parts, steers it from point to point while easing yaw and pitch, then ends the sequence, changes screen and removes itself. |
| 5860 | `tyhrranoid_two_eyed_update` | 23 | Update for the Two-Eyed Tyhrranoid. |
| 6217 | `campaign_ember_shot_update` | by code | Update of a fiery shot moby: state 1 moves it by its velocity and frees it past the map edge or after 150 frames; on a hit it moves to the hit point and damages what it touched; state 2 spawns the explosion; state 4 waits a few frames and removes it. |
| 6577 | `carrier_update` | 3 | Update for an armed carrier moby (probably a Tyhrranoid vehicle) with a pilot and riders: sub-state picks when to move along its paths or attack, and the state handles rising, driving, turning to the target, swinging a sustained shot, firing bursts and dying. |
| 6606 | `veldin_breakable_update_a` | 6 | Breakable object: once it takes a hit it plays its sound, throws debris, drops bolts and removes itself. |
| 6607 | `veldin_breakable_update_b` | 10 | Breakable object: once it takes a hit it plays its sound, throws debris, drops bolts and removes itself. |
| 6739 | `veldin_explosive_breakable_update` | 3 | Explosive breakable: on a hit it shakes the camera (probably), throws off a class 0x1A53 piece along the hit's push, scatters debris, damages everything around it and removes itself. |
| 6740 | `veldin_piece_breakable_update` | 3 | Breakable: on a hit it shakes the camera (probably), throws off a class 0x1A54 piece along the hit's push and removes itself, without the blast damage of `veldin_explosive_breakable_update`. |
| 6836 | `small_carrier_update` | 1 | Update for a smaller path-bound carrier (probably a Tyhrranoid vehicle): drives along its path, turns towards the target and fires bursts, and on death throws debris and releases its passengers. |
| 7467 | `veldin_breakable_spawner_update` | 4 | Update of a breakable moby: once it has a pending hit, plays its class sound 0, throws its debris pieces, spawns a moby of class 0x1E80 at its place, drops bolts and calls func_00439300 on it (probably removing it). |
| 7693 | `random_roll_breakable_update` | 11 | Update of a breakable moby: once it has a pending hit, plays its class sound 0, throws its debris pieces, spawns a randomly rolled moby of class 0x1E3D, drops bolts and removes itself. |
| 7717 | `delayed_effect_update` | by code | State update of a delayed effect moby: state 0 sets it up, state 1 waits, state 2 counts down the timer at pvars+8 before triggering, state 3 spawns the effect and state 4 removes the moby. |
| 8018 | `burst_l01_effect_update` | by code | Update of a moby that sheds particles from its points. |

## How the parts work

### Effects

`effects/debris_throw_towards_camera.c`:

- `debris_throw_towards_camera`: Throws one chunk of debris from the given point with a random speed, pitch, color
  (one of two) and lifetime, its yaw within 90 degrees either side of the direction from the moby to the camera.
- `spinning_sprite_burst`: Spawns n spinning sprite particles at the position, each with a random velocity, spin,
  gravity, color pair and one of two textures; sc scales their start and end sizes.
- `moby_points_burst`: Sprays sprite particles from each of the moby's points (the count is the byte at pvars+0x5F);
  on the first frame of a state it also throws several chunks of debris from each point.

`effects/scene_smoke_puff_update.c`:

- `scene_smoke_puff_update`: Finds the class 0x19B1 moby nearest to the scene's first moby and spawns a smoke puff
  just below it, with a little random drift and extra lifetime.
- `scene_spawn_incoming`: Sends one projectile or falling object (two kinds, chosen at random) at the moby's
  position plus offset: it starts 10 to 20 units higher and up to 15 to each side and heads back with some jitter.

### Enemies

`enemies/carrier_destroy.c`:

- `carrier_muzzle_glow_draw`: Draws a glow just off joint 11 when that joint faces the camera, brighter with the
  square of the facing value.
- `carrier_joint_glows_draw`: Draws three glows at offsets from joint 8, each with its own color and two size values
  from tables.
- `carrier_destroy`: Destroys the carrier: stops its sound, removes its pilot and group, breaks it apart, spawns an
  explosion and removes the moby.

`enemies/carrier_update.c`:

- `carrier_pre_update`: Per-frame upkeep of the carrier: initializes it, holds it until the linked interface's flag
  is set, takes hits, follows its path's height, keeps the attached riders in place, joins the enemy roster and
  searches for a target.
- `carrier_init`: Initializes the carrier: walker, hit reaction and health settings; if it has a path it starts
  halfway between the path's first and last points, turned across it, and one with a trigger shape starts 5 units
  lower.
- `carrier_break_apart`: Breaks the carrier into pieces and reports it as killed.
- `carrier_update_visuals`: Per-frame visuals of the carrier: drives its joint layer, counts frames, wobbles it and,
  while visible and active, queues its glow draw callback.
- `carrier_flag_group_mobys`: Sets the word at pvars +0xD24 to 1 on every class 0x194C moby in the moby's group.
- `carrier_fire_shot`: Probably fires a shot from the carrier's gun: it starts at joint 11, nudged toward the
  camera, and heads along the line from joint 12 to joint 11 at 0.7 a frame.

`enemies/tyhrranoid_gun_glow_draw.c`:

- `tyhrranoid_gun_glow_draw`: Draw callback for the Tyhrranoid's gun: draws a glow just off joint 0 when the gun
  faces the camera enough, with color and strength rising with the square of that facing value.

`enemies/tyhrranoid_two_eyed_die.c`:

- `tyhrranoid_two_eyed_die`: Kills the Two-Eyed Tyhrranoid: removes its gun and reports the moby as killed.
- `tyhrranoid_two_eyed_post_update`: End-of-update housekeeping for the Two-Eyed Tyhrranoid: ticks its timers and
  frame counter, scales a joint layer and queues the gun's glow to be drawn.
- `tyhrranoid_group_alert`: Alerts the Tyhrranoids in the moby's group: sets the alert flag in the pvars of those of
  its own class or class 0x16E5 and of class 0x16BD.
- `find_hidden_two_eyed_tyhrranoid`: Returns the first moby of the group that has class 0x16E4 (Two-Eyed Tyhrranoid)
  and is in state 0x18 (hidden), or 0 when there is none.
- `tyhrranoid_two_eyed_launch`: Starts a Two-Eyed Tyhrranoid jumping out from a position with the given yaw: shows
  it and its gun, sets its scale and launch velocity, records the moby it was launched from, and enters state 0x19.
- `tyhrranoid_two_eyed_forget_launcher`: Clears the launched-from moby in the moby's pvars.
- `tyhrranoid_two_eyed_drop_in`: Starts a Two-Eyed Tyhrranoid's drop-in from a position with the given yaw: like
  `tyhrranoid_two_eyed_launch` but with its own scale and speed constants and no launching moby.
- `tyhrranoid_two_eyed_copy_spawn_settings`: Copies the spawn settings held in the spawner moby's pvars into the
  Tyhrranoid's: target-search values, path and shape group indices and the linked moby, then blends to animation 5.
- `tyhrranoid_two_eyed_class_value_get`: Returns the constant 0.45.

`enemies/tyhrranoid_two_eyed_update.c`:

- `tyhrranoid_two_eyed_perceive`: Perception and damage for the Two-Eyed Tyhrranoid, run first in its update:
  initializes it in state 0, takes hits, alerts its group, joins the team roster and searches for a target (team
  depends on whether it is infected).
- `tyhrranoid_two_eyed_init`: Initializes a Two-Eyed Tyhrranoid: walker, hit reaction and health settings, then its
  starting state (dropped by a class interface, hidden, tied to a linked moby or idle), and on levels 1 and 0x60
  spawns its gun.
- `tyhrranoid_two_eyed_remove`: Removes the Tyhrranoid and its gun.

### Gameplay

`gameplay/veldin_cutscene_screens_update.c`:

- `veldin_cutscene_screens_update`: Resets the screen effect settings and, on level 1 in scene mode 3 or 4, sets up
  that mode's screen effect.

`gameplay/veldin_events_check_target_state.c`:

- `veldin_events_check_target_state`: Classifies a moby's state byte: returns 1 for state 8 or 9, -1 for state 11
  and 0 for any other.

`gameplay/veldin_moby_copy_spawner_settings.c`:

- `veldin_moby_copy_spawner_settings`: Copies the spawn settings from the spawner moby's pvars into the moby's,
  defaulting two values to 15 and 100, then blends to animation 1.

`gameplay/veldin_scene_update.c`:

- `veldin_scene_update`: Per-frame update of the playing scene: fixes up its mobys by class (flags, color pulses,
  draw callbacks), then on level 1 runs timed effects for scene modes 0, 1 and 5: shots, explosions with camera shake,
  smoke and incoming objects.

### Moby

`moby/moby_fire_ranger_shot.c`:

- `moby_fire_ranger_shot`: Fires a Galactic Ranger shot from the moby's joint 0, starting at the joint's position
  and aimed along its second axis.

`moby/moby_group_is_pooled.c`:

- `moby_group_is_pooled`: Returns 1 if the group index is not 0xFF (none) and is at least the value at
  `moby_group_pool_start`, else 0.

`moby/moby_joint_glow_draw.c`:

- `moby_joint_glow_draw`: Draws a glow at the moby's point 11 when the joint's forward axis faces the camera closely
  enough: the more directly it points at the camera, the further the color is blended towards the bright one.
- `moby_joint_sprites_draw`: Draws three glow sprites at the moby's point 8, each with its own offset in the joint's
  space, color and two sizes.

`moby/moby_points_smoke_and_explode.c`:

- `moby_points_smoke_and_explode`: For each listed point, with even odds, adds a dark smoke puff and a brighter one
  scaled by sc; every 80 frames it also sets off an explosion at one of those points chosen at random.
- `moby_point_dark_smoke`: Spawns one dark smoke particle near the moby's point, jittered by up to radius, drifting
  upward and sideways within 90 degrees either side of the direction towards the camera (probably).
- `moby_point_light_smoke`: Spawns one light-colored smoke particle with blend mode 0x48 near the moby's point,
  jittered by up to radius and drifting upward; companion of the dark puff above.

`moby/moby_spawn_random_roll.c`:

- `moby_spawn_random_roll`: Spawns a moby of the given class at src's position, sized relative to src, with src's
  orientation rolled about its forward axis by a random multiple of 45 degrees and with src's lighting.
- `delayed_effect_init`: Sets up a delayed effect moby: goes to state 1 (wait to be triggered) when the timer at
  pvars+8 is zero, else to state 2 (count down), and rebuilds the rotation matrix from the angles.
- `delayed_effect_fire`: Spawns the effect named by the class number in the first pvars word: an explosion for
  0x13A1, or a Galactic Ranger shot along the moby's forward axis for 0x19C5.
- `delayed_effect_trigger`: Puts the moby in state 3, which makes a delayed effect fire, unless it is there already.

### Ui

`ui/menu_1c3_refresh_rows.c`:

- `menu_1c3_refresh_rows`: Recomputes the enabled flag of every row of the menu titled with text 0x1C3: set when its
  game bit (or any bit in its list) is set, or D_00142693 for the other modes, and always in challenge mode.

`ui/menu_1c4_refresh_rows.c`:

- `menu_1c4_refresh_rows`: Recomputes the unlocked flag of every row of the menu titled with text 0x1C4 from game
  bits (all of them for a list) or D_00142693; a non-zero `menu_rows_force_unlocked` unlocks bit rows too.

`ui/unlock_menu_refresh_entries.c`:

- `unlock_menu_refresh_entries`: Recomputes the unlocked flag of every row in the unlockable-entries menu from its
  mode: a game bit, a list of game bits that must all be set, or challenge mode.

### Vehicles

`vehicles/veldin_ship_flight_update.c`:

- `ship_parts_follow`: Moves every part moby in the list `ship_part_mobys_l01` onto the given ship: copies its
  position and joint 0's orientation, takes visibility and collision settings from each part's class, and refreshes
  angles and bounds.

### Weapons

`weapons/campaign_ember_shot_update.c`:

- `campaign_ember_shot_draw`: Draw callback of the fiery shot: advances its spin and draws three sprites at its
  position, one of them at a random angle.
- `campaign_ember_shot_trail_emit`: Leaves the fiery shot's trail between its previous and current positions: ember
  particles spaced along the segment and, at random, a smoke puff.

`weapons/qwack_beam_target.c`:

- `qwack_beam_target`: Picks the Qwack-O-Ray's target for this frame: an enemy within 2.5 units in front of the
  hero, else the one closest to the aim that has a clear line of sight.

`weapons/small_carrier_link_riders.c`:

- `small_carrier_link_riders`: Links a carrier to its pilot and passenger group by moby index, storing the carrier's
  index in the pilot and in every member, then seats them.
- `small_carrier_fire_shot`: Probably fires a shot from the smaller carrier's gun: it starts at joint 11, nudged
  toward the camera, and heads along the line from joint 12 to joint 11 at 0.7 a frame.

`weapons/small_carrier_update.c`:

- `small_carrier_seat_riders`: Seats the carrier's passengers: keeps the pilot on joint 1 and the group members of
  classes 0x16BD and 0x16E4 on joints 2 up, setting their animation and switching off their collision.
- `small_carrier_pre_update`: Per-frame upkeep of the smaller carrier: initializes it, takes hits, seats passengers
  while it has health, follows its path's height, joins the enemy roster and searches for a target.
- `small_carrier_init`: Initializes the smaller carrier: walker settings from its pvars, hit reaction and health,
  and, if it has a path, places it on the first point turned across the path.
- `small_carrier_remove`: Releases the carrier with its pilot and group: through the class 0x19E1 interface when
  pvars +0x240 is set, otherwise by removing each moby.

`weapons/small_carrier_update_visuals.c`:

- `small_carrier_break_apart`: Breaks the carrier into pieces and reports it as killed.
- `small_carrier_update_visuals`: Per-frame visuals of the smaller carrier: drives its joint layer, counts frames,
  bobs and wobbles it and, while visible and active, queues its joint glow draw callback.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 511 | `crate_update` | 131, 14, 41 |
| 7031 | `func_L01_00329E70` | 122 |
| 6630 | `inactive_controller_update` | 86 |
| 5821 | `tyhrranoid_one_eyed_update` | 62 |
| 6886 | `galactic_ranger_update` | 28 |
| 7032 | `actor_script_update` | 27 |
| 6306 | `mecha_tyhrranoid_update` | 18 |
| 6629 | `enemy_spawner_update` | 16 |
| 6776, 7303 | `rail_group_update` | 10, 6 |
| 3546 | `area_switch_update` | 8 |
| 6627 | `challenge_round_update` | 8 |
| 13 | `bolt_coin_update` | 7 |
| 3171 | `bank_reward_trigger` | 7 |
| 7136 | `func_L01_003D4C00` | 7 |
| 3305 | `scenery_color_pulse_update` | 5 |
| 3950 | `cutscene_trigger_update` | 5 |
| 6800 | `func_L01_003BC530` | 4 |
| 6317 | `tyhrranoid_saucer_update` | 3 |
| 6476 | `rider_carrier_update` | 3 |
| 6741 | `func_L01_003B84E8` | 3 |
| 6364 | `moby_mover_update` | 2 |
| 6431 | `func_L01_003A9928` | 2 |
| 6432 | `func_L01_003A9938` | 2 |
| 6433 | `func_L01_003A9948` | 2 |
| 6435 | `func_L01_003A9958` | 2 |
| 6437 | `func_L01_003A9968` | 2 |
| 6877 | `transport_flight_update` | 2 |
| 2000 | `func_L01_0033D390` | 1 |
| 2329 | `camera_volume_update` | 1 |
| 4909 | `lens_flare_update` | 1 |
| 6496 | `bomb_l01_update` | 1 |
| 6557 | `camera_zone_update` | 1 |
| 6625 | `mission_controller_update` | 1 |
| 6626 | `challenge_terminal_update` | 1 |
| 6628 | `mission_result_update` | 1 |
| 7046 | `ride_update` | 1 |

25 more placed mobys have a class without an update function: scenery and marks for the code.
