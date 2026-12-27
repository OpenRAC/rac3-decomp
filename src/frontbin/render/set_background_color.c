#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_set_fill_color(s32, long, long);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00392260 */
/* the copy of `gfx_set_fill_color` */
extern unsigned long gfx_screen_fill_colour[];
/* Sets the color in the prebuilt packet at `gfx_clear_packet_ref` (probably the screen clear color), with
   alpha 0x80. */
void gfx_set_fill_color(s32 red, long green, long blue) {
    gfx_screen_fill_colour[0] = red | (green << 8) | (blue << 0x10) | (unsigned long)0x80000000;
}
/* localdecomp:end func_00392260 */

