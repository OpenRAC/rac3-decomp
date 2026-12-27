#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of `hud_widgets_update`: (frontbin): 8 -> 10; 8 -> 10. */
#include "common.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"


typedef struct HudWidgetTick {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[0xC];
    void (*unk_14)(struct HudWidgetTick *);
    u8 unk_18[0x50];
    s32 unk_68;
    s32 unk_6C;
    u8 unk_70[0xC];
    s32 unk_7C;
    u8 unk_80[0x10];
} HudWidgetTick;
extern HudWidgetTick D_U_0032DB20_00396568[];
extern s32 D_U_001D9F0C_00396568;
extern void hud_gauge_show();
/* localdecomp:start func_U_00391D08 */
extern int D_U_001D9F0C_00396568 __attribute__((section(".sdata")));
extern void hud_widget_start(char *);
extern void hud_gauge_show(void);
/* Ticks the 13 HUD widget slots: counts down each slot's hold timer, moves its fade level up (to
   30) while the timer runs and down (to -6) after, and applies pending contents once a slot is
   fully hidden. Runs the slots' update handlers when run_update is nonzero, and returns the
   number of slots still held. */
int hud_widgets_update(int arg)
{
    struct GuiElementSetCornerColoursElement *rec;
    char *end;
    int count = 0;
    hud_gauge_show();
    rec = (struct GuiElementSetCornerColoursElement *)D_U_0032DB20_00396568;
    end = (char *)D_U_0032DB20_00396568 + 0x750;
    do {
        int v;
        if ((rec->unk_04 & 0x10) || D_U_001D9F0C_00396568) {
            v = rec->hold_timer;
            if (v < 10) {
                rec->hold_timer = 10;
            }
            v = rec->hold_timer;
        } else {
            v = rec->hold_timer;
        }
        if (v > 0) {
            v = v - 1;
            rec->hold_timer = v;
            if (v > 0) {
                count++;
                if (rec->unk_6C < 30) {
                    rec->unk_6C = rec->unk_6C + 1;
                }
            } else if (rec->unk_6C >= -5) {
                rec->unk_6C = rec->unk_6C - 1;
            }
        } else if (rec->unk_6C >= -5) {
            rec->unk_6C = rec->unk_6C - 1;
        }
        if (rec->unk_68 != 0) {
            if (rec->unk_6C == -6) {
                hud_widget_start((char *)rec);
            }
        }
        if (arg != 0) {
            void (*handler)(char *) = *(void (**)(char *))(&rec->unk_14);
            if (handler) {
                handler(rec);
            }
        }
        rec = (struct GuiElementSetCornerColoursElement *)((u8 *)rec + 0x90);
    } while ((int)rec < (int)end);
    return count;
}
/* localdecomp:end func_U_00391D08 */
