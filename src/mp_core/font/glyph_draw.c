#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_glyph */
extern s32 mp_screen_left_fixed_0027F7A0, mp_screen_top_fixed_0027F7A0;
extern s32 mp_packet_cursor;
/* mp_draw_glyph: Emit a font quad from the UV rectangle at the given screen position and size.
   Apply colour, tex0 and optional pixel snapping. Return 0 if clipped and 1 if emitted. */
s32 mp_draw_glyph(s32 u, s32 v, s32 uSpan, s32 vSpan, long colour, long tex0, s32 snap, f32 x, f32 y, f32 width, f32 height) {
    s32 u1 = u + uSpan;
    s32 v1 = v + vSpan;
    s32 x0 = (s32)(x * 16.0f) + mp_screen_left_fixed_0027F7A0 - 8;
    s32 x1 = (s32)((x + width) * 16.0f) + mp_screen_left_fixed_0027F7A0 - 9;
    s32 y0 = (s32)(y * 16.0f) + mp_screen_top_fixed_0027F7A0 - 8;
    s32 y1 = (s32)((y + height) * 16.0f) + mp_screen_top_fixed_0027F7A0 - 9;
    s32 leftU = u << 4;
    s32 rightU = u1 << 4;
    long *packet;
    if (x0 > 0x9000 || x1 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) return 0;
    if (snap) {
        x0 = (x0 & 0xFFF0) + 8;
        x1 = (x1 & 0xFFF0) + 8;
        y0 = (y0 & 0xFFF0) + 8;
        y1 = (y1 & 0xFFF0) + 8;
    }
    packet = (long *)mp_packet_cursor;
    packet[0] = tex0;
    packet[1] = 0x154;
    packet[2] = 0xA | (long)u << 4 | (long)(u1 - 1) << 14 | (long)v << 24 | (long)(v1 - 1) << 34;
    packet[3] = colour;
    packet[4] = (v << 20) + leftU;
    packet[5] = (long)x0 | (long)y0 << 16;
    packet[6] = (v << 20) + rightU;
    packet[7] = (long)x1 | (long)y0 << 16;
    packet[8] = (v1 << 20) + leftU;
    packet[9] = (long)x0 | (long)y1 << 16;
    packet[10] = (v1 << 20) + rightU;
    packet[11] = (long)x1 | (long)y1 << 16;
    mp_packet_cursor += 0x60;
    return 1;
}
/* localdecomp:end mp_draw_glyph */

/* localdecomp:start mp_draw_glyph_shaded */
extern s32 mp_screen_left_fixed_0027F980, mp_screen_top_fixed_0027F980;
extern s32 mp_packet_cursor;
/* mp_draw_glyph_shaded: Draw a glyph at x and y with the given size, UV rectangle, four colours
   and tex0. Optionally snap to pixel centres. Return 1 if emitted or 0 if clipped. */
s32 mp_draw_glyph_shaded(f32 x, f32 y, f32 width, f32 height, s32 u, s32 v, s32 uSpan, s32 vSpan, long *colours, long tex0, s32 snap) {
    s32 u1 = u + uSpan;
    s32 v1 = v + vSpan;
    s32 x0 = (s32)(x * 16.0f) + mp_screen_left_fixed_0027F980 - 8;
    s32 x1 = (s32)((x + width) * 16.0f) + mp_screen_left_fixed_0027F980 - 9;
    s32 y0 = (s32)(y * 16.0f) + mp_screen_top_fixed_0027F980 - 8;
    s32 y1 = (s32)((y + height) * 16.0f) + mp_screen_top_fixed_0027F980 - 9;
    s32 leftU = u << 4;
    s32 rightU = u1 << 4;
    long *packet;
    if (x0 > 0x9000 || x1 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) return 0;
    if (snap) {
        x0 = (x0 & 0xFFF0) + 8;
        x1 = (x1 & 0xFFF0) + 8;
        y0 = (y0 & 0xFFF0) + 8;
        y1 = (y1 & 0xFFF0) + 8;
    }
    packet = (long *)mp_packet_cursor;
    packet[0] = tex0;
    packet[1] = 0x154;
    packet[2] = 0xA | (long)u << 4 | (long)(u1 - 1) << 14 | (long)v << 24 | (long)(v1 - 1) << 34;
    packet[3] = colours[0];
    packet[4] = (v << 20) + leftU;
    packet[5] = (long)x0 | (long)y0 << 16;
    packet[6] = colours[1];
    packet[7] = (v << 20) + rightU;
    packet[8] = (long)x1 | (long)y0 << 16;
    packet[9] = colours[2];
    packet[10] = (v1 << 20) + leftU;
    packet[11] = (long)x0 | (long)y1 << 16;
    packet[12] = colours[3];
    packet[13] = (v1 << 20) + rightU;
    packet[14] = (long)x1 | (long)y1 << 16;
    packet[15] = 0;
    mp_packet_cursor += 0x80;
    return 1;
}
/* localdecomp:end mp_draw_glyph_shaded */

