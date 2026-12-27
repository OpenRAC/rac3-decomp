# Obani Draco (level 21)

The third moon of Obani, a disco where Courtney Gears fights the hero. `boss_fight_controller` runs the stages of the
fight, `obani_boss_update` the boss.

Missions, by their texts on the disc **(data)**:

- Beat Courtney Gears

Facts come from the C if there is no tag. **(data)** is read from the PAL disc: the class table of the level, its
placed mobys and its texts. The words are in [conventions](../conventions.md).

The code of this level alone is in `src/levels/21_obani_draco/` (47 files: enemies 14, gameplay 28, ui 5).
The pvars of its classes are in [`include/pvars/obani_draco.h`](../../../include/pvars/obani_draco.h).

## Objects of this level

| Class | Update | Placed (data) | What it does |
|---|---|---|---|
| 3127 | `obani_help_zone_trigger_update` | 1 | Trigger moby: when the hero is inside the shape group given by its third pvar, calls `help_show_throttled`. |
| 6812 | `obani_timed_blast_hazard_update` | 48 | Timed hazard cycle: waits, then, if the hero is at least a set distance away, sets off effects on this moby or on every group member of the same class. |
| 6980, 6981, 6982 | `obani_colour_lamp_update` | 28, 32, 32 | While the moby is visible, advances the shared light colors and, in state 1, gives the moby the color that matches its class (0x1B44 upward). |
| 6984 | `obani_sparking_breakable_update` | 22 | Breakable object: once damaged it throws debris and bolts and hides, then emits 15 timed particle bursts and removes itself. |
| 7021 | `obani_float_lamp_update` | 79 | Update for a floating moby with blinking lights: unless pvars +0x58 is set, any damage destroys it; otherwise it sets itself up, then keeps aiming at the hero and blinking. |
| 7109 | `obani_boss_update` | 1 | Per-frame update of the level's boss: reacts to the commanded mode (byte +0x95), runs the state machine (moves, shots, melee, hits and death), comments on the hero's health and keeps itself inside the arena. |
| 7116, 7117, 7118 | `holo_screen_update` | 14, 22, 12 | Update of a display screen moby (probably a hologram): each state picks which texture is shown and how it scrolls, some flickering between pictures on a timer. |
| 7192 | `obani_teleporter_update` | 12 | Update of an enemy that teleports, fading out (state 7) and back in (state 8) in a burst of pink and purple particles. |
| 7227 | `boss_fight_controller` | 1 | Controller for a staged fight: it drives one class 0x1BC5 boss moby and a group of helpers through states 1 to 8 (waiting for the hero, attack phases, defeat) and handles phase music and dialogue. |
| 7263 | `obani_floor_damage_trigger_update` | 1 | Update of an invisible hazard: hides itself on the first frame, and while the hero's +0x35C points at it and the hero's +0x360 is set (probably standing on it) queues damage to the hero. |
| 7275 | `obani_bullet_update` | by code | Update of a straight-flying shot: moves it along its forward axis, ends it after 250 frames, and on hitting something bursts in an explosion (a Holo Shield hit also makes the shield react). |
| 7276 | `obani_homing_shot_update` | by code | Update of a homing shot: turns its heading slightly toward the target while the target is ahead, moves it, sweeps for hits and queues its draw. |
| 7277 | `obani_shockwave_update` | by code | Update of the arc shock wave: counts its age, starts a 12 frame fade after 120 frames and removes it when the fade ends. |
| 7289 | `obani_flame_shot_update` | by code | Update of a fire projectile: moves it 0.3 units along its direction, keeps its looping sound going, leaves three flame puffs and damages what it touches. |

## How the parts work

### Enemies

`enemies/boss_fight_boss_move_next_spot.c`:

- `boss_fight_boss_move_next_spot`: Sends the boss to the fight position next to its current one, one step up or
  down at random, wrapping around the six positions.
- `boss_fight_boss_withdraw`: Calls the boss's state-change function with 0 unless it reports being busy.

`enemies/boss_fight_boss_place_opposite_hero.c`:

- `boss_fight_boss_place_opposite_hero`: Unless the boss is already occupied, moves it to a point 9 units from the
  arena center on the side away from the hero, facing the center.

