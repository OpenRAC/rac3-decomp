#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_0038DAB8(f32, f32);
typedef int u128_t __attribute__((mode(TI)));
extern u128_t D_00222400[];
extern long func_00389598(s32);
extern void func_0038BCD8(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void func_0038C500(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern void func_0038D640();
extern void func_0038C9B0(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_0038B660);

extern s32 D_001D4BD0_0038B670, D_001D4BD4_0038B670;
extern s32 D_001DA050;
/* localdecomp:start func_0038B670 */
extern s32 D_001D4BD0_0038B670, D_001D4BD4_0038B670;
extern s32 D_001DA050;

/* Queues a textured rectangle at screen position (x, y), fw by fh pixels, showing the w by h
   texel region at (u, v) with texture clamping to that region; tex is the texture register
   value. Returns 0 without drawing when the rectangle lies wholly outside the 0x7000..0x9000
   coordinate window, else 1. A nonzero snap moves the corners to pixel centers. */
s32 func_0038B670(s32 u, s32 v, s32 w, s32 h,
                  long color, long tex, s32 snap,
                  f32 x, f32 y, f32 fw, f32 fh) {
    s32 u_end = u + w;
    s32 v_end = v + h;
    s32 left = (s32)(x * 16.0f) + D_001D4BD0_0038B670 - 8;
    s32 right = (s32)((x + fw) * 16.0f) + D_001D4BD0_0038B670 - 9;
    s32 top = (s32)(y * 16.0f) + D_001D4BD4_0038B670 - 8;
    s32 bottom = (s32)((y + fh) * 16.0f) + D_001D4BD4_0038B670 - 9;
    s32 u_left = u << 4;
    s32 u_right = u_end << 4;
    long *packet;

    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000)
        return 0;

    if (snap) {
        left = (left & 0xFFF0) + 8;
        right = (right & 0xFFF0) + 8;
        top = (top & 0xFFF0) + 8;
        bottom = (bottom & 0xFFF0) + 8;
    }

    packet = (long *)D_001DA050;
    packet[0] = tex;
    packet[1] = 0x154;
    packet[2] = 0xA | (long)u << 4 | (long)(u_end - 1) << 14
               | (long)v << 24 | (long)(v_end - 1) << 34;
    packet[3] = color;
    packet[4] = (v << 20) + u_left;
    packet[5] = (long)left | (long)top << 16;
    packet[6] = (v << 20) + u_right;
    packet[7] = (long)right | (long)top << 16;
    packet[8] = (v_end << 20) + u_left;
    packet[9] = (long)left | (long)bottom << 16;
    packet[10] = (v_end << 20) + u_right;
    packet[11] = (long)right | (long)bottom << 16;
    D_001DA050 += 0x60;
    return 1;
}
/* localdecomp:end func_0038B670 */

extern s32 D_001D4BD0_0038B850, D_001D4BD4_0038B850;
extern s32 D_001DA050;
/* localdecomp:start func_0038B850 */
extern s32 D_001D4BD0_0038B850, D_001D4BD4_0038B850;
extern s32 D_001DA050;

/* Same as func_0038B670 with a separate color for each corner: colors holds four, in the order
   top left, top right, bottom left, bottom right. Culling and snapping are the same. */
s32 func_0038B850(f32 x, f32 y, f32 fw, f32 fh,
                  s32 u, s32 v, s32 w, s32 h,
                  long *colors, long tex, s32 snap) {
    s32 u_end = u + w;
    s32 v_end = v + h;
    s32 left = (s32)(x * 16.0f) + D_001D4BD0_0038B850 - 8;
    s32 right = (s32)((x + fw) * 16.0f) + D_001D4BD0_0038B850 - 9;
    s32 top = (s32)(y * 16.0f) + D_001D4BD4_0038B850 - 8;
    s32 bottom = (s32)((y + fh) * 16.0f) + D_001D4BD4_0038B850 - 9;
    s32 u_left = u << 4;
    s32 u_right = u_end << 4;
    long *packet;

    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000)
        return 0;

    if (snap) {
        left = (left & 0xFFF0) + 8;
        right = (right & 0xFFF0) + 8;
        top = (top & 0xFFF0) + 8;
        bottom = (bottom & 0xFFF0) + 8;
    }

    packet = (long *)D_001DA050;
    packet[0] = tex;
    packet[1] = 0x154;
    packet[2] = 0xA | (long)u << 4 | (long)(u_end - 1) << 14
               | (long)v << 24 | (long)(v_end - 1) << 34;
    packet[3] = colors[0];
    packet[4] = (v << 20) + u_left;
    packet[5] = (long)left | (long)top << 16;
    packet[6] = colors[1];
    packet[7] = (v << 20) + u_right;
    packet[8] = (long)right | (long)top << 16;
    packet[9] = colors[2];
    packet[10] = (v_end << 20) + u_left;
    packet[11] = (long)left | (long)bottom << 16;
    packet[12] = colors[3];
    packet[13] = (v_end << 20) + u_right;
    packet[14] = (long)right | (long)bottom << 16;
    packet[15] = 0;
    D_001DA050 += 0x80;
    return 1;
}
/* localdecomp:end func_0038B850 */

