#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0037C3C8 (src/levels/shared/L01_0037C3C8.c). */
#include "common.h"
#include "vu0.h"
#include "structs/effects.h"

/* localdecomp:start func_L01_0037B2C8 */
extern u8 D_L01_00221118_0037B2C8[];
extern vu0_v4 hero_gravity_down_us;
extern u8 *D_L01_002211EC_0037B2C8 __attribute__((section(".data")));
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern s32 func_0013D3E0(void);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);

/* Sparks from an unfolding Holo Shield. Emission timing uses native 60 Hz frame counts. */
void holo_unfold_sparks_us(u8 *self, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 p;
    u8 *m;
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

    from = *a1;
    m = *(u8 **)(self + 0x68);
    to = *a2;
    len = func_00388770(m);
    n = len / 0.1f;
    pos = to;
    vec_sub_ab(&step, &from, &to);
    func_00388830(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        struct Particle *spark;
        u8 *g = D_L01_00221118_0037B2C8;

        life = rand_range_signed(1.0f, 3.0f);
        spd = func_0037E250(0.1f, 0.2f);
        func_003886E8(&off, &hero_gravity_down_us, -(spd * 0.0166666675f));
        r = func_0037E208(3, 6);
        if (func_0013D3E0() & 2) {
            size = 0x40;
            col = 0xFF7F40;
        } else {
            size = 0x60;
            col = 0xFF4040;
        }
        spark = particle_spawn_ember_us(&pos, &off, r, size, col, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (spark != 0) {
            spark->texture = **(u8 **)(g + 0x5C);
            spark->render = size == 0x40 ? 0x48 : 0x44;
        }
    }
    if (*(s32 *)(m + 0x14) >= 0x3C) {
        return;
    }
    if (func_0037E1D8(2) != 0) {
        func_003886E8(&p, m, -0.0333333351f);
        func_003BF6A8(&p, 0.100000009f);
        p.z += 0.0500000045f;
        c = 0x7F80DFFF;
        if (func_0037E1D8(2) != 0) {
            c = 0x7F407FFF;
        }
        e = particle_spawn_fire_puff_us(self + 0x10, &p, c, 0xFF, func_0037E208(10, 20), 0, -1, -1, 0, 94500.0f);
        if (e != 0) {
            *(f32 *)(e + 0x2C) = 0.00166666671f;
            e[2] = *D_L01_002211EC_0037B2C8;
        }
    }
}
/* localdecomp:end func_L01_0037B2C8 */
