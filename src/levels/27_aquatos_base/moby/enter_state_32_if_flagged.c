#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_base.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L27_0039F6A8 */
void guise_talk_set_active(s32, s32);
void moby_set_state(void *, s32, s32);
void moby_set_triggered(void *, s32);

/* When pvars+0x48C is set and the sub-state is not 6, clears the moby's triggered bit and
   switches it to state 0x20. */
void enter_state_32_if_flagged(struct Moby *moby) {
    struct EnterState32IfFlaggedVars *pvars;

    pvars = moby->pvar;
    if ((moby != 0) && (pvars != 0) && ((pvars->unk_48C) != 0) && ((moby->behavior) != 6)) {
        guise_talk_set_active((s32) moby, 0);
        moby_set_triggered(moby, 0);
        moby_set_state(moby, 0x20, 6);
    }
}
/* localdecomp:end func_L27_0039F6A8 */

/* localdecomp:start func_L27_0039F718 */
extern f32 fast_atan2(f32, f32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);

extern void start_bump_reaction(EnterStateIfFlaggedView *, EnterStateIfFlaggedView *);
/* Pairs two mobys that bumped into each other: the one with the larger +0x96 goes to state 6,
   facing the other and recording it, with a random speed. Does nothing if either is dead or
   already in state 6, or their sub-states differ or are not 1. */
void start_bump_reaction(EnterStateIfFlaggedView *moby, EnterStateIfFlaggedView *other) {
    StartBumpReactionView *pvars = moby->pvars;
    if (moby == 0) return;
    if (moby->unk_20 == 0xFE) return;
    if (moby->unk_20 == 0xFD) return;
    if (other == 0) return;
    if (other->unk_20 == 0xFE) return;
    if (other->unk_20 == 0xFD) return;
    if (moby->unk_20 == 6) return;
    if (moby->unk_95 != 1) return;
    if (other->unk_20 == 6) return;
    if (other->unk_95 != moby->unk_95) return;
    if (moby->unk_96 < other->unk_96) {
        start_bump_reaction(other, moby);
        return;
    }
    pvars->unk_528 = fast_atan2(other->unk_10 - moby->unk_10, other->unk_14 - moby->unk_14);
    {
        s32 speed = rand_int(0x15, 0x18);
        pvars->unk_47C = other;
        pvars->unk_494 = 0;
        pvars->unk_49C = -0x18;
        pvars->unk_498 = speed;
    }
    moby_set_state(moby, 6, -1);
}
/* localdecomp:end func_L27_0039F718 */
