#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* localdecomp:start func_L39_00558508 */
#include "vu0.h"
extern f32 func_0038CF38(void *, void *);

/* Returns a cone angle in radians from the flat distance between two points relative to a
   radius: 30 degrees beyond three radii, 60 beyond one and a half, else 120. */
f32 func_L39_00558508(void *from, void *to, f32 radius) {
    vu0_v4 copy;
    vu0_v4 d;
    f32 dist;

    vec_sub_ab(&d, from, to);
    copy = d;
    dist = func_0038CF38(from, to);
    if (radius * 3.0f < dist) {
        return 0.523598790f;
    }
    if (radius * 1.5f < dist) {
        return 1.04719758f;
    }
    return 2.09439516f;
}
/* localdecomp:end func_L39_00558508 */

/* localdecomp:start func_L39_005585B0 */
#include "vu0.h"
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
/* Returns 1 if a heading from one point would run into a circle of the given radius at another:
   up close, when it is within 90 degrees of it; farther off, when it lies between the two
   tangent-like directions around a widened circle. */
s32 func_L39_005585B0(void *from, void *to, f32 radius, f32 heading) {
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
    dist = func_0038CF38(a, b);
    if (radius * 3.0f < dist) {
        radius = radius * 1.5f;
    } else if (!(radius * 1.5f < dist)) {
        if (func_0038DBA0(func_0038D160(b->x - a->x, b->y - a->y), heading) >= 1.5707964f) return 0;
        return 1;
    } else {
        radius = radius + radius;
    }
    tmp.x = -diff.y;
    tmp.y = diff.x;
    tmp.z = 0.0f;
    func_0038CF68(&tmp, &tmp, radius);
    vec_add_ab(&tmp, &tmp, b);
    left = func_0038D160(tmp.x - a->x, tmp.y - a->y);
    tmp.x = diff.y;
    tmp.y = -diff.x;
    tmp.z = 0.0f;
    func_0038CF68(&tmp, &tmp, radius);
    vec_add_ba(&tmp, &tmp, b);
    right = func_0038D160(tmp.x - a->x, tmp.y - a->y);
    spread = func_0038DBA0(left, right);
    to_left = func_0038DBA0(left, heading);
    to_right = func_0038DBA0(right, heading);
    if (to_right < to_left) to_right = to_left;
    if (to_right < spread) return 1;
    return 0;
}
/* localdecomp:end func_L39_005585B0 */

/* localdecomp:start func_L39_005587D0 */
#include "vu0.h"
typedef struct { u8 p0[0x270]; f32 vx; f32 vy; } S_005587D0;
typedef struct { u8 p0[0xC]; f32 r; vu0_v4 pos; } O_005587D0;
extern S_005587D0 *func_L39_00668620(s32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CE68();
extern f32 D_L39_0024B304;
__asm__(".extern D_L39_0024B304, 4");
/* Works out an evasive heading for a moby when another one is moving towards it and is near
   (within D_L39_0024B304 and a cone that narrows with distance). Returns the heading, or 0 when
   there is nothing to dodge. */
f32 func_L39_005587D0(void *self_moby, void *other_moby, f32 heading) {
    O_005587D0 *self = self_moby;
    O_005587D0 *other = other_moby;
    S_005587D0 *motion;
    f32 other_heading;
    f32 to_self;
    f32 dist;
    f32 cone_degrees;
    vu0_v4 perp;
    vu0_v4 diff;
    vu0_v4 tmp;

    motion = func_L39_00668620((s32)other);
    if (motion == 0) return 0.0f;
    if (func_0038CEA8(&motion->vx) < 0.010000001f) return 0.0f;
    other_heading = func_0038D160(motion->vx, motion->vy);
    to_self = func_0038D160(self->pos.x - other->pos.x, self->pos.y - other->pos.y);
    dist = func_0038CF38(&other->pos, &self->pos);
    if (other->r * 3.0f < dist) {
        cone_degrees = 30.0f;
    } else if (other->r + other->r < dist) {
        cone_degrees = 60.0f;
    } else {
        cone_degrees = 90.0f;
    }
    if (func_0038DBA0(other_heading, to_self) < cone_degrees * 0.017453292f && dist < D_L39_0024B304) {
        perp.x = -motion->vy;
        perp.y = motion->vx;
        perp.z = 0.0f;
        vec_sub_ab(&tmp, &self->pos, &other->pos);
        diff = tmp;
        if (func_0038CE68(&motion->vx, &perp) > 0.0f) {
            to_self = func_0038DB00(func_0038DAB8(to_self, 1.5707964f), heading);
        } else {
            to_self = func_0038DB00(func_0038DB00(to_self, -1.5707964f), heading);
        }
        return to_self;
    }
    return 0.0f;
}
/* localdecomp:end func_L39_005587D0 */
