#include "common.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void func_L01_004450F0(s32, s32, s32);
s32 func_L01_004561B8(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern u8 *D_L32_001DFE1C;

/* localdecomp:start func_L32_003A44A8 */
extern u8 *D_L32_002A3E50[];
extern s32 D_L32_001DED30;
extern s32 D_L32_001DED34;
__asm__(".extern D_L32_001DED30, 16");
__asm__(".extern D_L32_001DED34, 16");
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_0038C750(void);
extern void func_L32_003B3A20(u8 *);
extern void func_L32_003B3D88(u8 *);

/* Draw callback for the boss's thrown projectiles: forgets removed ones from the list of 32,
   then draws the rest in two passes with different textures and blending. */
void func_L32_003A44A8(void) {
    s32 i;
    s32 j;
    u8 **slot;

    for (i = 31, slot = D_L32_002A3E50; i >= 0; i--, slot++) {
        if (*slot != 0 && (*slot)[0x20] >= 0xFD) {
            *slot = 0;
        }
    }
    func_003A9440(6, func_00389598(D_L32_001DED30));
    func_003A9440(8, 0);
    func_003A9440(0x42, 0x8000000044UL);
    func_0038C750();
    for (j = 0; j < 32; j++) {
        if (D_L32_002A3E50[j] != 0) {
            func_L32_003B3A20(D_L32_002A3E50[j]);
        }
    }
    func_003A9440(6, func_00389598(D_L32_001DED34));
    func_003A9440(0x42, 0x8000000048UL);
    for (j = 0; j < 32; j++) {
        if (D_L32_002A3E50[j] != 0) {
            func_L32_003B3D88(D_L32_002A3E50[j]);
        }
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L32_003A44A8 */

/* localdecomp:start func_L32_003A45D8 */
extern f32 D_L32_001DE8E4;
extern f32 D_L32_001DE8E8;
extern f32 D_L32_001DE8F8;
extern f32 D_L32_001DE8FC;
extern f32 D_L32_001DE900;
extern f32 D_L32_001DE904;
extern s32 D_L32_001DE908;
extern const s32 D_L32_001DE954;
extern const s32 D_L32_001DE958;
extern f32 D_L32_001DE968;
extern s32 D_L32_001DE980;
extern s32 D_L32_001DE984;
extern s32 D_L32_001DE988;
extern f32 D_L32_001DE9A8;
extern s32 D_L32_001DE9C8;
extern f32 D_L32_001DEA90;
extern u8 D_L32_001DEB30[2];
extern f32 D_L32_001E1AF0;
extern f32 D_L32_001E1AF8;
extern f32 D_L32_001E1B00;
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE8F8, 4");
__asm__(".extern D_L32_001DE8FC, 4");
__asm__(".extern D_L32_001DE900, 4");
__asm__(".extern D_L32_001DE904, 4");
__asm__(".extern D_L32_001DE908, 4");
__asm__(".extern D_L32_001DE954, 4");
__asm__(".extern D_L32_001DE958, 4");
__asm__(".extern D_L32_001DE968, 4");
__asm__(".extern D_L32_001DE980, 4");
__asm__(".extern D_L32_001DE9A8, 4");
__asm__(".extern D_L32_001DE9C8, 4");
__asm__(".extern D_L32_001DEA90, 4");
__asm__(".extern D_L32_001DEB30, 2");
typedef struct {
    f32 x, y, z, w;
} V_003A45D8;
typedef struct {
    u8 pad0[0x80];
    V_003A45D8 pos;
    u8 pad90[0xF0 - 0x90];
    V_003A45D8 vel;
    V_003A45D8 carry;
    u8 pad110[0x1B08 - 0x110];
    s32 f1B08;
    u8 pad1B0C[0x1B38 - 0x1B0C];
    s32 f1B38;
    u8 pad1B3C[0x25C0 - 0x1B3C];
    u8 *moby;
    s32 state;
} H_003A45D8;
extern s32 D_001A4BE0[];
extern u8 D_00142660[];
extern void *func_L01_00447490(void *, u32, s32);
extern void func_L32_003A40B0(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_003C4A40(void *, void *);
extern void func_L32_003A52A8(void *, s32);
extern f32 func_L30_0034CE78(void *);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void *func_L31_0034E0F0(void *, s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00404A10(void (*)(void *), void *);
extern void func_L32_003A44A8(void);

/* Everything the boss does each frame whatever its state: takes hits and updates the three
   health bar sections and the phase, chooses the reaction, keeps the hero from walking through
   it, spawns a pickup on a timer, and records the hero's deaths so a retry gets an easier boss. */
void func_L32_003A45D8(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);

    u8 *hit;
    H_003A45D8 *h0;
    H_003A45D8 *h1;
    H_003A45D8 *h2;
    H_003A45D8 *h3;
    H_003A45D8 *h4;
    u8 *pickup;
    s32 new_phase = 0;
    s32 flinch;
    f32 scale;
    f32 value;
    s16 id;
    u8 state;

    hit = func_L01_00447490(moby, 0x10000, 0);
    func_L32_003A40B0(moby);
    func_0038CAD0(pvars + 0xA4);
    func_0038CAD0(pvars + 0x128);
    /* retail loads the timer and both paths run the same block */
    if (*(s32 *)(pvars + 0x128) != 0) {
        if (*(s32 *)(pvars + 0x124) == -1) {
            moby[0x23] = 0x80;
            *(u16 *)(moby + 0x34) &= ~8;
        }
    } else {
        if (*(s32 *)(pvars + 0x124) == -1) {
            moby[0x23] = 0x80;
            *(u16 *)(moby + 0x34) &= ~8;
        }
    }
    func_L01_0044ABD0(moby, pvars + 0x70);
    if (hit != 0 && 0.0f < *(f32 *)(hit + 0x2C) && moby[0x20] != 3 && moby[0x20] != 0x42 &&
        *(s32 *)(pvars + 0xA4) == 0 && *(u8 **)(hit + 0x20) != 0) {
        h0 = (H_003A45D8 *)D_001A4BE0;
        id = *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA);
        if (id == *(s16 *)(h0->moby + 0xAA) || id == 0x1678 || id == 0x1E9B) {
            if (id == 0x1678) {
                func_003A52A0(0xD, 0, moby);
            }
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1E9B) {
                *(f32 *)(hit + 0x2C) /= 3.0f;
            }
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1678) {
                *(f32 *)(hit + 0x2C) = 2.0f;
            }
            *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);

            D_L32_001E1AF0 = *(f32 *)(pvars + 0x30) - (f32)D_L32_001DE984 - (f32)D_L32_001DE988;
            if (D_L32_001E1AF0 > (f32)D_L32_001DE980) {
                D_L32_001E1AF0 = D_L32_001DE980;
            } else if (D_L32_001E1AF0 < 0.0f) {
                D_L32_001E1AF0 = 0.0f;
            }
            D_L32_001E1AF8 = *(f32 *)(pvars + 0x30) - (f32)D_L32_001DE988;
            if (D_L32_001E1AF8 > (f32)D_L32_001DE984) {
                D_L32_001E1AF8 = D_L32_001DE984;
            } else if (D_L32_001E1AF8 < 0.0f) {
                D_L32_001E1AF8 = 0.0f;
            }
            D_L32_001E1B00 = *(f32 *)(pvars + 0x30);
            if (D_L32_001E1B00 > (f32)D_L32_001DE988) {
                D_L32_001E1B00 = D_L32_001DE988;
            } else if (D_L32_001E1B00 < 0.0f) {
                D_L32_001E1B00 = 0.0f;
            }
            if (D_L32_001E1AF0 > 0.0f) {
                *(s32 *)(pvars + 0xF8) = 0;
            } else if (D_L32_001E1AF8 > 0.0f) {
                *(s32 *)(pvars + 0xF8) = 1;
            } else {
                *(s32 *)(pvars + 0xF8) = 2;
            }
            *(s32 *)(pvars + 0xA4) = 0xC;
            pvars[0x77] = 0xFF;
            func_003C4A40(moby, pvars + 0x70);
            if ((*(s32 *)(pvars + 0xF8) == 1 && D_L32_001DEB30[0] == 0) ||
                (*(s32 *)(pvars + 0xF8) == 2 && D_L32_001DEB30[1] == 0)) {
                if (*(s32 *)(pvars + 0xF4) != -1) {
                    new_phase = 1;
                    if (*(f32 *)(pvars + 0x98) > 0.0f) {
                        *(f32 *)(pvars + 0x98) = 0.0f;
                    }
                    *(s32 *)(pvars + 0xF4) = -1;
                }
            }
            state = moby[0x20];
            flinch = 0;
            if (state != 1 && state != 0x42 && state != 3 && state != 4 &&
                (state != 7 || (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1678 && *(f32 *)(pvars + 0x98) <= 0.0f)) &&
                state != 8 && state != 9 && state != 10 && state != 11 && state != 12 && state != 0x14 && state != 0x15 && state != 0x16 &&
                *(s32 *)(pvars + 0xF4) != -1 && *(s32 *)(pvars + 0xF4) != 0 && *(s32 *)(pvars + 0xF4) != 2) {
                flinch = 1;
            }
            if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                *(f32 *)(moby + 0xF8) = *(f32 *)(hit + 0x10) < 0.0f ? D_L32_001DE8E8 : D_L32_001DE8E4;
                func_L32_003A52A8(moby, 3);
            } else if (new_phase) {
                *(f32 *)(moby + 0xF8) = *(f32 *)(hit + 0x10) < 0.0f ? D_L32_001DE8E8 : D_L32_001DE8E4;
                func_L32_003A52A8(moby, 4);
            } else if ((flinch && *(s32 *)(pvars + 0x128) == 0) ||
                       *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1E9B) {
                *(f32 *)(moby + 0xF8) = *(f32 *)(hit + 0x10) < 0.0f ? D_L32_001DE8E8 : D_L32_001DE8E4;
                func_L32_003A52A8(moby, 5);
            } else {
                *(s32 *)(pvars + 0x128) = D_L32_001DE9C8;
            }
        }
    }
    if (*(u8 **)(pvars + 0x168) != 0 && (*(u8 **)(pvars + 0x168))[0x20] >= 0xFD) {
        *(u8 **)(pvars + 0x168) = 0;
    }
    h2 = (H_003A45D8 *)D_001A4BE0;
    scale = 1.0f;
    if (!(h2->pos.z <= *(f32 *)(moby + 0x18))) {
        value = (h2->pos.z - *(f32 *)(moby + 0x18)) / D_L32_001DE8F8;
        if (!(value < 0.0f)) {
            scale -= value;
        }
    }
    h1 = (H_003A45D8 *)D_001A4BE0;
    value = func_L30_0034CE78(h1->moby);
    if (h1->pos.z + value > *(f32 *)(moby + 0x18) - D_L32_001DE8FC &&
        h1->pos.z < *(f32 *)(moby + 0x18) + D_L32_001DE8F8 + D_L32_001DE8FC &&
        fabs_asm(h1->pos.x - *(f32 *)(moby + 0x10)) < D_L32_001DE904 + scale * D_L32_001DE900 &&
        moby[0x20] != 8 && moby[0x20] != 9 && moby[0x23] != 0) {
        if (h1->pos.x < *(f32 *)(moby + 0x10)) {
            if (h1->vel.x > 0.0f) {
                h1->carry.x -= h1->vel.x;
            }
            if (h1->pos.x <= *(f32 *)(pvars + 0x178) + D_L32_001DE968) {
                value = *(f32 *)(pvars + 0x178) + D_L32_001DE904;
                if (h1->pos.x < value) {
                    h1->pos.x = value;
                }
                value = h1->pos.x + D_L32_001DE904 + scale * D_L32_001DE900;
                if (*(f32 *)(moby + 0x10) < value) {
                    *(f32 *)(moby + 0x10) = value;
                }
            } else {
                value = *(f32 *)(moby + 0x10) - scale * D_L32_001DE900 - D_L32_001DE904;
                if (value < h1->pos.x) {
                    h1->pos.x = value;
                }
            }
        } else {
            if (h1->vel.x < 0.0f) {
                h1->carry.x -= h1->vel.x;
            }
            if (*(f32 *)(pvars + 0x180) - D_L32_001DE968 <= h1->pos.x) {
                value = *(f32 *)(pvars + 0x180) - D_L32_001DE904;
                if (value < h1->pos.x) {
                    h1->pos.x = value;
                }
                value = h1->pos.x - scale * D_L32_001DE900 - D_L32_001DE904;
                if (value < *(f32 *)(moby + 0x10)) {
                    *(f32 *)(moby + 0x10) = value;
                }
            } else {
                value = *(f32 *)(moby + 0x10) + scale * D_L32_001DE900 + D_L32_001DE904;
                if (h1->pos.x < value) {
                    h1->pos.x = value;
                }
            }
        }
    }
    if (hit != 0) {
        moby[0xA8] = 0xFF;
    }
    pickup = *(u8 **)(pvars + 0x188);
    if (pickup != 0) {
        if ((u8)(pickup[0x20] + 3) < 2) {
            *(u8 **)(pvars + 0x188) = 0;
        } else {
            func_L31_003478E8(pickup, pickup + 0x10, pvars + 0x150, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
        if (*(u8 **)(pvars + 0x188) != 0) {
            goto end;
        }
    }
    h3 = (H_003A45D8 *)D_001A4BE0;
    if (h3->f1B08 <= 0 && moby[0x20] != 0x13 && func_0038CAD0(pvars + 0x10C) != 0) {
        vu0_v4 v = *(vu0_v4 *)&h3->pos;

        if (*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0x17C)) {
            v.x = func_003C4088(*(f32 *)(pvars + 0x17C), *(f32 *)(pvars + 0x180) - D_L32_001DEA90, 0.33f);
        } else {
            v.x = func_003C4088(*(f32 *)(pvars + 0x178) + D_L32_001DEA90, *(f32 *)(pvars + 0x17C), 0.66f);
        }
        v.z = *(f32 *)(pvars + 0x174) + (D_L32_001DE9A8 + D_L32_001DE9A8);
        *(u8 **)(pvars + 0x188) = func_L31_0034E0F0(&v, 3, D_L32_001DE908, 0, -1);
        *(s32 *)(pvars + 0x10C) = func_00382498(D_L32_001DE958, D_L32_001DE954);
        qzero(pvars + 0x150);
    }
end:
    func_L01_00404A10((void (*)(void *))func_L32_003A44A8, moby);

    h4 = (H_003A45D8 *)D_001A4BE0;
    /* Hero state 0x9F is probably his death; each one sets the next of the three easing bits. */
    if (h4->state == 0x9F) {
        u8 *g = D_00142660;

        if (g[0x77] == h4->f1B38 && moby[0x20] != 0x42 && moby[0x20] != 3 && moby[0x20] != 0x13) {
            if (!(g[0x77] & 8)) {
                g[0x77] |= 8;
            } else if (!(g[0x77] & 0x10)) {
                g[0x77] |= 0x10;
            } else {
                g[0x77] |= 0x20;
            }
        }
    }
}
/* localdecomp:end func_L32_003A45D8 */

