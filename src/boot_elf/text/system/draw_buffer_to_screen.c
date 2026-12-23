#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/draw_buffer_to_screen.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D6F78 */
extern void emit_textured_rect_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 screen_effect_width;
extern s32 screen_effect_height;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
/* Draws the buffer at tex_address (width by height) over the whole screen, then restores state.
   The blend is source times alpha, unless additive (source times alpha plus the frame) or
   dest_alpha (blend by the frame's alpha) is set. */
void draw_buffer_to_screen(u8 **packet_ptr, s32 tex_address, s32 width, s32 height, s32 additive, s32 dest_alpha, s32 alpha) {
    long **packet = (long **)packet_ptr;
    s32 log2_width, log2_height, blend_b, blend_c, blend_d;
    s32 u_end, v_end;
    u_end = (width << 4) + 8;
    v_end = (height << 4) + 8;
    width = (width > 0x3F) ? width : 0x40;
    height = (height > 0x3F) ? height : 0x40;
    if (width & (width - 1)) {
        log2_width = 0x1F - plzcw_asm(width);
    } else {
        log2_width = 0x1E - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        log2_height = 0x1F - plzcw_asm(height);
    } else {
        log2_height = 0x1E - plzcw_asm(height);
    }
    if (additive != 0) {
        blend_b = 2; blend_c = 2; blend_d = 1;
    } else if (dest_alpha != 0) {
        blend_b = 1; blend_c = 1; blend_d = 1;
    } else {
        blend_b = 2; blend_c = 2; blend_d = 2;
    }
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEE;
    *(*packet)++ = ((long)blend_b << 2) | ((long)blend_c << 4) | ((long)blend_d << 6) | ((long)alpha << 32);
    *(*packet)++ = 0x42;
    *(*packet)++ = 5;
    *(*packet)++ = 8;
    *(*packet)++ = (tex_address >> 8) | ((long)(width >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | 0x400000000UL;
    *(*packet)++ = 6;
    *(*packet)++ = 0x31001;
    *(*packet)++ = 0x47;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x156;
    emit_textured_rect_strips(packet, screen_offset_x - 8, screen_offset_y - 8, 8, 8,
                  (screen_effect_width << 4) + screen_offset_x - 8, (screen_effect_height << 4) + screen_offset_y - 8, u_end, v_end);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1400000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x60;
    *(*packet)++ = 0x14;
}
/* localdecomp:end func_003D6F78 */
