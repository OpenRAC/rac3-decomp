/* NTSC-U counterpart of func_L01_00472758 (src/levels/shared/L01_00470E48.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct {
    f32 unk00;
    f32 unk04;
    s32 unk08;
    f32 unk0C;
    f32 unk10;
    s32 unk14;
} S_467288_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_467288_Sub sub;
} S_467288;
typedef int s128_467510 __attribute__((mode(TI)));
typedef struct {
    s128_467510 q0;
    f32 f10;
    f32 f14;
    int f18;
} P_467510;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    f32 pos[3];
    s32 unk0C;
    f32 off[3];
    s32 unk1C;
} S_468DC0_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_468DC0_Sub sub;
} S_468DC0;
typedef int u128_469BA0 __attribute__((mode(TI)));
typedef struct {
    f32 f0;
    f32 f4;
    s32 x8;
    f32 fC;
    f32 f10;
} Q_469BA0;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_469BA0 v10;
    Q_469BA0 q;
} P_469BA0;
typedef struct {
    f32 v[3];
    s32 x0C;
    f32 x10;
    f32 x14;
    s16 x18;
    s16 x1A;
    s16 x1C;
} S_469D90_Q;
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    s32 x4;
    u8 x8;
    u8 x9;
    s16 xA;
    f32 xC;
    s128 x10;
    S_469D90_Q q;
} S_469D90;
typedef struct {
    f32 *p;
    f32 radius;
    f32 angle;
    f32 speed;
    f32 rise;
    u8 step;
} Orbit_0046E408;
typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad9[3];
    f32 f12;
    f32 f16;
    f32 pad20;
    f32 f24;
    f32 pad28;
    Orbit_0046E408 o;
} Obj_0046E408;

/* declared by func_L01_00470A28 in L01_00470A28.c, which this file was cut from */
extern f32 fe_func_003824E0(f32, f32), fe_func_0038CEA8(void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_00465738(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L01_004C6EC8_0046F008(void *, void *);
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);

typedef struct {
    f32 f0;
    f32 f4;
    s16 h8;
    u8 bA;
    u8 bB;
    f32 v[3];
    f32 f18;
    u8 pad1C[2];
    s16 h1E;
} S_00470E48;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    S_00470E48 s;
} P_00470E48;
extern s32 fe_func_0038CAD0(void *);
extern int func_003883C8(short *);
extern void func_L01_004C6EC8_0046F008(void *, void *);
extern void func_003C7CE0(Obj *);
typedef struct {
    Vec4 vel;
    f32 f10;
    f32 f14;
    u8 b18;
} Q_004710F8;
typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Q_004710F8 q;
} T_004710F8;
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
#include "vu0.h"
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    s32 i10;
    u8 pad14[8];
    f32 f1C;
} Q_004712E0;
typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Q_004712E0 q;
} T_004712E0;
extern f32 D_L01_001D7F84;
extern void func_003886E8(void *, void *, f32);
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
#include "vu0.h"
typedef int ge_q __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
    u8 pad16[6];
    void (*fn)(void);
} GeSub;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    ge_q q10;
    GeSub sub;
} GeSpr;
extern u8 *D_L01_0022121C[];
extern GeSpr *func_L01_004618E0(s32);
extern s32 fe_func_00382468(s32);
extern void func_L01_00471530();
#include "vu0.h"
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
} Q_00471530;
typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Q_00471530 q;
} T_00471530;
extern s32 D_L01_001D673C_00471530;
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
extern void func_L01_004CAB30_00471530(void *, void *);
extern void func_L01_004C7D98_00471530(void *, void *);
extern void fe_func_0038CF68(void *, void *, f32);
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
} Q_00471670;
typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Q_00471670 q;
} T_00471670;
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s16 h14;
    s16 h16;
    f32 f18;
    f32 f1C;
} Q_00471748;
typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Q_00471748 q;
} T_00471748;
typedef struct {
    u8 pad0[0x80];
    Vec4 pos;
    u8 pad90[0x170 - 0x90];
    f32 f170;
} H_00471748;
extern H_00471748 D_001A4BE0;
extern s32 D_L01_001DFB40_00471748;
extern vu0_v4 D_L01_001E2880;
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
extern void func_L01_004C6EC8_0046F008(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CF00(void *, void *);
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D0B0(f32);
extern int func_003883C8(short *);
extern u8 *D_L35_0021F3E8[];
extern f32 D_L35_001D7DB4;
extern void func_003C7CE0(Obj *);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern u8 *func_L01_004618E0_00471BF0(s32);
extern u8 *D_L01_00221230_00471BF0[];
extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_00382538(void);
extern f32 fe_func_003C3D30(void *, s32, s32, f32);
typedef struct {
    f32 v0, v4, f8, fC, f10;
    s16 h14;
    u8 b16;
    u8 pad17;
    f32 f18;
    f32 f1C;
} S_00471D88;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    S_00471D88 s;
} P_00471D88;
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D0B0(f32);
extern void func_003886E8(void *, void *, f32);
extern void fe_func_0038CF68(void *, void *, f32);
extern int func_003883C8(short *);
extern s32 fe_func_003D3CB0(void *, void *, s32, s32, s32);
extern f32 fe_func_003C3D30(void *, s32, s32, f32);
extern void func_003C7CE0(Obj *);
extern vu0_v4 D_L01_001E2880;
extern s32 D_L01_001DFB40;
extern void func_003C7CE0(Obj *);
extern s32 func_003883C8(s16 *);
typedef struct {
    vu0_v4 vel;
    s32 w10;
    s32 w14;
} Sub_471FB0;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 h0A;
    u8 pad0C[4];
    vu0_v4 pos;
    Sub_471FB0 s20;
} Obj_471FB0;
extern f32 D_L01_001E29C8[];
extern s32 D_L01_001E02B4;
extern s32 D_L01_001E02B4_00471FB0;
extern f32 D_L01_001E02C0;
extern s32 D_L01_001DFB40;
extern vu0_v4 D_L01_001E29F0;
extern void func_L01_004C6EC8_0046F008(void *, void *);
extern f32 fe_func_0038D0B0(f32);
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
} Q_00472158;
typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    Q_00472158 q;
} T_00472158;
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
extern void func_L01_004C6EC8_0046F008(void *, void *);
#include "vu0.h"
extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern u8 *D_L01_00221240[];
typedef struct {
    f32 f0, f4, f8;
    s32 wC;
    u8 b10, b11, b12, b13;
    f32 f14, f18, f1C;
} Q_472238;
typedef struct {
    u8 b0, b1, b2, b3;
    u32 w4;
    u8 b8, b9;
    s16 hA;
    u32 wC;
    vu0_v4 v10;
    Q_472238 q;
} P_472238;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4723B0;
extern void func_L01_004C6EC8_0046F008(void *, void *);
extern s32 func_003894A0(s32, s32, f32);
extern f32 func_L01_004451A8(f32);
extern f32 func_L01_00442068(f32);
extern u8 *func_L01_004618E0_00472560(s32);
extern u8 *D_L01_00221244[];
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);


