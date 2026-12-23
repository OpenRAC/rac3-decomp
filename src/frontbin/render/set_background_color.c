#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/set_background_color.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gfx_set_fill_color(s32, long, long);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00392260 */
/* the copy of func_00392640 */
extern unsigned long gfx_screen_fill_colour[];
/* Sets the color in the prebuilt packet at `gfx_clear_packet_ref` (probably the screen clear color), with
   alpha 0x80. */
void gfx_set_fill_color(s32 red, long green, long blue) {
    gfx_screen_fill_colour[0] = red | (green << 8) | (blue << 0x10) | (unsigned long)0x80000000;
}
/* localdecomp:end func_00392260 */

extern unsigned long gfx_screen_fill_colour[];