`enemies/boss_fight_count_for_substate.c`:

- `boss_fight_count_for_substate`: Returns one of the four bytes after the start of counts, chosen by the moby's
  byte +0xBC.

`enemies/boss_fight_first_frame_init.c`:

- `boss_fight_first_frame_init`: On the first frame (state 0) clears the placed-helper count and moves to state 1,
  returning 1; otherwise returns 0.

`enemies/boss_fight_group_follow_health.c`:

- `boss_fight_group_follow_health`: Walks the moby group (vars +0x34), lists the members
  `boss_fight_group_member_is_out` rejects, and when the moby's byte +0x20 changes from a value other than 0 and 1
  runs `boss_fight_group_member_set_variant` on a random half of them; then, when the listed share is above the ratio
  in the vars of entity (vars +0x24), `phoenix_actor_enter_state_6` on one of them at random.
- `boss_fight_machines_produce`: Calls `item_machine_request_item` with 0 on every member of the group whose id is
  at pvars +0x3C.
- `obani_boss_camera_setup`: Sets the camera distance to 7 units and tilts it by 20 degrees.
- `obani_boss_keep_in_arena`: `segment_clip_vertical_cylinder` takes a float (in $f12) after its seven pointers:
  retail loads the 9.0f of the range test straight into $f12 because the same value is that argument.
- `obani_boss_state_is_6`: Returns 1 if the moby's state is 6.
- `boss_fight_line_start`: Starts line idx from the moby's table at pvars +0x80 (probably a voice line), unless it
  was already used and force is 0, or the moby is already in a substate.
- `boss_fight_line_stop`: If the moby is in a substate, clears its current line and returns it to substate 0.
- `boss_fight_line_finished`: Whether the moby is set up (vars +0xCC is not -1) and its busy byte is clear.

`enemies/boss_fight_group_member_is_out.c`:

- `boss_fight_group_member_is_out`: Returns 1 when the moby is in state 6; the group controller counts such members
  as out.
- `obani_boss_collision_clear`: Clears the moby's word (its collision data).

`enemies/boss_fight_group_member_set_variant.c`:

- `boss_fight_group_member_set_variant`: Unless the moby is in state 6, moves it to state variant + 1, keeping its
  substate.

`enemies/boss_fight_health_below_percent.c`:

- `boss_fight_health_below_percent`: Returns 1 if the boss's health is below the given percentage of its maximum; 0
  if not, or if percent is null.

`enemies/boss_fight_helpers_deploy_floor.c`:

- `boss_fight_helpers_deploy_floor`: Brings back every helper waiting in status 1: places it at a random point
  within 4 units of the arena center, clear of the hero and of other helpers, facing the hero.

`enemies/boss_fight_helpers_fill_spots.c`:

- `boss_fight_helpers_fill_spots`: Places inactive helpers, one at a time, into random free fight positions until
  count of them have been placed or no helper or position is left.

`enemies/boss_fight_helpers_order_attacks.c`:

- `boss_fight_helpers_order_attacks`: For every helper in status 3 whose ready check passes, calls its first
  function with 0 (probably telling it to attack).
- `check_00338C20`: Reports through `out` that both busy flags (0x7B, 0x7E) are clear.
- `boss_fight_helpers_cleared`: Returns 1 when no helpers are left to deal with: none are out (or one is and the
  boss holds a position) and none are waiting.

`enemies/boss_fight_helpers_recall.c`:

- `boss_fight_helpers_recall`: While fewer than the wanted number of helpers are attacking, picks a random idle
  helper in the fight positions and orders it into state 1.

`enemies/boss_fight_tally_fighters.c`:

- `boss_fight_tally_fighters`: from rac2-decomp's func_00325DA0 (the list walk)
- `boss_fight_boss_send_to_spot`: Sends the boss to fight position idx, facing the arena center, if that position is
  free.

### Gameplay

`gameplay/obani_boss_appear.c`:

- `obani_boss_is_defeated`: Returns 1 when the health in the moby's pvars is zero or less.
- `obani_boss_is_hit_reacting`: Returns 1 when the moby is in state 0x18.
- `obani_boss_get_vtable`: from rac4-decomp's func_L01_003CC6B0
- `obani_boss_start_attack`: Unless the moby is in state 0x18 or 0x19, stores mode in pvars +0x303 and moves it to
  state 1, substate mode + 2.
