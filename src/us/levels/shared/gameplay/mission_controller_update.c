/* NTSC-U counterpart of func_L01_003241A0 (src/levels/shared/L01_003241A0.c). */
#include "common.h"

/* localdecomp:start func_L01_00323C98 */
#include "vu0.h"

typedef struct { u8 p0[0x68]; s32 *p68; } Moby_3241A0;
typedef struct {
    u8 p0[8];
    Moby_3241A0 *f8;
    u8 pC[4];
    s32 f10;
    s32 f14;
    s32 f18;
    u8 p1C[0x28 - 0x1C];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 p34[8];
    s32 f3C;
    s32 f40;
    s32 f44;
    u8 p48[0x54 - 0x48];
    s32 f54;
    u8 p58[0x64 - 0x58];
    s32 f64;
    s32 f68;
} Vars_3241A0;
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *, void *);
    void (*f8)(void *, void *);
    void (*fC)(void *, void *);
    void (*f10)(void *, s32);
    u8 p14[0x30 - 0x14];
    void (*f30)(void *);
    s32 (*f34)(void *);
    void (*f38)(void *, void *, f32);
    u8 p3C[0x50 - 0x3C];
    s32 (*f50)(void);
    s32 (*f54)(void *);
    void (*f58)(void *);
} Iface_3241A0;
typedef struct {
    u8 p0[0x20];
    s32 (*f20)(void);
} Iface2_3241A0;

extern s32 D_001D545C;
extern u8 D_001426E0[];
extern u8 D_001BBC40[];
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 *D_L01_001E009C;
extern u8 *D_L01_001E0180;
extern f32 D_L01_001DF9D0 __attribute__((section(".sdata")));
extern s32 D_L01_001DFBC0_00323C98;
extern s32 D_L01_001D6694;
extern s32 D_L01_001D668C;
extern s32 D_L01_001D6690;
extern u8 D_L01_001DFF00_00323C98[8];
extern s32 D_L01_002D1630[];