/* localdecomp:start func_L32_003A4F18 */
__asm__(".extern D_L32_001DE970, 4");
__asm__(".extern D_L32_001DE980, 4");
__asm__(".extern D_L32_001DE94C, 4");
__asm__(".extern D_L32_001DE98C, 4");
__asm__(".extern D_L32_001DE8B4, 4");
__asm__(".extern D_L32_001DE8B8, 4");
__asm__(".extern D_L32_001DE8BC, 4");
__asm__(".extern D_L32_001DE8CC, 4");
__asm__(".extern D_L32_001DEB30, 2");
__asm__(".extern D_L32_001DFE28, 16");
__asm__(".extern D_L32_001DFF00, 16");
extern s32 D_L32_001DE970;
extern s32 D_L32_001DE980;
extern f32 D_L32_001DE94C;
extern s32 D_L32_001DE98C;
extern f32 D_L32_001DE8B4;
extern s32 D_L32_001DE8B8;
extern s32 D_L32_001DE8BC;
extern s32 D_L32_001DE8CC;
extern u8 D_L32_001DEB30[2];
extern u8 *D_L32_001DFE28;
extern u8 *D_L32_001DFF00;
extern s32 D_L32_001E2320;
__asm__(".extern D_L32_001E2320, 16");
extern s32 D_L32_001E2330;
extern u8 D_00142660[];
extern u8 *D_L32_002A3E50[];
extern void func_L31_00346998(void *, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L30_0034CCD0(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L32_003A7F48(void);

typedef struct {
    f32 x, y, z, w;
} V_003A4F18 __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x4A];
    u8 b80[0x54];
    s32 fD4;
    u8 padD8[0x18];
    s32 fF0, fF4, fF8, fFC, f100, f104, f108, f10C, f110, f114, f118, f11C;
    s32 f120, f124, f128, f12C, f130, f134, f138, f13C;
    V_003A4F18 v140;
    u8 pad150[0x10];
    u8 *m160;
    u8 *m164;
    u8 pad168[4];
    u8 *p16C[2];
    f32 f174;
    f32 f178;
    f32 f17C;
    f32 f180;
    u8 *m184;
    s32 f188;
    s32 f18C;
    s32 f190;
} S_003A4F18;

