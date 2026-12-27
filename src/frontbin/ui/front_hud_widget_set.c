#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/front_hud_widget_set.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */

extern struct FrontHudWidgetSlots front_hud_widget_slots[];
extern s32 game_mode;
extern s32 D_001D9E88_00393348;
/* localdecomp:start func_00393348 */
extern void hud_widget_start();
/* Configures the HUD widget slot given by the low four bits of slot_flags with its animation,
   callbacks, value pointer and maximum, unless they are unchanged, and returns the slot's
   handle. While `game_mode` is 5 only slots 0 and 2 are accepted (others return 0). If a flag bit
   matches the widget's current flags, the new settings take effect at once. */
s32 front_hud_widget_set(s32 slot_flags, s32 anim_key, void *init, void *update, void *draw, s32 value_ptr, s32 max_value) {
    s32 slot = slot_flags & 0xF;
    s32 flags = slot_flags & 0xFFF0;
    struct FrontHudWidgetSlots *widget = &front_hud_widget_slots[slot];
    if (game_mode == 5 && slot != 2 && slot != 0) return 0;
    if (widget->unk_2C != value_ptr || widget->max != max_value || widget->anim_key != anim_key || widget->flags2 != flags || widget->init != (s32)init || widget->update != (s32)update || widget->draw != (s32)draw) {
        widget->unk_2C = value_ptr;
        widget->max = max_value;
        widget->anim_key = anim_key;
        widget->init = (s32)init;
        widget->update = (s32)update;
        widget->draw = (s32)draw;
        widget->id = D_001D9E88_00393348++;
        widget->pending = 1;
        widget->flags2 = flags;
        widget->hold_timer = 0;
        widget->unk_70 = 0;
        if (flags & widget->flags & 0x20) hud_widget_start(widget);
    }
    return widget->id;
}
/* localdecomp:end func_00393348 */
