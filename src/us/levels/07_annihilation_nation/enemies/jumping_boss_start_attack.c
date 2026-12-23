#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003B52E8 */
extern s32 func_0037E1D8(s32);
extern void jumping_boss_set_state(u8 *, s32);
extern s32 sound_stream_queue_add(s32, u8 *, s32, s32);
extern void moby_set_triggered(u8 *, s32);

/* Switches the moby's mode (stored at offset 0x31F) to a1, resetting its counter when it changes.
 * Then sets state 6 or 7 for mode 0, or plays a sound and sets state 0xB or 0xC for mode 1, picking
 * randomly when unchanged. */
void jumping_boss_start_attack(u8 *a0, s32 a1) {
    u8 *s = *(u8 **)(a0 + 0x68);
    s32 old = s[0x31F];
    s32 changed = old != a1;

    if (changed) {
        *(f32 *)(s + 0x310) = *(f32 *)(s + 0x30);
        s[0x31F] = a1;
        s[0x320] = 0;
    }
    if (a1 == 0) {
        if (changed || func_0037E1D8(4) == 0) {
            jumping_boss_set_state(a0, 6);
        } else {
            jumping_boss_set_state(a0, 7);
        }
    } else if (a1 == 1) {
        if (*(s16 *)(s + 0x328) == 0) {
            sound_stream_queue_add(4, a0, 0, 0x78);
            *(s16 *)(s + 0x328) = 0x258;
        }
        if (changed || func_0037E1D8(4) == 0) {
            jumping_boss_set_state(a0, 0xB);
        } else {
            jumping_boss_set_state(a0, 0xC);
        }
    }
    moby_set_triggered(a0, 0);
}
/* localdecomp:end func_L07_003B52E8 */
