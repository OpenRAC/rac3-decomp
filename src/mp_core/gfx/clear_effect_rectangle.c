#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_clear_effect_rectangle */
/* Port of frontbin's func_003D6EE8: appends a GIF tag and its register/value pairs at *pp. */
/* mp_clear_effect_rectangle: Append a solid RGBA rectangle between the given corners. Use the
   target address, clipping dimensions and frame width to set up GS context 2. */
void mp_clear_effect_rectangle(long **packet, s32 target, s32 width, s32 height, s32 frameWidth, s32 x0, s32 y0, s32 x1, s32 y1, s32 red, s32 green, s32 blue, s32 alpha) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (target >> 13) | ((long)frameWidth << 16);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x4400000000008001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x306;
    *(*packet)++ = red | ((long)green << 8) | ((long)blue << 16) | ((long)alpha << 24);
    *(*packet)++ = x0 | ((long)y0 << 16);
    *(*packet)++ = x1 | ((long)y1 << 16);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end mp_clear_effect_rectangle */
LINKER_REMNANT("asm/mp_core/remnants", func_00290AC8);
