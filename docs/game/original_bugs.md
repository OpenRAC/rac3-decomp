# Bugs of the original game

Mistakes in Insomniac's own code. The decompilation keeps them, because the code must match, and a port that wants to play
the same must keep them too. This page is a selection, sorted by what they do. **All** that were found have a `BUG:`
comment beside the code:

```sh
grep -rnw "BUG" src include
```

(assumed) means that it looks like a mistake, but what was meant is a guess. All of this was read in the code. Nothing was
tried in a running game. The function to look at is in the second column. The NTSC-U version has the same bugs, in the
function with `_us` behind its name, unless the table says otherwise.

## Bolts, menus and saves

| What happens | Where |
|---|---|
| One of the small bolt models (class 0xE) never appears: its test asks for 50 bolts, which a test before it already took | `bolt_coin_spawn` |
| A byte that should unlock an entry of the special features list has no effect: the next line writes over it with the test for challenge mode | `popup_unlock_list_refresh`, `crash_site_unlock_list_refresh` and the same function of other levels |
| A test compares the address of an array with zero, so its branch never runs | `camera_options_refresh_values` |
| The widths of a list are filled for each row, but cleared and added up for each column (assumed) | `list_widget_fit_columns` |

## Movement and camera

| What happens | Where |
|---|---|
| The drops of a splash start a little off: x is used where y should be | `moby_knockback_step` |
| A second limit on a counter does nothing: under 18 is always under 25 too | `hero_transitions`, `hero_transitions_vidcomic` |

## Effects

| What happens | Where |
|---|---|
| **PAL only:** a part of the big explosion is missing. It belongs to the counts 54 to 58, but the timer starts at 50. NTSC-U starts at 60 | `explosion_update` |
| Debris runs out up to three times too fast in its later states, because each test ticks the timer again | `particle_update_debris`, `particle_update_tinted_debris`, `particle_update_gray_fall_fade_mp`, `particle_update_blue_fall_fade_mp` |
| Random numbers are made and thrown away | `particle_spawn_snowflake`, `particle_update_debris` |
| A shot leaves its trail in a direction that nothing sets | `lobbed_l05_shot_update` |

## Random numbers that are not random

`rand_int(low, high)` is `rand() % (high - low + 1) + low`. With the limits the wrong way round it gives another range, or
always the same number. `rand_below(1)` is always 0, and `rand_range` with two equal limits always gives that limit.

| Call | Gives | Where, for example |
|---|---|---|
| `rand_int(-1, -3)` | always -1 | `shock_cannon_update`, `infector_throw_spray`, `weapon_upgrade_fx_update` |
| `rand_int(-2, -4)` | always -2 | `eruptor_blast_update`, `nitro_blast_update`, `holo_shield_update` |
| `rand_int(10, 5)` | 10 to 13 | `cutscene_burst_emitters_update` |
| `rand_int(15, 11)` | 15 to 17 | `particle_spawn_ranged_ember_smoke` |
| `rand_int(150, 100)` | 150 to 198 | `wrench_update`, `blitzer_duck_particles`, `qwack_duck_egg_update` |
| `rand_below(1)` | always 0 | `bolt_coin_spawn_glints`, `particle_spawn_fireball` |
| `rand_range(0, 0)` | always 0 | `thrown_object_update`, `suck_cannon_shot_update` |

The negative ones are the turning speed of a particle, so all of them turn at the same speed (assumed).

## Important for a port: memory that is used by mistake

On the PS2 these do no harm, or give the same odd result each time. On another machine they can act differently.

**Particles and mobys that are used after they were given back**

- `particle_spinning_fade_update`, `particle_flame_emitter_update`, `particle_update_rippling_drift`: the freed particle is
  still changed in the same frame.
- `particle_fire_vent_update`: a vent whose time is over still hurts the hero in that frame.
- `lobbed_l05_shot_update`: a shot below height 0 is removed, but goes on for the rest of the frame.
- `cuboid_flame_bursts_update`: gives a new state to the moby that it has just removed.
- `droid_spawner_update`, `ball_bot_spawner_moby_update`: remove the same moby again in every frame until the respawn. The
  second one makes the sound and debris again each time.

**Values that nothing has set**

- `sound_pan`: takes the length of a vector without a value, probably where the distance to the listener was meant.
- `gui_page_init`: copies a header without a value into each page.
- `glow_strands_draw`: reads `inactive` before it is set for the first time.
- `lobbed_l05_shot_update`: `drift_axis`, as above.

**Wrong bytes**

- `ber_node_write_header` (multiplayer menu): writes 0x50 for a length that is not known. BER uses 0x80 (assumed).

## Code without an effect

Both branches of a test do the same in about 20 functions, such as `ryno_update`, `hero_attack_start`,
`hover_vehicle_fly`, `overlay_update` and `camera_swing_follow`. The test could go, but the compiled code has it.
