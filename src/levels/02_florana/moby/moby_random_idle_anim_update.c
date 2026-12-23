#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"

/* localdecomp:start func_L02_00350398 */
s32 rand_below(s32);
void moby_anim_blend(void *, s32, s32, s32);

/* Idle animation shuffler: on the first frame blends into one of sequences 0 to 3 at random,
   then picks another at random whenever the current one finishes. */
void moby_random_idle_anim_update(void *moby) {
    s32 keyframe;
    s32 sequence;
    u8 current_sequence;
    u8 finished_sequence;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        current_sequence = *(u8 *)((u8 *)moby + 0x43);
        if (current_sequence != rand_below(4)) {
            sequence = rand_below(4);
            keyframe = rand_below(2);
            moby_anim_blend(moby, sequence, keyframe, rand_below(0xA));
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if ((*(u8 *)((u8 *)moby + 0x20)) == 1) {
        if ((*(u8 *)((u8 *)moby + 0x60)) & 2) {
            finished_sequence = *(u8 *)((u8 *)moby + 0x43);
            if (finished_sequence != rand_below(4)) {
                moby_anim_blend(moby, rand_below(4), 0, 0x11);
            }
        }
    }
}
/* localdecomp:end func_L02_00350398 */
