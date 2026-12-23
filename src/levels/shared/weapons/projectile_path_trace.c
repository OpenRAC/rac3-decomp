#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/projectile_path_trace.h"

/* declared by functions of L39_005FE2E0.c, which this file was cut from */
extern s32 mp_current_mode;
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L39_005FED60 */
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[0xE0];
} ProjectileGravityBody;

extern s32 mp_current_mode;
extern s32 current_level_mp;
__asm__(".extern D_L39_00241128, 16");
__asm__(".extern D_L39_002412DC, 16");
typedef struct { u8 p0[0x18]; s32 w18; s32 w1C; vu0_v4 v20; vu0_v4 v30; vu0_v4 v40; } ProjectileCollResult;
extern ProjectileCollResult coll_result;

/* `gravity_slot_alloc` is defined later in this file with a Vec4 * that is not declared yet here */
extern s32 gravity_slot_alloc(u8 *, void *, f32, f32, f32);
extern void func_L19_003B1A70(s32, void *, s32);
extern void gravity_apply_mp(u8 *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern s32 timer_tick(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void projectile_curve_release(s32);

/* Simulates a projectile from from with velocity dir under gravity step and tests the path for
   collision, ten steps at a time. On a hit it returns 1 with the impact point in out, the
   surface normal in a4 and, if asked, the collision's material in hitp; a6 asks for the last
   position on a miss. */
s32 projectile_path_trace(u8 *ratchet, vu0_v4 *from, vu0_v4 *dir, vu0_v4 *out, void *normal, void *ignore_moby, s32 keep_end_on_miss,
                      s32 *out_hit_field, f32 step, s32 *out_material, s32 skip_steps) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 start;
    ProjectileGravityBody owner;
    s32 timer;
    s32 result;
    s32 gravity_slot;
    f32 max_drop;
    s32 k;
    s32 i;

    result = 0;
    if (mp_current_mode != 0) {
        return 0;
    }
    owner.pos = *from;
    gravity_slot = gravity_slot_alloc((u8 *)&owner, 0, 1.0f, 1.0f, 1.0f);
    pos = *from;
    velocity = *dir;
    start = pos;
    for (k = 0; k < skip_steps; k++) {
        func_L19_003B1A70(gravity_slot, &velocity, 0);
        vec_add_ab(&pos, &pos, &velocity);
        owner.pos = pos;
        gravity_apply_mp(ratchet, &pos, &velocity, step);
    }
    timer = 250;
    max_drop = 20.0f;
    while (timer_tick(&timer) == 0) {
        s32 coll_flags;

        start = pos;
        for (i = 0; i < 10; i++) {
            func_L19_003B1A70(gravity_slot, &velocity, 0);
            vec_add_ab(&pos, &pos, &velocity);
            owner.pos = pos;
            gravity_apply_mp(ratchet, &pos, &velocity, step);
        }
        coll_flags = 0x10;
        if (current_level_mp == 0x30) {
            coll_flags = 0;
        }
        if (coll_line(&start, &pos, coll_flags | 2, ignore_moby, 0) != 0) {
            s32 r = collision_hit_material();
            if (coll_result.w1C > 0 || r != -1) {
                if (out_material != 0) {
                    *out_material = r;
                }
                *out = coll_result.v20;
                goto done;
            }
        }
        if (fabs_asm(from->z - pos.z) > max_drop) {
            timer = 0;
            break;
        }
    }
done:
    if (timer != 0) {
        vec_scale(normal, &coll_result.v40, 0.0009765625f);
        vec_set_length(normal, normal, 1.0f);
        if (out_hit_field != 0) {
            *out_hit_field = coll_result.w18;
        }
        vec_sub_ab(&start, out, (u8 *)ratchet + 0x23A0);
        vec_scale(&start, &start, 0.94f);
        result = 1;
        vec_add_ab(out, &start, (u8 *)ratchet + 0x23A0);
    } else if (keep_end_on_miss != 0) {
        *out = pos;
    }
    projectile_curve_release(gravity_slot);
    return result;
}
/* localdecomp:end func_L39_005FED60 */
