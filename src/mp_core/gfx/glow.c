#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_glow_packets */
extern s32 mp_advance_vram_cursor(s32 *, s32);
extern void mp_build_glow_capture(void);
extern void mp_build_glow_composite(void);
__asm__(".extern mp_glow_small_buffer, 4");
__asm__(".extern mp_glow_source_frame, 4");
__asm__(".extern mp_glow_capture_base, 4");
__asm__(".extern mp_glow_first_buffer, 4");
extern s32 mp_glow_small_buffer, mp_glow_source_frame, mp_glow_capture_base, mp_glow_first_buffer;
extern s32 mp_effect_vram_end, D_00241494, mp_glow_second_buffer, mp_screen_effects_ready;
extern s32 mp_draw_frame_base[];
/* mp_init_glow_packets: Reserve VRAM for filtered scene copies. Build both glow passes and mark
   them ready in bit zero. */
void mp_init_glow_packets(void) {
    s32 cursor, capture, firstBuffer, secondBuffer;
    mp_glow_small_buffer = 0x3FA000;
    D_00241494 = 0x3FE000;
    mp_effect_vram_end = 0x400000;
    cursor = 0x379000;
    capture = mp_advance_vram_cursor(&cursor, 0x40000);
    cursor = 0x379000;
    mp_glow_capture_base = capture;
    firstBuffer = mp_advance_vram_cursor(&cursor, 0x40000);
    mp_glow_first_buffer = firstBuffer;
    secondBuffer = mp_advance_vram_cursor(&cursor, 0x40000);
    mp_glow_second_buffer = secondBuffer;
    mp_glow_source_frame = mp_draw_frame_base[0];
    mp_build_glow_capture();
    mp_build_glow_composite();
    mp_screen_effects_ready = mp_screen_effects_ready | 1;
}
/* localdecomp:end mp_init_glow_packets */

