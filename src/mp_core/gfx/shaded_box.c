#include "common.h"
#include "structs/mp_core_records.h"
#include "vu0.h"
#include "structs/mp_gfx_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_shaded_box */
extern s32 mp_packet_cursor;
extern u8 mp_shaded_box_tag[];


/*
 * Emit four packed vertices in strip order 0, 2, 1, 3. Use the two colours for the left and right
 * edges.
 */
void mp_draw_shaded_box(long *vertices, s32 *colours) {
    struct MpPacketCursor *header;
    struct MpDrawShadedPacket *packet;
    struct MpPacketCursor *tag;
    *(s32 *)&((MpPacketCursorData *)mp_packet_cursor)->unk_00 = 0x10000005;
    *(s32 *)&((struct MpPacketCursor *)mp_packet_cursor)->mp_packet_cursor_00292_ff0 = 0;
    *(s32 *)&((MpPacketCursorData *)mp_packet_cursor)->unk_08 = 0;
    *(s32 *)&((MpPacketCursorData *)mp_packet_cursor)->unk_0C = 0x50000005;
    tag = (struct MpPacketCursor *)mp_packet_cursor;
    mp_packet_cursor = (s32)tag + 0x10;
    *(vu0_q *)&tag->mp_font_print_tag = *(vu0_q *)mp_shaded_box_tag;
    header = (struct MpPacketCursor *)mp_packet_cursor;
    packet = &header->mp_font_print_tag;
    mp_packet_cursor = (s32)packet;
    *(long *)&header->mp_font_print_tag = 0x4C;
    packet->unk_08 = colours[0];
    packet->unk_10 = vertices[0];
    packet->unk_18 = vertices[2];
    packet->unk_20 = colours[1];
    packet->unk_28 = vertices[1];
    packet->unk_30 = vertices[3];
    *(long *)&packet->unk_38 = 0;
    mp_packet_cursor = mp_packet_cursor + 0x40;
}
/* localdecomp:end mp_draw_shaded_box */

/* localdecomp:start mp_draw_shaded_rect */
extern s32 mp_screen_left_fixed_0027FED0;
extern s32 mp_screen_top_fixed_0027FED0;
/*
 * Pack the left, top, right and bottom edges at the given depth and draw the rectangle with the
 * two edge colours.
 */
void mp_draw_shaded_rect(int left, int top, int right, int bottom, int depth, s32 *colours)
{
    unsigned long vertices[4];
    vertices[0] = (((left << 4) + mp_screen_left_fixed_0027FED0) - 8)
         | ((long)(((top << 4) + mp_screen_top_fixed_0027FED0) - 8) << 16)
         | ((long)depth << 32);
    vertices[1] = (((right << 4) + mp_screen_left_fixed_0027FED0) - 8)
         | ((long)(((top << 4) + mp_screen_top_fixed_0027FED0) - 8) << 16)
         | ((long)depth << 32);
    vertices[2] = (((left << 4) + mp_screen_left_fixed_0027FED0) - 8)
         | ((long)(((bottom << 4) + mp_screen_top_fixed_0027FED0) - 8) << 16)
         | ((long)depth << 32);
    vertices[3] = (((right << 4) + mp_screen_left_fixed_0027FED0) - 8)
         | ((long)(((bottom << 4) + mp_screen_top_fixed_0027FED0) - 8) << 16)
         | ((long)depth << 32);
    mp_draw_shaded_box((long *)vertices, colours);
}
/* localdecomp:end mp_draw_shaded_rect */
