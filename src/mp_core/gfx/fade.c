#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_fade_out(s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_fade_out */
/* Port of frontbin's func_0038A238: fades the screen out over arg0 frames, drawing a
 * darkening rectangle (the GIF packet at D_001A3940) each frame. */
extern s32 mp_frame_number;
extern u32 *mp_packet_cursor;
extern u8 mp_fade_packet[];
extern void mp_wait_for_draw_packets(s32 a);
extern s32 mp_sce_gs_sync_v(s32);
extern void mp_reset_packet_buffers(void);
extern void mp_submit_draw_packets(void);
extern void mp_swap_packet_buffers(void);
extern void mp_apply_draw_environment(void);
extern void mp_queue_clear(s32);
extern void mp_queue_copy_environment(void);
extern void mp_queue_gs_register(s32, unsigned long);

/* mp_fade_out: Darken the display over the requested number of frames. Wait for each submission
   before building the next frame. */
void mp_fade_out(s32 frames) {
    s32 remaining;
    s32 brightness;

    mp_wait_for_draw_packets(1);
    remaining = frames - 1;
    mp_sce_gs_sync_v(0);
    mp_frame_number = mp_frame_number + 1;
    mp_reset_packet_buffers();

    while (remaining >= 0) {
        mp_apply_draw_environment();
        mp_queue_clear(1);
        mp_queue_copy_environment();
        mp_queue_gs_register(0x42, 0x8000000044UL);
        brightness = (remaining << 7) / (remaining + 1);
        remaining--;
        mp_queue_gs_register(1, (long)(0x80 - brightness) << 24);

        mp_packet_cursor[0] = 0x30000014;
        mp_packet_cursor[1] = (u32)mp_fade_packet;
        mp_packet_cursor[2] = 0;
        mp_packet_cursor[3] = 0x50000014;
        mp_packet_cursor = mp_packet_cursor + 4;

        mp_wait_for_draw_packets(1);
        mp_sce_gs_sync_v(0);
        mp_frame_number = mp_frame_number + 1;
        mp_submit_draw_packets();
        mp_swap_packet_buffers();
    }

    mp_wait_for_draw_packets(1);
    mp_sce_gs_sync_v(0);
    mp_frame_number = mp_frame_number + 1;
    mp_reset_packet_buffers();
    mp_apply_draw_environment();
    mp_queue_clear(1);
}
/* localdecomp:end mp_fade_out */
LINKER_REMNANT("asm/mp_core/remnants", func_0027ED98);
