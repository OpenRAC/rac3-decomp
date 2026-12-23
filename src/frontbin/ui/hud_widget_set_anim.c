#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_widget_set_anim.h"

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

/* localdecomp:start func_00393538 */
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } HudAnimDef;
typedef struct { s32 x0; u8 pad[0x3C]; s16 x40; u8 x42; u8 x43; s32 x44; } HudWidgetAnim;
extern HudAnimDef *hud_anim_defs[];
s32 hud_anim_find(s32);
/* Gives a widget the HUD animation named by key, using the first table entry if the key is not
   found. Records the entry index, its mode and its first frame. */
void hud_widget_set_anim(HudWidgetAnim *widget, s32 key) {
    s32 index = hud_anim_find(key);
    if (index < 0) index = 0;
    widget->x0 = hud_anim_defs[0][index].x0;
    widget->x40 = index;
    widget->x42 = hud_anim_defs[0][index].x6;
    widget->x44 = hud_anim_defs[0][index].x4;

}
/* localdecomp:end func_00393538 */
