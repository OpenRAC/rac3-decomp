#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_composite_screen_texture */
#include "vu0.h"
extern void mp_emit_textured_strips(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_effect_width;
extern s32 mp_effect_height;
extern s32 mp_screen_left_fixed_00290610;
extern s32 mp_screen_top_fixed_00290610;
/* mp_composite_screen_texture: Append a full-screen composite from the source address and
   dimensions. The two mode switches select the blend equation and fixedAlpha supplies its fixed
   factor. */
void mp_composite_screen_texture(u8 **cursor, s32 source, s32 width, s32 height, s32 additive, s32 interpolate, s32 fixedAlpha) {
    long **packet = (long **)cursor;
    s32 widthLog2, heightLog2, blendB, blendC, blendD;
    s32 endU, endV;
    endU = (width << 4) + 8;
    endV = (height << 4) + 8;
    width = (width > 0x3F) ? width : 0x40;
    height = (height > 0x3F) ? height : 0x40;
    if (width & (width - 1)) {
        widthLog2 = 0x1F - plzcw_asm(width);
    } else {
        widthLog2 = 0x1E - plzcw_asm(width);
    }
    if (height & (height - 1)) {
        heightLog2 = 0x1F - plzcw_asm(height);
    } else {
        heightLog2 = 0x1E - plzcw_asm(height);
    }
    if (additive != 0) {
        blendB = 2; blendC = 2; blendD = 1;
    } else if (interpolate != 0) {
        blendB = 1; blendC = 1; blendD = 1;
    } else {
        blendB = 2; blendC = 2; blendD = 2;
    }
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEE;
    *(*packet)++ = ((long)blendB << 2) | ((long)blendC << 4) | ((long)blendD << 6) | ((long)fixedAlpha << 32);
    *(*packet)++ = 0x42;
    *(*packet)++ = 5;
    *(*packet)++ = 8;
    *(*packet)++ = (source >> 8) | ((long)(width >> 6) << 14) | ((long)widthLog2 << 26) | ((long)heightLog2 << 30) | 0x400000000UL;
    *(*packet)++ = 6;
    *(*packet)++ = 0x31001;
    *(*packet)++ = 0x47;
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    *(*packet)++ = 0x80808080;
    *(*packet)++ = 0x156;
    mp_emit_textured_strips(packet, mp_screen_left_fixed_00290610 - 8, mp_screen_top_fixed_00290610 - 8, 8, 8,
                  (mp_effect_width << 4) + mp_screen_left_fixed_00290610 - 8, (mp_effect_height << 4) + mp_screen_top_fixed_00290610 - 8, endU, endV);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1400000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0x60;
    *(*packet)++ = 0x14;
}
/* localdecomp:end mp_composite_screen_texture */
