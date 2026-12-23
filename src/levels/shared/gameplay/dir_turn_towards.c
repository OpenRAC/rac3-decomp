#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0044C280 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_44C280;

extern void vec3_cross(f32 *out, f32 *a, f32 *b);
extern void vec_set_length(f32 *out, f32 *in, f32 length);
extern f32 vec3_dot(f32 *a, f32 *b);
extern f32 vec_length(f32 *v);
extern f32 fast_asin(f32 x);
extern f32 fast_sin(f32 angle);
extern f32 fast_cos(f32 angle);
extern void vec_scale(f32 *out, f32 *in, f32 s);
extern void quat_rotate_vec(f32 *out, f32 *in, f32 *quat);

/* dir_turn_towards: from turned towards to by a share (by) of the angle between them, about
 * their cross product (the whip rope's lag); unit says both are unit length already. */
void dir_turn_towards(Vec_44C280 *out, Vec_44C280 *from, Vec_44C280 *to, s32 unit, f32 by) {
    Vec_44C280 turn;
    f32 cos_angle;
    f32 half;

    vec3_cross(&turn.x, &to->x, &from->x);
    vec_set_length(&turn.x, &turn.x, 1.0f);
    cos_angle = vec3_dot(&from->x, &to->x);
    if (!unit) {
        f32 lengths = vec_length(&from->x) * vec_length(&to->x);
        if (lengths == 0.0f) {
            *out = *from;
            return;
        }
        cos_angle /= lengths;
    }
    /* half the share of the angle, acos as pi/2 - asin */
    half = (1.5707964f - fast_asin(cos_angle)) * 0.5f * by;
    vec_scale(&turn.x, &turn.x, fast_sin(half));
    turn.w = fast_cos(half);
    quat_rotate_vec(&out->x, &from->x, &turn.x);
}
/* localdecomp:end func_L01_0044C280 */

/* localdecomp:start func_L01_0044C3C0 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_44C3C0;

extern void vec3_cross(f32 *out, f32 *a, f32 *b);
extern void vec_set_length(f32 *out, f32 *in, f32 length);
extern f32 vec3_dot(f32 *a, f32 *b);
extern f32 vec_length(f32 *v);
extern f32 fast_asin(f32 x);
extern f32 fast_sin(f32 angle);
extern f32 fast_cos(f32 angle);
extern void quat_rotate_vec(f32 *out, f32 *in, f32 *quat);
extern f32 camera_angle_spring(void *, f32, f32, f32, f32, f32);

/* Turns a direction towards the point to by a sprung step, returning the rotation used in out if
   given. When the target is almost straight behind, axis picks the turning plane; a close target
   in front gets stronger spring settings. */
void func_L01_0044C3C0(Vec_44C3C0 *origin, Vec_44C3C0 *direction, Vec_44C3C0 *to, void *state, Vec_44C3C0 *axis, Vec_44C3C0 *rotation_out, f32 low, f32 high, f32 rate, f32 near_distance)
{
    Vec_44C3C0 to_target, turn_axis, rotation;
    f32 length, dot, lengths, angle, half;

    vec_sub_ba(&to_target, to, origin);
    length = vec_length(&to_target.x);
    if (length == 0.0f) return;
    vec3_cross(&turn_axis.x, &to_target.x, &direction->x);
    dot = vec3_dot(&direction->x, &to_target.x);
    lengths = vec_length(&direction->x) * vec_length(&to_target.x);
    if (lengths == 0.0f) return;
    angle = 1.5707964f - fast_asin(dot / lengths);
    if (angle > 2.8797932f) {
        vec3_cross(&rotation.x, &direction->x, &axis->x);
        vec3_cross(&turn_axis.x, &rotation.x, &direction->x);
    } else {
        if (length < near_distance && angle < 1.5707964f) {
            high = 1.0f;
            low = 0.5f;
        }
    }
    half = camera_angle_spring(state, 0.0f, angle, low, high, rate) * 0.5f;
    vec_set_length(&rotation.x, &turn_axis.x, fast_sin(half));
    rotation.w = fast_cos(half);
    quat_rotate_vec(&direction->x, &direction->x, &rotation.x);
    if (rotation_out) *rotation_out = rotation;
}
/* localdecomp:end func_L01_0044C3C0 */

LINKER_REMNANT("asm/levels", func_L01_0044C5F0);
