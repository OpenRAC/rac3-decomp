#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);

/* localdecomp:start func_L39_00558508 */
#include "vu0.h"
extern f32 vec_distance_xy(void *, void *);

/* Returns a cone angle in radians from the flat distance between two points relative to a
   radius: 30 degrees beyond three radii, 60 beyond one and a half, else 120. */
f32 heading_circle_turn_angle(void *from, void *to, f32 radius) {
    vu0_v4 copy;
    vu0_v4 d;
    f32 dist;

    vec_sub_ab(&d, from, to);
    copy = d;
    dist = vec_distance_xy(from, to);
    if (radius * 3.0f < dist) {
        return DEG_TO_RAD(30.0f);
    }
    if (radius * 1.5f < dist) {
        return DEG_TO_RAD(60.0f);
    }
    return DEG_TO_RAD(120.0f);
}
/* localdecomp:end func_L39_00558508 */

/* localdecomp:start func_L39_005585B0 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
/* Returns 1 if a heading from one point would run into a circle of the given radius at another:
   up close, when it is within 90 degrees of it; farther off, when it lies between the two
   tangent-like directions around a widened circle. */
s32 heading_hits_circle(void *from, void *to, f32 radius, f32 heading) {
    vu0_v4 *a = from;
    vu0_v4 *b = to;
    vu0_v4 diff;
    vu0_v4 tmp;
    f32 dist;
    f32 left;
    f32 right;
    f32 spread;
    f32 to_left;
    f32 to_right;

    vec_sub_ab(&tmp, a, b);
    diff = tmp;
    dist = vec_distance_xy(a, b);
    if (radius * 3.0f < dist) {
        radius = radius * 1.5f;
    } else if (radius * 1.5f < dist) {
        radius = radius + radius;
    } else {
        if (angle_between(fast_atan2(b->x - a->x, b->y - a->y), heading) >= DEG_TO_RAD(90.0f)) return 0;
        return 1;
    }
    tmp.x = -diff.y;
    tmp.y = diff.x;
    tmp.z = 0.0f;
    vec_set_length(&tmp, &tmp, radius);
    vec_add_ab(&tmp, &tmp, b);
    left = fast_atan2(tmp.x - a->x, tmp.y - a->y);
    tmp.x = diff.y;
    tmp.y = -diff.x;
    tmp.z = 0.0f;
    vec_set_length(&tmp, &tmp, radius);
    vec_add_ba(&tmp, &tmp, b);
    right = fast_atan2(tmp.x - a->x, tmp.y - a->y);
    spread = angle_between(left, right);
    to_left = angle_between(left, heading);
    to_right = angle_between(right, heading);
    if (to_right < to_left) to_right = to_left;
    if (to_right < spread) return 1;
    return 0;
}
/* localdecomp:end func_L39_005585B0 */

/* localdecomp:start func_L39_005587D0 */
#include "vu0.h"
extern DodgeMotionVars *vehicle_find_by_moby(s32);
extern f32 vec_length(void *);
extern f32 angle_sub(f32, f32);
extern f32 vec3_dot();
extern f32 moby_dodge_distance;
__asm__(".extern D_L39_0024B304, 4");
/* Works out an evasive heading for a moby when another one is moving towards it and is near
   (within `moby_dodge_distance` and a cone that narrows with distance). Returns the heading, or 0 when
   there is nothing to dodge. */
f32 moby_dodge_heading(void *self_moby, void *other_moby, f32 heading) {
    struct Moby *self = self_moby;
    struct Moby *other = other_moby;
    DodgeMotionVars *motion;
    f32 other_heading;
    f32 to_self;
    f32 dist;
    f32 cone_degrees;
    vu0_v4 perp;
    vu0_v4 diff;
    vu0_v4 tmp;

    motion = vehicle_find_by_moby((s32)other);
    if (motion == 0) return 0.0f;
    if (vec_length(&motion->vx) < 0.010000001f) return 0.0f;
    other_heading = fast_atan2(motion->vx, motion->vy);
    to_self = fast_atan2(self->position.x - other->position.x, self->position.y - other->position.y);
    dist = vec_distance_xy(&other->position, &self->position);
    if (other->bsphere.w * 3.0f < dist) {
        cone_degrees = 30.0f;
    } else if (other->bsphere.w + other->bsphere.w < dist) {
        cone_degrees = 60.0f;
    } else {
        cone_degrees = 90.0f;
    }
    if (angle_between(other_heading, to_self) < cone_degrees * 0.017453292f && dist < moby_dodge_distance) {
        perp.x = -motion->vy;
        perp.y = motion->vx;
        perp.z = 0.0f;
        vec_sub_ab(&tmp, &self->position, &other->position);
        diff = tmp;
        if (vec3_dot(&motion->vx, &perp) > 0.0f) {
            to_self = angle_sub(angle_add(to_self, 1.5707964f), heading);
        } else {
            to_self = angle_sub(angle_sub(to_self, -1.5707964f), heading);
        }
        return to_self;
    }
    return 0.0f;
}
/* localdecomp:end func_L39_005587D0 */
