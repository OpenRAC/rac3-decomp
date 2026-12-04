/* NTSC-U counterpart of func_L01_003A9978 (src/levels/shared/L01_003A4970.c). */
#include "common.h"

/* localdecomp:start func_L01_003A81F0 */
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern s32 D_001D545C;
extern u8 *D_L01_00221118[];
typedef struct {
    u8 pad0[576];
    s32 f240;
    u8 pad244[284];
    s32 ids[10];
    u8 pad388[32];
    s32 f3A8;
} Vars_003A5118;
typedef struct {
    u8 pad0[104];
    Vars_003A5118 *vars;
} Obj_003A5118;
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
#include "vu0.h"
typedef struct { u8 pad[0x1A]; u16 h1A; u8 tail[0x14]; } Hit_003A9978;
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_003A9978;
typedef struct { u8 pad00[0x18]; u8 *moby; u8 pad1C[4]; vu0_v4 pos; u8 pad30[0x10]; vu0_v4 normal; } Coll_003A9978;
extern u8 D_001A4BE0[];
extern u8 D_L01_001EAA80[];

extern void func_L01_00441FB8(S_3A9AC0m *, int, int);
extern f32 *func_0037E0B8(u8 *);
extern f32 func_00388A28(f32, f32);
extern void func_003BD360(Obj_003A5118 *);
extern f32 func_0037E250(f32, f32);

static __inline__ s32 trace_003A9978(void *a, void *b, s32 mask, void *par, void *hit)
{
    extern void func_L01_004C76B8(void);
    extern void func_L01_004C76F0(void);
    extern s32 func_003CE740(void *, void *, s32, void *, void *);
    s32 r;
    u8 *t;

    func_L01_004C76B8();
    r = func_003CE740(a, b, mask, par, hit);
    if (r != 0) {
        t = *(u8 **)(D_L01_001EAA80 + 0x18);
        if (t != 0 && *(s16 *)(t + 0xAA) == 0x186D && t[0x20] != 2 && t[0x20] != 5) {
            t[0x20] = 4;
        }
    }
    func_L01_004C76F0();
    return r;
}

