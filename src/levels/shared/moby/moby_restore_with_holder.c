#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_00335DB0 */
extern u8 *nanotech_holder_spawn(struct Moby *, s32, s32, s32, s32);

/* Brings a moby back into play: clears mode flags 0x41, restores two values from its class, sets
   state 1 and, for classes 501 and 512, creates the holder that goes with it (probably a
   nanotech holder). */
void moby_restore_with_holder(struct Moby *moby) {
    struct MobyClass *cls;
    struct MobyRestoreWithHolderVars *pvars;

    cls = moby->pclass;
    pvars = moby->pvar;
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= cls->mode_flags & 0x1000;
    moby->collision = cls->collision;
    moby->state = 1;
    pvars->unk_130 = 0;
    if (moby->oclass == 501) {
        pvars->unk_12C = nanotech_holder_spawn(moby, 0, pvars->unk_134, pvars->unk_138, pvars->unk_13C);
    } else if (moby->oclass == 512) {
        pvars->unk_12C = nanotech_holder_spawn(moby, 1, pvars->unk_134, pvars->unk_138, pvars->unk_13C);
    }
    moby->unk_7F = 0;
}
/* localdecomp:end func_L02_00335DB0 */
