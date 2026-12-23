#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066A8C8 (src/levels/shared/L39_0066A690.c) */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_00667FF0 */
#include "vu0.h"
typedef union {
    u128_t q;
    f32 f[4];
} VehicleSmokeQword;
extern s32 net_time_us[];
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern u8 *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);

/* from the shape of func_L01_0040D510 */
/* When a1's byte at 0xBC is 9 and a threshold on a0 is met, spawns one rising smoke particle with
 * particle_spawn_smoke at a1's position (raised 0.75), with random life, drift and size. */
void vehicle_spawn_smoke(u8 *a0, u8 *a1) {
    VehicleSmokeQword vel;
    VehicleSmokeQword pt;
    u8 *particle;
    u8 *data;
    s32 r;

    if (a1[0xBC] == 9 && *(s32 *)(a0 + 0x2E8) - 100 >= net_time_us[0]) {
        pt.q = *(u128_t *)(a1 + 0x10);
        qzero(&vel);
        pt.f[2] += 0.75f;
        vel.f[2] += (rand_range_mp_us(0.0f, 1.25f) + 0.25f) * 0.0166666675f;
        particle = particle_spawn_smoke_us(0.0f, 1.0f, 1.01f, 210000.0f, &pt, 1, &vel, 0x101010, 0);
        if (particle != 0) {
            particle[3] = 0x44;
            *(s16 *)(particle + 0xA) = rand_int_mp_us(0x3C, 0xA0);
            particle[9] = 100;
            data = particle + 0x20;
            r = rand_int_mp_us(1, 10);
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            *(f32 *)(data + 0x1C) = r;
            data[0xB] = particle[0xA];
        }
    }
}
/* localdecomp:end func_L39_00667FF0 */
