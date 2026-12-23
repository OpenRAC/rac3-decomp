#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/draw_font_sprite.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void angle_add(f32, f32);
typedef int u128_t __attribute__((mode(TI)));
extern u128_t front_published_camera[];
extern long fx_tex0(s32);
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern void mat4_multiply();
extern void sky_draw_pass(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_0038B660);

extern s32 front_screen_offset_x_0038B670, front_screen_offset_y_0038B670;
extern s32 front_dma_cursor;
/* localdecomp:start func_0038B670 */
extern s32 front_screen_offset_x_0038B670, front_screen_offset_y_0038B670;
extern s32 front_dma_cursor;

/* Queues a textured rectangle at screen position (x, y), fw by fh pixels, showing the w by h
   texel region at (u, v) with texture clamping to that region; tex is the texture register
   value. Returns 0 without drawing when the rectangle lies wholly outside the 0x7000..0x9000
   coordinate window, else 1. A nonzero snap moves the corners to pixel centers. */
s32 draw_font_sprite(s32 u, s32 v, s32 w, s32 h,
                  long color, long tex, s32 snap,
                  f32 x, f32 y, f32 fw, f32 fh) {
    s32 u_end = u + w;
    s32 v_end = v + h;
    s32 left = (s32)(x * 16.0f) + front_screen_offset_x_0038B670 - 8;
    s32 right = (s32)((x + fw) * 16.0f) + front_screen_offset_x_0038B670 - 9;
    s32 top = (s32)(y * 16.0f) + front_screen_offset_y_0038B670 - 8;
    s32 bottom = (s32)((y + fh) * 16.0f) + front_screen_offset_y_0038B670 - 9;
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

    packet = (long *)front_dma_cursor;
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
    front_dma_cursor += 0x60;
    return 1;
}
/* localdecomp:end func_0038B670 */

extern s32 front_screen_offset_x_0038B850, front_screen_offset_y_0038B850;
extern s32 front_dma_cursor;
/* localdecomp:start func_0038B850 */
extern s32 front_screen_offset_x_0038B850, front_screen_offset_y_0038B850;
extern s32 front_dma_cursor;

/* Same as `draw_font_sprite` with a separate color for each corner: colors holds four, in the order
   top left, top right, bottom left, bottom right. Culling and snapping are the same. */
s32 draw_font_sprite_gradient(f32 x, f32 y, f32 fw, f32 fh,
                  s32 u, s32 v, s32 w, s32 h,
                  long *colors, long tex, s32 snap) {
    s32 u_end = u + w;
    s32 v_end = v + h;
    s32 left = (s32)(x * 16.0f) + front_screen_offset_x_0038B850 - 8;
    s32 right = (s32)((x + fw) * 16.0f) + front_screen_offset_x_0038B850 - 9;
    s32 top = (s32)(y * 16.0f) + front_screen_offset_y_0038B850 - 8;
    s32 bottom = (s32)((y + fh) * 16.0f) + front_screen_offset_y_0038B850 - 9;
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

    packet = (long *)front_dma_cursor;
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
    front_dma_cursor += 0x80;
    return 1;
}
/* localdecomp:end func_0038B850 */

extern s32 front_screen_offset_x_0038BA30;
extern s32 front_screen_offset_y_0038BA30;
/* localdecomp:start func_0038BA30 */
extern s32 front_screen_offset_x_0038BA30;
extern s32 front_screen_offset_y_0038BA30;
extern s32 front_dma_cursor;
/* Queues a textured rectangle with a drop shadow: first a copy moved by (shadow_dx, shadow_dy)
   pixels in shadow_color, then the rectangle itself in color. The source is the tex_width by
   tex_height texel region at (u, v). Culling and snapping work as in `draw_font_sprite` and use the
   unmoved rectangle. */
s32 draw_font_sprite_shadowed(f32 left, f32 top, f32 width, f32 height, f32 shadow_dx, f32 shadow_dy, s32 u, s32 v, s32 tex_width, s32 tex_height,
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
    ox = front_screen_offset_x_0038BA30;
    x0 = (s32)(left * 16.0f) + ox - 8;
    ddx = (s32)shadow_dx;
    u_left = u << 4;
    shadow_x0 = x0 + ddx;
    x1 = (s32)(ex * 16.0f) + ox - 8;
    oy = front_screen_offset_y_0038BA30;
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
    packet = (long *)front_dma_cursor;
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
    front_dma_cursor += 0xC0;
    return 1;
}
/* localdecomp:end func_0038BA30 */

