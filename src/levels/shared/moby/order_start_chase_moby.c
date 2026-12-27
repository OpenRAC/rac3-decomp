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
#include "pvars/shared_effects.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_enemies_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_moby_records.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/moby_types.h"
#include "structs/cuboid.h"
#include "structs/sound.h"
#include "structs/enemy.h"

typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} OrderStartChaseMobyHitDamageRecord;

/* localdecomp:start func_L01_003355B8 */
extern struct Hero hero;
extern u8 *moby_array;
extern void actor_pick_waypoint(void *, void *, f32);


/* As `order_start_chase_target`, aimed at the record cfg +0x60 names (0x100-byte records at
 * `moby_array`) or, with none (-1), at the hero's moby. Each arm copies its target's
 * position itself: retail has the copy once, merged from the two arms' tails. */
s32 order_start_chase_moby(u8 *controller, struct OrderVars *vars, struct Moby *actor, struct OrderActorData *d, s32 orders_moby, struct OrderOrders *cfg)
{
    struct Moby *target;
    s32 moby_index = cfg->moby_index;

    if (moby_index != -1) {
        target = moby_array + (moby_index << 8);
        d->unk_4A0 = target->position;
    } else {
        target = hero.body_moby;
        d->unk_4A0 = target->position;
    }
    d->target = target;
    d->unk_400 = target->position;
    d->goal = target->position;
    d->unk_410 = target->position;
    actor_pick_waypoint(actor, d, 12.0f);
    vars->position = actor->position;
    d->unk_4A0 = target->position;
    return 0;
}
/* localdecomp:end func_L01_003355B8 */

/* localdecomp:start func_L01_00335670 */
/* Per-frame update of a move order: follows the orders' path until its end and then starts the
   final leg, or else navigates and steps towards the goal. Then plays the movement animation
   that orders +0x97 selects and returns 0. */
s32 order_update_move(u8 *controller, struct OrderVars *vars, struct OrderActor *actor, struct OrderActorData *actor_data, s32 orders_moby, struct OrderOrders *orders, struct OrderActorVtable *actor_vtable)
{
    extern s32 walker_follow_path_by_index(void *, s32);
    extern s32 order_start_move(u8 *, s32, struct OrderActor *, struct OrderActorData *, s32, struct OrderOrders *);
    extern void nav_goal_update(struct OrderActor *, void *, s32, s32);
    extern void walker_step_facing_point(void *, void *);
    if (orders->path_index != -1 && orders->unk_99 == 0 && vars->unk_5E == 0) {
        if (walker_follow_path_by_index(actor, orders->path_index)) {
            order_start_move(controller, (s32)vars, actor, actor_data, orders_moby, orders);
            vars->unk_5E = 1;
        }
    } else if (orders->unk_10 != 2 && orders->unk_11 != 2) {
        if (orders->cuboid_index != -1 || orders->moby_index != -1) {
            struct HeroPosition *position = &actor_data->goal;
            nav_goal_update(actor, position, 0, 0);
            walker_step_facing_point(actor, position);
        }
    }
    if (orders->unk_97 == 0) {
        ((*(void (**)(u8 *, s32, s32))&actor_vtable->unk_24))(actor, 0, 8);
    } else {
        ((*(void (**)(u8 *, s32, s32))&actor_vtable->unk_20))(actor, 0, 8);
    }
    return 0;
}
/* localdecomp:end func_L01_00335670 */

/* localdecomp:start func_L01_003357C8 */
/* Per-frame update of a chase: picks a new waypoint when the goal moved more than 1 unit, the
   actor got within 0.75 of the waypoint or strayed more than 4 from where it was picked, then
   steps towards it and refreshes the goal position. Returns 0. */
s32 order_update_chase(u8 *controller, struct OrderVars *vars, u8 *actor, struct OrderActorData *actor_data, s32 orders_moby, struct OrderOrders *orders, struct OrderActorVtable *actor_vtable)
{
    extern void actor_try_direct_waypoint(u8 *, struct OrderActorData *);
    extern f32 vec_distance_xy(void *, void *);
    extern void actor_pick_waypoint(void *, void *, f32);
    extern s32 walker_step_facing_point(void *, void *);
    vu0_q goal_pos;
    actor_try_direct_waypoint(actor,actor_data);
    goal_pos=((OrderActorDataTarget *)actor_data->target)->unk_10;
    if (vec_distance_xy(&actor_data->unk_410,&goal_pos)>1.0f ||
        vec_distance_xy(actor+0x10,&actor_data->goal)<0.75f ||
        vec_distance_xy(actor+0x10,&vars->position)>4.0f) {
        struct Moby *t=actor_data->target;
        *(vu0_q *)&actor_data->goal=*(vu0_q *)&t->position;
        *(vu0_q *)&actor_data->unk_410=*(vu0_q *)&t->position;
        actor_pick_waypoint(actor,actor_data,12.0f);
        *(vu0_q *)&vars->position=*(vu0_q *)&((struct Moby *)actor)->position;
        actor_data->unk_430=0;
    }
    walker_step_facing_point(actor,&actor_data->goal);
    *(vu0_q *)&actor_data->unk_400=((OrderActorDataTarget *)actor_data->target)->unk_10;
    if (orders->unk_97==0) ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_24))(actor,0,8);
    else ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_20))(actor,0,8);
    return 0;
}
/* localdecomp:end func_L01_003357C8 */

/* localdecomp:start func_L01_00335950 */
extern s32 *map_path_table[];
/* Per-frame update of a patrol along the orders' path. The patrol mode (orders +0x13) decides
   what happens: 2 pauses at each new point, 3 runs back and forth, 4 does both, and other modes
   stop at the end (setting vars +0x5E). Pausing is signalled by setting the controller's +0xBC
   to 1. */
