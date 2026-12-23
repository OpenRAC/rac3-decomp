#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0059C5F0 */
extern u8 mp_hud_item_table[];
extern s32 hud_widgets_force_show;
__asm__(".extern D_L39_0024BCE4, 16");
extern void hud_widget_start(void *);
/* Updates the 13 HUD widgets: counts down each one's hold time, fades it in or out, and applies
   pending settings once it is fully hidden. A nonzero draw also runs the callback at +0x14.
   Returns how many are still held on screen. */
s32 hud_widgets_update_mp(s32 draw) {
    s32 shown = 0;
    u8 *widget = mp_hud_item_table;
    s32 hold;
    do {
        /* +0x7C is the frames left to hold, +0x6C the fade counter (-6 to 30), +0x68 marks
           pending settings. */
        if ((*(s32 *)(widget + 4) & 0x10) || hud_widgets_force_show != 0) {
            if (*(s32 *)(widget + 0x7C) < 8) {
                *(s32 *)(widget + 0x7C) = 8;
            }
        }
        hold = *(s32 *)(widget + 0x7C);
        if (hold > 0 && (*(s32 *)(widget + 0x7C) = hold - 1, hold - 1 > 0)) {
            shown++;
            if (*(s32 *)(widget + 0x6C) < 30) {
                *(s32 *)(widget + 0x6C) = *(s32 *)(widget + 0x6C) + 1;
            }
        } else if (*(s32 *)(widget + 0x6C) >= -5) {
            *(s32 *)(widget + 0x6C) = *(s32 *)(widget + 0x6C) - 1;
        }
        if (*(s32 *)(widget + 0x68) != 0 && *(s32 *)(widget + 0x6C) == -6) {
            hud_widget_start(widget);
        }
        if (draw != 0 && *(void **)(widget + 0x14) != 0) {
            ((void (*)(void *))*(void **)(widget + 0x14))(widget);
        }
        widget += 0x90;
    } while ((s32)widget < (s32)mp_hud_item_table + 0x750);
    return shown;
}
/* localdecomp:end func_L39_0059C5F0 */
