/* NTSC-U counterpart of func_L01_00307858 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);


/* localdecomp:start func_L01_003075F8 */
__asm__(".extern D_L01_001DC64C, 4");
extern f32 D_L01_001DC64C;
__asm__(".extern D_L01_001DC650_003075F8, 4");
extern f32 D_L01_001DC650_003075F8;
__asm__(".extern D_L01_001DC634, 4");
extern f32 D_L01_001DC634;
extern f32 D_L01_002A7F20[];
extern u8 D_L01_0026FBB0[];
extern vu0_v4 D_L01_001E1790 __attribute__((section(".sdata")));
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_003C4F30(void *, s32, void *, void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_003A3EF0(int, long);
extern s32 func_0013D3E0(void);
void func_L01_00308180(s32 a0, f32 *e, s32 n);
void func_L01_003082A0(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void func_L01_00308468(u8 *object, vu0_v4 *origin, vu0_v4 *out, f32 radius);
void func_L01_003085E0(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void func_L01_00308B78(u8 *obj, s32 idx, f32 *out, f32 *off);
void func_L01_00308C20(vu0_v4 *position, s32 count, f32 scale);

void func_L01_003075F8(u8 *self) {
    extern void func_003888F0(f32 *, f32 *, f32 *);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388830(f32 *, f32 *, f32);
    extern void func_L01_00445208_003075F8(void *, void *, s32 *, f32, f32, f32);
    vu0_v4 v[5];
    vu0_v4 pts[5];
    vu0_v4 m[4];
    vu0_v4 rows[4];
    s32 id;
    s32 junk;
    u8 *p;
    s32 i;
    s32 r;

    func_003A3EF0(0x47, 0x53001);
    p = *(u8 **)(self + 0x68);
    func_L01_00308180((s32)self, (f32 *)D_L01_0026FBB0, 4);
    id = 0;
    func_003C4F30(self, 1, &id, m);
    m[3].w = 1.0f;
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    D_L01_002A7F20[4] = func_00388978(D_L01_001DC64C) * 0.015f + 0.4f;
    D_L01_002A7F20[6] = func_00388960(D_L01_001DC64C) * 0.0149f;
    D_L01_002A7F20[5] = -func_00388960(D_L01_001DC650_003075F8) * 0.0151f;
    D_L01_001DC64C = func_00389380(D_L01_001DC64C, 0.418879062f);
    D_L01_001DC650_003075F8 = func_00389380(D_L01_001DC650_003075F8, 0.413061261f);
    for (i = 0; i < 5; i++) {
        func_003888F0((f32 *)&pts[i], &D_L01_002A7F20[i * 4], (f32 *)m);
    }
    func_L01_00308B78(self, 0, (f32 *)&v[0], (f32 *)&pts[0]);
    func_L01_003085E0((s32)self, (s32)&v[0], 0x7F7F2020, 0x40, 0.11f);
    func_L01_003085E0((s32)self, (s32)&v[0], 0x7FFF4040, 0x78, 0.05f);
    func_L01_00308B78(self, 0, (f32 *)&v[1], (f32 *)&pts[1]);
    if (D_L01_001E1790.w == -1.0f) {
        D_L01_001E1790 = v[1];
        D_L01_001E1790.w = 0.0f;
    } else {
        junk = 0;
        func_L01_00445208_003075F8(&D_L01_001E1790, &v[1], &junk, 0.25f, 0.200000018f, 0.5f);
    }
    func_L01_003085E0((s32)self, (s32)&D_L01_001E1790, 0x7F00397F, 0x40, *(f32 *)(p + 0xC) * 2.25f * 0.082499996f);
    func_L01_003085E0((s32)self, (s32)&D_L01_001E1790, 0x7F0072FF, 0x78, *(f32 *)(p + 0xC) * 2.25f * 0.0375f);
    func_L01_00308B78(self, 1, (f32 *)&v[2], (f32 *)&pts[2]);
    func_L01_003085E0((s32)self, (s32)&v[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&v[2], 0x7FFF4040, 0x78, 0.025f);
    func_L01_00308B78(self, 2, (f32 *)&v[3], (f32 *)&pts[3]);
    func_L01_003085E0((s32)self, (s32)&v[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&v[3], 0x7FFF4040, 0x78, 0.025f);
    func_L01_00308B78(self, 3, (f32 *)&v[4], (f32 *)&pts[4]);
    func_L01_003085E0((s32)self, (s32)&v[4], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&v[4], 0x7FFF4040, 0x78, 0.025f);
    func_L01_003082A0((s32)self, &v[0], &D_L01_001E1790, D_L01_0026FBB0);
    func_L01_00308468(self, &D_L01_001E1790, &rows[0], *(f32 *)(p + 0xC) * 0.35f);

    vec_sub_ba(&rows[1], &D_L01_001E1790, &v[2]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_00388758(&rows[1], &rows[1], &rows[0]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_00388758(&rows[1], &rows[1], &rows[0]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], *(f32 *)(p + 0xC) * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &D_L01_001E1790);
    func_L01_003082A0((s32)self, &v[2], &rows[2], D_L01_0026FBB0 + 0x80);
    func_L01_003085E0((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0 && *(f32 *)(p + 0xC) > D_L01_001DC634) {
        func_L01_00308C20(&rows[2], 1, 0.0f);
    }

    vec_sub_ba(&rows[1], &D_L01_001E1790, &v[3]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_00388758(&rows[1], &rows[1], &rows[0]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_00388758(&rows[1], &rows[1], &rows[0]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], *(f32 *)(p + 0xC) * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &D_L01_001E1790);
    func_L01_003082A0((s32)self, &v[3], &rows[2], D_L01_0026FBB0 + 0x100);
    func_L01_003085E0((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0 && *(f32 *)(p + 0xC) > D_L01_001DC634) {
        func_L01_00308C20(&rows[2], 1, 0.0f);
    }

    vec_sub_ba(&rows[1], &D_L01_001E1790, &v[4]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_00388758(&rows[1], &rows[1], &rows[0]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], 1.0f);
    func_00388758(&rows[1], &rows[1], &rows[0]);
    func_00388830((f32 *)&rows[1], (f32 *)&rows[1], *(f32 *)(p + 0xC) * 0.45f);
    vec_add_ab(&rows[2], &rows[1], &D_L01_001E1790);
    func_L01_003082A0((s32)self, &v[4], &rows[2], D_L01_0026FBB0 + 0x180);
    func_L01_003085E0((s32)self, (s32)&rows[2], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&rows[2], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0 && *(f32 *)(p + 0xC) > D_L01_001DC634) {
        func_L01_00308C20(&rows[2], 1, 0.0f);
    }

    func_003BDA38(self, 1, &rows[3]);
    func_L01_003082A0((s32)self, &rows[3], &v[2], D_L01_0026FBB0 + 0x180);
    func_L01_003085E0((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    func_003BDA38(self, 2, &rows[3]);
    func_L01_003082A0((s32)self, &rows[3], &v[3], D_L01_0026FBB0 + 0x100);
    func_L01_003085E0((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    func_003BDA38(self, 3, &rows[3]);
    func_L01_003082A0((s32)self, &rows[3], &v[4], D_L01_0026FBB0 + 0x80);
    func_L01_003085E0((s32)self, (s32)&rows[3], 0x7F7F2020, 0x40, 0.055f);
    func_L01_003085E0((s32)self, (s32)&rows[3], 0x7FFF4040, 0x78, 0.025f);
    if (func_0013D3E0() % 11 == 0) {
        r = func_0013D3E0();
        func_L01_00308C20(&v[1 + r % 4], 1, 0.001f);
    }
    func_003A3EF0(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003075F8 */
