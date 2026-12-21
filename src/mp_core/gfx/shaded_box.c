#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_shaded_box */
typedef int u128_387B10 __attribute__((mode(TI)));
extern s32 mp_packet_cursor;
extern u8 mp_shaded_box_tag[];
/* mp_draw_shaded_box: Emit four packed vertices in strip order 0, 2, 1, 3. Use the two colours
   for the left and right edges. */
void mp_draw_shaded_box(long *vertices, s32 *colours) {
    u8 *header;
    u8 *packet;
    u8 *tag;
    *(s32 *)(mp_packet_cursor + 0) = 0x10000005;
    *(s32 *)(mp_packet_cursor + 4) = 0;
    *(s32 *)(mp_packet_cursor + 8) = 0;
    *(s32 *)(mp_packet_cursor + 0xC) = 0x50000005;
    tag = (u8 *)mp_packet_cursor;
    mp_packet_cursor = (s32)tag + 0x10;
    *(u128_387B10 *)(tag + 0x10) = *(u128_387B10 *)mp_shaded_box_tag;
    header = (u8 *)mp_packet_cursor;
    packet = header + 0x10;
    mp_packet_cursor = (s32)packet;
    *(long *)(header + 0x10) = 0x4C;
    *(long *)(packet + 8) = colours[0];
    *(long *)(packet + 0x10) = vertices[0];
    *(long *)(packet + 0x18) = vertices[2];
    *(long *)(packet + 0x20) = colours[1];
    *(long *)(packet + 0x28) = vertices[1];
    *(long *)(packet + 0x30) = vertices[3];
    *(long *)(packet + 0x38) = 0;
    mp_packet_cursor = mp_packet_cursor + 0x40;
}
/* localdecomp:end mp_draw_shaded_box */

/* localdecomp:start mp_draw_shaded_rect */
extern s32 mp_screen_left_fixed_0027FED0;
extern s32 mp_screen_top_fixed_0027FED0;
/* mp_draw_shaded_rect: Pack the left, top, right and bottom edges at the given depth and draw
   the rectangle with the two edge colours. */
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
