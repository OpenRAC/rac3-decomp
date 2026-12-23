#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00325C08 */
__asm__(".extern D_L04_001DC7B0, 4");
__asm__(".extern D_L04_001DC7A8, 4");
__asm__(".extern D_L04_001DC7AC, 4");
typedef int u128_00325C08 __attribute__((mode(TI)));
extern s32 D_L04_001DC7B0;
extern f32 D_L04_001DC7A8;
extern f32 D_L04_001DC7AC;
typedef struct {
    f32 x, y, z, w;
    u8 pad10[0x460 - 0x10];
} Pl_325C08;
extern s32 D_001D52F0;
extern Pl_325C08 D_L04_001E2840[];
extern u8 D_L04_001D66B0[2];
extern u8 *D_L04_0021FD88[];
extern u8 *D_L04_0021FC18[];
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *func_L01_00470668(void *, void *, s32, f32);
extern void func_L01_002F9578(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void func_L01_0044AF78(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_00382760(void *, f32, f32, f32);
/* Emits all the particles of an explosion moby once: flames, three bursts of thrown sprites,
   sparks along the moby's axes, smoke, the blast pieces and, if the pvar asks for it, the dome.
   Counts and the size scale come from the moby's pvars; off is added to every velocity (the
   motion of whatever carries it). */
void func_L04_00325C08(u8 *moby, void *basis, f32 *carry, f32 blast_size) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 pos[4] __attribute__((aligned(16)));
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 fa, fb, scale;
    f32 ang, spd, up, yaw;
    s32 i, j, k, n, rs, sgn;
    u8 *p;
    u8 *q;
    Pl_325C08 *pl;

    scale = *(f32 *)(pvars + 0x14);
    fa = D_L04_001DC7A8 * scale * 210000.0f;
    fb = D_L04_001DC7AC * scale * 210000.0f;
    {
        q = func_L01_0046FB40(moby + 0x10, carry, (D_L04_001DC7B0 * 5 + 2) / 6, 0x388EF7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q[2] = *D_L04_0021FD88[0];
            q[9] = 0xF0;
        }
    }
    {
        q = func_L01_0046FB40(moby + 0x10, carry, (D_L04_001DC7B0 * 5 + 2) / 6, 0x63F7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q[2] = *D_L04_0021FD88[0];
            q[9] = 0xF0;
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = func_L01_0046FB40(moby + 0x10, carry, (D_L04_001DC7B0 * 5 + 2) / 6, 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q[2] = D_L04_0021FC18[0x170 / 4][5];
                q[9] = 0xF0;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = func_L01_0046FB40(moby + 0x10, carry, (D_L04_001DC7B0 * 5 + 2) / 6, 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q[2] = D_L04_0021FC18[0x170 / 4][6];
                q[9] = 0xF0;
            }
        }
    }

    /* burst type 1 (count at +0x20): two particles per round */
    for (i = 0; i < *(s32 *)(pvars + 0x20); i++) {
        f32 ang, spd, ang2;
        Pl_325C08 *base = D_L04_001E2840;
        Pl_325C08 *pl = &base[D_001D52F0];
        ang = func_0038D160(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
        rs = (s32)func_L01_00443A18(2.0f, 5.0f);
        n = func_00382498(30, 50);
        pos[0] = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        up = func_003824E0(0.6f, 1.0f) * *(f32 *)(pvars + 0x14);
        spd = func_003824E0(9.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        ang2 = func_0038DAB8(ang, func_L01_00443A18(0.0f, 1.3962634f));
        spd = spd * 0.020000001f;
        v[0] = func_0038D098(ang2) * spd;
        v[1] = func_0038D0B0(ang2) * spd;
        v[2] = 0.0f;
        spd = func_003824E0(0.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        v[2] = spd * 0.020000001f;
        vec_add_ab(v, v, carry);
        {
            p = func_L01_004713C8(pos, v, (n * 5 + 2) / 6, 0x407FFF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(pvars + 0x14) * 0.01f * 210000.0f, 0.00584f, 1);
            if (p) {
                p[9] = 0xF4;
            }
        }
        {
            p = func_L01_004713C8(pos, v, (n * 5 + 2) / 6, 0x20FF, -(rs * 2), 0x30, 0x30, up * 6.0f * 210000.0f, *(f32 *)(pvars + 0x14) * 0.02f * 210000.0f, 0.00584f, 0);
            if (p) {
                p[2] = *D_L04_0021FC18[0xD4 / 4];
                p[9] = 0xF4;
            }
        }
    }

    /* burst type 2 (count at +0x24) */
    for (i = 0; i < *(s32 *)(pvars + 0x24); i++) {
        f32 ang, spd, ang2;
        Pl_325C08 *base = D_L04_001E2840;
        Pl_325C08 *pl = &base[D_001D52F0];
        ang = func_0038D160(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
        rs = (s32)func_L01_00443A18(2.0f, 5.0f);
        n = func_00382498(30, 50);
        pos[0] = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        up = func_003824E0(0.75f, 1.5f) * *(f32 *)(pvars + 0x14);
        spd = func_003824E0(9.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        ang2 = func_0038DAB8(ang, func_L01_00443A18(0.0f, 1.3962634f));
        spd = spd * 0.020000001f;
        v[0] = func_0038D098(ang2) * spd;
        v[1] = func_0038D0B0(ang2) * spd;
        v[2] = 0.0f;
        spd = func_003824E0(0.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        v[2] = spd * 0.020000001f;
        vec_add_ab(v, v, carry);
        {
            u8 *q7 = func_L01_004713C8(pos, v, (n * 5 + 2) / 6, 0x8FFF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(pvars + 0x14) * 0.01f * 210000.0f, 0.00584f, 5);
            if (q7) {
                q7[9] = 0xF4;
            }
        }
    }

    /* burst type 3 (count at +0x28) */
    for (i = 0; i < *(s32 *)(pvars + 0x28); i++) {
        f32 ang, spd, ang2;
        Pl_325C08 *base = D_L04_001E2840;
        Pl_325C08 *pl = &base[D_001D52F0];
        ang = func_0038D160(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
        rs = (s32)func_L01_00443A18(2.0f, 5.0f);
        n = func_00382498(30, 50);
        pos[0] = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        up = func_003824E0(0.6f, 1.0f) * *(f32 *)(pvars + 0x14);
        spd = func_003824E0(9.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        ang2 = func_0038DAB8(ang, func_L01_00443A18(0.0f, 1.3962634f));
        spd = spd * 0.020000001f;
        v[0] = func_0038D098(ang2) * spd;
        v[1] = func_0038D0B0(ang2) * spd;
        v[2] = 0.0f;
        spd = func_003824E0(0.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        v[2] = spd * 0.020000001f;
        vec_add_ab(v, v, carry);
        {
            u8 *q8 = func_L01_004713C8(pos, v, (n * 5 + 2) / 6, 0x3064FF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(pvars + 0x14) * 2100.0f, 0.00584f, 3);
            if (q8) {
                q8[9] = 0xF4;
            }
        }
    }

    /* burst type 4 (count at +0x30): sparks along the basis vectors at m+0xC0 / m+0xD0 */
    for (i = 0; i < *(s32 *)(pvars + 0x30); i++) {
        func_0038CE20(pos, moby + 0xC0, func_003824E0(15.0f, 20.0f) * *(f32 *)(pvars + 0x14) * 0.020000001f);
        ang = func_L01_00443A18(0.2617994f, 1.3962634f);
        spd = func_L01_00443A18(0.2617994f, 1.3962634f);
        func_003C4840(w, moby + 0xD0, ang);
        func_0038D850(v, pos, w);
        func_003C4840(w, moby + 0xC0, spd);
        func_0038D850(v, v, w);
        vec_add_ab(v, v, carry);
        n = func_00382498(20, 35);
        {
            u8 *q9 = func_L01_00470668(moby + 0x10, v, (n * 5 + 2) / 6, 0.00584f);
            if (q9) {
                q9[9] = 0xF4;
            }
        }
    }

    if (*(s32 *)(pvars + 0x34) != 0) {
        *(u128_00325C08 *)v = 0;
        v[2] = *(f32 *)(pvars + 0x14) * 8.0f * 0.020000001f;
        *(u128_00325C08 *)pos = *(u128_00325C08 *)v;
        vec_add_ab(pos, pos, carry);
        func_L01_002F9578(moby, moby + 0x10, pos, 0xD, 0xFF, 0, 0, 0x28, *(f32 *)(pvars + 0x14) * 3.5f);
    }

    func_L01_0044AF78(moby, D_L04_001D66B0, moby + 0x10, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, blast_size * *(f32 *)(pvars + 0x14), -1, 0, 0, -1, 0, 0x1010001);

    sgn = 1;
    pl = &D_L04_001E2840[D_001D52F0];
    yaw = func_0038D160(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
    for (k = 0; k < *(s32 *)(pvars + 0x2C); k++) {
        sgn = -sgn;
        pos[0] = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 1.0f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 1.0f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + func_L01_00443A18(0.0f, 1.0f) * *(f32 *)(pvars + 0x14);
        spd = func_003824E0(0.020000001f, 0.040000003f) * *(f32 *)(pvars + 0x14);
        ang = func_L01_00443A18(0.0f, 1.3962634f);
        func_00382760(v, spd, func_0038DAB8(yaw, func_L01_00443A18(0.0f, 1.5707964f)), ang);
        vec_add_ab(v, v, carry);
        {
            u8 *q10 = func_L01_004669B0(pos, 0.0f, 1.0f, 1.01f, *(f32 *)(pvars + 0x14) * 1.5f * 210000.0f, sgn, v, 0x7F60A0FF, 0);
            if (q10) {
                u8 *sub = q10 + 0x20;
                n = func_00382498(40, 70);
                q10[9] = 0xF4;
                *(s16 *)(q10 + 0xA) = (n * 5 + 2) / 6;
                *(s32 *)(sub + 4) = 3;
                n = func_00382498(1, 10);
                sub[0xA] = 0x40;
                *(f32 *)(sub + 0x1C) = (f32)((n * 5 + 2) / 6);
                sub[0xB] = q10[0xA];
            }
        }
    }
}
/* localdecomp:end func_L04_00325C08 */
