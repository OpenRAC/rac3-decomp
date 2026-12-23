/* NTSC-U counterpart of func_L01_0039C9E0 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001D673C;
extern s32 D_L01_001D673C;
extern void func_L01_00444070(void *, f32);
extern s32 func_L01_004C7670(void);
extern void func_L01_004C6EC8(void *, void *);
extern void func_L01_004C4AD8(s32, void *, s32);
extern void func_L01_004C41E8(void *, void *);
extern void func_L01_004C4AB8(s32);
extern u8 D_L01_001EEB00[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_0039B6B8;
extern Hero_0039B6B8 D_001A4BE0;
extern u8 D_L01_001EEB00[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0039B500 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039E0C8;
typedef struct { u8 pad0[0x88]; f32 f88; } Hero_0039C9E0;
extern Hero_0039C9E0 D_001A4BE0_001A4BE0;
extern s32 D_L01_001D673C;
extern f32 D_L01_001DE138, D_L01_001DE13C;
extern vu0_v4 D_L01_001EAAA0[];
extern u8 D_L01_001EEB00[];
__asm__(".extern D_L01_001DE138, 4");
__asm__(".extern D_L01_001DE13C, 4");
typedef struct {
    vu0_v4 start, pos, vel;
    u8 *obj;
    s32 *local;
    s32 mode;
    f32 f3c, f40, f44;
    s32 w48, w4c;
    u8 pad50[8];
    s32 w58;
} Sweep_0039C9E0;
void func_L01_0039B500(u8 *self)
{
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(void *, void *);
    extern void func_L01_0039BE00(u8 *);
    extern s32 func_0037E1D8(s32);
    extern void func_L01_004C41E8(void *, void *);
    extern void func_00388830(Vec4_0039E0C8 *, Vec4_0039E0C8 *, f32);
    extern s32 func_003CE740(Vec4 *, s32 *, s32, s32, s32);
    extern void func_L01_0039C1C0(vu0_v4 *);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_L01_004C6FD8(void *, void *);
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern void func_L01_004C4190(void *, void *, f32);
    extern s32 func_L01_004C42C0(void *, s32);
    extern u8 *func_0037E0B8(void *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_0039FE80(s32, s32, void *);
    extern s32 func_003CF790(void *, s32, void *, s32, f32);
    extern s32 func_003BF5E0(void *);
    extern s32 func_L01_00443648(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 func_0037E2A8(void);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *func_L01_00467BD8(void *, u32, u32, f32, f32, s32);
    extern void *func_L01_00301508(void *, s32, f32, f32);
    extern void func_L01_00438908(void *, s32, s32, s32);
    extern u8 *func_L01_00465020(void *, void *, s32, f32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_L01_00463938(void *, void *, s32, f32, f32);
    extern void func_L01_004C4AB8(s32);
    extern void func_003BD360(void *);
    extern f32 func_00389380(f32, f32);
    extern void func_L01_00444070(void *, f32);
    u8 *vars = *(u8 **)(self + 0x68);
    vu0_v4 pos0;       /* sp+0x00 */
    s32 local[2];      /* sp+0x10 */
    vu0_v4 t;          /* sp+0x20 */
    Sweep_0039C9E0 sw; /* sp+0x30 */
    vu0_v4 p90, pa0, pb0;
    u8 *other;
    s32 i, j, n, count;
    f32 a, b, c, d;

    if (func_L01_004C7670()) func_L01_004C6EC8(self + 0x10, self + 0x10);
    switch (self[0x20]) {
    case 0:
        self[0x20] = 1;
    case 1: {
        func_L01_0039BE00(self);
        if (D_L01_001D673C == 0) {
            if (func_0037E1D8(3) == 0) {
                func_L01_004C41E8(self + 0x10, &t);
                func_00388830((Vec4_0039E0C8 *)&t, (Vec4_0039E0C8 *)&t, -5.0f);
                vec_add_ba(&t, self + 0x10, &t);
                if (func_003CE740((Vec4 *)(self + 0x10), (s32 *)&t, 6, (s32)D_001A4BE0.moby, 0))
                    func_L01_0039C1C0(&D_L01_001EAAA0[0]);
            }
        }
        pos0 = *(vu0_v4 *)(self + 0x10);
        func_003BFC18(&pos0, &t, 1);
        vec_add_ba(self + 0x10, self + 0x10, vars);
        func_L01_004C6EC8(self + 0x10, self + 0x10);
        func_L01_004C6FD8(vars, vars);
        func_L01_004C4AD8(*(s32 *)(vars + 0x34), vars, 0);
        func_L01_004C4190(self + 0x10, vars, 0.00333333341f);
        local[0] = 0;
        local[1] = 0xCE3;
        sw.start = pos0;
        sw.pos = *(vu0_v4 *)(self + 0x10);
        sw.vel = *(vu0_v4 *)vars;
        sw.obj = self;
        sw.local = local;
        sw.mode = 2;
        sw.f3c = 0.25f;
        sw.f40 = D_L01_001DE138;
        sw.f44 = D_L01_001DE13C;
        sw.w48 = 0;
        sw.w4c = 0;
        sw.w58 = 0;
        if (func_L01_004C42C0(&sw, -1) == 2) self[0x20] = 2;
        *(vu0_v4 *)(self + 0x10) = sw.pos;
        *(vu0_v4 *)vars = sw.vel;
        *(vu0_v4 *)(vars + 0x20) = sw.start;
        if (sw.obj != 0) {
            u8 kind = (*(u8 **)(sw.obj + 0x24))[0x46];
            if (kind == 5 || kind == 9 || (*(u16 *)(sw.obj + 0x34) & 0x4000)) {
                other = func_0037E0B8(sw.obj);
                func_L01_004C41E8(sw.obj + 0x10, &pa0);
                p90 = *(vu0_v4 *)(self + 0x10);
                if (other) {
                    func_003886E8((f32 *)&pb0, (f32 *)&pa0, *(f32 *)(other + 0x10));
                    vec_add_ab(&p90, &p90, &pb0);
                }
                func_003886E8((f32 *)&pa0, (f32 *)&pa0, -3.0f);
                self[0x20] = 2;
                vec_add_ab(&pa0, &pa0, &p90);
                *(vu0_v4 *)(self + 0x10) = D_L01_001EAAA0[0];
                *(vu0_v4 *)(vars + 0x20) = D_L01_001EAAA0[2];
                func_00388830((Vec4_0039E0C8 *)(vars + 0x20), (Vec4_0039E0C8 *)(vars + 0x20), 1.0f);
                if (func_003CE740((Vec4 *)&p90, (s32 *)&pa0, 6, (s32)sw.obj, 0)) {
                    *(vu0_v4 *)(self + 0x10) = D_L01_001EAAA0[0];
                    *(vu0_v4 *)(vars + 0x20) = D_L01_001EAAA0[2];
                    func_00388830((Vec4_0039E0C8 *)(vars + 0x20), (Vec4_0039E0C8 *)(vars + 0x20), 1.0f);
                }
            }
        }
        break;
    }
    case 2: {
        func_0039FE80(0, 0, self);
        count = func_003CF790(self + 0x10, 0, self, 0, 3.0f);
        {
            for (i = 0; i < count; i++) {
                other = func_0037E0B8(((u8 **)D_L01_001EEB00)[i]);
                if (other == 0) continue;
                if (((u8 **)D_L01_001EEB00)[i] == 0) continue;
                if (*(u8 **)(((u8 **)D_L01_001EEB00)[i] + 0x24) == 0) continue;
                if ((*(u8 **)(((u8 **)D_L01_001EEB00)[i] + 0x24))[0x46] != 5) continue;
                if (((u8 **)D_L01_001EEB00)[i] == D_001A4BE0.moby) continue;
                if (*(s16 *)(((u8 **)D_L01_001EEB00)[i] + 0xAA) == 0x188A) continue;
                if (*(s16 *)(((u8 **)D_L01_001EEB00)[i] + 0xAA) == 0x1886) continue;
                if (func_003BF5E0(((u8 **)D_L01_001EEB00)[i]) == 0) other[0x2F] = 1;
            }
        }
        func_L01_00443648(self, self + 0x10, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
        if (D_L01_001D673C == 0) {
            for (i = 1; i >= 0; i--) {
                f32 a, b, c, d;
                s32 n;
                a = func_0037E2A8();
                b = func_0037E250(0.0f, 0.6f);
                c = func_0037E250(0.0f, 1.5f);
                d = func_0037E250(1.5f, 5.5f);
                n = func_0037E208(100, 160);
                t.x = func_00388960(a) * b;
                t.y = func_00388978(a) * b;
                t.z = 0.0f;
                vec_add_ba(&t, &t, self + 0x10);
                func_L01_00467BD8(&t, 0x30305020, 0x182810, c, d, n);
            }
        }
        {
            void *r = func_L01_00301508(self + 0x10, 5, func_0037E250(2.0f, 2.5f), 1.04f);
            if (r) func_L01_00438908(r, 0x52, 0xD1, 5);
        }
        for (j = 0; j < 1; j++) {
            u8 *pt;
            func_L01_004C41E8(self + 0x10, &t);
            func_00388830((Vec4_0039E0C8 *)&t, (Vec4_0039E0C8 *)&t, -1.0f);
            vec_add_ba(&t, self + 0x10, &t);
            *(vu0_q *)&sw.pos = 0;
            sw.pos.x = func_0037E250(-1.0f, 1.0f);
            sw.pos.y = func_0037E250(-1.0f, 1.0f);
            sw.pos.z = func_0037E250(0.5f, 1.0f);
            *(vu0_q *)&sw.start = *(vu0_q *)&sw.pos;
            func_00388830((Vec4_0039E0C8 *)&sw.start, (Vec4_0039E0C8 *)&sw.start, func_0037E250(0.00333333365f, 0.0100000007f));
            pt = func_L01_00465020(&t, &sw.start, 0x8810D162, func_0037E250(0.05f, 0.15f) * 210000.0f, D_001A4BE0_001A4BE0.f88 + 1.0f);
            if (pt) pt[3] = 0x44;
        }
        if (func_0037E1D8(3) == 0) {
            func_0037E2F0(&t, 0.01f, 0.03f);
            func_003886E8((f32 *)&t, (f32 *)&t, 4.0f);
            func_L01_00463938(self + 0x10, &t, 0x4005A182, -1.0f, -0.00833333377f);
        }
        if (D_L01_001D673C == 0) {
            for (i = 0; i < 1; i++) {
                u8 *pt;
                a = func_0037E2A8();
                b = func_0037E250(0.0f, 2.5f);
                c = func_0037E250(0.0f, 1.5f);
                d = func_0037E250(3.0f, 5.0f);
                n = func_0037E208(100, 160);
                t.x = func_00388960(a) * b;
                t.y = func_00388978(a) * b;
                t.z = 0.0f;
                vec_add_ba(&t, &t, self + 0x10);
                pt = func_L01_00467BD8(&t, 0x5005D152, 0x5D152, c, d, n);
                if (pt) pt[3] = 0x44;
            }
        }
        func_L01_004C4AB8(*(s32 *)(vars + 0x34));
        func_003BD360(self);
        return;
    }
    }
    *(f32 *)(self + 0xF0) = func_00389380(*(f32 *)(self + 0xF0), *(f32 *)(vars + 0x10));
    *(f32 *)(self + 0xF4) = func_00389380(*(f32 *)(self + 0xF4), *(f32 *)(vars + 0x14));
    func_L01_00444070(self, 0.2f);
    if (*(f32 *)(self + 0x10) < 2.0f || *(f32 *)(self + 0x10) > 1021.0f ||
        *(f32 *)(self + 0x14) < 2.0f || *(f32 *)(self + 0x14) > 1021.0f ||
        *(f32 *)(self + 0x18) < 2.0f || *(f32 *)(self + 0x18) > 1021.0f) {
        func_L01_004C4AB8(*(s32 *)(vars + 0x34));
        func_003BD360(self);
    }
}
/* localdecomp:end func_L01_0039B500 */