/* localdecomp:start mp_draw_glyph_shadowed */
extern s32 mp_packet_cursor;
extern s32 mp_screen_left_fixed_0027FB60;
extern s32 mp_screen_top_fixed_0027FB60;
/* mp_draw_glyph_shadowed: Draw a glyph and its offset shadow from the same texture rectangle.
   Use separate colours, a shared tex0 and optional snapping. Return 0 if clipped, otherwise 1. */
s32 mp_draw_glyph_shadowed(f32 screenX, f32 screenY, f32 width, f32 height, f32 shadowX, f32 shadowY, s32 u, s32 v, s32 uSpan, s32 vSpan,
                  long colour, long shadowColour, long tex0, s32 snap) {
    s32 endU, endV;
    s32 left, right, top, bottom, shadowLeft, shadowRight, shadowTop, shadowBottom;
    long clamp;
    long *packet;
    s32 originX, originY, offsetX, offsetY;
    s32 leftU, rightU;
    f32 endX, endY;
    endX = screenX + width;
    shadowY = shadowY * 16.0f;
    shadowX = shadowX * 16.0f;
    originX = mp_screen_left_fixed_0027FB60;
    left = (s32)(screenX * 16.0f) + originX - 8;
    offsetX = (s32)shadowX;
    leftU = u << 4;
    shadowLeft = left + offsetX;
    right = (s32)(endX * 16.0f) + originX - 8;
    originY = mp_screen_top_fixed_0027FB60;
    shadowRight = right + offsetX;
    offsetY = (s32)shadowY;
    endU = u + uSpan;
    endY = screenY + height;
    top = (s32)(screenY * 16.0f) + originY - 8;
    endV = v + vSpan;
    bottom = (s32)(endY * 16.0f) + originY - 8;
    shadowTop = top + offsetY;
    shadowBottom = bottom + offsetY;
    rightU = endU << 4;
    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000) return 0;
    if (snap) {
        left = (left & 0xFFF0) + 8;
        right = (right & 0xFFF0) + 8;
        top = (top & 0xFFF0) + 8;
        bottom = (bottom & 0xFFF0) + 8;
        shadowLeft = (shadowLeft & 0xFFF0) + 8;
        shadowRight = (shadowRight & 0xFFF0) + 8;
        shadowTop = (shadowTop & 0xFFF0) + 8;
        shadowBottom = (shadowBottom & 0xFFF0) + 8;
    }
    clamp = 0xA | ((long)u << 4) | ((long)(endU - 1) << 14) | ((long)v << 24) | ((long)(endV - 1) << 34);
    packet = (long *)mp_packet_cursor;
    /* Emit the offset shadow first so the face covers the overlap. */
    packet[0] = tex0;
    packet[1] = 0x154;
    packet[2] = clamp;
    packet[3] = shadowColour;
    packet[4] = (v << 20) + leftU;
    packet[5] = (long)shadowLeft | ((long)shadowTop << 16);
    packet[6] = (v << 20) + rightU;
    packet[7] = (long)shadowRight | ((long)shadowTop << 16);
    packet[8] = (endV << 20) + leftU;
    packet[9] = (long)shadowLeft | ((long)shadowBottom << 16);
    packet[10] = (endV << 20) + rightU;
    packet[11] = (long)shadowRight | ((long)shadowBottom << 16);
    packet[12] = tex0;
    packet[13] = 0x154;
    packet[14] = clamp;
    packet[15] = colour;
    packet[16] = (v << 20) + leftU;
    packet[17] = (long)left | ((long)top << 16);
    packet[18] = (v << 20) + rightU;
    packet[19] = (long)right | ((long)top << 16);
    packet[20] = (endV << 20) + leftU;
    packet[21] = (long)left | ((long)bottom << 16);
    packet[22] = (endV << 20) + rightU;
    packet[23] = (long)right | ((long)bottom << 16);
    mp_packet_cursor += 0xC0;
    return 1;
}
/* localdecomp:end mp_draw_glyph_shadowed */