- `obani_boss_start_taunt`: If the moby is in state 1 and still has health, restarts state 1 with substate 1 and
  returns 1; otherwise returns 0.
- `obani_boss_vanish`: Stores order in pvars +0x301, then moves the moby to state 1, substate 7 and returns 1,
  unless it is already in substate 7 or in state 0x18 or 0x19.
- `obani_boss_appear`: Like the substate 7 request, but for substate 8: also clears bit 1 of the moby's mode flags
  and gives it a new position and rotation.
- `obani_boss_set_movement_enabled`: Sets the two floats at pvars +0xEC and +0xF0 (probably movement settings) to
  0.3 and 0.02 when enable is set, or clears both.
- `obani_boss_set_health_floor`: Stores a halfword at pvars +0x304.
- `obani_boss_set_status`: Stores the byte at pvars +0x300.
- `obani_boss_get_status`: Returns the byte at pvars +0x300.
- `obani_boss_set_order`: Stores the byte at pvars +0x301 (probably the last requested order).
- `obani_boss_get_order`: Returns the byte at pvars +0x301.
- `obani_boss_set_spot`: Stores the byte at pvars +0x302.
- `obani_boss_get_spot`: Returns the byte at pvars +0x302.
- `obani_boss_is_hidden`: Returns 1 when the moby is in substate 9.
- `obani_boss_is_warping`: Returns 1 when the moby is in substate 7 or 8.

`gameplay/obani_boss_is_waiting.c`:

- `obani_boss_is_waiting`: Returns 1 when the moby is in substate 0, or in both substate 1 and state 1.

`gameplay/obani_boss_part_setup.c`:

- `obani_boss_part_setup`: Removes the moby if it has no pvars; on its first frame sets bit 0 of the flags at pvars
  +0x6C.

`gameplay/obani_boss_target_is_boss_class.c`:

- `obani_boss_target_is_boss_class`: Returns 1 if the moby at D_001A73E8 exists and its class is 0x1C6B, 0x1C6C or
  0x1C6D.

`gameplay/obani_boss_update.c`:

- `obani_boss_init`: On the first frame (state 0) sets up the boss's movement and combat pvars, scales its health by
  the percentage for the current fight phase and enters state 1.
- `obani_boss_upkeep`: Boss upkeep: advances the fight phase flags on a fresh start, limits incoming damage so
  health cannot fall far below the phase floor, may switch to state 14 or 15 when hit in state 13 (probably a dodge),
  and looks for a target.
- `obani_boss_attack_square_draw`: Draw callback: draws a textured square 1.8 units from the moby's position in each
  direction, at the height of joint 0 and turned toward it.

`gameplay/obani_breakable_emit_sparks.c`:

- `obani_breakable_emit_sparks`: Emits two sprays of particles from a random point on a small ring in front of the
  moby, then uses up one of the remaining bursts and sets a random delay until the next.

`gameplay/obani_bullet_update.c`:

- `obani_bullet_spawn`: Spawns a straight shot (class 0x1C6B) for owner at pos flying along dir, with the given
  target and damage, and returns it (0 if no slot is free).
- `obani_shot_emit_trail`: Emits one trail sprite at the shot's position, living 20 to 30 frames with a random spin.
- `obani_homing_shot_spawn`: Spawns a homing shot (class 0x1C6C) for owner at pos flying along dir toward target,
  and returns it (0 if no slot is free). a is the initial spin angle and b the damage.
- `obani_homing_shot_draw`: Draw callback of the homing shot: spins it, draws it with up to three fading copies at
  its earlier positions, then shifts the position history.
- `obani_homing_shot_square_draw`: Draws one horizontal square (texture 0x65, pink, half-diagonal 2) at pos, turned
  by ang, with the given alpha.

`gameplay/obani_colour_lamp_colours_advance.c`:

- `obani_colour_lamp_colours_advance`: Once per frame, fades the three shared colors toward their targets; every 150
  frames the targets rotate through the palette.

