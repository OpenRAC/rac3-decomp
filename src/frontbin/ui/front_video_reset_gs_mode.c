#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_video_reset_gs_mode.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00391328 */
/* the copy of func_L39_00596EE0 */
extern void reset_vif1_gif(void), sceGsResetGraph(s32, s32, s32, s32);
extern s32 game_settings[];
extern s32 display_wide_buffer_enabled;

/* from rac4-decomp's func_00458670 */
void front_video_reset_gs_mode(void)
{
    s32 mode;
    reset_vif1_gif();
    mode = game_settings[0];
    if (mode)
        display_wide_buffer_enabled = 0;
    if (display_wide_buffer_enabled)
        sceGsResetGraph(0, 0, 80, 1);
    else
        sceGsResetGraph(0, 1, mode ? 3 : 2, 0);
}
/* localdecomp:end func_00391328 */

extern s32 game_settings[];
extern s32 display_wide_buffer_enabled;
extern void reset_vif1_gif_short(void);
extern void sceGsResetGraph_short(s32, s32, s32, s32);