extern s32 D_001D4BD0_0038BA30;
extern s32 D_001D4BD4_0038BA30;
/* localdecomp:start func_0038BA30 */
extern s32 D_001D4BD0_0038BA30;
extern s32 D_001D4BD4_0038BA30;
extern s32 D_001DA050;
/* Queues a textured rectangle with a drop shadow: first a copy moved by (shadow_dx, shadow_dy)
   pixels in shadow_color, then the rectangle itself in color. The source is the tex_width by
   tex_height texel region at (u, v). Culling and snapping work as in func_0038B670 and use the
   unmoved rectangle. */
s32 func_0038BA30(f32 left, f32 top, f32 width, f32 height, f32 shadow_dx, f32 shadow_dy, s32 u, s32 v, s32 tex_width, s32 tex_height,
                  long color, long shadow_color, long tex, s32 snap) {
    s32 u_end, v_end;
    s32 x0, x1, y0, y1, shadow_x0, shadow_x1, shadow_y0, shadow_y1;
    long clamp;
    long *packet;
    s32 ox, oy, ddx, ddy;
    s32 u_left, u_right;
    f32 ex, ey;
    ex = left + width;
    shadow_dy = shadow_dy * 16.0f;
    shadow_dx = shadow_dx * 16.0f;
    ox = D_001D4BD0_0038BA30;
    x0 = (s32)(left * 16.0f) + ox - 8;
    ddx = (s32)shadow_dx;
    u_left = u << 4;
    shadow_x0 = x0 + ddx;
    x1 = (s32)(ex * 16.0f) + ox - 8;
    oy = D_001D4BD4_0038BA30;
    shadow_x1 = x1 + ddx;
    ddy = (s32)shadow_dy;
    u_end = u + tex_width;
    ey = top + height;
    y0 = (s32)(top * 16.0f) + oy - 8;
    v_end = v + tex_height;
    y1 = (s32)(ey * 16.0f) + oy - 8;
    shadow_y0 = y0 + ddy;
    shadow_y1 = y1 + ddy;
    u_right = u_end << 4;
    if (x0 > 0x9000 || x1 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) return 0;
    if (snap) {
        x0 = (x0 & 0xFFF0) + 8;
        x1 = (x1 & 0xFFF0) + 8;
        y0 = (y0 & 0xFFF0) + 8;
        y1 = (y1 & 0xFFF0) + 8;
        shadow_x0 = (shadow_x0 & 0xFFF0) + 8;
        shadow_x1 = (shadow_x1 & 0xFFF0) + 8;
        shadow_y0 = (shadow_y0 & 0xFFF0) + 8;
        shadow_y1 = (shadow_y1 & 0xFFF0) + 8;
    }
    clamp = 0xA | ((long)u << 4) | ((long)(u_end - 1) << 14) | ((long)v << 24) | ((long)(v_end - 1) << 34);
    packet = (long *)D_001DA050;
    packet[0] = tex;
    packet[1] = 0x154;
    packet[2] = clamp;
    packet[3] = shadow_color;
    packet[4] = (v << 20) + u_left;
    packet[5] = (long)shadow_x0 | ((long)shadow_y0 << 16);
    packet[6] = (v << 20) + u_right;
    packet[7] = (long)shadow_x1 | ((long)shadow_y0 << 16);
    packet[8] = (v_end << 20) + u_left;
    packet[9] = (long)shadow_x0 | ((long)shadow_y1 << 16);
    packet[10] = (v_end << 20) + u_right;
    packet[11] = (long)shadow_x1 | ((long)shadow_y1 << 16);
    packet[12] = tex;
    packet[13] = 0x154;
    packet[14] = clamp;
    packet[15] = color;
    packet[16] = (v << 20) + u_left;
    packet[17] = (long)x0 | ((long)y0 << 16);
    packet[18] = (v << 20) + u_right;
    packet[19] = (long)x1 | ((long)y0 << 16);
    packet[20] = (v_end << 20) + u_left;
    packet[21] = (long)x0 | ((long)y1 << 16);
    packet[22] = (v_end << 20) + u_right;
    packet[23] = (long)x1 | ((long)y1 << 16);
    D_001DA050 += 0xC0;
    return 1;
}
/* localdecomp:end func_0038BA30 */

