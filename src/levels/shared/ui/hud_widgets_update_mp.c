#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"

/* localdecomp:start func_L39_0059C5F0 */
extern u8 mp_hud_item_table[];
extern s32 hud_widgets_force_show;
__asm__(".extern D_L39_0024BCE4, 16");
extern void hud_widget_start(void *);
/*
 * Updates the 13 HUD widgets: counts down each one's hold time, fades it in or out, and applies
 * pending settings once it is fully hidden. A nonzero draw also runs the callback. Returns how
 * many are still held on screen.
 */
s32 hud_widgets_update_mp(s32 draw) {
    s32 shown = 0;
    struct GuiElementSetCornerColoursElement *widget = (struct GuiElementSetCornerColoursElement *)mp_hud_item_table;
    s32 hold;
    do {
        /* +0x7C is the frames left to hold, +0x6C the fade counter (-6 to 30), +0x68 marks
           pending settings. */
        if ((widget->unk_04 & 0x10) || hud_widgets_force_show != 0) {
            if (widget->hold_timer < 8) {
                widget->hold_timer = 8;
            }
        }
        hold = widget->hold_timer;
        if (hold > 0 && (widget->hold_timer = hold - 1, hold - 1 > 0)) {
            shown++;
            if (widget->unk_6C < 30) {
                widget->unk_6C = widget->unk_6C + 1;
            }
        } else if (widget->unk_6C >= -5) {
            widget->unk_6C = widget->unk_6C - 1;
        }
        if (widget->unk_68 != 0 && widget->unk_6C == -6) {
            hud_widget_start(widget);
        }
        if (draw != 0 && widget->unk_14 != 0) {
            ((void (*)(void *))widget->unk_14)(widget);
        }
        widget = (struct GuiElementSetCornerColoursElement *)((u8 *)widget + 0x90);
    } while ((s32)widget < (s32)mp_hud_item_table + 0x750);
    return shown;
}
/* localdecomp:end func_L39_0059C5F0 */
