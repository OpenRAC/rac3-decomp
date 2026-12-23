#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/effects/glow_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void glow_draw_composite(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void glow_draw_composite();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D7D30 */
extern s32 vram_reserve(s32 *, s32);
extern void glow_build_blur_chain(void);
extern void glow_build_composite_chain(void);
__asm__(".extern D_001D5608, 4");
__asm__(".extern D_001D5610, 4");
__asm__(".extern D_001D5614, 4");
__asm__(".extern D_001D561C, 4");
__asm__(".extern D_001D5624, 16");
__asm__(".extern D_001D560C, 16");
__asm__(".extern D_001D5620, 16");
__asm__(".extern D_001D55EC, 16");
extern s32 front_bloom_result_buffer, front_bloom_frame_buffer, front_bloom_bright_buffer, front_bloom_blur_buffer;
extern s32 D_001D5624, D_001D560C, front_bloom_temp_buffer, front_screen_effect_ready_flags;
extern s32 gs_frame_buffer_address[];
/* Sets up the glow effect: assigns VRAM addresses to its buffers, builds its two DMA chains and
   sets bit 0 of `front_screen_effect_ready_flags`. */
void glow_init(void) {
    s32 vram_next, r1, r2, r3;
    front_bloom_result_buffer = 0x3FA000;
    D_001D560C = 0x3FE000;
    D_001D5624 = 0x400000;
    vram_next = 0x379000;
    r1 = vram_reserve(&vram_next, 0x40000);
    vram_next = 0x379000;
    front_bloom_bright_buffer = r1;
    r2 = vram_reserve(&vram_next, 0x40000);
    front_bloom_blur_buffer = r2;
    r3 = vram_reserve(&vram_next, 0x40000);
    front_bloom_temp_buffer = r3;
    front_bloom_frame_buffer = gs_frame_buffer_address[0];
    glow_build_blur_chain();
    glow_build_composite_chain();
    front_screen_effect_ready_flags = front_screen_effect_ready_flags | 1;
}
/* localdecomp:end func_003D7D30 */