/* localdecomp:start mp_build_glow_capture */
#include "vu0.h"
extern void mp_emit_textured_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
__asm__(".extern mp_glow_extra_filter, 1");
__asm__(".extern mp_glow_red, 4");
__asm__(".extern mp_glow_green, 4");
__asm__(".extern mp_glow_blue, 4");
__asm__(".extern mp_glow_colour_alpha, 4");
extern s32 mp_glow_capture_packet[];
extern s32 mp_effect_width, mp_effect_height, mp_glow_small_buffer_00291838, mp_glow_source_frame_00291838, mp_glow_capture_base_00291838, mp_glow_first_buffer_00291838, mp_glow_second_buffer, mp_glow_capture_bytes;
extern u8 mp_glow_extra_filter;
extern s32 mp_glow_red, mp_glow_green, mp_glow_blue, mp_glow_colour_alpha;
extern void mp_emit_solid_strips(long **, s32, s32, s32, s32, s32);
extern void mp_scale_texture(u8 **, s32, s32, s32, s32, s32, s32);
extern void mp_clear_effect_rectangle(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void mp_filter_texture_256(s32, s32, s32);
extern void mp_filter_texture_128(s32, s32, s32);
extern void mp_filter_texture_64(s32, s32, s32);
extern void mp_blend_four_samples(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* mp_build_glow_capture: Build the scene capture chain. Reduce the picture through 256, 128 and
   64 pixel targets and combine four shifted samples at the smallest size. */
void mp_build_glow_capture(void) {
    long *start = (long *)mp_glow_capture_packet;
    long *cursor;
    s32 widthLog2, heightLog2, dimension;
    start[0] = 0x5000000000000001UL;
    start[1] = 0xEEEEEEEEEEEEEEEEUL;
    start[2] = 0;
    start[3] = 0x3F;
    start[4] = 0xA0000000A0UL;
    start[5] = 0x19;
    start[6] = 0x100000000UL;
    start[7] = 0x4F;
    start[8] = 0x60;
    start[9] = 0x15;
    start[10] = 5;
    start[11] = 9;
    start[12] = 0x3000000000000001UL;
    start[13] = 0xEEEEEEEEEEEEEEEEUL;
    start[14] = (mp_glow_capture_base_00291838 >> 13) | 0x40000;
    start[15] = 0x4D;
    start[16] = 0xFF000000FF0000UL;
    start[17] = 0x41;
    start[18] = 0x3040C;
    start[19] = 0x48;
    start[20] = 0x2400000000000001UL;
    start[21] = 1;
    start[22] = 0;
    start[23] = 0x306;
    cursor = start + 24;
    mp_emit_solid_strips(&cursor, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
    *cursor++ = 0x5000000000000001UL;
    *cursor++ = 0xEEEEEEEEEEEEEEEEUL;
    dimension = mp_effect_width;
    if (dimension & (dimension - 1)) {
        widthLog2 = 0x1F - plzcw_asm(dimension);
    } else {
        widthLog2 = 0x1E - plzcw_asm(dimension);
    }
    dimension = mp_effect_height;
    if (dimension & (dimension - 1)) {
        heightLog2 = 0x1F - plzcw_asm(dimension);
    } else {
        heightLog2 = 0x1E - plzcw_asm(dimension);
    }
    *cursor++ = ((long)mp_glow_source_frame_00291838 >> 8) | (((long)mp_effect_width >> 6) << 14) | ((long)widthLog2 << 26) | ((long)heightLog2 << 30) | 0x400000000UL;
    *cursor++ = 7;
    *cursor++ = (mp_glow_capture_base_00291838 >> 13) | 0x40000;
    *cursor++ = 0x4D;
    *cursor++ = 0xFF000000FF0000UL;
    *cursor++ = 0x41;
    *cursor++ = 0x3040D;
    *cursor++ = 0x48;
    *cursor++ = 0x8000000088UL;
    *cursor++ = 0x43;
    *cursor++ = 0x2400000000000001UL;
    *cursor++ = 1;
    *cursor++ = mp_glow_red | ((long)mp_glow_green << 8) | ((long)mp_glow_blue << 16) | ((long)mp_glow_colour_alpha << 24);
    *cursor++ = 0x316;
    mp_emit_textured_strips(&cursor, 0x98, 0x98, 0, 0, 0x1098, 0x1098, mp_effect_width << 4, mp_effect_height << 4);
    *cursor++ = 0x1000000000008001UL;
    *cursor++ = 0xEEEEEEEEEEEEEEEEUL;
    *cursor++ = 0;
    *cursor++ = 0x3F;
    *cursor++ = 0x1000000000000001UL;
    *cursor++ = 0xEEEEEEEEEEEEEEEEUL;
    *cursor++ = 0x30802;
    *cursor++ = 0x48;
    if (mp_glow_extra_filter == 1) {
        mp_filter_texture_256((s32)&cursor, mp_glow_capture_base_00291838, mp_glow_second_buffer);
        mp_filter_texture_256((s32)&cursor, mp_glow_capture_base_00291838, mp_glow_second_buffer);
    }
    mp_scale_texture((u8 **)&cursor, mp_glow_capture_base_00291838, 0x100, 0x100, mp_glow_second_buffer, 0x80, 0x80);
    mp_filter_texture_128((s32)&cursor, mp_glow_second_buffer, mp_glow_first_buffer_00291838);
    if (mp_glow_extra_filter == 1) {
        mp_filter_texture_128((s32)&cursor, mp_glow_second_buffer, mp_glow_first_buffer_00291838);
    }
    mp_scale_texture((u8 **)&cursor, mp_glow_first_buffer_00291838, 0x80, 0x80, mp_glow_second_buffer, 0x40, 0x40);
    mp_filter_texture_64((s32)&cursor, mp_glow_second_buffer, mp_glow_first_buffer_00291838);
    mp_filter_texture_64((s32)&cursor, mp_glow_second_buffer, mp_glow_first_buffer_00291838);
    mp_filter_texture_64((s32)&cursor, mp_glow_second_buffer, mp_glow_first_buffer_00291838);
    mp_clear_effect_rectangle(&cursor, mp_glow_first_buffer_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    mp_clear_effect_rectangle(&cursor, mp_glow_small_buffer_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    mp_blend_four_samples(&cursor, mp_glow_second_buffer, 0x40, 0x40, 1, 6, 6, mp_glow_first_buffer_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    mp_blend_four_samples(&cursor, mp_glow_first_buffer_00291838, 0x40, 0x40, 1, 6, 6, mp_glow_small_buffer_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    mp_glow_capture_bytes = (u8 *)cursor - (u8 *)start;
}
/* localdecomp:end mp_build_glow_capture */

/* localdecomp:start mp_build_glow_composite */
__asm__(".extern mp_glow_alpha, 4");
extern s32 mp_glow_small_buffer_00291F50, mp_glow_second_buffer, mp_glow_first_buffer_00291F50, mp_glow_alpha, mp_glow_composite_bytes;
extern u8 mp_glow_composite_packet[];
extern void mp_scale_texture(u8 **, s32, s32, s32, s32, s32, s32);
extern void mp_filter_texture_256();
extern void mp_composite_screen_texture(u8 **, s32, s32, s32, s32, s32, s32);
/* mp_build_glow_composite: Build the return pass that enlarges the 64-pixel capture, filters it
   and adds it to the frame. */
void mp_build_glow_composite(void) {
    u8 *cursor = mp_glow_composite_packet;
    mp_scale_texture(&cursor, mp_glow_small_buffer_00291F50, 0x40, 0x40, mp_glow_second_buffer, 0x80, 0x80);
    mp_scale_texture(&cursor, mp_glow_second_buffer, 0x80, 0x80, mp_glow_first_buffer_00291F50, 0x100, 0x100);
    mp_filter_texture_256((s32)&cursor, mp_glow_first_buffer_00291F50, mp_glow_second_buffer);
    mp_composite_screen_texture(&cursor, mp_glow_first_buffer_00291F50, 0x100, 0x100, 1, 0, mp_glow_alpha);
    mp_glow_composite_bytes = cursor - mp_glow_composite_packet;
}
/* localdecomp:end mp_build_glow_composite */

/* localdecomp:start mp_queue_glow_capture */
extern s32 mp_glow_capture_bytes;
extern u32 *mp_packet_cursor;
__asm__(".extern mp_effect_reserved_vram, 4");
extern s32 mp_effect_reserved_vram;
extern s32 mp_glow_capture_packet[];
/* mp_queue_glow_capture: Reserve texture space and append a DMA reference to the prepared glow
   capture packet. */
void mp_queue_glow_capture(void) {
    mp_effect_reserved_vram = 0x6000;
    mp_packet_cursor[0] = (mp_glow_capture_bytes >> 4) | 0x30000000;
    mp_packet_cursor[1] = (u32)mp_glow_capture_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = (mp_glow_capture_bytes >> 4) | 0x50000000;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_glow_capture */

/* localdecomp:start mp_queue_glow_composite */
__asm__(".extern mp_effect_reserved_vram, 4");
__asm__(".extern mp_effect_reserved_vram, 4");
extern u32 *mp_packet_cursor;
extern s32 mp_glow_composite_bytes;
extern u8 mp_glow_composite_packet[];
extern s32 mp_effect_reserved_vram;
/* mp_queue_glow_composite: Append the glow composite packet and release the temporary texture
   reservation. */
void mp_queue_glow_composite(void) {
    mp_packet_cursor[0] = (mp_glow_composite_bytes >> 4) | 0x30000000;
    mp_packet_cursor[1] = (u32)mp_glow_composite_packet;
    mp_packet_cursor[2] = 0;
    mp_packet_cursor[3] = (mp_glow_composite_bytes >> 4) | 0x50000000;
    mp_effect_reserved_vram = 0;
    mp_packet_cursor += 4;
}
/* localdecomp:end mp_queue_glow_composite */
