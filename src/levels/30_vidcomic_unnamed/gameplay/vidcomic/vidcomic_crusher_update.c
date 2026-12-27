#include "common.h"
#include "names/levels/level_30.h"
#include "structs/moby.h"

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

/* localdecomp:start func_L30_00346230 */
void vidcomic_crusher_init();
void vidcomic_crusher_run_state(void *);
void vidcomic_crusher_cycle(void *);

/* Update of a crusher that rises and falls on a fixed clock: sets it up in state 0, then picks
   the current part of the cycle and runs it. */
void vidcomic_crusher_update(struct Moby *moby) {
    if ((moby->state) == 0) {
        vidcomic_crusher_init();
    }
    vidcomic_crusher_cycle(moby);
    vidcomic_crusher_run_state(moby);
}
/* localdecomp:end func_L30_00346230 */

/* localdecomp:start func_L30_00346278 */
/* Initializes the crusher: converts its five timings from 60 Hz to 50 Hz frames, takes its
   current z as the top of the travel and clears its sound slot. */
void vidcomic_crusher_init(struct Moby *moby) {
    s32 six = 6;
    S_L30_00346278_inner *pvars = moby->pvar;
    pvars->lower_frames = (pvars->lower_frames * 5 + 2) / six;
    pvars->raise_frames = (pvars->raise_frames * 5 + 2) / six;
    pvars->down_frames = (pvars->down_frames * 5 + 2) / six;
    pvars->up_frames = (pvars->up_frames * 5 + 2) / six;
    pvars->phase_offset = (pvars->phase_offset * 5 + 2) / six;
    pvars->top_z = moby->position.z;
    pvars->sound_slot = -1;
}
/* localdecomp:end func_L30_00346278 */