s32 order_update_patrol(struct Moby *controller, struct OrderVars *vars, u8 *actor, struct OrderActorData *actor_data, s32 orders_moby, struct OrderOrders *orders, struct OrderActorVtable *actor_vtable) {
    extern s32 walker_follow_path_by_index(void *, s32);
    extern void walker_set_path(void *, void *, s32, s32);
    s32 previous_point;
    if (orders->path_index != -1 && vars->unk_5E == 0) {
        previous_point=actor_data->previous_point;
        if (walker_follow_path_by_index(actor,orders->path_index)) {
            if (orders->unk_13==3 || orders->unk_13==4) {
                s32 *path=map_path_table[orders->path_index];
                if (actor_data->unk_25A==0) {
                    walker_set_path(actor,path,path[0]-1,0);
                } else {
                    walker_set_path(actor,path,0,0);
                }
            } else {
                vars->unk_5E=1;
                controller->class_byte=1;
            }
            if (orders->unk_13==4) controller->class_byte=1;
        } else if (orders->unk_13==2 || orders->unk_13==4) {
            if (actor_data->previous_point!=previous_point) controller->class_byte=1;
        }
    }
    if (orders->unk_97==0) {
        ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_24))(actor,0,8);
    } else {
        ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_20))(actor,0,8);
    }
    return 0;
}
/* localdecomp:end func_L01_00335950 */

/* localdecomp:start func_L01_00335AD0 */
typedef void (*Callback_00335AD0)(u8 *, s32, s32);
/* Per-frame update of wandering: walks towards the point at data +0x4A0 while turning smoothly
   to face it, picks a new one within 2 units of it, and pauses (controller +0xBC = 1) each time
   the idle timer at vars +0x68 runs out. Returns 0. */
s32 order_update_wander(struct Moby *controller, struct OrderVars *vars, struct Moby *actor, struct OrderActorData *actor_data, s32 orders_moby, struct OrderOrders *orders, Callback_00335AD0 *actor_vtable) {
    extern void walker_step(struct Moby *, void *, f32);
    extern f32 fast_atan2(f32, f32);
    extern void angle_approach(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern s32 order_pick_wander_point(struct Moby *, struct OrderVars *, struct Moby *, struct OrderActorData *, s32, struct OrderOrders *);
    extern s32 timer_tick(u8 *);
    extern s32 rand_int(s32, s32);
    f32 *yaw=&actor->rotation.z;
    f32 *wander_point=&actor_data->unk_4A0.x;
    f32 angle;
    walker_step(actor,wander_point,*yaw);
    angle=fast_atan2(actor_data->unk_4A0.x-actor->position.x,actor_data->unk_4A0.y-actor->position.y);
    angle_approach(yaw,(f32 *)vars->rate,0,angle,
        actor_data->unk_1A4*0.2f,actor_data->unk_1A8*0.2f,actor_data->unk_1AC*0.2f);
    if(vec_distance_xy(&actor->position,wander_point)<2.0f) {
        order_pick_wander_point(controller,vars,actor,actor_data,orders_moby,orders);
    }
    if(timer_tick(&vars->timer_68)) {
        controller->class_byte=1;
        vars->timer_68=rand_int(300,530);
    }
    if(!orders->unk_97) actor_vtable[9](actor,0,8);
    else actor_vtable[8](actor,0,8);
    return 0;
}
/* localdecomp:end func_L01_00335AD0 */

/* localdecomp:start func_L01_00335C58 */
extern u8 *level_cuboids_l01;


/* Turns the actor to face the orders' cuboid or moby, or the hero when orders +0x8F is set or
   neither is named. Returns 1 while it is more than 2 degrees off (playing the turn animation,
   its length scaled by 5/6), else 0. */
s32 order_turn_to_face(struct Moby *actor, struct OrderActorData *actor_data, struct OrderOrders *orders, struct OrderActorVtable *actor_vtable, s32 blend_frames)
{
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    if (!orders->unk_8F && orders->cuboid_index != -1)
        *(vu0_q *)&actor_data->unk_4A0 = *(vu0_q *)&((Cuboid *)(level_cuboids_l01 + (orders->cuboid_index << 7)))->position;
    else if (!orders->unk_8F && orders->moby_index != -1)
        *(vu0_q *)&actor_data->unk_4A0 = *(vu0_q *)&((struct Moby *)(moby_array + (orders->moby_index << 8)))->position;
    else
        actor_data->unk_4A0 = hero.body_moby->position;
    if (angle_between(actor->rotation.z,fast_atan2(actor_data->unk_4A0.x-actor->position.x,actor_data->unk_4A0.y-actor->position.y)) > 0.034906585f) {
        if ((*(void (**)(u8 *, s32, s32))&actor_vtable->unk_2C))
            ((*(void (**)(u8 *, s32, s32))&actor_vtable->unk_2C))(actor,0,(blend_frames*5+2)/6);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00335C58 */

/* localdecomp:start func_L01_00335D60 */
/* Runs a four-step cycle of actor actions (class table +0x5C, +0x60, +0x64, +0x68), moving on
   when the actor reports the action finished (vars +0x5D) or a random timer runs out. The step
   is the controller's +0xBC; returns 0. */
s32 order_update_action_cycle(struct Moby *controller, struct OrderVars *vars, u8 *actor, struct OrderActorData *actor_data, struct OrderOrders *orders, struct OrderActorVtable *actor_vtable) {
    extern s32 timer_tick(u8 *);
    extern s32 rand_int(s32,s32);
    if (controller->class_byte == 0) {
        if ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_5C))
            ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_5C))(actor,1,8);
        if (vars->unk_5D) {
            controller->class_byte=1;
            vars->timer_60=rand_int(120,240);
        }
    } else if (controller->class_byte==1) {
        if ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_60))
            ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_60))(actor,0,2);
        if ((orders->unk_16!=2 && timer_tick(&vars->timer_60)) ||
            ((s8)vars->unk_5C!=-1 && timer_tick(&vars->timer_7C))) controller->class_byte=2;
    } else if (controller->class_byte==2) {
        if ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_64))
            ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_64))(actor,1,2);
        if (vars->unk_5D) {
            controller->class_byte=3;
            vars->timer_60=rand_int(60,150);
        }
    } else if (controller->class_byte==3) {
        if ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_68))
            ((*(void (**)(u8 *,s32,s32))&actor_vtable->unk_68))(actor,1,2);
        if (timer_tick(&vars->timer_60) && vars->unk_5D) controller->class_byte=0;
    }
    return 0;
}
/* localdecomp:end func_L01_00335D60 */

/* localdecomp:start func_L01_00335EC0 */
/* Stores a line number at vars +0x70 and marks it waiting (controller +0x95 = 1); probably a
   voice line. Returns 0 and stores -1 if one is already busy or line is -1, else 1. */
