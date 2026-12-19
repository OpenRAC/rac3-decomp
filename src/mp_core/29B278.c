#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

extern s32 D_241DBC;
__asm__(".extern D_241DBC, 16");
extern void func_00280280(f32 *, void *, f32);

/* localdecomp:start func_0029B278 */
void func_0029B278(void *a, f32 *v, s32 b) {
    if (D_241DBC == 0) {
        __asm__ __volatile__(
            "vmr32.xyzw $vf1, $vf0\n\t"
            "sqc2 $vf1, 0(%0)"
            : : "r"(v) : "memory");
    }
    if (b == 0) {
        func_00280280(v, v, -1.0f);
    }
}
/* localdecomp:end func_0029B278 */
LINKER_REMNANT("asm/mp_core/remnants", func_0029B2C0);
/* localdecomp:start func_0029B3A0 */
#include "vu0.h"
extern f32 func_0029B250(void *, void *, s32);
typedef struct {
    u8 p0[7]; u8 f7; u8 p8[9]; u8 f11; u8 f12; u8 p13; u8 f14; u8 p15; u8 f16; u8 f17; u8 p18[4];
    f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34; u16 f38; u8 p3A[0x12];
    f32 f4C; f32 f50; f32 f54; u8 p58[8]; f32 f60; f32 f64; u8 p68[4]; s8 f6C; s8 f6D; s8 f6E; s8 f6F;
    u8 p70[2]; s8 f72; s8 f73; u8 p74[2]; u8 f76; u8 p77; u8 f78; u8 f79; u8 f7A; u8 p7B[5];
    f32 f80; f32 f84; f32 f88; u8 p8C[4]; f32 f90; f32 f94;
} E_3C0188;
typedef struct { u8 p0[0x1C]; f32 *f1C; } T_3C0188;
typedef struct {
    u8 p0[0x34]; u16 f34; u8 p36[0xE]; f32 f44; u8 p48[4]; f32 f4C; u8 p50[0x18]; T_3C0188 *f68; u8 p6C[0x2C]; s32 f98;
} O_3C0188;
extern s32 D_00241DBC_0029B3A0;
extern void func_0029AFD0(void *, void *);
extern f32 func_002802B0(void *, void *);
extern s32 func_0029C028(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_00280320(f32 *);
extern s32 func_0029BD28();
extern void func_0029BF88();
extern f32 func_002804C8(f32, f32);
extern void func_00280400(void);
typedef struct { f32 x, y, z, w; } V4_3C0188;
typedef int Q_3C0188 __attribute__((mode(TI)));
extern void func_0029A8B8(void *, s32, s32, s32);
extern f32 func_00280980(f32, f32);
extern void func_0029ACA0(void *, void *);
extern void func_002803B0(void *, void *, f32);
extern f32 func_002802F0(void *);
extern void func_00280280(f32 *, void *, f32);
extern void func_0029B278(void *, f32 *, s32);



s32 func_0029B3A0(O_3C0188 *obj, E_3C0188 *e, f32 *v, s32 mode, s32 idx) {
    u8 cc[2];
    f32 m30[4] __attribute__((aligned(16)));
    f32 m40[4] __attribute__((aligned(16)));
    f32 m50[4] __attribute__((aligned(16)));
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 k;
    s32 ok;
    f32 *t;

    t = obj->f68->f1C;
    if (idx != -1) {
        k = idx;
    }
    c = e->f24;
    d = e->f28;
    a = e->f1C;
    b = e->f20;
    g = e->f2C;
    if (t != 0) {
        e->f30 = *t;
        e->f34 = *t;
    }
    e->f14 = 0;
    ok = 1;
    switch (mode) {
    case 1:
    default:
        ok = 0;
        e->f7 = 0xFF;
        break;
    case 2:
        e->f7 = 0xFF;
        if (idx != -1) {
            func_0029BF88(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->f78);
            func_0029A8B8(obj, idx, e->f78, 2);
            obj->f44 = obj->f4C;
        } else if (func_0029BD28((void *)obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f78)) {
            func_0029A8B8(obj, k, e->f78, 2);
            obj->f44 = obj->f4C;
        } else if (!func_0029BD28((void *)obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f78)) {
            if (e->f11 != 0xFF) {
                a *= 0.5f;
                b *= 0.5f;
                ee = e->f6C;
                f = e->f6D;
                func_0029A8B8(obj, e->f11, e->f78, 2);
                obj->f44 = obj->f4C;
            } else {
                ok = 0;
            }
        }
        break;
    case 3:
        e->f7 = 0xFF;
        if (idx != -1) {
            func_0029BF88(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->f79);
            func_0029A8B8(obj, idx, e->f79, 2);
            obj->f44 = obj->f4C;
        } else if (func_0029BD28((void *)obj, 1, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f79)) {
            func_0029A8B8(obj, k, e->f79, 2);
            obj->f44 = obj->f4C;
        } else if (func_0029BD28((void *)obj, 0, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f79)) {
            func_0029A8B8(obj, k, e->f79, 2);
            obj->f44 = obj->f4C;
        } else if (e->f12 != 0xFF) {
            a *= 0.75f;
            b *= 0.75f;
            ee = e->f6E;
            f = e->f6F;
            func_0029A8B8(obj, e->f12, e->f79, 2);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        break;
    case 6:
        e->f7 = 0xFF;
        if (idx != -1) {
            func_0029BF88(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[0]);
            func_0029A8B8(obj, k, 0, 2);
            obj->f44 = obj->f4C;
        } else if (func_0029BD28((void *)obj, 5, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[0])) {
            func_0029A8B8(obj, k, 0, 2);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        break;
    case 4:
        e->f7 = 0xFF;
        e->f38 |= 1;
        obj->f98 = 0;
        obj->f34 &= 0xEFFF;
        if (idx != -1) {
            func_0029BF88(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &e->f7A);
            func_0029A8B8(obj, k, e->f7A, 2);
            obj->f44 = obj->f4C;
        } else if (func_0029BD28((void *)obj, 3, &k, &a, &b, &c, &d, &ee, &f, &g, &e->f7A)) {
            func_0029A8B8(obj, k, e->f7A, 2);
            obj->f44 = obj->f4C;
        } else if (e->f16 != 0xFF) {
            ee = e->f72;
            f = e->f73;
            func_0029A8B8(obj, e->f16, e->f7A, 2);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        break;
    case 5:
        e->f7 = 0xFF;
        e->f38 |= 2;
        obj->f98 = 0;
        obj->f34 &= 0xEFFF;
        if (idx != -1) {
            func_0029BF88(obj, idx, &a, &b, &c, &d, &ee, &f, &g, &cc[1]);
            func_0029A8B8(obj, k, 0, 2);
            obj->f44 = obj->f4C;
        } else if (func_0029BD28((void *)obj, 4, &k, &a, &b, &c, &d, &ee, &f, &g, &cc[1])) {
            func_0029A8B8(obj, k, 0, 2);
            obj->f44 = obj->f4C;
        } else if (e->f17 != 0xFF) {
            a *= 1.5f;
            b *= 1.5f;
            ee = e->f72;
            f = e->f73;
            func_0029A8B8(obj, e->f17, 0, 2);
            obj->f44 = obj->f4C;
        } else {
            ok = 0;
        }
        e->f90 = 0.125663713f;
        e->f94 = 0.50265485f;
        break;
    }
    func_0029ACA0(obj, e);
    if (ok) {
        if (mode != 1) {
            if (D_00241DBC_0029B3A0 != 0) {
                f32 s = func_0029B250(obj, v, 0);
                if (s < 1.0f) s = 1.0f;
                func_0029B278((u8 *)obj + 0x10, m30, 0);
                func_002803B0(m50, v, -1.0f);
                func_0029AFD0(m50, &e->f64);
                {
                    f32 t = func_002802B0(m30, v);
                    func_002803B0(m40, m30, t);
                }
                vec_sub_ab(v, v, m40);
                if (func_002802F0(v) < 1.0f) {
                    func_002803B0(v, v, 1.0f);
                }
                func_00280280(&e->f80, v, a);
                func_002803B0(m40, m30, -b * s);
                vec_add_ab(&e->f80, &e->f80, m40);
            } else {
                func_0029C028(obj, v, v, 5.0f, 0.7853982f, 4.0f);
                if (func_00280320(v) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))func_00280400)(v, v, 1.0f);
                }
                if (v[2] < 1.0f) {
                    v[2] = 1.0f;
                }
                e->f80 = v[0] * a;
                e->f84 = v[1] * a;
                e->f88 = v[2] * b;
                e->f64 = func_00280980(func_002804C8(v[0], v[1]), 3.1415901f);
            }
            if (e->f76 != 0 && mode < 4) {
                e->f4C = 0.0f;
                e->f50 = 0.0f;
                e->f54 = -1.0f;
                e->f60 = -1.0f;
            } else {
                e->f54 = ee;
                e->f60 = f;
                e->f4C = c;
                e->f50 = d;
                e->f2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0029B3A0 */
