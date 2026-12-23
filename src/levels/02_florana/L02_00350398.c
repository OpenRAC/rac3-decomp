#include "common.h"

/* localdecomp:start func_L02_00350398 */
s32 func_00382468(s32);
void func_003C3A10(void *, s32, s32, s32);

/* Idle animation shuffler: on the first frame blends into one of sequences 0 to 3 at random,
   then picks another at random whenever the current one finishes. */
void func_L02_00350398(void *moby) {
    s32 keyframe;
    s32 sequence;
    u8 current_sequence;
    u8 finished_sequence;

    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        current_sequence = *(u8 *)((u8 *)moby + 0x43);
        if (current_sequence != func_00382468(4)) {
            sequence = func_00382468(4);
            keyframe = func_00382468(2);
            func_003C3A10(moby, sequence, keyframe, func_00382468(0xA));
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
    if ((*(u8 *)((u8 *)moby + 0x20)) == 1) {
        if ((*(u8 *)((u8 *)moby + 0x60)) & 2) {
            finished_sequence = *(u8 *)((u8 *)moby + 0x43);
            if (finished_sequence != func_00382468(4)) {
                func_003C3A10(moby, func_00382468(4), 0, 0x11);
            }
        }
    }
}
/* localdecomp:end func_L02_00350398 */
