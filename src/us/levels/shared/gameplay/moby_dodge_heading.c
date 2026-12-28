#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `moby_dodge_heading` in src/levels/shared/gameplay/heading_hits_circle.c.
 * Constants changed from PAL to NTSC-U: 0.01 -> 0.00833333.
 */
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_add_us(f32, f32);
#include "vu0.h"
extern f32 vec_distance_xy_us(void *, void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00557D58 */
#include "vu0.h"
extern DodgeMotionVars *vehicle_find_by_moby(s32);
extern f32 vec_length_us(void *);
extern f32 angle_sub_us(f32, f32);
extern f32 vec3_dot_us();
extern f32 moby_dodge_distance_us;
__asm__(".extern D_L39_0024B414, 4");

/* Returns an angle that steers object a around object b: if b is moving, a is within its sight cone
 * and close enough, it returns the bearing from b to a turned 90 degrees to the side b is moving
 * toward, minus ang; otherwise returns 0. */
f32 moby_dodge_heading_us(void *a0, void *a1, f32 ang) {
    struct Moby *a = a0;
    struct Moby *b = a1;
    DodgeMotionVars *s;
    f32 dir;
    f32 to;
    f32 dist;
    f32 lim;
    vu0_v4 perp;
    vu0_v4 diff;
    vu0_v4 tmp;

    s = vehicle_find_by_moby((s32)b);
    if (s == 0) return 0.0f;
    if (vec_length_us(&s->vx) < 0.00833333377f) return 0.0f;
    dir = fast_atan2_us(s->vx, s->vy);
    to = fast_atan2_us(a->position.x - b->position.x, a->position.y - b->position.y);
    dist = vec_distance_xy_us(&b->position, &a->position);
    if (b->bsphere.w * 3.0f < dist) {
        lim = 30.0f;
    } else if (b->bsphere.w + b->bsphere.w < dist) {
        lim = 60.0f;
    } else {
        lim = 90.0f;
    }
    if (angle_between_us(dir, to) < lim * DEG_TO_RAD(1.0f) && dist < moby_dodge_distance_us) {
        perp.x = -s->vy;
        perp.y = s->vx;
        perp.z = 0.0f;
        vec_sub_ab(&tmp, &a->position, &b->position);
        diff = tmp;
        if (vec3_dot_us(&s->vx, &perp) > 0.0f) {
            to = angle_sub_us(angle_add_us(to, DEG_TO_RAD(90.0f)), ang);
        } else {
            to = angle_sub_us(angle_sub_us(to, -DEG_TO_RAD(90.0f)), ang);
        }
        return to;
    }
    return 0.0f;
}
/* localdecomp:end func_L39_00557D58 */