typedef int Q_3875A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3875A0;
extern s32 front_screen_offset_x_0038BCD8;
extern s32 front_screen_offset_y_0038BCD8;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, void *, f32);
/* localdecomp:start func_0038BCD8 */
/* from boot_elf's twin func_0038C0B8 (src/boot_elf/text/38BA50.c), renamed through config/frontend_pairs.tsv */
typedef int Q_0038BCD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0038BCD8;
extern s32 front_screen_offset_x_0038BCD8;
extern s32 front_screen_offset_y_0038BCD8;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 front_dma_cursor_0038BCD8;
/* Queues a textured quad of size width by height rotated by angle radians about (pos_x, pos_y).
   anchor_x and anchor_y are the fractions of the width to the right of that point and of the
   height above it. tex_width and tex_height are in texels; a nonzero flip_x or flip_y mirrors
   the texture on that axis. */
void hud_sprite(f32 pos_x, f32 pos_y, f32 width, f32 height, f32 angle, s32 tex_width, s32 tex_height, long tex, s32 depth, s32 rgba,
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
    sin_angle = fast_sin(angle);
    bx = 1.0f;
    by = bx - anchor_y;
    bx = bx - anchor_x;
    down_axis.x = height * sin_angle;
    down_axis.y = height * fast_cos(angle);
    side_axis.x = width * fast_cos(angle);
    side_axis.y = -width * fast_sin(angle);
    vec_scale(&scaled.x, &down_axis, by);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(r1)); }
    vec_scale(&scaled.x, &side_axis, bx);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner0));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner0) : "j"(r1)); }
    vec_scale(&scaled.x, &down_axis, by);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(r1)); }
    vec_scale(&scaled.x, &side_axis, anchor_x);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner1));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner1) : "j"(r1)); }
    vec_scale(&scaled.x, &down_axis, anchor_y);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(r1)); }
    vec_scale(&scaled.x, &side_axis, bx);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(corner2));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner2) : "j"(r1)); }
    vec_scale(&scaled.x, &down_axis, anchor_y);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(scaled));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(center));
      __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(r1), "j"(r2));
      __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(r1)); }
    vec_scale(&scaled.x, &side_axis, anchor_x);
    { Q_0038BCD8 r1, r2;
      __asm__("lqc2 %0, %1" : "=j"(r2) : "m"(corner3));
      __asm__("lqc2 %0, %1" : "=j"(r1) : "m"(scaled));
      __asm__("vadd.xyz %0, %1, %2" : "=j"(r2) : "j"(r2), "j"(r1));
      __asm__("sqc2 %1, %0" : "=m"(corner3) : "j"(r2)); }
    *(u32 *)(front_dma_cursor_0038BCD8 + 0) = 0x10000007;
    *(u32 *)(front_dma_cursor_0038BCD8 + 4) = 0;
    *(u32 *)(front_dma_cursor_0038BCD8 + 8) = 0;
    *(u32 *)(front_dma_cursor_0038BCD8 + 0xC) = 0x50000007;
    zz = (long)depth << 32;
    {
        long *t2 = (long *)(front_dma_cursor_0038BCD8 + 0x10);
        front_dma_cursor_0038BCD8 = (s32)t2;
        t2[0] = 0xB400000000008001UL;
        t2[2] = tex;
        t2[1] = (0xA6A6A6A6UL << 11) | 0x106;
        t2[4] = rgba;
        t2[3] = 0x154;
        t2[5] = u0 | v0;
        t2[6] = ((s32)(corner0.x * 16.0f) + front_screen_offset_x_0038BCD8 - 8) | ((long)((s32)(corner0.y * 16.0f) + front_screen_offset_y_0038BCD8 - 8) << 16) | zz;
        t2[7] = u1 | v0;
        t2[8] = ((s32)(corner1.x * 16.0f) + front_screen_offset_x_0038BCD8 - 8) | ((long)((s32)(corner1.y * 16.0f) + front_screen_offset_y_0038BCD8 - 8) << 16) | zz;
        t2[9] = u0 | v1;
        t2[10] = ((s32)(corner2.x * 16.0f) + front_screen_offset_x_0038BCD8 - 8) | ((long)((s32)(corner2.y * 16.0f) + front_screen_offset_y_0038BCD8 - 8) << 16) | zz;
        t2[11] = u1 | v1;
        t2[12] = ((s32)(corner3.x * 16.0f) + front_screen_offset_x_0038BCD8 - 8) | ((long)((s32)(corner3.y * 16.0f) + front_screen_offset_y_0038BCD8 - 8) << 16) | zz;
        t2[13] = 0;
    }
    front_dma_cursor_0038BCD8 += 0x70;
}
/* localdecomp:end func_0038BCD8 */

