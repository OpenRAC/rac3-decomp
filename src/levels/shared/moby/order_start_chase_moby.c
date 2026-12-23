#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/moby/order_start_chase_moby.h"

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

/* localdecomp:start func_L01_003355B8 */
extern u8 hero[];
extern u8 *moby_array;
extern void actor_pick_waypoint(void *, void *, f32);

/* As `order_start_chase_target`, aimed at the record cfg +0x60 names (0x100-byte records at
 * `moby_array`) or, with none (-1), at the hero's moby. Each arm copies its target's
 * position itself: retail has the copy once, merged from the two arms' tails. */
s32 order_start_chase_moby(u8 *controller, u8 *vars, u8 *actor, u8 *d, s32 orders_moby, u8 *cfg)
{
    u8 *target;
    s32 moby_index = *(s32 *)(cfg + 0x60);

    if (moby_index != -1) {
        target = moby_array + (moby_index << 8);
        *(u128_t *)(d + 0x4A0) = *(u128_t *)(target + 0x10);
    } else {
        target = *(u8 **)(hero + 0x25C0);
        *(u128_t *)(d + 0x4A0) = *(u128_t *)(target + 0x10);
    }
    *(u8 **)(d + 0x440) = target;
    *(u128_t *)(d + 0x400) = *(u128_t *)(target + 0x10);
    *(u128_t *)(d + 0x3F0) = *(u128_t *)(target + 0x10);
    *(u128_t *)(d + 0x410) = *(u128_t *)(target + 0x10);
    actor_pick_waypoint(actor, d, 12.0f);
    *(u128_t *)(vars + 0x80) = *(u128_t *)(actor + 0x10);
    *(u128_t *)(d + 0x4A0) = *(u128_t *)(target + 0x10);
    return 0;
}
/* localdecomp:end func_L01_003355B8 */

/* localdecomp:start func_L01_00335670 */
/* Per-frame update of a move order: follows the orders' path until its end and then starts the
   final leg, or else navigates and steps towards the goal. Then plays the movement animation
   that orders +0x97 selects and returns 0. */
s32 order_update_move(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, u8 *actor_vtable)
{
    extern s32 walker_follow_path_by_index(u8 *, s32);
    extern s32 order_start_move(u8 *, s32, u8 *, u8 *, s32, u8 *);
    extern void nav_goal_update(u8 *, void *, s32, s32);
    extern void walker_step_facing_point(u8 *, void *);
    if (*(s32 *)(orders + 0x6C) != -1 && orders[0x99] == 0 && vars[0x5E] == 0) {
        if (walker_follow_path_by_index(actor, *(s32 *)(orders + 0x6C))) {
            order_start_move(controller, (s32)vars, actor, actor_data, orders_moby, orders);
            vars[0x5E] = 1;
        }
    } else if (orders[0x10] != 2 && orders[0x11] != 2) {
        if (*(s32 *)(orders + 0x64) != -1 || *(s32 *)(orders + 0x60) != -1) {
            u8 *position = actor_data + 0x3F0;
            nav_goal_update(actor, position, 0, 0);
            walker_step_facing_point(actor, position);
        }
    }
    if (orders[0x97] == 0) {
        (*(void (**)(u8 *, s32, s32))(actor_vtable + 0x24))(actor, 0, 8);
    } else {
        (*(void (**)(u8 *, s32, s32))(actor_vtable + 0x20))(actor, 0, 8);
    }
    return 0;
}
/* localdecomp:end func_L01_00335670 */

/* localdecomp:start func_L01_003357C8 */
/* Per-frame update of a chase: picks a new waypoint when the goal moved more than 1 unit, the
   actor got within 0.75 of the waypoint or strayed more than 4 from where it was picked, then
   steps towards it and refreshes the goal position. Returns 0. */
s32 order_update_chase(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, u8 *actor_vtable)
{
    extern void actor_try_direct_waypoint(u8 *, u8 *);
    extern f32 vec_distance_xy(void *, void *);
    extern void actor_pick_waypoint(void *, void *, f32);
    extern s32 walker_step_facing_point(u8 *, void *);
    u128_t goal_pos;
    actor_try_direct_waypoint(actor,actor_data);
    goal_pos=*(u128_t *)(*(u8 **)(actor_data+0x440)+0x10);
    if (vec_distance_xy(actor_data+0x410,&goal_pos)>1.0f ||
        vec_distance_xy(actor+0x10,actor_data+0x3f0)<0.75f ||
        vec_distance_xy(actor+0x10,vars+0x80)>4.0f) {
        u8 *t=*(u8 **)(actor_data+0x440);
        *(u128_t *)(actor_data+0x3f0)=*(u128_t *)(t+0x10);
        *(u128_t *)(actor_data+0x410)=*(u128_t *)(t+0x10);
        actor_pick_waypoint(actor,actor_data,12.0f);
        *(u128_t *)(vars+0x80)=*(u128_t *)(actor+0x10);
        *(s32 *)(actor_data+0x430)=0;
    }
    walker_step_facing_point(actor,actor_data+0x3f0);
    *(u128_t *)(actor_data+0x400)=*(u128_t *)(*(u8 **)(actor_data+0x440)+0x10);
    if (orders[0x97]==0) (*(void (**)(u8 *,s32,s32))(actor_vtable+0x24))(actor,0,8);
    else (*(void (**)(u8 *,s32,s32))(actor_vtable+0x20))(actor,0,8);
    return 0;
}
/* localdecomp:end func_L01_003357C8 */

/* localdecomp:start func_L01_00335950 */
extern s32 *map_path_table[];
/* Per-frame update of a patrol along the orders' path. The patrol mode (orders +0x13) decides
   what happens: 2 pauses at each new point, 3 runs back and forth, 4 does both, and other modes
   stop at the end (setting vars +0x5E). Pausing is signalled by setting the controller's +0xBC
   to 1. */
s32 order_update_patrol(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, u8 *actor_vtable) {
    extern s32 walker_follow_path_by_index(u8 *, s32);
    extern void walker_set_path(void *, void *, s32, s32);
    s32 previous_point;
    if (*(s32 *)(orders+0x6c) != -1 && vars[0x5e] == 0) {
        previous_point=*(s16 *)(actor_data+0x258);
        if (walker_follow_path_by_index(actor,*(s32 *)(orders+0x6c))) {
            if (orders[0x13]==3 || orders[0x13]==4) {
                s32 *path=map_path_table[*(s32 *)(orders+0x6c)];
                if (*(s16 *)(actor_data+0x25a)==0) {
                    walker_set_path(actor,path,path[0]-1,0);
                } else {
                    walker_set_path(actor,path,0,0);
                }
            } else {
                vars[0x5e]=1;
                controller[0xbc]=1;
            }
            if (orders[0x13]==4) controller[0xbc]=1;
        } else if (orders[0x13]==2 || orders[0x13]==4) {
            if (*(s16 *)(actor_data+0x258)!=previous_point) controller[0xbc]=1;
        }
    }
    if (orders[0x97]==0) {
        (*(void (**)(u8 *,s32,s32))(actor_vtable+0x24))(actor,0,8);
    } else {
        (*(void (**)(u8 *,s32,s32))(actor_vtable+0x20))(actor,0,8);
    }
    return 0;
}
/* localdecomp:end func_L01_00335950 */

/* localdecomp:start func_L01_00335AD0 */
typedef void (*Callback_00335AD0)(u8 *, s32, s32);
/* Per-frame update of wandering: walks towards the point at data +0x4A0 while turning smoothly
   to face it, picks a new one within 2 units of it, and pauses (controller +0xBC = 1) each time
   the idle timer at vars +0x68 runs out. Returns 0. */
