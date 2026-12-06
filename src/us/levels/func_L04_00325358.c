/* NTSC-U counterpart of func_L04_00325C08 (src/levels/shared/L04_00325C08.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00325358 */
__asm__(".extern D_L04_001DC7F0, 4");
__asm__(".extern D_L04_001DC7E8, 4");
__asm__(".extern D_L04_001DC7EC, 4");
typedef int u128_00325C08 __attribute__((mode(TI)));
extern s32 D_L04_001DC7F0;
extern f32 D_L04_001DC7E8;
extern f32 D_L04_001DC7EC;
typedef struct {
    f32 x, y, z, w;
    u8 pad10[0x460 - 0x10];
} Pl_325C08;
extern s32 D_001D52F0;
extern Pl_325C08 D_L04_001E28C0[];
extern u8 D_L04_001D66B0[2];
extern u8 *D_L04_0021FE08[];
extern u8 *D_L04_0021FC98[];
extern u8 *func_L01_0046C468(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *func_L01_0046CF70(void *, void *, s32, f32);
extern void func_L01_002F95A0(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void func_L01_00447D00(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern u8 *func_L01_004633E8(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern void func_0037E4B8(void *, f32, f32, f32);
void func_L04_00325358(u8 *m, void *basis, f32 *off, f32 extra) {
    u8 *vars = *(u8 **)(m + 0x68);
    f32 pos[4] __attribute__((aligned(16)));
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 fa, fb, scale;
    f32 ang, spd, up, yaw;
    s32 i, j, k, n, rs, sgn;
    u8 *p;
    u8 *q;
    Pl_325C08 *pl;

    scale = *(f32 *)(vars + 0x14);
    fa = D_L04_001DC7E8 * scale * 210000.0f;
    fb = D_L04_001DC7EC * scale * 210000.0f;
    {
        q = func_L01_0046C468(m + 0x10, off, (D_L04_001DC7F0), 0x388EF7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q[2] = *D_L04_0021FE08[0];
            q[9] = 0xF0;
        }
    }
    {
        q = func_L01_0046C468(m + 0x10, off, (D_L04_001DC7F0), 0x63F7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q[2] = *D_L04_0021FE08[0];
            q[9] = 0xF0;
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = func_L01_0046C468(m + 0x10, off, (D_L04_001DC7F0), 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q[2] = D_L04_0021FC98[0x170 / 4][5];
                q[9] = 0xF0;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = func_L01_0046C468(m + 0x10, off, (D_L04_001DC7F0), 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q[2] = D_L04_0021FC98[0x170 / 4][6];
                q[9] = 0xF0;
            }
        }
    }

    /* burst type 1 (count at +0x20): two particles per round */
    for (i = 0; i < *(s32 *)(vars + 0x20); i++) {
        f32 ang, spd, ang2;
        Pl_325C08 *base = D_L04_001E28C0;
        Pl_325C08 *pl = &base[D_001D52F0];
        ang = func_00388A28(pl->x - *(f32 *)(m + 0x10), pl->y - *(f32 *)(m + 0x14));
        rs = (s32)func_L01_00440918(2.0f, 5.0f);
        n = func_0037E208(30, 50);
        pos[0] = *(f32 *)(m + 0x10) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        pos[1] = *(f32 *)(m + 0x14) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        pos[2] = *(f32 *)(m + 0x18) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        up = func_0037E250(0.6f, 1.0f) * *(f32 *)(vars + 0x14);
        spd = func_0037E250(9.0f, 12.0f) * *(f32 *)(vars + 0x14);
        ang2 = func_00389380(ang, func_L01_00440918(0.0f, 1.3962634f));
        spd = spd * 0.0166666675f;
        v[0] = func_00388960(ang2) * spd;
        v[1] = func_00388978(ang2) * spd;
        v[2] = 0.0f;
        spd = func_0037E250(0.0f, 12.0f) * *(f32 *)(vars + 0x14);
        v[2] = spd * 0.0166666675f;
        vec_add_ab(v, v, off);
        {
            p = func_L01_0046DCB8(pos, v, (n), 0x407FFF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(vars + 0x14) * 0.01f * 210000.0f, 0.00405555591f, 1);
            if (p) {
                p[9] = 0xF4;
            }
        }
        {
            p = func_L01_0046DCB8(pos, v, (n), 0x20FF, -(rs * 2), 0x30, 0x30, up * 6.0f * 210000.0f, *(f32 *)(vars + 0x14) * 0.02f * 210000.0f, 0.00405555591f, 0);
            if (p) {
                p[2] = *D_L04_0021FC98[0xD4 / 4];
                p[9] = 0xF4;
            }
        }
    }

    /* burst type 2 (count at +0x24) */
    for (i = 0; i < *(s32 *)(vars + 0x24); i++) {
        f32 ang, spd, ang2;
        Pl_325C08 *base = D_L04_001E28C0;
        Pl_325C08 *pl = &base[D_001D52F0];
        ang = func_00388A28(pl->x - *(f32 *)(m + 0x10), pl->y - *(f32 *)(m + 0x14));
        rs = (s32)func_L01_00440918(2.0f, 5.0f);
        n = func_0037E208(30, 50);
        pos[0] = *(f32 *)(m + 0x10) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        pos[1] = *(f32 *)(m + 0x14) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        pos[2] = *(f32 *)(m + 0x18) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        up = func_0037E250(0.75f, 1.5f) * *(f32 *)(vars + 0x14);
        spd = func_0037E250(9.0f, 12.0f) * *(f32 *)(vars + 0x14);
        ang2 = func_00389380(ang, func_L01_00440918(0.0f, 1.3962634f));
        spd = spd * 0.0166666675f;
        v[0] = func_00388960(ang2) * spd;
        v[1] = func_00388978(ang2) * spd;
        v[2] = 0.0f;
        spd = func_0037E250(0.0f, 12.0f) * *(f32 *)(vars + 0x14);
        v[2] = spd * 0.0166666675f;
        vec_add_ab(v, v, off);
        {
            u8 *q7 = func_L01_0046DCB8(pos, v, (n), 0x8FFF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(vars + 0x14) * 0.01f * 210000.0f, 0.00405555591f, 5);
            if (q7) {
                q7[9] = 0xF4;
            }
        }
    }

    /* burst type 3 (count at +0x28) */
    for (i = 0; i < *(s32 *)(vars + 0x28); i++) {
        f32 ang, spd, ang2;
        Pl_325C08 *base = D_L04_001E28C0;
        Pl_325C08 *pl = &base[D_001D52F0];
        ang = func_00388A28(pl->x - *(f32 *)(m + 0x10), pl->y - *(f32 *)(m + 0x14));
        rs = (s32)func_L01_00440918(2.0f, 5.0f);
        n = func_0037E208(30, 50);
        pos[0] = *(f32 *)(m + 0x10) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        pos[1] = *(f32 *)(m + 0x14) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        pos[2] = *(f32 *)(m + 0x18) + func_L01_00440918(0.0f, 0.1f) * *(f32 *)(vars + 0x14);
        up = func_0037E250(0.6f, 1.0f) * *(f32 *)(vars + 0x14);
        spd = func_0037E250(9.0f, 12.0f) * *(f32 *)(vars + 0x14);
        ang2 = func_00389380(ang, func_L01_00440918(0.0f, 1.3962634f));
        spd = spd * 0.0166666675f;
        v[0] = func_00388960(ang2) * spd;
        v[1] = func_00388978(ang2) * spd;
        v[2] = 0.0f;
        spd = func_0037E250(0.0f, 12.0f) * *(f32 *)(vars + 0x14);
        v[2] = spd * 0.0166666675f;
        vec_add_ab(v, v, off);
        {
            u8 *q8 = func_L01_0046DCB8(pos, v, (n), 0x3064FF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(vars + 0x14) * 2100.0f, 0.00405555591f, 3);
            if (q8) {
                q8[9] = 0xF4;
            }
        }
    }

    /* burst type 4 (count at +0x30): sparks along the basis vectors at m+0xC0 / m+0xD0 */
    for (i = 0; i < *(s32 *)(vars + 0x30); i++) {
        func_003886E8(pos, m + 0xC0, func_0037E250(15.0f, 20.0f) * *(f32 *)(vars + 0x14) * 0.0166666675f);
        ang = func_L01_00440918(0.2617994f, 1.3962634f);
        spd = func_L01_00440918(0.2617994f, 1.3962634f);
        func_003BF2F8(w, m + 0xD0, ang);
        func_00389118(v, pos, w);
        func_003BF2F8(w, m + 0xC0, spd);
        func_00389118(v, v, w);
        vec_add_ab(v, v, off);
        n = func_0037E208(20, 35);
        {
            u8 *q9 = func_L01_0046CF70(m + 0x10, v, (n), 0.00405555591f);
            if (q9) {
                q9[9] = 0xF4;
            }
        }
    }

    if (*(s32 *)(vars + 0x34) != 0) {
        *(u128_00325C08 *)v = 0;
        v[2] = *(f32 *)(vars + 0x14) * 8.0f * 0.0166666675f;
        *(u128_00325C08 *)pos = *(u128_00325C08 *)v;
        vec_add_ab(pos, pos, off);
        func_L01_002F95A0(m, m + 0x10, pos, 0x10, 0xFF, 0, 0, 0x28, *(f32 *)(vars + 0x14) * 3.5f);
    }

    func_L01_00447D00(m, D_L04_001D66B0, m + 0x10, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, extra * *(f32 *)(vars + 0x14), -1, 0, 0, -1, 0, 0x1010001);

    sgn = 1;
    pl = &D_L04_001E28C0[D_001D52F0];
    yaw = func_00388A28(pl->x - *(f32 *)(m + 0x10), pl->y - *(f32 *)(m + 0x14));
    for (k = 0; k < *(s32 *)(vars + 0x2C); k++) {
        sgn = -sgn;
        pos[0] = *(f32 *)(m + 0x10) + func_L01_00440918(0.0f, 1.0f) * *(f32 *)(vars + 0x14);
        pos[1] = *(f32 *)(m + 0x14) + func_L01_00440918(0.0f, 1.0f) * *(f32 *)(vars + 0x14);
        pos[2] = *(f32 *)(m + 0x18) + func_L01_00440918(0.0f, 1.0f) * *(f32 *)(vars + 0x14);
        spd = func_0037E250(0.0166666675f, 0.0333333351f) * *(f32 *)(vars + 0x14);
        ang = func_L01_00440918(0.0f, 1.3962634f);
        func_0037E4B8(v, spd, func_00389380(yaw, func_L01_00440918(0.0f, 1.5707964f)), ang);
        vec_add_ab(v, v, off);
        {
            u8 *q10 = func_L01_004633E8(pos, 0.0f, 1.0f, 1.01f, *(f32 *)(vars + 0x14) * 1.5f * 210000.0f, sgn, v, 0x7F60A0FF, 0);
            if (q10) {
                u8 *sub = q10 + 0x20;
                n = func_0037E208(40, 70);
                q10[9] = 0xF4;
                *(s16 *)(q10 + 0xA) = (n);
                *(s32 *)(sub + 4) = 3;
                n = func_0037E208(1, 10);
                sub[0xA] = 0x40;
                *(f32 *)(sub + 0x1C) = (f32)((n));
                sub[0xB] = q10[0xA];
            }
        }
    }
}
/* localdecomp:end func_L04_00325358 */
