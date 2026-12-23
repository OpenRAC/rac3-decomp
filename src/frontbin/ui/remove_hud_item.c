#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/remove_hud_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);

typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot front_hud_widget_slots[];
extern s32 front_hud_widget_set();
/* localdecomp:start func_003934B8 */
/* Finds the HUD widget with this handle and replaces its contents with nothing (animation
   0xFFFF, no callbacks). Returns 1 if the handle was found, else 0. */
s32 remove_hud_item(s32 handle) {
    s32 i;
    HudWidgetSlot *widgets = front_hud_widget_slots;
    for (i = 0; i < 13; i++) {
        if (widgets[i].id == handle) break;
    }
    if (i < 13) {
        front_hud_widget_set(i, 0xFFFF, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003934B8 */