/* localdecomp:start func_L01_0046F008 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 w0C;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
    f32 f18;
    f32 f1C;
} P_00472758;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    P_00472758 p;
} O_00472758;

extern s32 func_003894A0(s32, s32, f32);
extern f32 func_L01_00442068(f32);

void func_L01_0046F008(O_00472758 *o) {
    P_00472758 *p;
    vu0_v4 v;
    vu0_v4 tmp;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fd;
    f32 t;
    f32 f;
    f32 s;

    p = &o->p;
    v.x = p->f0;
    fa = (f32)p->b15 * 0.0078125f;
    v.w = 0.0f;
    fc = (f32)p->b16 * 0.0078125f;
    fb = (f32)p->b14 * 0.0078125f;
    fd = (f32)p->b17 * 0.0078125f;
    v.y = p->f4;
    v.z = p->f8;
    func_L01_004C6EC8_0046F008(&o->pos, &o->pos);
    t = 1.0f - (f32)o->hA / (f32)p->b11;
    if ((p->b13 & 1) == 0) {
        o->w4 = func_003894A0(0x103080, p->w0C, t) | (p->b12 << 24);
        s = fa + (fc - fa) * t;
        o->fC = p->f18 + (p->f1C - p->f18) * t;
    } else {
        f = func_L01_00442068(t);
        s = fc;
        o->w4 = p->w0C | ((s32)((f32)p->b12 - (f32)p->b12 * f) << 24);
    }
    if ((p->b13 & 2) == 0) {
        func_003886E8(&tmp, &v, s);
        fd = fd + s;
        vec_add_ab(&o->pos, &o->pos, &tmp);
        if (fd <= fb) {
            p->b17 = (s32)(fd * 128.0f);
        } else {
            p->b13 = p->b13 | 2;
            func_003886E8(&tmp, &v, fb - fd);
            vec_add_ab(&o->pos, &tmp, &o->pos);
        }
    }
    o->b8 = o->b8 + p->b10;
    if (func_003883C8(&o->hA) != 0) {
        if ((p->b13 & 1) == 0) {
            p->b13 = p->b13 | 1;
            p->b11 = 20;
            o->hA = 20;
        } else {
            func_003C7CE0((Obj *)o);
        }
    }
}
/* localdecomp:end func_L01_0046F008 */
