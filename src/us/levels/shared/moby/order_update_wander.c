#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"

extern s32 timer_tick_us(u8 *);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_xy_us(void *, void *);

/* localdecomp:start func_L01_003354A8 */
typedef void (*Callback_00335AD0)(u8 *, s32, s32);
/* Per-frame update of wandering: walks towards the point at data +0x4A0 while turning smoothly to
   face it, picks a new one within 2 units of it, and pauses (controller +0xBC = 1) each time the
   idle timer at vars +0x68 runs out. Returns 0. */
s32 order_update_wander_us(struct Moby *a, struct OrderVars *b, struct Moby *moby, struct OrderActorData *state, s32 value, struct OrderOrders *cfg, Callback_00335AD0 *vt) {
    extern void walker_step(struct Moby *, void *, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern void angle_approach(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern s32 order_pick_wander_point(struct Moby *, struct OrderVars *, struct Moby *, struct OrderActorData *, s32, struct OrderOrders *);
    extern s32 timer_tick_us(u8 *);
    extern s32 rand_int_us(s32, s32);
    f32 *yaw=&moby->rotation.z;
    f32 *target=&state->unk_4A0.x;
    f32 angle;
    walker_step(moby,target,*yaw);
    angle=fast_atan2_us(state->unk_4A0.x-moby->position.x,state->unk_4A0.y-moby->position.y);
    angle_approach(yaw,(f32 *)b->rate,0,angle,
        state->unk_1A4*0.2f,state->unk_1A8*0.2f,state->unk_1AC*0.2f);
    if(vec_distance_xy_us(&moby->position,target)<2.0f) {
        order_pick_wander_point(a,b,moby,state,value,cfg);
    }
    if(timer_tick_us(&b->timer_68)) {
        a->class_byte=1;
        b->timer_68=rand_int_us(300,530);
    }
    if(!cfg->unk_97) vt[9](moby,0,10);
    else vt[8](moby,0,10);
    return 0;
}
/* localdecomp:end func_L01_003354A8 */
