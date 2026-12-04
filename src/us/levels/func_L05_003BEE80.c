/* NTSC-U counterpart of func_L05_003C0EA8 (src/levels/shared/L05_003C0EA8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BEE80 */
extern s32 func_L05_003C05A8(u8 *);
extern void func_003BD360(void *);
extern void func_L05_003C0C20(u8 *);
extern void func_L05_003C0C98(u8 *);
extern void func_L05_003C0AE0(u8 *);
extern s32 func_L01_00452EF0(void *);
extern s32 func_L01_00452EC8(void *);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern f32 func_L01_00440918(f32, f32);
extern s32 func_003883C8(void *);
extern void func_L05_003C0E30_003BEE80(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00451078(void *, void *);
extern void func_L01_00442AA8(s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388770(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void func_00388BD0(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern void func_L01_00459F10(void *, void *);
extern void func_L01_00457590(void *, void *, f32);
extern void func_L01_00457440(void *, void *);
extern f32 func_L01_00445758(void *, void *, f32, f32, f32, f32, s32);
extern s32 func_L04_00469998(void *, s32);
extern s32 func_L01_00458B30(void *, s32);
extern s32 func_L01_00458A08(void *, f32);
extern f32 func_L01_0044E480(void *, void *, s32);
extern void func_L01_00440A88(void *, f32, f32);
extern void func_0039FE80(s32, s32, void *);
extern u8 *func_L01_00467DA8(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 func_L01_0044AF40(void *, f32);
extern f32 func_L01_00436500(void *);
extern void func_L05_003BB4D8(void *, void *, void *, void *, s32, s32);

extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
/* D_001D545C_003BEE80 (with `.extern ..., 16`) is a per-function alias: retail reads 0x1D545C
 * with lui twice and through $gp once in this function, so one name cannot serve all three. */
extern s32 D_001D545C_003BEE80;
__asm__(".extern D_001D545C_003BEE80, 16");
extern s32 D_L05_001DEB40;
__asm__(".extern D_L05_001DEB40, 4");
extern s32 D_L05_001DEB44;
__asm__(".extern D_L05_001DEB44, 4");
extern s32 D_L05_0021EE00[];
extern u8 D_L05_001D66B0;
extern s16 D_L05_002A6540[][4];

/* A new target at a random angle, lo to hi from the home point p+0x310. */
static __inline__ void target_003C0EA8(u8 *p, f32 lo, f32 hi) {
    f32 a = func_0037E2A8();
    f32 r = func_0037E250(lo, hi);

    qzero(p + 0x2E0);
    *(f32 *)(p + 0x2E0) = func_00388960(a) * r;
    *(f32 *)(p + 0x2E4) = func_00388978(a) * r;
    vec_add_ab(p + 0x2E0, p + 0x2E0, p + 0x310);
}

static __inline__ void fly_003C0EA8(u8 *m, u8 *p) {
    *(s32 *)(p + 0xA8) |= 4;
    *(f32 *)(p + 0x78) = 0.7f;
    *(f32 *)(p + 0x7C) = 0.7f;
    *(u16 *)(m + 0x34) |= 0x100;
    *(f32 *)(p + 0x80) = 12.566371f;
    *(s32 *)(p + 0xA8) |= 1;
}

void func_L05_003BEE80(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 mB0[3];
    f32 fE0;
    s32 r;
    f32 d;
    f32 lim;

    if (func_L05_003C05A8(m) != 0) {
        func_003BD360(m);
        return;
    }

    switch (m[0x95]) {
    case 0:
        if (func_L01_00452EF0(m) != 0 && *(s16 *)(p + 0x2D6) == 0) {
            *(s16 *)(p + 0x2D6) = func_0037E208(0, 30);
        }
        if (*(s16 *)(p + 0x234) == 1 && func_003883C8(p + 0x2D6) != 0) {
            func_L05_003C0E30_003BEE80(m);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 6);
            }
            func_L01_00441FB8(m, 7, 2);
            if (*(s32 *)(p + 0x2F0) != -1) {
                func_L01_00441FB8(m, 5, -1);
            }
        } else if (*(s32 *)(p + 0x2D8) != 0 && *(s16 *)(p + 0x2D6) == 0) {
            if (*(s16 *)(p + 0x234) == 1) {
                func_L05_003C0E30_003BEE80(m);
                if (m[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 6);
                }
                func_L01_00441FB8(m, 7, 2);
                if (*(s32 *)(p + 0x2F0) != -1) {
                    func_L01_00441FB8(m, 5, -1);
                }
            } else {
                func_L01_00441FB8(m, 2, 1);
            }
            *(s32 *)(p + 0x2D8) = 0;
            if (*(s32 *)(p + 0x2D0) < 300) {
                *(s32 *)(p + 0x2D0) = func_0037E208(480, 600);
            }
        }
        if (*(s32 *)(p + 0x2D8) != 0 && *(s16 *)(p + 0x234) != 1) {
            func_003883C8(p + 0x2D6);
        }
        break;
    case 1:
        if (*(s16 *)(p + 0x234) == 1) {
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 6);
            }
            func_L01_00441FB8(m, 7, 2);
        } else if (*(s32 *)(p + 0x2D0) == 0) {
            func_L01_00441FB8(m, 2, 0);
        }
        break;
    case 2:
        if (*(s16 *)(p + 0x234) == 1 || func_L01_00452EF0(m) != 0) {
            break;
        }
        goto wake;
    case 3:
        r = func_L01_00451078(m, p + 0x160);
        if (*(f32 *)(p + 0x30) <= 0.0f) {
            if (m[0x21] != 0xFF) {
                func_L01_00442AA8(m[0x21], 0);
            }
            func_L05_003C0AE0(m);
            func_003BDA38(m, 1, &v90);
            func_L01_0032FE90(&v90, 0, 9, 9, 12, 12, 22, 0, 0.23f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, D_L05_001DEB40, D_L05_001DEB40, D_L05_001DEB40, D_L05_001DEB40,
                              D_L05_001DEB40,
                              D_L05_001DEB40, D_L05_001DEB40, D_L05_001DEB40, D_L05_001DEB40, 0);
            if (*(s32 *)(p + 0x324) == 0) {
                func_003BD360(m);
            } else {
                func_L05_003C0C20(m);
            }
            return;
        }
        if (r & 2) {
            if (*(s16 *)(p + 0x234) == 1) {
                func_L01_00441FB8(m, 7, 2);
            } else {
            wake:
                func_L01_00441FB8(m, 4, 1);
                *(s32 *)(p + 0x2D0) = func_0037E208(580, 600);
            }
        }
        break;
    }

    switch (m[0x20]) {
    case 2:
        if (m[0x60] & 2) {
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
            func_L01_00441FB8(m, 3, -1);
        }
        break;
    case 3:
        if (func_L01_00452EC8(m) != 0) {
            target_003C0EA8(p, 4.0f, 8.0f);
            *(s16 *)(p + 0x2D4) = func_0037E208(300, 530);
            if (*(s32 *)(p + 0x2F4) != 0) {
                fly_003C0EA8(m, p);
            }
            func_L01_00458A70(m, 0.00222222228f, 0.0416666679f, 0.00698131742f, 0.209439531f);
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            func_00388830(&vA0, m + 0xC0, 3.0f);
            vec_add_ba(&v90, m + 0x10, &vA0);
            func_L01_00459F10(m, &v90);
            if (func_00389468(*(f32 *)(m + 0xF8),
                              func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                            *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14))) > 0.17453292f) {
                f32 turn = 0.0756309405f;

                func_00389158(m + 0xC0, m + 0xC0, m + 0xE0, turn);
                func_00389158(m + 0xD0, m + 0xD0, m + 0xE0, turn);
                *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0xC0), *(f32 *)(m + 0xC4));
            }
        } else {
            f32 *rz;
            f32 ang;

            func_L01_00457590(m, p + 0x2E0, *(f32 *)(m + 0xF8));
            rz = (f32 *)(m + 0xF8);
            ang = func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14));
            func_L01_00445758(rz, p + 0x2FC, ang, 0.00126051565f, 0.00126051565f, 0.0174532942f, 0);
        }
        if (func_00388800(m + 0x10, p + 0x2E0) < 0.75f) {
            target_003C0EA8(p, 2.0f, 6.0f);
        }
        if (func_003883C8(p + 0x2D4) != 0) {
            if (m[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
            func_L01_00441FB8(m, 2, -1);
        }
        break;
    case 5:
        if (*(s32 *)(p + 0x2F4) != 0) {
            if (func_L04_00469998(m, D_L05_0021EE00[*(s32 *)(p + 0x2F0)]) != 0 ||
                func_00388800(m + 0x10, p + 0x220) < 5.0f) {
                func_L01_00441FB8(m, 7, -1);
            }
            break;
        }
        *(s32 *)(p + 0xA8) |= 0x400;
        if (func_L01_00458B30(m, D_L05_0021EE00[*(s32 *)(p + 0x2F0)]) == 0) {
            if (D_001D545C_003BEE80 != 6) {
                break;
            }
            if (!(func_00388800(m + 0x10, p + 0x220) < 5.0f)) {
                break;
            }
        }
        *(vu0_q *)(p + 0x310) = *(vu0_q *)(m + 0x10);
        *(s32 *)(p + 0xA8) &= ~0x400;
        func_L01_00441FB8(m, 7, -1);
        if (D_001D545C_003BEE80 == 6) {
            fly_003C0EA8(m, p);
        }
        if (*(s32 *)(p + 0x2C0) != -1) {
            if (D_001D545C != 6) {
                *(s32 *)(p + 0x2F4) = 1;
            }
            fly_003C0EA8(m, p);
        }
        break;
    case 6:
        if (func_L01_00452EC8(m) != 0) {
            target_003C0EA8(p, 4.0f, 8.0f);
            *(s16 *)(p + 0x2D4) = func_0037E208(300, 530);
            if (*(s32 *)(p + 0x2F4) != 0) {
                fly_003C0EA8(m, p);
            }
            func_L01_00458A70(m, 0.00222222228f, 0.0416666679f, 0.00698131742f, 0.209439531f);
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            func_00388830(&vA0, m + 0xC0, 3.0f);
            vec_add_ba(&v90, m + 0x10, &vA0);
            func_L01_00459F10(m, &v90);
            if (func_00389468(*(f32 *)(m + 0xF8),
                              func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                            *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14))) > 0.17453292f) {
                f32 turn = 0.0756309405f;

                func_00389158(m + 0xC0, m + 0xC0, m + 0xE0, turn);
                func_00389158(m + 0xD0, m + 0xD0, m + 0xE0, turn);
                *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0xC0), *(f32 *)(m + 0xC4));
            }
        } else {
            f32 *rz;
            f32 ang;

            func_L01_00457590(m, p + 0x2E0, *(f32 *)(m + 0xF8));
            rz = (f32 *)(m + 0xF8);
            ang = func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14));
            func_L01_00445758(rz, p + 0x2FC, ang, 0.00126051565f, 0.00126051565f, 0.0174532942f, 0);
        }
        if (func_00388800(m + 0x10, p + 0x2E0) < 0.75f) {
            target_003C0EA8(p, 2.0f, 6.0f);
        }
        if (m[0xBC] == 0) {
            func_L01_00441FB8(m, 7, -1);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
        }
        break;
    case 7:
        if (func_L01_00452EC8(m) != 0) {
            func_L01_00458A70(m, 0.00444444455f, 0.0833333358f, 0.00698131742f, 0.209439531f);
            if (m[0xBC] == 0) {
                if (m[0x21] != 0xFF) {
                    func_L01_00442AA8(m[0x21], 1);
                }
            } else {
                func_L01_00441FB8(m, 6, -1);
                if (m[0x43] != 0) {
                    func_003BE4F0(m, 0, 0, 10);
                }
            }
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            func_L01_00459F10(m, p + 0x220);
            vec_sub_ba(&v90, m + 0x10, p + 0x220);
            d = func_00388800(m + 0x10, p + 0x220);
            lim = 1.8f;
        } else {
            func_L01_00457440(m, p + 0x220);
            if (!(func_00388800(m + 0x10, p + 0x220) < 1.8f)) {
                break;
            }
            d = func_00389468(*(f32 *)(m + 0xF8),
                              func_00388A28(*(f32 *)(p + 0x220) - *(f32 *)(m + 0x10),
                                            *(f32 *)(p + 0x224) - *(f32 *)(m + 0x14)));
            lim = 0.2617994f;
        }
        if (d < lim) {
            func_L01_00441FB8(m, 8, -1);
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 10);
            }
        }
        break;
    case 10:
        if (func_L01_00452EC8(m) != 0) {
            func_L01_00440A88(&v90, 0.0f, 0.5f);
            vec_add_ab(p + 0x300, &v90, p + 0x310);
        }
        if (*(s32 *)(p + 0x2F4) != 0) {
            func_L01_00459F10(m, p + 0x300);
            vec_sub_ba(&v90, m + 0x10, p + 0x300);
        } else {
            func_L01_00457440(m, p + 0x300);
        }
        if (func_00388800(m + 0x10, p + 0x300) < 0.5f) {
            func_L01_00441FB8(m, 7, -1);
        }
        break;
    case 8:
        if (func_L01_00452EC8(m) != 0) {
            *(f32 *)(p + 0x2F8) = 0.0f;
        }
        func_L01_00458A08(m, func_00388A28(*(f32 *)(p + 0x220) - *(f32 *)(m + 0x10),
                                           *(f32 *)(p + 0x224) - *(f32 *)(m + 0x14)));
        if (*(s32 *)(p + 0x2F4) != 0 &&
            func_00389468(*(f32 *)(m + 0xF8),
                          func_00388A28(*(f32 *)(p + 0x2E0) - *(f32 *)(m + 0x10),
                                        *(f32 *)(p + 0x2E4) - *(f32 *)(m + 0x14))) > 0.17453292f) {
            vec_sub_ba(&v90, p + 0x220, m + 0x10);
            d = func_L01_0044E480(m, &v90, 0);
            fE0 = 0.0f;
            func_L01_00445758(&fE0, p + 0x2FC, d, 0.00698131742f, 0.00698131742f, 3.1415927f, 0);
            qzero(&vA0);
            vA0.z = *(f32 *)(p + 0x2FC);
            func_00388BD0(mB0, &vA0);
            func_00388EB8(m + 0xC0, m + 0xC0, mB0);
        }
        if (func_L01_00452EC8(m) != 0) {
            *(f32 *)(p + 0x2F8) = 0.0f;
            *(f32 *)(m + 0xF8) = func_00388A28(*(f32 *)(m + 0xC0), *(f32 *)(m + 0xC4));
            func_0039FE80(6, 0, m);
        }
        {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 3, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, *(f32 *)(p + 0x2F8), c, D_L05_001DEB44, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 4, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, *(f32 *)(p + 0x2F8), c, D_L05_001DEB44, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
            }
        }
        if (*(u16 *)(m + 0x96) >= 41) {
            if (m[0x43] != 4) {
                func_003BE4F0(m, 4, 0, 10);
            }
            func_L01_00441FB8(m, 9, -1);
        }
        *(f32 *)(p + 0x2F8) += 0.0216666665f;
        break;
    case 9:
        if (func_L01_0044AF40(m, 4.0f) != 0) {
            *(vu0_q *)(p + 0x2E0) = *(vu0_q *)(p + 0x220);
        }
        if (func_L01_00436500(m) < 6.0f || m[0x42] != 4) {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 3, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, *(f32 *)(p + 0x2F8), c, D_L05_001DEB44, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                func_003BDA38(m, 4, &v90);
                c = func_0037E250(s0, s1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, *(f32 *)(p + 0x2F8), c, D_L05_001DEB44, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
                a = *(f32 *)(p + 0x2F8) * t0;
                b = func_0037E250(t0, t1) * *(f32 *)(p + 0x2F8);
                func_L01_00467DA8(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)func_L01_00440918(n0, n1), &D_L05_001D66B0, z, 0);
            }
            *(f32 *)(p + 0x2F8) += 0.0216666665f;
        }
        if (func_L01_0044AF40(m, 8.0f) != 0) {
            s32 i;
            s32 slot;

            func_0039FE80(1, 0, m);
            func_003BDA38(m, 3, &v90);
            vec_sub_ba(&vA0, p + 0x2E0, &v90);
            func_003886E8(&vA0, &vA0, 1.5f);
            if (func_00388770(&vA0) > 2.75f) {
                func_00388830(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (D_L05_002A6540[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            func_L05_003BB4D8(&v90, m, *(void **)(p + 0x230), &vA0, 3, slot);
            func_003BDA38(m, 4, &v90);
            vec_sub_ba(&vA0, p + 0x2E0, &v90);
            func_003886E8(&vA0, &vA0, 1.5f);
            if (func_00388770(&vA0) > 2.75f) {
                func_00388830(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (D_L05_002A6540[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            func_L05_003BB4D8(&v90, m, *(void **)(p + 0x230), &vA0, 4, slot);
        }
        if (m[0x60] & 2) {
            if (m[0x21] != 0xFF) {
                func_L01_00442AA8(m[0x21], 0);
            }
            func_L01_00441FB8(m, 10, -1);
            if (m[0x43] != 3) {
                func_003BE4F0(m, 3, 0, 10);
            }
        }
        break;
    }
    func_L05_003C0C98(m);
}
/* localdecomp:end func_L05_003BEE80 */