typedef int Q_3875A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3875A0;
extern s32 D_001D4BD0_0038BCD8;
extern s32 D_001D4BD4_0038BCD8;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(f32 *, void *, f32);
/* localdecomp:start func_0038BCD8 */
/* from boot_elf's twin func_0038C0B8 (src/boot_elf/text/38BA50.c), renamed through config/frontend_pairs.tsv */
typedef int Q_0038BCD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0038BCD8;
extern s32 D_001D4BD0_0038BCD8;
extern s32 D_001D4BD4_0038BCD8;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 D_001DA050_0038BCD8;
/* Queues a textured quad of size width by height rotated by angle radians about (pos_x, pos_y).
   anchor_x and anchor_y are the fractions of the width to the right of that point and of the
   height above it. tex_width and tex_height are in texels; a nonzero flip_x or flip_y mirrors
   the texture on that axis. */
void func_0038BCD8(f32 pos_x, f32 pos_y, f32 width, f32 height, f32 angle, s32 tex_width, s32 tex_height, long tex, s32 depth, s32 rgba,
                   s32 flip_x, s32 flip_y, f32 anchor_x, f32 anchor_y) {
    V4_0038BCD8 down_axis, side_axis, center, scaled, corner0, corner1, corner2, corner3;
    s32 u0, u1, v0, v1;
    f32 bx, by, sin_angle;
    long zz;
    u8 bfx = flip_x;
    u8 bfy = flip_y;
    if (bfx) {
        u0 = tex_width << 4;
        u1 = 0x10;
    } else {
        u1 = tex_width << 4;
        u0 = 0x10;
    }
    if (bfy) {
        v0 = tex_height << 20;
        v1 = 0x100000;
    } else {
        v1 = tex_height << 20;
        v0 = 0x100000;
    }
    center.x = pos_x;
    center.y = pos_y;
    sin_angle = func_0038D0B0(angle);
    bx = 1.0f;
    by = bx - anchor_y;
    bx = bx - anchor_x;
    down_axis.x = height * sin_angle;
    down_axis.y = height * func_0038D098(angle);
    side_axis.x = width * func_0038D098(angle);
    side_axis.y = -width * func_0038D0B0(angle);
    func_0038CE20(&scaled.x, &down_axis, by);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(r1)); }
    func_0038CE20(&scaled.x, &side_axis, bx);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner0));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(r1)); }
    func_0038CE20(&scaled.x, &down_axis, by);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(r1)); }
    func_0038CE20(&scaled.x, &side_axis, anchor_x);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner1));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(r1)); }
    func_0038CE20(&scaled.x, &down_axis, anchor_y);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(r1)); }
    func_0038CE20(&scaled.x, &side_axis, bx);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner2));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(r1)); }
    func_0038CE20(&scaled.x, &down_axis, anchor_y);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(r1)); }
    func_0038CE20(&scaled.x, &side_axis, anchor_x);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(corner3));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(scaled));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(r2), "j"(r1));
      __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(r2)); }
    *(u32 *)(D_001DA050_0038BCD8 + 0) = 0x10000007;
    *(u32 *)(D_001DA050_0038BCD8 + 4) = 0;
    *(u32 *)(D_001DA050_0038BCD8 + 8) = 0;
    *(u32 *)(D_001DA050_0038BCD8 + 0xC) = 0x50000007;
    zz = (long)depth << 32;
    {
        long *t2 = (long *)(D_001DA050_0038BCD8 + 0x10);
        D_001DA050_0038BCD8 = (s32)t2;
        t2[0] = 0xB400000000008001UL;
        t2[2] = tex;
        t2[1] = (0xA6A6A6A6UL << 11) | 0x106;
        t2[4] = rgba;
        t2[3] = 0x154;
        t2[5] = u0 | v0;
        t2[6] = ((s32)(corner0.x * 16.0f) + D_001D4BD0_0038BCD8 - 8) | ((long)((s32)(corner0.y * 16.0f) + D_001D4BD4_0038BCD8 - 8) << 16) | zz;
        t2[7] = u1 | v0;
        t2[8] = ((s32)(corner1.x * 16.0f) + D_001D4BD0_0038BCD8 - 8) | ((long)((s32)(corner1.y * 16.0f) + D_001D4BD4_0038BCD8 - 8) << 16) | zz;
        t2[9] = u0 | v1;
        t2[10] = ((s32)(corner2.x * 16.0f) + D_001D4BD0_0038BCD8 - 8) | ((long)((s32)(corner2.y * 16.0f) + D_001D4BD4_0038BCD8 - 8) << 16) | zz;
        t2[11] = u1 | v1;
        t2[12] = ((s32)(corner3.x * 16.0f) + D_001D4BD0_0038BCD8 - 8) | ((long)((s32)(corner3.y * 16.0f) + D_001D4BD4_0038BCD8 - 8) << 16) | zz;
        t2[13] = 0;
    }
    D_001DA050_0038BCD8 += 0x70;
}
/* localdecomp:end func_0038BCD8 */

