#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} Vt00335B98;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} Obj_003378A0;

/* localdecomp:start func_L01_003355B8 */
extern u8 D_001A4BE0[];
extern u8 *D_L01_001E001C;
extern void func_L01_00334358(void *, void *, f32);

/* As func_L01_003352B8, aimed at the record cfg +0x60 names (0x100-byte records at
 * D_L01_001E001C) or, with none (-1), at the hero's moby. Each arm copies its target's
 * position itself: retail has the copy once, merged from the two arms' tails. */
s32 func_L01_003355B8(u8 *controller, u8 *vars, u8 *actor, u8 *d, s32 orders_moby, u8 *cfg)
{
    u8 *target;
    s32 moby_index = *(s32 *)(cfg + 0x60);

    if (moby_index != -1) {
        target = D_L01_001E001C + (moby_index << 8);
        *(u128_t *)(d + 0x4A0) = *(u128_t *)(target + 0x10);
    } else {
        target = *(u8 **)(D_001A4BE0 + 0x25C0);
        *(u128_t *)(d + 0x4A0) = *(u128_t *)(target + 0x10);
    }
    *(u8 **)(d + 0x440) = target;
    *(u128_t *)(d + 0x400) = *(u128_t *)(target + 0x10);
    *(u128_t *)(d + 0x3F0) = *(u128_t *)(target + 0x10);
    *(u128_t *)(d + 0x410) = *(u128_t *)(target + 0x10);
    func_L01_00334358(actor, d, 12.0f);
    *(u128_t *)(vars + 0x80) = *(u128_t *)(actor + 0x10);
    *(u128_t *)(d + 0x4A0) = *(u128_t *)(target + 0x10);
    return 0;
}
/* localdecomp:end func_L01_003355B8 */

/* localdecomp:start func_L01_00335670 */
/* Per-frame update of a move order: follows the orders' path until its end and then starts the
   final leg, or else navigates and steps towards the goal. Then plays the movement animation
   that orders +0x97 selects and returns 0. */
s32 func_L01_00335670(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, u8 *actor_vtable)
{
    extern s32 func_L01_0045BDE8(u8 *, s32);
    extern s32 func_L01_00335150(u8 *, s32, u8 *, u8 *, s32, u8 *);
    extern void func_L01_00458F78(u8 *, void *, s32, s32);
    extern void func_L01_0045A748(u8 *, void *);
    if (*(s32 *)(orders + 0x6C) != -1 && orders[0x99] == 0 && vars[0x5E] == 0) {
        if (func_L01_0045BDE8(actor, *(s32 *)(orders + 0x6C))) {
            func_L01_00335150(controller, (s32)vars, actor, actor_data, orders_moby, orders);
            vars[0x5E] = 1;
        }
    } else if (orders[0x10] != 2 && orders[0x11] != 2) {
        if (*(s32 *)(orders + 0x64) != -1 || *(s32 *)(orders + 0x60) != -1) {
            u8 *position = actor_data + 0x3F0;
            func_L01_00458F78(actor, position, 0, 0);
            func_L01_0045A748(actor, position);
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
s32 func_L01_003357C8(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, u8 *actor_vtable)
{
    extern void func_L01_003347C0(u8 *, u8 *);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_00334358(void *, void *, f32);
    extern s32 func_L01_0045A748(u8 *, void *);
    u128_t goal_pos;
    func_L01_003347C0(actor,actor_data);
    goal_pos=*(u128_t *)(*(u8 **)(actor_data+0x440)+0x10);
    if (func_0038CF38(actor_data+0x410,&goal_pos)>1.0f ||
        func_0038CF38(actor+0x10,actor_data+0x3f0)<0.75f ||
        func_0038CF38(actor+0x10,vars+0x80)>4.0f) {
        u8 *t=*(u8 **)(actor_data+0x440);
        *(u128_t *)(actor_data+0x3f0)=*(u128_t *)(t+0x10);
        *(u128_t *)(actor_data+0x410)=*(u128_t *)(t+0x10);
        func_L01_00334358(actor,actor_data,12.0f);
        *(u128_t *)(vars+0x80)=*(u128_t *)(actor+0x10);
        *(s32 *)(actor_data+0x430)=0;
    }
    func_L01_0045A748(actor,actor_data+0x3f0);
    *(u128_t *)(actor_data+0x400)=*(u128_t *)(*(u8 **)(actor_data+0x440)+0x10);
    if (orders[0x97]==0) (*(void (**)(u8 *,s32,s32))(actor_vtable+0x24))(actor,0,8);
    else (*(void (**)(u8 *,s32,s32))(actor_vtable+0x20))(actor,0,8);
    return 0;
}
/* localdecomp:end func_L01_003357C8 */

/* localdecomp:start func_L01_00335950 */
extern s32 *D_L01_0021F6C0[];
/* Per-frame update of a patrol along the orders' path. The patrol mode (orders +0x13) decides
   what happens: 2 pauses at each new point, 3 runs back and forth, 4 does both, and other modes
   stop at the end (setting vars +0x5E). Pausing is signalled by setting the controller's +0xBC
   to 1. */
s32 func_L01_00335950(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, u8 *actor_vtable) {
    extern s32 func_L01_0045BDE8(u8 *, s32);
    extern void func_L01_0045C150(void *, void *, s32, s32);
    s32 previous_point;
    if (*(s32 *)(orders+0x6c) != -1 && vars[0x5e] == 0) {
        previous_point=*(s16 *)(actor_data+0x258);
        if (func_L01_0045BDE8(actor,*(s32 *)(orders+0x6c))) {
            if (orders[0x13]==3 || orders[0x13]==4) {
                s32 *path=D_L01_0021F6C0[*(s32 *)(orders+0x6c)];
                if (*(s16 *)(actor_data+0x25a)==0) {
                    func_L01_0045C150(actor,path,path[0]-1,0);
                } else {
                    func_L01_0045C150(actor,path,0,0);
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
s32 func_L01_00335AD0(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders, Callback_00335AD0 *actor_vtable) {
    extern void func_L01_0045A898(u8 *, void *, f32);
    extern f32 func_0038D160(f32, f32);
    extern void func_L01_00448890(f32 *, f32 *, s32, f32, f32, f32, f32);
    extern f32 func_0038CF38(void *, void *);
    extern s32 func_L01_00335418(u8 *, u8 *, u8 *, u8 *, s32, u8 *);
    extern s32 func_0038CAD0(u8 *);
    extern s32 func_00382498(s32, s32);
    f32 *yaw=(f32 *)(actor+0xf8);
    f32 *wander_point=(f32 *)(actor_data+0x4a0);
    f32 angle;
    func_L01_0045A898(actor,wander_point,*yaw);
    angle=func_0038D160(*(f32 *)(actor_data+0x4a0)-*(f32 *)(actor+0x10),*(f32 *)(actor_data+0x4a4)-*(f32 *)(actor+0x14));
    func_L01_00448890(yaw,(f32 *)(vars+0x74),0,angle,
        *(f32 *)(actor_data+0x1a4)*0.2f,*(f32 *)(actor_data+0x1a8)*0.2f,*(f32 *)(actor_data+0x1ac)*0.2f);
    if(func_0038CF38(actor+0x10,wander_point)<2.0f) {
        func_L01_00335418(controller,vars,actor,actor_data,orders_moby,orders);
    }
    if(func_0038CAD0(vars+0x68)) {
        controller[0xbc]=1;
        *(s32 *)(vars+0x68)=func_00382498(300,530);
    }
    if(!orders[0x97]) actor_vtable[9](actor,0,8);
    else actor_vtable[8](actor,0,8);
    return 0;
}
/* localdecomp:end func_L01_00335AD0 */

/* localdecomp:start func_L01_00335C58 */
extern u8 *D_L01_001E0100;
extern u8 *D_L01_001E001C;
extern u8 D_001A4BE0[];
/* Turns the actor to face the orders' cuboid or moby, or the hero when orders +0x8F is set or
   neither is named. Returns 1 while it is more than 2 degrees off (playing the turn animation,
   its length scaled by 5/6), else 0. */
s32 func_L01_00335C58(u8 *actor, u8 *actor_data, u8 *orders, u8 *actor_vtable, s32 blend_frames)
{
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    if (!orders[0x8f] && *(s32 *)(orders + 0x64) != -1)
        *(u128_t *)(actor_data + 0x4a0) = *(u128_t *)(D_L01_001E0100 + (*(s32 *)(orders + 0x64) << 7) + 0x30);
    else if (!orders[0x8f] && *(s32 *)(orders + 0x60) != -1)
        *(u128_t *)(actor_data + 0x4a0) = *(u128_t *)(D_L01_001E001C + (*(s32 *)(orders + 0x60) << 8) + 0x10);
    else
        *(u128_t *)(actor_data + 0x4a0) = *(u128_t *)(*(u8 **)(D_001A4BE0 + 0x25c0) + 0x10);
    if (func_0038DBA0(*(f32 *)(actor + 0xf8),func_0038D160(*(f32 *)(actor_data + 0x4a0)-*(f32 *)(actor + 0x10),*(f32 *)(actor_data + 0x4a4)-*(f32 *)(actor + 0x14))) > 0.034906585f) {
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
s32 func_L01_00335D60(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, u8 *orders, u8 *actor_vtable) {
    extern s32 func_0038CAD0(u8 *);
    extern s32 func_00382498(s32,s32);
    if (controller[0xbc] == 0) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x5c))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x5c))(actor,1,8);
        if (vars[0x5d]) {
            controller[0xbc]=1;
            *(s32 *)(vars+0x60)=func_00382498(120,240);
        }
    } else if (controller[0xbc]==1) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x60))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x60))(actor,0,2);
        if ((orders[0x16]!=2 && func_0038CAD0(vars+0x60)) ||
            (((s8 *)vars)[0x5c]!=-1 && func_0038CAD0(vars+0x7c))) controller[0xbc]=2;
    } else if (controller[0xbc]==2) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x64))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x64))(actor,1,2);
        if (vars[0x5d]) {
            controller[0xbc]=3;
            *(s32 *)(vars+0x60)=func_00382498(60,150);
        }
    } else if (controller[0xbc]==3) {
        if (*(void (**)(u8 *,s32,s32))(actor_vtable+0x68))
            (*(void (**)(u8 *,s32,s32))(actor_vtable+0x68))(actor,1,2);
        if (func_0038CAD0(vars+0x60) && vars[0x5d]) controller[0xbc]=0;
    }
    return 0;
}
/* localdecomp:end func_L01_00335D60 */

