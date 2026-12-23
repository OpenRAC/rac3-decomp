#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003A65F0 (src/levels/shared/L01_003A4970.c). */
#include "common.h"
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
    u8 pad8[8];
    void (*f10)(u8 *);
} SaucerHandlerVtable;
typedef struct {
    u8 pad0[576];
    s32 f240;
    u8 pad244[284];
    s32 ids[10];
    u8 pad388[32];
    s32 f3A8;
} SaucerRemoveVars;
typedef struct {
    u8 pad0[104];
    SaucerRemoveVars *vars;
} TyhrranoidSaucerMoby;
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
#include "vu0.h"
#define MU8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define MU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define MS32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MF32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define MPTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } CarrierRiderVars;
typedef struct { s32 count; u8 p4[0x1C]; CarrierRiderVars recs[1]; } SaucerCuboidGroupTable;
extern SaucerCuboidGroupTable *D_L01_001DFC4C;
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern void walker_set_params(void *, f32, f32, f32, f32);
#define GRP(i) (&D_L01_001DFC4C->recs[i])
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define L(p, o) (*(unsigned long *)((u8 *)(p) + (o)))
extern s32 tyhrranoid_saucer_init(void *);

/* localdecomp:start func_L01_003A4E70 */
typedef int Q_003A65F0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[0x2];
    u8 f38;
    u8 f39;
    u8 pad3A[0x4];
    u8 f3E;
    u8 f3F;
    f32 f40;
    u8 pad44[0x14];
    u8 f58;
    u8 pad59[0x1];
    u8 f5A;
    u8 pad5B[0x3];
    u8 f5E;
    u8 f5F;
    u8 pad60[0x10];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0x4];
    s32 fA8;
    u8 padAC[0xC4];
    u8 f170;
    u8 f171;
    u8 f172;
    u8 pad173[0x1D];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 f1A8;
    u8 pad1A9[0x2E];
    u8 f1D7;
    u8 f1D8;
    u8 f1D9;
    u8 f1DA;
    u8 f1DB;
    u8 pad1DC[0x64];
    s32 f240;
    u8 pad244[0xA];
    u8 f24E;
    u8 f24F;
    u8 pad250[0x90];
    s32 f2E0;
    s16 f2E4;
    u8 pad2E6[0x2];
    s32 f2E8;
    f32 f2EC;
    u8 pad2F0[0x10];
    s32 f300;
    u8 pad304[0x4];
    s32 f308;
    s32 f30C;
    s32 f310;
    u8 pad314[0x8];
    s32 f31C;
    Q_003A65F0 f320;
    u8 pad330[0x28];
    s32 f358;
    u8 pad35C[0x2C];
    s32 f388;
    u8 pad38C[0x1C];
    s32 f3A8;
    f32 f3AC;
} TyhrranoidSaucerVars;
s32 tyhrranoid_saucer_init(void *arg) {
    extern f32 func_0037E2A8(void);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
    extern void func_003BE4F0(void *, s32, s32, s32);
    extern void tyhrranoid_saucer_park(TyhrranoidSaucerMoby *);
    extern void moby_set_state(S_3A9AC0m *, int, int);
    u8 *m = arg;
    TyhrranoidSaucerVars *v = *(TyhrranoidSaucerVars **)(m + 0x68);
    SaucerHandlerVtable *t;
    *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
    v->f320 = *(Q_003A65F0 *)(m + 0x10);
    v->f3AC = *(f32 *)(m + 0xF8);
    v->f2EC = func_0037E2A8();
    v->f170 = 0x11;
    v->f19C = 0.15f;
    v->f1D7 = 1;
    v->f1DA = 0;
    v->f1A8 = 4;
    v->f171 = 4;
    v->f172 = 4;
    v->fA8 |= 4;
    v->f190 = 0.5f;
    v->f194 = 0.5f;
    v->f1D8 = 2;
    v->f1D9 = 2;
    v->f1DB = 255;
    v->f70 = 1.1f;
    v->f74 = 0.05f;
    v->f78 = 0.5f;
    v->f7C = 1.0f;
    v->f80 = 0.7853981852531433f;
    v->fA0 = 0.3490658402442932f;
    v->f9C = 0.00272222236f;
    walker_set_params(m, 0.00166666671f, 0.13333334f, 0.00698131742f, 0.209439531f);
    v->f58 = 20;
    v->f5A = 14;
    if (v->f34 == 0) {
        v->f34 = 4;
        v->f30 = 4.0f;
    }
    v->f40 = 0.75f;
    v->f38 = 1;
    v->f3E = 1;
    v->f39 = 0;
    v->f3F = 0;
    v->f31C = 0;
    v->f358 = -1;
    v->f388 = 0;
    v->f5E = 0;
    v->f5F = 0;
    v->f2E0 = 0;
    v->f2E4 = 0;
    v->f2E8 = 0;
    v->f308 = 0;
    v->f30C = 0;
    if (v->f240 > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        v->f240 = -1;
        if (m[0x43]) func_003BE4F0(m, 0, 0, 0);
        v->f24E = 15;
        v->f24F = 5;
        t->f0(m);
    } else if (v->f3A8) {
        tyhrranoid_saucer_park((TyhrranoidSaucerMoby *)m);
    } else {
        moby_set_state((S_3A9AC0m *)m, 2, 0);
        if (m[0x43]) func_003BE4F0(m, 0, 0, 0);
        if (v->f310) moby_set_state((S_3A9AC0m *)m, 1, -1);
        if (v->f300 != -1) moby_set_state((S_3A9AC0m *)m, 3, -1);
    }
    return 0;
}
/* localdecomp:end func_L01_003A4E70 */