typedef int u128_387A00 __attribute__((mode(TI)));
extern s32 D_001DA050;
extern u8 D_001D7770[];
/* localdecomp:start func_0038C138 */
extern void (*D_001D9A40[2])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void (*D_001D9A40[2])(s32);
extern s32 D_001DA050;
extern s32 D_001DA050;
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void (*D_001D9C18[])(int);
extern s32 D_001DA050;
extern s32 D_001DA050;
extern s32 D_001DA050;
extern s32 D_001DA050;
extern u8 D_001D7770[];
extern s32 D_001DA050;

/* Queues a textured, shaded quad from four vertex positions, texture coordinates and colors. tex
   is the texture register value; a nonzero clamp clamps the texture coordinates instead of
   repeating. */
void func_0038C138(long *positions, s32 *uvs, s32 *colors, long tex, s32 clamp) {
    u8 *r;
    u8 *p;
    u8 *q;
    *(s32 *)(D_001DA050 + 0) = 0x10000009;
    *(s32 *)(D_001DA050 + 4) = 0;
    *(s32 *)(D_001DA050 + 8) = 0;
    *(s32 *)(D_001DA050 + 0xC) = 0x50000009;
    r = (u8 *)D_001DA050;
    D_001DA050 = (s32)r + 0x10;
    *(u128_387A00 *)(r + 0x10) = *(u128_387A00 *)D_001D7770;
    p = (u8 *)D_001DA050;
    q = p + 0x10;
    D_001DA050 = (s32)q;
    if (clamp) {
        *(long *)(p + 0x10) = 5;
    } else {
        *(long *)(p + 0x10) = 0;
    }
    *(long *)(q + 8) = tex;
    *(long *)(q + 0x10) = 0x154;
    *(long *)(q + 0x18) = colors[0];
    *(long *)(q + 0x20) = uvs[0];
    *(long *)(q + 0x28) = positions[0];
    *(long *)(q + 0x30) = colors[1];
    *(long *)(q + 0x38) = uvs[1];
    *(long *)(q + 0x40) = positions[1];
    *(long *)(q + 0x48) = colors[2];
    *(long *)(q + 0x50) = uvs[2];
    *(long *)(q + 0x58) = positions[2];
    *(long *)(q + 0x60) = colors[3];
    *(long *)(q + 0x68) = uvs[3];
    *(long *)(q + 0x70) = positions[3];
    *(long *)(q + 0x78) = 0;
    D_001DA050 = D_001DA050 + 0x80;
}
/* localdecomp:end func_0038C138 */

