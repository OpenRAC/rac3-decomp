#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x7D];
    /* 0x7D */ s8 unk_7D;
} BossFightFirstFrameInitVars;


/* localdecomp:start func_L21_00337BB8 */
void moby_set_state(s32, s32, s32);
/* On the first frame (state 0) clears the placed-helper count and moves to state 1, returning 1;
   otherwise returns 0. */
s32 boss_fight_first_frame_init(struct Moby *moby) {
    if ((moby->state) != 0) {
        return 0;
    }
    ((BossFightFirstFrameInitVars *)moby->pvar)->unk_7D = 0;
    moby_set_state((s32) moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L21_00337BB8 */
