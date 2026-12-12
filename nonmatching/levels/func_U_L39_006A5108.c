/* python3 tools/check.py --version us --native nonmatching/levels/func_U_L39_006A5108.c func_L39_006A5108
 * The first five widgets use one layout on NTSC-U. GCC walks xs
 * and ys with one pointer, loading xs at -0x14 from ys. Retail advances
 * two pointers. The missing increment shifts everything after the first
 * loop (201 differences). Explicit pointer increments also changed the
 * counter and prologue. A flat array moved the loop farther away.
 */
#include "common.h"

/* NTSC-U counterpart of func_L39_006A79C0. */
/* localdecomp:start func_L39_006A5108 */
typedef struct S_006A5108_obj S_006A5108_obj;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(S_006A5108_obj *, s32, s32);
    u8 pad20[0x8];
    void (*f28)(S_006A5108_obj *, f32, f32);
    void (*f2C)(S_006A5108_obj *, f32, f32);
    u8 pad30[0x10];
    void (*f40)(S_006A5108_obj *, s32);
    void (*f44)(S_006A5108_obj *, s32, f32, f32);
    void (*f48)(S_006A5108_obj *, s32, s32);
    void (*f4C)(S_006A5108_obj *, s32, s32);
    u8 pad50[0xC];
    void (*f5C)(S_006A5108_obj *, f32);
} S_006A5108_vt;
struct S_006A5108_obj {
    u8 pad0[0x60];
    S_006A5108_vt *vt;
};
typedef struct {
    u8 pad0[0x110];
    S_006A5108_obj *w[0x42];
} S_006A5108;
typedef struct {
    f32 a, b, c, d;
    u32 e;
} S_006A5108_r;
typedef struct {
    s32 a;
    f32 b, c, d, e;
    u32 f;
} S_006A5108_q;
extern S_006A5108_r D_L39_004B0538, D_L39_004B0568, D_L39_004B05C8, D_L39_004B0610, D_L39_004B0640;
extern S_006A5108_q D_L39_004B0580, D_L39_004B0658, D_L39_004B0670;
extern f32 D_L39_004B0550[], D_L39_004B0598[], D_L39_004B05B0[], D_L39_004B05E0[], D_L39_004B0628[];
typedef struct {
    f32 x, y;
    f32 xs[5];
    f32 ys[5];
    f32 dy;
} S_006A5108_t;
extern S_006A5108_t D_L39_004B0688;
extern const S_006A5108_t D_L39_004B06C0;
extern f32 D_L39_004B06F8[];
extern void func_L39_00687B28(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_00687900(void *, s32, s32, f32, f32, f32, f32, u32);

void func_L39_006A5108(void *a0)
{
    S_006A5108 *p = a0;
    s32 i, j;
    f32 y;

    func_L39_00687B28(p, 0, D_L39_004B0538.a, D_L39_004B0538.b, D_L39_004B0538.c, D_L39_004B0538.d, D_L39_004B0538.e);
    p->w[0]->vt->f28(p->w[0], D_L39_004B0550[0], D_L39_004B0550[1]);
    p->w[0]->vt->f2C(p->w[0], D_L39_004B0550[2], D_L39_004B0550[3]);
    p->w[0]->vt->f4C(p->w[0], 0x40, 1);
    p->w[0]->vt->f48(p->w[0], 3, 3);
    p->w[0]->vt->f1C(p->w[0], 1, 0);
    func_L39_00687B28(p, 1, D_L39_004B0568.a, D_L39_004B0568.b, D_L39_004B0568.c, D_L39_004B0568.d, D_L39_004B0568.e);
    func_L39_00687900(p, 0, D_L39_004B0580.a, D_L39_004B0580.b, D_L39_004B0580.c, D_L39_004B0580.d, D_L39_004B0580.e, D_L39_004B0580.f);
    p->w[1]->vt->f28(p->w[1], D_L39_004B0598[0], D_L39_004B0598[1]);
    p->w[1]->vt->f2C(p->w[1], D_L39_004B0598[2], D_L39_004B0598[3]);
    p->w[1]->vt->f40(p->w[1], 1);
    p->w[1]->vt->f4C(p->w[1], 0x40, 1);
    p->w[1]->vt->f48(p->w[1], 3, 3);
    p->w[1]->vt->f1C(p->w[1], 1, 0);
    p->w[1]->vt->f44(p->w[1], 1, D_L39_004B0598[2], 0.0f);
    p->w[2]->vt->f28(p->w[2], D_L39_004B05B0[0], D_L39_004B05B0[1]);
    p->w[2]->vt->f2C(p->w[2], D_L39_004B05B0[2], D_L39_004B05B0[3]);
    p->w[2]->vt->f40(p->w[2], 1);
    p->w[2]->vt->f4C(p->w[2], 0x40, 1);
    p->w[2]->vt->f48(p->w[2], 3, 3);
    p->w[2]->vt->f1C(p->w[2], 1, 0);
    func_L39_00687B28(p, 2, D_L39_004B05C8.a, D_L39_004B05C8.b, D_L39_004B05C8.c, D_L39_004B05C8.d, D_L39_004B05C8.e);
    p->w[3]->vt->f28(p->w[3], D_L39_004B05E0[0], D_L39_004B05E0[1]);
    p->w[3]->vt->f2C(p->w[3], D_L39_004B05E0[2], D_L39_004B05E0[3]);
    p->w[3]->vt->f4C(p->w[3], 0x40, 1);
    func_L39_00687B28(p, 3, D_L39_004B0610.a, D_L39_004B0610.b, D_L39_004B0610.c, D_L39_004B0610.d, D_L39_004B0610.e);
    p->w[4]->vt->f28(p->w[4], D_L39_004B0628[0], D_L39_004B0628[1]);
    p->w[4]->vt->f2C(p->w[4], D_L39_004B0628[2], D_L39_004B0628[3]);
    p->w[4]->vt->f1C(p->w[4], 1, 0);
    func_L39_00687B28(p, 4, D_L39_004B0640.a, D_L39_004B0640.b, D_L39_004B0640.c, D_L39_004B0640.d, D_L39_004B0640.e);
    func_L39_00687900(p, 1, D_L39_004B0658.a, D_L39_004B0658.b, D_L39_004B0658.c, D_L39_004B0658.d, D_L39_004B0658.e, D_L39_004B0658.f);
    func_L39_00687900(p, 2, D_L39_004B0670.a, D_L39_004B0670.b, D_L39_004B0670.c, D_L39_004B0670.d, D_L39_004B0670.e, D_L39_004B0670.f);

    for (i = 0; i < 5; i++) {
        p->w[0x15 + i]->vt->f28(p->w[0x15 + i], D_L39_004B0688.xs[i], D_L39_004B0688.x);
        p->w[0x15 + i]->vt->f2C(p->w[0x15 + i], D_L39_004B0688.ys[i], D_L39_004B0688.y);
        p->w[0x15 + i]->vt->f40(p->w[0x15 + i], 1);
        p->w[0x15 + i]->vt->f4C(p->w[0x15 + i], 0x40, 1);
        p->w[0x15 + i]->vt->f48(p->w[0x15 + i], 1, 3);
        p->w[0x15 + i]->vt->f1C(p->w[0x15 + i], 1, 0);
    }

    y = D_L39_004B06F8[1];
    for (i = 0; i < 8; i++) {
        p->w[5 + i]->vt->f28(p->w[5 + i], D_L39_004B06F8[0], y);
        p->w[5 + i]->vt->f2C(p->w[5 + i], D_L39_004B06F8[2], D_L39_004B06F8[3]);
        p->w[5 + i]->vt->f1C(p->w[5 + i], 0, 0);
        p->w[13 + i]->vt->f28(p->w[13 + i], D_L39_004B06F8[0], y);
        p->w[13 + i]->vt->f2C(p->w[13 + i], D_L39_004B06F8[2] * 0.7f, D_L39_004B06F8[3] * 0.7f);
        p->w[13 + i]->vt->f1C(p->w[13 + i], 0, 0);
        y += D_L39_004B06F8[5];
    }

    for (j = 0; j < 8; j++) {
        for (i = 0; i < 5; i++) {
            if (i == 0) {
                p->w[0x1A + j * 5]->vt->f5C(p->w[0x1A + j * 5], 0.2f);
                p->w[0x1A + j * 5]->vt->f44(p->w[0x1A + j * 5], 1, 0.2f, 0.0f);
            }
            p->w[0x1A + j * 5 + i]->vt->f28(p->w[0x1A + j * 5 + i], D_L39_004B06C0.xs[i], D_L39_004B06C0.x + D_L39_004B06C0.dy * (f32)j);
            p->w[0x1A + j * 5 + i]->vt->f2C(p->w[0x1A + j * 5 + i], D_L39_004B06C0.ys[i], D_L39_004B06C0.y);
            p->w[0x1A + j * 5 + i]->vt->f40(p->w[0x1A + j * 5 + i], 1);
            p->w[0x1A + j * 5 + i]->vt->f4C(p->w[0x1A + j * 5 + i], 0x40, 1);
            p->w[0x1A + j * 5 + i]->vt->f48(p->w[0x1A + j * 5 + i], 1, 3);
            p->w[0x1A + j * 5 + i]->vt->f1C(p->w[0x1A + j * 5 + i], 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A5108 */