typedef int u128_387A00 __attribute__((mode(TI)));
extern s32 front_dma_cursor;
extern u8 textured_quad_gif_tag[];
/* localdecomp:start func_0038C138 */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void (*front_camera_callbacks[2])(s32);
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void (*front_frame_draw_callback_funcs[])(int);
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern u8 textured_quad_gif_tag[];
extern s32 front_dma_cursor;

/* Queues a textured, shaded quad from four vertex positions, texture coordinates and colors. tex
   is the texture register value; a nonzero clamp clamps the texture coordinates instead of
   repeating. */
void draw_textured_quad(long *positions, s32 *uvs, s32 *colors, long tex, s32 clamp) {
    u8 *r;
    u8 *p;
    u8 *q;
    *(s32 *)(front_dma_cursor + 0) = 0x10000009;
    *(s32 *)(front_dma_cursor + 4) = 0;
    *(s32 *)(front_dma_cursor + 8) = 0;
    *(s32 *)(front_dma_cursor + 0xC) = 0x50000009;
    r = (u8 *)front_dma_cursor;
    front_dma_cursor = (s32)r + 0x10;
    *(u128_387A00 *)(r + 0x10) = *(u128_387A00 *)textured_quad_gif_tag;
    p = (u8 *)front_dma_cursor;
    q = p + 0x10;
    front_dma_cursor = (s32)q;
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
    front_dma_cursor = front_dma_cursor + 0x80;
}
/* localdecomp:end func_0038C138 */

typedef int u128_387B10 __attribute__((mode(TI)));
extern s32 front_dma_cursor;
extern u8 shaded_quad_gif_tag[];
/* localdecomp:start func_0038C248 */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void (*front_camera_callbacks[2])(s32);
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void (*front_frame_draw_callback_funcs[])(int);
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern s32 front_dma_cursor;
extern u8 shaded_quad_gif_tag[];

/* Queues an untextured, blended, shaded quad with corners positions[0..3] (top left, top right,
   bottom left, bottom right); colors[0] colors the left edge and colors[1] the right edge. */
void draw_gradient_quad(long *positions, s32 *colors) {
    u8 *p;
    u8 *q;
    u8 *r;
    *(s32 *)(front_dma_cursor + 0) = 0x10000005;
    *(s32 *)(front_dma_cursor + 4) = 0;
    *(s32 *)(front_dma_cursor + 8) = 0;
    *(s32 *)(front_dma_cursor + 0xC) = 0x50000005;
    r = (u8 *)front_dma_cursor;
    front_dma_cursor = (s32)r + 0x10;
    *(u128_387B10 *)(r + 0x10) = *(u128_387B10 *)shaded_quad_gif_tag;
    p = (u8 *)front_dma_cursor;
    q = p + 0x10;
    front_dma_cursor = (s32)q;
    *(long *)(p + 0x10) = 0x4C;
    *(long *)(q + 8) = colors[0];
    *(long *)(q + 0x10) = positions[0];
    *(long *)(q + 0x18) = positions[2];
    *(long *)(q + 0x20) = colors[1];
    *(long *)(q + 0x28) = positions[1];
    *(long *)(q + 0x30) = positions[3];
    *(long *)(q + 0x38) = 0;
    front_dma_cursor = front_dma_cursor + 0x40;
}
/* localdecomp:end func_0038C248 */

extern s32 front_screen_offset_x[];
extern s32 front_screen_offset_y[];
/* localdecomp:start func_0038C310 */
extern s32 front_screen_offset_x_0038C310;
extern s32 front_screen_offset_y_0038C310;
/* Draws the rectangle from pixel (left, top) to (right, bottom) at the given depth, shading from
   colors[0] at the left edge to colors[1] at the right. */
void draw_gradient_rect(int left, int top, int right, int bottom, int depth, s32 *colors)
{
    unsigned long corners[4];
    corners[0] = (((left << 4) + front_screen_offset_x_0038C310) - 8)
         | ((long)(((top << 4) + front_screen_offset_y_0038C310) - 8) << 16)
         | ((long)depth << 32);
    corners[1] = (((right << 4) + front_screen_offset_x_0038C310) - 8)
         | ((long)(((top << 4) + front_screen_offset_y_0038C310) - 8) << 16)
         | ((long)depth << 32);
    corners[2] = (((left << 4) + front_screen_offset_x_0038C310) - 8)
         | ((long)(((bottom << 4) + front_screen_offset_y_0038C310) - 8) << 16)
         | ((long)depth << 32);
    corners[3] = (((right << 4) + front_screen_offset_x_0038C310) - 8)
         | ((long)(((bottom << 4) + front_screen_offset_y_0038C310) - 8) << 16)
         | ((long)depth << 32);
    draw_gradient_quad((long *)corners, colors);
}
/* localdecomp:end func_0038C310 */

