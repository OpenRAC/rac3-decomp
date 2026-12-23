#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00303228 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00303228;
typedef struct {
    V_00303228 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
    V_00303228 b0, b1, b2;
    V_00303228 c, d, e;
} S_00303228;

extern s32 D_L01_001DC580;
extern s32 D_L01_001DC584;
extern s32 D_L01_001DC588;
extern s32 D_L01_001DC58C;
extern s32 D_L01_001DC590;
extern s32 D_L01_001DC594;
extern s32 D_L01_001DC598;
extern s32 D_L01_001DC59C;
extern s32 D_L01_001DC5AC;
extern f32 D_L01_001DC5B0;
extern s16 D_L01_001DC560[16] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC580, 4");
__asm__(".extern D_L01_001DC584, 4");
__asm__(".extern D_L01_001DC588, 4");
__asm__(".extern D_L01_001DC58C, 4");
__asm__(".extern D_L01_001DC590, 4");
__asm__(".extern D_L01_001DC594, 4");
__asm__(".extern D_L01_001DC598, 4");
__asm__(".extern D_L01_001DC59C, 4");
__asm__(".extern D_L01_001DC5AC, 4");
__asm__(".extern D_L01_001DC5B0, 4");
__asm__(".extern D_L01_001DC560, 8");
extern vu0_v4 D_L01_001E16D0 __attribute__((section(".sdata")));
extern f32 D_L01_001E16E4;
extern V_00303228 D_L01_001E29C0;
extern V_00303228 D_L01_002A7CA0[];
extern V_00303228 D_L01_002A7DA0[];
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_003C5278(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_00301788(u8 *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CFB8(void *, void *, f32);
extern f32 func_L01_0040F518(f32, f32);
extern void func_003D2DA0(void *, s32, s32);

/* Draw callback of a nanotech holder: draws its rolling billboard glow and, while it rides a
   crate, four quads over the crate whose texture coordinates follow the direction to the camera,
   like a reflection. */
void func_L01_00303228(u8 *moby)
{
    S_00303228 s;
    vu0_q q;
    u8 *pvars;
    u8 *crate;
    u8 *box;
    V_00303228 *corners;
    V_00303228 *view_axis;
    s32 i;
    s32 j;
    f32 roll;
    f32 u;
    f32 v;

    pvars = *(u8 **)(moby + 0x68);
    if (pvars != 0) {
        s.x78 = func_00389598(D_L01_001DC594);
        s.x88 = (long)D_L01_001DC580 | ((long)D_L01_001DC584 << 2) | ((long)D_L01_001DC588 << 4) | ((long)D_L01_001DC58C << 6)
                | ((long)D_L01_001DC590 << 32);
        s.x80 = 0xFF9000000260L;
        s.x70 = 0;
        func_003A9440(0x47, 0x53001);
        if (moby[0x20] == 1) {
            crate = *(u8 **)(moby + 0xB8);
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(crate + 0x10);
            *(vu0_q *)(pvars + 0x10) = *(vu0_q *)(crate + 0x10);
            func_003C5278(moby + 0x10, pvars + 0x10, pvars + 0x10, -0.5f);
        }
        view_axis = &s.b0;
        s.c.x = *(f32 *)(moby + 0x10);
        s.c.y = *(f32 *)(moby + 0x14);
        s.c.z = *(f32 *)(moby + 0x18);
        func_003C5278(moby + 0x10, &s.c, &s.c, -0.5f - *(f32 *)pvars);
        {
            vu0_q qa, qr, qc, qd, qs;
            __asm__("lqc2 %0, %1" : "=j"(q) : "m"(D_L01_001E16D0));
            s.c.w = 1.0f;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&s.c));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(q));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s.c) : "j"(qr));
            __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)&s.c));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(vu0_v4 *)&D_L01_001E29C0));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qs) : "j"(qd), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&s.e) : "j"(qs));
        }
        func_0038CF68(view_axis, &s.e, 1.0f);
        func_0038CE90(&s.b1, view_axis, *(u8 **)(moby + 0xB8) + 0xE0);
        func_0038CF68(&s.b1, &s.b1, 1.0f);
        func_0038CE90(&s.b2, &s.b1, view_axis);
        if (pvars[0x57] != 0) {
            s.c40 = s.c44 = s.c48 = s.c4C = D_L01_001DC59C;
        } else {
            s.c40 = s.c44 = s.c48 = s.c4C = D_L01_001DC598;
        }
        roll = func_0038DAB8(D_L01_001E16E4, func_003824E0(-0.15f, -0.3f) * 0.017453292f);
        D_L01_001E16E4 = roll;
        func_003D9508(pvars + 0x10, 0x59, pvars[0x57] != 0 ? 0x4F7F207F : 0x4FFF2020, 1, 0.4f, 0.0f, roll);
        if (func_L01_00301788(moby) != 0) {
            s.x78 = func_00389598(D_L01_001DC5AC);
            s.c40 = s.c44 = s.c48 = s.c4C = 0x107F7F7F;
            s.x88 = 0x8000000044L;
            box = *(u8 **)(moby + 0xB8);
            *(vu0_q *)&s.b0 = *(vu0_q *)(box + 0xC0);
            *(vu0_q *)&s.b1 = *(vu0_q *)(box + 0xD0);
            *(vu0_q *)&s.b2 = *(vu0_q *)(box + 0xE0);
            s.c.z = *(f32 *)(moby + 0x18);
            if (*(s16 *)(box + 0xAA) == 0x1F5) {
                corners = D_L01_002A7DA0;
            } else {
                corners = D_L01_002A7CA0;
            }
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    func_0038D028(&s.m[j], &corners[D_L01_001DC560[i * 4 + j]], &s.b0);
                    vec_sub_ab(&s.d, &s.m[j], &D_L01_001E29C0);
                    s.d.y = s.d.z;
                    func_0038CFB8(&s.d, &s.d, D_L01_001DC5B0);
                    u = s.d.x * 0.5f + 0.5f;
                    s.uv[j][0] = u;
                    s.uv[j][0] = func_L01_0040F518(u, 8.0f);
                    v = s.d.y * 0.5f + 0.5f;
                    s.uv[j][1] = v;
                    s.uv[j][1] = func_L01_0040F518(v, 8.0f);
                }
                func_003D2DA0(&s, 0, 0);
            }
        }
        func_003A9440(0x47, 0x5360B);
    }
}
/* localdecomp:end func_L01_00303228 */