void func_L01_003A81F0(u8 *obj)
{
    extern s32 func_L01_003662F8(void *, void *, void *, void *);
    extern void func_L01_003664D8(void *, s32, s32, void *, void *, s32);
    extern void func_L01_003666A8(void *, f32);
    extern void func_L01_00443628(void *, void *, s32, void *, f32);
    extern s32 func_L01_00366240_003A81F0(void);
    extern f32 func_003887A0(void *);
    extern void func_003BEBF8(f32 *, f32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern void func_L01_004026A0(void (*)(u8 *), u8 *);
    extern void func_L01_003A8998(u8 *);
    vu0_v4 pos;
    vu0_q qa, qb, qr;
    vu0_v4 dir;
    vu0_v4 scratch;
    Hit_003A9978 hit;
    u8 *p;
    u8 *o;
    u8 *hero;
    s32 limit;
    s32 flags;
    s32 got;
    s32 i;
    s32 r;
    s32 c1, c2;
    f32 w;
    f32 alpha;
    u8 *eff;
    Coll_003A9978 *e;

    *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
    limit = 30;
    p = *(u8 **)(obj + 0x68);
    if (*(f32 *)(p + 0x30) < 2.0f) {
        limit = 20;
    }
    if (limit < *(u16 *)(obj + 0x96)) {
        f32 down = *(f32 *)(p + 0x1C);
        down -= 0.015f;
        *(f32 *)(p + 0x1C) = down;
        if (down <= 0.0f) {
            func_L01_00441FB8((S_3A9AC0m *)obj, 1, -1);
        }
    } else {
        w = *(f32 *)(p + 0x1C);
        w += 0.015f;
        *(f32 *)(p + 0x1C) = w;
        if (0.4f < w) {
            *(f32 *)(p + 0x1C) = 0.4f;
        }
    }
    alpha = *(f32 *)(p + 0x1C);
    switch (obj[0x20]) {
    case 0:
        __asm__ __volatile__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qa), "=j"(qb) : "m"(*(vu0_v4 *)(p + 0x10)), "m"(*(vu0_v4 *)p));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qr));
        if (func_L01_003662F8(p + 0x20, &pos, &dir, &scratch) != 0) {
            pos = dir;
            func_L01_003664D8(obj, 0, 1, p + 0x20, &dir, 0x2F2020FF);
            o = (u8 *)func_0037E0B8(*(u8 **)(obj + 0xB8));
            func_L01_003666A8(obj, (f32)o[0x16]);
        } else {
            func_L01_003664D8(obj, 0, 0, D_L01_001D66B0, D_L01_001D66B0, 0x2F2020FF);
        }
        flags = 1;
        o = (u8 *)func_0037E0B8(*(u8 **)(obj + 0xB8));
        if (o != 0 && o[0x2F] != 0) {
            flags = 0x10000;
        }
        func_L01_00443628(&hit, obj, flags, p, *(f32 *)(p + 0x30));
        hit.h1A = *(u16 *)(obj + 0xAA);
        if (func_L01_00366240_003A81F0() != 0) {
            *(s32 *)(((Hero_003A9978 *)D_001A4BE0)->moby + 0x98) = 0;
        }
        got = trace_003A9978(p + 0x20, p + 0x10, 0x10, *(u8 **)(obj + 0xB8), &hit);
        hero = ((Hero_003A9978 *)D_001A4BE0)->moby;
        *(s32 *)(hero + 0x98) = *(s32 *)(*(u8 **)(hero + 0x24) + 0x10);
        if (got != 0 && ((Coll_003A9978 *)D_L01_001EAA80)->moby != 0) {
            got = trace_003A9978(p + 0x20, p + 0x10, 0x12, *(u8 **)(obj + 0xB8), 0);
        }
        if (*(u8 **)(obj + 0xB8) != 0) {
            o = (u8 *)func_0037E0B8(*(u8 **)(obj + 0xB8));
            if (o != 0 && o[0x2F] == 0) {
                func_L01_00443628(&hit, obj, 0x10000, p, *(f32 *)(p + 0x30) * 0.25f);
                hit.h1A = *(u16 *)(obj + 0xAA);
                trace_003A9978(p + 0x20, p + 0x10, 0x10, *(u8 **)(obj + 0xB8), &hit);
            }
        }
        if (got != 0) {
            e = (Coll_003A9978 *)D_L01_001EAA80;
            if (func_00388A28(e->normal.z, func_003887A0(&e->normal)) < 0.43633232f) {
                func_003BEBF8(&pos.z, e->pos.z, 0.5f);
            } else {
                pos = e->pos;
            }
        }
        *(vu0_v4 *)(p + 0x10) = pos;
        *(f32 *)(p + 0x1C) = alpha;
        break;
    case 1:
        func_L01_003664D8(obj, 0, 0, D_L01_001D66B0, D_L01_001D66B0, 0x2F2020FF);
        func_003BD360((Obj_003A5118 *)obj);
        return;
    }
    pos = *(vu0_v4 *)(p + 0x10);
    pos.z -= *(f32 *)(p + 0x1C) * 0.5f;
    for (i = 1; i >= 0; i--) {
        c1 = 0x202080;
        c2 = 0x2040DD;
        if (*(f32 *)(p + 0xC) != 0.0f && D_001D545C == 1) {
            c1 = 0x208020;
            c2 = 0x20DD40;
        }
        func_0037E2F0(&dir, 0.16666667f, 0.216666684f);
        if (dir.z < 0.0f) {
            dir.z = -dir.z;
        }
        r = (s32)func_L01_00440918(2.0f, 5.0f);
        eff = func_L01_0046DCB8(&pos, &dir, 10, c1, r, 0x7F, 0x7F, 6, func_0037E250(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.004055556f);
        if (eff != 0) {
            eff[2] = *D_L01_00221118[0xD4 / 4];
        }
        r = (s32)func_L01_00440918(2.0f, 5.0f);
        eff = func_L01_0046DCB8(&pos, &dir, 10, c2, r, 0x30, 0x30, 0, func_0037E250(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.004055556f);
        if (eff != 0) {
            eff[2] = *D_L01_00221118[0xD4 / 4];
        }
    }
    func_L01_004026A0(func_L01_003A8998, obj);
}
/* localdecomp:end func_L01_003A81F0 */
