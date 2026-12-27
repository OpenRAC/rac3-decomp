#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"

/* NTSC-U version of `wrench_sparks_mp`. Constants changed from PAL to NTSC-U: 8 -> 10; 17 -> 20. */
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void dir_from_angles_us(f32 *, f32, f32, f32);

/* localdecomp:start func_L39_0055A700 */
#include "vu0.h"
extern struct CollResult coll_result_mp_us;
extern vu0_v4 coll_hit_point_mp_us;
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void particle_spawn_fire_streak(void *, void *);
extern s32 rand_int_mp_us(s32, s32);
extern void *particle_spawn_type_21_mp_us(void *a0, void *a1, int a2, int a3, int a4, int a5, float f);


/* Spawns 20 fire streaks at a hit point pointing back toward the other moby's position with random
 * directions and speeds, followed by a second particle loop of 10. */
void wrench_sparks_mp_us(struct Moby *a0, struct WrenchSparksRecord *a1) {
    vu0_v4 d;
    vu0_v4 v;
    vu0_q pos;
    f32 len;
    f32 pitch;
    f32 a;
    s32 i;

    if (a1 == 0)
        return;
    if (a1->is_local != 0)
        pos = *(vu0_q *)a1->own_camera;
    else
        pos = *(vu0_q *)&a1->camera_pos;
    {
    vu0_q q2, q1;
    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pos));
    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(coll_hit_point_mp_us));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(q2));
    }
    len = vec_length_xy_us(&d);
    pitch = -fast_atan2_us(len, d.z);
    fast_atan2_us(d.x, d.y);
    for (i = 0; i < 20; i++) {
        a = angle_add_us(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch);
        dir_from_angles_us((f32 *)&d, 0.2f, angle_add_us(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch), a);
        vec_scale_us(&v, &d, rand_range_mp_us(1.0f, 3.0f));
        {
        vu0_q q2, q1;
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(coll_hit_point_mp_us));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(q2));
        }
        particle_spawn_fire_streak(&v, &d);
    }
    for (i = 0; i < 10; i++) {
        v.x = coll_result_mp_us.pos.x + rand_range_signed_mp_us(0.0f, 0.1f);
        v.y = coll_result_mp_us.pos.y + rand_range_signed_mp_us(0.0f, 0.1f);
        v.z = coll_result_mp_us.pos.z + rand_range_signed_mp_us(0.0f, 0.1f);
        a = angle_add_us(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch);
        dir_from_angles_us((f32 *)&d, 0.05f, angle_add_us(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch), a);
        particle_spawn_type_21_mp_us(&v, &d, 0x4F007FFF, 0x1FFFFFFF, rand_int_mp_us(10, 20), 1, 20000.0f);
    }
    if (((WrenchSparksVarsView *)a0->pvar)->unk_78 == 0x27)
        wrench_spark_burst_mp_us(&coll_hit_point_mp_us, 10);
}
/* localdecomp:end func_L39_0055A700 */
