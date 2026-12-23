#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"

/* localdecomp:start func_L09_003BFFC0 */
extern s32 timer_tick_short(u8 *);
extern s32 moby_play_sound(s32, s32, u8 *);

/* Plays sound 9 every 5000 ticks and, once a second timer has expired, fades the moby out by
   lowering its opacity, then hides it. */
void fade_out_with_sound_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (timer_tick_short(pvars + 0xD30)) {
        moby_play_sound(9, 0, moby);
        *(s16 *)(pvars + 0xD30) = 0x1388;
    }
    if (timer_tick_short(pvars + 0xD34)) {
        moby[0x23] -= 2;
        if ((u8)(moby[0x23] - 1) >= 0x7F) {
            *(u16 *)(moby + 0x34) |= 0x41;
        }
    }

}
/* localdecomp:end func_L09_003BFFC0 */
