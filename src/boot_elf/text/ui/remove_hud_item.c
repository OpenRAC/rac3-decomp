#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern struct HudWidgetSlots hud_widget_slots[];
extern s32 front_hud_widget_set();
/* localdecomp:start func_00393898 */
/* the copy of `remove_hud_item` */
s32 remove_hud_item(s32 id) {
    s32 i;
    struct HudWidgetSlots *b = hud_widget_slots;
    for (i = 0; i < 13; i++) {
        if (b[i].id == id) break;
    }
    if (i < 13) {
        front_hud_widget_set(i, 0xFFFF, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00393898 */
