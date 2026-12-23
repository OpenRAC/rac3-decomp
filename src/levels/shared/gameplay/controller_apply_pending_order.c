#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e001c.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} ActorClassTable;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} HitDamageRecord;

/* localdecomp:start func_L01_00333F18 */
extern u8 *moby_array;
extern u128_t zero_vector;
/* Switches the controller to its pending order (state = vars +0x5C plus 5), after first passing
   through state 16 if the new orders' +0x8F asks for it. Loads the orders' settings into the
   controller and its actor, and by chance queues the previous or the new orders' voice line
   (probably). */
void controller_apply_pending_order(u8 *controller)
{
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern void moby_set_state(u8 *, s32, s32);
    extern void controller_scale_health_damage(u8 *, u8 *);
    extern void moby_set_triggered(u8 *, s32);
    extern s32 rand_below(s32);
    extern int controller_queue_line(u8 *, int);
    u8 *vars=*(u8 **)(controller+0x68);
    u8 *orders=*(u8 **)(*(u8 **)(controller+0xB8)+0x68);
    ActorClassTable *actor_vtable=class_vtable_get(*(s32 *)(vars+0x40),4,0x9C);
    u8 *actor_data=actor_vtable->fn(moby_array+(*(s32 *)(vars+0x50)<<8));
    if(orders[0x8F]!=0 && controller[0x20]!=16 && (s8)vars[0x5C]+5!=16) {
        moby_set_state(controller,16,-1);
        return;
    }
    moby_set_state(controller,(s8)vars[0x5C]+5,-1);
    vars[0x5D]=vars[0x5E]=0;
    *(s8 *)(vars+0x5C)=-1;
    controller_scale_health_damage(orders,actor_data);
    if(orders[0x95]!=0) moby_set_triggered(controller,1);
    if(*(s32 *)(orders+0x6C)!=-1 && orders[0x99]!=0)
        *(s32 *)(actor_data+0x1CC)=*(s32 *)(orders+0x6C);
    else
        *(s32 *)(actor_data+0x1CC)=-1;
    *(s32 *)(vars+0x7C)=*(s32 *)(orders+0x7C);
    if(orders[0x98]!=0) {
        *(s32 *)(actor_data+0x244)=0;
        *(s32 *)(actor_data+0x240)=0;
        *(u128_t *)(actor_data+0x230)=zero_vector;
    }
    if(*(s32 *)(vars+0x4C)!=-1) {
        u8 *previous_orders=*(u8 **)((*(s32 *)(vars+0x4C)<<8)+(s32)moby_array+0x68);
        if(previous_orders[0x9A]!=0 && *(s32 *)(previous_orders+0x78)!=-1 && orders[0x1A]==0) {
            if(previous_orders[0x9B]>=100 || rand_below(100)<previous_orders[0x9B])
                controller_queue_line(controller,*(s32 *)(previous_orders+0x78));
        } else if(orders[0x9A]==0 && *(s32 *)(orders+0x78)!=-1 && orders[0x1A]==0) {
            if(orders[0x9B]>=100 || rand_below(100)<orders[0x9B])
                controller_queue_line(controller,*(s32 *)(orders+0x78));
        }
        if(previous_orders[0x90]!=0)
            ((Fn_335C70 *)actor_vtable)[0x88/4](moby_array+(*(s32 *)(vars+0x50)<<8));
        else if(previous_orders[0x91]!=0)
            ((Fn_335C70 *)actor_vtable)[0x8C/4](moby_array+(*(s32 *)(vars+0x50)<<8));
    }
}
/* localdecomp:end func_L01_00333F18 */