void func_L01_00323C98(u8 *m) {
    extern void func_L01_00324950(u8 *, u8 *);
    extern s32 func_L01_00438488(s32, s32, s32);
    extern Iface2_3241A0 *func_L01_00438468(s32, s32);
    extern void func_L01_00326270(void);
    extern s32 func_L01_004B6C68(void);
    extern void func_L01_004AD4A0(void);
    extern void func_L01_004F12C0(void *, void *, s32, s32);
    extern s32 func_L01_00329048(void *, void *, s32);
    extern void func_L01_00441FB8(void *, s32, s32);
    extern s32 func_L01_00326340(void *, void *);
    extern s32 func_L01_00326398(void *, void *);
    extern s32 func_L01_00328B90(void *);
    extern s32 func_L01_00328BE0(void *);
    extern void func_L01_00327178(s32, s32);
    extern void func_L01_00327228(s32);
    extern s32 func_L01_00452F60(void *);
    extern s32 func_0037E0F0(void *, s32, s32);
    extern s32 func_L01_00452EC8(void *);
    extern s32 func_L01_004FC518_00323C98(s32, s32);
    extern void func_L01_00456808(void);
    extern void func_00388398(s32 *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_003E9588(s32, void *, void *, s32, s32, s32);
    extern void func_0039FF28(s32, s32, s32);
    extern void func_0039BEC0(s32, s32, s32, s32, s32);
    extern void func_L01_003E94A0(s32, void *);
    extern void func_L01_003E9730(s32, s32);
    extern void func_L01_00325A60(void *, void *, void *);
    extern void func_L01_00327D80(void *, void *);
    extern s32 func_L01_003B1120(s32);
    extern void func_L01_00325CE8(void *, void *, void *, void *);
    extern void func_L01_003255D8(void *, void *);
    extern void func_L01_00327F58(void *, void *);
    extern void func_L01_00325F68(void *, void *);
    extern void func_L01_003260C8(void *, void *);
    extern void func_L01_003290D8(void *, void *);
    extern s32 func_L01_0050DAC0(void);
    extern void func_L01_00402768(void *, void *);
    extern void func_L01_00329328(void);
    Vars_3241A0 *v = *(Vars_3241A0 **)(m + 0x68);
    u8 *obj;
    Iface_3241A0 *vt;
    vu0_v4 a, b, pos, c;
    s32 idx;

    if (m[0x20] == 0) {
        func_L01_00324950(m, (u8 *)v);
        return;
    }
    idx = v->f14;
    if (idx != -1) {
        obj = D_L01_001E009C + (idx << 8);
        vt = (Iface_3241A0 *)func_L01_00438488(0x1ADD, 0, 0x68);
    } else {
        obj = 0;
        vt = 0;
    }
    switch (m[0x20]) {
    case 1: {
        f32 s;
        s32 f;
        if (D_001D545C == 12 && D_001426E0[0xCF] == 0) {
            u8 hi = 0x64;
            u8 lo = 0x60;
            D_001426E0[0x71] = lo;
            D_001426E0[0x72] = hi;
            func_L01_00326270();
        }
        if ((D_001426E0[0x71] != 0 || D_001426E0[0x72] != 0) && func_L01_004B6C68() == 0) {
            s32 t = (D_001426E0[0x71] << 8) + D_001426E0[0x72];
            s32 k = (t >> 11) & 0x1F;
            s = 2.0f;
            D_L01_001DF9D0 = s;
            if (D_L01_001DFBC0_00323C98 < 3) {
                if (k == D_001D545C) {
                    func_L01_004AD4A0();
                    break;
                }
                D_001426E0[0x71] = 0;
                D_001426E0[0x72] = 0;
            } else {
                if (k == D_001D545C) {
                    t &= 0x7FF;
                    if (t == 0x7FF) {
                        u8 *p;
                        func_L01_004AD4A0();
                        p = D_L01_001E0180 + (v->f28 << 7);
                        func_L01_004F12C0(p + 0x30, p + 0x70, 0x74, 1);
                    } else if (func_L01_00329048(m, v, t) != 0) {
                        if (obj != 0) v->f54 = 1;
                        func_L01_00441FB8(m, 6, -1);
                        D_L01_001DF9D0 = s;
                    }
                }
                D_001426E0[0x71] = 0;
                D_001426E0[0x72] = 0;
                if (m[0x20] != 1) {
                    func_L01_00326270();
                    break;
                }
            }
        }
        if (func_L01_00326340(m, v) != 0) {
            func_L01_00326270();
            if ((D_001426E0[0xE5] != 0 || D_001426E0[0xE6] != 0) && func_L01_00326398(m, v) != 0) break;
            f = 1;
            if (v->f40 != 0 && v->f8 != 0) {
                if (func_L01_00328B90(v->f8) != 0) {
                    if (func_L01_00328BE0(v->f8) != 0) f = 0;
                }
                if (f != 0) D_L01_001DF9D0 = 2.0f;
            }
            if (f != 0) {
                if (obj != 0) {
                    if (v->f40 != 0) {
                        s32 r = vt->f50();
                        if (r == v->f18) {
                            func_L01_00327178(r, 0);
                            func_L01_00327228(0);
                        }
                    } else if (vt->f50() >= 0 && vt->f54(obj) == 0) {
                        s32 r = vt->f50();
                        func_L01_00327178(r, 0);
                        func_L01_00327228(0);
                        if (vt->f50() != v->f18) vt->f58(obj);
                    } else {
                        Iface2_3241A0 *o2 = func_L01_00438468(0x19E1, 0x6C);
                        if (o2->f20() != v->f18) {
                            func_L01_00327178(v->f18, 0);
                            func_L01_00327228(0);
                        }
                    }
                }
                v->f54 = 1;
                func_L01_00441FB8(m, 3, -1);
                break;
            }
        }
        if (v->f54 == 0 && ((obj != 0 && func_L01_00452F60(obj) != 0) || (v->f10 != -1 && func_0037E0F0(D_001A4C60, v->f10, 0) != 0))) {
            if (obj != 0) v->f54 = 1;
            func_L01_00326270();
            func_L01_00441FB8(m, 2, -1);
        } else {
            if (obj != 0) {
                if (func_L01_00452F60(obj) == 0) v->f54 = 0;
            }
            break;
        }
    }
    case 2:
        if (func_L01_00452EC8(m) != 0) {
            v->f3C = 30;
            func_L01_004FC518_00323C98(0x74, 1);
            func_L01_00456808();
        }
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) == 0) {
            D_L01_001DF9D0 = (1.0f - (f32)v->f3C / 30.0f) * 1.1f;
            break;
        }
        D_L01_001DF9D0 = 2.0f;
        func_L01_00441FB8(m, 3, -1);
    case 3: {
        f32 s;
        if (v->f40 != 0) {
            func_L01_003290D8(m, v);
            func_L01_00441FB8(m, 6, -1);
            D_L01_001DF9D0 = 2.0f;
            break;
        }
        if (obj != 0 && v->f2C == -1) {
            vt->f4(obj, &b);
            vt->f8(obj, &c);
            vt->fC(obj, &a);
            s = 5.0f;
        } else {
            u8 *p = D_L01_001E0180 + (v->f2C << 7);
            s = 5.0f;
            *(vu0_q *)&c = *(vu0_q *)(p + 0x70);
            *(vu0_q *)&b = *(vu0_q *)(p + 0);
            *(vu0_q *)&a = *(vu0_q *)(p + 0x30);
            if (obj != 0) s = 1.13f;
        }
        if (func_L01_00452EC8(m) != 0) {
            if (v->f40 == 0) {
                if (obj != 0 && v->f2C == -1) {
                    vt->f0(obj);
                } else {
                    u8 *p = D_L01_001E0180 + (v->f28 << 7);
                    if (obj != 0) func_L01_004F12C0(p + 0x30, p + 0x70, 0x31, 1);
                    else func_L01_004F12C0(p + 0x30, p + 0x70, 0x74, 1);
                }
                func_00388830(&pos, &b, -s);
                vec_add_ab(&pos, &pos, &a);
                func_L01_003E9588(0, &pos, &c, 1, 0, 0);
                func_0039FF28(0x12, 0, 0);
            }
            v->f3C = 30;
        }
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            D_L01_001DF9D0 = 0;
            if (D_L01_002D1630[0] != 0xF) func_L01_00441FB8(m, 4, -1);
            qzero(&pos);
        } else {
            f32 t = (f32)v->f3C / 30.0f * 1.1f;
            D_L01_001DF9D0 = t;
            if (1.0f < t) D_L01_001DF9D0 = 1.0f;
            func_00388830(&pos, &b, -s * D_L01_001DF9D0 * D_L01_001DF9D0);
        }
        vec_add_ab(&pos, &pos, &a);
        func_L01_003E94A0(0, &pos);
        break;
    }
    case 4:
        if (func_L01_00452EC8(m) != 0) {
            if (v->f8 == 0) func_L01_003290D8(m, v);
            v->f3C = 0;
            v->f44 = 6;
            func_0039BEC0(3, 1, 0xE, 0, 0);
        }
        if (v->f8 == 0) func_L01_003290D8(m, v);
        v->f3C = 0;
        v->f44 = 6;
        if (D_L01_001D6694 == 5) break;
        if (D_L01_001D668C == 5) break;
        if (D_L01_001D6690 == 5) break;
        func_0039BEC0(3, 1, 0xE, 0, 0);
        break;
    case 5: {
        f32 s;
        if (obj != 0 && v->f2C == -1) {
            vt->f4(obj, &b);
            vt->f8(obj, &c);
            vt->fC(obj, &a);
            s = 5.0f;
        } else {
            u8 *p = D_L01_001E0180 + (v->f2C << 7);
            s = 5.0f;
            *(vu0_q *)&c = *(vu0_q *)(p + 0x70);
            *(vu0_q *)&b = *(vu0_q *)(p + 0);
            *(vu0_q *)&a = *(vu0_q *)(p + 0x30);
            if (obj != 0) s = 1.13f;
        }
        s *= 0.6666667f;
        if (func_L01_00452EC8(m) != 0) {
            if (obj != 0 && func_L01_00452F60(obj) != 0) vt->f30(obj);
            v->f3C = 20;
        }
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            D_L01_001DF9D0 = 2.0f;
            func_L01_00441FB8(m, 6, -1);
            break;
        } else {
            f32 t = (1.0f - (f32)v->f3C / 20.0f) * 1.1f;
            D_L01_001DF9D0 = t;
            if (1.0f < t) D_L01_001DF9D0 = 1.0f;
            func_00388830(&pos, &b, -s * D_L01_001DF9D0 * D_L01_001DF9D0);
        }
        vec_add_ab(&pos, &pos, &a);
        func_L01_003E94A0(0, &pos);
        break;
    }
    case 6:
        if (func_L01_00452EC8(m) != 0) {
            s32 a1 = v->f64;
            if (a1 != 0 && v->f68 != -1 && a1 != *v->f8->p68) {
                D_001BBC40[v->f68 + (D_001D545C << 4)] &= 0x7F;
                D_L01_001DFF00_00323C98[v->f68] &= 0x7F;
            }
        }
        func_L01_003E9730(0, 2);
        func_L01_00325A60(m, v, v->f8);
        func_L01_00327D80(m, v);
        func_L01_00441FB8(m, 7, -1);
        break;
    case 7:
        if (func_L01_003B1120(v->f30) != 0) {
            func_L01_00325CE8(m, v, obj, vt);
            break;
        }
        func_L01_003255D8(m, v);
        func_L01_00327F58(m, v);
        if (obj == 0 || vt->f34(obj) == 0) func_L01_00325F68(m, v);
        func_L01_003260C8(m, v);
        break;
    case 8:
        if (func_L01_00452EC8(m) != 0) v->f3C = 20;
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            D_L01_001DF9D0 = 2.0f;
            func_L01_00441FB8(m, 9, -1);
            break;
        }
        D_L01_001DF9D0 = (1.0f - (f32)v->f3C / 20.0f) * 1.1f;
        break;
    case 9:
        if (func_L01_00452EC8(m) != 0) {
            if (obj != 0) {
                vt->f10(obj, 0);
                vt->f38(obj, D_001A4BE0, -100.0f);
            }
            v->f3C = 30;
        }
        if (func_L01_0050DAC0() == 0) vt->f38(obj, 0, -100.0f);
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            D_L01_001DF9D0 = 0;
            func_L01_00441FB8(m, 10, -1);
            break;
        }
        D_L01_001DF9D0 = (f32)v->f3C / 30.0f * 1.1f;
        break;
    case 10:
        if (func_L01_00452EC8(m) != 0) v->f3C = 10;
        if (func_L01_0050DAC0() == 0) vt->f38(obj, 0, -100.0f);
        if (((s32 (*)(s32 *))func_00388398)(&v->f3C) != 0) {
            vt->f38(obj, D_001A4BE0, -8.0f);
            func_L01_00441FB8(m, 1, -1);
        }
        break;
    case 11:
        if (func_L01_00452EC8(m) != 0) v->f3C = 0;
        if (func_L01_004B6C68() != 0) goto clr;
        v->f3C++;
        if (v->f3C >= 2) {
            func_L01_00441FB8(m, 1, -1);
        } else {
            D_L01_001DF9D0 = 2.0f;
        }
        break;
    default:
        break;
    clr:
        v->f3C = 0;
        break;
    }
    func_L01_00402768(func_L01_00329328, m);
}
/* localdecomp:end func_L01_00323C98 */