typedef int u128_387B10 __attribute__((mode(TI)));
extern s32 D_001DA050;
extern u8 D_001D7740[];
/* localdecomp:start func_0038C248 */
extern void (*D_001D9A40[2])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void (*D_001D9A40[2])(s32);
extern s32 D_001DA050;
extern s32 D_001DA050;
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void (*D_001D9C18[])(int);
extern s32 D_001DA050;
extern s32 D_001DA050;
extern s32 D_001DA050;
extern s32 D_001DA050;
extern s32 D_001DA050;
extern u8 D_001D7740[];

/* Queues an untextured, blended, shaded quad with corners positions[0..3] (top left, top right,
   bottom left, bottom right); colors[0] colors the left edge and colors[1] the right edge. */
void func_0038C248(long *positions, s32 *colors) {
    u8 *p;
    u8 *q;
    u8 *r;
    *(s32 *)(D_001DA050 + 0) = 0x10000005;
    *(s32 *)(D_001DA050 + 4) = 0;
    *(s32 *)(D_001DA050 + 8) = 0;
    *(s32 *)(D_001DA050 + 0xC) = 0x50000005;
    r = (u8 *)D_001DA050;
    D_001DA050 = (s32)r + 0x10;
    *(u128_387B10 *)(r + 0x10) = *(u128_387B10 *)D_001D7740;
    p = (u8 *)D_001DA050;
    q = p + 0x10;
    D_001DA050 = (s32)q;
    *(long *)(p + 0x10) = 0x4C;
    *(long *)(q + 8) = colors[0];
    *(long *)(q + 0x10) = positions[0];
    *(long *)(q + 0x18) = positions[2];
    *(long *)(q + 0x20) = colors[1];
    *(long *)(q + 0x28) = positions[1];
    *(long *)(q + 0x30) = positions[3];
    *(long *)(q + 0x38) = 0;
    D_001DA050 = D_001DA050 + 0x40;
}
/* localdecomp:end func_0038C248 */

extern s32 D_001D4BD0[];
extern s32 D_001D4BD4[];
/* localdecomp:start func_0038C310 */
extern s32 D_001D4BD0_0038C310;
extern s32 D_001D4BD4_0038C310;
/* Draws the rectangle from pixel (left, top) to (right, bottom) at the given depth, shading from
   colors[0] at the left edge to colors[1] at the right. */
void func_0038C310(int left, int top, int right, int bottom, int depth, s32 *colors)
{
    unsigned long corners[4];
    corners[0] = (((left << 4) + D_001D4BD0_0038C310) - 8)
         | ((long)(((top << 4) + D_001D4BD4_0038C310) - 8) << 16)
         | ((long)depth << 32);
    corners[1] = (((right << 4) + D_001D4BD0_0038C310) - 8)
         | ((long)(((top << 4) + D_001D4BD4_0038C310) - 8) << 16)
         | ((long)depth << 32);
    corners[2] = (((left << 4) + D_001D4BD0_0038C310) - 8)
         | ((long)(((bottom << 4) + D_001D4BD4_0038C310) - 8) << 16)
         | ((long)depth << 32);
    corners[3] = (((right << 4) + D_001D4BD0_0038C310) - 8)
         | ((long)(((bottom << 4) + D_001D4BD4_0038C310) - 8) << 16)
         | ((long)depth << 32);
    func_0038C248((long *)corners, colors);
}
/* localdecomp:end func_0038C310 */

/* localdecomp:start func_0038C3B0 */
/* Draws a flat box from row top to row bottom and column left to column right, with thinner and
   shorter strips stepped out past each side so the ends look rounded. */
void func_0038C3B0(s32 top, s32 bottom, s32 left, s32 right, s32 alpha, s32 rgb) {
    s32 color = (alpha << 24) | rgb;
    func_0038AF30(top, bottom, left, right, color);
    func_0038AF30(top + 1, bottom - 1, left - 2, left, color);
    func_0038AF30(top + 2, bottom - 2, left - 3, left - 2, color);
    func_0038AF30(top + 4, bottom - 4, left - 4, left - 3, color);
    func_0038AF30(top + 1, bottom - 1, right, right + 2, color);
    func_0038AF30(top + 2, bottom - 2, right + 2, right + 3, color);
    func_0038AF30(top + 4, bottom - 4, right + 3, right + 4, color);
}
/* localdecomp:end func_0038C3B0 */