`gameplay/obani_cutscene_screen_register.c`:

- `obani_cutscene_screen_register`: Sets up a screen effect record, and on level 21 during scene 2 registers its
  draw through `cutscene_screen_setup`.

`gameplay/obani_draco_scene_update.c`:

- `obani_draco_scene_update`: Per-frame update of the level's cutscenes: adjusts flags and lighting pulses of
  particular moby classes in the scene's moby list, then runs level 21's timed particle and sparkle effects according
  to the scene number and frame.

`gameplay/obani_flicker_quad_draw.c`:

- `obani_flicker_quad_draw`: Draws one flickering textured quad at the fixed placement in
  `obani_flicker_quad_placement`, with a random alpha and gray level h; the value at p is scrolled by a each call and
  wraps within +-0.05, and c scales the corners.

`gameplay/obani_flicker_quad_layers_draw.c`:

- `obani_flicker_quad_layers_draw`: Draws two layers of the flickering quad with different sizes, scroll speeds and
  brightness.

`gameplay/obani_float_lamp_aim.c`:

- `obani_float_lamp_aim`: Eases the look-at point at pvars +0x40 toward the hero when close (else toward a point
  below the moby) and builds the joint rotation at pvars +0x10 that aims at it.

`gameplay/obani_float_lamp_blink.c`:

- `obani_float_lamp_blink`: Once per frame, updates three shared blinking colors, each with its own random timer,
  and gives the moby the one chosen by pvars +0x50.

`gameplay/obani_float_lamp_destroy.c`:

- `obani_float_lamp_destroy`: Destroys the moby with a sound, debris, glint pieces, sparks, an explosion and dropped
  bolts, then removes it.
- `obani_float_lamp_init`: Sets up a floating moby: stores a look-at point 1 unit below it, picks a random turning
  speed and moves it to state 1.

`gameplay/obani_shockwave_spawn.c`:

- `obani_shockwave_spawn`: Spawns an arc shock wave (class 0x1C6D) for owner at pos, heading a radians and doing b
  damage, with random jitter values for its 28 segments, and applies its first damage.
- `obani_shockwave_damage`: Damages what the shock wave reaches this frame: its radius is the growth rate times its
  age (at least 0.75), and after the first frame only mobys near the rim, within 42.5 degrees of its heading and close
  to its height, are hit.
- `obani_shockwave_draw`: Draws the arc shock wave: a curved translucent sheet of 5 by 10 quads at its current
  radius, then three jittering strands of 28 segments, all fading with the fade timer.

`gameplay/obani_teleporter_order_appear.c`:

- `obani_teleporter_get_vtable`: from rac4-decomp's func_L01_003CC6B0
- `obani_teleporter_order_attack`: Orders the enemy to attack (state 4, substate 2), storing mode in pvars +0x303.
- `obani_teleporter_order_idle`: Moves the enemy to state 3, substate 1 unless it is already in that substate or
  dying.
- `obani_teleporter_order_vanish`: Records order in pvars +0x301 and makes the enemy teleport out (state 7, substate
  3).
- `obani_teleporter_order_appear`: Records order in pvars +0x301 and, unless already in substate 3, moves the enemy
  to the given position and rotation and makes it teleport in (state 8).
- `obani_teleporter_set_movement`: Sets the two floats at pvars +0xEC and +0xF0 (probably movement settings) to 0.3
  and 0.02 when enable is set, or clears both.
- `obani_teleporter_set_status`: Stores the byte at pvars +0x300 (probably the last completed order).
- `obani_teleporter_get_status`: Returns the byte at pvars +0x300.
- `obani_teleporter_set_wanted_status`: Stores the byte at pvars +0x301 (probably the requested order).
- `obani_teleporter_get_wanted_status`: Returns the byte at pvars +0x301.
- `obani_teleporter_set_spot`: Stores the byte at pvars +0x302.
- `obani_teleporter_get_spot`: Returns the byte at pvars +0x302.
- `obani_teleporter_is_hidden`: Returns 1 when the enemy is in substate 4; if it is also in state 9, moves it back
  to state 1.
