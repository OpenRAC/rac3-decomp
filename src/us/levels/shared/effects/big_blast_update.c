#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00349C58 (src/levels/shared/L01_00348620.c). */
#include "common.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_003492A8 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00349C58;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
void big_blast_update(u8 *m) {
    extern void func_L01_004C6EC8_003492A8(void *, void *);
    extern void blast_fog_flash_update(u8 *);
    extern f32 func_00389380(f32, f32);
    extern s32 func_003883C8(void *);
    extern s32 func_00388398(void *);
    extern void func_003BD360(void *);
    extern void func_L01_00402768_003492A8(void *, void *);
    extern void func_L01_0034A280_003492A8(u8 *);
    extern f32 func_L01_004408C0_003492A8(f32, f32);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_L01_00440918_003492A8(f32, f32);
    extern void func_003BF2F8(void *, void *, f32);
    extern void func_00389118(void *, void *, void *);
    extern s32 func_L01_00440878_003492A8(s32, s32);
    extern void func_L01_004C6F70_003492A8(void *, void *, void *);
    extern void *particle_spawn_glare_us(void *, void *, s32, f32);
    extern f32 func_L01_00440978_003492A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern u8 *func_L01_0046D1D0_003492A8(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
    extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 func_L01_00440848_003492A8(s32);
    u8 *v = *(u8 **)(m + 0x68);
    Vec_00349C58 q10, q20, q30, q40, q50, q60;
    s32 state, n, i, j;
    f32 t, d, e, lim, nf, f, vy;

    func_L01_004C6EC8_003492A8(m + 0x10, m + 0x10);
    blast_fog_flash_update(v);
    *(f32 *)(v + 0x00) = func_00389380(*(f32 *)(v + 0x00), 0.05235987901687622f);
    *(f32 *)(v + 0x04) = func_00389380(*(f32 *)(v + 0x04), 0.003490658476948738f);
    *(f32 *)(v + 0x08) = func_00389380(*(f32 *)(v + 0x08), 0.004363323096185923f);
    *(f32 *)(v + 0x0C) = func_00389380(*(f32 *)(v + 0x0C), -0.004363323096185923f);
    *(f32 *)(v + 0x10) = func_00389380(*(f32 *)(v + 0x10), 0.006981316953897476f);
    *(f32 *)(v + 0x14) = func_00389380(*(f32 *)(v + 0x14), -0.006981316953897476f);
    func_003883C8(v + 0x1E);
    func_003883C8(v + 0x34);
    func_00388398(v + 0x40);
    if (func_003883C8(v + 0x1C) != 0) {
        if (*(s16 *)(v + 0x1E) == 0) {
            if (*(s32 *)(v + 0x4C) == 0) func_003BD360(m);
            return;
        }
    }
    if (*(s32 *)(v + 0x50) < 4) func_L01_00402768_003492A8((void *)func_L01_0034A280_003492A8, m);

    if (*(s16 *)(v + 0x1E) >= 54) {
        n = 20;
        switch (*(s32 *)(v + 0x50)) {
        case 2:
            n = 10;
            break;
        case 3:
            n = 5;
            break;
        case 4:
            n = 2;
            break;
        }
        for (i = 0; i < n; i++) {
            f = func_L01_004408C0_003492A8(16.0f, 32.0f);
            func_003886E8(&q10, m + 0xC0, f * 0.0166666675f);
            t = func_L01_00440918_003492A8(0.2617993950843811f, 1.3962633609771729f);
            d = func_L01_00440918_003492A8(0.2617993950843811f, 1.3962633609771729f);
            func_003BF2F8(&q30, m + 0xD0, t);
            func_00389118(&q20, &q10, &q30);
            func_003BF2F8(&q30, m + 0xC0, d);
            func_00389118(&q20, &q20, &q30);
            j = func_L01_00440878_003492A8(0x14, 0x28);
            func_L01_004C6F70_003492A8(&q20, &q20, m + 0x10);
            particle_spawn_glare_us(m + 0x10, &q20, j, 0.00405555591f);
        }
    }

    if (*(s32 *)(v + 0x50) < 3 && (u16)(*(u16 *)(v + 0x1E) - 13) < 27) {
        f32 a, b, c;
        a = func_L01_004408C0_003492A8(-0.9599310755729675f, -1.3962633609771729f);
        b = func_L01_00440978_003492A8();
        c = func_L01_004408C0_003492A8(0.0f, 0.5f);
        func_0037E4B8(&q10, c * 0.0166666675f, b, a);
        f = func_L01_004408C0_003492A8(0.25f, 0.75f) * 210000.0f;
        func_003886E8(&q20, m + 0xC0, -0.44999998807907104f);
        vec_add_ba(&q20, m + 0x10, &q20);
        q30.v[0] = q20.v[0] + func_L01_00440918_003492A8(0.0f, 0.25f);
        q30.v[1] = q20.v[1] + func_L01_00440918_003492A8(0.0f, 0.25f);
        q30.v[2] = q20.v[2] + func_L01_00440918_003492A8(0.0f, 0.25f);
        func_L01_004C6F70_003492A8(&q10, &q10, &q30);
        func_L01_0046D1D0_003492A8(&q30, &q10, 0x4F93E5FF, 0x102434EE, f, func_L01_00440878_003492A8(30, 45), 1, 0.5f, -1, -1, 0);
    }

    lim = ((f32)*(s16 *)(v + 0x1E) * *(f32 *)(v + 0x24) * -3.0f + 4.0f) * 1.5f;
    vy = *(f32 *)(v + 0x18);
    e = *(f32 *)(m + 0x18) - vy;
    if (0.0f < e && e < lim && *(s16 *)(v + 0x1E) >= 26) {
        f32 r = e / lim;
        f32 one = 1.0f;
        s32 c;
        s32 k;
        *(s128 *)&q10 = 0;
        q10.v[2] = one;
        q10.v[3] = one;
        c = (s32)((one - r) * 30.0f);
        r = r * -0.6499999761581421f;
        r = r + 0.75f;
        if (!(0 < c)) c = 1;
        func_00388758(&q20, &q10, m + 0xC0);
        nf = (f32)c;
        func_00388830(&q20, &q20, lim * r);
        *(Vec_00349C58 *)&q30 = *(Vec_00349C58 *)(m + 0x10);
        q30.v[2] = vy + 0.25f;
        vec_add_ba(&q40, &q30, &q20);
        vec_sub_ab(&q50, &q30, &q20);
        vec_sub_ab(&q60, &q50, &q40);
        func_003886E8(&q60, &q60, one / nf);
        switch (*(s32 *)(v + 0x50)) {
        case 2:
            c = (s32)(nf * 0.6f);
            break;
        case 3:
            c = (s32)(nf * 0.3f);
            break;
        case 4:
            c = (s32)(nf * 0.1f);
            break;
        }
        for (k = 0; k < c; k++) {
            s32 r = func_L01_00440848_003492A8(0x10);
            s32 neg = func_L01_00440848_003492A8(2);
            u8 *o;
            if (neg != 0) r = -r;
            f = func_L01_004408C0_003492A8(0.20000000298023224f, 1.5f);
            o = particle_spawn_smoke_us(&q40, 0.30000001192092896f, 1.0f, 0.8999999761581421f, f * 210000.0f, r, zero_vector_us_l01, 0x7F204080, 1);
            vec_add_ab(&q40, &q40, &q60);
            if (o != 0) {
                s32 rr;
                u8 *data;
                rr = func_L01_00440878_003492A8(8, 0x19);
                *(s16 *)(o + 0xA) = rr;
                o[9] = 0x44;
                data = o + 0x20;
                *(s32 *)(data + 4) = 2;
                data[0xA] = func_L01_00440878_003492A8(0x50, 0x7F);
                data[0xB] = o[0xA];
            }
        }
    }
}
/* localdecomp:end func_L01_003492A8 */
