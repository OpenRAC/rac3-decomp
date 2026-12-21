#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_darken_picture */
extern void mp_queue_gs_register(s32, unsigned long);
extern s32 mp_vram_layout[];
extern u32 *mp_packet_cursor_0027EDA8;
extern u8 mp_darken_packet[];
/* mp_darken_picture: Blend the supplied red, green, blue and alpha over the display. Mask depth
   writes for the full-screen packet. */
void mp_darken_picture(s32 red, s32 green, s32 blue, s32 alpha) {
    mp_queue_gs_register(0x4E, ((mp_vram_layout[2] >> 13) | 0x31000000) | (0x8000UL << 17));
    mp_queue_gs_register(1, (long)red | ((long)green << 8) | ((long)blue << 16) | ((long)alpha << 24));
    mp_packet_cursor_0027EDA8[0] = 0x30000014;
    mp_packet_cursor_0027EDA8[1] = (u32)mp_darken_packet;
    mp_packet_cursor_0027EDA8[2] = 0;
    mp_packet_cursor_0027EDA8[3] = 0x50000014;
    mp_packet_cursor_0027EDA8 += 4;
    mp_queue_gs_register(0x4E, 0x31000000 | (mp_vram_layout[2] >> 13));
}
/* localdecomp:end mp_darken_picture */
