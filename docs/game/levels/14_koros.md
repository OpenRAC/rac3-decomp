# Koros (level 14)

The base of the Nefarious BFG on Koros. Many of its own objects are breakables that throw glints, and a beam cannon
with its own state machine guards the way to the control panel.

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/14_koros/` (29 files: collision 1, enemies 2, gameplay 13, moby 1, movie 3, particles 1, render 1, ui 3, weapons 4).
The pvars of its classes are in [`include/pvars/koros.h`](../../../include/pvars/koros.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 5658 | `koros_six_glow_update` | by code | Glow object update: on the first frame fills its pvars with the tables of points, sizes and colors for 6 glows, then runs the shared glow sprite update. |
| 5672 | `koros_glow_pair_update` | by code | Glow object update: on the first frame fills its pvars with the tables of points, sizes and colors for 2 glows, then runs the shared glow sprite update. |
| 5704 | `koros_breakable_counted_update` | 78 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and glints, drops the level's bolts and deletes itself. |
| 5706 | `koros_breakable_tall_update` | 97 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and bursts glints and spray at three heights scaled with the moby, drops the level's bolts and deletes itself. |
| 5709 | `koros_breakable_update_a` | 93 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and glints, drops the level's bolts and deletes itself. |
| 5710 | `koros_breakable_update_b` | 32 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and glints, drops the level's bolts and deletes itself. |
| 5711 | `koros_breakable_one_piece_update` | 20 | Update of a breakable object: once hit it plays its first sound, throws pieces (mask 1) and glints, drops the level's bolts and deletes itself. |
| 5775 | `koros_breakable_explode_update` | 9 | Update of a breakable object: once hit it plays its first sound, throws pieces, sprays particles and sets off an explosion, drops the level's bolts and deletes itself. |
| 5776 | `koros_breakable_cone_queue_update` | 19 | Update of a breakable object that can queue a cone mesh below itself: once hit it plays its first sound, throws pieces, sprays particles and explodes, drops the level's bolts and deletes itself. |
| 5777 | `koros_breakable_cone_build_update` | 22 | Update of a breakable object with a cone mesh: builds the mesh while `frame_counter` is zero and queues it while drawn; once hit it plays its first sound, throws pieces, sprays particles and explodes, drops the level's bolts and deletes itself. |
| 5778 | `koros_breakable_joint_spray_update` | 9 | Update of a breakable object: once hit it plays its first sound, throws all its pieces and sprays particles from its first seven joints, drops the level's bolts and deletes itself. |
| 5791 | `koros_carrier_update` | 4 | Per-frame update of a moving carrier. |
| 5792 | `koros_blast_breakable_update` | 14 | Update of a breakable object: records its bangle mask, waits for a hit, then runs its destruction. |
| 5804 | `koros_vent_moby_update` | 11 | Update of a moby that loses bangles as it is damaged: state 0 reads the bangles and health, state 1 waits for hits, state 2 vents from the broken side until a timer ends. |
| 5806 | `koros_breakable_update` | 16 | Update of a breakable object: once hit it plays its class sound, throws debris and glinting pieces, drops bolts and removes itself. |
| 5965 | `triggered_rotator_update` | 2 | Once the hero enters a trigger shape group, eases another moby's rotation by three angles (degrees) over a set time. |
| 5991 | `beam_cannon_update` | 1 | Per-frame update of a beam cannon: runs its state machine and, unless that says to stop, places the attached parts, updates the muzzle glows and queues the beam draw. |
| 6152 | `koros_single_glow_update` | by code | Update of a glow emitter: on the first frame fills its pvars with one emitter's point, size and color tables, then runs the shared update. |
| 7739 | `cuboid_flag_trigger_update_koros` | 1 | Sets the byte at D_00142760 while the hero is inside the cuboid named by the first pvar word. |

## How the parts work

### Enemies

`enemies/koros_carrier_slide.c`:

- `koros_carrier_slide`: Eases the carrier's travel towards its target distance and places it that far along its
  forward axis from home, adding rise and tilt in proportion.

`enemies/koros_carrier_update.c`:

- `koros_carrier_init`: Initializes the carrier: saves its home position, zeroes its speed and travel, records the
  second moby's rest height if it has one, and enters state 1.
- `koros_carrier_hero_in_trigger`: Returns 1 when the hero is inside the trigger cuboid whose index is in the first
  pvar word; -1 means none.

### Gameplay

`gameplay/aim_cone_target_search_l14.c`:

- `aim_cone_target_search_l14`: from this repo's `aim_cone_target_search` (its twin)

`gameplay/battledrone_show_koros.c`:

- `battledrone_show_koros`: Shows a hidden moby: clears flag bits 0x41, restores bit 0x1000 and the collision from
  its class, and sets state 1.
- `battledrone_dismiss_signal_koros`: Writes 2 to the word at pvar +0x2D0, probably telling the passenger to leave,
  and blends back to animation 0 if another one is playing.

`gameplay/item_available_on_level_koros.c`:

- `item_available_on_level_koros`: Returns 1 in challenge mode.

`gameplay/koros_breakable_cone_build_update.c`:

- `koros_breakable_cone_draw`: Draw callback: draws the cone mesh at `koros_cone_mesh` at a fixed point in the
  moby's frame, which differs for class 0x1690.

`gameplay/koros_breakable_tall_update.c`:

- `koros_breakable_burst_glints`: Throws five glint pieces and a small particle spray from pos.

`gameplay/koros_cone_draw.c`:

- `koros_cone_mesh_build`: Builds a star-shaped conical strip: vertices alternate between two radii and two heights
  around the z axis, with per-face normals and centers, one color and fixed texture coordinates.
- `koros_cone_find_facing_changes`: Finds where the cone's faces change between facing towards and away from the
  camera.
- `koros_cone_camera_opacity`: Returns an opacity from 0 to 128 that rises with the camera's horizontal distance
  outside the cone's radius at the camera's height.
- `koros_cone_draw_faces`: Draws the part of the cone strip from vertex `first` to two past `last`.
- `koros_cone_draw`: Draws the cone at a position in layers, each pulled 3% closer to the axis, drawing the faces
  turned away before the ones turned to the camera and fading when the camera is near.

`gameplay/koros_skill_breakable_update_a.c`:

- `koros_skill_breakable_update_a`: Update of a breakable object: once hit it throws its debris, plays its class
  sound, counts towards skill point 0x11 (100 destroyed), drops bolts and removes itself.

`gameplay/koros_skill_breakable_update_b.c`:

- `koros_skill_breakable_update_b`: Update of a breakable object: once hit it throws its debris, plays its class
  sound, counts towards skill point 0x11 (100 destroyed), drops bolts and removes itself.

`gameplay/koros_vent_moby_update.c`:

- `koros_vent_break_side_bangle`: Picks the side of the moby that was hit.
- `koros_vent_moby_damage`: Takes the hit's damage off the health in the first pvar word.

`gameplay/matrix4_scale.c`:

- `matrix4_scale`: Scales a 4x4 matrix by a factor into dst.

`gameplay/megabot_show_koros.c`:

- `megabot_show_koros`: Shows the moby and its part moby (pvar +0x260): clears flag bits 0x41 and restores bit
  0x1000 and the collision from their classes, then sets state 1 and starts the animation on both.
- `megabot_dismiss_signal_koros`: Writes 2 to the word at pvar +0x26C.

### Moby

`moby/koros_moby_blow_up.c`:

- `koros_moby_blow_up`: Blows the moby up: an explosion at its position, its pieces thrown with 0.7 times the
  velocity at pvar +0x1D0, and a sound of class 0x165C.

### Movie

`movie/cutscene_find_moby_by_class.c`:

- `cutscene_find_moby_by_class`: Returns the first moby of the given class in the playing cutscene's moby list, or
  0.
- `koros_cutscene_screens_update`: Resets screen effect settings and, in scene 1 on level 14, picks the screen
  effect record for the current scene frame and starts it.

`movie/koros_cutscene_spark_add.c`:

- `koros_cutscene_glow_draw`: Draw callback: draws a glow billboard halfway between the camera and a point above the
  given moby.
- `koros_spark_find_free`: Returns the index of the first free spark record of 40 (life at or below zero), or -1 if
  all are busy.
- `koros_cutscene_sparks_reset`: On scene frame 1, clears the 40 spark records and the 14 debris streak records.
- `koros_cutscene_sparks_draw`: Draw callback of the cutscene effect: draws each live spark as a growing, fading
  ring and ages it, and until scene frame 0x466 draws the widening streaks.
- `koros_spark_burst_spawn`: Spawns a burst of 15 to 20 spinning sprites scattered round a point, each drifting
  outward, about half with an extra small spark.
- `koros_cutscene_spark_add`: Adds one spark at a point on a cone round a fixed center, its angle advancing each
  frame after the start frame, then spawns a particle burst there.
- `koros_cutscene_piece_break_off`: Breaks piece `piece` off the moby: records a streak from a fixed center towards
  the camera, then throws the piece as a spinning drop.

`movie/koros_cutscene_update.c`:

- `koros_cutscene_update`: from the NTSC-U draft of `koros_cutscene_update_us`

### Particles

`particles/koros_vent_jet_emit.c`:

- `koros_vent_jet_emit`: Emits one frame of the jet venting from one of the moby's four sides: spinning sprites that
  fade as the vent timer (pvar +0x44) runs out, with an occasional glare.

### Render

`render/koros_glow_sprites_update.c`:

- `koros_glow_sprites_update`: If the moby has flags set and byte +0x31 is non-zero, spawns a sprite at each of its
  emitter points and queues the quad draw.
- `koros_glow_quads_draw`: Draw callback: scrolls the texture phase down, wrapping by 8, and draws an effect quad on
  the moby at each emitter point.

### Ui

`ui/popup_unlock_list_refresh_any_koros.c`:

- `popup_unlock_list_refresh_any_koros`: Refreshes the unlocked flag of each row in a zero-ended table (probably
  menu rows) from a game bit, a list of bits or D_00142693; challenge mode unlocks every row.

`ui/popup_unlock_list_refresh_forced_koros.c`:

- `popup_unlock_list_refresh_forced_koros`: Refreshes the unlocked flag of each row in a zero-ended table (probably
  menu rows) from a game bit, all bits of a list or D_00142693; a non-zero `popup_unlock_force_all_koros` unlocks them
  too, and other modes are always unlocked.

`ui/popup_unlock_list_refresh_koros.c`:

- `popup_unlock_list_refresh_koros`: Refreshes the flag byte of each entry in a zero-ended table (probably menu
  rows): by kind, from a game bit, all bits of a list or D_00142693, with challenge mode overriding all but kind 2;
  entry 0x1C3 is always set.

### Weapons

`weapons/beam_cannon_beam_draw.c`:

- `beam_cannon_mode_update`: Mode handler of the beam cannon.
- `beam_cannon_idle`: Idle state of the cannon: on entry picks a random wait, and goes to state 2 when it runs out.
- `beam_cannon_charge`: Turning state of the cannon: keeps aiming while a timer runs, then goes to state 4.
- `beam_cannon_hold`: Goes to state 5 (firing) once the cannon is aimed and then a timer has run out.
- `beam_cannon_fire`: Firing state: on entry finds the beam's end and starts the sounds, then recoils the two
  barrels, the second one later.
- `beam_cannon_run_states`: Runs the cannon's state machine: first the mode handler picked by moby byte +0x95, then
  the handler for the current state, rerunning on request up to five times.
- `beam_cannon_build_ribbon`: Builds the four vertices of a tapered ribbon between two points.
- `beam_cannon_scroll_uvs`: Writes the texture coordinates of a beam quad from a scroll position advanced by the
  segment length, and keeps the scroll's fraction for next time.
- `beam_cannon_set_quad_color`: Fills the four vertex colors of the beam quad with one value.
- `beam_cannon_draw_quad`: Draws the current beam quad twice with two GS blend settings, each pass with its own
  scrolling texture coordinates.
- `beam_cannon_beam_draw`: Draw callback for the cannon's shot while it is firing: a camera-facing beam from the
  muzzle towards the hit point, built from a tapered tip and fixed-length segments with scrolling textures, plus
  sparks along it late in the shot.

`weapons/beam_cannon_set_glows.c`:

- `beam_cannon_init`: Initializes the beam cannon: sets up its attachment links, ties the two barrel transforms to
  their joints, spawns the two muzzle glows and enters state 1.
- `beam_cannon_pick_random_aim`: Picks a new random aim: a pitch and a yaw within the ranges in pvars, with the yaw
  then pushed 15 degrees further from the current facing.
- `beam_cannon_turn_to_aim`: Turns the cannon's yaw and barrel pitch towards the aim angles, keeping a turning sound
  playing until both arrive.
- `beam_cannon_get_muzzle`: Gets the muzzle of the first barrel: the joint's first axis as the aim direction, and
  the point that far along it (plus recoil) from the moby.
- `beam_cannon_find_beam_end`: Finds where the shot ends: traces from 5 units past the muzzle to the maximum range
  and stores the hit point, or the far end, at pvar +0x230.
- `beam_cannon_get_flash_point`: Writes the muzzle flash point (a set distance along the barrel from the muzzle) in
  the moby's local coordinates.
- `beam_cannon_move_glows`: Moves both muzzle glow particles to the current muzzle flash point, keeping each
  vector's fourth component.
- `beam_cannon_set_glows`: Sets the size and color of the two muzzle glows for the cannon's state: growing while
  charging (3), flickering while held (4), shrinking while firing (5), and the idle color otherwise.

`weapons/koros_blast_breakable_particles.c`:

- `koros_carrier_raise_lift`: Eases the second moby's height up from its rest height.
- `koros_carrier_show_group`: Walks the moby group named at pvar +4 and shows each member of class 0x1699 or 0x16CA.
- `koros_carrier_dismiss_group`: Walks the moby group named at pvar +4, sends each member of class 0x1699 or 0x16CA
  its dismiss signal, and forgets the group.
- `koros_blast_breakable_destroy`: Destroys the object: throws debris, deals area damage if it stands upright,
  counts it towards skill point 0x11 (100 destroyed), drops bolts, spawns effects and removes the moby.
- `koros_blast_breakable_particles`: Spawns the particles of the destruction: 15 sprites flying out in random
  horizontal directions, and 40 more when the moby stands upright.

`weapons/koros_blast_controller_update.c`:

- `koros_blast_controller_update`: Moby update: on the first frame calls the set-up function that class 0x194C
  exports, then rests with no collision and its sounds stopped.

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 500, 501, 503, 504, 505, 511 | `crate_update` | 268, 8, 2, 1, 26, 20 |
| 5834 | `battledrone_update` | 97 |
| 5669 | `soldier_bot_update` | 49 |
| 5793 | `func_L01_005195E0` | 35 |
| 7558 | `container_update` | 22 |
| 3546 | `area_switch_update` | 21 |
| 6776, 7303, 7572 | `rail_group_update` | 7, 7, 1 |
| 5794 | `func_L03_00507030` | 12 |
| 5724 | `func_L14_00353F00` | 6 |
| 5785 | `megabot_update` | 5 |
| 2000 | `func_L01_0033D390` | 4 |
| 6476 | `rider_carrier_update` | 4 |
| 805 | `checkpoint_moby_update` | 3 |
| 3168 | `teleporter_pad_l02_update` | 3 |
| 11 | `vendor_update` | 2 |
| 1134 | `titanium_bolt_update` | 2 |
| 3950 | `cutscene_trigger_update` | 2 |
| 6000 | `func_L01_003B1350` | 2 |
| 2375 | `water_ambusher_update` | 1 |
| 2871 | `water_surface_update` | 1 |
| 3174 | `floating_attachment_moby_update` | 1 |
| 6576 | `layered_water_update_l02` | 1 |
| 6725 | `func_L04_00523E58` | 1 |
| 6748 | `area_l04_switch_update` | 1 |
| 7315 | `bobbing_path_object_update` | 1 |
| 7508 | `phoenix_collectible_b7_update` | 1 |
| 7936 | `vidcomic_level31_update_stub` | 1 |
| 7975 | `moby_hide_by_game_mode` | 1 |

3 more placed mobys have a class without an update function: scenery and marks for the code.
