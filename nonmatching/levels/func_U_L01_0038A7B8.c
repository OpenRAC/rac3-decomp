/* NTSC-U near miss for eruptor blast update, based on func_L01_0038BB10 in
 * src/levels/shared/L01_0038BB10.c.
 *
 * Check using the PAL function name for its source file context and flags.
 * python3 tools/check.py --version us nonmatching/levels/func_U_L01_0038A7B8.c func_L01_0038BB10
 *
 * 2 instructions differ at offsets 0x27C and 0x28C. The streak spawner
 * receives the right arguments in a different load order.
 * The PAL comparison can also print words past the shorter NTSC-U function.
 */
/* localdecomp:start func_L01_0038BB10 */
#include "vu0.h"
#include "structs/hero.h"
typedef union { f32 f[4]; vu0_q q; } V_VH;
typedef struct {
    f32 x, y, z, w;
    u8 p10[0x10];
    f32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 p30[0x10];
    f32 f40;
    s32 f44;
    s32 f48;
} __attribute__((aligned(16))) S_2A40_38BB10;
typedef struct { u8 pad[0x140]; f32 x, y; } S_2880_38BB10;
typedef struct { u8 pad[0x5C]; u8 *f5C; u8 pad2[0x184 - 0x60]; s32 f184; } S_1098_38BB10;
typedef struct { u8 pad[0x6C]; f32 f6C; u8 pad2[0xF0 - 0x70]; } __attribute__((aligned(16))) S_5600_38BB10;
typedef struct { u8 pad[0x77]; u8 f77; } S_25C0_38BB10;
typedef struct { u8 pad[0x30]; u8 *f30; u8 pad2[0x60 - 0x34]; } S_0820_38BB10;
typedef struct {
    V_VH v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 i20;
    u8 p24[0xC];
} S_Hit_38BB10;
extern struct Hero D_001A4BE0_0038BB10;
extern S_25C0_38BB10 D_001425C0;
extern S_2A40_38BB10 D_L01_001E2A40_0038BB10;
extern S_2880_38BB10 D_L01_001E2880;
extern u8 *D_L01_001EEA80[];
extern S_1098_38BB10 D_L01_00221098;
extern u8 D_L01_002B3D60[];
extern S_5600_38BB10 D_L01_002C5600[];
extern S_0820_38BB10 D_L01_00290820[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1F1C;
extern f32 D_L01_001DDF30, D_L01_001DDF34, D_L01_001DDF38, D_L01_001DDF44, D_L01_001DDF48;
extern s32 D_L01_001DDF4C;
__asm__(".extern D_L01_001DDF30, 4");
__asm__(".extern D_L01_001DDF34, 4");
__asm__(".extern D_L01_001DDF38, 4");
__asm__(".extern D_L01_001DDF44, 4");
__asm__(".extern D_L01_001DDF48, 4");
__asm__(".extern D_L01_001DDF4C, 4");
extern s32 func_L01_004CB2D8(u8 *);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_0038CAD0(s32 *);
extern void func_L01_00404A10(void (*)(u8 *), u8 *);
extern void func_L01_00404808(void (*)(u8 *), u8 *);
extern void func_L01_00404AD8(void (*)(u8 *), u8 *);
extern void func_L01_0038CC38();
extern void func_L01_0038D5C0(u8 *);
extern void func_L01_0038DF00(u8 *);
extern void func_L01_0038D138();
extern void func_L01_0038D108();
extern void func_L01_0038CDC8();
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098_0038BB10(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_00474680(void *, void *, s32, u32, u32, s32, s32, f32, f32, f32, f32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78(void *, s32, f32, f32, u32, s32, s32, void *, s32, s32, s32, s32);
extern void func_L01_0038E968(u8 *);
extern f32 func_0038CEA8(void *);
extern s32 func_L01_003F2058(void *, s32);
extern void func_00382760_0038BB10(void *, f32, f32, f32);
extern void func_L01_003298C8(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_003D4D00(void *, s32, u8 *, s32, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_00382348(u8 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0035E638(u8 *, void *, void *, s32, f32);
extern f32 func_00382538(void);
extern s32 func_0038DC20(void *, f32);
extern void func_L01_00446760(void *, u8 *, u32, void *, f32);
extern void func_L01_00446978(u8 *, void *);
extern void func_L01_0031B090(u8 *, s32, s32);
extern void func_003C2880(u8 *);
typedef struct {
    u8 pad[0x10];
    V_VH v;
    u8 pad2[0x4];
    s32 timer;
    f32 scale;
    s32 damage_timer;
    s32 alpha;
    u8 gap[4];
    s32 effect;
    s32 intro_timer;
} Effect_38BB10;
extern void func_L01_004C7D98(void *, void *);

void func_L01_0038BB10(u8 *self) {
    V_VH a, b, c;
    S_Hit_38BB10 hit;
    Effect_38BB10 *inner = *(Effect_38BB10 **)(self + 0x68);
    u8 *pos;

    if (func_L01_004CB2D8(self)) func_L01_004CAB30(self + 0x10, self + 0x10);
    if (func_0038CAD0(&inner->intro_timer) == 0) {
        if (inner->intro_timer >= 16) {
            D_L01_001DDF44 += 0.8f;
            D_L01_001DDF48 += 0.4f;
        } else {
            D_L01_001DDF44 -= 0.5f;
            D_L01_001DDF48 -= 0.3f;
        }
        func_L01_00404A10(func_L01_0038CC38, self);
    }
    if (self[0x20] == 0) {
        s32 i, j, k, m, n, t, budget;
        f32 heading;
        func_0038CAD0(&inner->timer);
        inner->scale -= 0.1f;
        if (inner->timer >= 91) {
            func_L01_00404808(func_L01_0038D5C0, self);
            return;
        }
        func_L01_00404808(func_L01_0038DF00, self);
        heading = func_0038D160(D_L01_001E2A40_0038BB10.x - *(f32 *)(self + 0x10),
                                D_L01_001E2A40_0038BB10.y - *(f32 *)(self + 0x14));
        pos = self + 0x10;
        for (i = 0; i < 50; i++) {
            f32 r1, sz;
            s32 k;
            r1 = func_0038DAB8(heading, func_L01_00443A18(0.0f, 2.268928f));
            a.f[0] = func_0038D098_0038BB10(r1) * (func_003824E0(18.0f, 27.0f) * 0.0166666675f);
            a.f[1] = func_0038D0B0(r1) * (func_003824E0(18.0f, 27.0f) * 0.0166666675f);
            a.f[2] = 0.0f;
            a.f[2] = func_003824E0(0.0f, 14.0f) * 0.0166666675f;
            sz = func_003824E0(0.8f, 1.2f);
            k = func_00382498(25, 35);
            func_L01_00474680(pos, &a, 30, 0x3F8080FF, 0x8080FF, k, 0,
                              0.04f, sz, 2.7f, 2.5f);
        }
        func_L01_0046B458(pos, 0x1C, 21.0f, 0.1f, 0xBF204080, 2, 1, D_L01_001D66B0, 0.0f, 1);
        func_L01_0046B458(pos, 0x1C, 15.0f, 0.1f, 0xBF2040A0, 2, -1, D_L01_001D66B0, 0.0f, 1);
        func_L01_0046B458(pos, 0x1C, 10.5f, 0.1f, 0xC0FFFFFF, 2, 1, D_L01_001D66B0, 0.0f, 1);
        func_L01_0046B458(pos, 0x1C, 7.5f, 0.1f, 0xB0FFFFFF, 2, -1, D_L01_001D66B0, 0.0f, 1);
        func_L01_00470C78(pos, 40, 3.6f, 2.8f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
        func_L01_00470C78(pos, 40, 6.8f, 2.8f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
        func_L01_00470C78(pos, 40, 8.0f, 6.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
        func_L01_0038E968(self);
        vec_sub_ab(&a, &D_L01_001E2A40_0038BB10, self + 0x10);
        {
            s32 d = (s32)(30.0f - func_0038CEA8(&a));
            D_L01_001DDF4C = d;
            if (d >= 0x1F) D_L01_001DDF4C = 0x1E;
            else if (d < 0xF) D_L01_001DDF4C = 0xF;
        }
        inner->effect = func_L01_003F2058(D_L01_002B3D60, 0);
        D_L01_001E2A40_0038BB10.f20 = 0.4f;
        D_L01_001E2A40_0038BB10.f40 = 0.15f;
        D_L01_001E2A40_0038BB10.f28 = 25;
        D_L01_001E2A40_0038BB10.f48 = 25;
        D_L01_001E2A40_0038BB10.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 r1, r2;
            s32 k;
            r2 = func_003824E0(0.08726646f, 0.5235988f);
            r1 = func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.3962634f));
            func_00382760_0038BB10(&b, func_003824E0(8.0f, 15.0f) * 0.0166666675f, r1, r2);
            k = func_00382498(100, 130);
            func_L01_003298C8(pos, &b, k, 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (m = 0; m < 5; m++) {
            s32 ri = (s32)func_L01_00443A18(2.0f, 6.0f);
            f32 sz, sp, ang;
            s32 k;
            u8 *p;
            b.f[0] = *(f32 *)(self + 0x10) + func_003824E0(-0.2f, 0.2f);
            b.f[1] = *(f32 *)(self + 0x14) + func_003824E0(-0.2f, 0.2f);
            b.f[2] = *(f32 *)(self + 0x18) + func_003824E0(-0.2f, 0.2f);
            sz = func_003824E0(0.15f, 0.2f);
            sp = func_003824E0(7.0f, 10.0f);
            ang = func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.3962634f));
            c.f[0] = func_0038D098_0038BB10(ang) * (sp * 0.0166666675f);
            c.f[1] = func_0038D0B0(ang) * (sp * 0.0166666675f);
            c.f[2] = 0.0f;
            c.f[2] = func_003824E0(0.0f, 12.0f) * 0.0166666675f;
            k = func_00382498(0x5A, 0x96);
            sz *= 210000.0f;
            p = func_L01_004713C8(&b, &c, k, 0x273538, ri, 0x7F, 0x7F, sz, sz, 0.00405555591f, 1);
            if (p != 0) {
                k = func_00382468(3);
                p[2] = *(u8 *)(k + D_L01_00221098.f184 + 0xA);
                p[3] = 0x44;
            }
        }
        n = func_003D4D00(pos, 0, self, 0, 13.0f);
        budget = 10;
        if (n > 10) n = 10;
        if (n > 0) {
            u8 **list = D_L01_001EEA80;
            s32 cnt = n;
            for (; cnt != 0; cnt--, list++) {
                if (func_00382348(*list) == 0 && (*(u16 *)(*list + 0x34) & 0x4000) == 0) continue;
                if (*list == (u8 *)D_001A4BE0_0038BB10.hero_moby) continue;
                if (!(8.0f < func_0038CF00(pos, *list + 0x10))) continue;
                vec_sub_ab(&b, *list + 0x10, self + 0x10);
                func_0038CF68(&b, &b, func_003824E0(20.0f, 30.0f) * 0.0166666675f);
                func_L01_0035E638(self, pos, &b, 0x10000, 10.0f);
                budget--;
            }
        }
        k = budget + 5;
        for (t = 0; t < k; t++) {
            f32 r2, ang;
            r2 = func_003824E0(-0.34906584f, 0.2617994f);
            ang = func_00382538();
            func_00382760_0038BB10(&b, func_003824E0(20.0f, 30.0f) * 0.0166666675f, ang, r2);
            func_L01_0035E638(self, pos, &b, 0x10000, 10.0f);
        }
        self[0x20] = 1;
        return;
    }
    if (self[0x20] == 1) {
        s32 i;
        f32 heading;
        func_0038CAD0(&inner->timer);
        if (inner->timer >= 87) {
            pos = self + 0x10;
            func_L01_00404808(func_L01_0038D138, self);
            for (i = 0; i < 100; i++) {
                f32 ang;
                s32 k;
                u8 *p;
                heading = func_0038D160(D_001A4BE0_0038BB10.pos.x - D_L01_001E2880.x,
                                        D_001A4BE0_0038BB10.pos.y - D_L01_001E2880.y);
                func_L01_00443A18(1.0f, 2.0f);
                func_L01_004C7D98(pos, &b);
                func_0038CF68(&b, &b, 0.3f);
                vec_add_ab(&a, &inner->v, &b);
                ang = func_0038DAB8(heading, func_L01_00443A18(0.0f, -6.2831855f));
                c.f[0] = func_0038D098_0038BB10(ang) * 0.25f;
                c.f[1] = func_0038D0B0(ang) * 0.25f;
                c.f[2] = 0.0f;
                k = func_00382498(0x14, 0x28);
                p = func_L01_004713C8(&a, &c, k, 0x4080FF, func_00382498(-2, -4), 0x70, 0,
                                      168000.0f, 252000.02f, 0.0f, 0);
                if (p != 0) p[2] = *D_L01_00221098.f5C;
            }
        } else {
            self[0x20] = 2;
        }
        return;
    }
    if (self[0x20] == 2) {
        s32 n;
        inner->scale += 0.5f;
        D_L01_001DDF34 += 0.5f;
        D_L01_001DDF38 += 0.7f;
        if (1.6f < inner->scale) inner->scale = 1.6f;
        if (func_0038CAD0(&inner->damage_timer) == 0) {
            a.q = ((V_VH *)(self + 0x10))->q;
            a.f[3] = 2.0f;
            if (func_0038DC20(&a, 100.0f) != -1) {
                if (func_0038CAD0(&D_L01_001E1F1C) == 0) func_L01_00404AD8(func_L01_0038CDC8, self);
                D_L01_001DDF30 += 0.8f;
                inner->alpha -= 4;
                if (inner->alpha < 0) inner->alpha = 0;
                func_L01_00404808(func_L01_0038D108, self);
                func_L01_00404808(func_L01_0038DF00, self);
            }
            n = func_003D4D00(self + 0x10, 0, self, 0,
                              (1.0f - (f32)inner->damage_timer / 30.0f) * 8.0f + 3.0f);
            if (n > 0) {
                u8 **list = D_L01_001EEA80;
                s32 cnt = n;
                for (; cnt != 0; cnt--, list++) {
                    s32 idx;
                    if (func_00382348(*list) == 0 && (*(u16 *)(*list + 0x34) & 0x4000) == 0) continue;
                    if (*list == (u8 *)D_001A4BE0_0038BB10.hero_moby && *(s16 *)(*list + 0xAA) != 0x1068) continue;
                    if (*(s16 *)(*list + 0xAA) == 0xA5A) continue;
                    vec_sub_ba(&b, *list + 0x10, self + 0x10);
                    func_0038CF68(&b, &b, 1.5f);
                    func_0038CF68(&hit, &hit, 2.0f);
                    idx = D_001425C0.f77;
                    func_L01_00446760(&hit, self, 0x1030000, &b, D_L01_002C5600[idx].f6C);
                    hit.v.q = b.q;
                    hit.b19 = 3;
                    hit.b18 = 5;
                    hit.i20 = 1;
                    hit.v.f[3] = 5627.9248f;
                    hit.h1A = *(u16 *)(*list + 0xAA);
                    func_L01_00446978(*list, &hit);
                    func_L01_0031B090(*list, 0x77, *(s32 *)(self + 0xB8));
                }
            }
        } else {
            self[0x20] = 3;
        }
        return;
    }
    if (self[0x20] == 3) {
        s32 i;
        for (i = 0; i < 0x1E; i++) {
            S_0820_38BB10 *e = &D_L01_00290820[i];
            if (e->f30 == self) e->f30 = 0;
        }
        func_003C2880(self);
    }
}
/* localdecomp:end func_L01_0038BB10 */
