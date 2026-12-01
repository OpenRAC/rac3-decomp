/* NTSC-U counterpart of func_L01_0036E120 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern f32 func_L01_00440918(f32, f32);
extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0036D168 */
#include "vu0.h"

extern f32 D_L01_001DD910;
__asm__(".extern D_L01_001DD910, 4");
extern f32 D_L01_001DD914;
__asm__(".extern D_L01_001DD914, 4");
extern s32 D_L01_001DD918;
__asm__(".extern D_L01_001DD918, 4");
extern s32 D_L01_001DD91C;
__asm__(".extern D_L01_001DD91C, 4");
extern s32 D_L01_001DD920;
__asm__(".extern D_L01_001DD920, 4");
extern f32 D_L01_001DD924;
__asm__(".extern D_L01_001DD924, 4");
extern f32 D_L01_001DD928;
__asm__(".extern D_L01_001DD928, 4");
extern f32 D_L01_001DD92C;
__asm__(".extern D_L01_001DD92C, 4");
extern f32 D_L01_001DD930;
__asm__(".extern D_L01_001DD930, 4");
extern f32 D_L01_001DD934;
__asm__(".extern D_L01_001DD934, 4");
extern f32 D_L01_001DD938;
__asm__(".extern D_L01_001DD938, 4");

extern f32 func_0037E250(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern u8 *func_L01_00462B40(void *, void *);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } H_0036E120;
extern H_0036E120 D_001A4BE0;
extern u8 *D_L01_00221118[];
extern u8 *func_L01_00466F98(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

void func_L01_0036D168(u8 *a0) {
    vu0_v4 q;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    u8 *p;
    u8 *r;
    s32 i;
    f32 ang;
    s32 life;
    s32 spin;
    f32 f;
    vu0_v4 *c;
    s32 col;

    *(vu0_q *)&v20 = 0;
    v20.x = 0.3f;
    v20.y = -1.0f;
    v20.w = 1.0f;
    col = 0x307F7F7F;
    func_003888C8(&v20, &v20, a0 + 0xC0);
    ang = 0.0f;
    vec_add_ab(&v30, a0 + 0x10, &v20);
    a0[0xBC] = 6;
    func_00389158(&v20, D_001A4BE0.v6C0, D_001A4BE0.v6D0, 0.34906584f);
    v10 = v20;
    for (i = 19; i >= 0; i--) {
        ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
        func_003886E8(&v40, &v10, func_0037E250(0.100000009f, 0.300000012f));
        p = func_L01_00462B40(&v30, &v40);
        if (p != 0) {
            c = (vu0_v4 *)(p + 0x30);
            func_003886E8(&v40, &v10, 0.75f);
            vec_add_ab(p + 0x10, &v30, &v40);
            *(vu0_v4 *)(p + 0x20) = v30;
            c->w = 2.0f;
            *(f32 *)(p + 0x1C) = 0.05f;
            *(f32 *)(p + 0x2C) = 0.5f;
            *(s32 *)(p + 0x4) = col;
            *(s32 *)(p + 0xC) = col;
        }
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, D_001A4BE0.v6C0, ang);
            func_00389118(&v10, &v20, &q);
        }
    }
    func_00389158(&v20, D_001A4BE0.v6C0, D_001A4BE0.v6D0, D_L01_001DD910 * 0.017453292f);
    ang = 0.0f;
    v10 = v20;
    qzero(&v60);
    if (D_001A4BE0.f360 != 0) {
        func_003886E8(&v60, D_001A4BE0.v110, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
        func_003886E8(&v40, &v10, func_0037E250(D_L01_001DD928 * 0.0166666675f, D_L01_001DD92C * 0.0166666675f));
        vec_add_ab(&v40, &v40, &v60);
        life = (D_L01_001DD920 * 6 + 2) / 6;
        spin = func_L01_00440918(1.0f, 2.0f);
        v50.x = v30.x + func_L01_00440918(0.0f, D_L01_001DD914);
        v50.y = v30.y + func_L01_00440918(0.0f, D_L01_001DD914);
        v50.z = v30.z + func_L01_00440918(0.0f, D_L01_001DD914);
        f = func_0037E250(D_L01_001DD930, D_L01_001DD934);
        vec_sub_ab(&v50, &v50, &v40);
        r = func_L01_00466F98(&v50, &v40, life, D_L01_001DD918, D_L01_001DD91C, spin,
                          f * 210000.0f, D_L01_001DD938, D_L01_001DD924, 0.0f, 0.0f);
        if (r != 0) {
            r[2] = D_L01_00221118[0x5B][0];
        }
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, D_001A4BE0.v6C0, ang);
            func_00389118(&v10, &v20, &q);
        }
    }
}
/* localdecomp:end func_L01_0036D168 */
