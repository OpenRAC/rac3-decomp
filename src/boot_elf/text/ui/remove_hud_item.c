#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/remove_hud_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */


typedef struct { s32 pad0; s32 f4; s32 pad8[7]; s32 f24; s32 pad28[15]; s32 id; s32 f68; s32 pad6C[9]; } HudWidgetSlot;
extern HudWidgetSlot hud_widget_slots[];
extern s32 front_hud_widget_set();
/* localdecomp:start func_00393898 */
/* the copy of func_003934B8 */
s32 remove_hud_item(s32 id) {
    s32 i;
    HudWidgetSlot *b = hud_widget_slots;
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
