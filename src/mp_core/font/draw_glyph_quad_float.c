#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_glyph_quad_float */
extern s32 mp_packet_cursor;
__asm__(".extern mp_packet_cursor, 16");
extern u8 mp_textured_glyph_tag[];
extern s32 mp_screen_left_fixed;
extern s32 mp_screen_top_fixed;
__asm__(".extern mp_screen_left_fixed, 16");
__asm__(".extern mp_screen_top_fixed, 16");

/* from rac2-decomp's func_0027E018 (float x/y/w/h variant) */
/*
 * Map the integer UV rectangle to a floating-point screen rectangle. Apply rgba and tex0 for the
 * loading screen artwork.
 */
void mp_draw_glyph_quad_float(s32 u, s32 v, s32 uSpan, s32 vSpan, unsigned long rgba, unsigned long tex0, f32 xPos, f32 yPos, f32 width, f32 height) {
    int left = (s32)(xPos * 16.0f) + mp_screen_left_fixed - 8;
    int top = (s32)(yPos * 16.0f) + mp_screen_top_fixed;
    int bottom = (s32)((yPos + height) * 16.0f) + mp_screen_top_fixed;
    int right = (s32)((xPos + width) * 16.0f) + mp_screen_left_fixed - 8;
    int endU = (u + uSpan) * 16;
    int startU = u * 16;
    int topSample = top - 8;
    int bottomSample = bottom - 8;
    int endV = v + vSpan;
    long *packet;
    struct MpPacketCursor *tag;

    ((int *)mp_packet_cursor)[0] = 0x10000007;
    ((int *)mp_packet_cursor)[1] = 0;
    ((int *)mp_packet_cursor)[2] = 0;
    ((int *)mp_packet_cursor)[3] = 0x50000007;
    tag = mp_packet_cursor;
    mp_packet_cursor += 16;
    *(vu0_q *)&tag->mp_font_print_tag = *(vu0_q *)mp_textured_glyph_tag;
    packet = (long *)(mp_packet_cursor + 16);
    mp_packet_cursor = (s32)packet;
    packet[0] = tex0;
    packet[1] = 0x154;
    packet[2] = rgba;
    packet[3] = (v << 20) + startU;
    packet[4] = left | ((long)topSample << 16) | ((long)0xFFFFF0 << 32);
    packet[5] = (v << 20) + endU;
    packet[6] = right | ((long)topSample << 16) | ((long)0xFFFFF0 << 32);
    packet[7] = (endV << 20) + startU;
    packet[8] = left | ((long)bottomSample << 16) | ((long)0xFFFFF0 << 32);
    packet[9] = (endV << 20) + endU;
    packet[10] = right | ((long)bottomSample << 16) | ((long)0xFFFFF0 << 32);
    packet[11] = 0;
    mp_packet_cursor += 0x60;
}
/* localdecomp:end mp_draw_glyph_quad_float */

LINKER_REMNANT("asm/mp_core/remnants", func_0027F798);
