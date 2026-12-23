#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/animation/set_animation_parameter.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot hud_widget_slots[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393990 */
/* the copy of func_003935B0 */
void set_animation_parameter_copy(s32 id, s32 v) {
    s32 i;
    for (i = 0; i < 13; i++) {
        if (hud_widget_slots[i].id == id) break;
    }
    if (i < 13) {
        hud_widget_slots[i].f24 = v;
        if (!hud_widget_slots[i].f68) hud_widget_slots[i].f4 = v;
    }
}
/* localdecomp:end func_00393990 */
