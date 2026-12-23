#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_title_fit.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_screen_request_close(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 save_screen_close_requested();
extern void save_screen_clear_close_request();
extern s32 save_screen_close_requested(void);
extern void save_screen_clear_close_request(void);
/* --- end of declarations from other files --- */

extern s32 font_string_width(f32, s32, s32);
extern f32 lerp(f32, f32, f32);
extern f32 gui_screen_width;
extern void gui_title_fit(s32, s32, s32);
/* localdecomp:start func_003BAF90 */
/* Fits a title string: writes its text scale (1.2, reduced if the title would be wider than
   0.49) and a value from 6 to 11 that grows with its width, probably the frame's angle. Does
   nothing without a string. */
void gui_title_fit(s32 title, s32 scale_out, s32 angle_out) {
    f32 *scale = (f32 *)scale_out;
    f32 *angle = (f32 *)angle_out;
    f32 value;
    f32 width;
    f32 text_scale;
    f32 max_width;
    f32 lo;
    f32 hi;
    if (title != 0) {
        max_width = 0.49f;
        width = (f32)font_string_width(1.2f, title, -1) / gui_screen_width;
        text_scale = 1.2f;
        lo = 6.0f;
        hi = 11.0f;
        if (max_width < width) {
            text_scale = 0.588000059f / width;
            width = max_width;
        }
        value = lerp(lo, hi, (width - 0.0f) / max_width);
        *angle = value;
        if (hi < value) {
            *angle = hi;
        } else if (value < lo) {
            *angle = lo;
        }
        *scale = text_scale;
    }
}
/* localdecomp:end func_003BAF90 */

extern s32 menu_close_requested[];
/* localdecomp:start func_003BB0B0 */
extern s32 menu_close_requested_003BB0B0;
/* Requests that the save slot screen close. */
void save_screen_request_close(void) {
    *(u8 *)&menu_close_requested_003BB0B0 = 1;
}
/* localdecomp:end func_003BB0B0 */

/* localdecomp:start func_003BB0C0 */
extern u8 menu_close_requested_003BB0C0;
/* Returns whether a close of the save slot screen has been requested. */
s32 save_screen_close_requested(void) {
    return menu_close_requested_003BB0C0;
}
/* localdecomp:end func_003BB0C0 */

/* localdecomp:start func_003BB0C8 */
extern u8 menu_close_requested_003BB0C8;
/* Clears the save slot screen's close request. */
void save_screen_clear_close_request(void) {
    menu_close_requested_003BB0C8 = 0;
}
/* localdecomp:end func_003BB0C8 */

LINKER_REMNANT("asm/remnants", func_003BB0D0);
