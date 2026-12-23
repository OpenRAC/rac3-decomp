#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0051CC68 (src/levels/shared/L39_0051C768.c) */
/* localdecomp:start func_L39_0051C918 */
/* from rac2-decomp's func_L04_003F9C60 */
typedef int Q_0051CC68 __attribute__((mode(TI)));
typedef union { Q_0051CC68 q; f32 f[4]; } TrailSparkVector;
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void func_003C7CE0(void *);
extern void func_00388830_0051C918(void *, void *, f32);
extern void particle_spawn_spark_mp_us(void *, void *, s32, s32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, s32, s32);

/* Frees the moby's 17 stored particles with particle_free, optionally spawns 5 random-velocity
 * sparks, then spawns 3 grey smoke particles with random size, lifetime and colour via
 * particle_spawn_smoke. */
void projectile_trail_free(u8 *m, s32 sparks) {
    u8 **slot;
    s32 i = 16, j, color, sign;
    TrailSparkVector tmp;
    s32 baseColor;
    u8 *p, *d;

    slot = (u8 **)(*(u8 **)(m + 0x68) + 0x1C);
    for (; i >= 0; i--, slot++) {
        if (*slot) func_003C7CE0(*slot);
        *slot = 0;
    }
    if (sparks) {
        TrailSparkVector v;
        f32 *velocity = v.f;
        for (i = 4; i >= 0; i--) {
            v.q = 0;
            v.f[0] = rand_range_mp_us(-1.0f, 1.0f);
            v.f[1] = rand_range_mp_us(-1.0f, 1.0f);
            v.f[2] = rand_range_mp_us(-1.0f, 1.0f);
            tmp.q = v.q;
            func_00388830_0051C918(velocity, &tmp, rand_range_mp_us(0.05000000447034836f, 0.10000000894069672f));
            particle_spawn_spark_mp_us(m + 0x10, velocity, 0x7F2F4F6F, rand_int_mp_us(10, 15), 35000.0f);
        }
    }
    baseColor = 0x606060;
    for (j = 0; j < 3; j++) {
        color = (rand_int_mp_us(32, 128) << 24) | baseColor;
        sign = rand_below_mp_us(2) ? -1 : 1;
        tmp.q = 0;
        tmp.f[2] = 1.0f;
        tmp.f[3] = 1.0f;
        tmp.f[2] = rand_range_mp_us(0.01f, 0.025f);
        p = particle_spawn_smoke_us(m + 0x10, 0.2f, 1.0f, 1.02f, 140000.0f, sign, &tmp, color, 0);
        if (p) {
            d = p + 0x20;
            *(s16 *)(p + 0xA) = rand_int_mp_us(50, 80);
            *(s32 *)(d + 4) = 2;
            d[0xA] = color >> 24;
            d[0xB] = p[0xA];
            if (rand_below_mp_us(2)) p[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L39_0051C918 */