/* localdecomp:start func_L01_00335EC0 */
/* Stores a line number at vars +0x70 and marks it waiting (controller +0x95 = 1); probably a
   voice line. Returns 0 and stores -1 if one is already busy or line is -1, else 1. */
int func_L01_00335EC0(u8 *controller, int line) {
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
long func_L01_00335EF8(u8 *moby)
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
void func_L01_00335F28(u8 *controller, u8 order) {
    (*(u8 **)(controller + 104))[92] = order;
}
/* localdecomp:end func_L01_00335F28 */

/* localdecomp:start func_L01_00335F38 */
/* Sets the controller's vars +0x5D, which actors use to report that the current action has
   finished (probably). */
void func_L01_00335F38(u8 *controller, u8 done) {
    (*(u8 **)(controller + 104))[93] = done;
}
/* localdecomp:end func_L01_00335F38 */

/* localdecomp:start func_L01_00335F48 */
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
__asm__(".extern D_L01_001E0058, 4");
__asm__(".extern D_L01_001E001C, 16");
/* Gives the controller an actor: claims the first unclaimed moby of its class in the group at
   vars +0x48, or spawns one when no group is set, then places it at the controller and sets its
   parent to the controller. Returns the moby, or 0 if the group has none left. */
u8 *func_L01_00335F48(u8 *controller) {
    extern Vt00335B98 *func_L01_0043B568(s32, s32, s32);
    extern u8 *func_003C24B0(s32, u8 *);
    extern void func_003C3938(u8 *, s32, s32);
    extern void func_0038CB78(void *, s32, s32);
    u8 *actor = 0;
    u8 *actor_data = 0;
    u8 *controller_vars = *(u8 **)(controller + 0x68);
    Vt00335B98 *actor_vtable = func_L01_0043B568(*(s32 *)(controller_vars + 0x40), 4, 0x9C);
    u16 *group_entry;
    s32 found;
    if (*(s32 *)(controller_vars + 0x48) != -1) {
        group_entry = D_L01_0021DE20[*(s32 *)(controller_vars + 0x48)];
        found = 0;
        while ((*(s32 *)(controller_vars + 0x48) & 0xFF) != 0xFF &&
               *(s32 *)(controller_vars + 0x48) <= D_L01_001E0058 && group_entry &&
               ((s16)group_entry[-1] >= 0 || group_entry == D_L01_0021DE20[*(s32 *)(controller_vars + 0x48)])) {
            actor = D_L01_001E001C + ((group_entry[0] & 0x7FFF) << 8);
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
        actor = func_003C24B0(*(s32 *)(controller_vars + 0x40), (*(u8 *(**)(void))((u8 *)actor_vtable + 0x98))());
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
    func_003C3938(actor, 0, 0);
    if (controller) {
        *(u8 **)(actor + 0xB8) = controller;
        *(u128_t *)(actor + 0x10) = *(u128_t *)(controller + 0x10);
        *(u128_t *)(actor + 0xF0) = *(u128_t *)(controller + 0xF0);
        *(unsigned long *)(actor + 0x38) = *(unsigned long *)(controller + 0x38);
    }
    if (*(s32 *)(controller_vars + 0x48) == -1) {
        func_0038CB78(actor_data, 0, 0x4D0);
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
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern void func_L01_004AA7E8(u8 *a0, s32 a1);
extern void func_003C2880(u8 *a0);
/* Releases an actor from its controller: clears its claimed flag and the controller's actor
   index, hides and silences the moby, and removes it if it was spawned rather than taken from a
   group. */
void func_L01_003361D8(u8 *actor) {
    u8 *vars = *(u8 **)(*(u8 **)(actor + 184) + 104);
    u8 *actor_data;
    actor_data = func_L01_0043B568(*(s32 *)(vars + 64), 4, 156)->fn(actor);
    *(s32 *)(actor_data + 1136) = 0;
    *(s32 *)(vars + 80) = -1;
    *(s32 *)(actor + 152) = 0;
    *(u16 *)(actor + 52) = (*(u16 *)(actor + 52) | 0x43) & 0xEFFF;
    func_L01_004AA7E8(actor, 1);
    if (*(s32 *)(vars + 72) == -1) {
        func_003C2880(actor);
    }
}
/* localdecomp:end func_L01_003361D8 */

/* localdecomp:start func_L01_00336270 */
__asm__(".extern D_L01_001DCF08, 4");
extern s32 D_L01_001DCF08;
__asm__(".extern D_L01_001DCF18, 4");
extern s32 D_L01_001DCF18;

/* Returns one of the class's two interface tables and writes its size in bytes to size_out: kind
   0 gives D_L01_001DCF08 (0x10), kind 1 D_L01_001DCF18 (0x1C); other kinds give 0. */
void *func_L01_00336270(s32 class_id, s32 kind, s32 *size_out) {
    switch (kind) {                                 /* irregular */
    case 0:
        *size_out = 0x10;
        return &D_L01_001DCF08;
    case 1:
        *size_out = 0x1C;
        return &D_L01_001DCF18;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_00336270 */

/* localdecomp:start func_L01_003362B0 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);

extern u8 *D_L01_001E001C;
extern Fn_335C70 *func_L01_0043B548(s32, s32);
extern void func_003C2880(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Deals with the loss of the controller's actor: calls the actor class's second table entry on
   it, then either runs crate-class calls when vars +0x30 is set, removes the controller when it
   has no respawn delay, or starts state 4 (the respawn wait). */
void func_L01_003362B0(u8 *controller, s32 flag) {
    u8 *vars = *(u8 **)(controller + 104);
    u8 *orders = 0;
    Fn_335C70 *actor_vtable;
    Fn_335C70 *crate_vtable;
    s32 actor_index;

    actor_vtable = ((Fn_335C70 * (*)(s32, s32, s32))func_L01_0043B568)(*(s32 *)(vars + 64), 4, 156);
    if (*(u8 **)(controller + 184) != 0) {
        orders = *(u8 **)(*(u8 **)(controller + 184) + 104);
    }
    actor_index = *(s32 *)(vars + 80);
    if (actor_index != -1) {
        actor_vtable[1](D_L01_001E001C + (actor_index << 8));
    }
    if (*(s32 *)(vars + 48) != 0) {
        crate_vtable = func_L01_0043B548(6625, 108);
        crate_vtable[0](controller);
        if (flag != 0) {
            crate_vtable[1](controller);
        }
    } else if (orders == 0 || *(s16 *)(orders + 140) == -1) {
        func_003C2880(controller);
    } else {
        *(s32 *)(vars + 80) = -1;
        func_L01_004450F0(controller, 4, -1);
    }
}
/* localdecomp:end func_L01_003362B0 */

/* localdecomp:start func_L01_003363B0 */
/* Copies three words of the source moby's pvars into the destination's: +0x6C to +0x40, +0x7C to
   +0x48 and +0x70 to +0x44. */
void func_L01_003363B0(u8 *dest, u8 *source) {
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
extern void func_L01_003362B0(u8 *m, s32 flag);
/* Retires the controller (func_L01_003362B0) with the flag clear. */
void func_L01_003363E8(void *controller) {
    ((void (*)(void *controller, s32 a1))func_L01_003362B0)(controller, 0);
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
extern u8 *D_L01_001E001C;
/* Sets up the actor's entry move: a distance limit, a heading (yaw with slight jitter), a second
   angle offset from yaw and a random speed or duration of 4 to 6, plus a random delay of 1 to 6
   in vars +0x6C. */
void func_L01_00336418(u8 *controller,f32 yaw,f32 offset,f32 distance) {
 extern Vt00335B98 *func_L01_0043B568(s32,s32,s32);
 extern s32 func_00382498(s32,s32);
 extern f32 func_003824E0(f32,f32);
 extern f32 func_0038DAB8(f32,f32);
 u8 *vars=*(u8 **)(controller+0x68);
 u8 *actor_data=func_L01_0043B568(*(s32 *)(vars+0x40),4,156)->fn(D_L01_001E001C+(*(s32 *)(vars+0x50)<<8));
 *(s32 *)(vars+0x6c)=func_00382498(1,6);
 *(f32 *)(actor_data+0x480)=distance;
 *(f32 *)(actor_data+0x484)=func_0038DAB8(yaw,func_003824E0(-0.008726646f,0.008726646f));
 *(f32 *)(actor_data+0x488)=func_0038DAB8(yaw,offset);
 *(f32 *)(actor_data+0x48c)=func_003824E0(4.0f,6.0f);
}
/* localdecomp:end func_L01_00336418 */

/* localdecomp:start func_L01_00336500 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;

/* Sets +0x4B0 of what the vtable call (func_L01_0043B568 +0x94) returns for the moby's record
 * (vars +0x50, 0x100-byte records at D_L01_001E001C) to v. */
void func_L01_00336500(u8 *controller, s128 *v)
{
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *actor_data;

    actor_data = func_L01_0043B568(*(s32 *)(vars + 0x40), 4, 156)->fn(D_L01_001E001C + (*(s32 *)(vars + 0x50) << 8));
    *(s128 *)(actor_data + 0x4B0) = *v;
}
/* localdecomp:end func_L01_00336500 */

/* localdecomp:start func_L01_00336560 */
extern Vt00335B98 *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;

/* Reads it back: func_L01_00336500's +0x4B0 into out. */
void func_L01_00336560(u8 *controller, s128 *out)
{
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *actor_data;

    actor_data = func_L01_0043B568(*(s32 *)(vars + 0x40), 4, 156)->fn(D_L01_001E001C + (*(s32 *)(vars + 0x50) << 8));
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
} Pkt_003365C0;
typedef struct {
    u8 pad[0x158];
    f32 yaw;
} Cam_003365C0;
extern Cam_003365C0 D_L01_001E2880;
extern V4_003365C0 D_L01_002AF4C0[];
extern f32 D_L01_002AF550[][2];
extern u32 D_L01_002AF598[];
extern s32 D_L01_001DCF38[4][4] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DCF38, 4");
extern f32 D_L01_001DCF78;
__asm__(".extern D_L01_001DCF78, 4");
extern f32 D_L01_001DCF7C;
__asm__(".extern D_L01_001DCF7C, 4");
/* Draw callback for the vendor (probably): draws four textured faces of its scaled,
   camera-turned shape with a scrolling texture, using a second color set for vendor type 2, then
   a square that rises and fades in a loop. */
void func_L01_003365C0(u8 *moby)
{
    extern void func_0038D308(void *, void *);
    extern void func_0038D000(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern unsigned long func_00389598(s32);
    extern void func_003D2DA0(void *, void *, s32);
    Pkt_003365C0 packet;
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
    up.z = D_L01_001E2880.yaw;
    func_0038D308(mat, &up);
    D_L01_001DCF78 += 0.01f;
    if (1.0f < D_L01_001DCF78) D_L01_001DCF78 -= 1.0f;
    packet.w70 = 0;
    packet.w80 = 1;
    packet.w88 = 0x4000000044UL;
    packet.w78 = func_00389598(0x18);
    for (i = 0; i < 4; i++) {
        func_0038D000(&corners[0], &D_L01_002AF4C0[D_L01_001DCF38[i][0]], mat);
        func_0038D000(&corners[1], &D_L01_002AF4C0[D_L01_001DCF38[i][1]], mat);
        cols = (u8 *)D_L01_002AF598;
        func_0038D000(&corners[2], &D_L01_002AF4C0[D_L01_001DCF38[i][2]], mat);
        func_0038D000(&corners[3], &D_L01_002AF4C0[D_L01_001DCF38[i][3]], mat);
        for (j = 0; j < 4; j++) {
            func_0038CE20(&corners[j], &corners[j], 0.5f);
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
        q0 = D_L01_001DCF38[i][0];
        q1 = D_L01_001DCF38[i][1];
        q2 = D_L01_001DCF38[i][2];
        q3 = D_L01_001DCF38[i][3];
        { s32 k = q0 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q0 * 4; packet.color[0] = *(u32 *)(k + (s32)cols); }
        { s32 k = q1 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q1 * 4; packet.color[1] = *(u32 *)(k + (s32)cols); }
        { s32 k = q2 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q2 * 4; packet.color[2] = *(u32 *)(k + (s32)cols); }
        { s32 k = q3 * 4 + 36; if (*(s32 *)(vars + 0x94) != 2) k = q3 * 4; packet.color[3] = *(u32 *)(k + (s32)cols); }
        packet.uv[0][0] = D_L01_002AF550[q0][0];
        packet.uv[0][1] = D_L01_002AF550[q0][1] + D_L01_001DCF78;
        packet.uv[1][0] = D_L01_002AF550[q1][0];
        packet.uv[1][1] = D_L01_002AF550[q1][1] + D_L01_001DCF78;
        packet.uv[2][0] = D_L01_002AF550[q2][0];
        packet.uv[2][1] = D_L01_002AF550[q2][1] + D_L01_001DCF78;
        packet.uv[3][0] = D_L01_002AF550[q3][0];
        packet.uv[3][1] = D_L01_002AF550[q3][1] + D_L01_001DCF78;
        func_003D2DA0(&packet, 0, 1);
    }
    packet.w78 = func_00389598(0x1B);
    D_L01_001DCF7C += 0.01f;
    if (1.0f < D_L01_001DCF7C) D_L01_001DCF7C = 0.0f;
    t = D_L01_001DCF7C;
    far_edge = t * 1.2f;
    near_edge = -t * 1.2f;
    z_near = t * 1.4f + 1.1f;
    z_far = z_near - 0.2f;
    {
        V4_003365C0 square[4] = {
            { near_edge * *(f32 *)(vars + 0x90), near_edge * *(f32 *)(vars + 0x90), z_near },
            { far_edge * *(f32 *)(vars + 0x90), near_edge * *(f32 *)(vars + 0x90), z_far },
            { near_edge * *(f32 *)(vars + 0x90), far_edge * *(f32 *)(vars + 0x90), z_near },
            { far_edge * *(f32 *)(vars + 0x90), far_edge * *(f32 *)(vars + 0x90), z_far },
        };
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = D_L01_001E2880.yaw;
        func_0038D308(mat, &up);
        func_0038D000(&corners[0], &square[0], mat);
        func_0038D000(&corners[1], &square[1], mat);
        func_0038D000(&corners[2], &square[2], mat);
        func_0038D000(&corners[3], &square[3], mat);
        { s32 k; for (k = 0; k < 4; k++) {
            func_0038CE20(&corners[k], &corners[k], 0.5f);
        } }
        color = ((s32)((1.0f - D_L01_001DCF7C) * 128.0f) << 24) | 0x808080;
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
        func_003D2DA0(&packet, 0, 1);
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
} G_00336D90;
typedef struct {
    s32 w0, w4, w8;
    u8 *child;
} Vars_00336D90;
extern G_00336D90 D_001A4BE0_00336D90;
extern f32 D_001A4C60[];
extern s32 D_001D545C_sda;
extern u8 *D_001D52FC;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001DFB40;
extern u16 D_001A8658[];
extern u16 D_001A89B8[];
extern u16 D_001A89A0[];
extern u16 D_001A89AC[];
extern u8 D_00142CB0[];
extern u8 D_00142CB6[];
extern u8 D_00142CB3[];
extern s32 D_L01_002E5F30[];
extern u8 D_L01_00244E18[];
extern s32 D_L01_002D15F0[];
extern f32 D_L01_001DCF88;
__asm__(".extern D_L01_001DCF88, 4");
extern f32 D_L01_001DCF80;
__asm__(".extern D_L01_001DCF80, 4");
extern f32 D_L01_001DCF84;
__asm__(".extern D_L01_001DCF84, 4");
extern s32 D_L01_001D6690;
__asm__(".extern D_L01_001D6690, 4");
/* Update of the vendor (probably): creates its child moby, opens when the hero is within 16
   units and closes beyond 18, shows the first-visit help messages and the button prompt, and on
   the triangle press enters game mode 5 (the vendor menu). Vars +0x94 is the vendor's type; type
   3 stays hidden below the floor. */
void func_L01_00336D90(u8 *moby)
{
    extern s32 func_0038DBD8(f32, u32, u32);
    extern s32 func_L01_00451CD8(s32, s32, s32, s32);
    extern s32 func_L01_0041A4F0(void);
    extern void func_003C2880(u8 *);
    extern u8 *func_003C24B0(s32, u8 *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0043A430(void *, s32, void *);
    extern void func_003C7C38(void *);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_004BAF50(void);
    extern void func_L01_004C0F28(s32, s32);
    extern void func_L01_0041A5B0(s32, s32);
    extern void func_L01_00404A10_00336D90(void (*)(u8 *), u8 *);
    extern void func_L01_003365C0(u8 *);
    extern void func_0038D750(void *, s32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_L01_00513EF0(void);
    extern s32 func_003A0EC0(s32, s32, u8 *, s32, s32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *child;
    Vars_00336D90 *vars;
    V4_00336D90 tmp;
    f32 f, f1v, f2v, f4v, dist, dz, ang, ft, fx, fa;
    u8 *q;
    G_00336D90 *gp;
    s32 r, i, a, b, c, x, y, y2, code, d673;
    u32 col;

    D_L01_001DCF88 += 0.05f;
    ft = 0.5f;
    if (3.14f < D_L01_001DCF88) D_L01_001DCF88 = -3.14f;
    r = func_0038DBD8(ft, 0x802299DE, 0);
    col = 0x802299DE;
    if (*(s32 *)(pvars + 0x94) == 2) {
        r = 0x101;
        col = 0x8080;
    }
    *(s32 *)(moby + 0x78) = func_L01_00451CD8(((D_L01_001DFB40 & 0x3F) * 5 + 2) / 6, 0x34, r, col);
    if (*(u8 **)(pvars + 0xC) != 0) {
        *(u32 *)(*(u8 **)(pvars + 0xC) + 0x78) = col | 0x80000000;
    }
    switch (moby[0x20]) {
    case 0:
        if (*(s32 *)(pvars + 0x98) != 0 && func_L01_0041A4F0() == 0) {
            func_003C2880(moby);
            return;
        }
        moby[0x20] = 1;
        vars = (Vars_00336D90 *)pvars;
        *(s32 *)(pvars + 0) = 0;
        *(s32 *)(pvars + 4) = 0;
        vars->child = func_003C24B0(0x477, (u8 *)0x80);
        d673 = D_L01_001D673C;
        *(u16 *)(vars->child + 0x34) |= 0x12;
        *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x32) = 0x40;
        *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x10) = *(f32 *)(moby + 0x10);
        *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x14) = *(f32 *)(moby + 0x14);
        *(f32 *)((*(u8 **)(pvars + 0xC)) + 0x18) = *(f32 *)(moby + 0x18) + 1.95f;
        *(u16 *)(moby + 0x34) |= 0x10;
        if (d673 != 0) {
            tmp = *(V4_00336D90 *)(moby + 0xE0);
            func_0038CF68(&tmp, &tmp, 1.95f);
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
            func_L01_0043A430(*(u8 **)(pvars + 0xC), i, pvars + 0x10 + i * 0x40);
        }
        func_003C7C38(*(u8 **)(pvars + 0xC));
        return;
    case 1:
        f1v = *(f32 *)(pvars + 0x90);
        if (0.0f < f1v) *(f32 *)(pvars + 0x90) = f1v - 0.1f;
        *(s32 *)((*(u8 **)(pvars + 0xC)) + 0x98) = 0;
        if (*(f32 *)(pvars + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) |= 1;
        }
        if ((D_L01_001DFB40 & 7) == 0) {
            if (func_0038CF38(moby + 0x10, D_001A4C60) <= 16.0f) {
                f = *(f32 *)(moby + 0x18);
                if (fabs_asm(f - D_001A4C60[2]) <= 8.0f) {
                    if (!(f + 1.0f < D_001A4C60[2]) || !(func_0038CF38(moby + 0x10, D_001A4C60) < 0.8f)) {
                        moby[0x20] = 2;
                        *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) &= 0xFFFE;
                        if (*(s32 *)(pvars + 0x94) == 2) func_L01_004BAF50();
                        func_L01_004C0F28(D_001D545C_sda, *(s32 *)(pvars + 0x94));
                    }
                }
            }
        }
        if (*(s32 *)(pvars + 0x94) == 3) return;
        func_L01_00404A10_00336D90(func_L01_003365C0, moby);
        func_0038D750(pvars + 0x20, 2, D_L01_001DCF80);
        func_0038D750(pvars + 0x60, 2, D_L01_001DCF84);
        D_L01_001DCF80 = func_0038DAB8(D_L01_001DCF80, 0.01f);
        ft = func_0038DAB8(D_L01_001DCF84, -0.02f);
        child = *(u8 **)(pvars + 0xC);
        fa = *(f32 *)(pvars + 0x90);
        q = *(u8 **)(child + 0x24);
        D_L01_001DCF84 = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        func_003C7C38(*(u8 **)(pvars + 0xC));
        return;
    /* Open: the hero is near. */
    case 2:
        dist = func_0038CF38(moby + 0x10, D_001A4C60);
        f2v = *(f32 *)(pvars + 0x90);
        dz = fabs_asm(*(f32 *)(moby + 0x18) - D_001A4C60[2]);
        if (f2v < 1.0f) *(f32 *)(pvars + 0x90) = f2v + 0.1f;
        *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) &= 0xFFFE;
        (*(u8 **)(pvars + 0xC))[0x31] = 1;
        if (D_001D545C_sda == 2 && D_001A8658[0] == 0 && func_L01_0041A4F0() != 0) {
            func_L01_0041A5B0(0x1041, 0xB0);
        } else if (D_001D545C_sda == 0xE && D_001A89B8[0] == 0 && D_00142CB0[0] == 0) {
            func_L01_0041A5B0(0x13C4, 0xF8);
        } else if (D_001D545C_sda == 0x16 && D_001A89A0[0] == 0 && D_00142CB6[0] == 0) {
            func_L01_0041A5B0(0x13C2, 0xF6);
        } else if (D_001D545C_sda == 0x13 && D_001A89AC[0] == 0 && D_00142CB3[0] == 0) {
            func_L01_0041A5B0(0x13C3, 0xF7);
        }
        f = func_0038CF38(moby + 0x10, D_001A4C60);
        if (f < 1.08f) {
            *(s32 *)((*(u8 **)(pvars + 0xC)) + 0x98) = 0;
        } else {
            *(s32 *)((*(u8 **)(pvars + 0xC)) + 0x98) = *(s32 *)(*(u8 **)((*(u8 **)(pvars + 0xC)) + 0x24) + 0x10);
        }
        if (*(f32 *)(moby + 0x18) + 1.0f < D_001A4BE0_00336D90.f88) {
            if (func_0038CF38(moby + 0x10, &D_001A4BE0_00336D90.f80) < 0.8f) func_L01_004450F0(moby, 1, -1);
        }
        if ((D_L01_001DFB40 & 7) == 0) {
            if (18.0f < dist || 10.0f < dz) {
                moby[0x20] = 1;
                return;
            }
        }
        if (*(s32 *)(pvars + 0x94) != 3) {
            func_L01_00404A10_00336D90(func_L01_003365C0, moby);
            func_0038D750(pvars + 0x20, 2, D_L01_001DCF80);
            func_0038D750(pvars + 0x60, 2, D_L01_001DCF84);
            D_L01_001DCF80 = func_0038DAB8(D_L01_001DCF80, 0.01f);
            ft = func_0038DAB8(D_L01_001DCF84, -0.02f);
            child = *(u8 **)(pvars + 0xC);
            fa = *(f32 *)(pvars + 0x90);
            q = *(u8 **)(child + 0x24);
            D_L01_001DCF84 = ft;
            fa = fa * *(f32 *)(q + 0x24);
            *(f32 *)(child + 0x2C) = fa * 2.0f;
            func_003C7C38(*(u8 **)(pvars + 0xC));
        }
        a = 1;
        b = 1;
        x = D_001A4BE0_00336D90.w25CC;
        if (x != 0) {
            y = D_001A4BE0_00336D90.w25C4;
            if (y != 3) {
                if (y != 4) {
                    if (x != 1) {
                        a = 0;
                        b = 0;
                    }
                }
            }
        }
        y2 = D_001A4BE0_00336D90.w25C4;
        if (y2 == 0x1C || y2 == 0x31) {
            a = 0;
            b = 0;
        }
        if (D_001A4BE0_00336D90.b25E4 != 0) {
            a = 0;
            b = 0;
        } else if (D_001A4BE0_00336D90.h288C != 0) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6694 == 1) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6694 == 2) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6690 == 1) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6690 == 2) {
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
        gp = &D_001A4BE0_00336D90;
        ang = func_0038D160(*(f32 *)(moby + 0x10) - gp->f80,
                            *(f32 *)(moby + 0x14) - gp->f84);
        ang = func_0038DBA0(gp->f98, ang);
        if (1.5707964f < ang) {
            a = 0;
            b = 0;
        }
        if (D_L01_002E5F30[0] != 0 || D_L01_002E5F30[9] != -1) {
            a = 0;
            b = 0;
        }
        c = 0;
        if (D_L01_00244E18[0] != 0) {
            moby[0x20] = 4;
            return;
        }
        if (b != 0) {
            code = 0x856;
            if (*(s32 *)(pvars + 0x94) == 2) code = 0x8BB;
            else if (*(s32 *)(pvars + 0x94) == 4) code = 0x8BC;
            c = func_L01_00452560(0, 1, code, 1, 0, 0, 0) != 0;
        }
        if (!(*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) return;
        if (a == 0) return;
        if (c == 0) return;
        moby[0x20] = 4;
        D_L01_002D15F0[0] = 5;
        D_L01_002D15F0[2] = 10;
        return;
    /* The menu was requested: fold away, then push game mode 5. */
    case 4:
        D_L01_002D15F0[0] = 5;
        D_L01_002D15F0[2] = 10;
        f4v = *(f32 *)(pvars + 0x90);
        if (0.0f < f4v) *(f32 *)(pvars + 0x90) = f4v - 0.1f;
        if (*(f32 *)(pvars + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(pvars + 0xC)) + 0x34) |= 1;
            if (func_L01_00513EF0() == 0) {
                func_003A0EC0(5, 1, moby, 0, 0);
                moby[0x20] = 3;
            } else {
                func_003A0EC0(5, 1, 0, 0, 0);
                moby[0x20] = 2;
            }
            return;
        }
        if (*(s32 *)(pvars + 0x94) == 3) return;
        func_L01_00404A10_00336D90(func_L01_003365C0, moby);
        func_0038D750(pvars + 0x20, 2, D_L01_001DCF80);
        func_0038D750(pvars + 0x60, 2, D_L01_001DCF84);
        D_L01_001DCF80 = func_0038DAB8(D_L01_001DCF80, 0.01f);
        ft = func_0038DAB8(D_L01_001DCF84, -0.02f);
        child = *(u8 **)(pvars + 0xC);
        fa = *(f32 *)(pvars + 0x90);
        q = *(u8 **)(child + 0x24);
        D_L01_001DCF84 = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        func_003C7C38(*(u8 **)(pvars + 0xC));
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
} Row_00337880;
typedef struct { u8 bytes[0xF0]; } Equip_00337880;
extern Hero_00337880 D_001A4BE0_00337880;
extern u8 D_001425C0[];
extern Equip_00337880 D_L01_002C5600[];
extern Row_00337880 D_L01_002B13E8[];
__asm__(".extern D_L01_001DCF94, 4");
extern s32 D_L01_001DCF94;
__asm__(".extern D_L01_001DCF98, 4");
extern s32 D_L01_001DCF98;
__asm__(".extern D_L01_001DCF9C, 4");
extern s32 D_L01_001DCF9C;
__asm__(".extern D_L01_001DCF90, 4");
extern f32 D_L01_001DCF90;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001E1890;
typedef struct {
    s128 pos[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long w70, w78, w80, w88;
} Packet_00337880;
/* Draws the wrench swing's trail while the pvars' trail age (+0x70) is non-zero: picks the
   colored segments and texture by swing animation and wrench row, ages the trail, fades it and
   submits one quad per segment. */
void func_L01_00337880(u8 *moby) {
    extern unsigned long func_00389598(s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_003D2DA0(void *, void *, s32);
    Packet_00337880 packet;
    u8 *vars;
    Row_00337880 *trail;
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
        if (D_001A4BE0_00337880.moby[0x42] != D_001A4BE0_00337880.moby[0x43] || D_001A4BE0_00337880.moby[0x42] == 0xFF) {
            *(f32 *)(vars + 0x70) = 0.0f;
            return;
        }
    }
    texture = D_L01_001DCF94;
    tint = D_L01_001DCF9C;
    kind = (D_L01_002C5600 + D_001425C0[9])->bytes[1];
    if (kind == 1) texture = 0x31;
    else if (kind == 2) goto texture39;
    else if (kind == 3) { texture39: texture = 0x39; }
    else if (kind == 4) goto texture41;
    else if (kind == 5) goto texture41;
    else if (kind == 6) { texture41: texture = 0x41; }
    else if (kind == 7 || D_001A4BE0_00337880.flag234 != 0) texture = 0x38;
    blend = D_L01_001DCF98;
    scale = 1.0f;
    alpha_scale = 1.0f;
    if (!((u32)(D_001A4BE0_00337880.moby[0x42] - 0x17) < 3 || D_001A4BE0_00337880.moby[0x42] == 0x28)) {
        state = *(s16 *)(vars + 0x78);
    } else {
        state = D_001A4BE0_00337880.moby[0x42];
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
        if ((D_L01_002C5600 + D_001425C0[9])->bytes[1] >= 7 || D_001A4BE0_00337880.flag234 != 0) {
            texture = 0xA;
        } else {
            texture = 0xC;
        }
        alpha_scale = 0.7f;
        scale = 1.25f;
        tint = 0x408080;
        blend = 2;
    }
    trail = &D_L01_002B13E8[group];
    seg0 = trail->selectors[0];
    seg1 = trail->selectors[1];
    seg2 = trail->selectors[2];
    seg3 = trail->selectors[3];
    if (*(f32 *)(vars + 0x70) == 1.0f) {
        *(s128 *)(vars + 0x00) = *(s128 *)(D_001A4BE0_00337880.moby + 0xC0);
        *(s128 *)(vars + 0x10) = *(s128 *)(D_001A4BE0_00337880.moby + 0xD0);
        *(s128 *)(vars + 0x20) = *(s128 *)(D_001A4BE0_00337880.moby + 0xE0);
        D_L01_001E1890 = D_L01_001DFB40;
    }
    now = D_L01_001DFB40;
    elapsed = now - D_L01_001E1890;
    if (elapsed <= 0) elapsed = 1;
    age = *(f32 *)(vars + 0x70) + (f32)elapsed * trail->rate;
    *(f32 *)(vars + 0x70) = age;
    D_L01_001E1890 = now;
    if ((f32)(trail->count * 2) <= age) {
        s32 st2 = D_001A4BE0_00337880.moby[0x42];
        if ((u32)(st2 - 0x17) >= 3 && st2 != 0x28) {
            *(f32 *)(vars + 0x70) = 0.0f;
        }
        return;
    }
    packet.w78 = func_00389598(texture);
    packet.w80 = 0xFF9000000260L;
    packet.w70 = 5;
    packet.w88 = ((long)blend << 2) | 0x8000000040L;
    *(s128 *)(vars + 0x30) = *(s128 *)(D_001A4BE0_00337880.moby + 0x10);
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
            func_0038CE20(&packet.pos[j], &trail->vertices[vertex], scale);
            uv = (f32 *)(((s16 (*)[4][2])trail->indices)[i][j][1] * 8 + (s32)trail->uv);
            k = D_L01_001DCF90;
            scroll = 1.0f - *(f32 *)(vars + 0x70) * trail->uv_rate;
            packet.uv[j][0] = (uv[0] - 0.5f) * k + 0.5f;
            packet.uv[j][1] = (uv[1] - 0.5f) * k + 0.5f + scroll;
        }
        func_003D2DA0(&packet, vars, 0);
    }
}
/* localdecomp:end func_L01_00337880 */

/* localdecomp:start func_L01_00337E10 */
/* The wrench object's animation: sequence 11 while the hero is in state 0x37, else from
   sequences 11, 19 and 18 back to 1. Both blends go through one helper that skips the call
   when the moby already plays the sequence; the current sequence comes from an int accessor
   narrowed to a byte, which is what leaves retail's `andi` and its copy of the raw value. */
extern u8 D_001A4BE0[];
extern void func_003C3A10(u8 *, s32, s32, s32);

static inline s32 seq_00337E10(u8 *moby)
{
    return moby[0x43];
}

static inline void blend_00337E10(u8 *moby, s32 seq, s32 start, s32 frames)
{
    if (moby[0x43] != seq) {
        func_003C3A10(moby, seq, start, frames);
    }
}

void func_L01_00337E10(u8 *moby)
{
    if (*(s32 *)(D_001A4BE0 + 0x25C4) == 0x37) {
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
extern void *D_L01_001EAA18[];
extern u8 *func_00382348(void *);
/* Returns 1 when the damage record of the moby the last line test hit has byte +9 equal to 1,
   else 0. It picks the wrench's second hit sound. */
s32 func_L01_00337EA8(void) {
    s32 sound = 0;
    u8 *record = 0;
    if (D_L01_001EAA18[0] != 0) {
        record = func_00382348(D_L01_001EAA18[0]);
    }
    if (record != 0) {
        sound = record[9] == 1;
    }
    return sound;
}
/* localdecomp:end func_L01_00337EA8 */

/* localdecomp:start func_L01_00337EF8 */
extern u8 *func_00382348(void *);
extern void *D_L01_001EAA18[];

/* Returns 1 when the moby the last line test hit has a damage record with flag 2 set (+0x1E),
   else 0. */
s32 func_L01_00337EF8(void) {
    Obj_003378A0 *record = ((Obj_003378A0 * (*)(s32))func_00382348)(((s32 *)&D_L01_001EAA18)[0]);
    if (record != 0 && (record->flags & 2)) return 1;
    return 0;
}
/* localdecomp:end func_L01_00337EF8 */

/* localdecomp:start func_L01_00337F38 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_337F38;

extern u8 D_001A4BE0[];
extern s32 func_L01_003303B8(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern void func_00382760(Vec_337F38 *out, f32 length, f32 yaw, f32 pitch);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(f32 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, Vec_337F38 *velocity,
                             f32 size, f32 start_size, f32 unk, s32 delay);

/* wrench_spark_burst: a burst of count flashes at position (wrench_sparks adds it in the jump
 * attack); with Giant Clank in a wrench attack state, an explosion instead. */
void func_L01_00337F38(f32 *position, s32 count)
{
    Vec_337F38 velocity;
    Vec_337F38 at;       /* unread */
    f32 size;
    f32 yaw;
    f32 pitch;
    s32 spin;
    s32 state;
    s32 i;
    u8 *hero = D_001A4BE0;

    if (*(s32 *)(hero + 0x234) != 0) { /* Giant Clank */
        state = *(s32 *)(hero + 0x25C4);
        /* the combo, 0x20, the grind attack, 0x72 and the jump attack: an explosion at S 0.5 */
        if (state == 0x13 || state == 0x20 || state == 0x2A || state == 0x72 || state == 0x14) {
            func_L01_003303B8(position, 0, 10, 10, 10, 20, 0, 1, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            return;
        }
    }
    for (i = 0; i < count; i++) {
        size = func_003824E0(0.1f, 2.0f);
        spin = func_00382468(2);
        if (spin == 0) {
            spin--;
        }
        yaw = func_00382538();
        pitch = func_003824E0(0.34906584f, 1.5358897f); /* 20 to 88 degrees up */
        func_00382760(&velocity, func_003824E0(0.05f, 0.1f), yaw, pitch);
        at = *(Vec_337F38 *)position; /* a copy retail makes and never reads */
        position[0] += func_L01_00443A18(0.0f, 0.15f);
        position[1] += func_L01_00443A18(0.0f, 0.15f);
        position[2] += func_L01_00443A18(0.0f, 0.15f);
        func_L01_0046B458(position, 25, 0x7F207F7F, 0, spin, &velocity, size * 0.1f, size, 0.003f, 0);
        func_L01_0046B458(position, 25, 0x7F7F7F7F, 1, -spin, &velocity, size * 0.07f, size * 0.7f, 0.003f, 0);
    }
}
/* localdecomp:end func_L01_00337F38 */

/* localdecomp:start func_L01_00338230 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; Vec_337F38 pos; } State_00338230;
extern State_00338230 D_L01_001EAA00;
extern Vec_337F38 D_L01_001EAA20;
extern Vec_337F38 D_L01_001E29C0;
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004660F8(void *, void *);
extern void func_L01_00466588(void *, void *, u32, u32, s32, s32, f32);
/* Sprays 20 sparks from the last line test's hit point, angled back towards the camera, then 10
   small flashes around it, and adds a spark burst when the swing is the jump attack. Purely
   visual. */
void func_L01_00338230(u8 *moby)
{
    Vec_337F38 velocity;
    Vec_337F38 position;
    f32 tilt, pitch, yaw;
    s32 i;
    f32 zero;
    f32 zero2;
    f32 spread;
    f32 jitter;
    State_00338230 *hit;

    vec_sub_ab(&velocity, &D_L01_001E29C0, &D_L01_001EAA20);
    tilt = -func_0038D160(func_0038CED8(&velocity), velocity.z);
    func_0038D160(velocity.x, velocity.y);
    for (i = 0; i < 20; i++) {
        zero = 0.0f;
        spread = 3.1415927f;
        pitch = func_0038DAB8(func_L01_00443A18(zero, spread), tilt);
        yaw = func_0038DAB8(func_L01_00443A18(zero, spread), tilt);
        func_00382760(&velocity, 0.2f, yaw, pitch);
        func_0038CE20(&position, &velocity, func_003824E0(1.0f, 3.0f));
        vec_add_ab(&position, &position, &D_L01_001EAA20);
        func_L01_004660F8(&position, &velocity);
    }
    hit = &D_L01_001EAA00;
    for (i = 0; i < 10; i++) {
        zero2 = 0.0f;
        jitter = 0.1f;
        spread = 3.1415927f;
        position.x = hit->pos.x + func_L01_00443A18(zero2, jitter);
        position.y = hit->pos.y + func_L01_00443A18(zero2, jitter);
        position.z = hit->pos.z + func_L01_00443A18(zero2, jitter);
        pitch = func_0038DAB8(func_L01_00443A18(zero2, spread), tilt);
        yaw = func_0038DAB8(func_L01_00443A18(zero2, spread), tilt);
        func_00382760(&velocity, 0.05f, yaw, pitch);
        func_L01_00466588(&position, &velocity, 0x4F007FFF, 0x1FFFFFFF, func_00382498(8, 17), 1, 20000.0f);
    }
    if (*(s16 *)(*(u8 **)(moby + 0x68) + 0x78) == 40) func_L01_00337F38((f32 *)&D_L01_001EAA20, 10);
}
/* localdecomp:end func_L01_00338230 */

/* localdecomp:start func_L01_003384B0 */
extern u8 D_00142CBA[];
extern u8 *D_L01_001E0028;
typedef struct { u8 pad[0x25C0]; void *hero; } Hero_003384B0;
extern Hero_003384B0 D_001A4BE0_003384B0;
__asm__(".extern D_001A4BE0_003384B0,16");
/* Sweeps the moby list for things within 2.7 units of the wrench (10 with D_00142CBA set): class
   category 19 mobys are sent to the hero and other pickups are collected, stopping at the first
   one taken. */
void func_L01_003384B0(u8 *wrench) {
    extern f32 func_0038CF00(void *,void *);
    extern s32 func_L01_002F8D40(void *,void *,s32,f32,f32);
    extern s32 func_L01_0044AF68(void *);
    extern s32 func_L01_0030F4E8(void *);
    u8 *moby;
    f32 range=2.7f;
    if (D_00142CBA[0]) range=10.0f;
    moby=D_L01_001E0028;
    if (moby) do {
        s32 taken;
        s32 state=moby[0x20];
        if (state==254) break;
        if (state==253) break;
        if (moby && *(u8 **)(moby+0x24) && (*(u8 **)(moby+0x24))[0x46]==19) {
            if (func_0038CF00(moby+0x10,wrench+0x10)<range) {
                taken=func_L01_002F8D40(moby,D_001A4BE0_003384B0.hero,0,func_003824E0(-30.0f,30.0f)*0.017453292f,0.0f);
            } else goto next;
        } else {
            if (!func_L01_0044AF68(moby)) goto next;
            if (func_0038CF00(moby+0x10,wrench+0x10)<range) taken=func_L01_0030F4E8(moby);
            else goto next;
        }
        if (taken) break;
    next:
        moby=*(u8 **)(moby+0x28);
    } while (moby);
}
/* localdecomp:end func_L01_003384B0 */

/* localdecomp:start func_L01_00338628 */
extern u8 D_001A4BE0[];
extern f32 func_0038D160(f32 y, f32 x);
extern f32 func_0038DBA0(f32 a, f32 b);
extern f32 func_0038CEA8(void *v);
extern void func_0038CF68(void *out, void *in, f32 s);

/* wrench_line_shorten: shortens a line from the hero by its angle off his facing (hero yaw at
 * D_001A4BE0 + 0x98): full length at 0, down to 70% at 105 degrees and beyond. */
void func_L01_00338628(f32 *line)
{
    f32 shorten_at = 1.8325957f; /* 105 degrees */
    f32 out_yaw;
    f32 off;

    out_yaw = func_0038D160(line[0], line[1]);
    off = func_0038DBA0(*(f32 *)(D_001A4BE0 + 0x98), out_yaw);
    if (shorten_at < off) {
        off = shorten_at;
    }
    /* 0.3: the most it shortens by */
    func_0038CF68(line, line, func_0038CEA8(line) * ((shorten_at - off) / shorten_at * 0.3f + 0.7f));
}
/* localdecomp:end func_L01_00338628 */
