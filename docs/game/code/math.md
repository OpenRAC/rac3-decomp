# Code index: math

Every file with functions of this system, with one line about the main function of each. How the system works is in
[system.md](../system.md). Files of one level are on the page of the [level](../levels/README.md).

## `src/levels/shared/math/`

| File | Functions | What it has |
|---|---:|---|
| `angle_l39_approach.c` | 1 | Turns the angle toward target by at most max_step radians and returns the new angle. |
| `angle_lerp.c` | 1 | Interpolates from one angle to another the short way round, by fraction c. |
| `angle_rate_step.c` | 1 | One step of a damped spring rate: the rate is clamped to the size of the error, gains gain times error less damping times itself, is capped when cap is positive, and is clamped to the error again. |
| `angle_spring_step.c` | 1 | Eases an angle toward a target: updates the turn speed in the first argument from the angle still to go (accelerating, damped, capped at the maximum when that is not zero) so that it never overshoots, then adds it to the angle, leaving the sum as the result. |
| `angle_sub_directed.c` | 4 | Returns the angle from pos to target. |
| `divide_vector_xyz.c` | 1 | Divides the x, y and z of the vector at src by f and writes the result to dst, using VU0. |
| `interpolate_wrapped_angle_cosine_eased.c` | 14 | Interpolates between angles a and b the short way round, with cosine ease-in and ease-out; t runs from 0 to 1. |
| `math_fill_blend_weights.c` | 1 | from rac2-decomp's func_003358A0 |
| `math_refresh_random_vector_table.c` | 1 | from rac2-decomp's func_L03_0038B238 |
| `matrix_cofactor.c` | 1 | from rac4-decomp's func_00476320, renamed |
| `rand_angle_mp.c` | 1 | Returns a random angle in radians from -pi up to pi. |
| `rand_below_mp.c` | 4 | Returns a random integer from 0 to n - 1. |
| `rand_range_signed.c` | 1 | Returns a uniform random float in [a, b), negated half the time. |
| `random_flat_direction.c` | 1 | Writes a random vector in the xy plane: random length times the sine and cosine of two random angles; z is 0. @param out three floats. |
| `scale_by_one_minus_random_squared.c` | 3 | from rac2-decomp's func_L02_0031E918, renamed |
| `scale_by_one_minus_random_squared_2.c` | 1 | from rac2-decomp's func_L02_0031E918, renamed |
| `spawn_random_tapered_quad_pair.c` | 2 | Starts a splat in the first free one of the weapon's 10 slots: stores normal and the vector a3, and sets up two layers of quads with random sizes, positions around point and texture scroll speeds. |
| `spline_nearest_point_index.c` | 1 | Returns the index of a list point near the position. |
| `vec3_within_ten.c` | 1 | 1 when every one of the three components of the vector lies within -10 and 10, else 0. @param vec three floats @return 1 or 0. |
| `vec4_copy_discard.c` | 3 | Empty hook: copies the vector into a local and returns. |
| `vec4_set_ones.c` | 1 | Sets the quadword at a0 to (1, 1, 1, 1): vmaxw of vf0 with vf0.w (1.0). |
| `vec_angle_at.c` | 3 | Returns the angle in radians at point `b` between the directions to `a` and to `c`. |
| `vec_angle_from_up.c` | 1 | Returns the angle between a vector and up (0 is straight up). |
| `vec_angle_xz.c` | 2 | Returns the angle of a vector in the x-z plane, handling a zero x as straight up or down. |
| `vec_copy_unless_flag_mp.c` | 2 | Copies one quadword (16 bytes) from src to dst. |
| `vec_jitter_disc_xz.c` | 1 | Moves a point by a random offset within a disc of the given radius in the x-z plane. |
| `vec_move_towards.c` | 1 | Moves the point pos towards target by at most max_step and returns the distance still left. |
| `vec_split_along.c` | 6 | Splits a vector into the part along the axis and the part across it. |
| `vec_split_on_axis.c` | 1 | Splits a vector into the part along an axis (projected) and the part at right angles to it (remainder). |
| `vec_velocity_between.c` | 1 | Writes the velocity that takes point `b` to point `a` in the time between `*start` and `*now`, in units per second. |

## `src/boot_elf/text/math/`

| File | Functions | What it has |
|---|---:|---|
| `angle_distance.c` | 1 | Returns the absolute difference between two angles in radians, taking the short way round: a difference of pi or more is replaced by 2*pi minus it. |
| `colour_lerp.c` | 1 | Registers a font in the given slot: its texture header and its glyph table (a count, the glyphs, then the kerning lists). |
| `lerp_clip_vertex.c` | 1 | Store the closest point on the segment and return the unclamped projection. |
| `matrix_to_euler.c` | 2 | Extracts the three Euler angles of the matrix p into out: yaw and pitch from the first row, then roll from the second row with the other two removed. |
| `quat_from_euler.c` | 9 | Builds a quaternion from the three rotation angles (x, y, z) at arg1 by composing one rotation per axis. |
| `rand_below.c` | 10 | Returns a random integer from 0 to a0 - 1. |
| `scene_pool_pick_random.c` | 1 | Picks a random scene from the list that has not been used yet and whose index differs from the current scene number, marks it used and returns it. |
| `spring_toward_angle.c` | 3 | The angle version of the damped spring step: the difference and the sum wrap around, and the new angle is the result of the closing `angle_add` call. |
| `vec4_max.c` | 8 | The VU0 vector maximum, with the store in the return delay slot. |
| `vec_set_length.c` | 3 | Transforms the vector at the second argument by the three rows at the third: v.x * row0 + v.y row1 + v.z * row2, with v.w added to w. |
