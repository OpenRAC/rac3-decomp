#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_init_screen_effects(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_build_blur_capture */
#include "vu0.h"
__asm__(".extern mp_blur_second_buffer_00292A10, 4");
extern s32 mp_effect_width_00292A10;
extern s32 mp_effect_height_00292A10;
extern s32 mp_blur_first_buffer_00292A10;
extern s32 mp_blur_source_frame_00292A10;
extern s32 mp_blur_second_buffer_00292A10;
extern s32 mp_blur_capture_bytes_00292A10;
extern u8 mp_blur_capture_packet_00292A10[];
extern void mp_scale_texture(u8 **, s32, s32, s32, s32, s32, s32);
extern void mp_filter_texture_256();
/* mp_build_blur_capture: Prepare a 256-pixel copy of the frame and filter it twice. Save the
   packet length for DMA submission. */
void mp_build_blur_capture(void) {
    u8 *cursor;
    unsigned long *header = (unsigned long *)mp_blur_capture_packet_00292A10;
    header[0] = 0x5000000000000001UL;
    header[1] = 0xEEEEEEEEEEEEEEEEUL;
    header[2] = 0;
    header[3] = 0x3F;
    header[4] = 0xA0000000A0UL;
    header[5] = 0x19;
    header[6] = 0x100000000UL;
    header[7] = 0x4F;
    header[8] = 0x60;
    header[9] = 0x15;
    header[10] = 5;
    header[11] = 9;
    cursor = mp_blur_capture_packet_00292A10 + 0x60;
    mp_scale_texture(&cursor, mp_blur_source_frame_00292A10, mp_effect_width_00292A10, mp_effect_height_00292A10, mp_blur_first_buffer_00292A10, 0x100, 0x100);
    mp_filter_texture_256((s32)&cursor, mp_blur_first_buffer_00292A10, mp_blur_second_buffer_00292A10);
    mp_filter_texture_256((s32)&cursor, mp_blur_first_buffer_00292A10, mp_blur_second_buffer_00292A10);
    mp_blur_capture_bytes_00292A10 = cursor - mp_blur_capture_packet_00292A10;
}
/* localdecomp:end mp_build_blur_capture */

/* localdecomp:start mp_build_blur_composite */
extern s32 mp_effect_width_00292B50;
extern s32 mp_effect_height_00292B50;
extern s32 mp_blur_first_buffer_00292B50;
extern s32 mp_blur_composite_bytes_00292B50;
extern u8 mp_blur_composite_packet[];
extern s32 mp_emit_depth_rectangle();
extern void mp_composite_screen_texture(u8 **, s32, s32, s32, s32, s32, s32);
__asm__(".extern mp_effect_width_00292B50, 16");
__asm__(".extern mp_effect_height_00292B50, 16");
__asm__(".extern mp_blur_first_buffer_00292B50, 16");
__asm__(".extern mp_blur_composite_bytes_00292B50, 16");
extern s32 mp_emit_depth_overlay();
extern s32 mp_emit_depth_strips();
/* mp_build_blur_composite: Construct the depth passes and composite the filtered image over the
   full screen. Save the resulting byte count. */
void mp_build_blur_composite(void) {
    u8 *cursor;
    cursor = mp_blur_composite_packet;
    mp_emit_depth_overlay(&cursor, mp_effect_width_00292B50, mp_effect_height_00292B50, mp_effect_width_00292B50 >> 6, 0, 0, (mp_effect_width_00292B50 + 1) << 4, (mp_effect_height_00292B50 + 1) << 4);
    mp_emit_depth_strips(&cursor, 1);
    mp_emit_depth_rectangle(&cursor, mp_effect_width_00292B50, mp_effect_height_00292B50, mp_effect_width_00292B50 >> 6, 0, 0, (mp_effect_width_00292B50 + 1) << 4, (mp_effect_height_00292B50 + 1) << 4, 0xFF82FF);
    mp_composite_screen_texture(&cursor, mp_blur_first_buffer_00292B50, 0x100, 0x100, 0, 1, 0x80);
    mp_blur_composite_bytes_00292B50 = (s32)cursor - (s32)mp_blur_composite_packet;
}
/* localdecomp:end mp_build_blur_composite */

/* localdecomp:start mp_init_blur_packets */
__asm__(".extern mp_blur_second_buffer, 4");
__asm__(".extern mp_blur_source_frame, 4");
extern s32 mp_advance_vram_cursor();
extern void mp_build_blur_capture(void);
extern void mp_build_blur_composite(void);
extern s32 mp_blur_second_buffer;
extern s32 mp_blur_source_frame;
extern s32 mp_blur_first_buffer;
extern s32 mp_draw_frame_base[];
extern s32 mp_screen_effects_ready;
/* mp_init_blur_packets: Reserve two work buffers, build both blur packets and mark them ready
   in bit one. */
void mp_init_blur_packets(void) {
    s32 cursor[4];
    cursor[0] = 0x37C000;
    mp_blur_second_buffer = mp_advance_vram_cursor(cursor, 0x40000);
    mp_blur_first_buffer = mp_advance_vram_cursor(cursor, 0x40000);
    mp_blur_source_frame = mp_draw_frame_base[0];
    mp_build_blur_capture();
    mp_build_blur_composite();
    mp_screen_effects_ready |= 2;
}
/* localdecomp:end mp_init_blur_packets */

/* localdecomp:start mp_queue_blur */
#include "vu0.h"
extern u32 *mp_packet_cursor;
extern s32 mp_blur_capture_bytes;
extern s32 mp_blur_composite_bytes;
extern u8 mp_blur_capture_packet[];
extern u8 mp_blur_composite_packet[];
/* mp_queue_blur: Append references to the capture and composite packets in order for the
   requested screen blur. */
void mp_queue_blur(void) {
    mp_packet_cursor[0] = (mp_blur_capture_bytes >> 4) | 0x30000000;
    mp_packet_cursor[1] = (u32)mp_blur_capture_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = (mp_blur_capture_bytes >> 4) | 0x50000000;
    mp_packet_cursor += 4;
    mp_packet_cursor[0] = (mp_blur_composite_bytes >> 4) | 0x30000000;
    mp_packet_cursor[1] = (u32)mp_blur_composite_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = (mp_blur_composite_bytes >> 4) | 0x50000000;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_blur */

/* localdecomp:start mp_init_screen_effects */
typedef struct { u8 pad[0x150]; s16 width; s16 height; } EffectDisplay;
extern EffectDisplay mp_video_state;
extern s32 mp_effect_height;
extern s32 mp_effect_width;
extern void mp_init_glow_packets();
extern void mp_init_blur_packets();
/* mp_init_screen_effects: Read the current display dimensions before allocating the glow and
   blur buffers and building their packets. */
void mp_init_screen_effects(void) {
    EffectDisplay *display = &mp_video_state;
    mp_effect_width = display->width;
    mp_effect_height = display->height;
    mp_init_glow_packets();
    mp_init_blur_packets();
}
/* localdecomp:end mp_init_screen_effects */
