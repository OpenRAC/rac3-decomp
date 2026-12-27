#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0027F0A0);
/* localdecomp:start mp_draw_turned_glyph_quad */
#include "vu0.h"
/* Port of frontbin's `fill_screen` (a rotated textured sprite into the GIF packet at D_002446A8). */
extern u32 *mp_packet_cursor;
extern vu0_q mp_textured_glyph_tag[];
extern struct MpScreenWidth mp_screen_width __attribute__((section(".sdata")));
extern f32 func_00280498(f32);
extern f32 func_002804B0(f32);
/*
 * Rotate a screen rectangle about its centre by angle. Map the specified UV rectangle onto its
 * corners using colour and tex0.
 */
void mp_draw_turned_glyph_quad(s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 du, s32 dv, f32 angle, long colour, long tex0) {
    vu0_v4 vertical, horizontal, centre, corners[4];
    s32 halfWidth, halfHeight, endU, endV, leftU, rightU, topV, bottomV;
    long depth;
    long *packet;
    halfHeight = height >> 1;
    halfWidth = width >> 1;
    centre.x = x + halfWidth;
    centre.y = y + halfHeight;
    leftU = u << 4;
    endU = (u + du) << 4;
    endV = v + dv;
    vertical.x = (f32)halfHeight * func_002804B0(angle);
    vertical.y = (f32)halfHeight * func_00280498(angle);
    horizontal.x = (f32)-halfWidth * func_00280498(angle);
    horizontal.y = (f32)halfWidth * func_002804B0(angle);
    topV = v << 20;
    bottomV = endV << 20;
    depth = 0xFFFFF000000000UL;
    vec_add_ab(&corners[3], &centre, &vertical);
    vec_sub_ab(&corners[3], &corners[3], &horizontal);
    vec_add_ab(&corners[2], &centre, &vertical);
    vec_add_ab(&corners[2], &corners[2], &horizontal);
    vec_sub_ab(&corners[1], &centre, &vertical);
    vec_sub_ab(&corners[1], &corners[1], &horizontal);
    vec_sub_ab(&corners[0], &centre, &vertical);
    vec_add_ab(&corners[0], &corners[0], &horizontal);
    mp_packet_cursor[0] = 0x10000007;
    mp_packet_cursor[1] = 0;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000007;
    mp_packet_cursor += 4;
    *(vu0_q *)mp_packet_cursor = mp_textured_glyph_tag[0];
    mp_packet_cursor += 4;
    packet = (long *)mp_packet_cursor;
    packet[0] = tex0;
    packet[1] = 0x154;
    packet[2] = colour;
    packet[3] = topV + leftU;
    packet[4] = (long)(((s32)corners[0].x << 4) + mp_screen_width.left - 8) | (long)(((s32)corners[0].y << 4) + mp_screen_width.top - 8) << 16 | depth;
    packet[5] = topV + endU;
    packet[6] = (long)(((s32)corners[1].x << 4) + mp_screen_width.left - 8) | (long)(((s32)corners[1].y << 4) + mp_screen_width.top - 8) << 16 | depth;
    packet[7] = bottomV + leftU;
    packet[8] = (long)(((s32)corners[2].x << 4) + mp_screen_width.left - 8) | (long)(((s32)corners[2].y << 4) + mp_screen_width.top - 8) << 16 | depth;
    packet[9] = bottomV + endU;
    packet[10] = (long)(((s32)corners[3].x << 4) + mp_screen_width.left - 8) | (long)(((s32)corners[3].y << 4) + mp_screen_width.top - 8) << 16 | depth;
    packet[11] = 0;
    mp_packet_cursor += 0x18;
}
/* localdecomp:end mp_draw_turned_glyph_quad */
