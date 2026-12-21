#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_queue_copy_environment(void);
extern void mp_queue_display_copy(s32);
extern void mp_apply_draw_environment(void);
extern void mp_queue_clear(s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_apply_draw_environment */
extern u32 *mp_packet_cursor;
extern s32 mp_video_environment_002842E8;
extern s32 sce_gs_put_draw_env(s32);

/* mp_apply_draw_environment: Submit the draw environment's nine quadwords. Use the active DMA
   chain when available, otherwise submit directly. */
void mp_apply_draw_environment(void) {
    if (mp_packet_cursor != 0) {
        mp_packet_cursor[0] = 0x30000009;
        mp_packet_cursor[1] = (mp_video_environment_002842E8 + 0x30) & 0xFFFFFFF;
        mp_packet_cursor[2] = 0;
        mp_packet_cursor[3] = 0x50000009;
        mp_packet_cursor += 4;
    } else {
        sce_gs_put_draw_env(mp_video_environment_002842E8 + 0x30);
    }
}
/* localdecomp:end mp_apply_draw_environment */

/* localdecomp:start mp_queue_clear */
extern u32 *mp_packet_cursor;
extern u8 mp_clear_packet[], mp_alternate_clear_packet[];
/* mp_queue_clear: Queue the normal clear packet or its alternate when alternate is set. Leave
   an inactive chain alone. */
void mp_queue_clear(s32 alternate) {
    if (mp_packet_cursor != 0) {
        mp_packet_cursor[0] = 0x30000015;
        if (alternate == 0) mp_packet_cursor[1] = (u32)mp_clear_packet;
        else mp_packet_cursor[1] = (u32)mp_alternate_clear_packet;
        mp_packet_cursor[2] = 0;
        mp_packet_cursor[3] = 0x50000015;
        mp_packet_cursor += 4;
    }
}
/* localdecomp:end mp_queue_clear */

/* localdecomp:start mp_queue_copy_environment */
extern u32 *mp_packet_cursor;
extern s32 mp_video_environment_00284400;
/* mp_queue_copy_environment: Switch to the copy target by referencing the second nine-quadword
   draw environment. */
void mp_queue_copy_environment(void) {
    mp_packet_cursor[0] = 0x30000009;
    mp_packet_cursor[1] = (mp_video_environment_00284400 + 0xC0) & 0xFFFFFFF;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000009;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_copy_environment */

/* localdecomp:start mp_queue_view_copy */
extern u32 *mp_packet_cursor;
extern u8 mp_copy_environment_packet[];
/* mp_queue_view_copy: Append the 38-quadword view copy packet prepared during video
   initialization. */
void mp_queue_view_copy(void) {
    mp_packet_cursor[0] = 0x30000026;
    mp_packet_cursor[1] = (u32)mp_copy_environment_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000026;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_view_copy */

/* localdecomp:start mp_queue_display_copy */
extern u32 *mp_packet_cursor;
extern u8 mp_display_copy_preamble[];
extern u8 mp_alternate_copy_preamble[];
extern u8 mp_display_copy_packet[];
extern u8 mp_display_copy_trailer[];
/* mp_queue_display_copy: Select a two-quadword preamble by mode, then append the display copy
   and its three-quadword trailer. */
void mp_queue_display_copy(s32 mode) {
    mp_packet_cursor[0] = 0x30000002;
    if (mode != 0) {
        mp_packet_cursor[1] = (u32)mp_display_copy_preamble;
    } else {
        mp_packet_cursor[1] = (u32)mp_alternate_copy_preamble;
    }
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000002;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = 0x30000029;
    mp_packet_cursor[1] = (u32)mp_display_copy_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000029;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = 0x30000003;
    mp_packet_cursor[1] = (u32)mp_display_copy_trailer;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = 0x50000003;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_display_copy */

LINKER_REMNANT("asm/mp_core/remnants", func_002845F0);
