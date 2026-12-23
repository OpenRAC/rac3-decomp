#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/bloom_init.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void glow_draw_composite(void);
extern void glow_draw_composite();
/* --- end of declarations from other files --- */

/* declarations of 3D6C70.c's earlier functions (tools/port_from_us.py) */
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 screen_effect_width;
extern s32 screen_effect_height;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern void blur_buffer(s32, s32, s32, s32, s32);
extern void blur_buffer(s32, s32, s32, s32, s32);
extern void blur_buffer(s32, s32, s32, s32, s32);

/* localdecomp:start func_003D80E8 */
extern s32 vram_reserve(s32 *, s32);
extern void glow_build_blur_chain(void);
extern void glow_build_composite_chain(void);
__asm__(".extern D_001D5608, 4");
__asm__(".extern D_001D5610, 4");
__asm__(".extern D_001D5614, 4");
__asm__(".extern D_001D561C, 4");
extern s32 bloom_result_buffer, bloom_frame_buffer, bloom_bright_buffer, bloom_blur_buffer;
extern s32 D_001D5624, D_001D560C, bloom_temp_buffer, screen_effect_ready_flags;
extern s32 gs_frame_buffer_address[];
/* Sets up the screen blur effect (probably bloom): allocates its buffers in graphics memory,
   takes the frame buffer address from `gs_frame_buffer_address`, builds both fixed DMA packets and sets bit 0
   of `screen_effect_ready_flags`. */
void glow_init(void) {
    s32 vram_cursor, full_buffer, quarter_buffer, half_buffer;
    bloom_result_buffer = 0x3FA000;
    D_001D560C = 0x3FE000;
    D_001D5624 = 0x400000;
    vram_cursor = 0x379000;
    full_buffer = vram_reserve(&vram_cursor, 0x40000);
    vram_cursor = 0x379000;
    bloom_bright_buffer = full_buffer;
    quarter_buffer = vram_reserve(&vram_cursor, 0x40000);
    bloom_blur_buffer = quarter_buffer;
    half_buffer = vram_reserve(&vram_cursor, 0x40000);
    bloom_temp_buffer = half_buffer;
    bloom_frame_buffer = gs_frame_buffer_address[0];
    glow_build_blur_chain();
    glow_build_composite_chain();
    screen_effect_ready_flags = screen_effect_ready_flags | 1;
}
/* localdecomp:end func_003D80E8 */

