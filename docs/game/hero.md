# The hero

The hero is the one that the player moves. He has one record, `struct Hero` ([`hero.h`](../../include/structs/hero.h)),
and a moby that shows him: his body. The record is at the same address on PAL and NTSC-U. The multiplayer game uses other
code and another record, `struct MpHero` ([`mp_hero.h`](../../include/structs/mp_hero.h)), see
[below](#the-hero-of-the-multiplayer-game).

## Whom the player moves

`Hero.body_kind` says who the body is, and `hero_set_character` changes it:

| Kind | Who | Notes |
|---|---|---|
| 0 | Ratchet | the full path through `hero_tick` |
| 1 | Clank | throws (`clank_throw_update`), can call his helpers |
| 2 | Giant Clank | |
| 3 | Ratchet in the Tyhrra-Guise | talks with Tyhrranoids by buttons (`guise_talker_update`) |
| 5 | Qwark in the vid-comics | side view: `hero_update_vidcomic` puts his y back to `Hero.pos_y` in each frame |

All other bodies than Ratchet take a shorter path, `hero_tick_other_body`.

## One frame

`hero_tick` runs after all mobys. For Ratchet it does this:

1. `hero_anim_update` moves the animation on by a frame.
2. `hero_update` reads the sticks (the d-pad counts when the stick is near its middle) and runs `hero_update_state`, then
   keeps a trail of past places and angles and rebuilds the matrix.
3. It looks around: the material of the floor (`hero_floor_material`), a ledge (`hero_detect_ledge`), a rail
   (`hero_find_rail`), a zip line (`hero_find_zipline`) and targets of the swingshot.
4. `hero_transitions` decides on a new state.
5. The colour of the model, the list of enemies near him, delayed sounds, effects at his joints.
6. The items in his hands, his head and eyes, the shadow, and the copy of his data that the camera uses.

In a scene (game modes 2 and 6) it stops after step 4.

## States

The state is a number (`Hero.state`), and each state has a type (`Hero.state_type`) that puts similar ones together, such
as all jumps. The known ones are in [`hero_state.h`](../../include/enums/hero_state.h). Three functions share the work:

| Function | What it does |
|---|---|
| `hero_transitions` | asks what may start now: buttons, falling, water, hits |
| `hero_change_state` | leaves the old state, stores it in the history and sets speed, gravity and animation for the new one |
| `hero_update_state` | runs the state for a frame: a `switch` with more than a hundred numbers |

`hero_can_change_state` can refuse a change. The last 16 states are kept, so code can ask `hero_was_in_state_within`.

Some levels have their own copy of these functions with states of their own: Florana, Marcadia, Aquatos, Thran, the
Clank level of the Holostar Studios and the vid-comics.

## Movement

- **On the ground** `hero_stick_move` turns the stick into an angle and a speed, `hero_ground_probe` finds the ground,
  its slope and its material, and `hero_ease_to_ground` pulls him onto it with a spring.
- **Walls** take away the part of the speed that goes into them (`hero_wall_slide`, for walls steeper than 50 degrees).
- **Jumps** are set up in `hero_change_state` with a height and a gravity. After the highest point the gravity is a bit
  stronger.
- **Platforms** carry him: `hero_platform_carry` adds the way that the platform made in this frame.
- **Gravity** has three modes, picked by `hero_pick_gravity_mode`: 0 is straight down, 1 and 2 are for levels with a
  gravity of their own, such as magnetic paths and the moons of Obani.
- **Water** has two groups of states: on the surface and below it. `hero_enter_water` and `hero_leave_water` change
  between them.
- **Swingshot**: three searches find the three kinds of target (classes 0x323, 0x2F6 and 0x99D).

## Being hit

`hero_take_hit` looks at the damage queue for a hit on his body. It picks the state for the hit, adds the push, and sets
the time in which he can't be hurt again. `hero_damage` takes the health. The damage depends on:

- the armour (`hero_armor_damage_factor`),
- how the player is doing in this part of the level. After more than six deaths in one area, and when he had a lot of
  trouble there, the damage is reduced by up to half. With no death or one, and little trouble, it is 20 or 10 percent
  more. This stops once the area is done.

The Shield Charger takes a hit before the health does.

## Health and levels

The hero gets experience for enemies (`hero_xp`). `hero_xp_levels` walks the table of levels: each level that he has
reached adds to his greatest health. `xp_level_check` looks every frame if a new one was reached.

## Items

An item is a number. `item_weapon_rows` gives its row in the weapon table ([weapons.md](weapons.md)). He has slots: the
hand, the feet, the back and more. `hero_item_request` asks for an item, `hero_item_switch` changes the hand, and
`hero_items_frame` makes and moves the mobys of what he holds. The gadgets' models are loaded when they are taken out
(`gadget_select`).

Square brings out the wrench, Circle the gun. The quick select has two rings that the player fills himself.

## The hero of the multiplayer game

Every player has a record of the class family `MpHero`. The local ones and the remote ones have different functions
(tables `mp_local_hero_vtable` and `hero_remote_mp_vtable`) and different fields at the end. A local hero is moved by the
pad and sends his place, state and aim to the others (`hero_update_local_mp`). A remote one is moved by what arrives. His
health and other important numbers are scrambled in memory ([protected-values.md](protected-values.md)).

## Code

`src/levels/shared/hero/`; see the [index](code/hero.md).
