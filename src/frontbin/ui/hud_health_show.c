#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_health_show.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_health_show(s32);
/* --- end of declarations from other files --- */

typedef struct { s32 x0, x4, x8, xC; } GuiManager;
extern GuiManager gui_manager[];

/* localdecomp:start func_003E4D10 */
extern u8 hud_health_active;
extern u8 hud_health_disabled;
extern s32 hud_health_pulse_frames;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 hud_health_screen_get(s32);
extern void hud_health_update();
/* Shows the health HUD for a number of frames (0 hides it), unless it is not built or `hud_health_disabled`
   is set. */
void hud_health_show(s32 frames) {
    if (hud_health_active != 0 && hud_health_disabled == 0) {
        hud_health_pulse_frames = frames;
        gui_element_set_flags_by_id(0x90000, 1, frames != 0);
        hud_health_update(hud_health_screen_get(0));
    }
}
/* localdecomp:end func_003E4D10 */

LINKER_REMNANT("asm/remnants", func_003E4D60);
