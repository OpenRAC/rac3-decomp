#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_335C70)(u8 *);

/* localdecomp:start func_L01_00333F18 */
extern u8 *moby_array;
extern vu0_q zero_vector;
/* Switches the controller to its pending order (state = vars +0x5C plus 5), after first passing
   through state 16 if the new orders' +0x8F asks for it. Loads the orders' settings into the
   controller and its actor, and by chance queues the previous or the new orders' voice line
   (probably). */
void controller_apply_pending_order(struct Moby *controller)
{
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern void controller_scale_health_damage(struct ControllerOrders *, struct ControllerActorData *);
    extern void moby_set_triggered(struct Moby *, s32);
    extern s32 rand_below(s32);
    extern int controller_queue_line(struct Moby *, int);
    struct OrderVars *vars=controller->pvar;
    struct ControllerOrders *orders=controller->parent->pvar;
    ActorClassTable *actor_vtable=class_vtable_get(vars->class_id,4,0x9C);
    struct ControllerActorData *actor_data=actor_vtable->fn(moby_array+(vars->actor_index<<8));
    if(orders->unk_8F!=0 && controller->state!=16 && (s8)vars->unk_5C+5!=16) {
        moby_set_state(controller,16,-1);
        return;
    }
    moby_set_state(controller,(s8)vars->unk_5C+5,-1);
    vars->unk_5D=vars->unk_5E=0;
    *(s8 *)&vars->unk_5C=-1;
    controller_scale_health_damage(orders,actor_data);
    if(orders->unk_95!=0) moby_set_triggered(controller,1);
    if(orders->unk_6C!=-1 && orders->unk_99!=0)
        actor_data->unk_1CC=orders->unk_6C;
    else
        actor_data->unk_1CC=-1;
    vars->timer_7C=orders->timer_7C;
    if(orders->unk_98!=0) {
        actor_data->unk_244=0;
        actor_data->unk_240=0;
        *(vu0_q *)&actor_data->unk_230=zero_vector;
    }
    if(vars->handler_index!=-1) {
        struct ControllerApplyPendingPreviousOrders *previous_orders=((struct Moby *)moby_array)[vars->handler_index].pvar;
        if(previous_orders->unk_9A!=0 && previous_orders->line!=-1 && orders->unk_1A==0) {
            if(previous_orders->unk_9B>=100 || rand_below(100)<previous_orders->unk_9B)
                controller_queue_line(controller,previous_orders->line);
        } else if(orders->unk_9A==0 && orders->line!=-1 && orders->unk_1A==0) {
            if(orders->unk_9B>=100 || rand_below(100)<orders->unk_9B)
                controller_queue_line(controller,orders->line);
        }
        if(previous_orders->unk_90!=0)
            ((Fn_335C70 *)actor_vtable)[0x88/4](moby_array+(vars->actor_index<<8));
        else if(previous_orders->unk_91!=0)
            ((Fn_335C70 *)actor_vtable)[0x8C/4](moby_array+(vars->actor_index<<8));
    }
}
/* localdecomp:end func_L01_00333F18 */
