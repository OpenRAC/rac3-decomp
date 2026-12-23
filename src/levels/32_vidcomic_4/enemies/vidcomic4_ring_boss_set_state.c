#include "common.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A1670 */
void moby_set_state(s32, s32, s32);

/* Puts the ring boss into a moby state. Entering state 3 also returns the ring to rest (ring
   state 4). */
void vidcomic4_ring_boss_set_state(void *moby, s32 state) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    moby_set_state((s32) moby, state, -1);
    if (*(u8 *)((u8 *)moby + 0x20) == 3) {
        *(s8 *)(pvars + 0x229) = 1;
        *(s8 *)(pvars + 0x228) = 0;
        *(s32 *)(pvars + 0x21C) = 4;
    }
}
/* localdecomp:end func_L32_003A1670 */
