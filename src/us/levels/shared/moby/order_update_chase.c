#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby_types.h"

typedef void (*Fn_335C70)(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} OrderUpdateChaseDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} OrderUpdateChaseData;


/* localdecomp:start func_L01_003351A0 */
s32 order_update_chase_us(u8 *a, struct OrderVars *b, u8 *m, struct OrderActorData *d, s32 value, struct OrderOrders *cfg, struct OrderActorVtable *vt)
{
    extern void actor_try_direct_waypoint(u8 *, struct OrderActorData *);
    extern f32 func_L01_0040BFE8(void *, void *);
    extern void actor_pick_waypoint(void *, void *, f32);
    extern s32 walker_step_facing_point(u8 *, void *);
    vu0_q target;
    actor_try_direct_waypoint(m,d);
    target=((OrderActorDataTarget *)d->target)->unk_10;
    if (func_L01_0040BFE8(&d->unk_410,&target)>1.0f ||
        func_L01_0040BFE8(m+0x10,&d->goal)<0.75f ||
        func_L01_0040BFE8(m+0x10,&b->position)>4.0f) {
        OrderUpdateChaseDataView *t=d->target;
        *(vu0_q *)&d->goal=t->unk_10;
        *(vu0_q *)&d->unk_410=t->unk_10;
        actor_pick_waypoint(m,d,12.0f);
        *(vu0_q *)&b->position=((OrderUpdateChaseData *)m)->unk_10;
        d->unk_430=0;
    }
    walker_step_facing_point(m,&d->goal);
    *(vu0_q *)&d->unk_400=((OrderActorDataTarget *)d->target)->unk_10;
    if (cfg->unk_97==0) ((*(void (**)(u8 *,s32,s32))&vt->unk_24))(m,0,10);
    else ((*(void (**)(u8 *,s32,s32))&vt->unk_20))(m,0,10);
    return 0;
}
/* localdecomp:end func_L01_003351A0 */
