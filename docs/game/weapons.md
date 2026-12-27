# Weapons

## The weapon table

Each item has one row for each of its levels, a `struct WeaponRow` ([`weapon.h`](../../include/structs/weapon.h)). The
rows are data in every level's program. A row has the name, the model, the slot, the animations, the ammo, the damage,
the range, the speed of fire, and the experience that the next level needs. `item_weapon_rows` says which row an item uses
now, so a level-up only changes that number.

## Levels

A kill gives experience to the weapon that made it (`item_xp`). When it is enough for the row, the game goes to mode 8 and
shows the change (`weapon_upgrade_frame`), and `weapon_level_up` moves the item to the row in `next_row` and fills its
ammo. Levels are numbered from 0 in the code: V1 is 0. Weapons look at the level of their row for what is new: more
shots, homing, mines, acid.

The multiplayer game does this in its own way: the levels last until the end of the match, and the settings of the match
say which weapons are allowed (`weapon_enabled_mp`).

## How a gun works

A gun in the hand is a moby whose update function does nearly everything:

1. It follows the hand of the hero (`moby_attach_to_joint`).
2. It looks for a target: `gun_target` takes the locked target, or else asks `gun_aim_target` for the best one in a cone
   in front of the hero.
3. When the fire button is held, the time since the last shot has passed and there is ammo, it spawns a shot and plays
   the firing animation (`hero_fire_anim`). Without ammo it plays the empty sound.
4. It draws its muzzle flash and moves its light.

A shot is a moby too. Each frame it moves, tests the line between its old and its new place, and on a hit it queues
damage (`damage_queue_add`) and makes its explosion. `blast_damage_apply` hurts all in a list and pushes them outwards.

## The weapons and gadgets

"Class" is the class of the moby in the hand.

| Name | Class (data) | Update | What it does |
|---|---|---|---|
| Shock Blaster | 6243 | `shock_blaster_update` | fires a ray (`shock_blaster_ray_spawn`) |
| Shock Cannon | 6274 | `shock_cannon_update` | the Shock Blaster at level 5; its rays move and burn on |
| Nitro Launcher | 6245 | `nitro_update` | lobs a charge (`nitro_charge_update`) that ends in a blast (`nitro_blast_update`); from level 2 on the blast leaves acid |
| Nitro Launcher, level 5 | 6277 | `nitro_v5_update` | throws several blasts and works out where they land |
| N60 Storm | 6334 | `n60_update` | two muzzles, bullets that fly (`n60_bullet_update`) |
| Plasma Whip | 6211 | `plasma_whip_update` | a rope of nine links; level 4 sends a shock wave |
| Infector | 6241 | `infector_update` | a blob that turns enemies against each other (`infector_blob_update`) |
| Infector, level 5 | 6278 | `infector_v5_update` | the same with its own shot |
| Suck Cannon | 6235, 6290 | `suck_cannon_update` | takes enemies in and shoots them out (`suck_shot_spawn`) |
| Spitting Hydra | 6222, 6991 | `hydra_update` | marks several targets while the button is held and spits an arc to each |
| Agents of Doom | 6226 | `agents_glove_update` | throws a pod that lets out up to four agents; at most eight live |
| Flux Rifle | 3076 | `flux_scope_update` | a scope to aim through, one strong shot |
| Annihilator | 6244 | `annihilator_update` | guided missiles; from level 2 on they leave mines |
| Annihilator, level 5 | 6279 | `annihilator_v5_update` | runs the same update |
| Holo Shield Glove | 6253 | `holo_shield_update` | puts up a wall that stops shots; at most four stand |
| Disc Blade Gun | 6246, 7236 | `disc_blade_update` | discs that bounce on |
| Rift Inducer | 6250, 7271 | `rift_inducer_update` | opens a rift that pulls enemies in (`rift_update`); at most six are open |
| Qwack-O-Ray | 6256, 7267 | `qwack_update` | a beam that turns an enemy into a duck; the duck lays eggs that explode |
| RY3NO | 6257, 7649 | `ryno_update` | volleys of 8 or 16 missiles; at level 5 a sun that hurts all enemies within 60 units |
| Miniturret Glove | 3162 | `miniturret_update` | throws a turret (`miniturret_turret_update`) |
| Lava Gun | 1481, 3161 | `lava_gun_update` | a stream that leaves pools |
| Shield Charger |  |  | `shield_charger_fire` puts a shield round the hero |
| Bouncer | 3604, 3742 | `bouncer_update` | a canister that bursts into bomblets |
| Plasma Coil | 3146 | `plasma_coil_update` | charges, then a ball that arcs to several enemies |
| Plasma Storm | 1482 | `plasma_storm_update` | the last upgrade of the Plasma Coil |
| Bomb thrower | 192 | `bomb_launcher_update` | a held gun that lobs bombs |
| Wrench | 71 | `wrench_update` | item 9; its look follows the greatest health |
| Swingshot (Hypershot) | 6367 | `swingshot_update` | a claw on a cable (`swingshot_claw_update`) |
| Refractor | 6238 | `refractor_update` | takes in up to four beams and sends one on where Ratchet aims |
| Heli-pack | 607 | `heli_pack_update` | on the back; spins its rotor in the glide |

The files of `src/levels/shared/` have the names that the original link order gave them, so parts of a weapon can lie in a
file with another name. `git grep -n nitro_ -- src/levels/shared` finds the parts of one weapon.

## Ammo and vendor

Ammo crates only give ammo for guns that the player owns (`ammo_crate_gun_allowed`). An ammo pickup fills the gun whose
row names its class. The vendor (`vendor_update`, `vendor_frame`) opens when the hero is within 16 units and closes
beyond 18.

## Weapons of enemies and turrets

`laser_bolt_update`, `drone_shot_update`, `energy_shot_update`, `ember_shot_update`, `homing_rocket_update` and
`small_missile_draw`'s file have the shots of enemies. Lasers that are part of a puzzle are in `laser_emitter_update`,
`laser_relay_init` and `laser_receiver_update`: a beam that hits the held gadget is sent on to a receiver.

## Code

`src/levels/shared/weapons/`; see the [index](code/weapons.md).
