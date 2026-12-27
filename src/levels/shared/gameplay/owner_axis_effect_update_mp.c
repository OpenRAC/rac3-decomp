#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0051C2F8 */
#include "vu0.h"


extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Update of an effect attached to a class 0xA5D moby: it travels along the owner's local axis,
   keeps the owner's rotation, grows, fades past distance 8 and is removed at 8.8, on timeout or
   when the owner is gone. */
void owner_axis_effect_update_mp(struct Moby *moby) {
    OwnerAxisEffectVars *pvars = moby->pvar;
    OwnerAxisEffectOwner *owner;
    void *owner_pvars;

    pvars->unk_04 += 0.32000002f;
    if (timer_tick(&pvars->unk_08) || pvars->unk_04 >= 8.8f || (owner = pvars->owner) == 0 || owner->unk_AA != 0xA5D
        || owner->unk_20 == 0xFE || owner->unk_20 == 0xFD) {
        moby_remove(moby);
        return;
    }
    owner_pvars = owner->owner_pvars;
    qzero(&moby->position.x);
    moby->position.y = -pvars->unk_04;
    vec_rotate_by_matrix(&moby->position.x, &moby->position.x, &pvars->owner->_pAC[20]);
    vec_add_ba(&moby->position.x, &moby->position.x, owner_pvars);
    *(vu0_q *)&moby->rotation = pvars->owner->rotation;
    if (pvars->unk_04 > 8.0f) {
        moby->opacity = (1.0f - (pvars->unk_04 - 8.0f) * 10.0f) * 127.0f;
    }
    moby->scale = pvars->unk_0C * 0.1f + pvars->unk_0C * pvars->unk_04 * 0.125f;
}
/* localdecomp:end func_L39_0051C2F8 */
