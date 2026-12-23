#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/blend_four_samples.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void glow_draw_composite(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void glow_draw_composite();



/* `glow_init`: from the US C of `shadow_volume_draw_near_cap` (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags.

   PAL: retail reaches `front_bloom_result_buffer`/`front_bloom_frame_buffer`/`front_bloom_bright_buffer`/`front_bloom_blur_buffer` through $gp and
   D_001D5624/D_001D560C/`front_bloom_temp_buffer`/`front_screen_effect_ready_flags` with lui/%lo, so the second group is declared
   to the assembler as not small data (the same trick the matched `depth_blur_build_composite` of this
   file uses for its own globals). */
/* localdecomp:start func_003D78E0 */
/* Draws four copies of a texture, each with its own texture coordinates and at weight 50/128,
   into an off-screen buffer and adds them up: a four-sample blur. Same code as func_003D7C98. */
void blend_four_samples(long **packet, s32 tex_addr, s32 a2, s32 a3, s32 tex_pages, s32 tex_log_w, s32 tex_log_h, s32 dest_addr, s32 dest_width, s32 dest_height, s32 dest_pages, s32 x0, s32 y0, s32 x1, s32 y1, s32 u0_a, s32 v0_a, s32 u1_a, s32 v1_a, s32 u0_b, s32 v0_b, s32 u1_b, s32 v1_b, s32 u0_c, s32 v0_c, s32 u1_c, s32 v1_c, s32 u0_d, s32 v0_d, s32 u1_d, s32 v1_d) {
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(dest_width - 1) << 16) | ((long)(dest_height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (tex_addr >> 8) | ((long)tex_pages << 14) | ((long)tex_log_w << 26) | ((long)tex_log_h << 30) | 0x400000000UL;
    *(*packet)++ = 7;
    *(*packet)++ = (dest_addr >> 13) | ((long)dest_pages << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x32000000A8UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u0_a, v0_a, x1, y1, u1_a, v1_a);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x3200000068UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u0_b, v0_b, x1, y1, u1_b, v1_b);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u0_c, v0_c, x1, y1, u1_c, v1_c);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x356;
    emit_textured_rect_strips(packet, x0, y0, u0_d, v0_d, x1, y1, u1_d, v1_d);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D78E0 */
