#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0051F6B8 */

extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(struct Moby *);

/* Draw callback of the explosion moby: removes it if its entity slot is no longer held. It draws
   nothing. */
void mp_blast_draw(struct Moby *moby) {
    GatlingVec4 v;
    struct MpBlastVars *pvars;

    if (moby == 0) {
        return;
    }
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    pvars = moby->pvar;
    if (pvars == 0) {
        return;
    }
    if (!entity_slot_is_held(moby->oclass, pvars->slot)) {
        moby_remove(moby);
    } else {
        v.q = *(vu0_q *)&moby->position;
        v.f[3] = 2.0f;
    }
}
/* localdecomp:end func_L39_0051F6B8 */
