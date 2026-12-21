#include "common.h"

/* localdecomp:start func_L40_003EFD50 */
/* log: first draft MATCH with the file flags (and with -mvu0-use-vf0-vf2 --as ps2as). */
extern s32 D_L40_00246E1C;
extern s32 func_L39_005B4398(s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* squad_bot_idle_animation: Picks the next idle animation of a squad bot when the current one has ended: usually animation 0, now and then animation 1.
 * @param a0 the bot moby.
 */
void func_L40_003EFD50(u8 *moby) {
    if (moby[0x42] < 2 && (moby[0x60] & 2)) {
        if (func_L39_005B4398(D_L40_00246E1C - 1) == 0) {
            func_003C3A10(moby, 1, 0, 0x11);
        } else if (moby[0x42] != 0) {
            func_003C3A10(moby, 0, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L40_003EFD50 */