LINKER_REMNANT("asm/remnants", func_0038C4F0);

typedef struct { f32 x, y, z, w; } V_387DC8;
extern void func_0038C138(long *, s32 *, s32 *, long, s32);
/* localdecomp:start func_0038C500 */
/* func_0038C500 log: US draft (rac3-uya-decomp func_00387DC8) taken as is; 1 compile: the only difference from retail is
   the 2 nops retail has before its one div.s (PAL and US alike). DIVS: divscheck.sh is levels-only. */


/* Draws a ring sector as 16 textured quads between radius_a and radius_b around (center_x,
   center_y), which are in GS coordinates. The arc is offset by a quarter turn and each quad
   advances by (end_angle - start_angle) / divisions. colors gives the four corner colors, uvs
   the texture coordinates and tex_id the effect texture number. */
void func_0038C500(s32 center_x, s32 center_y, s32 radius_a, s32 radius_b, s32 *colors, s32 *uvs, s32 tex_id, s32 divisions, f32 start_angle, f32 end_angle) {
    long depth = 0xFFFFF000000000;
    long corners[4];
    V_387DC8 dir, next_dir;
    long tex;
    f32 step, angle, next_angle;
    s32 i;
    tex = func_00389598(tex_id);
    step = (end_angle - start_angle) / (f32)divisions;
    angle = ((f32 (*)(f32, f32))func_0038DAB8)(start_angle, 1.5707964f);
    next_angle = ((f32 (*)(f32, f32))func_0038DAB8)(angle, step);
    for (i = 15; i >= 0; i--) {
        dir.x = func_0038D098(angle);
        dir.y = func_0038D0B0(angle);
        dir.z = 0.0f;
        next_dir.x = func_0038D098(next_angle);
        next_dir.y = func_0038D0B0(next_angle);
        next_dir.z = 0.0f;
        angle = next_angle;
        corners[0] = ((long)(s32)(dir.x * (f32)radius_a) + center_x) + (((long)(s32)(dir.y * (f32)radius_a) + center_y) << 16) + depth;
        corners[1] = ((long)(s32)(dir.x * (f32)radius_b) + center_x) + (((long)(s32)(dir.y * (f32)radius_b) + center_y) << 16) + depth;
        corners[2] = ((long)(s32)(next_dir.x * (f32)radius_a) + center_x) + (((long)(s32)(next_dir.y * (f32)radius_a) + center_y) << 16) + depth;
        corners[3] = ((long)(s32)(next_dir.x * (f32)radius_b) + center_x) + (((long)(s32)(next_dir.y * (f32)radius_b) + center_y) << 16) + depth;
        func_0038C138(corners, uvs, colors, tex, 1);
        next_angle = ((f32 (*)(f32, f32))func_0038DAB8)(angle, step);
    }
}
/* localdecomp:end func_0038C500 */
TEXT_PADDING(2);

typedef struct { u8 p0[0x190]; u128_t q190; u128_t q1A0; u8 p1B0[0x70]; f32 f220; u8 p224[0x14]; f32 f238; f32 f23C; s32 f240; s32 f244; s32 f248; s32 f24C; } S_388018;
extern f32 D_001D5880;
extern s32 D_001D9D1C;
extern S_388018 D_00225900_0038C750;
extern long D_001D5330[];
extern u8 D_0010F500[];
extern void func_0038D2D0_0038C750(f32 *, f32);
extern u16 D_0010F4F0[];
extern void func_003A9338(s32, u32);
extern void func_003A9740(void);
/* localdecomp:start func_0038C750 */
typedef struct { u8 p0[0x190]; u128_t q190; u128_t q1A0; u8 p1B0[0x70]; f32 f220; u8 p224[0x14]; f32 f238; f32 f23C; s32 f240; s32 f244; s32 f248; s32 f24C; } S_388018_0038C750;
__asm__(".extern D_001D5880_0038C750, 4");
extern f32 D_001D5880_0038C750;
extern s32 D_001D9D1C_0038C750;
extern S_388018_0038C750 D_00225900_0038C750_0038C750;
extern long D_001D5330_0038C750[];
extern u8 D_0010F500_0038C750[];
extern void func_0038D2D0_0038C750_0038C750(f32 *, f32);
extern u16 D_0010F4F0_0038C750[];
extern void func_003A9338_0038C750(s32, u32);
extern void func_003A9740_0038C750(void);
/* Loads VU1 program 8 if it is not already loaded, then queues its setup data: two matrices
   built from the table below D_00222400 and a scale of 1024, a height bias D_001D5880, and
   constants from D_00225900. Also stores a packed four-value word in two slots of D_001D5330. */
