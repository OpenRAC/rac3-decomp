#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/emit_depth_tested_alpha_clear.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D90A8 */
extern s32 gs_buffer_addresses[];

/* Writes only the frame's alpha channel over a rectangle, on the pixels that pass a depth test
   against z (ZTST greater), then restores state. */
void emit_depth_rectangle(unsigned long **packet, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1, s32 z) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (unsigned long)(gs_buffer_addresses[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (unsigned long)(gs_buffer_addresses[1] >> 13) | ((unsigned long)buffer_width << 16) | (0xFFFFFFUL << 32);
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x70802;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x306;
    *(*packet)++ = 0xFFFFFF;
    *(*packet)++ = (unsigned long)x0 | ((unsigned long)y0 << 16) | ((unsigned long)z << 32);
    *(*packet)++ = (unsigned long)x1 | ((unsigned long)y1 << 16) | ((unsigned long)z << 32);
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0x1000000000008001UL;
    *(*packet)++ = 0xE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D90A8 */
