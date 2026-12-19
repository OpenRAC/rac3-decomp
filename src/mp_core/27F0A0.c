#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0027F0A0);
/* localdecomp:start func_0027F0A8 */
#include "vu0.h"
/* Port of frontbin's func_0038B120 (a rotated textured sprite into the GIF packet at D_002446A8). */
typedef int Q_0027F0A8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0027F0A8;
extern u32 *D_002446A8;
extern Q_0027F0A8 D_00242D00[];
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } Extent_0027F0A8;
extern Extent_0027F0A8 D_00240300 __attribute__((section(".sdata")));
extern f32 func_00280498(f32);
extern f32 func_002804B0(f32);
void func_0027F0A8(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 du, s32 dv, f32 ang, long col, long tex) {
    V_0027F0A8 a, b, c, p[4];
    s32 hw, hh, u1, v1, u4, uw4, v20, vh20;
    long z;
    long *q;
    hh = h >> 1;
    hw = w >> 1;
    c.x = x + hw;
    c.y = y + hh;
    u4 = u << 4;
    u1 = (u + du) << 4;
    v1 = v + dv;
    a.x = (f32)hh * func_002804B0(ang);
    a.y = (f32)hh * func_00280498(ang);
    b.x = (f32)-hw * func_00280498(ang);
    b.y = (f32)hw * func_002804B0(ang);
    v20 = v << 20;
    vh20 = v1 << 20;
    z = 0xFFFFF000000000UL;
    vec_add_ab(&p[3], &c, &a);
    vec_sub_ab(&p[3], &p[3], &b);
    vec_add_ab(&p[2], &c, &a);
    vec_add_ab(&p[2], &p[2], &b);
    vec_sub_ab(&p[1], &c, &a);
    vec_sub_ab(&p[1], &p[1], &b);
    vec_sub_ab(&p[0], &c, &a);
    vec_add_ab(&p[0], &p[0], &b);
    D_002446A8[0] = 0x10000007;
    D_002446A8[1] = 0;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000007;
    D_002446A8 += 4;
    *(Q_0027F0A8 *)D_002446A8 = D_00242D00[0];
    D_002446A8 += 4;
    q = (long *)D_002446A8;
    q[0] = tex;
    q[1] = 0x154;
    q[2] = col;
    q[3] = v20 + u4;
    q[4] = (long)(((s32)p[0].x << 4) + D_00240300.left - 8) | (long)(((s32)p[0].y << 4) + D_00240300.top - 8) << 16 | z;
    q[5] = v20 + u1;
    q[6] = (long)(((s32)p[1].x << 4) + D_00240300.left - 8) | (long)(((s32)p[1].y << 4) + D_00240300.top - 8) << 16 | z;
    q[7] = vh20 + u4;
    q[8] = (long)(((s32)p[2].x << 4) + D_00240300.left - 8) | (long)(((s32)p[2].y << 4) + D_00240300.top - 8) << 16 | z;
    q[9] = vh20 + u1;
    q[10] = (long)(((s32)p[3].x << 4) + D_00240300.left - 8) | (long)(((s32)p[3].y << 4) + D_00240300.top - 8) << 16 | z;
    q[11] = 0;
    D_002446A8 += 0x18;
}
/* localdecomp:end func_0027F0A8 */
