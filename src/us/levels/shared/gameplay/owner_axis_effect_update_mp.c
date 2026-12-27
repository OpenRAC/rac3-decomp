#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0051BFA8 */
#include "vu0.h"


extern s32 timer_tick_us(void *);
extern void moby_remove_us(s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* Update of an effect attached to a class 0xA5D moby: it travels along the owner's local axis,
   keeps the owner's rotation, grows, fades past distance 8 and is removed at 8.8, on timeout or
   when the owner is gone. */
void owner_axis_effect_update_mp_us(struct Moby *self) {
    OwnerAxisEffectVars *v = self->pvar;
    OwnerAxisEffectOwner *o;
    void *b;

    v->unk_04 += 0.26666668f;
    if (timer_tick_us(&v->unk_08) || v->unk_04 >= 8.8f || (o = v->owner) == 0 || o->unk_AA != 0xA5D
        || o->unk_20 == 0xFE || o->unk_20 == 0xFD) {
        moby_remove_us((s32)self);
        return;
    }
    b = o->owner_pvars;
    qzero(&self->position.x);
    self->position.y = -v->unk_04;
    vec_rotate_by_matrix_us(&self->position.x, &self->position.x, &v->owner->_pAC[20]);
    vec_add_ba(&self->position.x, &self->position.x, b);
    *(vu0_q *)&self->rotation = v->owner->rotation;
    if (v->unk_04 > 8.0f) {
        self->opacity = (1.0f - (v->unk_04 - 8.0f) * 10.0f) * 127.0f;
    }
    self->scale = v->unk_0C * 0.1f + v->unk_0C * v->unk_04 * 0.125f;
}
/* localdecomp:end func_L39_0051BFA8 */
