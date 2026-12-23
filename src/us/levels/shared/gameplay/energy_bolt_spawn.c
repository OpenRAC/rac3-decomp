#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005422E8 (src/levels/shared/L39_00541F78.c) */
/* localdecomp:start func_L39_00541A58 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_003BCFB0(s32, s32);
extern f32 func_00388770(void *);
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_00388BD0(void *, void *);
extern f32 rand_range_mp_us(f32, f32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
extern void moby_play_sound_mp(s32, s32, s32);
extern u8 zero_vector_mp_us[8];
__asm__(".extern D_L39_0024AF9C, 4");
__asm__(".extern D_L39_0024AFA0, 4");
__asm__(".extern D_L39_0024AFA4, 4");
__asm__(".extern D_L39_0024AFA8, 4");
extern s32 D_L39_0024AF9C;
extern s32 shotgun_upgraded_fire_delay;
extern s32 shotgun_flash_ticks;
extern s32 shotgun_upgraded_flash_ticks;

u8 *energy_bolt_spawn_us(u8 *a0, f32 f, f32 *v, u128_t *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    u8 *o;
    u8 *r;
    f32 g;
    f32 h;
    s32 n;
    f32 z;
    unsigned long t;

    n = 10;
    o = func_003BCFB0(0xEA7, 0x80);
    if (o != 0) {
        o[0x30] = 0xFF;
        *(s16 *)(o + 0x32) = 0xFF;
        o[0x31] = 1;
        o[0x20] = 0;
        r = *(u8 **)(o + 0x68);
        t = *(unsigned long *)(a0 + 0x38);
        *(unsigned long *)(o + 0x38) = t;
        *(u128_t *)(o + 0x10) = *a2;
        *(u128_t *)r = *(u128_t *)v;
        *(u8 **)(r + 0x10) = a0;
        *(f32 *)(r + 0x14) = f;
        *(f32 *)(r + 0x20) = 0.15f;
        *(u16 *)(o + 0x34) |= 0x208;
        *(s32 *)(r + 0x2C) = a3;
        *(s32 *)(r + 0x30) = a4;
        r[0x34] = a5;
        h = func_00388770(v) * 0.8f;
        *(f32 *)(r + 0x3C) = h;
        *(f32 *)(r + 0x38) = -h;
        *(f32 *)(o + 0xF8) = func_00389380(func_00388A28(v[0], v[1]), 1.5707964f);
        *(f32 *)(o + 0xF0) = -func_00388A28(func_003887A0(v), v[2]);
        func_00388BD0(o + 0xC0, o + 0xF0);
        *(u16 *)(o + 0x34) |= 0x100;
        o[0x23] = 0x80;
        *(f32 *)(o + 0x2C) = 0.0725f;
        *(s32 *)(r + 0x24) = 0;
        g = rand_range_mp_us(1.5f, 3.0f);
        switch (a6) {
        case 1: {
            s32 x = shotgun_flash_ticks;
            s32 y = shotgun_upgraded_flash_ticks;
            *(s32 *)(r + 0x40) = x;
            *(s32 *)(r + 0x44) = y;
            *(s32 *)(r + 0x48) = x;
            break;
        }
        case 0:
        default: {
            s32 c0 = D_L39_0024AF9C;
            s32 c1 = shotgun_upgraded_fire_delay;
            *(s32 *)(r + 0x40) = c0;
            *(s32 *)(r + 0x44) = c1;
            *(s32 *)(r + 0x48) = 0x80803010;
            break;
        }
        }
        *(s32 *)(r + 0x4C) = a6;
        z = 0.0f;
        particle_spawn_sparkle(o + 0x10, 15, g * 0.3f, g, *(s32 *)(r + 0x48), 0, n, zero_vector_mp_us, z, 0);
        particle_spawn_sparkle(o + 0x10, 15, g * 0.04f, g * 0.4f, -1, 1, -n, zero_vector_mp_us, z, 0);
        moby_play_sound_mp(0, 0, (s32)o);
    }
    return o;
}
/* localdecomp:end func_L39_00541A58 */
