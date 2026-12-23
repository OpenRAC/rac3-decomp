#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/draw_buffer_to_screen.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


extern s32 front_screen_effect_width;
extern s32 front_screen_effect_height;
extern s32 front_screen_offset_x;
extern s32 front_screen_offset_y;
/* localdecomp:start func_003D6BC0 */
#include "vu0.h"
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
/* Appends a pass that draws the w by h texture at tex_addr over the whole screen. Blending adds
   it (additive), else mixes by destination alpha (use_dest_alpha), else replaces, scaled by
   alpha_fix. */
void draw_buffer_to_screen(u8 **packet, s32 tex_addr, s32 w, s32 h, s32 additive, s32 use_dest_alpha, s32 alpha_fix) {
    long **pp = (long **)packet;
    s32 log_w, log_h, blend_b, blend_c, blend_d;
    s32 tex_right, tex_bottom;
    tex_right = (w << 4) + 8;
    tex_bottom = (h << 4) + 8;
    w = (w > 0x3F) ? w : 0x40;
    h = (h > 0x3F) ? h : 0x40;
    if (w & (w - 1)) {
        log_w = 0x1F - plzcw_asm(w);
    } else {
        log_w = 0x1E - plzcw_asm(w);
    }
    if (h & (h - 1)) {
        log_h = 0x1F - plzcw_asm(h);
    } else {
        log_h = 0x1E - plzcw_asm(h);
    }
    if (additive != 0) {
        blend_b = 2; blend_c = 2; blend_d = 1;
    } else if (use_dest_alpha != 0) {
        blend_b = 1; blend_c = 1; blend_d = 1;
    } else {
        blend_b = 2; blend_c = 2; blend_d = 2;
    }
    *(*pp)++ = 0x4000000000000001UL;
    *(*pp)++ = 0xEEEE;
    *(*pp)++ = ((long)blend_b << 2) | ((long)blend_c << 4) | ((long)blend_d << 6) | ((long)alpha_fix << 32);
    *(*pp)++ = 0x42;
    *(*pp)++ = 5;
    *(*pp)++ = 8;
    *(*pp)++ = (tex_addr >> 8) | ((long)(w >> 6) << 14) | ((long)log_w << 26) | ((long)log_h << 30) | 0x400000000UL;
    *(*pp)++ = 6;
    *(*pp)++ = 0x31001;
    *(*pp)++ = 0x47;
    *(*pp)++ = 0x2400000000000001UL;
    *(*pp)++ = 1;
    *(*pp)++ = 0x80808080;
    *(*pp)++ = 0x156;
    emit_textured_rect_strips(pp, front_screen_offset_x - 8, front_screen_offset_y - 8, 8, 8,
                  (front_screen_effect_width << 4) + front_screen_offset_x - 8, (front_screen_effect_height << 4) + front_screen_offset_y - 8, tex_right, tex_bottom);
    *(*pp)++ = 0x1000000000008001UL;
    *(*pp)++ = 0xE;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
    *(*pp)++ = 0x1400000000000001UL;
    *(*pp)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*pp)++ = 0x60;
    *(*pp)++ = 0x14;
}
/* localdecomp:end func_003D6BC0 */
