# Code index: enemies

Every file with functions of this system, with one line about the main function of each. How the system works is in
[shared_enemies.md](../shared_enemies.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/enemies/`

| File | Functions | What it has |
|---|---:|---|
| `carrier_glows_draw.c` | 1 | Runs `carrier_muzzle_glow_draw` and then `carrier_joint_glows_draw` on the same argument. |
| `enemy_death_8c4.c` | 2 | Death routine of this enemy: the first time, spawns a moby of class 0x8C4 and adds to the UID's kill count; then breaks up and removes the two linked mobys and reports the kill. |
| `enemy_find_target.c` | 1 | Chooses a seeker's target, a zone's or else the best of the hero, roster enemies and class 0xCB and 7107 mobys in range, and writes it with its aim point to the record at pvars +0xC. |
| `enemy_group_alert.c` | 2 | Alerts the moby's group: walks the group's member list and sets the alert word in the pvars of members of classes 0x161E and 0xEA3. |
| `enemy_knockback_update.c` | 1 | Runs one frame of the hit block that enemy_take_hit fills: applies the effect kind and, for states 0 to 2, the knockback motion. |
| `enemy_reset_to_start.c` | 1 | Resets the enemy to its saved start position and angles: full health, hit and target data cleared, sounds stopped, then state 7. |
| `enemy_select_aim_target.c` | 1 | Chooses what a shooter aims at and records it in the target block its pvars point to. |
| `enemy_spawner_activate.c` | 1 | Activates a spawner: clears its counters, enters state 2 and, if its progress flag conditions allow, spawns the initial batch. |
| `enemy_spawner_counts_for_win.c` | 3 | Returns 1 for a spawner whose objective is kills and counts toward winning the mission. |
| `enemy_spawner_fill_carrier.c` | 2 | Spawns up to budget enemies from the four second-set groups, starting with a different group each time, puts each batch in a moby group and records it. |
| `enemy_spawner_init.c` | 1 | Sets up an enemy spawner from its placement data: computes the total spawn budget (-1 for endless), counts and compacts its two sets of spawn points, fills in default shares for the first set and enters state 1. |
| `enemy_spawner_kill_count.c` | 6 | Returns the spawner's kill count. |
| `enemy_spawner_kill_progress.c` | 1 | Returns the spawner's progress toward its kill goal, 1.0 being complete, or -1 for an endless spawner with no measurable goal unless allow_endless is set. |
| `enemy_spawner_pick_point.c` | 2 | Picks the next spawn point moby, from the first or second set so that the first set's share stays near first_set_share, randomly or in turn. |
| `enemy_spawner_reset_carrier.c` | 3 | Resets the spawner's carrier moby, owned by the spawner, and runs its class setup. |
| `enemy_spawner_spawn.c` | 1 | Spawns a wave of count enemies the way the spawner is set up: through its carrier, as saucers, as class 0x1AB4, or directly. first_set_share is the share for the first spawn point set. |
| `enemy_spawner_spawn_class_1ab4.c` | 2 | Spawns up to count class 0x1AB4 mobys, each with a two-eyed Tyhrranoid (0x16E4) when a point is free and four one-eyed ones (0x16BD), and links them to it. |
| `enemy_spawner_spawn_wave.c` | 2 | Spawns up to count mobys of class oclass at free spawn points, grouping them and running a first update; first_set_share applies to the first spawn point set and with_effect adds the spawn effect. |
| `enemy_spawner_stop.c` | 7 | Shuts a spawner down: registers it in the mission's spawner list if it asks for that, then enters state 3 while spawned enemies are still alive, else state 1. |
| `enemy_spawner_tracked_value.c` | 4 | Returns the value that the spawned class's kind-6 interface gives for the first spawned moby, or 0 with none. |
| `enemy_spawner_wave_size.c` | 1 | Returns how many enemies the spawner should spawn now, or 0: it checks its progress flags, the live limit, the wave size, free pool mobys and the remaining budget. |
| `enemy_streak_shot_draw.c` | 1 | Draws the shot: textured streaks trailing behind it along its velocity, a spinning quad, and two camera-facing glows. |
| `enemy_streak_shot_spawn.c` | 2 | Spawns the shot moby (class 0xF7A) for an owner with a velocity, start position and damage value, lit like the owner, and throws two bursts of sparkles. |
| `flying_enemy_end_frame.c` | 1 | End-of-frame upkeep for the flying enemy: ticks its two timers and state frame counter, updates a joint layer, probes the ground when it is drawn and within 24 units of `camera_transform_florana`, bobs it and banks it into its motion. |
| `mecha_tyhrranoid_copy_spawn_settings.c` | 2 | Copies behavior settings from another moby's pvars (probably its spawner's) into this Mecha-Tyhrranoid's, and resets its animation. |
| `mecha_tyhrranoid_die.c` | 5 | Death of a Mecha-Tyhrranoid: counts certain kinds of kill toward the skill points of levels 4, 12 and 18, plays its sound and explosion unless pvars +0x5E is set, and reports the kill. |
| `mecha_tyhrranoid_hide.c` | 5 | Puts a Mecha-Tyhrranoid into hiding: hides it, turns its collision off, stops its sounds and sets state 0x10. |
| `mecha_tyhrranoid_init.c` | 1 | Float literals carry 9 significant digits: this gcc rounds shorter decimals one ulp off. |
| `mecha_tyhrranoid_launch.c` | 1 | Launches a Mecha-Tyhrranoid: places it at position facing yaw, gives it forward and upward speed, remembers the launching moby in pvars +0x3B8, starts it small and puts it in state 0x11. |
| `mecha_tyhrranoid_perceive.c` | 1 | Perception and damage pass of the Mecha-Tyhrranoid: handles incoming hits and infection, joins the enemy roster, looks for a target every 8 frames and notes when the hero is inside its area. |
| `mecha_tyhrranoid_update.c` | 1 | Per-frame update of the Mecha-Tyhrranoid. |
| `twin_side_spray_emit.c` | 1 | Fires two particle sprays, one to each side of the moby, then sets the timer in its pvars to a random delay (75 to 150 frames) before the next. |
| `two_post_ambush_enemy_update.c` | 2 | Update of a level 8 enemy that works from two posts, each with its own path, area and linked object: it moves to a free post, walks toward its target, lobs shots, strikes up close, returns home, and breaks the linked objects when it uses them or dies. |
| `two_post_enemy_common_update.c` | 1 | Per-frame update of an enemy moby: sets it up in state 0, handles hits and infection, runs the death routine when its damage record says so, and picks its team and target. |
| `tyhrranoid_aim_joint.c` | 3 | Twists a joint layer's yaw towards the target, within the two angle limits; the angle is negated for moby flag 0x8000. |
| `tyhrranoid_can_engage.c` | 1 | Returns whether the Tyhrranoid may go after its target. |
| `tyhrranoid_copy_settings.c` | 1 | Copies a Tyhrranoid's settings (zones, radii, paths, areas and flags) from the pvars of source into those of moby, probably when a spawner creates it, and switches to animation 0. |
| `tyhrranoid_die.c` | 1 | Kills the Tyhrranoid: counts certain kills towards skill points on levels 12 and 18, deletes its pack and hands out the rewards for a kill. |
| `tyhrranoid_enter_start_state.c` | 1 | Puts the Tyhrranoid in its starting state. |
| `tyhrranoid_find_dormant.c` | 2 | Returns the first class 0x1B39 moby in group g that is in the dormant state 0x25, or 0 if there is none. |
| `tyhrranoid_four_eyed_perceive.c` | 1 | Runs the Tyhrranoid's common per-frame work: hits, losing the pack at low health, death, pack exhaust, infection, target search and joint layers. |
| `tyhrranoid_four_eyed_shot_spawn.c` | 1 | Spawns the Tyhrranoid shot moby (class 0x1BF4) at pos, turned to face dir, with the owner, shot type and one extra word stored for its update. |
| `tyhrranoid_four_eyed_update.c` | 1 | Update of the class 0x1B39 Tyhrranoid, flying with what is probably a jetpack or on foot: a state machine for waiting, path following, moving to attack spots, shooting, melee, retreating and appearing. |
| `tyhrranoid_hover.c` | 6 | Hovers in place: bobs the moby, stops its movement and turning, and eases its tilt back to level. |
| `tyhrranoid_init.c` | 1 | Sets up the Tyhrranoid on its first update: health, damage, knockback and walker settings, the starting state and, when flying, the class 0x1C8E pack it wears. |
| `tyhrranoid_missile_trail_draw.c` | 1 | Draw callback of the homing projectile: draws a glowing arc from joint 0 back along the stored trail points. |
| `tyhrranoid_missile_update.c` | 2 | Update of a homing projectile. |
| `tyhrranoid_pick_spot.c` | 1 | Picks a spot from area idx: the listed cuboid that scores highest for distance from the target minus half the distance from the moby. |
| `tyhrranoid_remove.c` | 2 | Removes the moby: if the word at pvars +0x260 is set, hands it to class 0x19E1's routines (the second only when b is non-zero), else deletes it. |
| `tyhrranoid_reset.c` | 1 | Chooses flying (byte +0x95 = 0, when pvars +0x3AB is set) or on foot (1), clears the has-retreated flag at pvars +0x3AF and enters the starting state. |
| `tyhrranoid_saucer_update.c` | 58 | Per-frame update of the Tyhrranoid saucer. |
| `tyhrranoid_start_attack.c` | 5 | Starts the next attack: state 16 if the flag at pvars +0x3AE is set, else state 10 (move to a spot) if there is an area at pvars +0x390, else state 13. |
| `tyhrranoid_three_eyed_die.c` | 7 | Handles a Tyhrranoid's death: counts kills toward skill points by level, killer class or weapon, removes its gun and credits the kill. |
| `tyhrranoid_three_eyed_reinstate.c` | 32 | Puts the Three-Eyed Tyhrranoid back into play at its home point and facing: restores its scale, collision and visibility, spawns its gun if it has none, and switches to state 0xB. |
| `tyhrranoid_three_eyed_update.c` | 8 | Update of the Three-Eyed Tyhrranoid: runs the setup, hides it and its gun while the mode word `game_mode_current` is 2 or (level 13) the point at `camera_position` is outside its shape group, swaps in a stronger or alternate model on some levels, then runs perception and the state table. |
| `tyhrranoid_two_eyed_death_callback.c` | 1 | Death-list callback of the Two-Eyed Tyhrranoid: removes it with `tyhrranoid_two_eyed_remove`, including the second class 0x19E1 interface call. |
| `tyhrranoid_two_eyed_release.c` | 1 | Removes a Two-Eyed Tyhrranoid with `tyhrranoid_two_eyed_remove`, without the second class 0x19E1 interface call. |
| `tyhrranosis_prop_setup.c` | 1 | First-frame setup: in state 0 it sets mode bit 0x8000 if the first pvar word is non-zero, sets mode bit 1 and moves to state 1. |
| `zapper_enemy_update.c` | 3 | Update for an enemy that shoots zaps from two joints. |
