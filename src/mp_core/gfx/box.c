#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"
#include "structs/mp_gfx_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_flat_box */
extern s32 mp_packet_cursor;
extern s32 mp_screen_left_fixed_0027EEB8;
extern s32 mp_screen_top_fixed_0027EEB8;
extern u8 mp_flat_box_setup_tag[];
extern u8 mp_flat_box_vertex_tag[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ unsigned long colour;
} BoxColourWord;


/* Draw a solid strip in colour between the top, bottom, left and right pixel edges. */
void mp_draw_flat_box(s32 top, s32 bottom, s32 left, s32 right, unsigned long colour) {
    struct MpPacketCursor *tag;
    struct MpPacketCursor *primitive;
    struct MpDrawFlatVertices *vertices;
    struct MpPacketCursor *vertexTag;
    struct MpPacketCursor *strip;
    BoxColourWord *colourWord;
    *(s32 *)&((MpPacketCursorData *)mp_packet_cursor)->unk_00 = 0x10000005;
    *(s32 *)&((struct MpPacketCursor *)mp_packet_cursor)->mp_packet_cursor_00292_ff0 = 0;
    *(s32 *)&((MpPacketCursorData *)mp_packet_cursor)->unk_08 = 0;
    *(s32 *)&((MpPacketCursorData *)mp_packet_cursor)->unk_0C = 0x50000005;
    tag = (struct MpPacketCursor *)mp_packet_cursor;
    mp_packet_cursor = (s32)tag + 0x10;
    *(vu0_q *)&tag->mp_font_print_tag = *(vu0_q *)mp_flat_box_setup_tag;
    *(s16 *)mp_packet_cursor = -0x7FFF;
    primitive = (struct MpPacketCursor *)mp_packet_cursor;
    colourWord = &primitive->mp_font_print_tag;
    mp_packet_cursor = (s32)colourWord;
    *(long *)&primitive->mp_font_print_tag = 0x144;
    colourWord->colour = colour;
    vertexTag = (struct MpPacketCursor *)mp_packet_cursor;
    mp_packet_cursor = (s32)vertexTag + 0x10;
    *(vu0_q *)&vertexTag->mp_font_print_tag = *(vu0_q *)mp_flat_box_vertex_tag;
    *(s16 *)mp_packet_cursor = -0x7FFC;
    strip = (struct MpPacketCursor *)mp_packet_cursor;
    vertices = &strip->mp_font_print_tag;
    mp_packet_cursor = (s32)vertices;
    *(long *)&strip->mp_font_print_tag = ((left << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((top << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)&vertices->unk_08 = ((right << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((top << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)&vertices->unk_10 = ((left << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((bottom << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)&vertices->unk_18 = ((right << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((bottom << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    mp_packet_cursor = mp_packet_cursor + 0x20;
}
/* localdecomp:end mp_draw_flat_box */