s32 order_update_wander(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, Callback_00335AD0 *actor_vtable) {
    extern void walker_step(u8 *, void *, f32);
    extern f32 fast_atan2(f32, f32);
    extern void angle_approach(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern s32 order_pick_wander_point(u8 *, u8 *, u8 *, u8 *, s32, u8 *);
    extern s32 timer_tick(u8 *);
    extern s32 rand_int(s32, s32);
    f32 *yaw=(f32 *)(actor+0xf8);
    f32 *wander_point=(f32 *)(actor_data+0x4a0);
    f32 angle;
    walker_step(actor,wander_point,*yaw);
    angle=fast_atan2(*(f32 *)(actor_data+0x4a0)-*(f32 *)(actor+0x10),*(f32 *)(actor_data+0x4a4)-*(f32 *)(actor+0x14));
    angle_approach(yaw,(f32 *)(vars+0x74),0,angle,
        *(f32 *)(actor_data+0x1a4)*0.2f,*(f32 *)(actor_data+0x1a8)*0.2f,*(f32 *)(actor_data+0x1ac)*0.2f);
    if(vec_distance_xy(actor+0x10,wander_point)<2.0f) {
        order_pick_wander_point(controller,vars,actor,actor_data,orders_moby,orders);
    }
    if(timer_tick(vars+0x68)) {
        controller[0xbc]=1;
        *(s32 *)(vars+0x68)=rand_int(300,530);
    }
    if(!orders[0x97]) actor_vtable[9](actor,0,8);
    else actor_vtable[8](actor,0,8);
    return 0;
}
/* localdecomp:end func_L01_00335AD0 */

/* localdecomp:start func_L01_00335C58 */
extern u8 *level_cuboids_l01;
extern u8 *moby_array;
extern u8 hero[];
/* Turns the actor to face the orders' cuboid or moby, or the hero when orders +0x8F is set or
   neither is named. Returns 1 while it is more than 2 degrees off (playing the turn animation,
   its length scaled by 5/6), else 0. */
s32 order_turn_to_face(u8 *actor, u8 *actor_data, u8 *orders, u8 *actor_vtable, s32 blend_frames)
{
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    if (!orders[0x8f] && *(s32 *)(orders + 0x64) != -1)
        *(u128_t *)(actor_data + 0x4a0) = *(u128_t *)(level_cuboids_l01 + (*(s32 *)(orders + 0x64) << 7) + 0x30);
    else if (!orders[0x8f] && *(s32 *)(orders + 0x60) != -1)
        *(u128_t *)(actor_data + 0x4a0) = *(u128_t *)(moby_array + (*(s32 *)(orders + 0x60) << 8) + 0x10);
    else
        *(u128_t *)(actor_data + 0x4a0) = *(u128_t *)(*(u8 **)(hero + 0x25c0) + 0x10);
    if (angle_between(*(f32 *)(actor + 0xf8),fast_atan2(*(f32 *)(actor_data + 0x4a0)-*(f32 *)(actor + 0x10),*(f32 *)(actor_data + 0x4a4)-*(f32 *)(actor + 0x14))) > 0.034906585f) {
        if (*(void (**)(u8 *, s32, s32))(actor_vtable + 0x2c))
            (*(void (**)(u8 *, s32, s32))(actor_vtable + 0x2c))(actor,0,(blend_frames*5+2)/6);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00335C58 */

/* localdecomp:start func_L01_00335D60 */
/* Runs a four-step cycle of actor actions (class table +0x5C, +0x60, +0x64, +0x68), moving on
   when the actor reports the action finished (vars +0x5D) or a random timer runs out. The step
   is the controller's +0xBC; returns 0. */
s32 order_update_action_cycle(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, u8 *orders, u8 *actor_vtable) {
    extern s32 timer_tick(u8 *);
    extern s32 rand_int(s32,s32);
    if (controller[0xbc] == 0) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x5c))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x5c))(actor,1,8);
        if (vars[0x5d]) {
            controller[0xbc]=1;
            *(s32 *)(vars+0x60)=rand_int(120,240);
        }
    } else if (controller[0xbc]==1) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x60))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x60))(actor,0,2);
        if ((orders[0x16]!=2 && timer_tick(vars+0x60)) ||
            (((s8 *)vars)[0x5c]!=-1 && timer_tick(vars+0x7c))) controller[0xbc]=2;
    } else if (controller[0xbc]==2) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x64))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x64))(actor,1,2);
        if (vars[0x5d]) {
            controller[0xbc]=3;
            *(s32 *)(vars+0x60)=rand_int(60,150);
        }
    } else if (controller[0xbc]==3) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x68))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x68))(actor,1,2);
        if (timer_tick(vars+0x60) && vars[0x5d]) controller[0xbc]=0;
    }
    return 0;
}
/* localdecomp:end func_L01_00335D60 */

/* localdecomp:start func_L01_00335EC0 */
/* Stores a line number at vars +0x70 and marks it waiting (controller +0x95 = 1); probably a
   voice line. Returns 0 and stores -1 if one is already busy or line is -1, else 1. */
int controller_queue_line(u8 *controller, int line) {
    int *vars = *(int **)(controller + 104);
    if (controller[149] || line == -1) {
        vars[28] = -1;
        return 0;
    }
    vars[28] = line;
    controller[149] = 1;
    return 1;
}
/* localdecomp:end func_L01_00335EC0 */

/* localdecomp:start func_L01_00335EF8 */
/* Whether the moby's pending value (vars +0x70) is set and its busy byte (+0x95) is clear.
   The result is a 64-bit `long`: retail widens the int comparison into it with a plain
   register copy. */
long controller_line_done(u8 *moby)
{
    long pending = 0;

    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0x70) != -1) {
        s32 clear = moby[0x95] == 0;
        pending = clear;
    }
    return pending;
}
/* localdecomp:end func_L01_00335EF8 */

/* localdecomp:start func_L01_00335F28 */
/* Sets the controller's pending order (vars +0x5C); the state it leads to is the order plus 5. */
void controller_set_pending_order(u8 *controller, u8 order) {
    (*(u8 **)(controller + 104))[92] = order;
}
/* localdecomp:end func_L01_00335F28 */

/* localdecomp:start func_L01_00335F38 */
/* Sets the controller's vars +0x5D, which actors use to report that the current action has
   finished (probably). */
void controller_set_action_done(u8 *controller, u8 done) {
    (*(u8 **)(controller + 104))[93] = done;
}
/* localdecomp:end func_L01_00335F38 */

/* localdecomp:start func_L01_00335F48 */
extern u16 *moby_groups[];
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058, 4");
__asm__(".extern D_L01_001E001C, 16");
/* Gives the controller an actor: claims the first unclaimed moby of its class in the group at
   vars +0x48, or spawns one when no group is set, then places it at the controller and sets its
   parent to the controller. Returns the moby, or 0 if the group has none left. */
u8 *controller_spawn_actor(u8 *controller) {
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern u8 *moby_spawn(s32, u8 *);
    extern void moby_anim_cut(u8 *, s32, s32);
    extern void fill_words(void *, s32, s32);
    u8 *actor = 0;
    u8 *actor_data = 0;
    u8 *controller_vars = *(u8 **)(controller + 0x68);
    ActorClassTable *actor_vtable = class_vtable_get(*(s32 *)(controller_vars + 0x40), 4, 0x9C);
    u16 *group_entry;
    s32 found;
    if (*(s32 *)(controller_vars + 0x48) != -1) {
        group_entry = moby_groups[*(s32 *)(controller_vars + 0x48)];
        found = 0;
        while ((*(s32 *)(controller_vars + 0x48) & 0xFF) != 0xFF &&
               *(s32 *)(controller_vars + 0x48) <= moby_group_total && group_entry &&
               ((s16)group_entry[-1] >= 0 || group_entry == moby_groups[*(s32 *)(controller_vars + 0x48)])) {
            actor = moby_array + ((group_entry[0] & 0x7FFF) << 8);
            if (!actor) break;
            actor_data = actor_vtable->fn(actor);
            if (*(s16 *)(actor + 0xAA) == *(s32 *)(controller_vars + 0x40) && !*(s32 *)(actor_data + 0x470)) {
                found = 1;
                break;
            }
            group_entry++;
        }
        if (!found) return 0;
        if (actor) {
            u8 *pclass = *(u8 **)(actor + 0x24);
            *(u16 *)(actor + 0x34) &= 0xFFBC;
            *(u16 *)(actor + 0x34) |= *(u16 *)(pclass + 0x44) & 0x1000;
            *(s32 *)(actor + 0x98) = *(s32 *)(pclass + 0x10);
        }
    } else {
        actor = moby_spawn(*(s32 *)(controller_vars + 0x40), (*(u8 *(**)(void))((u8 *)actor_vtable + 0x98))());
        actor_data = actor_vtable->fn(actor);
    }
    actor[0x30] = controller[0x30];
    *(u16 *)(actor + 0x32) = 0x80;
    actor[0x31] = 1;
    if (*(u16 *)(controller + 0x34) & 0x80) {
        *(u16 *)(actor + 0x34) |= 0x80;
    } else {
        *(u16 *)(actor + 0x34) &= 0xFF7F;
    }
    moby_anim_cut(actor, 0, 0);
    if (controller) {
        *(u8 **)(actor + 0xB8) = controller;
        *(u128_t *)(actor + 0x10) = *(u128_t *)(controller + 0x10);
        *(u128_t *)(actor + 0xF0) = *(u128_t *)(controller + 0xF0);
        *(unsigned long *)(actor + 0x38) = *(unsigned long *)(controller + 0x38);
    }
    if (*(s32 *)(controller_vars + 0x48) == -1) {
        fill_words(actor_data, 0, 0x4D0);
        *(u16 *)(actor + 0x34) |= 0x20;
        *(u8 **)(actor_data + 0) = actor_data + 0x30;
        *(u8 **)(actor_data + 8) = actor_data + 0x70;
        *(u8 **)(actor_data + 0xC) = actor_data + 0xB0;
        *(u8 **)(actor_data + 0x10) = actor_data + 0xD0;
        *(u8 **)(actor_data + 0x1C) = actor_data + 0x190;
    }
    *(s32 *)(actor_data + 0x470) = 1;
    (*(u8 **)(actor + 0x24))[0x46] = 14;
    *(u16 *)(actor + 0x34) &= 0xEFFF;
    return actor;
}
/* localdecomp:end func_L01_00335F48 */