/* Sets up the boss: its health from three sections (each reduced for earlier deaths), arena
   bounds, ground height, the linked mobys of classes 0x1B55, 0x184C and 0x1E17, two platform
   mobys, a particle emitter and an empty projectile list. */
void func_L32_003A4F18(u8 *moby) {
    S_003A4F18 *pvars = *(S_003A4F18 **)(moby + 0x68);
    s32 i;
    u8 *other;

    for (i = 0; i < 3; i++) {
        (&D_L32_001DE980)[i] = (&D_L32_001DE970)[i];
    }
    if (D_00142660[0x77] & 8) {
        for (i = 0; i < 3; i++) {
            (&D_L32_001DE980)[i] -= 2;
        }
    }
    if (D_00142660[0x77] & 0x10) {
        for (i = 0; i < 3; i++) {
            (&D_L32_001DE980)[i] -= 2;
        }
    }
    if (D_00142660[0x77] & 0x20) {
        for (i = 0; i < 3; i++) {
            (&D_L32_001DE980)[i] -= 4;
        }
    }
    pvars->h34 = (&D_L32_001DE980)[0] + (&D_L32_001DE980)[1] + (&D_L32_001DE980)[2];
    pvars->f30 = pvars->h34;
    func_L31_00346998(moby, pvars->b80);
    qzero(&pvars->v140);
    pvars->fF0 = 1;
    pvars->fF8 = 0;
    pvars->fFC = 0;
    pvars->f100 = 1;
    pvars->f108 = 0;
    pvars->f10C = 0;
    pvars->f110 = 0;
    pvars->f118 = -1;
    pvars->f18C = 0;
    pvars->f190 = 0;
    pvars->f128 = 0;
    pvars->f114 = -1;
    pvars->f11C = 0;
    pvars->f120 = 0;
    pvars->f134 = 0;
    pvars->f138 = 0;
    pvars->f13C = 0;
    pvars->fF4 = -3;
    pvars->f124 = -1;
    pvars->f12C = 1;
    pvars->v140.z = D_L32_001DE94C;
    pvars->m160 = 0;
    for (other = D_L32_001DFE28; other != 0; other = *(u8 **)(other + 0x28)) {
        if (*(s16 *)(other + 0xAA) == 0x1B55) {
            pvars->m160 = other;
        }
    }
    pvars->m164 = 0;
    {
        u8 *m2;
        for (m2 = D_L32_001DFE28; m2 != 0; m2 = *(u8 **)(m2 + 0x28)) {
            if (*(s16 *)(m2 + 0xAA) == 0x184C) {
                pvars->m164 = m2;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        pvars->p16C[i] = func_003C24B0(0x1C1B, 0x80);
        *(u16 *)(pvars->p16C[i] + 0x34) |= 0x41;
        *(u16 *)(pvars->p16C[i] + 0x34) &= 0xEFFF;
        *(s32 *)(pvars->p16C[i] + 0x98) = 0;
        func_L01_004AA7E8(pvars->p16C[i], 1);
        *(u16 *)(pvars->p16C[i] + 0x32) = 0x40;
    }
    pvars->f174 = func_003C3D30(moby + 0x10, 0, 0, 0.5f);
    if (pvars->fD4 != -1) {
        func_L30_0034CCD0(D_L32_001DFF00 + (pvars->fD4 << 7), &pvars->f178, &pvars->f180, 0, 0);
        pvars->f17C = (pvars->f178 + pvars->f180) * 0.5f;
    }
    {
        u8 *m3;
        for (m3 = D_L32_001DFE28; m3 != 0; m3 = *(u8 **)(m3 + 0x28)) {
            if (*(s16 *)(m3 + 0xAA) == 0x1E17) {
                pvars->m184 = m3;
            }
        }
    }
    pvars->f188 = 0;
    D_L32_001DEB30[1] = 0;
    D_L32_001DEB30[0] = 0;
    if (D_L32_001DE98C == 0) {
        func_L03_0034B218((u8 *)&D_L32_001E2320, D_L32_001DE8B8, D_L32_001DE8BC, D_L32_001DE8B4, D_L32_001DE8CC, func_L32_003A7F48);
        D_L32_001E2330 = 0x44;
    }
    {
        s32 k;
        for (k = 31; k >= 0; k--) {
            D_L32_002A3E50[k] = 0;
        }
    }
}
/* localdecomp:end func_L32_003A4F18 */

/* localdecomp:start func_L32_003A52A8 */
typedef struct {
    u8 pad0[0x20]; u8 state; u8 pad21[0x22]; u8 anim;
    f32 frame, speed, inc; u8 pad50[0x18]; S_003A4F18 *p;
    u8 pad6C[0x28]; u8 prev;
} M_003A52A8;
extern s32 D_L32_001DEA74;
extern s32 D_L32_001DEA6C;
extern s32 D_L32_001DEA70;
extern f32 D_L32_001DE924;
extern f32 D_L32_001DE948;
extern f32 D_L32_001DE9F0;
extern f32 D_L32_001DE9E4;
extern f32 D_L32_001DEA00;
extern f32 D_L32_001DE9DC;
extern f32 D_L32_001DEA1C;
extern f32 D_L32_001DEA2C;
extern f32 D_L32_001DEA94;
__asm__(".extern D_L32_001DEA74, 4");
__asm__(".extern D_L32_001DEA6C, 4");
__asm__(".extern D_L32_001DEA70, 4");
__asm__(".extern D_L32_001DE924, 4");
__asm__(".extern D_L32_001DE948, 4");
__asm__(".extern D_L32_001DE9F0, 4");
__asm__(".extern D_L32_001DE9E4, 4");
__asm__(".extern D_L32_001DEA00, 4");
__asm__(".extern D_L32_001DE9DC, 4");
__asm__(".extern D_L32_001DEA1C, 4");
__asm__(".extern D_L32_001DEA2C, 4");
__asm__(".extern D_L32_001DEA94, 4");
/* Puts the boss into a state and starts the animation and animation speed that go with it. */
void func_L32_003A52A8(void *moby_ptr, s32 state) {
    extern void func_L01_004450F0(s32, s32, s32);
    extern void func_003C3A10(void *, s32, s32, s32);
    M_003A52A8 *moby = moby_ptr;
    moby->p->f108 = 0;
    func_L01_004450F0((s32)moby_ptr, state, -1);
    switch (moby->state) {
    case 1:
        if (moby->anim != 19) func_003C3A10(moby, 19, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 2:
        if (moby->anim != 10) func_003C3A10(moby, 10, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 3:
        if (moby->anim != 20) func_003C3A10(moby, 20, (s32)D_L32_001DE924, D_L32_001DEA6C);
        moby->frame += moby->inc;
        moby->speed = 1.0f;
        break;
    case 4:
    case 5:
        func_003C3A10(moby, 17, (s32)D_L32_001DE948, D_L32_001DEA6C);
        moby->frame += moby->inc;
        moby->speed = 1.0f;
        break;
    case 6:
        if (moby->anim != 2) func_003C3A10(moby, 2, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 7:
        if (moby->anim != 5) func_003C3A10(moby, 5, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 8:
        if (moby->anim != 6) func_003C3A10(moby, 6, 0, 0);
        moby->speed = 1.0f;
        break;
    case 9:
        if (moby->anim != 7) func_003C3A10(moby, 7, 0, D_L32_001DEA70);
        moby->speed = 1.0f;
        break;
    case 10:
        if (moby->anim != 14) func_003C3A10(moby, 14, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 11:
        if (moby->anim != 15) func_003C3A10(moby, 15, 0, 0);
        moby->speed = 1.0f;
        break;
    case 12:
        if (moby->anim != 16) func_003C3A10(moby, 16, 0, 0);
        moby->speed = 1.0f;
        break;
    case 13:
        if (moby->anim != 4) func_003C3A10(moby, 4, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 14:
        if (moby->anim != 3) func_003C3A10(moby, 3, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 15:
        if (moby->prev == 16) {
            if (moby->anim != 8) func_003C3A10(moby, 8, (s32)D_L32_001DE9F0, (s32)D_L32_001DE9E4);
        } else {
            if (moby->anim != 8) func_003C3A10(moby, 8, (s32)D_L32_001DEA00, D_L32_001DEA74);
        }
        moby->speed = D_L32_001DE9DC;
        break;
    case 16:
        if (moby->prev == 15) {
            if (moby->anim != 9) func_003C3A10(moby, 9, (s32)D_L32_001DEA1C, (s32)D_L32_001DE9E4);
        } else {
            if (moby->anim != 9) func_003C3A10(moby, 9, (s32)D_L32_001DEA2C, D_L32_001DEA74);
        }
        moby->speed = D_L32_001DE9DC;
        break;
    case 17:
        if (moby->anim != 2) func_003C3A10(moby, 2, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 18:
        if (moby->anim != 3) func_003C3A10(moby, 3, 0, D_L32_001DEA74);
        moby->speed = 1.0f;
        break;
    case 19:
        break;
    case 20:
        if (moby->anim != 11) func_003C3A10(moby, 11, 0, D_L32_001DEA74);
        moby->speed = D_L32_001DEA94;
        break;
    case 21:
        if (moby->anim != 12) func_003C3A10(moby, 12, 0, D_L32_001DEA74);
        moby->speed = D_L32_001DEA94;
        break;
    case 22:
        if (moby->anim != 13) func_003C3A10(moby, 13, 0, D_L32_001DEA74);
        moby->speed = D_L32_001DEA94;
        break;
    }
}
/* localdecomp:end func_L32_003A52A8 */

/* localdecomp:start func_L32_003A5720 */
extern s32 D_001DD6A4;
extern void func_L01_00404A10(void (*)(void *), void *);
void func_L32_003554C0(void *);

typedef struct {
    u8 pad0[0xF4];
    s32 fF4;
    u8 padF8[0x24];
    s32 f11C;
    u8 pad120[0x44];
    u8 *f164;
} S_003A5720;

/* Drives the iris transition moby at pvars +0x164: closes it gradually during the intro (mode
   -3) and opens it again in mode 1. */
void func_L32_003A5720(void *moby) {
    S_003A5720 *pvars = *(S_003A5720 **)((u8 *)moby + 0x68);
    u8 *iris_pvars;
    f32 amount;

    switch (pvars->fF4) {
    case -3:
        if (*(u8 *)((u8 *)moby + 0x20) == 0x13) {
            break;
        }
        pvars->f11C++;
        if (D_001DD6A4 < pvars->f11C) {
            pvars->f11C = D_001DD6A4;
        }
        *(f32 *)(*(u8 **)(pvars->f164 + 0x68) + 0xD0) = (f32)pvars->f11C / (f32)D_001DD6A4;
        func_L01_00404A10(func_L32_003554C0, pvars->f164);
        break;
    case 1:
        iris_pvars = *(u8 **)(pvars->f164 + 0x68);
        amount = *(f32 *)(iris_pvars + 0xD0);
        if (0.0f < amount) {
            *(f32 *)(iris_pvars + 0xD0) = amount - 1.0f / (f32)D_001DD6A4;
            iris_pvars = *(u8 **)(pvars->f164 + 0x68);
            if (*(f32 *)(iris_pvars + 0xD0) < 0.0f) {
                *(f32 *)(iris_pvars + 0xD0) = 0.0f;
            }
            func_L01_00404A10(func_L32_003554C0, pvars->f164);
        }
        break;
    case -2:
    case -1:
    case 0:
    case 2:
        break;
    }
}
/* localdecomp:end func_L32_003A5720 */

/* localdecomp:start func_L32_003A5850 */
extern u8 D_L32_001DE964;
extern f32 D_L32_001DEAE0[][3] __attribute__((section(".sdata")));
extern f32 D_L32_001DEB08[][3] __attribute__((section(".sdata")));
extern f32 D_1A4C60 __attribute__((section(".data")));
__asm__(".extern D_L32_001DE964, 1");
__asm__(".extern D_L32_001DEAE0, 0");
__asm__(".extern D_L32_001DEB08, 0");
extern void func_L30_00358210(u8 *);
extern f32 func_003824E0(f32, f32);
void func_L32_003A52A8(void *, s32);

typedef struct {
    u8 padE0[0xF0];
    s32 fF0;
    s32 fF4;
    s32 fF8;
    s32 fFC;
    s32 f100;
    u8 pad104[0x10];
    s32 f114;
    u8 pad118[4];
    s32 f11C;
    u8 pad120[0xC];
    s32 f12C;
    u8 pad130[4];
    s32 f134;
    s32 f138;
    u8 pad13C[0x28];
    u8 *f164;
    s32 f168;
    u8 pad16C[0xC];
    f32 f178;
    f32 f17C;
} S_003A5850;

/* Chooses the boss's next attack mode (pvars +0xF4) by weighted chance for the health phase,
   with separate weights for repeating the last one, and enters the first state of that attack
   according to where the hero is. */
void func_L32_003A5850(void *moby) {
    S_003A5850 *pvars = *(S_003A5850 **)((u8 *)moby + 0x68);
    s32 chosen = 0;
    f32 total;
    f32 roll;
    f32 weight;
    s32 i;

    D_L32_001DE964 = 0;
    total = 0.0f;
    pvars->f114 = pvars->fF4;
    if (pvars->fF4 == -3 && pvars->f164 != 0) {
        func_L30_00358210(pvars->f164);
    }
    if (pvars->f114 == -1 || pvars->f168 != 0) {
        pvars->fF4 = 1;
    } else {
        for (i = 0; i < 3; i++) {
            if (pvars->f114 != i) {
                total += D_L32_001DEAE0[pvars->fF8][i];
            } else {
                total += D_L32_001DEB08[pvars->fF8][i];
            }
        }
        roll = func_003824E0(0.0f, total - 0.001f);
        for (i = 0; !chosen && i < 3; i++) {
            if (pvars->f114 != i) {
                weight = D_L32_001DEAE0[pvars->fF8][i];
            } else {
                weight = D_L32_001DEB08[pvars->fF8][i];
            }
            if (roll < weight) {
                pvars->fF4 = i;
                chosen = 1;
            } else {
                roll -= weight;
            }
        }
    }
    switch (pvars->fF4) {
    case 1:
        pvars->f11C = 0;
        if (pvars->f114 == -1) {
            func_L32_003A52A8(moby, 0xE);
        } else if (pvars->f134 != 0 && pvars->f138 != 0 && pvars->fF0 != 0) {
            func_L32_003A52A8(moby, pvars->f100 != 0 ? 16 : 15);
        } else if (pvars->fFC == 0 || pvars->f12C == 0) {
            func_L32_003A52A8(moby, 0x12);
        } else if ((u8)(*(u8 *)((u8 *)moby + 0x20) - 4) < 2 || pvars->fF0 == 0) {
            func_L32_003A52A8(moby, 7);
        } else {
            func_L32_003A52A8(moby, 0xE);
        }
        break;
    case 0:
    case 2:
        if (pvars->fFC != 0 ? fabs_asm(*(f32 *)((u8 *)moby + 0x10) - D_1A4C60) < fabs_asm(*(f32 *)((u8 *)moby + 0x10) - pvars->f17C)
                        : fabs_asm(*(f32 *)((u8 *)moby + 0x10) - pvars->f17C) < fabs_asm(pvars->f178 - pvars->f17C) * 0.5f) {
            func_L32_003A52A8(moby, 7);
        } else {
            func_L32_003A52A8(moby, 0xD);
        }
        break;
    }
}
/* localdecomp:end func_L32_003A5850 */
