#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0059C5F0 (src/levels/shared/L39_0059C5F0.c): 8 -> 10 */
/* localdecomp:start func_L39_0059B260 */
extern u8 mp_hud_item_table_us[];
extern s32 hud_widgets_force_show_us;
__asm__(".extern D_L39_0024BDE4, 16");
extern void func_00393450_0059B260(void *);

/* Updates an array of 0x90-byte slots: sets a timer to 10 when a flag is set, counts down timers,
 * adjusts a second counter between -5 and 30, calls a callback per slot when asked, and returns how
 * many slots are still active. */
s32 hud_widgets_update_mp(s32 a0) {
    s32 n = 0;
    u8 *e = mp_hud_item_table_us;
    s32 v;
    do {
        if ((*(s32 *)(e + 4) & 0x10) || hud_widgets_force_show_us != 0) {
            if (*(s32 *)(e + 0x7C) < 10) {
                *(s32 *)(e + 0x7C) = 10;
            }
        }
        v = *(s32 *)(e + 0x7C);
        if (v > 0 && (*(s32 *)(e + 0x7C) = v - 1, v - 1 > 0)) {
            n++;
            if (*(s32 *)(e + 0x6C) < 30) {
                *(s32 *)(e + 0x6C) = *(s32 *)(e + 0x6C) + 1;
            }
        } else if (*(s32 *)(e + 0x6C) >= -5) {
            *(s32 *)(e + 0x6C) = *(s32 *)(e + 0x6C) - 1;
        }
        if (*(s32 *)(e + 0x68) != 0 && *(s32 *)(e + 0x6C) == -6) {
            func_00393450_0059B260(e);
        }
        if (a0 != 0 && *(void **)(e + 0x14) != 0) {
            ((void (*)(void *))*(void **)(e + 0x14))(e);
        }
        e += 0x90;
    } while ((s32)e < (s32)mp_hud_item_table_us + 0x750);
    return n;
}
/* localdecomp:end func_L39_0059B260 */
