#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00397980(s32, s32, s32, s32, s32, s32);
extern void func_00397B10();
typedef struct { s16 a; s16 b; } P_392108;


typedef struct { u32 w0; u16 h4; u8 b6; u8 b7; } E_392A40;
extern P_392108 *D_001D9EA8_003972A0;
extern E_392A40 *D_001D9EAC_003972A0;
typedef int Q_392A40 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } V4_392A40;
extern u32 *D_001DA050;
extern unsigned long func_00396A38_003972A0();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern Q_392A40 D_001D76F0_003972A0[];
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
/* localdecomp:start func_003972A0 */
#include "structs/sprite.h"
/* Draws a whole HUD texture as a quad centered on (x, y) and rotated by ang radians, with a
   color per corner. h is the half-size along the direction of the angle and w the half-size
   across it. */
void func_003972A0(s32 texture, f32 x, f32 y, f32 w, f32 h, const SpriteVertexColors *colors, f32 angle) {
    V4_392A40 half_along, half_across, center, corner0, corner1, corner2, corner3;
    unsigned long *packet;
    P_392108 *pair = (P_392108 *)((texture << 2) + (s32)D_001D9EA8_003972A0);
    E_392A40 *image = D_001D9EAC_003972A0 + pair->b;
    s32 tex_width = 1 << image->b6;
    s32 tex_height = 1 << image->b7;
    center.x = x;
    center.y = y;
    half_along.x = h * func_0038D0B0(angle);
    half_along.y = h * func_0038D098(angle);
    half_across.x = -w * func_0038D098(angle);
    half_across.y = w * func_0038D0B0(angle);
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner3));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner2));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner1));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(center));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_along));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    {
        Q_392A40 va, vb;
        __asm__("lqc2 %0, %1" : "=j"(va) : "m"(corner0));
        __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(half_across));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vb));
        __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(va));
    }
    D_001DA050[0] = 0x10000008;
    D_001DA050[1] = 0;
    D_001DA050[2] = 0;
    D_001DA050[3] = 0x50000008;
    {
        u32 *head = D_001DA050;
        Q_392A40 *giftag = D_001D76F0_003972A0;
        D_001DA050 = head + 4;
        *(Q_392A40 *)(head + 4) = *giftag;
    }
    packet = (unsigned long *)(D_001DA050 + 4);
    D_001DA050 = (u32 *)packet;
    packet[0] = func_00396A38_003972A0(texture);
    packet[1] = 0x15C;
    packet[2] = (s32)colors->c0;
    packet[3] = 0;
    packet[4] = (unsigned long)(((s32)(corner0.x) * 16 + D_001D4BD0 - 8) | ((long)((s32)(corner0.y) * 16 + D_001D4BD4 - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[5] = (s32)colors->c1;
    packet[6] = tex_width << 4;
    packet[7] = (unsigned long)(((s32)(corner1.x) * 16 + D_001D4BD0 - 8) | ((long)((s32)(corner1.y) * 16 + D_001D4BD4 - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[8] = (s32)colors->c2;
    packet[9] = tex_height << 20;
    packet[10] = (unsigned long)(((s32)(corner2.x) * 16 + D_001D4BD0 - 8) | ((long)((s32)(corner2.y) * 16 + D_001D4BD4 - 8) << 16)) | (0xFFFFF0UL << 32);
    packet[11] = (s32)colors->c3;
    packet[12] = (tex_height << 20) + (tex_width << 4);
    packet[13] = (unsigned long)(((s32)(corner3.x) * 16 + D_001D4BD0 - 8) | ((long)((s32)(corner3.y) * 16 + D_001D4BD4 - 8) << 16)) | (0xFFFFF0UL << 32);
    D_001DA050 += 0x1C;
}
/* localdecomp:end func_003972A0 */