void func_0038C750(void) {
    f32 scale_matrix[12];
    f32 offset[4];
    u8 *packet;
    u8 *q;
    u8 *tag;
    S_388018_0038C750 *params;
    func_0038D2D0_0038C750_0038C750(scale_matrix, 1024.0f);
    func_0038CE20(offset, D_00222400, -1024.0f);
    offset[3] = 1.0f;
    if (D_001D9D1C_0038C750 != 8) {
        func_003A9338_0038C750((s32)D_0010F500_0038C750, D_0010F4F0_0038C750[0]);
        D_001D9D1C_0038C750 = 8;
    }
    *(s32 *)(D_001DA050 + 0) = 0x10000000;
    *(s32 *)(D_001DA050 + 4) = 0;
    *(s32 *)(D_001DA050 + 8) = 0x11000000;
    *(s32 *)(D_001DA050 + 0xC) = 0x1000404;
    packet = (u8 *)D_001DA050;
    *(s32 *)(packet + 0x10) = 0;
    *(s32 *)(packet + 0x14) = 0;
    *(s32 *)(packet + 0x18) = 0;
    *(s32 *)(packet + 0x1C) = 0x6C0C43A4;
    q = packet + 0x20;
    func_0038D640(q, (u8 *)D_00222400 - 0x100, scale_matrix);
    *(f32 *)(q + 0x38) += D_001D5880_0038C750;
    q = packet + 0x60;
    func_0038D640(q, (u8 *)D_00222400 - 0x80, scale_matrix);
    *(f32 *)(q + 0x38) += D_001D5880_0038C750;
    params = &D_00225900_0038C750_0038C750;
    *(s32 *)(packet + 0xA0) = 0x8000;
    *(s32 *)(packet + 0xA4) = 0x303EC000;
    *(s32 *)(packet + 0xA8) = 0x412;
    *(f32 *)(packet + 0xAC) = params->f220;
    *(u128_t *)(packet + 0xB0) = params->q190;
    *(u128_t *)(packet + 0xC0) = params->q1A0;
    *(f32 *)(packet + 0xD0) = params->f23C;
    *(f32 *)(packet + 0xD4) = params->f238;
    *(s32 *)(packet + 0xE0) = 0x3000000;
    *(s32 *)(packet + 0xE4) = 0x20001D2;
    *(s32 *)(packet + 0xE8) = 0x15000000;
    *(s32 *)(packet + 0xD8) = 0;
    *(s32 *)(packet + 0xDC) = 0;
    *(s32 *)(packet + 0xEC) = 0;
    q = packet + 0xF0;
    tag = (u8 *)D_001DA050;
    *(s32 *)tag |= ((q - tag) >> 4) - 1;
    D_001DA050 = (s32)q;
    D_001D5330_0038C750[2] = (long)params->f240 | ((long)params->f244 << 16) | ((long)params->f248 << 32) | ((long)params->f24C << 48);
    D_001D5330_0038C750[4] = (long)params->f240 | ((long)params->f244 << 16) | ((long)params->f248 << 32) | ((long)params->f24C << 48);
    func_003A9740_0038C750();
}
/* localdecomp:end func_0038C750 */

LINKER_REMNANT("asm/remnants", func_0038C990);

/* localdecomp:start func_0038C9B0 */
extern void func_003CE250(void);
extern void func_003CE1B0(void);
extern void func_003CE2C0(void);
extern void func_003A9440(s32, unsigned long);
extern s32 D_001A1ED8[];
/* Runs three setup routines and then sets the GS pixel test register and the depth buffer
   register. */
void func_0038C9B0(void) {
    func_003CE250();
    func_003CE1B0();
    func_003CE2C0();
    func_003A9440(0x47, 0x5360B);
    func_003A9440(0x4E, (D_001A1ED8[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_0038C9B0 */