/* localdecomp:start func_L01_003361D8 */
extern ActorClassTable *class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void moby_sounds_stop(u8 *a0, s32 a1);
extern void moby_remove(u8 *a0);
/* Releases an actor from its controller: clears its claimed flag and the controller's actor
   index, hides and silences the moby, and removes it if it was spawned rather than taken from a
   group. */
void controller_release_actor(u8 *actor) {
    u8 *vars = *(u8 **)(*(u8 **)(actor + 184) + 104);
    u8 *actor_data;
    actor_data = class_vtable_get(*(s32 *)(vars + 64), 4, 156)->fn(actor);
    *(s32 *)(actor_data + 1136) = 0;
    *(s32 *)(vars + 80) = -1;
    *(s32 *)(actor + 152) = 0;
    *(u16 *)(actor + 52) = (*(u16 *)(actor + 52) | 0x43) & 0xEFFF;
    moby_sounds_stop(actor, 1);
    if (*(s32 *)(vars + 72) == -1) {
        moby_remove(actor);
    }
}
/* localdecomp:end func_L01_003361D8 */

/* localdecomp:start func_L01_00336270 */
__asm__(".extern D_L01_001DCF08, 4");
extern s32 controller_interface_kind0;
__asm__(".extern D_L01_001DCF18, 4");
extern s32 controller_interface_kind1;

/* Returns one of the class's two interface tables and writes its size in bytes to size_out: kind
   0 gives `controller_interface_kind0` (0x10), kind 1 `controller_interface_kind1` (0x1C); other kinds give 0. */
