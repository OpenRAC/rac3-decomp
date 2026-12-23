#include "common.h"

typedef struct S_L30_00346278_inner {
    u8 pad0[4];
    s32 lower_frames;
    s32 raise_frames;
    s32 down_frames;
    s32 up_frames;
    s32 phase_offset;
    f32 travel;
    f32 top_z;
    s32 sound_slot;
} S_L30_00346278_inner;
typedef struct S_L30_00346278 {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x4C];
    S_L30_00346278_inner *f68;
} S_L30_00346278;

/* localdecomp:start func_L30_00346230 */
void func_L30_00346278();
void func_L30_00346320(void *);
void func_L30_00346600(void *);

/* Update of a crusher that rises and falls on a fixed clock: sets it up in state 0, then picks
   the current part of the cycle and runs it. */
void func_L30_00346230(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        func_L30_00346278();
    }
    func_L30_00346600(moby);
    func_L30_00346320(moby);
}
/* localdecomp:end func_L30_00346230 */

/* localdecomp:start func_L30_00346278 */
/* Initializes the crusher: converts its five timings from 60 Hz to 50 Hz frames, takes its
   current z as the top of the travel and clears its sound slot. */
void func_L30_00346278(S_L30_00346278 *moby) {
    s32 six = 6;
    S_L30_00346278_inner *pvars = moby->f68;
    pvars->lower_frames = (pvars->lower_frames * 5 + 2) / six;
    pvars->raise_frames = (pvars->raise_frames * 5 + 2) / six;
    pvars->down_frames = (pvars->down_frames * 5 + 2) / six;
    pvars->up_frames = (pvars->up_frames * 5 + 2) / six;
    pvars->phase_offset = (pvars->phase_offset * 5 + 2) / six;
    pvars->top_z = moby->f18;
    pvars->sound_slot = -1;
}
/* localdecomp:end func_L30_00346278 */
