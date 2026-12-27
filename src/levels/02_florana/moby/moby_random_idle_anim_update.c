#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00350398 */
s32 rand_below(s32);
void moby_anim_blend(void *, s32, s32, s32);

/* Idle animation shuffler: on the first frame blends into one of sequences 0 to 3 at random,
   then picks another at random whenever the current one finishes. */
void moby_random_idle_anim_update(struct Moby *moby) {
    s32 keyframe;
    s32 sequence;
    u8 current_sequence;
    u8 finished_sequence;

    if ((moby->state) == 0) {
        current_sequence = moby->cur_seq;
        if (current_sequence != rand_below(4)) {
            sequence = rand_below(4);
            keyframe = rand_below(2);
            moby_anim_blend(moby, sequence, keyframe, rand_below(0xA));
        }
        moby->state = 1U;
    }
    if ((moby->state) == 1) {
        if ((moby->anim_flags) & 2) {
            finished_sequence = moby->cur_seq;
            if (finished_sequence != rand_below(4)) {
                moby_anim_blend(moby, rand_below(4), 0, 0x11);
            }
        }
    }
}
/* localdecomp:end func_L02_00350398 */
