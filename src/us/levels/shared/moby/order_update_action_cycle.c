#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"


/* localdecomp:start func_L01_00335720 */
s32 order_update_action_cycle_us(struct Moby *a, struct OrderVars *b, u8 *c, struct OrderActorData *d, struct OrderOrders *cfg, struct OrderActorVtable *vt) {
    extern s32 timer_tick_us(u8 *);
    extern s32 rand_int_us(s32,s32);
    if (a->class_byte == 0) {
        if ((*(void (**)(u8 *,s32,s32))&vt->unk_5C))
            ((*(void (**)(u8 *,s32,s32))&vt->unk_5C))(c,1,10);
        if (b->unk_5D) {
            a->class_byte=1;
            b->timer_60=rand_int_us(120,240);
        }
    } else if (a->class_byte==1) {
        if ((*(void (**)(u8 *,s32,s32))&vt->unk_60))
            ((*(void (**)(u8 *,s32,s32))&vt->unk_60))(c,0,3);
        if ((cfg->unk_16!=2 && timer_tick_us(&b->timer_60)) ||
            ((s8)b->unk_5C!=-1 && timer_tick_us(&b->timer_7C))) a->class_byte=2;
    } else if (a->class_byte==2) {
        if ((*(void (**)(u8 *,s32,s32))&vt->unk_64))
            ((*(void (**)(u8 *,s32,s32))&vt->unk_64))(c,1,3);
        if (b->unk_5D) {
            a->class_byte=3;
            b->timer_60=rand_int_us(60,150);
        }
    } else if (a->class_byte==3) {
        if ((*(void (**)(u8 *,s32,s32))&vt->unk_68))
            ((*(void (**)(u8 *,s32,s32))&vt->unk_68))(c,1,3);
        if (timer_tick_us(&b->timer_60) && b->unk_5D) a->class_byte=0;
    }
    return 0;
}
/* localdecomp:end func_L01_00335720 */
