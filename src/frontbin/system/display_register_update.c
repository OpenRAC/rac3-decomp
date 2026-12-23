#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/display_register_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00391398 */
extern s32 gfx_display_x[];
extern s32 gfx_display_y[];
extern s32 gfx_display_magh[];
extern s32 gfx_display_magv[];
extern s32 gfx_display_dw[];
extern s32 gfx_display_dh[];
extern s32 gfx_draw_buffers[];
/* Rebuilds the GS DISPLAY register value in the current display environment from the position,
   magnification and size globals at `gfx_display_x` to `gfx_display_dh`. */
void display_register_update(void) {
    *(unsigned long *)((u8 *)gfx_draw_buffers[0] + 0x18) = (long)gfx_display_x[0] | ((long)gfx_display_y[0] << 12) | ((long)gfx_display_magh[0] << 23) | ((long)gfx_display_magv[0] << 27) | ((long)gfx_display_dw[0] << 32) | ((long)gfx_display_dh[0] << 44);
}
/* localdecomp:end func_00391398 */

LINKER_REMNANT("asm/remnants", func_00391400);

extern s32 gfx_display_x_00391408;
extern s32 gfx_display_y_00391408;
/* localdecomp:start func_00391408 */
extern void display_register_update(void);
/* Moves the picture on screen by (dx, dy) and updates the display register. With clamp set, the
   x position is held in 0..3000 and y in 0..450. */
void display_position_adjust(s32 dx, s32 dy, s32 clamp) {
    gfx_display_x_00391408 += dx; gfx_display_y_00391408 += dy; if (clamp) { s32 clamped_x = gfx_display_x_00391408 >= 0 ? gfx_display_x_00391408 : 0; s32 clamped_y = gfx_display_y_00391408 >= 0 ? gfx_display_y_00391408 : 0; gfx_display_x_00391408 = clamped_x <= 3000 ? clamped_x : 3000; gfx_display_y_00391408 = clamped_y <= 450 ? clamped_y : 450; }
    display_register_update();
}
/* localdecomp:end func_00391408 */

LINKER_REMNANT("asm/remnants", func_00391490);