extern s32 front_bloom_downsample_packet[];
extern s32 front_screen_effect_width, front_screen_effect_height, front_bloom_result_buffer_003D7DE8, front_bloom_frame_buffer_003D7DE8, front_bloom_bright_buffer_003D7DE8, front_bloom_blur_buffer_003D7DE8, front_bloom_temp_buffer, front_bloom_downsample_packet_size;
extern u8 front_bloom_extra_blur;
extern s32 front_bloom_tint_red, front_bloom_tint_green, front_bloom_tint_blue, front_bloom_tint_alpha;
extern void clear_effect_rectangle(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void blend_four_samples(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003D7DE8 */
#include "vu0.h"
/* `glow_build_blur_chain` log:
   1. boot_elf twin func_003D81A0 (src/boot_elf/text/3D80E8.c) with callees renamed through
      config/frontend_pairs.tsv, `emit_textured_rect_strips` declared: MATCH (PAL and --version us), try_in_context
      MATCH + file compiles; but it needs the twin's four `__asm__("plzcw ...")`, which the rules forbid.
   2. SN cc1's __builtin_plzcw (probe_plzcw.c, probe_plzcw2.c here): it takes and returns TImode;
      s32 -> TI adds move+por before plzcw, TI -> s32 adds por+dsll32+dsra32 after (or dsubu when kept
      64-bit); a plain s32 operand is "unsupported wide integer operation". Retail is a bare
      `plzcw $3,$3` + `subu`. No C form: BLOCKED on plzcw. */
__asm__(".extern D_001D936C, 1");
__asm__(".extern D_001D9350, 4");
__asm__(".extern D_001D9354, 4");
__asm__(".extern D_001D9358, 4");
__asm__(".extern D_001D935C, 4");
extern s32 front_bloom_downsample_packet[];
extern s32 front_screen_effect_width, front_screen_effect_height, front_bloom_result_buffer_003D7DE8, front_bloom_frame_buffer_003D7DE8, front_bloom_bright_buffer_003D7DE8, front_bloom_blur_buffer_003D7DE8, front_bloom_temp_buffer, front_bloom_downsample_packet_size;
extern u8 front_bloom_extra_blur;
extern s32 front_bloom_tint_red, front_bloom_tint_green, front_bloom_tint_blue, front_bloom_tint_alpha;
extern void emit_rect_strips(long **, s32, s32, s32, s32, s32);
extern void copy_buffer_scaled(u8 **, s32, s32, s32, s32, s32, s32);
extern void clear_effect_rectangle(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern void blur_buffer_256(s32, s32, s32);
extern void blur_buffer_128(s32, s32, s32);
extern void blur_buffer_64(s32, s32, s32);
extern void blend_four_samples(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Builds the glow's first DMA chain at `front_bloom_downsample_packet` (clear, copy the screen to a small buffer,
   blur at falling sizes and blend together) and stores its length in `front_bloom_downsample_packet_size`. */
void glow_build_blur_chain(void) {
    long *chain = (long *)front_bloom_downsample_packet;
    long *out;
    s32 log_w, log_h, size;
    chain[0] = 0x5000000000000001UL;
    chain[1] = 0xEEEEEEEEEEEEEEEEUL;
    chain[2] = 0;
    chain[3] = 0x3F;
    chain[4] = 0xA0000000A0UL;
    chain[5] = 0x19;
    chain[6] = 0x100000000UL;
    chain[7] = 0x4F;
    chain[8] = 0x60;
    chain[9] = 0x15;
    chain[10] = 5;
    chain[11] = 9;
    chain[12] = 0x3000000000000001UL;
    chain[13] = 0xEEEEEEEEEEEEEEEEUL;
    chain[14] = (front_bloom_bright_buffer_003D7DE8 >> 13) | 0x40000;
    chain[15] = 0x4D;
    chain[16] = 0xFF000000FF0000UL;
    chain[17] = 0x41;
    chain[18] = 0x3040C;
    chain[19] = 0x48;
    chain[20] = 0x2400000000000001UL;
    chain[21] = 1;
    chain[22] = 0;
    chain[23] = 0x306;
    out = chain + 24;
    emit_rect_strips(&out, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
    *out++ = 0x5000000000000001UL;
    *out++ = 0xEEEEEEEEEEEEEEEEUL;
    size = front_screen_effect_width;
    if (size & (size - 1)) {
        log_w = 0x1F - plzcw_asm(size);
    } else {
        log_w = 0x1E - plzcw_asm(size);
    }
    size = front_screen_effect_height;
    if (size & (size - 1)) {
        log_h = 0x1F - plzcw_asm(size);
    } else {
        log_h = 0x1E - plzcw_asm(size);
    }
    *out++ = ((long)front_bloom_frame_buffer_003D7DE8 >> 8) | (((long)front_screen_effect_width >> 6) << 14) | ((long)log_w << 26) | ((long)log_h << 30) | 0x400000000UL;
    *out++ = 7;
    *out++ = (front_bloom_bright_buffer_003D7DE8 >> 13) | 0x40000;
    *out++ = 0x4D;
    *out++ = 0xFF000000FF0000UL;
    *out++ = 0x41;
    *out++ = 0x3040D;
    *out++ = 0x48;
    *out++ = 0x8000000088UL;
    *out++ = 0x43;
    *out++ = 0x2400000000000001UL;
    *out++ = 1;
    *out++ = front_bloom_tint_red | ((long)front_bloom_tint_green << 8) | ((long)front_bloom_tint_blue << 16) | ((long)front_bloom_tint_alpha << 24);
    *out++ = 0x316;
    emit_textured_rect_strips(&out, 0x98, 0x98, 0, 0, 0x1098, 0x1098, front_screen_effect_width << 4, front_screen_effect_height << 4);
    *out++ = 0x1000000000008001UL;
    *out++ = 0xEEEEEEEEEEEEEEEEUL;
    *out++ = 0;
    *out++ = 0x3F;
    *out++ = 0x1000000000000001UL;
    *out++ = 0xEEEEEEEEEEEEEEEEUL;
    *out++ = 0x30802;
    *out++ = 0x48;
    if (front_bloom_extra_blur == 1) {
        blur_buffer_256((s32)&out, front_bloom_bright_buffer_003D7DE8, front_bloom_temp_buffer);
        blur_buffer_256((s32)&out, front_bloom_bright_buffer_003D7DE8, front_bloom_temp_buffer);
    }
    copy_buffer_scaled((u8 **)&out, front_bloom_bright_buffer_003D7DE8, 0x100, 0x100, front_bloom_temp_buffer, 0x80, 0x80);
    blur_buffer_128((s32)&out, front_bloom_temp_buffer, front_bloom_blur_buffer_003D7DE8);
    if (front_bloom_extra_blur == 1) {
        blur_buffer_128((s32)&out, front_bloom_temp_buffer, front_bloom_blur_buffer_003D7DE8);
    }
    copy_buffer_scaled((u8 **)&out, front_bloom_blur_buffer_003D7DE8, 0x80, 0x80, front_bloom_temp_buffer, 0x40, 0x40);
    blur_buffer_64((s32)&out, front_bloom_temp_buffer, front_bloom_blur_buffer_003D7DE8);
    blur_buffer_64((s32)&out, front_bloom_temp_buffer, front_bloom_blur_buffer_003D7DE8);
    blur_buffer_64((s32)&out, front_bloom_temp_buffer, front_bloom_blur_buffer_003D7DE8);
    clear_effect_rectangle(&out, front_bloom_blur_buffer_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    clear_effect_rectangle(&out, front_bloom_result_buffer_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    blend_four_samples(&out, front_bloom_temp_buffer, 0x40, 0x40, 1, 6, 6, front_bloom_blur_buffer_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    blend_four_samples(&out, front_bloom_blur_buffer_003D7DE8, 0x40, 0x40, 1, 6, 6, front_bloom_result_buffer_003D7DE8, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    front_bloom_downsample_packet_size = (u8 *)out - (u8 *)chain;
}
/* localdecomp:end func_003D7DE8 */

extern s32 front_bloom_result_buffer_003D8500, front_bloom_temp_buffer, front_bloom_blur_buffer_003D8500, front_bloom_strength, front_bloom_composite_packet_size;
extern u8 front_bloom_composite_packet[];
extern void draw_buffer_to_screen(u8 **, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003D8500 */
__asm__(".extern D_001D9360, 4");
extern s32 front_bloom_result_buffer_003D8500, front_bloom_temp_buffer, front_bloom_blur_buffer_003D8500, front_bloom_strength, front_bloom_composite_packet_size;
extern u8 front_bloom_composite_packet[];
extern void copy_buffer_scaled(u8 **, s32, s32, s32, s32, s32, s32);
extern void blur_buffer_256();
extern void draw_buffer_to_screen(u8 **, s32, s32, s32, s32, s32, s32);
/* Builds the glow's second DMA chain at `front_bloom_composite_packet`, which scales and blurs the result and draws
   it over the screen additively, and stores its length in `front_bloom_composite_packet_size`. */
void glow_build_composite_chain(void) {
    u8 *out = front_bloom_composite_packet;
    copy_buffer_scaled(&out, front_bloom_result_buffer_003D8500, 0x40, 0x40, front_bloom_temp_buffer, 0x80, 0x80);
    copy_buffer_scaled(&out, front_bloom_temp_buffer, 0x80, 0x80, front_bloom_blur_buffer_003D8500, 0x100, 0x100);
    blur_buffer_256(&out, front_bloom_blur_buffer_003D8500, front_bloom_temp_buffer);
    draw_buffer_to_screen(&out, front_bloom_blur_buffer_003D8500, 0x100, 0x100, 1, 0, front_bloom_strength);
    front_bloom_composite_packet_size = out - front_bloom_composite_packet;
}
/* localdecomp:end func_003D8500 */

extern s32 front_bloom_downsample_packet_size;
extern u32 *front_dma_cursor;
extern s32 D_001D934C;
extern s32 front_bloom_downsample_packet[];
/* localdecomp:start func_003D85C0 */
extern s32 front_bloom_downsample_packet_size_003D85C0;
extern u32 *front_dma_cursor_003D85C0;
__asm__(".extern D_001D934C_003D85C0, 4");
extern s32 D_001D934C_003D85C0;
extern s32 front_bloom_downsample_packet_003D85C0[];
/* Appends a reference to the glow's blur chain to the frame's DMA chain and sets D_001D934C to
   0x6000. */
void glow_draw_blur(void) {
    D_001D934C_003D85C0 = 0x6000;
    front_dma_cursor_003D85C0[0] = (front_bloom_downsample_packet_size_003D85C0 >> 4) | 0x30000000;
    front_dma_cursor_003D85C0[1] = (u32)front_bloom_downsample_packet_003D85C0;
    front_dma_cursor_003D85C0[2] = 0;
    front_dma_cursor_003D85C0[3] = (front_bloom_downsample_packet_size_003D85C0 >> 4) | 0x50000000;
    front_dma_cursor_003D85C0 += 4;
}
/* localdecomp:end func_003D85C0 */

/* localdecomp:start func_003D8640 */
__asm__(".extern D_001D934C, 4");
extern u32 *front_dma_cursor;
extern s32 front_bloom_composite_packet_size;
extern u8 front_bloom_composite_packet[];
extern s32 D_001D934C;
/* Appends a reference to the glow's composite chain to the frame's DMA chain and clears
   D_001D934C. */
void glow_draw_composite(void) {
    front_dma_cursor[0] = (front_bloom_composite_packet_size >> 4) | 0x30000000;
    front_dma_cursor[1] = (u32)front_bloom_composite_packet;
    front_dma_cursor[2] = 0;
    front_dma_cursor[3] = (front_bloom_composite_packet_size >> 4) | 0x50000000;
    D_001D934C = 0;
    front_dma_cursor += 4;
}
/* localdecomp:end func_003D8640 */

extern s32 front_vram_layout[];
/* localdecomp:start func_003D86B8 */
extern s32 front_vram_layout_003D86B8[];
/* Appends a blended width by height rectangle drawn with the buffer at `front_vram_layout`[2] as a 24-bit
   target, leaving its alpha unchanged. */
void front_emit_invert_depth(unsigned long **packet, s32 width, s32 height, s32 buffer_pages, s32 x0, s32 y0, s32 x1, s32 y1) {
    *(*packet)++ = 0x7000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = ((long)front_vram_layout_003D86B8[2] >> 13) | ((long)buffer_pages << 16) | 0xFF00000001000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = (front_vram_layout_003D86B8[2] >> 13) | 0x31000000 | 0x100000000UL;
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
    *(*packet)++ = (front_vram_layout_003D86B8[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D86B8 */

extern s32 front_vram_layout[];
/* localdecomp:start func_003D8998 */
extern s32 front_vram_layout_003D8998[];
/* Appends a channel shuffle in 32 narrow columns: reads the buffer at `front_vram_layout`[2] (probably
   depth) as a palette texture and writes it into masked channels of the buffer at `front_vram_layout`[1].
   half_strength halves the vertex color. */
void front_emit_depth_to_alpha(unsigned long **packet, s32 half_strength) {
    s32 i;
    s32 column, tex_column;
    long step_x, step_u; /* steps kept in registers, not folded into the adds */
    *(*packet)++ = 0x8000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (front_vram_layout_003D8998[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = (front_vram_layout_003D8998[2] >> 13) | 0x31000000 | 0x100000000UL;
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
    if (half_strength) {
        *(*packet)++ = (front_vram_layout_003D8998[2] >> 8) | 0x2B220000 | 0x680000000UL;
        *(*packet)++ = 7;
    } else {
        *(*packet)++ = 7;
        *(*packet)++ = (front_vram_layout_003D8998[2] >> 8) | 0x2B220000 | 0xE80000000UL;
    }
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    if (half_strength) {
        *(*packet)++ = 0x3F80000040808080UL;
    } else {
        *(*packet)++ = 0x3F80000080808080UL;
    }
    *(*packet)++ = 0x316;
    *(*packet)++ = 0x4400000000008020UL;
    *(*packet)++ = 0x5353;
    column = 8;
    tex_column = 8;
    step_x = 0x10;
    step_u = 0x10;
    for (i = 0; i < 32; i++) {
        *(*packet)++ = ((column << 4) - 0x78) | 0x80000;
        *(*packet)++ = tex_column << 4;
        *(*packet)++ = ((column << 4) + 8) | 0x34080000;
        *(*packet)++ = ((tex_column << 4) + 0x80) | 0x34000000;
        column += step_x;
        tex_column += step_u;
    }
}
/* localdecomp:end func_003D8998 */
