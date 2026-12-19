#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00284F58);
/* localdecomp:start func_00284F80 */
#include "vu0.h"
#include "structs/sprite.h"
/* Port of frontbin's func_003972A0 (a rotated, vertex-coloured sprite of texture tex into the
 * GIF packet at D_002446A8). */
typedef struct { s16 a; s16 b; } TexRef_00284F80;
typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } TexInfo_00284F80;
typedef int Q_00284F80 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_00284F80;
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } Extent_00284F80;
extern Extent_00284F80 D_00240300 __attribute__((section(".sdata")));
extern TexRef_00284F80 *D_00244428;
extern TexInfo_00284F80 *D_0024442C;
extern u32 *D_002446A8;
extern Q_00284F80 D_00242D30[];
extern unsigned long func_00284D30(s32 index);
extern f32 func_00280498(f32);
extern f32 func_002804B0(f32);

void func_00284F80(s32 tex, const SpriteVertexColors *col, f32 x, f32 y, f32 w, f32 h, f32 ang) {
    V4_00284F80 a, b, c, p0, p1, p2, p3;
    unsigned long *q;
    TexRef_00284F80 *k = (TexRef_00284F80 *)((tex << 2) + (s32)D_00244428);
    TexInfo_00284F80 *e = D_0024442C + k->b;
    s32 tw = 1 << e->b6;
    s32 th = 1 << e->b7;
    c.x = x;
    c.y = y;
    a.x = h * func_002804B0(ang);
    a.y = h * func_00280498(ang);
    b.x = -w * func_00280498(ang);
    b.y = w * func_002804B0(ang);
    vec_add_ba(&p3, &c, &a);
    vec_sub_ba(&p3, &p3, &b);
    vec_add_ab(&p2, &c, &a);
    vec_add_ba(&p2, &p2, &b);
    vec_sub_ab(&p1, &c, &a);
    vec_sub_ba(&p1, &p1, &b);
    vec_sub_ab(&p0, &c, &a);
    vec_add_ab(&p0, &p0, &b);
    D_002446A8[0] = 0x10000008;
    D_002446A8[1] = 0;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000008;
    {
        u32 *p = D_002446A8;
        Q_00284F80 *g = D_00242D30;
        D_002446A8 = p + 4;
        *(Q_00284F80 *)(p + 4) = *g;
    }
    q = (unsigned long *)(D_002446A8 + 4);
    D_002446A8 = (u32 *)q;
    q[0] = func_00284D30(tex);
    q[1] = 0x15C;
    q[2] = (s32)col->c0;
    q[3] = 0;
    q[4] = (unsigned long)(((s32)(p0.x) * 16 + D_00240300.left - 8) | ((long)((s32)(p0.y) * 16 + D_00240300.top - 8) << 16)) | (0xFFFFF0UL << 32);
    q[5] = (s32)col->c1;
    q[6] = tw << 4;
    q[7] = (unsigned long)(((s32)(p1.x) * 16 + D_00240300.left - 8) | ((long)((s32)(p1.y) * 16 + D_00240300.top - 8) << 16)) | (0xFFFFF0UL << 32);
    q[8] = (s32)col->c2;
    q[9] = th << 20;
    q[10] = (unsigned long)(((s32)(p2.x) * 16 + D_00240300.left - 8) | ((long)((s32)(p2.y) * 16 + D_00240300.top - 8) << 16)) | (0xFFFFF0UL << 32);
    q[11] = (s32)col->c3;
    q[12] = (th << 20) + (tw << 4);
    q[13] = (unsigned long)(((s32)(p3.x) * 16 + D_00240300.left - 8) | ((long)((s32)(p3.y) * 16 + D_00240300.top - 8) << 16)) | (0xFFFFF0UL << 32);
    D_002446A8 += 0x1C;
}
/* localdecomp:end func_00284F80 */
/* localdecomp:start func_00285318 */
/* Port of frontbin's func_00397638 (a rotated sprite into the GIF packet at D_002446A8), with
 * the texture size and the texture word as leading arguments. */
typedef struct { f32 x, y, z, w; } V4_00285318;
extern s32 D_00244414;

void func_00285318(s32 tw, s32 th, unsigned long tex, f32 x, f32 y, f32 w, f32 h, f32 ang) {
    V4_00285318 a, b, c, p0, p1, p2, p3;
    unsigned long *q;
    c.x = x;
    c.y = y;
    a.x = h * func_002804B0(ang);
    a.y = h * func_00280498(ang);
    b.x = -w * func_00280498(ang);
    b.y = w * func_002804B0(ang);
    vec_add_ba(&p0, &c, &a);
    vec_sub_ba(&p0, &p0, &b);
    vec_add_ba(&p1, &c, &a);
    vec_add_ba(&p1, &p1, &b);
    vec_sub_ab(&p2, &c, &a);
    vec_sub_ba(&p2, &p2, &b);
    vec_sub_ab(&p3, &c, &a);
    vec_add_ab(&p3, &p3, &b);
    D_002446A8[0] = 0x10000007;
    D_002446A8[1] = 0;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000007;
    q = (unsigned long *)(D_002446A8 + 4);
    D_002446A8 = (u32 *)q;
    q[0] = 0xB400000000008001UL;
    q[1] = 0x53535353106UL;
    q[2] = tex;
    q[3] = 0x154;
    q[4] = 0x807F7F7F;
    q[5] = tw << 4;
    q[6] = (unsigned long)(((s32)p0.x + D_00240300.left - 8) | ((long)((s32)p0.y + D_00240300.top - 8) << 16)) | ((long)D_00244414 << 32);
    q[7] = (th << 20) + (tw << 4);
    q[8] = (unsigned long)(((s32)p1.x + D_00240300.left - 8) | ((long)((s32)p1.y + D_00240300.top - 8) << 16)) | ((long)D_00244414 << 32);
    q[9] = 0;
    q[10] = (unsigned long)(((s32)p2.x + D_00240300.left - 8) | ((long)((s32)p2.y + D_00240300.top - 8) << 16)) | ((long)D_00244414 << 32);
    q[11] = th << 20;
    q[12] = (unsigned long)(((s32)p3.x + D_00240300.left - 8) | ((long)((s32)p3.y + D_00240300.top - 8) << 16)) | ((long)D_00244414 << 32);
    q[13] = 0;
    D_002446A8 += 0x1C;
}
/* localdecomp:end func_00285318 */
