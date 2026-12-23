#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00554A70 (src/levels/shared/L39_00554A70.c) */
/* localdecomp:start func_L39_00554120 */
#include "vu0.h"
extern u8 particle_texture_table_mp_us[];
extern u8 *sparkle_textures_mp_us __attribute__((section(".data")));
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern s32 func_0019D650(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 rand_below_mp_us(s32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *func_L39_005C5838(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);

void deployable_10a9_trail_mp(u8 *self, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 p;
    u8 *m;
    u8 *h;
    f32 len;
    f32 spd;
    s32 n;
    s32 i;
    s32 life;
    s32 r;
    s32 size;
    s32 col;
    u32 c;
    u8 *e;
    vu0_q qa, qb;

    from = *a1;
    m = *(u8 **)(self + 0x68);
    to = *a2;
    h = *(u8 **)(m + 0x2C);
    len = func_00388770(m);
    n = len / 0.1f;
    pos = to;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(from));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qa));
    func_00388830(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        u8 *g = particle_texture_table_mp_us;
        u8 *ee;

        life = rand_range_signed_mp_us(1.0f, 3.0f);
        spd = rand_range_mp_us(0.1f, 0.2f) * 0.016666668f;
        func_003886E8(&off, h + 0x250, -spd);
        r = rand_int_mp_us(3, 6);
        if (func_0019D650() & 2) {
            size = 0x40;
            col = 0xFF7F40;
        } else {
            size = 0x60;
            col = 0xFF4040;
        }
        ee = particle_spawn_ember_us(&pos, &off, r, size, col, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        if (ee != 0) {
            ee[2] = **(u8 **)(g + 0x5C);
            ee[3] = size == 0x40 ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(m + 0x14) >= 0x3C) {
        return;
    }
    if (rand_below_mp_us(2) != 0) {
        func_003886E8(&p, m, -0.033333335f);
        func_003BF6A8(&p, 0.10000001f);
        p.z += 0.0500000063f;
        c = 0x7F80DFFF;
        if (rand_below_mp_us(2) != 0) {
            c = 0x7F407FFF;
        }
        e = func_L39_005C5838(self + 0x10, &p, c, 0xFF, rand_int_mp_us(10, 20), 0, -1, -1, 0, 94500.0f);
        if (e != 0) {
            *(f32 *)(e + 0x2C) = 0.0016666667f;
            e[2] = *sparkle_textures_mp_us;
        }
    }
}
/* localdecomp:end func_L39_00554120 */
