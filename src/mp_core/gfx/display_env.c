#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_set_clear_colour */
extern unsigned long mp_clear_rgba[];
/* mp_set_clear_colour: Pack red, green and blue into the clear packet with a fixed alpha of
   0x80. */
void mp_set_clear_colour(s32 red, long green, long blue) {
    mp_clear_rgba[0] = red | (green << 8) | (blue << 0x10) | (unsigned long)0x80000000;
}
/* localdecomp:end mp_set_clear_colour */

LINKER_REMNANT("asm/mp_core/remnants", func_002842B8);
