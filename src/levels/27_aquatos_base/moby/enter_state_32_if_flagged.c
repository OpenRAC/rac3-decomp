#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L27_0039F6A8 */
void guise_talk_set_active(s32, s32);
void moby_set_state(void *, s32, s32);
void moby_set_triggered(void *, s32);

/* When pvars+0x48C is set and the sub-state is not 6, clears the moby's triggered bit and
   switches it to state 0x20. */
void enter_state_32_if_flagged(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((moby != 0) && (pvars != 0) && ((*(s32 *)((u8 *)pvars + 0x48C)) != 0) && ((*(u8 *)((u8 *)moby + 0x95)) != 6)) {
        guise_talk_set_active((s32) moby, 0);
        moby_set_triggered(moby, 0);
        moby_set_state(moby, 0x20, 6);
    }
}
/* localdecomp:end func_L27_0039F6A8 */

/* localdecomp:start func_L27_0039F718 */
typedef struct { u8 p0[0x47C]; void *f47C; u8 p480[0x14]; s32 f494; s32 f498; s32 f49C; u8 p4A0[0x88]; f32 f528; } S_F718_D;
typedef struct S_F718_O { u8 p0[0x10]; f32 f10; f32 f14; u8 p18[8]; u8 b20; u8 p21[0x47]; S_F718_D *f68; u8 p6C[0x29]; u8 b95; u16 h96; } S_F718_O;
extern f32 fast_atan2(f32, f32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);

extern void start_bump_reaction(S_F718_O *, S_F718_O *);
/* Pairs two mobys that bumped into each other: the one with the larger +0x96 goes to state 6,
   facing the other and recording it, with a random speed. Does nothing if either is dead or
   already in state 6, or their sub-states differ or are not 1. */
void start_bump_reaction(S_F718_O *moby, S_F718_O *other) {
    S_F718_D *pvars = moby->f68;
    if (moby == 0) return;
    if (moby->b20 == 0xFE) return;
    if (moby->b20 == 0xFD) return;
    if (other == 0) return;
    if (other->b20 == 0xFE) return;
    if (other->b20 == 0xFD) return;
    if (moby->b20 == 6) return;
    if (moby->b95 != 1) return;
    if (other->b20 == 6) return;
    if (other->b95 != moby->b95) return;
    if (moby->h96 < other->h96) {
        start_bump_reaction(other, moby);
        return;
    }
    pvars->f528 = fast_atan2(other->f10 - moby->f10, other->f14 - moby->f14);
    {
        s32 speed = rand_int(0x15, 0x18);
        pvars->f47C = other;
        pvars->f494 = 0;
        pvars->f49C = -0x18;
        pvars->f498 = speed;
    }
    moby_set_state(moby, 6, -1);
}
/* localdecomp:end func_L27_0039F718 */
