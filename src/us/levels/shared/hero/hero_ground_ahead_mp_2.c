#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"

/* localdecomp:start func_L39_00636708 */
typedef union V4_00638F50 {
    vu0_q q;
    f32 f[4];
} V4_00638F50;

extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern V4_00638F50 coll_hit_point_mp_us;

/* Returns 1 when the view's speed is high enough, its heading is within 30 degrees of its target
 * direction, and a collision line ahead and below hits ground within a 0.37 height difference; else
 * 0. */
s32 hero_ground_ahead_mp_us(struct MpHero *g) {
    V4_00638F50 a;
    V4_00638F50 b;
    f32 d;

    if (g->gravity_mode == 2) {
        return 0;
    }
    if (g->flat_speed < g->radius / 20.0f) {
        return 0;
    }
    if (angle_between_us(fast_atan2_us(g->outside_push.x, g->outside_push.y), g->rotation.z) > DEG_TO_RAD(30.0f)) {
        return 0;
    }
    a.q = *(vu0_q *)&g->position;
    a.f[0] += fast_cos_us(g->rotation.z) * (g->radius * 0.75f);
    a.f[1] += fast_sin_us(g->rotation.z) * (g->radius * 0.75f);
    b.q = a.q;
    a.f[2] += 0.47f;
    b.f[2] -= 1.0f;
    if (coll_line_us(&a, &b, 2, g->body_moby, 0) == 0) {
        return 0;
    }
    d = coll_hit_point_mp_us.f[2] - g->position.z;
    if (d < 0.37f && -1.0f < d) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00636708 */