/* localdecomp:start func_0038C3B0 */
/* Draws a flat box from row top to row bottom and column left to column right, with thinner and
   shorter strips stepped out past each side so the ends look rounded. */
void draw_rounded_box(s32 top, s32 bottom, s32 left, s32 right, s32 alpha, s32 rgb) {
    s32 color = (alpha << 24) | rgb;
    fx_screen_rect(top, bottom, left, right, color);
    fx_screen_rect(top + 1, bottom - 1, left - 2, left, color);
    fx_screen_rect(top + 2, bottom - 2, left - 3, left - 2, color);
    fx_screen_rect(top + 4, bottom - 4, left - 4, left - 3, color);
    fx_screen_rect(top + 1, bottom - 1, right, right + 2, color);
    fx_screen_rect(top + 2, bottom - 2, right + 2, right + 3, color);
    fx_screen_rect(top + 4, bottom - 4, right + 3, right + 4, color);
}
/* localdecomp:end func_0038C3B0 */

LINKER_REMNANT("asm/remnants", func_0038C4F0);

typedef struct { f32 x, y, z, w; } RingSectorDirection;
extern void draw_textured_quad(long *, s32 *, s32 *, long, s32);
/* localdecomp:start func_0038C500 */
/* `hud_arc` log: US draft (rac3-uya-decomp func_00387DC8) taken as is; 1 compile: the only difference from retail is
   the 2 nops retail has before its one div.s (PAL and US alike). DIVS: divscheck.sh is levels-only. */


/* Draws a ring sector as 16 textured quads between radius_a and radius_b around (center_x,
   center_y), which are in GS coordinates. The arc is offset by a quarter turn and each quad
   advances by (end_angle - start_angle) / divisions. colors gives the four corner colors, uvs
   the texture coordinates and tex_id the effect texture number. */
void hud_arc(s32 center_x, s32 center_y, s32 radius_a, s32 radius_b, s32 *colors, s32 *uvs, s32 tex_id, s32 divisions, f32 start_angle, f32 end_angle) {
    long depth = 0xFFFFF000000000;
    long corners[4];
    RingSectorDirection dir, next_dir;
    long tex;
    f32 step, angle, next_angle;
    s32 i;
    tex = fx_tex0(tex_id);
    step = (end_angle - start_angle) / (f32)divisions;
    angle = ((f32 (*)(f32, f32))angle_add)(start_angle, 1.5707964f);
    next_angle = ((f32 (*)(f32, f32))angle_add)(angle, step);
    for (i = 15; i >= 0; i--) {
        dir.x = fast_cos(angle);
        dir.y = fast_sin(angle);
        dir.z = 0.0f;
        next_dir.x = fast_cos(next_angle);
        next_dir.y = fast_sin(next_angle);
        next_dir.z = 0.0f;
        angle = next_angle;
        corners[0] = ((long)(s32)(dir.x * (f32)radius_a) + center_x) + (((long)(s32)(dir.y * (f32)radius_a) + center_y) << 16) + depth;
        corners[1] = ((long)(s32)(dir.x * (f32)radius_b) + center_x) + (((long)(s32)(dir.y * (f32)radius_b) + center_y) << 16) + depth;
        corners[2] = ((long)(s32)(next_dir.x * (f32)radius_a) + center_x) + (((long)(s32)(next_dir.y * (f32)radius_a) + center_y) << 16) + depth;
        corners[3] = ((long)(s32)(next_dir.x * (f32)radius_b) + center_x) + (((long)(s32)(next_dir.y * (f32)radius_b) + center_y) << 16) + depth;
        draw_textured_quad(corners, uvs, colors, tex, 1);
        next_angle = ((f32 (*)(f32, f32))angle_add)(angle, step);
    }
}
/* localdecomp:end func_0038C500 */
TEXT_PADDING(2);

