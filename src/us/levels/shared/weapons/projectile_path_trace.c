#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* declared by functions of L39_005FE2E0.c, which this file was cut from */
extern s32 D_L39_002412A8;
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L39_005FC5C0 */
#include "vu0.h"


extern s32 current_level_mp_us;
__asm__(".extern D_L39_002412A8, 16");
__asm__(".extern D_L39_0024145C, 16");
extern struct CollResult coll_result_mp_us;

/* `gravity_slot_alloc` is defined later in this file with a Vec4 * that is not declared yet here */
extern s32 func_L39_005FCD98_005FC5C0(u8 *, void *, f32, f32, f32);
extern void func_L19_003AFE00(s32, void *, s32);
extern void gravity_apply_mp(u8 *, void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 collision_hit_material_us(void);
extern s32 timer_tick_us(void *);
extern void projectile_curve_release(s32);

/* Simulates a projectile from from with velocity dir under gravity step and tests the path for
   collision, ten steps at a time. On a hit it returns 1 with the impact point in out, the surface
   normal in a4 and, if asked, the collision's material in hitp; a6 asks for the last position on
   a miss. */
s32 projectile_path_trace_us(u8 *m, vu0_v4 *from, vu0_v4 *dir, vu0_v4 *out, struct ProjectilePathTraceVars *a4, void *a5, s32 a6,
                      s32 *a7, f32 step, s32 *hitp, s32 n) {
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 start;
    ProjectileGravityBody owner;
    s32 timer;
    s32 result;
    s32 id;
    f32 lim;
    s32 k;
    s32 i;

    result = 0;
    if (D_L39_002412A8 != 0) {
        return 0;
    }
    owner.pos = *from;
    id = func_L39_005FCD98_005FC5C0((u8 *)&owner, 0, 1.0f, 1.0f, 1.0f);
    p = *from;
    d = *dir;
    start = p;
    for (k = 0; k < n; k++) {
        func_L19_003AFE00(id, &d, 0);
        vec_add_ab(&p, &p, &d);
        owner.pos = p;
        gravity_apply_mp(m, &p, &d, step);
    }
    timer = 300;
    lim = 20.0f;
    while (timer_tick_us(&timer) == 0) {
        s32 fl;

        start = p;
        for (i = 0; i < 10; i++) {
            func_L19_003AFE00(id, &d, 0);
            vec_add_ab(&p, &p, &d);
            owner.pos = p;
            gravity_apply_mp(m, &p, &d, step);
        }
        fl = 0x10;
        if (current_level_mp_us == 0x30) {
            fl = 0;
        }
        if (coll_line_us(&start, &p, fl | 2, a5, 0) != 0) {
            s32 r = collision_hit_material_us();
            if (coll_result_mp_us.surface > 0 || r != -1) {
                if (hitp != 0) {
                    *hitp = r;
                }
                *out = coll_result_mp_us.pos;
                goto done;
            }
        }
        if (fabs_asm(from->z - p.z) > lim) {
            timer = 0;
            break;
        }
    }
done:
    if (timer != 0) {
        vec_scale_us(a4, &coll_result_mp_us.normal, 0.0009765625f);
        vec_set_length_us(a4, a4, 1.0f);
        if (a7 != 0) {
            *a7 = (s32)coll_result_mp_us.moby;
        }
        vec_sub_ab(&start, out, (u8 *)m + 0x23A0);
        vec_scale_us(&start, &start, 0.94f);
        result = 1;
        vec_add_ab(out, &start, (u8 *)m + 0x23A0);
    } else if (a6 != 0) {
        *out = p;
    }
    projectile_curve_release(id);
    return result;
}
/* localdecomp:end func_L39_005FC5C0 */
