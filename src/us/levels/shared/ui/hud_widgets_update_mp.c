#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"

/* NTSC-U version of `hud_widgets_update_mp`. Constants changed from PAL to NTSC-U: 8 -> 10. */
/* localdecomp:start func_L39_0059B260 */
extern u8 mp_hud_item_table_us[];
extern s32 hud_widgets_force_show_us;
__asm__(".extern D_L39_0024BDE4, 16");
extern void func_00393450_0059B260(void *);

/* Updates an array of 0x90-byte slots: sets a timer to 10 when a flag is set, counts down timers,
 * adjusts a second counter between -5 and 30, calls a callback per slot when asked, and returns how
 * many slots are still active. */
s32 hud_widgets_update_mp_us(s32 a0) {
    s32 n = 0;
    struct GuiElementSetCornerColoursElement *e = (struct GuiElementSetCornerColoursElement *)mp_hud_item_table_us;
    s32 v;
    do {
        if ((e->unk_04 & 0x10) || hud_widgets_force_show_us != 0) {
            if (e->hold_timer < 10) {
                e->hold_timer = 10;
            }
        }
        v = e->hold_timer;
        if (v > 0 && (e->hold_timer = v - 1, v - 1 > 0)) {
            n++;
            if (e->unk_6C < 30) {
                e->unk_6C = e->unk_6C + 1;
            }
        } else if (e->unk_6C >= -5) {
            e->unk_6C = e->unk_6C - 1;
        }
        if (e->unk_68 != 0 && e->unk_6C == -6) {
            func_00393450_0059B260(e);
        }
        if (a0 != 0 && e->unk_14 != 0) {
            ((void (*)(void *))e->unk_14)(e);
        }
        e = (struct GuiElementSetCornerColoursElement *)((u8 *)e + 0x90);
    } while ((s32)e < (s32)mp_hud_item_table_us + 0x750);
    return n;
}
/* localdecomp:end func_L39_0059B260 */
