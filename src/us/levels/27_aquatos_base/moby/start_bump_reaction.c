#include "common.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `start_bump_reaction` in
 * src/levels/27_aquatos_base/moby/enter_state_32_if_flagged.c. Constants changed from PAL to
 * NTSC-U: -24 -> -30.
 */
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L27_0039DF10 */
extern f32 vec3_scale_in_place_us(f32, f32);
extern s32 func_00382498(s32, s32);
extern void moby_set_state(void *, s32, s32);

extern void start_bump_reaction_us(struct Moby *, EnterStateIfFlaggedView *);

/* Starts a collision reaction between two mobys: returns unless both are valid, in the same group
 * and not in state 6; the one with the smaller value at 0x96 becomes a1. Stores the angle and a
 * random timer in a0's vars and sets a0 to state 6. */
void start_bump_reaction_us(struct Moby *a0, EnterStateIfFlaggedView *a1) {
    StartBumpReactionView *d = a0->pvar;
    if (a0 == 0) return;
    if (a0->state == 0xFE) return;
    if (a0->state == 0xFD) return;
    if (a1 == 0) return;
    if (a1->unk_20 == 0xFE) return;
    if (a1->unk_20 == 0xFD) return;
    if (a0->state == 6) return;
    if (a0->behavior != 1) return;
    if (a1->unk_20 == 6) return;
    if (a1->unk_95 != a0->behavior) return;
    if (a0->state_time < a1->unk_96) {
        start_bump_reaction_us(a1, a0);
        return;
    }
    d->unk_528 = vec3_scale_in_place_us(a1->unk_10 - a0->position.x, a1->unk_14 - a0->position.y);
    {
        s32 r = func_00382498(0x15, 0x18);
        d->unk_47C = a1;
        d->unk_494 = 0;
        d->unk_49C = -30;
        d->unk_498 = r;
    }
    moby_set_state(a0, 6, -1);
}
/* localdecomp:end func_L27_0039DF10 */
