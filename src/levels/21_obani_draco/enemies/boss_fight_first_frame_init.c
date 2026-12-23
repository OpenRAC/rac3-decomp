#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_00337BB8 */
void moby_set_state(s32, s32, s32);
/* On the first frame (state 0) clears the placed-helper count and moves to state 1, returning 1;
   otherwise returns 0. */
s32 boss_fight_first_frame_init(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) != 0) {
        return 0;
    }
    *(s8 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x7D) = 0;
    moby_set_state((s32) moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L21_00337BB8 */