void *controller_get_interface(s32 class_id, s32 kind, s32 *size_out) {
    switch (kind) {                                 /* irregular */
    case 0:
        *size_out = 0x10;
        return &controller_interface_kind0;
    case 1:
        *size_out = 0x1C;
        return &controller_interface_kind1;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_00336270 */

/* localdecomp:start func_L01_003362B0 */
extern ActorClassTable *class_vtable_get(s32 a0, s32 a1, s32 a2);

extern u8 *moby_array;
extern Fn_335C70 *class_vtable_get_kind0(s32, s32);
extern void moby_remove(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Deals with the loss of the controller's actor: calls the actor class's second table entry on
   it, then either runs crate-class calls when vars +0x30 is set, removes the controller when it
   has no respawn delay, or starts state 4 (the respawn wait). */
void controller_retire(u8 *controller, s32 flag) {
    u8 *vars = *(u8 **)(controller + 104);
    u8 *orders = 0;
    Fn_335C70 *actor_vtable;
    Fn_335C70 *crate_vtable;
    s32 actor_index;

    actor_vtable = ((Fn_335C70 * (*)(s32, s32, s32))class_vtable_get)(*(s32 *)(vars + 64), 4, 156);
    if (*(u8 **)(controller + 184) != 0) {
        orders = *(u8 **)(*(u8 **)(controller + 184) + 104);
    }
    actor_index = *(s32 *)(vars + 80);
    if (actor_index != -1) {
        actor_vtable[1](moby_array + (actor_index << 8));
    }
    if (*(s32 *)(vars + 48) != 0) {
        crate_vtable = class_vtable_get_kind0(6625, 108);
        crate_vtable[0](controller);
        if (flag != 0) {
            crate_vtable[1](controller);
        }
    } else if (orders == 0 || *(s16 *)(orders + 140) == -1) {
        moby_remove(controller);
    } else {
        *(s32 *)(vars + 80) = -1;
        moby_set_state(controller, 4, -1);
    }
}
/* localdecomp:end func_L01_003362B0 */

/* localdecomp:start func_L01_003363B0 */
/* Copies three words of the source moby's pvars into the destination's: +0x6C to +0x40, +0x7C to
   +0x48 and +0x70 to +0x44. */
void controller_copy_actor_settings(u8 *dest, u8 *source) {
    u8 *source_vars = *(u8 **)(source + 104);
    u8 *dest_vars = *(u8 **)(dest + 104);
    *(s32 *)(dest_vars + 64) = *(s32 *)(source_vars + 108);
    *(s32 *)(dest_vars + 72) = *(s32 *)(source_vars + 124);
    *(s32 *)(dest_vars + 68) = *(s32 *)(source_vars + 112);
}
/* localdecomp:end func_L01_003363B0 */

/* localdecomp:start func_L01_003363D8 */
/* Returns 0.75. */
f32 func_L01_003363D8(void) {
    return 0.75f;
}
/* localdecomp:end func_L01_003363D8 */

/* localdecomp:start func_L01_003363E8 */
extern void controller_retire(u8 *m, s32 flag);
/* Retires the controller (`controller_retire`) with the flag clear. */
void controller_retire_unflagged(void *controller) {
    ((void (*)(void *controller, s32 a1))controller_retire)(controller, 0);
}
/* localdecomp:end func_L01_003363E8 */

/* localdecomp:start func_L01_00336408 */
/* Sets byte +0x78 of the moby's pvars. While it is clear, the controller's order in state 17
   skips to its third step. */
void func_L01_00336408(u8 *controller) {
    (*(u8 **)(controller + 104))[120] = 1;
}
/* localdecomp:end func_L01_00336408 */

/* localdecomp:start func_L01_00336418 */
extern u8 *moby_array;
/* Sets up the actor's entry move: a distance limit, a heading (yaw with slight jitter), a second
   angle offset from yaw and a random speed or duration of 4 to 6, plus a random delay of 1 to 6
   in vars +0x6C. */
void controller_set_entry_move(u8 *controller,f32 yaw,f32 offset,f32 distance) {
 extern ActorClassTable *class_vtable_get(s32,s32,s32);
 extern s32 rand_int(s32,s32);
 extern f32 rand_range(f32,f32);
 extern f32 angle_add(f32,f32);
 u8 *vars=*(u8 **)(controller+0x68);
 u8 *actor_data=class_vtable_get(*(s32 *)(vars+0x40),4,156)->fn(moby_array+(*(s32 *)(vars+0x50)<<8));
 *(s32 *)(vars+0x6c)=rand_int(1,6);
 *(f32 *)(actor_data+0x480)=distance;
 *(f32 *)(actor_data+0x484)=angle_add(yaw,rand_range(-0.008726646f,0.008726646f));
 *(f32 *)(actor_data+0x488)=angle_add(yaw,offset);
 *(f32 *)(actor_data+0x48c)=rand_range(4.0f,6.0f);
}
/* localdecomp:end func_L01_00336418 */

/* localdecomp:start func_L01_00336500 */
extern ActorClassTable *class_vtable_get(s32 a0, s32 a1, s32 a2);
extern u8 *moby_array;

/* Sets +0x4B0 of what the vtable call (`class_vtable_get` +0x94) returns for the moby's record
 * (vars +0x50, 0x100-byte records at `moby_array`) to v. */
void func_L01_00336500(u8 *controller, s128 *v)
{
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *actor_data;

    actor_data = class_vtable_get(*(s32 *)(vars + 0x40), 4, 156)->fn(moby_array + (*(s32 *)(vars + 0x50) << 8));
    *(s128 *)(actor_data + 0x4B0) = *v;
}
/* localdecomp:end func_L01_00336500 */

/* localdecomp:start func_L01_00336560 */
extern ActorClassTable *class_vtable_get(s32 a0, s32 a1, s32 a2);
extern u8 *moby_array;

/* Reads it back: func_L01_00336500's +0x4B0 into out. */
void func_L01_00336560(u8 *controller, s128 *out)
{
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *actor_data;

    actor_data = class_vtable_get(*(s32 *)(vars + 0x40), 4, 156)->fn(moby_array + (*(s32 *)(vars + 0x50) << 8));
    *out = *(s128 *)(actor_data + 0x4B0);
}
/* localdecomp:end func_L01_00336560 */

/* localdecomp:start func_L01_003365C0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003365C0;
typedef struct {
    V4_003365C0 pos[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long w70, w78, w80, w88;
} VendorQuadPacket;
typedef struct {
    u8 pad[0x158];
    f32 yaw;
} VendorDrawCamera;
extern VendorDrawCamera game_camera;
extern V4_003365C0 vendor_draw_vertices[];
extern f32 vendor_draw_uvs[][2];
extern u32 vendor_draw_colors[];
extern s32 vendor_draw_face_indices[4][4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DCF38, 4");
extern f32 vendor_draw_texture_scroll;
__asm__(".extern D_L01_001DCF78, 4");
extern f32 vendor_draw_square_phase;
__asm__(".extern D_L01_001DCF7C, 4");
/* Draw callback for the vendor (probably): draws four textured faces of its scaled,
   camera-turned shape with a scrolling texture, using a second color set for vendor type 2, then
   a square that rises and fades in a loop. */
void vendor_draw(u8 *moby)
{
    extern void mat3_from_euler_vu0(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern unsigned long fx_tex0(s32);
    extern void fx_quad_draw(void *, void *, s32);
    VendorQuadPacket packet;
    V4_003365C0 corners[4];
    V4_003365C0 up;
    V4_003365C0 mat[3];
    u8 *vars;
    s32 i, j;
    s32 q0, q1, q2, q3;
    f32 t, far_edge, near_edge, z_near, z_far;
    u32 color;
    u8 *cols;

    vars = *(u8 **)(moby + 0x68);
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = game_camera.yaw;
    mat3_from_euler_vu0(mat, &up);
    vendor_draw_texture_scroll += 0.01f;
    if (1.0f < vendor_draw_texture_scroll) vendor_draw_texture_scroll -= 1.0f;
    packet.w70 = 0;
    packet.w80 = 1;
    packet.w88 = 0x4000000044UL;
    packet.w78 = fx_tex0(0x18);
    for (i = 0; i < 4; i++) {
        vec_rotate_by_matrix(&corners[0], &vendor_draw_vertices[vendor_draw_face_indices[i][0]], mat);
        vec_rotate_by_matrix(&corners[1], &vendor_draw_vertices[vendor_draw_face_indices[i][1]], mat);
        cols = (u8 *)vendor_draw_colors;
        vec_rotate_by_matrix(&corners[2], &vendor_draw_vertices[vendor_draw_face_indices[i][2]], mat);
        vec_rotate_by_matrix(&corners[3], &vendor_draw_vertices[vendor_draw_face_indices[i][3]], mat);
        for (j = 0; j < 4; j++) {
            vec_scale(&corners[j], &corners[j], 0.5f);
        }
        packet.pos[0].x = *(f32 *)(moby + 0x10) + corners[0].x * *(f32 *)(vars + 0x90);
        packet.pos[0].y = *(f32 *)(moby + 0x14) + corners[0].y * *(f32 *)(vars + 0x90);
        packet.pos[0].z = ((*(f32 *)(moby + 0x18) + corners[0].z) - 1.0f) + 1.45f;
        packet.pos[1].x = *(f32 *)(moby + 0x10) + corners[1].x * *(f32 *)(vars + 0x90);
        packet.pos[1].y = *(f32 *)(moby + 0x14) + corners[1].y * *(f32 *)(vars + 0x90);
        packet.pos[1].z = ((*(f32 *)(moby + 0x18) + corners[1].z) - 1.0f) + 1.45f;
        packet.pos[2].x = *(f32 *)(moby + 0x10) + corners[2].x * *(f32 *)(vars + 0x90);
        packet.pos[2].y = *(f32 *)(moby + 0x14) + corners[2].y * *(f32 *)(vars + 0x90);
        packet.pos[2].z = ((*(f32 *)(moby + 0x18) + corners[2].z) - 1.0f) + 1.45f;
        packet.pos[3].x = *(f32 *)(moby + 0x10) + corners[3].x * *(f32 *)(vars + 0x90);
        packet.pos[3].y = *(f32 *)(moby + 0x14) + corners[3].y * *(f32 *)(vars + 0x90);
        packet.pos[3].z = ((*(f32 *)(moby + 0x18) + corners[3].z) - 1.0f) + 1.45f;
        q0 = vendor_draw_face_indices[i][0];
        q1 = vendor_draw_face_indices[i][1];
        q2 = vendor_draw_face_indices[i][2];
        q3 = vendor_draw_face_indices[i][3];
        { s32 k = q0 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q0 * 4; packet.color[0] = *(u32 *)(k + (s32)cols); }
        { s32 k = q1 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q1 * 4; packet.color[1] = *(u32 *)(k + (s32)cols); }
        { s32 k = q2 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q2 * 4; packet.color[2] = *(u32 *)(k + (s32)cols); }
        { s32 k = q3 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q3 * 4; packet.color[3] = *(u32 *)(k + (s32)cols); }
        packet.uv[0][0] = vendor_draw_uvs[q0][0];
        packet.uv[0][1] = vendor_draw_uvs[q0][1] + vendor_draw_texture_scroll;
        packet.uv[1][0] = vendor_draw_uvs[q1][0];
        packet.uv[1][1] = vendor_draw_uvs[q1][1] + vendor_draw_texture_scroll;
        packet.uv[2][0] = vendor_draw_uvs[q2][0];
        packet.uv[2][1] = vendor_draw_uvs[q2][1] + vendor_draw_texture_scroll;
        packet.uv[3][0] = vendor_draw_uvs[q3][0];
        packet.uv[3][1] = vendor_draw_uvs[q3][1] + vendor_draw_texture_scroll;
        fx_quad_draw(&packet, 0, 1);
    }
    packet.w78 = fx_tex0(0x1B);
    vendor_draw_square_phase += 0.01f;
    if (1.0f < vendor_draw_square_phase) vendor_draw_square_phase = 0.0f;
    t = vendor_draw_square_phase;
    far_edge = t * 1.2f;
    near_edge = -t * 1.2f;
    z_near = t * 1.4f + 1.1f;
    z_far = z_near - 0.2f;
    {
        V4_003365C0 quad_corners[4] = {
            { near_edge * *(f32 *)(vars + 0x90), near_edge * *(f32 *)(vars + 0x90), z_near },
            { far_edge * *(f32 *)(vars + 0x90), near_edge * *(f32 *)(vars + 0x90), z_far },
            { near_edge * *(f32 *)(vars + 0x90), far_edge * *(f32 *)(vars + 0x90), z_near },
            { far_edge * *(f32 *)(vars + 0x90), far_edge * *(f32 *)(vars + 0x90), z_far },
        };
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = game_camera.yaw;
        mat3_from_euler_vu0(mat, &up);
        vec_rotate_by_matrix(&corners[0], &quad_corners[0], mat);
        vec_rotate_by_matrix(&corners[1], &quad_corners[1], mat);
        vec_rotate_by_matrix(&corners[2], &quad_corners[2], mat);
        vec_rotate_by_matrix(&corners[3], &quad_corners[3], mat);
        { s32 k; for (k = 0; k < 4; k++) {
            vec_scale(&corners[k], &corners[k], 0.5f);
        } }
        color = ((s32)((1.0f - vendor_draw_square_phase) * 128.0f) << 24) | 0x808080;
        packet.pos[0].x = *(f32 *)(moby + 0x10) + corners[0].x;
        packet.pos[0].y = *(f32 *)(moby + 0x14) + corners[0].y;
        packet.pos[0].z = ((*(f32 *)(moby + 0x18) + corners[0].z) - 1.0f) + 1.45f;
        packet.pos[1].x = *(f32 *)(moby + 0x10) + corners[1].x;
        packet.pos[1].y = *(f32 *)(moby + 0x14) + corners[1].y;
        packet.pos[1].z = ((*(f32 *)(moby + 0x18) + corners[1].z) - 1.0f) + 1.45f;
        packet.pos[2].x = *(f32 *)(moby + 0x10) + corners[2].x;
        packet.pos[2].y = *(f32 *)(moby + 0x14) + corners[2].y;
        packet.pos[2].z = ((*(f32 *)(moby + 0x18) + corners[2].z) - 1.0f) + 1.45f;
        packet.pos[3].x = *(f32 *)(moby + 0x10) + corners[3].x;
        packet.pos[3].y = *(f32 *)(moby + 0x14) + corners[3].y;
        packet.pos[3].z = ((*(f32 *)(moby + 0x18) + corners[3].z) - 1.0f) + 1.45f;
        packet.color[0] = color;
        packet.color[1] = color;
        packet.color[2] = color;
        packet.color[3] = color;
        packet.uv[0][0] = 0.0f;
        packet.uv[0][1] = 0.0f;
        packet.uv[1][0] = 1.0f;
        packet.uv[1][1] = 0.0f;
        packet.uv[2][0] = 0.0f;
        packet.uv[2][1] = 1.0f;
        packet.uv[3][0] = 1.0f;
        packet.uv[3][1] = 1.0f;
        fx_quad_draw(&packet, 0, 1);
    }
}
/* localdecomp:end func_L01_003365C0 */

/* localdecomp:start func_L01_00336D90 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00336D90;
typedef struct {
    u8 p0[0x80];
    f32 f80, f84, f88;
    u8 p8C[0xC];
    f32 f98;
    u8 p9C[0x2528];
    s32 w25C4;
    u8 p25C8[4];
    s32 w25CC;
    u8 p25D0[0x14];
    u8 b25E4;
    u8 p25E5[0x2A7];
    s16 h288C;
} VendorHeroView;
typedef struct {
    s32 w0, w4, w8;
    u8 *child;
} VendorVars;
extern VendorHeroView hero_00336D90;
extern f32 hero_position[];
extern s32 D_001D545C_sda;
extern u8 *hero_pad;
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern s32 frame_counter;
extern u16 D_001A8658[];
extern u16 D_001A89B8[];
extern u16 D_001A89A0[];
extern u16 D_001A89AC[];
extern u8 D_00142CB0[];
extern u8 D_00142CB6[];
extern u8 D_00142CB3[];
extern s32 help_state[];
extern u8 vendor_open_requested[];
extern s32 message_slots[];
extern f32 vendor_pulse_phase;
__asm__(".extern D_L01_001DCF88, 4");
extern f32 vendor_joint_angle_a;
__asm__(".extern D_L01_001DCF80, 4");
extern f32 vendor_joint_angle_b;
__asm__(".extern D_L01_001DCF84, 4");
extern s32 game_mode_requested;
__asm__(".extern D_L01_001D6690, 4");
/* Update of the vendor (probably): creates its child moby, opens when the hero is within 16
   units and closes beyond 18, shows the first-visit help messages and the button prompt, and on
   the triangle press enters game mode 5 (the vendor menu). Vars +0x94 is the vendor's type; type
   3 stays hidden below the floor. */
void vendor_update(u8 *moby)
{
    extern s32 colour_lerp(f32, u32, u32);
    extern s32 ring_item_pulse_color(s32, s32, s32, s32);
    extern s32 challenge_mode_active(void);
    extern void moby_remove(u8 *);
    extern u8 *moby_spawn(s32, u8 *);
    extern void vec_set_length(void *, void *, f32);
    extern void joint_layer_hook(void *, s32, void *);
    extern void moby_update_bounds(void *);
    extern f32 vec_distance_xy(void *, void *);
    extern void skin_unlock_earned(void);
    extern void level_vendor_seen_set(s32, s32);
    extern void help_show(s32, s32);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern void vendor_draw(u8 *);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern void moby_set_state(u8 *, s32, s32);
    extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
    extern s32 hero_camera_allowed(void);
    extern s32 game_mode_push(s32, s32, u8 *, s32, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *child;
    VendorVars *vars;
    V4_00336D90 tmp;
    f32 f, f1v, f2v, f4v, dist, dz, ang, ft, fx, fa;
    u8 *q;
    VendorHeroView *gp;
    s32 r, i, a, b, c, x, y, y2, code, d673;
    u32 col;

    vendor_pulse_phase += 0.05f;
    ft = 0.5f;
    if (3.14f < vendor_pulse_phase) vendor_pulse_phase = -3.14f;
    r = colour_lerp(ft, 0x802299DE, 0);
    col = 0x802299DE;
    if (*(s32 *)(pvars + 0x94) == 2) {
        r = 0x101;
        col = 0x8080;
    }
    *(s32 *)(moby + 0x78) = ring_item_pulse_color(((frame_counter & 0x3F) * 5 + 2) / 6, 0x34, r, col);
    if (*(u8 **)(pvars + 0xC) != 0) {
        *(u32 *)(*(u8 **)(pvars + 0xC) + 0x78) = col | 0x80000000;
    }
    switch (moby[0x20]) {
    case 0:
        if (*(s32 *)(pvars + 0x98) != 0 && challenge_mode_active() == 0) {
            moby_remove(moby);
            return;
        }
        moby[0x20] = 1;
        vars = (VendorVars *)pvars;
        *(s32 *)(pvars + 0) = 0;
        *(s32 *)(pvars + 4) = 0;
        vars->child = moby_spawn(0x477, (u8 *)0x80);
        d673 = level_custom_gravity;
        *(u16 *)(vars->child + 0x34) |= 0x12;
        *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x32) = 0x40;
        *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x10) = *(f32 *)(moby + 0x10);
        *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x14) = *(f32 *)(moby + 0x14);
        *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x18) = *(f32 *)(moby + 0x18) + 1.95f;
        *(u16 *)(moby + 0x34) |= 0x10;
        if (d673 != 0) {
            tmp = *(V4_00336D90 *)(moby + 0xE0);
            vec_set_length(&tmp, &tmp, 1.95f);
            /* Add the scaled offset to the parent's position on VU0. */
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(tmp) : "m"(*(V4_00336D90 *)(moby + 0x10)), "m"(tmp) : "vf1", "vf2");
            *(V4_00336D90 *)((*(u8 **)(pvars + 0xC)) + 0x10) = tmp;
            *(V4_00336D90 *)((*(u8 **)(pvars + 0xC)) + 0xF0) = *(V4_00336D90 *)(moby + 0xF0);
        }
        if (*(s32 *)(pvars + 0x94) == 3) {
            *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x18) -= 30.0f;
            *(u16 *)(moby + 0x34) |= 0x80;
        }
        (*(u8 **)(pvars + 0xC))[0x63] = 0x20;
        *(f32 *)(pvars + 0x90) = 0.3f;
        for (i = 0; i < 2; i++) {
            joint_layer_hook(*(u8 **)(pvars + 0xC), i, pvars + 0x10 + i * 0x40);
        }
        moby_update_bounds(*(u8 **)(pvars + 0xC));
        return;
    case 1:
        f1v = *(f32 *)(pvars + 0x90);
        if (0.0f < f1v) *(f32 *)(pvars + 0x90) = f1v - 0.1f;
        *(s32 *)((*(u8 **)(pvars + 0xC)) + 0x98) = 0;
        if (*(f32 *)(pvars + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) |= 1;
        }
        if ((frame_counter & 7) == 0) {
            if (vec_distance_xy(moby + 0x10, hero_position) <= 16.0f) {
                f = *(f32 *)(moby + 0x18);
                if (fabs_asm(f - hero_position[2]) <= 8.0f) {
                    if (!(f + 1.0f < hero_position[2]) || !(vec_distance_xy(moby + 0x10, hero_position) < 0.8f)) {
                        moby[0x20] = 2;
                        *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) &= 0xFFFE;
                        if (*(s32 *)(pvars + 0x94) == 2) skin_unlock_earned();
                        level_vendor_seen_set(D_001D545C_sda, *(s32 *)(pvars + 0x94));
                    }
                }
            }
        }
        if (*(s32 *)(pvars + 0x94) == 3) return;
        draw_callback_add(vendor_draw, moby);
        quat_from_axis_rotation(pvars + 0x20, 2, vendor_joint_angle_a);
        quat_from_axis_rotation(pvars + 0x60, 2, vendor_joint_angle_b);
        vendor_joint_angle_a = angle_add(vendor_joint_angle_a, 0.01f);
        ft = angle_add(vendor_joint_angle_b, -0.02f);
        child = *(u8 **)(pvars + 0xC);
        fa = *(f32 *)(pvars + 0x90);
        q = *(u8 **)(child + 0x24);
        vendor_joint_angle_b = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        moby_update_bounds(*(u8 **)(pvars + 0xC));
        return;
    /* Open: the hero is near. */
    case 2:
        dist = vec_distance_xy(moby + 0x10, hero_position);
        f2v = *(f32 *)(pvars + 0x90);
        dz = fabs_asm(*(f32 *)(moby + 0x18) - hero_position[2]);
        if (f2v < 1.0f) *(f32 *)(pvars + 0x90) = f2v + 0.1f;
        *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) &= 0xFFFE;
        (*(u8 **)(pvars + 0xC))[0x31] = 1;
        if (D_001D545C_sda == 2 && D_001A8658[0] == 0 && challenge_mode_active() != 0) {
            help_show(0x1041, 0xB0);
        } else if (D_001D545C_sda == 0xE && D_001A89B8[0] == 0 && D_00142CB0[0] == 0) {
            help_show(0x13C4, 0xF8);
        } else if (D_001D545C_sda == 0x16 && D_001A89A0[0] == 0 && D_00142CB6[0] == 0) {
            help_show(0x13C2, 0xF6);
        } else if (D_001D545C_sda == 0x13 && D_001A89AC[0] == 0 && D_00142CB3[0] == 0) {
            help_show(0x13C3, 0xF7);
        }
        f = vec_distance_xy(moby + 0x10, hero_position);
        if (f < 1.08f) {
            *(s32 *)((*(u8 **)(pvars + 0xC)) + 0x98) = 0;
        } else {
            *(s32 *)((*(u8 **)(pvars + 0xC)) + 0x98) = *(s32 *)(*(u8 **)((*(u8 **)(pvars + 0xC)) + 0x24) + 0x10);
        }
        if (*(f32 *)(moby + 0x18) + 1.0f < hero_00336D90.f88) {
            if (vec_distance_xy(moby + 0x10, &hero_00336D90.f80) < 0.8f) moby_set_state(moby, 1, -1);
        }
        if ((frame_counter & 7) == 0) {
            if (18.0f < dist || 10.0f < dz) {
                moby[0x20] = 1;
                return;
            }
        }
        if (*(s32 *)(pvars + 0x94) != 3) {
            draw_callback_add(vendor_draw, moby);
            quat_from_axis_rotation(pvars + 0x20, 2, vendor_joint_angle_a);
            quat_from_axis_rotation(pvars + 0x60, 2, vendor_joint_angle_b);
            vendor_joint_angle_a = angle_add(vendor_joint_angle_a, 0.01f);
            ft = angle_add(vendor_joint_angle_b, -0.02f);
            child = *(u8 **)(pvars + 0xC);
            fa = *(f32 *)(pvars + 0x90);
            q = *(u8 **)(child + 0x24);
            vendor_joint_angle_b = ft;
            fa = fa * *(f32 *)(q + 0x24);
            *(f32 *)(child + 0x2C) = fa * 2.0f;
            moby_update_bounds(*(u8 **)(pvars + 0xC));
        }
        a = 1;
        b = 1;
        x = hero_00336D90.w25CC;
        if (x != 0) {
            y = hero_00336D90.w25C4;
            if (y != 3) {
                if (y != 4) {
                    if (x != 1) {
                        a = 0;
                        b = 0;
                    }
                }
            }
        }
        y2 = hero_00336D90.w25C4;
        if (y2 == 0x1C || y2 == 0x31) {
            a = 0;
            b = 0;
        }
        if (hero_00336D90.b25E4 != 0) {
            a = 0;
            b = 0;
        } else if (hero_00336D90.h288C != 0) {
            a = 0;
            b = 0;
        } else if (game_mode_current == 1) {
            a = 0;
            b = 0;
        } else if (game_mode_current == 2) {
            a = 0;
            b = 0;
        } else if (game_mode_requested == 1) {
            a = 0;
            b = 0;
        } else if (game_mode_requested == 2) {
            a = 0;
            b = 0;
        }
        if (4.0f < dist) {
            a = 0;
            b = 0;
        } else if (2.0f < dz) {
            a = 0;
            b = 0;
        }
        gp = &hero_00336D90;
        ang = fast_atan2(*(f32 *)(moby + 0x10) - gp->f80,
                            *(f32 *)(moby + 0x14) - gp->f84);
        ang = angle_between(gp->f98, ang);
        if (1.5707964f < ang) {
            a = 0;
            b = 0;
        }
        if (help_state[0] != 0 || help_state[9] != -1) {
            a = 0;
            b = 0;
        }
        c = 0;
        if (vendor_open_requested[0] != 0) {
            moby[0x20] = 4;
            return;
        }
        if (b != 0) {
            code = 0x856;
            if (*(s32 *)(pvars + 0x94) == 2) code = 0x8BB;
            else if (*(s32 *)(pvars + 0x94) == 4) code = 0x8BC;
            c = message_slot_show(0, 1, code, 1, 0, 0, 0) != 0;
        }
        if (!(*(s32 *)(hero_pad + 0x1A4) & 0x10)) return;
        if (a == 0) return;
        if (c == 0) return;
        moby[0x20] = 4;
        message_slots[0] = 5;
        message_slots[2] = 10;
        return;
    /* The menu was requested: fold away, then push game mode 5. */
    case 4:
        message_slots[0] = 5;
        message_slots[2] = 10;
        f4v = *(f32 *)(pvars + 0x90);
        if (0.0f < f4v) *(f32 *)(pvars + 0x90) = f4v - 0.1f;
        if (*(f32 *)(pvars + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) |= 1;
            if (hero_camera_allowed() == 0) {
                game_mode_push(5, 1, moby, 0, 0);
                moby[0x20] = 3;
            } else {
                game_mode_push(5, 1, 0, 0, 0);
                moby[0x20] = 2;
            }
            return;
        }
        if (*(s32 *)(pvars + 0x94) == 3) return;
        draw_callback_add(vendor_draw, moby);
        quat_from_axis_rotation(pvars + 0x20, 2, vendor_joint_angle_a);
        quat_from_axis_rotation(pvars + 0x60, 2, vendor_joint_angle_b);
        vendor_joint_angle_a = angle_add(vendor_joint_angle_a, 0.01f);
        ft = angle_add(vendor_joint_angle_b, -0.02f);
        child = *(u8 **)(pvars + 0xC);
        fa = *(f32 *)(pvars + 0x90);
        q = *(u8 **)(child + 0x24);
        vendor_joint_angle_b = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        moby_update_bounds(*(u8 **)(pvars + 0xC));
        return;
    case 3:
    default:
        return;
    }
}
/* localdecomp:end func_L01_00336D90 */

