#include "common.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "pvars/koros.h"
#include "structs/koros_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_00355FE0 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_with_part(void *, void *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} MegabotShowKorosRecordUnk24;

typedef struct {
    /* 0x000 */ u8 pad_00[0x26C];
    /* 0x26C */ s32 unk_26C;
} MegabotDismissSignalKorosVars;



/* Shows the moby and its part moby (pvar +0x260): clears flag bits 0x41 and restores bit 0x1000
   and the collision from their classes, then sets state 1 and starts the animation on both. */
void megabot_show_koros(struct Moby *moby) {
    struct MegabotShowKorosVars *pvars;
    u16 flags;

    pvars = moby->pvar;
    {
        struct MegabotShowKorosRecord *z = (struct MegabotShowKorosRecord *)moby->pclass;
        flags = moby->mode_flags & 0xFFBE;
        moby->mode_flags = flags;
        flags |= z->unk_44 & 0x1000;
        moby->mode_flags = flags;
        moby->collision = z->collision;
    }

    {
        struct MegabotShowKorosRecord *y = pvars->unk_260;
        y->flags = y->flags & 0xFFBE;
    }

    {
        struct MegabotShowKorosRecord *y = pvars->unk_260;
        struct MegabotShowKorosRecord *z = y->unk_24;
        flags = y->flags;
        flags |= z->unk_44 & 0x1000;
        y->flags = flags;
    }

    {
        struct MegabotShowKorosRecord *y = pvars->unk_260;
        y->unk_98 = ((MegabotShowKorosRecordUnk24 *)y->unk_24)->unk_10;
    }

    moby_set_state(moby, 1, 7);
    moby_anim_blend_with_part(moby, pvars, 0, 0, 0);
}
/* localdecomp:end func_L14_00355FE0 */

/* localdecomp:start func_L14_00356098 */
/* Writes 2 to the word at pvar +0x26C. The carrier's dismiss routine calls it on its class
   0x1699 passengers, probably as a signal to leave. */
void megabot_dismiss_signal_koros(struct Moby *moby) {
    ((MegabotDismissSignalKorosVars *)moby->pvar)->unk_26C = 2;
}
/* localdecomp:end func_L14_00356098 */