typedef struct { u8 p0[0x190]; u128_t q190; u128_t q1A0; u8 p1B0[0x70]; f32 f220; u8 p224[0x14]; f32 f238; f32 f23C; s32 f240; s32 f244; s32 f248; s32 f24C; } ViewRenderState;
extern f32 fx_strip_depth_bias;
extern s32 loaded_vu1_program;
extern ViewRenderState front_render_view_0038C750;
extern long scissor_packet[];
extern u8 vu1_program_8_data[];
extern void mat4_scale_uniform_0038C750(f32 *, f32);
extern u16 vu1_program_8_size[];
extern void packet_add_dma_ref(s32, u32);
extern void packet_add_draw_environment(void);
/* localdecomp:start func_0038C750 */
typedef struct { u8 p0[0x190]; u128_t q190; u128_t q1A0; u8 p1B0[0x70]; f32 f220; u8 p224[0x14]; f32 f238; f32 f23C; s32 f240; s32 f244; s32 f248; s32 f24C; } S_388018_0038C750;
__asm__(".extern D_001D5880_0038C750, 4");
extern f32 fx_strip_depth_bias_0038C750;
extern s32 loaded_vu1_program_0038C750;
extern S_388018_0038C750 front_render_view_0038C750_0038C750;
extern long scissor_packet_0038C750[];
extern u8 vu1_program_8_data_0038C750[];
extern void mat4_scale_uniform_0038C750_0038C750(f32 *, f32);
extern u16 vu1_program_8_size_0038C750[];
extern void packet_add_dma_ref_0038C750(s32, u32);
extern void packet_add_draw_environment_0038C750(void);
/* Loads VU1 program 8 if it is not already loaded, then queues its setup data: two matrices
   built from the table below `front_published_camera` and a scale of 1024, a height bias `fx_strip_depth_bias`, and
   constants from `front_render_view`. Also stores a packed four-value word in two slots of `scissor_packet`. */
void fx_strip_vu1_setup(void) {
    f32 scale_matrix[12];
    f32 offset[4];
    u8 *packet;
    u8 *q;
    u8 *tag;
    S_388018_0038C750 *params;
    mat4_scale_uniform_0038C750_0038C750(scale_matrix, 1024.0f);
    vec_scale(offset, front_published_camera, -1024.0f);
    offset[3] = 1.0f;
    if (loaded_vu1_program_0038C750 != 8) {
        packet_add_dma_ref_0038C750((s32)vu1_program_8_data_0038C750, vu1_program_8_size_0038C750[0]);
        loaded_vu1_program_0038C750 = 8;
    }
    *(s32 *)(front_dma_cursor + 0) = 0x10000000;
    *(s32 *)(front_dma_cursor + 4) = 0;
    *(s32 *)(front_dma_cursor + 8) = 0x11000000;
    *(s32 *)(front_dma_cursor + 0xC) = 0x1000404;
    packet = (u8 *)front_dma_cursor;
    *(s32 *)(packet + 0x10) = 0;
    *(s32 *)(packet + 0x14) = 0;
    *(s32 *)(packet + 0x18) = 0;
    *(s32 *)(packet + 0x1C) = 0x6C0C43A4;
    q = packet + 0x20;
    mat4_multiply(q, (u8 *)front_published_camera - 0x100, scale_matrix);
    *(f32 *)(q + 0x38) += fx_strip_depth_bias_0038C750;
    q = packet + 0x60;
    mat4_multiply(q, (u8 *)front_published_camera - 0x80, scale_matrix);
    *(f32 *)(q + 0x38) += fx_strip_depth_bias_0038C750;
    params = &front_render_view_0038C750_0038C750;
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
    tag = (u8 *)front_dma_cursor;
    *(s32 *)tag |= ((q - tag) >> 4) - 1;
    front_dma_cursor = (s32)q;
    scissor_packet_0038C750[2] = (long)params->f240 | ((long)params->f244 << 16) | ((long)params->f248 << 32) | ((long)params->f24C << 48);
    scissor_packet_0038C750[4] = (long)params->f240 | ((long)params->f244 << 16) | ((long)params->f248 << 32) | ((long)params->f24C << 48);
    packet_add_draw_environment_0038C750();
}
/* localdecomp:end func_0038C750 */

LINKER_REMNANT("asm/remnants", func_0038C990);

/* localdecomp:start func_0038C9B0 */
extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern void packet_set_gs_register(s32, unsigned long);
extern s32 front_depth_buffer_address[];
/* Runs three setup routines and then sets the GS pixel test register and the depth buffer
   register. */
void sky_draw_pass(void) {
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, (front_depth_buffer_address[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_0038C9B0 */
