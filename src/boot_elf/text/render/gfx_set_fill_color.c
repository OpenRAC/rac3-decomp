#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/gfx_set_fill_color.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_set_fill_color(s32, long, long);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern unsigned long gfx_screen_fill_colour[];
/* localdecomp:start func_00392640 */
extern unsigned long gfx_screen_fill_colour[];
/* Sets the color of the full-screen fill packet (`gfx_clear_packet_ref`): red, green and blue, with alpha
   fixed at 0x80. */
void gfx_set_fill_color(s32 red, long green, long blue) {
    gfx_screen_fill_colour[0] = red | (green << 8) | (blue << 0x10) | (unsigned long)0x80000000;
}
/* localdecomp:end func_00392640 */