- `obani_teleporter_is_teleporting`: Returns 1 when the enemy is in substate 3.
- `obani_teleporter_is_idle`: Returns 1 when the enemy is in substate 1.
- `obani_teleporter_is_attacking`: Returns 1 when the enemy is in substate 2.
- `obani_teleporter_is_ready`: Returns 1 when the enemy is in substate 0.

`gameplay/obani_teleporter_perceive.c`:

- `obani_teleporter_perceive`: Per-frame senses and damage of the enemy: probes the ground when near the camera or
  hero, updates infection and damage, joins the enemy roster while alive (team 5 when infected, else 3) and in state 4
  looks for a target every eighth frame.
- `obani_teleporter_reset`: Resets the enemy: restores full health, clears its targeting, hides it without
  collision, stops its sounds, then puts it in state 1, substate 4.

`gameplay/obani_teleporter_square_draw.c`:

- `obani_teleporter_square_draw`: Draw callback: draws a flat additive square (texture 0x65, half-diagonal 1.8)
  centered under the moby at the height of its joint 1, with its corners turned toward that joint.

`gameplay/obani_teleporter_update.c`:

- `obani_teleporter_init`: On the first frame (state 0), sets up the enemy's pvars (health 25 if none is set,
  movement and effect settings), resets it and returns 1.

`gameplay/obani_timed_blast_shot_spawn.c`:

- `obani_timed_blast_shot_spawn`: Spawns a class 0x1C79 moby 0.25 units from the given moby along its matrix row,
  with its rotation and forward axis; stores twice arg1 in pvars +0x14.

`gameplay/pickups/vendor_offers_item_obani.c`:

- `vendor_offers_item_obani`: Returns 1 when `challenge_mode_active` does, for key 0x67 when
  `tyhrranosis_boss_defeated_flag` is set, or when the key's entry in the table `vendor_item_levels` names a1 or has
  its flag in `level_visited` set; otherwise 0.

### Ui

`ui/holo_screen_draw.c`:

- `holo_screen_draw`: Draws the screen as up to three stacked quads: a band 0.1 tall with its own tint sweeps up the
  1.4 unit tall picture, with the normal picture below and above it.

`ui/menu_1c3_refresh_rows_obani.c`:

- `menu_1c3_refresh_rows_obani`: Sets the flag of every entry of the table `menu_1c3_rows` from its bit or list of
  bits in `popup_seen_bits`, from D_00142693, or from challenge mode (probably which list items are unlocked).

`ui/menu_1c4_refresh_rows_obani.c`:

- `menu_1c4_refresh_rows_obani`: Sets the flag of every entry of the table `menu_1c4_rows` from its bit or list of
  bits in `popup_seen_bits`, from D_00142693, or from a global override (probably which list items are unlocked).

`ui/unlock_menu_refresh_entries_obani.c`:

- `unlock_menu_refresh_entries_obani`: Walks a table ending in a zero entry and sets each entry's flag according to
  its mode, from bits of the array `popup_seen_bits`, challenge mode or fixed rules (probably which list items are
  unlocked).

## Shared objects placed here (data)

Classes whose update other levels have too. The shared pages describe them.

| Class | Update | Placed |
|---|---|---|
| 6983 | `galactic_ranger_shot_expire` | 40 |
| 7132 | `zapper_enemy_update` | 37 |
| 7584 | `jagged_beam_update` | 29 |
| 3174 | `floating_attachment_moby_update` | 13 |
| 7081 | `func_L21_003BE250` | 8 |
| 7135 | `func_L01_003D4C00` | 6 |
| 3305 | `scenery_color_pulse_update` | 5 |
| 501, 511 | `crate_update` | 1, 3 |
| 3168 | `teleporter_pad_l02_update` | 4 |
| 6465 | `item_machine_update` | 4 |
| 6576 | `layered_water_update_l02` | 4 |
| 805 | `checkpoint_moby_update` | 3 |
| 2000 | `func_L01_0033D390` | 3 |
| 3171 | `bank_reward_trigger` | 3 |
| 11 | `vendor_update` | 2 |
| 3950 | `cutscene_trigger_update` | 2 |
| 7131 | `func_L21_003AB4A0` | 1 |

58 more placed mobys have a class without an update function: scenery and marks for the code.
