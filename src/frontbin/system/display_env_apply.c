#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/display_env_apply.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void display_env_apply(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_00392288);

/* localdecomp:start func_00392290 */
extern void sce_gs_put_disp_env(s32);
extern s32 gfx_draw_buffers[];

/* Applies the current display environment to the GS. */
void display_env_apply(void) {
    sce_gs_put_disp_env(gfx_draw_buffers[0]);
}
/* localdecomp:end func_00392290 */
