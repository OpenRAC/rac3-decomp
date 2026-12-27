#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_widget_configure_boot.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern struct HudWidgetSlots hud_widget_slots[];
extern s32 game_mode;
extern s32 D_001D9E88_00393728;
/* localdecomp:start func_00393728 */
/* the copy of `hud_anim_find` */
extern void hud_widget_start();
/* Configures the HUD widget slot given by the low four bits of slot_flags with its callbacks and
   settings, unless they are unchanged, and returns the slot's id. While `game_mode` is 5, only
   slots 0 and 2 are accepted (others return 0). Matching flag bits start the widget at once. */
s32 front_hud_widget_set(s32 slot_flags, s32 arg, void *init, void *update, void *draw, s32 f, s32 g) {
    s32 slot = slot_flags & 0xF;
    s32 flags = slot_flags & 0xFFF0;
    struct HudWidgetSlots *widget = &hud_widget_slots[slot];
    if (game_mode == 5 && slot != 2 && slot != 0) return 0;
    if (widget->unk_2C != f || widget->max != g || widget->anim_key != arg || widget->flags != flags || widget->init != (s32)init || widget->update != (s32)update || widget->draw != (s32)draw) {
        widget->unk_2C = f;
        widget->max = g;
        widget->anim_key = arg;
        widget->init = (s32)init;
        widget->update = (s32)update;
        widget->draw = (s32)draw;
        widget->id = D_001D9E88_00393728++;
        widget->pending = 1;
        widget->flags = flags;
        widget->hold_timer = 0;
        widget->unk_70 = 0;
        if (flags & widget->unk_04 & 0x20) hud_widget_start(widget);
    }
    return widget->id;
}
/* localdecomp:end func_00393728 */
