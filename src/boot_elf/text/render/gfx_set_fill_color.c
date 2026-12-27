#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_set_fill_color(s32, long, long);
/* --- end of declarations from other files --- */

extern unsigned long gfx_screen_fill_colour[];
/* localdecomp:start func_00392640 */
/* Sets the color of the full-screen fill packet (`gfx_clear_packet_ref`): red, green and blue, with alpha
   fixed at 0x80. */
void gfx_set_fill_color(s32 red, long green, long blue) {
    gfx_screen_fill_colour[0] = red | (green << 8) | (blue << 0x10) | (unsigned long)0x80000000;
}
/* localdecomp:end func_00392640 */
