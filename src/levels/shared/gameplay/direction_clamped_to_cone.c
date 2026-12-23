#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005FFB78 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_cos(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);

/* Writes to out the direction from v to the object's point at +0x12B0, limited to an angle of y
   radians from its axis at +0x3B0, with length x. */
void direction_clamped_to_cone(u8 *ratchet, f32 *out, void *from, f32 length, f32 unused_f13, f32 max_angle) {
    f32 axis[4];
    f32 cos_angle;

    vec_sub_ba(out, ratchet + 0x12B0, from);
    vec_set_length(out, out, 1.0f);
    cos_angle = vec3_dot(out, ratchet + 0x3B0);
    if (cos_angle < fast_cos(max_angle)) {
        vec3_cross(axis, out, ratchet + 0x3B0);
        vec_rotate_axis(out, ratchet + 0x3B0, axis, max_angle);
        vec_set_length(out, out, length);
    } else {
        vec_scale(out, out, length);
    }
}
/* localdecomp:end func_L39_005FFB78 */
