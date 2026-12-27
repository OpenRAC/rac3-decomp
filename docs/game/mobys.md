# Mobys

A moby is any object that is not scenery. Each one is a `struct Moby` of 0x100 bytes in one long array
([`moby.h`](../../include/structs/moby.h)). NTSC-U and PAL have the same layout.

## The life of a moby

| Step | Function | What happens |
|---|---|---|
| placed | `level_load_gameplay` | the level's data has a list of mobys with class, place, size and pvars |
| spawned | `moby_spawn` | takes the first free slot of the array whose waiting time is over, gives it cleared pvars and starts it |
| started | `moby_init` | clears the record and fills it from the class: update function, model, size, collision, colour |
| run | `moby_update_all` | once a frame: animation, update function, bounds |
| removed | `moby_remove` | marks the slot free, gives back pvars and joint layers, and keeps the slot closed for two frames |

`Moby.state` also says whether a slot is used: 0xFF is the end of the array, 0xFE is a free slot and 0xFD a placed moby
that was removed. So a value of 0x80 or more means "not there".

`moby_update_all` takes the mobys that are in view, nearer to the camera than `update_dist`, or have 0xFF there
(`moby_update_list_build`), and mode flags of the moby can leave out each step:

| Bit of `mode_flags` | Meaning |
|---|---|
| 0x01, 0x80 | not drawn |
| 0x02 | no call of the update function |
| 0x04 | no new bounds |
| 0x10 | has a glow colour |
| 0x20 | its pvars start with pointers to the shared blocks ([pvars.md](pvars.md)) |
| 0x40 | no animation and no looped sound |
| 0x100 | drawn with its matrix as it is, not from its angles |
| 0x400 | has a shadow |
| 0x1000 | in the list of mobys that weapons can aim at |

## Classes

The class (`Moby.oclass`) picks the model, the animations, the sounds and the update function. `struct MobyClass` is the
head of the loaded data. A level loads only the classes that it uses, and some are loaded later into free slots: the
hero's gadgets, and extra classes of a mission (`temp_moby_class_load`).

Several classes can share one update function. The crates are classes 500 to 512 with one `crate_update`.

## States

Most update functions are a `switch` over `Moby.state`. State 0 sets the moby up, and it goes on to its first real state
in the same frame or the next. `moby_set_state` changes the state, keeps the old one in `prev_state` and sets the frames in
the state (`state_time`) to 0. Many enemies also have a second number, `behavior`, for what they do inside the state.

## Animation

A class has sequences, and a sequence has keyframes. The moby keeps the last and the next keyframe and the time between
them. `moby_anim_advance` moves the time on, `moby_anim_blend` goes to another sequence over some frames, and
`moby_anim_cut` goes at once.

On top of the animation, **joint layers** turn single joints: a head that looks at the hero, or a gun that follows its
target. `joint_layer_drive` springs a layer to the target angles that the owner sets each frame. **Animation layers** play
a second sequence on some joints, for example the hero's arms while he runs.

A keyframe that is unpacked (`struct MobyKeyframe`) has one rotation per joint, and then a list of joints that are scaled
and a list of joints that are moved. A packed one is a stream of bits.

## Distances

Four distances of a moby work from the camera, in world units:

| Field | Up to there |
|---|---|
| `update_dist` | it is updated, even when it is out of view |
| `lod_dist` | the full model is drawn. Behind it comes the simple one, if the class has one |
| `metal_dist` | its metal parts shine, weaker over the last 16 units |
| `shadow_range` | it has a shadow |

`draw_dist` is where the moby itself ends.

## Shadow

A class can have simple shapes, spheres and the like on its joints, only for the shadow (`shadow_qw`).
`build_moby_shadow_shapes` places them with the pose of the moby, and `draw_shadows` throws them on the ground:

- `moby_ground_probe` finds the ground and stores it in `ground_offset`, and `shadow_depth` is how far above and below that
  ground the shadow falls. A depth of 0 means no shadow.
- `shadow_dir` picks a light direction of the level. With 0xFF the shadow falls straight along the moby's own z axis, which
  mobys need where gravity is not down.
- `shadow_hide` leaves out one of the first eight shapes for each bit.

This was read in the code and tried on Ratchet in the running PAL game.

## Damage

Damage goes through a queue, so the order in which mobys run does not matter much:

1. A shot or a blast calls `damage_queue_add` for the moby that it hits. The hit is stored in a table of 64 and the moby
   gets its number (`Moby.hit`). If a hit already waits and is stronger, only the flags of the new one are added.
2. The update function of the victim calls `damage_queue_get` with the kinds of hit that it takes.
3. Enemies pass it to `enemy_take_hit`, which works out the damage, takes it from the health in the damage record and
   starts a reaction: `moby_take_hit_classify` sorts hits from 1 (light) to 6 (special).
4. `moby_knockback_step` moves a moby that is pushed away, one frame at a time.

Breakable objects do less: any hit makes them throw their parts (`moby_break_apart`), drop bolts and go.

## Near things

- The moby grid has 64 by 64 cells of 16 units. `update_moby_grids` keeps in `grid_bounds` which cells a moby is in, so a
  search looks only at the cells around it.
- `hero_enemy_roster_swap`: enemies sign up each frame, and the list of the frame before is what aim assist and helpers
  search.
- `moby_find_by_uid`, `moby_find_class`: search the array. Placed mobys have a number of their own in the level (`uid`).
- `path_nearest_point`, `path_project_point`: places on a path.

## Code

`src/levels/shared/moby/` and `src/boot_elf/text/moby/`; see the [index](code/moby.md).
