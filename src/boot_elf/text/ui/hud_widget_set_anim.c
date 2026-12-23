#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_widget_set_anim.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void hud_widget_set_anim();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393918 */
typedef struct { u16 x0; u16 x2; u16 x4; u8 x6; u8 x7; } HudAnimDef;
typedef struct { s32 x0; u8 pad[0x3C]; s16 x40; u8 x42; u8 x43; s32 x44; } HudWidgetAnim;
extern HudAnimDef *hud_anim_defs[];
s32 hud_anim_find(s32);
/* Gives a widget the HUD animation named by key, falling back to the first entry if the key is
   not found. */
void hud_widget_set_anim(HudWidgetAnim *widget, s32 key) {
    s32 index = hud_anim_find(key);
    if (index < 0) index = 0;
    widget->x0 = hud_anim_defs[0][index].x0;
    widget->x40 = index;
    widget->x42 = hud_anim_defs[0][index].x6;
    widget->x44 = hud_anim_defs[0][index].x4;

}
/* localdecomp:end func_00393918 */
