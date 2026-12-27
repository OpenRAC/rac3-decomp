#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_0035F9B0 */
extern void moby_set_state(void *, int, int);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ s32 unk_2D0;
} BattledroneDismissSignalKorosVarsView;


/* Shows a hidden moby: clears flag bits 0x41, restores bit 0x1000 and the collision from its
   class, and sets state 1. */
void battledrone_show_koros(struct Moby *moby)
{
    struct MobyClass *pclass = moby->pclass;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= pclass->mode_flags & 0x1000;
    moby->collision = pclass->collision;
    moby_set_state(moby, 1, 5);
}
/* localdecomp:end func_L14_0035F9B0 */

/* localdecomp:start func_L14_0035FA00 */
void moby_anim_blend(void *, s32, s32, s32);

/* Writes 2 to the word at pvar +0x2D0, probably telling the passenger to leave, and blends back
   to animation 0 if another one is playing. */
void battledrone_dismiss_signal_koros(struct Moby *moby) {
    ((BattledroneDismissSignalKorosVarsView *)moby->pvar)->unk_2D0 = 2;
    if ((moby->cur_seq) != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L14_0035FA00 */
