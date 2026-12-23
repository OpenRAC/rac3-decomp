#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003773C0 (src/levels/shared/L01_003773C0.c). */
#include "common.h"

/* localdecomp:start func_L01_00376328 */
#include "vu0.h"
__asm__(".extern D_L01_001DDAE0_00376328, 4");
__asm__(".extern D_L01_001DDAE4_00376328, 4");
__asm__(".extern D_L01_001DDAF0_00376328, 4");
extern vu0_v4 hero_gravity_down_us;
__asm__(".extern D_L01_001DDAB0, 4");
extern vu0_v4 rift_trail_spark_offsets_us[] __attribute__((section(".sdata")));
extern f32 D_L01_001DDAE0_00376328;
extern f32 D_L01_001DDAE4_00376328;
extern f32 D_L01_001DDAF0_00376328;
extern f32 D_L01_001DDAF4_00376328;
extern f32 D_L01_001DDAF8_00376328;
extern f32 D_L01_001E1DE0_00376328[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures_us[];
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_00388BD0(void *, void *);
extern f32 func_00389380(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0013D3E0(void);
extern void func_003BF6A8(void *, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
void rift_flight_trail_us(u8 *a0, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 d;
    vu0_v4 m[3];
    vu0_v4 q;
    u8 *s;
    f32 len;
    s32 n;
    s32 i;
    s32 k = 0;

    from = *a1;
    s = *(u8 **)(a0 + 0x68);
    to = *a2;
    len = func_00388770(s);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    n = len / 0.1f;
    func_00388830(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        s32 spin = (s32)rand_range_signed(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 rgb;
        u8 *p;
        f32 r = func_0037E250(0.1f, 0.2f);
        func_003886E8(&vel, &hero_gravity_down_us, -(r * 0.0166666675f));
        life = func_0037E208(3, 6);
        if (func_0013D3E0() & 2) {
            alpha = 0x60;
            rgb = 0xFF7F40;
        } else {
            alpha = 0x7F;
            rgb = 0xFF4040;
        }
        p = particle_spawn_ember_us(&pos, &vel, (life), alpha, rgb, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p != 0) {
            p[2] = *particle_type_textures_us[0x5C / 4];
            p[3] = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(s + 0x34) < 0x3c && func_0037E1D8(2)) {
        s32 c;
        u8 *p;
        func_003886E8(&d, s, -0.0333333351f);
        c = 0x7F80DFFF;
        func_003BF6A8(&d, 0.100000009f);
        d.z += 0.0500000045f;
        if (func_0037E1D8(2)) {
            c = 0x7F407FFF;
        }
        p = particle_spawn_fire_puff_us(a0 + 0x10, &d, c, 0xFF, func_0037E208(10, 0x14), 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            *(f32 *)(p + 0x2C) = 0.00166666671f;
            p[2] = *particle_type_textures_us[0xD4 / 4];
        }
    }
    D_L01_001E1DE0_00376328[0] = func_00389380(D_L01_001E1DE0_00376328[0], D_L01_001DDAF0_00376328 * 0.017453292f * 0.0166666675f);
    D_L01_001E1DE0_00376328[1] = func_00389380(D_L01_001E1DE0_00376328[1], D_L01_001DDAF4_00376328 * 0.017453292f * 0.0166666675f);
    D_L01_001E1DE0_00376328[2] = func_00389380(D_L01_001E1DE0_00376328[2], D_L01_001DDAF8_00376328 * 0.017453292f * 0.0166666675f);
    func_00388BD0(m, D_L01_001E1DE0_00376328);
    for (k = 0; k < 3; k++) {
        u8 *p;
        func_003888C8(&q, &rift_trail_spark_offsets_us[k], m);
        if (*(s32 *)(s + 0x34) >= 6) {
            func_00388830(&q, &q, D_L01_001DDAE0_00376328);
        } else {
            func_00388830(&q, &q, 0.0f);
        }
        vec_add_ab(&q, &q, a0 + 0x10);
        vec_sub_ab(&d, &q, a0 + 0x10);
        func_00388830(&d, &d, D_L01_001DDAE4_00376328 * 0.0166666675f);
        p = particle_spawn_sprite(&q, &d, 0xf, 0x801020, (s32)rand_range_signed(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, func_0037E250(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (p != 0) {
            p[3] = func_0037E1D8(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_00376328 */
