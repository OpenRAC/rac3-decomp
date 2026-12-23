#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/animation/set_animation_parameter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void hud_widget_set_anim();
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot front_hud_widget_slots[];
extern s32 hud_anim_find(s32 key);

/* localdecomp:start func_003935B0 */
/* Sets the flags of the HUD widget with this handle. The pending flags are always updated, the
   live ones only when no new settings are waiting to be applied. */
void set_animation_parameter_copy(s32 handle, s32 flags) {
    s32 i;
    for (i = 0; i < 13; i++) {
        if (front_hud_widget_slots[i].id == handle) break;
    }
    if (i < 13) {
        front_hud_widget_slots[i].f24 = flags;
        if (!front_hud_widget_slots[i].f68) front_hud_widget_slots[i].f4 = flags;
    }
}
/* localdecomp:end func_003935B0 */