/* localdecomp:start func_L01_00337880 */
typedef struct {
    u8 pad0[0x234]; s32 flag234; u8 pad238[0x25C0 - 0x238]; u8 *moby;
} Hero_00337880;
typedef struct {
    s16 selectors[4];
    u32 colors[4][4];
    f32 rate;
    s128 *vertices;
    s16 (*indices)[8];
    f32 (*uv)[2];
    s16 count;
    u8 pad5A[2];
    f32 uv_rate;
} WrenchTrailStyle;
typedef struct { u8 bytes[0xF0]; } WrenchTrailWeaponEntry;
extern Hero_00337880 hero_00337880;
extern u8 item_weapon_rows[];
extern WrenchTrailWeaponEntry weapon_table_l01[];
extern WrenchTrailStyle wrench_trail_styles[];
__asm__(".extern D_L01_001DCF94, 4");
extern s32 wrench_trail_texture;
__asm__(".extern D_L01_001DCF98, 4");
extern s32 wrench_trail_blend;
__asm__(".extern D_L01_001DCF9C, 4");
extern s32 wrench_trail_tint;
__asm__(".extern D_L01_001DCF90, 4");
extern f32 wrench_trail_uv_scale;
extern s32 frame_counter;
extern s32 wrench_trail_last_frame;
typedef struct {
    s128 pos[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long w70, w78, w80, w88;
} WrenchTrailPacket;
/* Draws the wrench swing's trail while the pvars' trail age (+0x70) is non-zero: picks the
   colored segments and texture by swing animation and wrench row, ages the trail, fades it and
   submits one quad per segment. */
void wrench_trail_draw(u8 *moby) {
    extern unsigned long fx_tex0(s32);
    extern void vec_scale(void *, void *, f32);
    extern void fx_quad_draw(void *, void *, s32);
    WrenchTrailPacket packet;
    u8 *vars;
    WrenchTrailStyle *trail;
    s32 seg0, seg1, seg2, seg3;
    s32 texture, blend, tint, state, kind, group;
    s32 now, elapsed, i, j, vertex, alpha;
    f32 alpha_scale, scale, age;
    f32 *uv;
    f32 k, scroll;

    vars = *(u8 **)(moby + 0x68);
    if (vars == 0) return;
    if (*(f32 *)(vars + 0x70) == 0.0f) return;
    if (*(f32 *)(vars + 0x70) == 1.0f) {
        if (hero_00337880.moby[0x42] != hero_00337880.moby[0x43] || hero_00337880.moby[0x42] == 0xFF) {
            *(f32 *)(vars + 0x70) = 0.0f;
            return;
        }
    }
    texture = wrench_trail_texture;
    tint = wrench_trail_tint;
    kind = (weapon_table_l01 + item_weapon_rows[9])->bytes[1];
    if (kind == 1) texture = 0x31;
    else if (kind == 2) goto texture39;
    else if (kind == 3) { texture39: texture = 0x39; }
    else if (kind == 4) goto texture41;
    else if (kind == 5) goto texture41;
    else if (kind == 6) { texture41: texture = 0x41; }
    else if (kind == 7 || hero_00337880.flag234 != 0) texture = 0x38;
    blend = wrench_trail_blend;
    scale = 1.0f;
    alpha_scale = 1.0f;
    if (!((u32)(hero_00337880.moby[0x42] - 0x17) < 3 || hero_00337880.moby[0x42] == 0x28)) {
        state = *(s16 *)(vars + 0x78);
    } else {
        state = hero_00337880.moby[0x42];
    }
    if (state == 0x17) {
        *(s16 *)(vars + 0x78) = state;
        group = 0;
    } else if (state == 0x18) {
        *(s16 *)(vars + 0x78) = state;
        group = 1;
    } else if (state == 0x19) {
        *(s16 *)(vars + 0x78) = state;
        group = 2;
    } else {
        *(s16 *)(vars + 0x78) = 0x28;
        group = 3;
        if ((weapon_table_l01 + item_weapon_rows[9])->bytes[1] >= 7 || hero_00337880.flag234 != 0) {
            texture = 0xA;
        } else {
            texture = 0xC;
        }
        alpha_scale = 0.7f;
        scale = 1.25f;
        tint = 0x408080;
        blend = 2;
    }
    trail = &wrench_trail_styles[group];
    seg0 = trail->selectors[0];
    seg1 = trail->selectors[1];
    seg2 = trail->selectors[2];
    seg3 = trail->selectors[3];
    if (*(f32 *)(vars + 0x70) == 1.0f) {
        *(s128 *)(vars + 0x00) = *(s128 *)(hero_00337880.moby + 0xC0);
        *(s128 *)(vars + 0x10) = *(s128 *)(hero_00337880.moby + 0xD0);
        *(s128 *)(vars + 0x20) = *(s128 *)(hero_00337880.moby + 0xE0);
        wrench_trail_last_frame = frame_counter;
    }
    now = frame_counter;
    elapsed = now - wrench_trail_last_frame;
    if (elapsed <= 0) elapsed = 1;
    age = *(f32 *)(vars + 0x70) + (f32)elapsed * trail->rate;
    *(f32 *)(vars + 0x70) = age;
    wrench_trail_last_frame = now;
    if ((f32)(trail->count * 2) <= age) {
        s32 st2 = hero_00337880.moby[0x42];
        if ((u32)(st2 - 0x17) >= 3 && st2 != 0x28) {
            *(f32 *)(vars + 0x70) = 0.0f;
        }
        return;
    }
    packet.w78 = fx_tex0(texture);
    packet.w80 = 0xFF9000000260L;
    packet.w70 = 5;
    packet.w88 = ((long)blend << 2) | 0x8000000040L;
    *(s128 *)(vars + 0x30) = *(s128 *)(hero_00337880.moby + 0x10);
    for (i = 0; i < trail->count; i++) {
        for (j = 0; j < 4; j++) {
            vertex = ((s16 (*)[4][2])trail->indices)[i][j][0];
            if (i == seg0) {
                packet.colors[j] = trail->colors[0][j];
            } else if (i == seg1) {
                packet.colors[j] = trail->colors[1][j];
            } else if (i == seg2) {
                packet.colors[j] = trail->colors[2][j];
            } else if (i == seg3) {
                packet.colors[j] = trail->colors[3][j];
            } else {
                packet.colors[j] = 0x50808080;
            }
            alpha = (s8)(packet.colors[j] >> 24);
            alpha = alpha * alpha_scale;
            packet.colors[j] = (alpha << 24) | tint;
            vec_scale(&packet.pos[j], &trail->vertices[vertex], scale);
            uv = (f32 *)(((s16 (*)[4][2])trail->indices)[i][j][1] * 8 + (s32)trail->uv);
            k = wrench_trail_uv_scale;
            scroll = 1.0f - *(f32 *)(vars + 0x70) * trail->uv_rate;
            packet.uv[j][0] = (uv[0] - 0.5f) * k + 0.5f;
            packet.uv[j][1] = (uv[1] - 0.5f) * k + 0.5f + scroll;
        }
        fx_quad_draw(&packet, vars, 0);
    }
}
/* localdecomp:end func_L01_00337880 */

/* localdecomp:start func_L01_00337E10 */
/* The wrench object's animation: sequence 11 while the hero is in state 0x37, else from
   sequences 11, 19 and 18 back to 1. Both blends go through one helper that skips the call
   when the moby already plays the sequence; the current sequence comes from an int accessor
   narrowed to a byte, which is what leaves retail's `andi` and its copy of the raw value. */
extern u8 hero[];
extern void moby_anim_blend(u8 *, s32, s32, s32);

static inline s32 seq_00337E10(u8 *moby)
{
    return moby[0x43];
}

static inline void blend_00337E10(u8 *moby, s32 seq, s32 start, s32 frames)
{
    if (moby[0x43] != seq) {
        moby_anim_blend(moby, seq, start, frames);
    }
}

void wrench_update_animation(u8 *moby)
{
    if (*(s32 *)(hero + 0x25C4) == 0x37) {
        blend_00337E10(moby, 11, 0, 6);
    } else {
        u8 seq = seq_00337E10(moby);

        if (seq == 11 || seq == 19 || seq == 18) {
            blend_00337E10(moby, 1, 0, 14);
        }
    }
}
/* localdecomp:end func_L01_00337E10 */

/* localdecomp:start func_L01_00337EA8 */
extern void *coll_hit_moby[];
extern u8 *moby_damage_record(void *);
/* Returns 1 when the damage record of the moby the last line test hit has byte +9 equal to 1,
   else 0. It picks the wrench's second hit sound. */
s32 wrench_hit_sound(void) {
    s32 sound = 0;
    u8 *record = 0;
    if (coll_hit_moby[0] != 0) {
        record = moby_damage_record(coll_hit_moby[0]);
    }
    if (record != 0) {
        sound = record[9] == 1;
    }
    return sound;
}
/* localdecomp:end func_L01_00337EA8 */

/* localdecomp:start func_L01_00337EF8 */
extern u8 *moby_damage_record(void *);
extern void *coll_hit_moby[];

/* Returns 1 when the moby the last line test hit has a damage record with flag 2 set (+0x1E),
   else 0. */
s32 wrench_hit_blocked(void) {
    HitDamageRecord *record = ((HitDamageRecord * (*)(s32))moby_damage_record)(((s32 *)&coll_hit_moby)[0]);
    if (record != 0 && (record->flags & 2)) return 1;
    return 0;
}
/* localdecomp:end func_L01_00337EF8 */

/* localdecomp:start func_L01_00337F38 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_337F38;

extern u8 hero[];
extern s32 explosion_spawn(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(Vec_337F38 *out, f32 length, f32 yaw, f32 pitch);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, Vec_337F38 *velocity,
                             f32 size, f32 start_size, f32 unk, s32 delay);

/* wrench_spark_burst: a burst of count flashes at position (wrench_sparks adds it in the jump
 * attack); with Giant Clank in a wrench attack state, an explosion instead. */
void wrench_spark_burst(f32 *position, s32 count)
{
    Vec_337F38 velocity;
    Vec_337F38 at;       /* unread */
    f32 size;
    f32 yaw;
    f32 pitch;
    s32 spin;
    s32 state;
    s32 i;
    u8 *ratchet = hero;

    if (*(s32 *)(ratchet + 0x234) != 0) { /* Giant Clank */
        state = *(s32 *)(ratchet + 0x25C4);
        /* the combo, 0x20, the grind attack, 0x72 and the jump attack: an explosion at S 0.5 */
        if (state == 0x13 || state == 0x20 || state == 0x2A || state == 0x72 || state == 0x14) {
            explosion_spawn(position, 0, 10, 10, 10, 20, 0, 1, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            return;
        }
    }
    for (i = 0; i < count; i++) {
        size = rand_range(0.1f, 2.0f);
        spin = rand_below(2);
        if (spin == 0) {
            spin--;
        }
        yaw = rand_angle();
        pitch = rand_range(0.34906584f, 1.5358897f); /* 20 to 88 degrees up */
        dir_from_angles(&velocity, rand_range(0.05f, 0.1f), yaw, pitch);
        at = *(Vec_337F38 *)position; /* a copy retail makes and never reads */
        position[0] += rand_range_signed(0.0f, 0.15f);
        position[1] += rand_range_signed(0.0f, 0.15f);
        position[2] += rand_range_signed(0.0f, 0.15f);
        particle_spawn_sparkle(position, 25, 0x7F207F7F, 0, spin, &velocity, size * 0.1f, size, 0.003f, 0);
        particle_spawn_sparkle(position, 25, 0x7F7F7F7F, 1, -spin, &velocity, size * 0.07f, size * 0.7f, 0.003f, 0);
    }
}
/* localdecomp:end func_L01_00337F38 */

/* localdecomp:start func_L01_00338230 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; Vec_337F38 pos; } WrenchSparkHit;
extern WrenchSparkHit coll_result;
extern Vec_337F38 coll_hit_point_l01;
extern Vec_337F38 camera_position;
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void func_L01_004660F8(void *, void *);
extern void particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);
/* Sprays 20 sparks from the last line test's hit point, angled back towards the camera, then 10
   small flashes around it, and adds a spark burst when the swing is the jump attack. Purely
   visual. */
void wrench_sparks(u8 *moby)
{
    Vec_337F38 velocity;
    Vec_337F38 position;
    f32 tilt, pitch, yaw;
    s32 i;
    f32 zero;
    f32 zero2;
    f32 spread;
    f32 jitter;
    WrenchSparkHit *hit;

    vec_sub_ab(&velocity, &camera_position, &coll_hit_point_l01);
    tilt = -fast_atan2(vec_length_xy(&velocity), velocity.z);
    fast_atan2(velocity.x, velocity.y);
    for (i = 0; i < 20; i++) {
        zero = 0.0f;
        spread = 3.1415927f;
        pitch = angle_add(rand_range_signed(zero, spread), tilt);
        yaw = angle_add(rand_range_signed(zero, spread), tilt);
        dir_from_angles(&velocity, 0.2f, yaw, pitch);
        vec_scale(&position, &velocity, rand_range(1.0f, 3.0f));
        vec_add_ab(&position, &position, &coll_hit_point_l01);
        func_L01_004660F8(&position, &velocity);
    }
    hit = &coll_result;
    for (i = 0; i < 10; i++) {
        zero2 = 0.0f;
        jitter = 0.1f;
        spread = 3.1415927f;
        position.x = hit->pos.x + rand_range_signed(zero2, jitter);
        position.y = hit->pos.y + rand_range_signed(zero2, jitter);
        position.z = hit->pos.z + rand_range_signed(zero2, jitter);
        pitch = angle_add(rand_range_signed(zero2, spread), tilt);
        yaw = angle_add(rand_range_signed(zero2, spread), tilt);
        dir_from_angles(&velocity, 0.05f, yaw, pitch);
        particle_spawn_trailing_spark(&position, &velocity, 0x4F007FFF, 0x1FFFFFFF, rand_int(8, 17), 1, 20000.0f);
    }
    if (*(s16 *)(*(u8 **)(moby + 0x68) + 0x78) == 40) wrench_spark_burst((f32 *)&coll_hit_point_l01, 10);
}
/* localdecomp:end func_L01_00338230 */

/* localdecomp:start func_L01_003384B0 */
extern u8 wrench_pickup_long_range[];
extern u8 *moby_list_head;
typedef struct { u8 pad[0x25C0]; void *body_moby; } Hero_003384B0;
extern Hero_003384B0 hero_003384B0;
__asm__(".extern D_001A4BE0_003384B0,16");
/* Sweeps the moby list for things within 2.7 units of the wrench (10 with `wrench_pickup_long_range` set): class
   category 19 mobys are sent to the hero and other pickups are collected, stopping at the first
   one taken. */
void func_L01_003384B0(u8 *wrench) {
    extern f32 vec_distance(void *,void *);
    extern s32 bolt_coin_start_collect(void *,void *,s32,f32,f32);
    extern s32 moby_is_class_cdb(void *);
    extern s32 func_L01_0030F4E8(void *);
    u8 *moby;
    f32 range=2.7f;
    if (wrench_pickup_long_range[0]) range=10.0f;
    moby=moby_list_head;
    if (moby) do {
        s32 taken;
        s32 state=moby[0x20];
        if (state==254) break;
        if (state==253) break;
        if (moby && *(u8 **)(moby+0x24) && (*(u8 **)(moby+0x24))[0x46]==19) {
            if (vec_distance(moby+0x10,wrench+0x10)<range) {
                taken=bolt_coin_start_collect(moby,hero_003384B0.body_moby,0,rand_range(-30.0f,30.0f)*0.017453292f,0.0f);
            } else goto next;
        } else {
            if (!moby_is_class_cdb(moby)) goto next;
            if (vec_distance(moby+0x10,wrench+0x10)<range) taken=func_L01_0030F4E8(moby);
            else goto next;
        }
        if (taken) break;
    next:
        moby=*(u8 **)(moby+0x28);
    } while (moby);
}
/* localdecomp:end func_L01_003384B0 */

/* localdecomp:start func_L01_00338628 */
extern u8 hero[];
extern f32 fast_atan2(f32 y, f32 x);
extern f32 angle_between(f32 a, f32 b);
extern f32 vec_length(void *v);
extern void vec_set_length(void *out, void *in, f32 s);

/* wrench_line_shorten: shortens a line from the hero by its angle off his facing (hero yaw at
 * `hero` + 0x98): full length at 0, down to 70% at 105 degrees and beyond. */
void wrench_line_shorten(f32 *line)
{
    f32 shorten_at = 1.8325957f; /* 105 degrees */
    f32 out_yaw;
    f32 off;

    out_yaw = fast_atan2(line[0], line[1]);
    off = angle_between(*(f32 *)(hero + 0x98), out_yaw);
    if (shorten_at < off) {
        off = shorten_at;
    }
    /* 0.3: the most it shortens by */
    vec_set_length(line, line, vec_length(line) * ((shorten_at - off) / shorten_at * 0.3f + 0.7f));
}
/* localdecomp:end func_L01_00338628 */