int controller_queue_line(struct Moby *controller, int line) {
    struct ControllerQueueLineVars *vars = controller->pvar;
    if (controller->behavior || line == -1) {
        vars->line = -1;
        return 0;
    }
    vars->line = line;
    controller->behavior = 1;
    return 1;
}
/* localdecomp:end func_L01_00335EC0 */

/* localdecomp:start func_L01_00335EF8 */
/*
 * Whether the moby's pending value (vars +0x70) is set and its busy byte is clear. The result is a
 * 64-bit `long`: retail widens the int comparison into it with a plain register copy.
 */
long controller_line_done(struct Moby *moby)
{
    long pending = 0;

    if (((struct ControllerLineDoneVars *)moby->pvar)->unk_70 != -1) {
        s32 clear = moby->behavior == 0;
        pending = clear;
    }
    return pending;
}
/* localdecomp:end func_L01_00335EF8 */

/* localdecomp:start func_L01_00335F28 */
/* Sets the controller's pending order (vars +0x5C); the state it leads to is the order plus 5. */
void controller_set_pending_order(struct Moby *controller, u8 order) {
    (((u8 *)controller->pvar))[92] = order;
}
/* localdecomp:end func_L01_00335F28 */

/* localdecomp:start func_L01_00335F38 */
/* Sets the controller's vars +0x5D, which actors use to report that the current action has
   finished (probably). */
