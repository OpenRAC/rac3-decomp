#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_draw_framed_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF408 */
/* forwards its ten arguments to `draw_framed_message` with the object at `gui_memory_map` + 0x1FCA8 in front.
   Retail saves $s0, $s1 and $ra with sq (config/frontbin/sq_ra_funcs.txt), which needs a file
   without -fopt-stack. */
extern s32 gui_memory_map;
__asm__(".extern D_001D5C78, 16");
extern void draw_framed_message();
/* Draws a framed message with the GUI, if it exists, passing the ten arguments on to
   `draw_framed_message`. */
void gui_draw_framed_message(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, u8 a9) {
    if (gui_memory_map != 0) {
        draw_framed_message(gui_memory_map + 0x1FCA8, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
    }
}
/* localdecomp:end func_003AF408 */