/* localdecomp:start func_003D81A0 */
__asm__(".extern D_001D936C, 1");
__asm__(".extern D_001D9350, 4");
__asm__(".extern D_001D9354, 4");
__asm__(".extern D_001D9358, 4");
__asm__(".extern D_001D935C, 4");
extern s32 bloom_downsample_packet[];
extern s32 screen_effect_width, screen_effect_height, bloom_result_buffer_003D81A0, bloom_frame_buffer_003D81A0, bloom_bright_buffer_003D81A0, bloom_blur_buffer_003D81A0, bloom_temp_buffer, bloom_downsample_packet_size;
extern u8 bloom_extra_blur;
extern s32 bloom_tint_red, bloom_tint_green, bloom_tint_blue, bloom_tint_alpha;
extern void emit_rect_strips(long **, s32, s32, s32, s32, s32);
extern void copy_buffer_scaled(u8 **, s32, s32, s32, s32, s32, s32);
extern void clear_effect_rectangle(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void blur_buffer_256(s32, s32, s32);
extern void blur_buffer_128(s32, s32, s32);
extern void blur_buffer_64(s32, s32, s32);
extern void blend_four_samples(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Builds the fixed packet in `bloom_downsample_packet` that extracts the bright parts of the frame and reduces
   and blurs them through 256, 128 and 64 pixel buffers, and stores its length in `bloom_downsample_packet_size`.
   `bloom_extra_blur` == 1 adds extra blur passes. */
void glow_build_blur_chain(void) {
    long *packet_start = (long *)bloom_downsample_packet;
    long *packet;
    s32 log2_width, log2_height, size;
    packet_start[0] = 0x5000000000000001UL;
    packet_start[1] = 0xEEEEEEEEEEEEEEEEUL;
    packet_start[2] = 0;
    packet_start[3] = 0x3F;
    packet_start[4] = 0xA0000000A0UL;
    packet_start[5] = 0x19;
    packet_start[6] = 0x100000000UL;
    packet_start[7] = 0x4F;
    packet_start[8] = 0x60;
    packet_start[9] = 0x15;
    packet_start[10] = 5;
    packet_start[11] = 9;
    packet_start[12] = 0x3000000000000001UL;
    packet_start[13] = 0xEEEEEEEEEEEEEEEEUL;
    packet_start[14] = (bloom_bright_buffer_003D81A0 >> 13) | 0x40000;
    packet_start[15] = 0x4D;
    packet_start[16] = 0xFF000000FF0000UL;
    packet_start[17] = 0x41;
    packet_start[18] = 0x3040C;
    packet_start[19] = 0x48;
    packet_start[20] = 0x2400000000000001UL;
    packet_start[21] = 1;
    packet_start[22] = 0;
    packet_start[23] = 0x306;
    packet = packet_start + 24;
    emit_rect_strips(&packet, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
    *packet++ = 0x5000000000000001UL;
    *packet++ = 0xEEEEEEEEEEEEEEEEUL;
    size = screen_effect_width;
    if (size & (size - 1)) {
        log2_width = 0x1F - plzcw_asm(size);
    } else {
        log2_width = 0x1E - plzcw_asm(size);
    }
    size = screen_effect_height;
    if (size & (size - 1)) {
        log2_height = 0x1F - plzcw_asm(size);
    } else {
        log2_height = 0x1E - plzcw_asm(size);
    }
    *packet++ = ((long)bloom_frame_buffer_003D81A0 >> 8) | (((long)screen_effect_width >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | 0x400000000UL;
    *packet++ = 7;
    *packet++ = (bloom_bright_buffer_003D81A0 >> 13) | 0x40000;
    *packet++ = 0x4D;
    *packet++ = 0xFF000000FF0000UL;
    *packet++ = 0x41;
    *packet++ = 0x3040D;
    *packet++ = 0x48;
    *packet++ = 0x8000000088UL;
    *packet++ = 0x43;
    *packet++ = 0x2400000000000001UL;
    *packet++ = 1;
    *packet++ = bloom_tint_red | ((long)bloom_tint_green << 8) | ((long)bloom_tint_blue << 16) | ((long)bloom_tint_alpha << 24);
    *packet++ = 0x316;
    emit_textured_rect_strips(&packet, 0x98, 0x98, 0, 0, 0x1098, 0x1098, screen_effect_width << 4, screen_effect_height << 4);
    *packet++ = 0x1000000000008001UL;
    *packet++ = 0xEEEEEEEEEEEEEEEEUL;
    *packet++ = 0;
    *packet++ = 0x3F;
    *packet++ = 0x1000000000000001UL;
    *packet++ = 0xEEEEEEEEEEEEEEEEUL;
    *packet++ = 0x30802;
    *packet++ = 0x48;
    if (bloom_extra_blur == 1) {
        blur_buffer_256((s32)&packet, bloom_bright_buffer_003D81A0, bloom_temp_buffer);
        blur_buffer_256((s32)&packet, bloom_bright_buffer_003D81A0, bloom_temp_buffer);
    }
    copy_buffer_scaled((u8 **)&packet, bloom_bright_buffer_003D81A0, 0x100, 0x100, bloom_temp_buffer, 0x80, 0x80);
    blur_buffer_128((s32)&packet, bloom_temp_buffer, bloom_blur_buffer_003D81A0);
    if (bloom_extra_blur == 1) {
        blur_buffer_128((s32)&packet, bloom_temp_buffer, bloom_blur_buffer_003D81A0);
    }
    copy_buffer_scaled((u8 **)&packet, bloom_blur_buffer_003D81A0, 0x80, 0x80, bloom_temp_buffer, 0x40, 0x40);
    blur_buffer_64((s32)&packet, bloom_temp_buffer, bloom_blur_buffer_003D81A0);
    blur_buffer_64((s32)&packet, bloom_temp_buffer, bloom_blur_buffer_003D81A0);
    blur_buffer_64((s32)&packet, bloom_temp_buffer, bloom_blur_buffer_003D81A0);
    clear_effect_rectangle(&packet, bloom_blur_buffer_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    clear_effect_rectangle(&packet, bloom_result_buffer_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    blend_four_samples(&packet, bloom_temp_buffer, 0x40, 0x40, 1, 6, 6, bloom_blur_buffer_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    blend_four_samples(&packet, bloom_blur_buffer_003D81A0, 0x40, 0x40, 1, 6, 6, bloom_result_buffer_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    bloom_downsample_packet_size = (u8 *)packet - (u8 *)packet_start;
}
/* localdecomp:end func_003D81A0 */

/* localdecomp:start func_003D88B8 */
__asm__(".extern D_001D9360, 4");
extern s32 bloom_result_buffer_003D88B8, bloom_temp_buffer, bloom_blur_buffer_003D88B8, bloom_strength, bloom_composite_packet_size;
extern u8 bloom_composite_packet[];
extern void copy_buffer_scaled(u8 **, s32, s32, s32, s32, s32, s32);
extern void blur_buffer_256();
extern void draw_buffer_to_screen(u8 **, s32, s32, s32, s32, s32, s32);
/* Builds the fixed packet in `bloom_composite_packet` that enlarges the blurred buffers again and draws the
   result additively over the screen with strength `bloom_strength`, and stores its length in
   `bloom_composite_packet_size`. */
void glow_build_composite_chain(void) {
    u8 *packet = bloom_composite_packet;
    copy_buffer_scaled(&packet, bloom_result_buffer_003D88B8, 0x40, 0x40, bloom_temp_buffer, 0x80, 0x80);
    copy_buffer_scaled(&packet, bloom_temp_buffer, 0x80, 0x80, bloom_blur_buffer_003D88B8, 0x100, 0x100);
    blur_buffer_256(&packet, bloom_blur_buffer_003D88B8, bloom_temp_buffer);
    draw_buffer_to_screen(&packet, bloom_blur_buffer_003D88B8, 0x100, 0x100, 1, 0, bloom_strength);
    bloom_composite_packet_size = packet - bloom_composite_packet;
}
/* localdecomp:end func_003D88B8 */

/* localdecomp:start func_003D8978 */
extern s32 bloom_downsample_packet_size;
extern u32 *packet_write_ptr;
__asm__(".extern D_001D934C, 4");
extern s32 vram_top_reserved;
extern s32 bloom_downsample_packet[];
/* Queues the first blur packet (`bloom_downsample_packet`) on the DMA list and sets `vram_top_reserved` to 0x6000. */
void glow_draw_blur(void) {
    vram_top_reserved = 0x6000;
    packet_write_ptr[0] = (bloom_downsample_packet_size >> 4) | 0x30000000;
    packet_write_ptr[1] = (u32)bloom_downsample_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = (bloom_downsample_packet_size >> 4) | 0x50000000;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003D8978 */

/* localdecomp:start func_003D89F8 */
__asm__(".extern D_001D934C, 4");
extern u32 *packet_write_ptr;
extern s32 bloom_composite_packet_size;
extern u8 bloom_composite_packet[];
extern s32 vram_top_reserved;
/* Queues the composite blur packet (`bloom_composite_packet`) on the DMA list and clears `vram_top_reserved`. */
void glow_draw_composite(void) {
    packet_write_ptr[0] = (bloom_composite_packet_size >> 4) | 0x30000000;
    packet_write_ptr[1] = (u32)bloom_composite_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = (bloom_composite_packet_size >> 4) | 0x50000000;
    vram_top_reserved = 0;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003D89F8 */

/* localdecomp:start func_003D8A70 */
extern s32 gs_buffer_addresses[];
/* Draws a white rectangle into the depth buffer, treated as a color frame, with a subtracting
   blend, which inverts the stored depth; the depth buffer address comes from `gs_buffer_addresses` word 2. */
void front_emit_invert_depth(unsigned long **packet, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1) {
    *(*packet)++ = 0x7000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = ((long)gs_buffer_addresses[2] >> 13) | ((long)buffer_width << 16) | 0xFF00000001000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = (gs_buffer_addresses[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x80000000A4UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x346;
    *(*packet)++ = 0xFFFFFFFFUL;
    *(*packet)++ = (long)x0 | ((long)y0 << 16);
    *(*packet)++ = (long)x1 | ((long)y1 << 16);
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (gs_buffer_addresses[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D8A70 */

/* localdecomp:start func_003D8D50 */
extern s32 gs_buffer_addresses[];
/* Reads the depth buffer back as a texture and draws it into the frame in 32 narrow columns
   through a write mask, probably moving depth bits into the alpha channel. The flag picks the
   texture register value and vertex alpha (0x40 or 0x80). */
void front_emit_depth_to_alpha(unsigned long **packet, s32 flag) {
    s32 i;
    s32 column_x, column_u;
    long step_x, step_u; /* steps kept in registers, not folded into the adds */
    *(*packet)++ = 0x8000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (gs_buffer_addresses[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = (gs_buffer_addresses[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x30000;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = 0x33F000001FF0000UL;
    *(*packet)++ = 0x41;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x15;
    if (flag) {
        *(*packet)++ = (gs_buffer_addresses[2] >> 8) | 0x2B220000 | 0x680000000UL;
        *(*packet)++ = 7;
    } else {
        *(*packet)++ = 7;
        *(*packet)++ = (gs_buffer_addresses[2] >> 8) | 0x2B220000 | 0xE80000000UL;
    }
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    if (flag) {
        *(*packet)++ = 0x3F80000040808080UL;
    } else {
        *(*packet)++ = 0x3F80000080808080UL;
    }
    *(*packet)++ = 0x316;
    *(*packet)++ = 0x4400000000008020UL;
    *(*packet)++ = 0x5353;
    column_x = 8;
    column_u = 8;
    step_x = 0x10;
    step_u = 0x10;
    for (i = 0; i < 32; i++) {
        *(*packet)++ = ((column_x << 4) - 0x78) | 0x80000;
        *(*packet)++ = column_u << 4;
        *(*packet)++ = ((column_x << 4) + 8) | 0x34080000;
        *(*packet)++ = ((column_u << 4) + 0x80) | 0x34000000;
        column_x += step_x;
        column_u += step_u;
    }
}
/* localdecomp:end func_003D8D50 */
