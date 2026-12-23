/* NTSC-U counterpart of func_L01_00353EA0 (src/levels/01_veldin/L01_00353EA0.c). */
#include "common.h"

/* localdecomp:start func_L01_00353358 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero_353EA0;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } Obj_353EA0;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_353EA0;

extern Hero_353EA0 D_001A4BE0;
extern s32 D_001D545C;
extern u8 *D_L01_001E009C;
extern f32 D_L01_001DD5F4;
__asm__(".extern D_L01_001DD5F4, 4");
extern f32 D_L01_001DD5F8;
__asm__(".extern D_L01_001DD5F8, 4");
extern f32 D_L01_001DD5FC;
__asm__(".extern D_L01_001DD5FC, 4");
extern f32 D_L01_001DD614;
__asm__(".extern D_L01_001DD614, 4");
extern f32 D_L01_001DD61C;
__asm__(".extern D_L01_001DD61C, 4");
extern f32 D_L01_001DD620;
__asm__(".extern D_L01_001DD620, 4");
extern f32 D_L01_001DD624;
__asm__(".extern D_L01_001DD624, 4");
extern s32 D_L01_001DD628;
__asm__(".extern D_L01_001DD628, 4");
extern void func_L01_003559E0(void *);

extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E2A8(void);
extern s32 func_00388398(void *);
extern s32 func_003883C8(void *);
extern f32 func_00388770(void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void *func_003BCFB0(s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_003BEC60(void *, f32, f32, f32, f32, void *);
extern void func_L01_003154D8(Obj_353EA0 *, s32, void *);
extern s32 func_L01_00355210(u8 *);
extern void func_L01_00355A00(void *);
extern void func_L01_00355948(u8 *, s32);
extern void func_L01_00355A58(Obj_353EA0 *);
extern void func_L01_00355E18(Obj_353EA0 *, void *, f32);
extern s32 func_L01_003CBFB8(void *, void *, void *, s32, s32, f32);
extern f32 func_L01_00436500(Obj_353EA0 *);
extern f32 func_L01_00440918(f32, f32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00443790(Obj_353EA0 *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_00445758(void *, f32, f32, f32, f32, void *, s32);
extern s32 func_L01_0044AF40(Obj_353EA0 *, f32);
extern s32 func_L01_00451078(Obj_353EA0 *, void *);
extern void func_L01_00452E70(void *, void *);
extern s32 func_L01_00452EC8(Obj_353EA0 *);
extern s32 func_L01_00452EF0(Obj_353EA0 *);
extern s32 func_L01_00452F60(void *);
extern s32 func_L01_00453210(void *, s32);
extern void func_L01_00455C88(Obj_353EA0 *, void *, s32, s32);
extern void func_L01_00455E98(Obj_353EA0 *, void *, void *);
extern void func_L01_00455EC8(Obj_353EA0 *, void *, void *);
extern u8 *func_L01_00455FB8(Obj_353EA0 *, void *, s32, void *);
extern u8 *func_L01_004560C8(Obj_353EA0 *, void *, void *, void *, void *);
extern void func_L01_004574A0(Obj_353EA0 *, void *, f32);
extern void func_L01_00457590(Obj_353EA0 *, void *, f32);
extern s32 func_L01_004576E8(Obj_353EA0 *);
extern s32 func_L01_00457708(Obj_353EA0 *, f32);
extern s32 func_L01_00457728(Obj_353EA0 *, void *);
extern void func_L01_00458A08(Obj_353EA0 *, f32);
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern s32 func_L01_00458AE0(Obj_353EA0 *, s32);
extern s32 func_L01_00458F98(Obj_353EA0 *, f32, f32, f32);

void func_L01_00353358(Obj_353EA0 *m) {
    V4_353EA0 s0, s10, s20, s30;
    Obj_353EA0 *pv;

    pv = (Obj_353EA0 *)m->ptr[0x68 / 4];
    if (func_L01_00355210((u8 *)m) != 0) {
        func_L01_00355948((u8 *)m, 1);
        return;
    }
    *(u128_t *)&s0 = m->q[1];
    switch (m->b[0x95]) {
    case 0: {
        u8 *e = D_L01_001E009C + (pv->i[0x344 / 4] << 8);
        if (pv->i[0x2F8 / 4] != 0) {
            if ((D_001D545C == 1 || D_001D545C == 0x60) && pv->i[0x360 / 4] == 0) {
                pv->ptr[0x360 / 4] = func_003BCFB0(0x1AA2, 0x80);
                func_L01_00452E70(pv->ptr[0x360 / 4], m);
                pv->i[0x240 / 4] = pv->i[0x360 / 4];
            }
            m->i[0x98 / 4] = ((Obj_353EA0 *)m->ptr[0x24 / 4])->i[0x10 / 4];
            func_L01_00355E18(m, &m->q[1], pv->f[0x35C / 4]);
        } else if (func_L01_00452F60(e) != 0) {
            func_L01_00441FB8(m, 7, 1);
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, func_0037E208(0, 0xA), 0);
            }
        }
        break;
    }
    case 1:
        if (func_L01_00452EF0(m) != 0 && pv->i[0x350 / 4] == 0) {
            pv->h[0x2F6 / 2] = func_0037E208(0, 0x28);
        }
        if (pv->h[0x234 / 2] == 1 && func_003883C8(&pv->h[0x2F6 / 2]) != 0) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
            func_L01_00441FB8(m, 0xB, 3);
            if (pv->i[0x348 / 4] != -1) {
                func_L01_00441FB8(m, 0xA, -1);
            }
        } else if (pv->i[0x2F8 / 4] != 0 && func_003883C8(&pv->h[0x2F6 / 2]) != 0) {
            func_L01_00441FB8(m, m->b[0x20], 2);
            pv->i[0x2F8 / 4] = 0;
            if (pv->i[0x2F0 / 4] < 300) {
                pv->i[0x2F0 / 4] = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 2:
        if (pv->h[0x234 / 2] == 1) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
            func_L01_00441FB8(m, 0xB, 3);
        } else if (pv->i[0x2F0 / 4] == 0) {
            func_L01_00441FB8(m, m->b[0x20], 1);
        }
        break;
    case 3:
        if (pv->h[0x234 / 2] != 1 && func_L01_00452EF0(m) == 0 && m->b[0x20] != 1) {
            func_L01_00441FB8(m, 7, 2);
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, func_0037E208(0, 0xA), 10);
            }
            pv->i[0x2F0 / 4] = func_0037E208(0x30C, 0x384);
        }
        break;
    case 7: {
        s32 r = func_L01_00451078(m, &pv->b[0x160]);
        if ((r & 1) || (m->uh[0x96 / 2] >= 121 && pv->f[0x30 / 4] <= 0.0f)) {
            func_L01_00355A00(m);
            func_L01_003154D8(m, 0, func_L01_003559E0);
            return;
        }
        if (r & 2) {
            if (pv->h[0x234 / 2] == 1) {
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 10);
                }
                func_L01_00441FB8(m, 0xB, 3);
            } else {
                func_L01_00441FB8(m, 9, 2);
                pv->i[0x2F0 / 4] = func_0037E208(0x244, 0x258);
            }
        }
        break;
    }
    }

    switch (m->b[0x20]) {
    case 6:
        if (m->b[0x60] & 2) {
            func_L01_00441FB8(m, 7, -1);
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, 0, 10);
            }
        }
        break;
    case 7:
        if (func_L01_00452EC8(m) != 0) {
            f32 a = func_0037E2A8();
            f32 r = func_0037E250(2.0f, 6.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_00388960(a) * r;
            pv->f[0x334 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x34C / 4] != -1 && func_L01_00453210(&pv->b[0x330], pv->i[0x34C / 4]) == 0) {
                pv->q[0x330 / 16] = pv->q[0x320 / 16];
            }
            pv->i[0x340 / 4] = func_0037E208(0x12C, 0x212);
            func_L01_00458A70(m, 0.00249999994f, 0.0250000022f, 0.00126051565f, 0.104719765f);
        }
        func_L01_00457590(m, &pv->b[0x330], m->f[0xF8 / 4]);
        func_L01_00445758(&m->f[0xF8 / 4], func_00388A28(pv->f[0x330 / 4] - m->f[0x10 / 4], pv->f[0x334 / 4] - m->f[0x14 / 4]),
                          0.00126051565f, 0.00126051565f, 0.0290888231f, &pv->b[0x31C], 0);
        if (func_00388800(&m->q[1], &pv->b[0x330]) < 0.75f) {
            f32 a = func_0037E2A8();
            f32 r = func_0037E250(2.0f, 6.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_00388960(a) * r;
            pv->f[0x334 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x34C / 4] != -1 && func_L01_00453210(&pv->b[0x330], pv->i[0x34C / 4]) == 0) {
                pv->q[0x330 / 16] = pv->q[0x320 / 16];
            }
        }
        if (func_00388398(&pv->b[0x340]) != 0) {
            if (m->b[0x43] != 0xB) {
                func_003BE4F0(m, 0xB, 0, 10);
            }
            func_L01_00441FB8(m, 6, -1);
        }
        break;
    case 4:
        if (func_L01_00452EF0(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 3) {
            f32 t = func_L01_00436500(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&s30, &m->b[0xC0], 0.0f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 2.0f) {
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 1.0f, 0.09375f, 0.15625f, 0.0625f, &pv->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                func_L01_00457728(m, &s20);
                func_L01_00458A08(m, func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4]));
            }
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            func_L01_00441FB8(m, 5, -1);
            if (m->b[0x43] != 8) {
                func_003BE4F0(m, 8, 0, 0);
            }
        }
        break;
    case 5: {
        f32 t = func_L01_00436500(m);
        if (t < 22.0f) {
            func_00388830(&s30, &m->b[0xC0], 0.0f);
            vec_add_ba(&s10, &m->q[1], &s30);
        }
        if (t < 15.0f) {
            func_L01_00458A08(m, func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4]));
            func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pv->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&s20, &s10, &m->q[1]);
            func_L01_00457728(m, &s20);
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            func_L01_00441FB8(m, 0xB, -1);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 8);
            }
        }
        break;
    }
    case 8:
        if (func_L01_00452EC8(m) != 0) {
            f32 a = func_00389380(m->f[0xF8 / 4], func_L01_00440918(60.0f, 80.0f) * 0.017453292f);
            f32 r = func_0037E250(3.0f, 4.0f);
            qzero(&pv->b[0x300]);
            pv->f[0x300 / 4] = func_00388960(a) * r;
            pv->f[0x304 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x300], &m->q[1], &pv->b[0x300]);
            func_L01_00458A70(m, 0.00249999994f, 0.0250000022f, 0.00126051565f, 0.104719765f);
        }
        func_L01_00457590(m, &pv->b[0x300], m->f[0xF8 / 4]);
        func_L01_00445758(&m->f[0xF8 / 4], func_00388A28(pv->f[0x300 / 4] - m->f[0x10 / 4], pv->f[0x304 / 4] - m->f[0x14 / 4]),
                          0.00126051565f, 0.00126051565f, 0.0290888231f, &pv->b[0x31C], 0);
        if (func_00388800(&m->q[1], &pv->b[0x300]) < 0.75f) {
            f32 a = func_00389380(m->f[0xF8 / 4], func_L01_00440918(60.0f, 80.0f) * 0.017453292f);
            f32 r = func_0037E250(3.0f, 4.0f);
            qzero(&pv->b[0x300]);
            pv->f[0x300 / 4] = func_00388960(a) * r;
            pv->f[0x304 / 4] = func_00388978(a) * r;
            vec_add_ab(&pv->b[0x300], &m->q[1], &pv->b[0x300]);
        }
        if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 1.9198622f
            || D_001A4BE0.f[0x174 / 4] > 0.0250000022f) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 6);
            }
            func_L01_00441FB8(m, 0xB, -1);
        }
        break;
    case 11: {
        f32 d;
        if (func_L01_00452EC8(m) != 0) {
            func_L01_00455E98(m, pv->ptr[0x230 / 4], &pv->b[0x370]);
            func_L01_00458A70(m, 0.00222222228f, 0.0833333358f, 0.00698131742f, 0.209439531f);
        }
        d = fabs_asm(m->f[0x18 / 4] - pv->f[0x228 / 4]);
        if (pv->i[0x368 / 4] != 0) {
            func_L01_00458A08(m, func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4]));
        } else {
            func_L01_00455C88(m, &pv->b[0x370], 0, 0);
            func_L01_004574A0(m, &pv->b[0x370], pv->f[0x318 / 4]);
        }
        if (func_00388800(&m->q[1], &pv->b[0x220]) < 2.5f) {
            if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.34906584f) {
                func_L01_00441FB8(m, 0x10, -1);
                if (m->b[0x43] != 3) {
                    func_003BE4F0(m, 3, 0, 10);
                }
            }
        }
        if (pv->i[0x360 / 4] != 0) {
            if (func_00388800(&m->q[1], &pv->b[0x220]) < 7.0f) {
                if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.34906584f) {
                    pv->i[0x364 / 4] = 0;
                    func_L01_00441FB8(m, 0xC, -1);
                    if (m->b[0x43] != 0xF) {
                        func_003BE4F0(m, 0xF, 0, 10);
                    }
                }
            }
            if (pv->i[0x368 / 4] != 0) {
                if (func_00389468(m->f[0xF8 / 4], func_00388A28(pv->f[0x220 / 4] - m->f[0x10 / 4], pv->f[0x224 / 4] - m->f[0x14 / 4])) < 0.34906584f) {
                    pv->i[0x364 / 4] = 0;
                    func_L01_00441FB8(m, 0xC, -1);
                    if (m->b[0x43] != 0xF) {
                        func_003BE4F0(m, 0xF, 0, 10);
                    }
                }
            }
        }
        if (d > 5.0f) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
            func_L01_00441FB8(m, 0x17, -1);
        }
        break;
    }
    case 23:
        if (func_L01_00452EC8(m) != 0) {
            u8 *n;
            pv->i[0x458 / 4] = 0;
            pv->i[0x454 / 4] = 0;
            n = func_L01_00455FB8(m, &pv->b[0x3F0], pv->i[0x36C / 4], &pv->b[0x420]);
            pv->ptr[0x450 / 4] = n;
            *(u128_t *)&s10 = *(u128_t *)(n + 0x10);
            func_L01_00455EC8(m, &s10, &pv->b[0x370]);
            func_L01_00458A70(m, 0.00222222228f, 0.0833333358f, 0.00698131742f, 0.209439531f);
        }
        if (pv->i[0x458 / 4] == 0) {
            func_L01_00455C88(m, &pv->b[0x370], 0, 0);
            func_L01_004574A0(m, &pv->b[0x370], pv->f[0x318 / 4]);
        } else {
            func_L01_004574A0(m, pv->ptr[0x450 / 4] + 0x10, pv->f[0x318 / 4]);
        }
        if (func_00388800(&m->q[1], pv->ptr[0x450 / 4] + 0x10) <= 1.0f) {
            pv->i[0x458 / 4] = 1;
            *(u128_t *)&s10 = pv->q[0x220 / 16];
            pv->ptr[0x450 / 4] = func_L01_004560C8(m, pv->ptr[0x450 / 4], &pv->b[0x420], &pv->b[0x454], &s10);
            if (pv->ptr[0x450 / 4] == 0) {
                func_L01_00441FB8(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 10);
                }
            }
        }
        break;
    case 12:
        if (func_L01_00452EC8(m) != 0) {
            func_L01_00458A70(m, 0.138888896f, 0.0250000022f, 0.00126051565f, 0.104719765f);
            m->f[0x48 / 4] = D_L01_001DD624;
        }
        if (m->b[0x60] & 2) {
            func_L01_00441FB8(m, 0xD, -1);
            if (m->b[0x43] != 0x10) {
                func_003BE4F0(m, 0x10, 0, 4);
            }
        }
        func_L01_00457708(m, func_00388A28(((Obj_353EA0 *)pv->ptr[0x230 / 4])->f[0x10 / 4] - m->f[0x10 / 4],
                                         ((Obj_353EA0 *)pv->ptr[0x230 / 4])->f[0x14 / 4] - m->f[0x14 / 4]));
        break;
    case 13:
        if ((m->b[0x60] & 2) && D_L01_001DD628 < pv->i[0x364 / 4]) {
            func_L01_00441FB8(m, 0xE, -1);
            if (m->b[0x43] != 0x11) {
                func_003BE4F0(m, 0x11, 0, 10);
            }
        }
        if (func_L01_0044AF40(m, 1.0f) != 0 && m->b[0x42] == 0x10) {
            m->f[0x48 / 4] = 0.5f;
            pv->i[0x364 / 4] = pv->i[0x364 / 4] + 1;
            func_003BDA38(pv->ptr[0x360 / 4], 0, &s10);
            if (pv->ptr[0x230 / 4] != D_001A4BE0.ptr[0x25C0 / 4]) {
                vec_sub_ab(&s20, &pv->b[0x220], &s10);
            } else {
                vec_sub_ab(&s20, &D_001A4BE0.b[0xD0], &s10);
                func_00388830(&s20, &s20, D_L01_001DD620);
            }
            func_0039FE80(8, 0, m);
            func_L01_003CBFB8(pv->ptr[0x360 / 4], &s10, &s20, 0, -1, (f32)pv->b[0x44]);
        }
        func_L01_004576E8(m);
        break;
    case 14:
        if (m->b[0x60] & 2) {
            func_L01_00441FB8(m, 0xB, -1);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 10);
            }
        }
        break;
    case 10:
        if (func_L01_00452EC8(m) != 0) {
            func_L01_00458A70(m, 0.00222222228f, 0.0833333358f, 0.00698131742f, 0.209439531f);
        }
        if (func_00388800(&m->q[1], &pv->b[0x220]) < 5.0f) {
            func_L01_00441FB8(m, 0xC, -1);
            if (m->b[0x43] != 0xF) {
                func_003BE4F0(m, 0xF, 0, 10);
            }
        }
        if (func_L01_00458AE0(m, pv->i[0x348 / 4]) != 0) {
            if (func_00388800(&m->q[1], &pv->b[0x220]) < 5.0f) {
                func_L01_00441FB8(m, 0xC, -1);
                if (m->b[0x43] != 0xF) {
                    func_003BE4F0(m, 0xF, 0, 10);
                }
            } else {
                func_L01_00441FB8(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 10);
                }
            }
        }
        break;
    case 16:
        if (func_L01_00452EF0(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 3) {
            f32 t = func_L01_00436500(m);
            if (t > 2.0f && t < 10.0f) {
                func_00388830(&s30, &m->b[0xC0], 0.125f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 2.0f) {
                *(u128_t *)&s30 = m->q[1];
                if (pv->b[0x5F] != 0) {
                    func_L01_00443790(m, 0.75f, 1.0f, 0.75f, 0, 0x10000, 0, 1, 0);
                } else {
                    func_L01_00443790(m, 0.75f, 1.0f, 0.75f, 0, 1, 0, 1, 0);
                }
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 0.5f, 0.09375f, 0.15625f, 0.0625f, &pv->b[0x310]);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                func_L01_00457728(m, &s20);
            } else {
                func_L01_00457708(m, m->f[0xF8 / 4]);
            }
        } else {
            func_L01_00457708(m, m->f[0xF8 / 4]);
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            func_L01_00441FB8(m, 0x12, -1);
            if (m->b[0x43] != 4) {
                func_003BE4F0(m, 4, 0, 0);
            }
        }
        break;
    case 17: {
        f32 t;
        if (func_L01_00452EC8(m) != 0) {
            pv->f[0x314 / 4] = 0.083333336f;
        }
        t = func_L01_00436500(m);
        if (t > 15.0f) {
            pv->f[0x314 / 4] = pv->f[0x314 / 4] - 0.004f;
        }
        if (t < 22.0f) {
            func_00388830(&s30, &m->b[0xC0], pv->f[0x314 / 4]);
            vec_add_ba(&s10, &m->q[1], &s30);
        }
        if (t < 15.0f) {
            func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &pv->b[0x310]);
        }
        if (t < 22.0f) {
            vec_sub_ab(&s20, &s10, &m->q[1]);
            func_L01_00457728(m, &s20);
        } else {
            func_L01_00457708(m, m->f[0xF8 / 4]);
        }
        if (m->b[0x60] & 2) {
            pv->i[0x310 / 4] = 0;
            func_L01_00441FB8(m, 0x13, -1);
            if (m->b[0x43] != 0xB) {
                func_003BE4F0(m, 0xB, 8, 8);
            }
        }
        break;
    }
    case 18: {
        f32 t = func_L01_00436500(m);
        if (t < 7.0f) {
            func_00388830(&s30, &m->b[0xC0], -0.14285715f);
            vec_add_ba(&s10, &m->q[1], &s30);
        }
        if (t < 7.0f) {
            func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.023809524f, 0.17857143f, 0.04761905f, &pv->b[0x310]);
        }
        if (t < 7.0f) {
            vec_sub_ab(&s20, &s10, &m->q[1]);
            func_L01_00457728(m, &s20);
        } else {
            func_L01_00457708(m, m->f[0xF8 / 4]);
        }
        if (func_L01_0044AF40(m, 10.0f) != 0) {
            pv->i[0x310 / 4] = 0;
            func_L01_00441FB8(m, 0x14, -1);
            if (m->b[0x43] != 6) {
                func_003BE4F0(m, 6, 1, 4);
            }
        }
        break;
    }
    case 20:
        if (func_L01_00452EC8(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 6) {
            f32 t = func_L01_00436500(m);
            if (t > 4.0f && t < 18.0f) {
                func_00388830(&s30, &m->b[0xC0], -0.071428575f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 4.0f && t < 12.0f) {
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pv->b[0x310]);
            }
            if (t == 12.0f) {
                pv->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.020833334f, 0.25f, 0.1875f, &pv->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                func_L01_00457728(m, &s20);
            } else {
                func_L01_00457708(m, m->f[0xF8 / 4]);
            }
            if (m->b[0x60] & 2) {
                func_L01_00441FB8(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 6);
                }
            }
        }
        break;
    case 1:
        if (func_L01_00452EC8(m) != 0) {
            pv->f[0x308 / 4] = m->f[0x18 / 4];
        }
        if (m->b[0x42] == 6) {
            f32 t = func_L01_00436500(m);
            if (t > 4.0f && t < 18.0f) {
                func_00388830(&s30, &m->b[0xC0], -0.071428575f);
                vec_add_ba(&s10, &m->q[1], &s30);
            }
            if (t > 4.0f && t < 12.0f) {
                func_003BEC60(&s10.z, pv->f[0x308 / 4] + 0.75f, 0.09375f, 0.1875f, 0.09375f, &pv->b[0x310]);
            }
            if (t == 12.0f) {
                pv->i[0x310 / 4] = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                m->f[0x48 / 4] = 0.5f;
                func_003BEC60(&s10.z, func_003BE7F0(&m->q[1], 0, 0, 0.5f), 0.0625f, 0.625f, 0.5625f, &pv->b[0x310]);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&s20, &s10, &m->q[1]);
                func_L01_00457728(m, &s20);
            } else {
                func_L01_00457708(m, m->f[0xF8 / 4]);
            }
            if (m->b[0x60] & 2) {
                m->f[0x48 / 4] = 1.0f;
                func_L01_00441FB8(m, 0xB, -1);
                if (m->b[0x43] != 0x13) {
                    func_003BE4F0(m, 0x13, 0, 6);
                }
            }
        }
        break;
    case 21:
        func_L01_00457708(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            func_L01_00441FB8(m, 0xB, -1);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 6);
            }
        }
        break;
    case 19:
        if (func_L01_00452EC8(m) != 0) {
            pv->h[0x2F6 / 2] = 0;
        }
        func_L01_00457708(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, 0, 6);
            }
            func_L01_00441FB8(m, 0xB, -1);
        }
        /* falls through */
    case 22:
        if (func_L01_00452EC8(m) != 0) {
            pv->h[0x2F6 / 2] = 0;
        }
        func_L01_00457708(m, m->f[0xF8 / 4]);
        if (m->b[0x60] & 2) {
            if (m->b[0x43] != 0x12) {
                func_003BE4F0(m, 0x12, 0, 4);
            }
            func_L01_00441FB8(m, 8, -1);
        }
        break;
    case 25: {
        Obj_353EA0 *o;
        f32 t;
        if (func_L01_00452EC8(m) != 0) {
            pv->f[0x1B8 / 4] = 2.0f;
            pv->f[0x1BC / 4] = 2.0f;
        }
        if (pv->f[0x358 / 4] < 1.0f) {
            pv->f[0x358 / 4] = pv->f[0x358 / 4] + D_L01_001DD614;
            if (pv->f[0x358 / 4] > 1.0f) {
                pv->f[0x358 / 4] = 1.0f;
            }
            m->f[0x2C / 4] = ((Obj_353EA0 *)m->ptr[0x24 / 4])->f[0x24 / 4] * pv->f[0x358 / 4];
        }
        pv->f[0x120 / 4] = pv->f[0x120 / 4] * D_L01_001DD61C;
        t = pv->f[0x118 / 4];
        pv->i[0x118 / 4] = 0;
        func_00388830(&pv->b[0x110], &pv->b[0x110], pv->f[0x120 / 4]);
        pv->f[0x118 / 4] = t;
        pv->f[0x9C / 4] = 0.00272222236f;
        if (0.0f < t) {
            pv->f[0x9C / 4] = 0.00136111118f;
        }
        if (pv->ptr[0x354 / 4] != 0) {
            ((Obj_353EA0 *)pv->ptr[0x354 / 4])->i[0x98 / 4] = 0;
        }
        if (func_L01_00458F98(m, D_L01_001DD5F4, D_L01_001DD5F8, D_L01_001DD5FC) != 0) {
            m->f[0x48 / 4] = 1.0f;
            func_L01_004576E8(m);
            pv->f[0x9C / 4] = 0.00272222236f;
            pv->f[0x1BC / 4] = 0.75f;
            pv->f[0x1B8 / 4] = 0.2f;
            func_L01_00441FB8(m, 0xB, 3);
            if (m->b[0x43] != 0x13) {
                func_003BE4F0(m, 0x13, func_0037E208(0, 0x14), 0);
            }
        }
        if ((o = (Obj_353EA0 *)pv->ptr[0x354 / 4]) != 0) {
            o->i[0x98 / 4] = ((Obj_353EA0 *)o->ptr[0x24 / 4])->i[0x10 / 4];
        }
        break;
    }
    }
    vec_sub_ab(&s10, &s0, &m->q[1]);
    if (func_00388770(&s10) < pv->f[0x98 / 4] * 0.5f) {
        pv->i[0x3B0 / 4]++;
    }
    func_L01_00355A58(m);
}
/* localdecomp:end func_L01_00353358 */
