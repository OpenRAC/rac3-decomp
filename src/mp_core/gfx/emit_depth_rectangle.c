#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_emit_depth_rectangle */
/* Port of frontbin's func_003D8CF0: a GIF packet at *pp, with buffer addresses from the VRAM
 * layout D_001FC450. */
typedef struct { s32 display, depth, draw; } VramLayout;
extern VramLayout mp_vram_layout;

/* mp_emit_depth_rectangle: Append a depth pass with the given screen bounds, stride and
   rectangle corners. Use z for the two vertex depths. */
void mp_emit_depth_rectangle(unsigned long **packet, s32 width, s32 height, s32 stride, s32 x0, s32 y0, s32 x1, s32 y1, s32 z) {
    *(*packet)++ = 0x2000000000000001UL;
    *(*packet)++ = 0xEE;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (unsigned long)(mp_vram_layout.draw >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x4000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = (unsigned long)(mp_vram_layout.depth >> 13) | ((unsigned long)stride << 16) | (0xFFFFFFUL << 32);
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
/* localdecomp:end mp_emit_depth_rectangle */
