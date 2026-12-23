#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_0036BC98 (src/levels/shared/L05_0036B268.c). */
#include "common.h"
#include "vu0.h"
extern void arc_add(u8 *, u8 *, s32);
extern f32 rand_range_signed(f32, f32);

/* localdecomp:start func_L05_0036A788 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q0;
    u128_t q10;
    f32 x20, y24, z28, p2C;
    u128_t q30;
    u128_t q40;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    s32 w98;
    s32 w9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 pAC;
} P_0036BC98;

extern P_0036BC98 D_L05_0028DE80[];
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);

void arc_add(u8 *owner, u8 *pos, s32 arg) {
    s32 i;
    P_0036BC98 *p;
    P_0036BC98 *base = D_L05_0028DE80;

    for (i = 0; i < 16; i++) {
        p = &base[i];
        if (p->w9C == 0) {
            p->w9C = (s32)owner;
            *(u128_t *)&p->x20 = *(u128_t *)(owner + 0x10);
            p->q40 = *(u128_t *)pos;
            p->x20 += func_0037E250(-0.1f, 0.1f);
            p->y24 += func_0037E250(-0.1f, 0.1f);
            p->z28 += func_0037E250(-0.1f, 0.1f);
            p->f50 = func_0037E250(-3.1415927f, 3.1415927f);
            p->f54 = func_0037E250(-3.1415927f, 3.1415927f);
            p->f58 = func_0037E250(-3.1415927f, 3.1415927f);
            p->f74 = func_0037E250(-3.1415927f, 3.1415927f);
            p->f78 = func_0037E250(-3.1415927f, 3.1415927f);
            p->f7C = func_0037E250(-3.1415927f, 3.1415927f);
            p->f5C = rand_range_signed(0.001f, 0.005f);
            p->f60 = rand_range_signed(0.001f, 0.005f);
            p->f64 = rand_range_signed(0.001f, 0.005f);
            p->f80 = rand_range_signed(0.001f, 0.005f);
            p->f84 = rand_range_signed(0.001f, 0.005f);
            p->f88 = rand_range_signed(0.001f, 0.005f);
            p->f68 = func_0037E250(3.25f, 4.75f);
            p->f6C = func_0037E250(3.25f, 4.75f);
            p->f70 = func_0037E250(3.25f, 4.75f);
            p->f8C = func_0037E250(3.25f, 4.75f);
            p->f90 = func_0037E250(3.25f, 4.75f);
            p->f94 = func_0037E250(3.25f, 4.75f);
            p->w98 = 20;
            qzero(&p->q0);
            p->wA4 = p->wA0 = arg;
            qzero(&p->q10);
            p->wA8 = 0;
            return;
        }
    }
}
/* localdecomp:end func_L05_0036A788 */
