#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_draw_flat_box */
typedef int u128_t __attribute__((mode(TI)));
extern s32 mp_packet_cursor;
extern s32 mp_screen_left_fixed_0027EEB8;
extern s32 mp_screen_top_fixed_0027EEB8;
extern u8 mp_flat_box_setup_tag[];
extern u8 mp_flat_box_vertex_tag[];
/* mp_draw_flat_box: Draw a solid strip in colour between the top, bottom, left and right pixel
   edges. */
void mp_draw_flat_box(s32 top, s32 bottom, s32 left, s32 right, unsigned long colour) {
    u8 *tag;
    u8 *primitive;
    u8 *vertices;
    u8 *vertexTag;
    u8 *strip;
    u8 *colourWord;
    *(s32 *)(mp_packet_cursor + 0) = 0x10000005;
    *(s32 *)(mp_packet_cursor + 4) = 0;
    *(s32 *)(mp_packet_cursor + 8) = 0;
    *(s32 *)(mp_packet_cursor + 0xC) = 0x50000005;
    tag = (u8 *)mp_packet_cursor;
    mp_packet_cursor = (s32)tag + 0x10;
    *(u128_t *)(tag + 0x10) = *(u128_t *)mp_flat_box_setup_tag;
    *(s16 *)mp_packet_cursor = -0x7FFF;
    primitive = (u8 *)mp_packet_cursor;
    colourWord = primitive + 0x10;
    mp_packet_cursor = (s32)colourWord;
    *(long *)(primitive + 0x10) = 0x144;
    *(unsigned long *)(colourWord + 8) = colour;
    vertexTag = (u8 *)mp_packet_cursor;
    mp_packet_cursor = (s32)vertexTag + 0x10;
    *(u128_t *)(vertexTag + 0x10) = *(u128_t *)mp_flat_box_vertex_tag;
    *(s16 *)mp_packet_cursor = -0x7FFC;
    strip = (u8 *)mp_packet_cursor;
    vertices = strip + 0x10;
    mp_packet_cursor = (s32)vertices;
    *(long *)(strip + 0x10) = ((left << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((top << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 8) = ((right << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((top << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x10) = ((left << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((bottom << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x18) = ((right << 4) + mp_screen_left_fixed_0027EEB8 - 8) | ((long)((bottom << 4) + mp_screen_top_fixed_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    mp_packet_cursor = mp_packet_cursor + 0x20;
}
/* localdecomp:end mp_draw_flat_box */
