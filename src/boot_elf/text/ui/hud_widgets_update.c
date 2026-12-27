#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_widgets_update.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/shared_ui_records.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
extern u8 gfx_clear_packet_ref[], gfx_clear_packet_copy_ref[];
extern void hud_widget_start();
extern struct HudWidgetSlots hud_widget_slots[];
s32 hud_anim_find(s32);

extern void hud_gauge_show();
/* localdecomp:start func_00396948 */
extern int hud_widgets_force_shown __attribute__((section(".sdata")));
extern void hud_widget_start(char *);
extern void hud_gauge_show(void);

/* Ticks the 13 HUD widget slots: counts down each slot's hold timer, moves its fade level up (to
   30) while the timer runs and down (to -6) after, and applies pending contents once a slot is
   fully hidden. Runs the slots' update handlers when run_update is nonzero, and returns the
   number of slots still held. */
int hud_widgets_update(int run_update)
{
    struct GuiElementSetCornerColoursElement *widget;
    char *widgets_end;
    int shown_count = 0;
    hud_gauge_show();
    widget = (struct GuiElementSetCornerColoursElement *)hud_widget_slots;
    widgets_end = (char *)hud_widget_slots + 0x750;
    do {
        int hold_timer;
        /* Flag 0x10 (or the global override) keeps the slot on screen for at least 8 more
           frames. */
        if ((widget->unk_04 & 0x10) || hud_widgets_force_shown) {
            hold_timer = widget->hold_timer;
            if (hold_timer < 8) {
                widget->hold_timer = 8;
            }
            hold_timer = widget->hold_timer;
        } else {
            hold_timer = widget->hold_timer;
        }
        if (hold_timer > 0) {
            hold_timer = hold_timer - 1;
            widget->hold_timer = hold_timer;
            if (hold_timer > 0) {
                shown_count++;
                if (widget->unk_6C < 30) {
                    widget->unk_6C = widget->unk_6C + 1;
                }
            } else if (widget->unk_6C >= -5) {
                widget->unk_6C = widget->unk_6C - 1;
            }
        } else if (widget->unk_6C >= -5) {
            widget->unk_6C = widget->unk_6C - 1;
        }
        if (widget->unk_68 != 0) {
            if (widget->unk_6C == -6) {
                hud_widget_start(widget);
            }
        }
        if (run_update != 0) {
            void (*update)(char *) = *(void (**)(char *))(&widget->unk_14);
            if (update) {
                update(widget);
            }
        }
        widget = (struct GuiElementSetCornerColoursElement *)((u8 *)widget + 0x90);
    } while ((int)widget < (int)widgets_end);
    return shown_count;
}
/* localdecomp:end func_00396948 */
