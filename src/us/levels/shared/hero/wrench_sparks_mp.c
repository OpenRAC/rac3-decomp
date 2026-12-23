#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0055B178 (src/levels/shared/L39_0055B178.c): 8 -> 10; 17 -> 20 */
typedef int u128_t __attribute__((mode(TI)));
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void func_0037E4B8(f32 *, f32, f32, f32);

/* localdecomp:start func_L39_0055A700 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0055B178;
typedef struct { u8 p0[0x20]; f32 x, y, z; } MpWrenchSparkHit;
extern MpWrenchSparkHit coll_result_mp_us;
extern V4_0055B178 coll_hit_point_mp_us;
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_L01_00462B40(void *, void *);
extern s32 rand_int_mp_us(s32, s32);
extern void *particle_spawn_type_21_mp_us(void *a0, void *a1, int a2, int a3, int a4, int a5, float f);

/* Spawns 20 fire streaks at a hit point pointing back toward the other moby's position with random
 * directions and speeds, followed by a second particle loop of 10. */
void wrench_sparks_mp(u8 *a0, u8 *a1) {
    V4_0055B178 d;
    V4_0055B178 v;
    u128_t pos;
    f32 len;
    f32 pitch;
    f32 a;
    s32 i;

    if (a1 == 0)
        return;
    if (a1[0x1A14] != 0)
        pos = **(u128_t **)(a1 + 0x2530);
    else
        pos = *(u128_t *)(a1 + 0x23A0);
    {
    vu0_q q2, q1;
    __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pos));
    __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(coll_hit_point_mp_us));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(q2));
    }
    len = func_003887A0(&d);
    pitch = -func_00388A28(len, d.z);
    func_00388A28(d.x, d.y);
    for (i = 0; i < 20; i++) {
        a = func_00389380(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch);
        func_0037E4B8((f32 *)&d, 0.2f, func_00389380(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch), a);
        func_003886E8(&v, &d, rand_range_mp_us(1.0f, 3.0f));
        {
        vu0_q q2, q1;
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(coll_hit_point_mp_us));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(q2));
        }
        func_L01_00462B40(&v, &d);
    }
    for (i = 0; i < 10; i++) {
        v.x = coll_result_mp_us.x + rand_range_signed_mp_us(0.0f, 0.1f);
        v.y = coll_result_mp_us.y + rand_range_signed_mp_us(0.0f, 0.1f);
        v.z = coll_result_mp_us.z + rand_range_signed_mp_us(0.0f, 0.1f);
        a = func_00389380(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch);
        func_0037E4B8((f32 *)&d, 0.05f, func_00389380(rand_range_signed_mp_us(0.0f, 3.1415927f), pitch), a);
        particle_spawn_type_21_mp_us(&v, &d, 0x4F007FFF, 0x1FFFFFFF, rand_int_mp_us(10, 20), 1, 20000.0f);
    }
    if (*(s16 *)(*(u8 **)(a0 + 0x68) + 0x78) == 0x27)
        wrench_spark_burst_mp((f32 *)&coll_hit_point_mp_us, 10);
}
/* localdecomp:end func_L39_0055A700 */
