# Code index: collision

Every file with functions of this system, with one line about the main function of each. How the system works is in
[system.md](../system.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/collision/`

| File | Functions | What it has |
|---|---:|---|
| `ball_bot_check_goal_line.c` | 2 | If the Ball Bot has a clear line to its goal (pVar +0x270; under 30 away), or is chasing the visible target, makes the goal its next and following waypoints. @param moby the Ball Bot. |
| `coll_line_damage.c` | 1 | Casts a collision line carrying a damage record. |
| `coll_segment_clip_positive.c` | 1 | For each axis on which b is negative, pulls b back along the line from a to where that coordinate is 0.1. |
| `coll_sphere_cast.c` | 1 | Sweeps a sphere from one point to another and returns the fraction of the way to the first contact, 1 if there is none. |
| `collision_load.c` | 7 | Takes the level's collision file. |
| `collision_material_is_hazard.c` | 59 | Returns 1 for collision materials 0, 1, 11, 13 and 14, the ones an agent cannot survive on (probably water and other hazards). |
| `cuboid_field_init.c` | 1 | Initializes the effect volume: converts its charge time to 50 Hz frames (values under 10 are seconds), takes its position, orientation and size from its cuboid, removes it if its progress flag is already set, and starts it in state 1 or 2. |
| `cuboid_field_update.c` | 1 | Update of an effect volume tied to a cuboid that cycles between charging (state 3), active (state 2) and off (state 1), driven by its own timer, its trigger flag and two optional shape groups the hero can enter. |
| `cuboid_mechanism_update.c` | 3 | Updates a moving structure that follows the hero's presence in its cuboid: it lowers, turns its two attachments, then slides them out, and reverses each step when the hero leaves. |
| `cuboid_mover_update.c` | 1 | Update for a moby that travels between its placed position and a destination cuboid. |
| `instance_update_bounds.c` | 2 | Recomputes an instance's world bounding sphere from its class sphere and matrix, stores the inverse axis lengths in the matrix, and copies the sphere to the other split-screen views. |
| `line_clear_fraction.c` | 1 | Returns how much of the line from `from` to `to` is clear, 0 to 1. |
| `line_sound_alloc.c` | 2 | Claims a free line-sound record out of 12, resets it and gives it a new id. |
| `line_sound_create.c` | 6 | Creates a line-sound record and sets fields from n / 2 (field id, value pointer) pairs. |
| `line_sound_emitter_update.c` | 1 | Updates a sound that runs along a line segment: keeps three looping voices alive, puts one at the point of the segment nearest the camera and one at each end, and fades them with distance. |
| `line_sound_out_of_range.c` | 1 | Returns whether the camera is farther than r from the segment a0-a1. |
| `move_with_collision_mp.c` | 1 | Moves from pos towards np with collision: rejects steps that climb or drop more than maxh, slides along walls hit by a line test and, unless flag 2 is set, pushes a sphere of the given radius out of the world. |
| `segment_intersect_xy.c` | 1 | Tests whether segment a-b crosses segment c-d in the XY plane, ignoring endpoints. |
| `shield_sphere_draw_mp.c` | 2 | Draws the shield's sphere: transforms 290 vertices by a basis facing the camera and draws them as three strips, then draws 32 quads of a second layer. |
| `sphere_move_collide.c` | 1 | Moves a sphere through the world by its velocity, with optional gravity and damping, probing below, to the side and all around, and pushing it out of what it touches. |
| `whip_line_hit.c` | 13 | Tests the line between two points of the whip with a damage record that pushes along the whip's facing and upwards, ignoring the hero, and returns the result of the line test. |

## `src/boot_elf/text/collision/`

| File | Functions | What it has |
|---|---:|---|
| `point_in_cuboid.c` | 1 | Tests whether a point lies inside cuboid idx by transforming it into the cuboid's local space, where the box spans -1 to 1 on each axis. |

## `src/frontbin/collision/`

| File | Functions | What it has |
|---|---:|---|
| `point_in_cuboid.c` | 2 | a vector assignment (the vector type's copy) |
