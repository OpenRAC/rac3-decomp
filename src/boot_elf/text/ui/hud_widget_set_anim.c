#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_widget_set_anim();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393918 */
extern struct HudAnimDefs *hud_anim_defs[];
s32 hud_anim_find(s32);
/* Gives a widget the HUD animation named by key, falling back to the first entry if the key is
   not found. */
void hud_widget_set_anim(HudWidgetAnim *widget, s32 key) {
    s32 index = hud_anim_find(key);
    if (index < 0) index = 0;
    widget->unk_00 = hud_anim_defs[0][index].key;
    widget->unk_40 = index;
    widget->unk_42 = hud_anim_defs[0][index].unk_06;
    widget->unk_44 = hud_anim_defs[0][index].unk_04;

}
/* localdecomp:end func_00393918 */
