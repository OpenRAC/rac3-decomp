#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_set_aspect_mode.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_set_aspect_mode(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AB218 */
extern s32 gui_aspect_mode;
extern f32 gui_y_scale[];
extern f32 gui_aspect_y_factor;
/* Turns the GUI's aspect adjustment on or off (probably for wide screen): stores the flag and
   sets the horizontal factor to 14/13 and the vertical factor to 0.9, or both to 1. */
void gui_set_aspect_mode(s32 on) {
    f32 factor;
    gui_aspect_mode = on;
    factor = 1.076923f;
    if (on == 0) {
        factor = 1.0f;
    }
    gui_y_scale[0] = factor;
    factor = 0.9f;
    if (on == 0) {
        factor = 1.0f;
    }
    gui_aspect_y_factor = factor;
}
/* localdecomp:end func_003AB218 */
