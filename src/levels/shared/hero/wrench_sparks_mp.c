#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L39_0055AF88.c, which this file was cut from */
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void dir_from_angles(f32 *, f32, f32, f32);

/* localdecomp:start func_L39_0055B178 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0055B178;
typedef struct { u8 p0[0x20]; f32 x, y, z; } MpWrenchSparkHit;
extern MpWrenchSparkHit coll_result;
extern V4_0055B178 coll_hit_point_mp;
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void func_L01_004660F8(void *, void *);
extern s32 rand_int_mp(s32, s32);
extern void *particle_spawn_type_21_mp(void *a0, void *a1, int a2, int a3, int a4, int a5, float f);
/* Sparks for a wrench hit: sprays 20 streaks from the collision hit point towards the hero's
   camera and 10 short flashes around it, plus extra bursts during swing sequence 0x27. */
void wrench_sparks_mp(u8 *wrench, u8 *ratchet) {
    V4_0055B178 direction;
    V4_0055B178 point;
    u128_t camera_pos;
    f32 flat_length;
    f32 pitch;
    f32 a;
    s32 i;

    if (ratchet == 0)
        return;
    if (ratchet[0x1A14] != 0)
        camera_pos = **(u128_t **)(ratchet + 0x2530);
    else
        camera_pos = *(u128_t *)(ratchet + 0x23A0);
    {
    vu0_q q2, q1;
    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(camera_pos));
    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(coll_hit_point_mp));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
    __asm__("sqc2 %1, %0" : "=m"(direction) : "j"(q2));
    }
    flat_length = vec_length_xy(&direction);
    pitch = -fast_atan2(flat_length, direction.z);
    fast_atan2(direction.x, direction.y);
    for (i = 0; i < 20; i++) {
        a = angle_add(rand_range_signed_mp(0.0f, 3.1415927f), pitch);
        dir_from_angles((f32 *)&direction, 0.2f, angle_add(rand_range_signed_mp(0.0f, 3.1415927f), pitch), a);
        vec_scale(&point, &direction, rand_range_mp(1.0f, 3.0f));
        {
        vu0_q q2, q1;
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(point));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(coll_hit_point_mp));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(point) : "j"(q2));
        }
        func_L01_004660F8(&point, &direction);
    }
    for (i = 0; i < 10; i++) {
        point.x = coll_result.x + rand_range_signed_mp(0.0f, 0.1f);
        point.y = coll_result.y + rand_range_signed_mp(0.0f, 0.1f);
        point.z = coll_result.z + rand_range_signed_mp(0.0f, 0.1f);
        a = angle_add(rand_range_signed_mp(0.0f, 3.1415927f), pitch);
        dir_from_angles((f32 *)&direction, 0.05f, angle_add(rand_range_signed_mp(0.0f, 3.1415927f), pitch), a);
        particle_spawn_type_21_mp(&point, &direction, 0x4F007FFF, 0x1FFFFFFF, rand_int_mp(8, 17), 1, 20000.0f);
    }
    if (*(s16 *)(*(u8 **)(wrench + 0x68) + 0x78) == 0x27)
        wrench_spark_burst_mp((f32 *)&coll_hit_point_mp, 10);
}
/* localdecomp:end func_L39_0055B178 */