void controller_set_action_done(struct Moby *controller, u8 done) {
    (((u8 *)controller->pvar))[93] = done;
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
struct Moby *controller_spawn_actor(struct Moby *controller) {
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern u8 *moby_spawn(s32, u8 *);
    extern void moby_anim_cut(struct Moby *, s32, s32);
    extern void fill_words(void *, s32, s32);
    struct Moby *actor = 0;
    struct ControllerSpawnActorActorData *actor_data = 0;
    struct ControllerSpawnActorVars *controller_vars = controller->pvar;
    ActorClassTable *actor_vtable = class_vtable_get(controller_vars->class_id, 4, 0x9C);
    u16 *group_entry;
    s32 found;
    if (controller_vars->moby_group_index != -1) {
        group_entry = moby_groups[controller_vars->moby_group_index];
        found = 0;
        while ((controller_vars->moby_group_index & 0xFF) != 0xFF &&
               controller_vars->moby_group_index <= moby_group_total && group_entry &&
               ((s16)group_entry[-1] >= 0 || group_entry == moby_groups[controller_vars->moby_group_index])) {
            actor = moby_array + ((group_entry[0] & 0x7FFF) << 8);
            if (!actor) break;
            actor_data = actor_vtable->fn(actor);
            if (actor->oclass == controller_vars->class_id && !actor_data->unk_470) {
                found = 1;
                break;
            }
            group_entry++;
        }
        if (!found) return 0;
        if (actor) {
            struct MobyClass *pclass = actor->pclass;
            actor->mode_flags &= 0xFFBC;
            actor->mode_flags |= pclass->mode_flags & 0x1000;
            actor->collision = pclass->collision;
        }
    } else {
        actor = moby_spawn(controller_vars->class_id, (*(u8 *(**)(void))((u8 *)actor_vtable + 0x98))());
        actor_data = actor_vtable->fn(actor);
    }
    actor->update_dist = controller->update_dist;
    actor->draw_dist = 0x80;
    actor->in_view = 1;
    if (controller->mode_flags & 0x80) {
        actor->mode_flags |= 0x80;
    } else {
        actor->mode_flags &= 0xFF7F;
    }
    moby_anim_cut(actor, 0, 0);
    if (controller) {
        actor->parent = controller;
        actor->position = controller->position;
        actor->rotation = controller->rotation;
        actor->light = controller->light;
    }
    if (controller_vars->moby_group_index == -1) {
        fill_words(actor_data, 0, 0x4D0);
        actor->mode_flags |= 0x20;
        actor_data->unk_00 = &actor_data->unk_20[16];
        actor_data->unk_08 = &actor_data->unk_20[80];
        actor_data->unk_0C = &actor_data->unk_20[144];
        actor_data->unk_10 = &actor_data->unk_20[176];
        actor_data->unk_1C = &actor_data->unk_20[368];
    }
    actor_data->unk_470 = 1;
    actor->pclass->kind = 14;
    actor->mode_flags &= 0xEFFF;
    return actor;
}
/* localdecomp:end func_L01_00335F48 */

/* localdecomp:start func_L01_003361D8 */
extern ActorClassTable *class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void moby_sounds_stop(struct Moby *a0, s32 a1);
extern void moby_remove(struct Moby *a0);
/* Releases an actor from its controller: clears its claimed flag and the controller's actor
   index, hides and silences the moby, and removes it if it was spawned rather than taken from a
   group. */
void controller_release_actor(struct Moby *actor) {
    struct ControllerReleaseActorRecord *vars = actor->parent->pvar;
    struct ControllerSpawnActorActorData *actor_data;
    actor_data = (struct ControllerSpawnActorActorData *)class_vtable_get(vars->class_id, 4, 156)->fn(actor);
    actor_data->unk_470 = 0;
    vars->unk_50 = -1;
    actor->collision = 0;
    actor->mode_flags = (actor->mode_flags | 0x43) & 0xEFFF;
    moby_sounds_stop(actor, 1);
    if (vars->unk_48 == -1) {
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

extern Fn_335C70 *class_vtable_get_kind0(s32, s32);
extern void moby_remove(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Deals with the loss of the controller's actor: calls the actor class's second table entry on
   it, then either runs crate-class calls when vars +0x30 is set, removes the controller when it
   has no respawn delay, or starts state 4 (the respawn wait). */
void controller_retire(struct Moby *controller, s32 flag) {
    struct OrderVars *vars = controller->pvar;
    struct OrderOrders *orders = 0;
    Fn_335C70 *actor_vtable;
    Fn_335C70 *crate_vtable;
    s32 actor_index;

    actor_vtable = ((Fn_335C70 * (*)(s32, s32, s32))class_vtable_get)(vars->class_id, 4, 156);
    if (controller->parent != 0) {
        orders = controller->parent->pvar;
    }
    actor_index = vars->actor_index;
    if (actor_index != -1) {
        actor_vtable[1](moby_array + (actor_index << 8));
    }
    if (vars->unk_30 != 0) {
        crate_vtable = class_vtable_get_kind0(6625, 108);
        crate_vtable[0](controller);
        if (flag != 0) {
            crate_vtable[1](controller);
        }
    } else if (orders == 0 || orders->timer_6C == -1) {
        moby_remove(controller);
    } else {
        vars->actor_index = -1;
        moby_set_state(controller, 4, -1);
    }
}
/* localdecomp:end func_L01_003362B0 */

/* localdecomp:start func_L01_003363B0 */
/* Copies three words of the source moby's pvars into the destination's: +0x6C to +0x40, +0x7C to
   +0x48 and +0x70 to +0x44. */
void controller_copy_actor_settings(struct Moby *dest, struct Moby *source) {
    struct ControllerCopyActorSourceVars *source_vars = source->pvar;
    struct ControllerCopyActorDestVars *dest_vars = dest->pvar;
    dest_vars->unk_40 = source_vars->unk_6C;
    dest_vars->unk_48 = source_vars->unk_7C;
    dest_vars->unk_44 = source_vars->unk_70;
}
/* localdecomp:end func_L01_003363B0 */

/* localdecomp:start func_L01_003363D8 */
/* Returns 0.75. */
f32 chase_moby_class_value_get(void) {
    return 0.75f;
}
/* localdecomp:end func_L01_003363D8 */

/* localdecomp:start func_L01_003363E8 */
extern void controller_retire(struct Moby *m, s32 flag);
/* Retires the controller (`controller_retire`) with the flag clear. */
void controller_retire_unflagged(void *controller) {
    ((void (*)(void *controller, s32 a1))controller_retire)(controller, 0);
}
/* localdecomp:end func_L01_003363E8 */

/* localdecomp:start func_L01_00336408 */
/* Sets byte +0x78 of the moby's pvars. While it is clear, the controller's order in state 17
   skips to its third step. */
void chase_moby_set_byte_78(struct Moby *controller) {
    (*(u8 **)&controller->pvar)[120] = 1;
}
/* localdecomp:end func_L01_00336408 */

/* localdecomp:start func_L01_00336418 */
/* Sets up the actor's entry move: a distance limit, a heading (yaw with slight jitter), a second
   angle offset from yaw and a random speed or duration of 4 to 6, plus a random delay of 1 to 6
   in vars +0x6C. */
void controller_set_entry_move(struct Moby *controller,f32 yaw,f32 offset,f32 distance) {
 extern ActorClassTable *class_vtable_get(s32,s32,s32);
 extern s32 rand_int(s32,s32);
 extern f32 rand_range(f32,f32);
 extern f32 angle_add(f32,f32);
 struct ControllerSetEntryRecord *vars=controller->pvar;
 struct ControllerSetEntryActorData *actor_data=class_vtable_get(vars->class_id,4,156)->fn(moby_array+(vars->moby_index<<8));
 vars->unk_6C=rand_int(1,6);
 actor_data->distance=distance;
 actor_data->unk_484=angle_add(yaw,rand_range(-0.008726646f,0.008726646f));
 actor_data->unk_488=angle_add(yaw,offset);
 actor_data->unk_48C=rand_range(4.0f,6.0f);
}
/* localdecomp:end func_L01_00336418 */

/* localdecomp:start func_L01_00336500 */

typedef struct {
    /* 0x000 */ u8 pad_00[0x4B0];
    /* 0x4B0 */ vu0_q unk_4B0;
} OrderStartChaseMobyActorData;


/* Sets +0x4B0 of what the vtable call (`class_vtable_get` +0x94) returns for the moby's record
 * (vars +0x50, 0x100-byte records at `moby_array`) to v. */
void func_L01_00336500(struct Moby *controller, vu0_q *v)
{
    struct OrderStartChaseMobyVars *vars = controller->pvar;
    OrderStartChaseMobyActorData *actor_data;

    actor_data = class_vtable_get(vars->class_id, 4, 156)->fn(moby_array + (vars->moby_index << 8));
    actor_data->unk_4B0 = *v;
}
/* localdecomp:end func_L01_00336500 */

/* localdecomp:start func_L01_00336560 */

/* Reads it back: func_L01_00336500's +0x4B0 into out. */
void func_L01_00336560(struct Moby *controller, vu0_q *out)
{
    struct OrderStartChaseMobyVars *vars = controller->pvar;
    OrderStartChaseMobyActorData *actor_data;

    actor_data = class_vtable_get(vars->class_id, 4, 156)->fn(moby_array + (vars->moby_index << 8));
    *out = actor_data->unk_4B0;
}
/* localdecomp:end func_L01_00336560 */

/* localdecomp:start func_L01_003365C0 */
typedef struct {
    vu0_v4 pos[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long unk_70, tex0, unk_80, unk_88;
} VendorQuadPacket;
typedef struct {
    u8 pad[0x158];
    f32 yaw;
} VendorDrawCamera;
extern VendorDrawCamera game_camera;
extern vu0_v4 vendor_draw_vertices[];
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
void vendor_draw(struct Moby *moby)
{
    extern void mat3_from_euler_vu0(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern unsigned long fx_tex0(s32);
    extern void fx_quad_draw(void *, void *, s32);
    VendorQuadPacket packet;
    vu0_v4 corners[4];
    vu0_v4 up;
    vu0_v4 mat[3];
    struct VendorVars *vars;
    s32 i, j;
    s32 q0, q1, q2, q3;
    f32 t, far_edge, near_edge, z_near, z_far;
    u32 color;
    u8 *cols;

    vars = moby->pvar;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = game_camera.yaw;
    mat3_from_euler_vu0(mat, &up);
    vendor_draw_texture_scroll += 0.01f;
    if (1.0f < vendor_draw_texture_scroll) vendor_draw_texture_scroll -= 1.0f;
    packet.unk_70 = 0;
    packet.unk_80 = 1;
    packet.unk_88 = 0x4000000044UL;
    packet.tex0 = fx_tex0(0x18);
    for (i = 0; i < 4; i++) {
        vec_rotate_by_matrix(&corners[0], &vendor_draw_vertices[vendor_draw_face_indices[i][0]], mat);
        vec_rotate_by_matrix(&corners[1], &vendor_draw_vertices[vendor_draw_face_indices[i][1]], mat);
        cols = (u8 *)vendor_draw_colors;
        vec_rotate_by_matrix(&corners[2], &vendor_draw_vertices[vendor_draw_face_indices[i][2]], mat);
        vec_rotate_by_matrix(&corners[3], &vendor_draw_vertices[vendor_draw_face_indices[i][3]], mat);
        for (j = 0; j < 4; j++) {
            vec_scale(&corners[j], &corners[j], 0.5f);
        }
        packet.pos[0].x = moby->position.x + corners[0].x * vars->unk_90;
        packet.pos[0].y = moby->position.y + corners[0].y * vars->unk_90;
        packet.pos[0].z = ((moby->position.z + corners[0].z) - 1.0f) + 1.45f;
        packet.pos[1].x = moby->position.x + corners[1].x * vars->unk_90;
        packet.pos[1].y = moby->position.y + corners[1].y * vars->unk_90;
        packet.pos[1].z = ((moby->position.z + corners[1].z) - 1.0f) + 1.45f;
        packet.pos[2].x = moby->position.x + corners[2].x * vars->unk_90;
        packet.pos[2].y = moby->position.y + corners[2].y * vars->unk_90;
        packet.pos[2].z = ((moby->position.z + corners[2].z) - 1.0f) + 1.45f;
        packet.pos[3].x = moby->position.x + corners[3].x * vars->unk_90;
        packet.pos[3].y = moby->position.y + corners[3].y * vars->unk_90;
        packet.pos[3].z = ((moby->position.z + corners[3].z) - 1.0f) + 1.45f;
        q0 = vendor_draw_face_indices[i][0];
        q1 = vendor_draw_face_indices[i][1];
        q2 = vendor_draw_face_indices[i][2];
        q3 = vendor_draw_face_indices[i][3];
        { s32 k = q0 * 4 + 36; if (vars->kind != 2) k = q0 * 4; packet.color[0] = *(u32 *)(k + (s32)cols); }
        { s32 k = q1 * 4 + 36; if (vars->kind != 2) k = q1 * 4; packet.color[1] = *(u32 *)(k + (s32)cols); }
        { s32 k = q2 * 4 + 36; if (vars->kind != 2) k = q2 * 4; packet.color[2] = *(u32 *)(k + (s32)cols); }
        { s32 k = q3 * 4 + 36; if (vars->kind != 2) k = q3 * 4; packet.color[3] = *(u32 *)(k + (s32)cols); }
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
    packet.tex0 = fx_tex0(0x1B);
    vendor_draw_square_phase += 0.01f;
    if (1.0f < vendor_draw_square_phase) vendor_draw_square_phase = 0.0f;
    t = vendor_draw_square_phase;
    far_edge = t * 1.2f;
    near_edge = -t * 1.2f;
    z_near = t * 1.4f + 1.1f;
    z_far = z_near - 0.2f;
    {
        vu0_v4 quad_corners[4] = {
            { near_edge * vars->unk_90, near_edge * vars->unk_90, z_near },
            { far_edge * vars->unk_90, near_edge * vars->unk_90, z_far },
            { near_edge * vars->unk_90, far_edge * vars->unk_90, z_near },
            { far_edge * vars->unk_90, far_edge * vars->unk_90, z_far },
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
        packet.pos[0].x = moby->position.x + corners[0].x;
        packet.pos[0].y = moby->position.y + corners[0].y;
        packet.pos[0].z = ((moby->position.z + corners[0].z) - 1.0f) + 1.45f;
        packet.pos[1].x = moby->position.x + corners[1].x;
        packet.pos[1].y = moby->position.y + corners[1].y;
        packet.pos[1].z = ((moby->position.z + corners[1].z) - 1.0f) + 1.45f;
        packet.pos[2].x = moby->position.x + corners[2].x;
        packet.pos[2].y = moby->position.y + corners[2].y;
        packet.pos[2].z = ((moby->position.z + corners[2].z) - 1.0f) + 1.45f;
        packet.pos[3].x = moby->position.x + corners[3].x;
        packet.pos[3].y = moby->position.y + corners[3].y;
        packet.pos[3].z = ((moby->position.z + corners[3].z) - 1.0f) + 1.45f;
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
extern struct Hero hero_00336D90;
extern f32 hero_position[];
extern s32 D_001D545C_sda;
extern struct Pad *hero_pad;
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
void vendor_update(struct Moby *moby)
{
    extern s32 colour_lerp(f32, u32, u32);
    extern s32 ring_item_pulse_color(s32, s32, s32, s32);
    extern s32 challenge_mode_active(void);
    extern void moby_remove(struct Moby *);
    extern u8 *moby_spawn(s32, u8 *);
    extern void vec_set_length(void *, void *, f32);
    extern void joint_layer_hook(void *, s32, void *);
    extern void moby_update_bounds(void *);
    extern f32 vec_distance_xy(void *, void *);
    extern void skin_unlock_earned(void);
    extern void level_vendor_seen_set(s32, s32);
    extern void help_show(s32, s32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern void vendor_draw(struct Moby *);
    extern void quat_from_axis_rotation(void *, s32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
    extern s32 hero_camera_allowed(void);
    extern s32 game_mode_push(s32, s32, void *, s32, s32);
    struct VendorVars *pvars = moby->pvar;
    struct Moby *child;
    OrderStartChaseMobyVendorVars *vars;
    vu0_v4 tmp;
    f32 f, f1v, f2v, f4v, dist, dz, ang, ft, fx, fa;
    struct MobyClass *q;
    struct Hero *gp;
    s32 r, i, a, b, c, x, y, y2, code, d673;
    u32 col;

    vendor_pulse_phase += 0.05f;
    ft = 0.5f;
    if (3.14f < vendor_pulse_phase) vendor_pulse_phase = -3.14f;
    r = colour_lerp(ft, 0x802299DE, 0);
    col = 0x802299DE;
    if (pvars->kind == 2) {
        r = 0x101;
        col = 0x8080;
    }
    moby->glow_color = ring_item_pulse_color(((frame_counter & 0x3F) * 5 + 2) / 6, 0x34, r, col);
    if ((u8 *)(void *)pvars->child != 0) {
        ((struct Moby *)pvars->child)->glow_color = col | 0x80000000;
    }
    switch (moby->state) {
    case 0:
        if (pvars->unk_98 != 0 && challenge_mode_active() == 0) {
            moby_remove(moby);
            return;
        }
        moby->state = 1;
        vars = (OrderStartChaseMobyVendorVars *)pvars;
        pvars->unk_00 = 0;
        pvars->unk_04 = 0;
        vars->child = moby_spawn(0x477, (u8 *)0x80);
        d673 = level_custom_gravity;
        ((struct Moby *)vars->child)->mode_flags |= 0x12;
        ((struct Moby *)pvars->child)->draw_dist = 0x40;
        ((struct Moby *)pvars->child)->position.x = moby->position.x;
        ((struct Moby *)pvars->child)->position.y = moby->position.y;
        ((struct Moby *)pvars->child)->position.z = moby->position.z + 1.95f;
        moby->mode_flags |= 0x10;
        if (d673 != 0) {
            tmp = *(vu0_v4 *)&moby->matrix[2];
            vec_set_length(&tmp, &tmp, 1.95f);
            /* Add the scaled offset to the parent's position on VU0. */
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(tmp) : "m"(*(vu0_v4 *)&moby->position), "m"(tmp) : "vf1", "vf2");
            ((struct Moby *)pvars->child)->position = tmp;
            ((struct Moby *)pvars->child)->rotation = *(vu0_v4 *)&moby->rotation;
        }
        if (pvars->kind == 3) {
            ((struct Moby *)pvars->child)->position.z -= 30.0f;
            moby->mode_flags |= 0x80;
        }
        ((struct Moby *) pvars->child)->metal_dist = 0x20;
        pvars->unk_90 = 0.3f;
        for (i = 0; i < 2; i++) {
            joint_layer_hook(pvars->child, i, (u8 *)pvars->unk_10 + i * 0x40);
        }
        moby_update_bounds(pvars->child);
        return;
    case 1:
        f1v = pvars->unk_90;
        if (0.0f < f1v) pvars->unk_90 = f1v - 0.1f;
        ((struct Moby *)pvars->child)->collision = 0;
        if (pvars->unk_90 <= 0.0f) {
            ((struct Moby *)pvars->child)->mode_flags |= 1;
        }
        if ((frame_counter & 7) == 0) {
            if (vec_distance_xy(&moby->position, hero_position) <= 16.0f) {
                f = moby->position.z;
                if (fabs_asm(f - hero_position[2]) <= 8.0f) {
                    if (!(f + 1.0f < hero_position[2]) || !(vec_distance_xy(&moby->position, hero_position) < 0.8f)) {
                        moby->state = 2;
                        ((struct Moby *)pvars->child)->mode_flags &= 0xFFFE;
                        if (pvars->kind == 2) skin_unlock_earned();
                        level_vendor_seen_set(D_001D545C_sda, pvars->kind);
                    }
                }
            }
        }
        if (pvars->kind == 3) return;
        draw_callback_add(vendor_draw, moby);
        quat_from_axis_rotation(pvars->unk_20, 2, vendor_joint_angle_a);
        quat_from_axis_rotation(pvars->unk_60, 2, vendor_joint_angle_b);
        vendor_joint_angle_a = angle_add(vendor_joint_angle_a, 0.01f);
        ft = angle_add(vendor_joint_angle_b, -0.02f);
        child = pvars->child;
        fa = pvars->unk_90;
        q = child->pclass;
        vendor_joint_angle_b = ft;
        fa = fa * q->scale;
        child->scale = fa * 2.0f;
        moby_update_bounds(pvars->child);
        return;
    /* Open: the hero is near. */
    case 2:
        dist = vec_distance_xy(&moby->position, hero_position);
        f2v = pvars->unk_90;
        dz = fabs_asm(moby->position.z - hero_position[2]);
        if (f2v < 1.0f) pvars->unk_90 = f2v + 0.1f;
        ((struct Moby *)pvars->child)->mode_flags &= 0xFFFE;
        ((struct Moby *) pvars->child)->in_view = 1;
        if (D_001D545C_sda == 2 && D_001A8658[0] == 0 && challenge_mode_active() != 0) {
            help_show(0x1041, 0xB0);
        } else if (D_001D545C_sda == 0xE && D_001A89B8[0] == 0 && D_00142CB0[0] == 0) {
            help_show(0x13C4, 0xF8);
        } else if (D_001D545C_sda == 0x16 && D_001A89A0[0] == 0 && D_00142CB6[0] == 0) {
            help_show(0x13C2, 0xF6);
        } else if (D_001D545C_sda == 0x13 && D_001A89AC[0] == 0 && D_00142CB3[0] == 0) {
            help_show(0x13C3, 0xF7);
        }
        f = vec_distance_xy(&moby->position, hero_position);
        if (f < 1.08f) {
            ((struct Moby *)pvars->child)->collision = 0;
        } else {
            ((struct Moby *)pvars->child)->collision = ((struct MobyClass *)((struct Moby *)pvars->child)->pclass)->collision;
        }
        if (moby->position.z + 1.0f < hero_00336D90.pos.z) {
            if (vec_distance_xy(&moby->position, &hero_00336D90.pos.x) < 0.8f) moby_set_state(moby, 1, -1);
        }
        if ((frame_counter & 7) == 0) {
            if (18.0f < dist || 10.0f < dz) {
                moby->state = 1;
                return;
            }
        }
        if (pvars->kind != 3) {
            draw_callback_add(vendor_draw, moby);
            quat_from_axis_rotation(pvars->unk_20, 2, vendor_joint_angle_a);
            quat_from_axis_rotation(pvars->unk_60, 2, vendor_joint_angle_b);
            vendor_joint_angle_a = angle_add(vendor_joint_angle_a, 0.01f);
            ft = angle_add(vendor_joint_angle_b, -0.02f);
            child = pvars->child;
            fa = pvars->unk_90;
            q = child->pclass;
            vendor_joint_angle_b = ft;
            fa = fa * q->scale;
            child->scale = fa * 2.0f;
            moby_update_bounds(pvars->child);
        }
        a = 1;
        b = 1;
        x = hero_00336D90.state_type;
        if (x != 0) {
            y = hero_00336D90.state;
            if (y != 3) {
                if (y != 4) {
                    if (x != 1) {
                        a = 0;
                        b = 0;
                    }
                }
            }
        }
        y2 = hero_00336D90.state;
        if (y2 == 0x1C || y2 == 0x31) {
            a = 0;
            b = 0;
        }
        if (hero_00336D90.body_kind != 0) {
            a = 0;
            b = 0;
        } else if (hero_00336D90.guise_timer != 0) {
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
        ang = fast_atan2(moby->position.x - gp->pos.x,
                            moby->position.y - gp->pos.y);
        ang = angle_between(gp->rot.z, ang);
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
            moby->state = 4;
            return;
        }
        if (b != 0) {
            code = 0x856;
            if (pvars->kind == 2) code = 0x8BB;
            else if (pvars->kind == 4) code = 0x8BC;
            c = message_slot_show(0, 1, code, 1, 0, 0, 0) != 0;
        }
        if (!(hero_pad->pressed & 0x10)) return;
        if (a == 0) return;
        if (c == 0) return;
        moby->state = 4;
        message_slots[0] = 5;
        message_slots[2] = 10;
        return;
    /* The menu was requested: fold away, then push game mode 5. */
    case 4:
        message_slots[0] = 5;
        message_slots[2] = 10;
        f4v = pvars->unk_90;
        if (0.0f < f4v) pvars->unk_90 = f4v - 0.1f;
        if (pvars->unk_90 <= 0.0f) {
            ((struct Moby *)pvars->child)->mode_flags |= 1;
            if (hero_camera_allowed() == 0) {
                game_mode_push(5, 1, moby, 0, 0);
                moby->state = 3;
            } else {
                game_mode_push(5, 1, 0, 0, 0);
                moby->state = 2;
            }
            return;
        }
        if (pvars->kind == 3) return;
        draw_callback_add(vendor_draw, moby);
        quat_from_axis_rotation(pvars->unk_20, 2, vendor_joint_angle_a);
        quat_from_axis_rotation(pvars->unk_60, 2, vendor_joint_angle_b);
        vendor_joint_angle_a = angle_add(vendor_joint_angle_a, 0.01f);
        ft = angle_add(vendor_joint_angle_b, -0.02f);
        child = pvars->child;
        fa = pvars->unk_90;
        q = child->pclass;
        vendor_joint_angle_b = ft;
        fa = fa * q->scale;
        child->scale = fa * 2.0f;
        moby_update_bounds(pvars->child);
        return;
    case 3:
    default:
        return;
    }
}
/* localdecomp:end func_L01_00336D90 */

/* localdecomp:start func_L01_00337880 */
extern struct Hero hero_00337880;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern WrenchTrailStyle wrench_trail_styles[];
__asm__(".extern D_L01_001DCF94, 4");
extern s32 wrench_trail_texture;
__asm__(".extern D_L01_001DCF98, 4");
extern s32 wrench_trail_blend;
__asm__(".extern D_L01_001DCF9C, 4");
extern s32 wrench_trail_tint;
__asm__(".extern D_L01_001DCF90, 4");
extern f32 wrench_trail_uv_scale;
extern s32 wrench_trail_last_frame;
typedef struct {
    vu0_q pos[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long unk_70, tex0, unk_80, unk_88;
} WrenchTrailPacket;
/*
 * Draws the wrench swing's trail while the pvars' trail age is non-zero: picks the colored
 * segments and texture by swing animation and wrench row, ages the trail, fades it and submits one
 * quad per segment.
 */
void wrench_trail_draw(struct Moby *moby) {
    extern unsigned long fx_tex0(s32);
    extern void vec_scale(void *, void *, f32);
    extern void fx_quad_draw(void *, void *, s32);
    WrenchTrailPacket packet;
    struct WrenchTrailVars *vars;
    WrenchTrailStyle *trail;
    s32 seg0, seg1, seg2, seg3;
    s32 texture, blend, tint, state, kind, group;
    s32 now, elapsed, i, j, vertex, alpha;
    f32 alpha_scale, scale, age;
    f32 *uv;
    f32 k, scroll;

    vars = moby->pvar;
    if (vars == 0) return;
    if (vars->age == 0.0f) return;
    if (vars->age == 1.0f) {
        if (hero_00337880.body_moby->prev_seq != hero_00337880.body_moby->cur_seq || hero_00337880.body_moby->prev_seq == 0xFF) {
            vars->age = 0.0f;
            return;
        }
    }
    texture = wrench_trail_texture;
    tint = wrench_trail_tint;
    kind = (weapon_table_l01 + item_weapon_rows[9])->level;
    if (kind == 1) texture = 0x31;
    else if (kind == 2) goto texture39;
    else if (kind == 3) { texture39: texture = 0x39; }
    else if (kind == 4) goto texture41;
    else if (kind == 5) goto texture41;
    else if (kind == 6) { texture41: texture = 0x41; }
    else if (kind == 7 || hero_00337880.giant_clank != 0) texture = 0x38;
    blend = wrench_trail_blend;
    scale = 1.0f;
    alpha_scale = 1.0f;
    if (!((u32)(hero_00337880.body_moby->prev_seq - 0x17) < 3 || hero_00337880.body_moby->prev_seq == 0x28)) {
        state = vars->state;
    } else {
        state = hero_00337880.body_moby->prev_seq;
    }
    if (state == 0x17) {
        vars->state = state;
        group = 0;
    } else if (state == 0x18) {
        vars->state = state;
        group = 1;
    } else if (state == 0x19) {
        vars->state = state;
        group = 2;
    } else {
        vars->state = 0x28;
        group = 3;
        if ((weapon_table_l01 + item_weapon_rows[9])->level >= 7 || hero_00337880.giant_clank != 0) {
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
    if (vars->age == 1.0f) {
        vars->unk_00 = hero_00337880.body_moby->matrix[0];
        vars->unk_10 = hero_00337880.body_moby->matrix[1];
        *(vu0_q *)&vars->unk_20 = *(vu0_q *)&hero_00337880.body_moby->matrix[2];
        wrench_trail_last_frame = frame_counter;
    }
    now = frame_counter;
    elapsed = now - wrench_trail_last_frame;
    if (elapsed <= 0) elapsed = 1;
    age = vars->age + (f32)elapsed * trail->rate;
    vars->age = age;
    wrench_trail_last_frame = now;
    if ((f32)(trail->count * 2) <= age) {
        s32 st2 = hero_00337880.body_moby->prev_seq;
        if ((u32)(st2 - 0x17) >= 3 && st2 != 0x28) {
            vars->age = 0.0f;
        }
        return;
    }
    packet.tex0 = fx_tex0(texture);
    packet.unk_80 = 0xFF9000000260L;
    packet.unk_70 = 5;
    packet.unk_88 = ((long)blend << 2) | 0x8000000040L;
    vars->position = hero_00337880.body_moby->position;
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
            scroll = 1.0f - vars->age * trail->uv_rate;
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
extern void moby_anim_blend(struct Moby *, s32, s32, s32);

static inline s32 seq_00337E10(struct Moby *moby)
{
    return moby->cur_seq;
}

static inline void blend_00337E10(struct Moby *moby, s32 seq, s32 start, s32 frames)
{
    if (moby->cur_seq != seq) {
        moby_anim_blend(moby, seq, start, frames);
    }
}

/* Picks the animation of the wrench for the hero's state. */
void wrench_update_animation(struct Moby *moby)
{
    if (hero.state == 0x37) {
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
extern struct DamageRecord *moby_damage_record(void *);
/* Returns 1 when the damage record of the moby the last line test hit has byte +9 equal to 1,
   else 0. It picks the wrench's second hit sound. */
s32 wrench_hit_sound(void) {
    s32 sound = 0;
    struct DamageRecord *record = 0;
    if (coll_hit_moby[0] != 0) {
        record = moby_damage_record(coll_hit_moby[0]);
    }
    if (record != 0) {
        sound = record->hit_sound == 1;
    }
    return sound;
}
/* localdecomp:end func_L01_00337EA8 */

/* localdecomp:start func_L01_00337EF8 */

/* Returns 1 when the moby the last line test hit has a damage record with flag 2 set, else 0. */
s32 wrench_hit_blocked(void) {
    OrderStartChaseMobyHitDamageRecord *record = ((OrderStartChaseMobyHitDamageRecord * (*)(s32))moby_damage_record)(((s32 *)&coll_hit_moby)[0]);
    if (record != 0 && (record->flags & 2)) return 1;
    return 0;
}
/* localdecomp:end func_L01_00337EF8 */

/* localdecomp:start func_L01_00337F38 */

extern s32 explosion_spawn(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void dir_from_angles(vu0_v4 *out, f32 length, f32 yaw, f32 pitch);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, vu0_v4 *velocity,
                             f32 size, f32 start_size, f32 unk, s32 delay);

/*
 * A burst of count flashes at position (wrench_sparks adds it in the jump attack); with Giant
 * Clank in a wrench attack state, an explosion instead.
 */
void wrench_spark_burst(f32 *position, s32 count)
{
    vu0_v4 velocity;
    vu0_v4 at;       /* unread */
    f32 size;
    f32 yaw;
    f32 pitch;
    s32 spin;
    s32 state;
    s32 i;
    struct Hero *ratchet = &hero;

    if (ratchet->giant_clank != 0) { /* Giant Clank */
        state = ratchet->state;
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
        at = *(vu0_v4 *)position; /* a copy retail makes and never reads */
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
extern struct CollResult coll_result;
extern vu0_v4 coll_hit_point_l01;
extern vu0_v4 camera_position;
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_fire_streak(void *, void *);
extern void particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);
/* Sprays 20 sparks from the last line test's hit point, angled back towards the camera, then 10
   small flashes around it, and adds a spark burst when the swing is the jump attack. Purely
   visual. */
void wrench_sparks(struct Moby *moby)
{
    vu0_v4 velocity;
    vu0_v4 position;
    f32 tilt, pitch, yaw;
    s32 i;
    f32 zero;
    f32 zero2;
    f32 spread;
    f32 jitter;
    struct CollResult *hit;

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
        particle_spawn_fire_streak(&position, &velocity);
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
    if (((struct ControllerLineDoneVars *)moby->pvar)->unk_78 == 40) wrench_spark_burst((f32 *)&coll_hit_point_l01, 10);
}
/* localdecomp:end func_L01_00338230 */

/* localdecomp:start func_L01_003384B0 */
extern u8 wrench_pickup_long_range[];
extern u8 *moby_list_head;
extern struct Hero hero_003384B0;
__asm__(".extern D_001A4BE0_003384B0,16");
/* Sweeps the moby list for things within 2.7 units of the wrench (10 with `wrench_pickup_long_range` set): class
   category 19 mobys are sent to the hero and other pickups are collected, stopping at the first
   one taken. */
void wrench_pickup_sweep(u8 *wrench) {
    extern f32 vec_distance(void *,void *);
    extern s32 bolt_coin_start_collect(void *,void *,s32,f32,f32);
    extern s32 moby_is_class_cdb(void *);
    extern s32 pickup_ammo_take(void *);
    struct Moby *moby;
    f32 range=2.7f;
    if (wrench_pickup_long_range[0]) range=10.0f;
    moby=moby_list_head;
    if (moby) do {
        s32 taken;
        s32 state=moby->state;
        if (state==254) break;
        if (state==253) break;
        if (moby && (u8 *)moby->pclass && moby->pclass->kind==19) {
            if (vec_distance(&moby->position,wrench+0x10)<range) {
                taken=bolt_coin_start_collect(moby,(void *)hero_003384B0.body_moby,0,rand_range(-30.0f,30.0f)*0.017453292f,0.0f);
            } else goto next;
        } else {
            if (!moby_is_class_cdb(moby)) goto next;
            if (vec_distance(&moby->position,wrench+0x10)<range) taken=pickup_ammo_take(moby);
            else goto next;
        }
        if (taken) break;
    next:
        moby=(u8 *)moby->next;
    } while (moby);
}
/* localdecomp:end func_L01_003384B0 */

/* localdecomp:start func_L01_00338628 */
extern f32 fast_atan2(f32 y, f32 x);
extern f32 angle_between(f32 a, f32 b);
extern f32 vec_length(void *v);
extern void vec_set_length(void *out, void *in, f32 s);

/*
 * Shortens a line from the hero by its angle off his facing (hero yaw at `hero` + 0x98): full
 * length at 0, down to 70% at 105 degrees and beyond.
 */
void wrench_line_shorten(f32 *line)
{
    f32 shorten_at = 1.8325957f; /* 105 degrees */
    f32 out_yaw;
    f32 off;

    out_yaw = fast_atan2(line[0], line[1]);
    off = angle_between(hero.rot.z, out_yaw);
    if (shorten_at < off) {
        off = shorten_at;
    }
    /* 0.3: the most it shortens by */
    vec_set_length(line, line, vec_length(line) * ((shorten_at - off) / shorten_at * 0.3f + 0.7f));
}
/* localdecomp:end func_L01_00338628 */
