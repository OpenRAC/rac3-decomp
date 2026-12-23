#include "common.h"

typedef struct {
    u8 pad0[0x44];
    s32 ids[3];
} Grp_003326D8;

typedef struct { u8 pad[0x44]; s32 ids[3]; } Grp_00332298;

/* declared by functions of L07_00332098.c, which this file was cut from */
extern s32 func_L07_00333B90(void);
extern s32 func_L07_00333BF8(u8 *);
extern u16 *D_L07_0021C020[];
extern void func_L07_00333D40(s32 a, u8 *e);
extern u8 *func_L07_00333B20(u8 *);
typedef struct {
    u8 pad0[0x8A];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} T_332848;
extern u8 D_001425C0[];
extern T_332848 D_L07_002C72C0[];
typedef struct {
    u16 h;
    u16 pad;
} Half_00332958;
extern Half_00332958 D_001427F0[];

/* localdecomp:start func_L07_00332F90 */
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
} Vec_00332F90;

typedef struct {
    f32 x;
    f32 y;
} Pos_00332F90;

extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);

/* Adjusts a turn angle near the arena wall: if the point is more than 24.8 units from the
   controller, turns further by up to a quarter circle, in proportion to the excess over 10
   units, away from the side the moby is on. Returns the new turn. */
f32 func_L07_00332F90(u8 *controller, u8 *moby, u8 *point, f32 turn) {
    Vec_00332F90 *centre = (Vec_00332F90 *)controller;
    Vec_00332F90 *mover = (Vec_00332F90 *)moby;
    Pos_00332F90 *goal = (Pos_00332F90 *)point;
    f32 distance = func_0038CF38(controller + 0x10, point);
    f32 strength;
    f32 moby_bearing;
    f32 point_bearing;
    f32 side;

    if (24.8f < distance) {
        strength = (distance - 24.8f) / 10.0f;
        if (1.0f < strength)
            strength = 1.0f;
        else if (strength < 0.0f)
            strength = 0.0f;

        moby_bearing = func_0038D160(mover->x - centre->x, mover->y - centre->y);
        point_bearing = func_0038D160(goal->x - centre->x, goal->y - centre->y);
        side = func_0038DB00(point_bearing, moby_bearing);
        return func_0038DAB8(turn, strength * (0.0f < side ? 1.5707964f : -1.5707964f));
    }
    return turn;
}
/* localdecomp:end func_L07_00332F90 */

/* localdecomp:start func_L07_003330E8 */
extern f32 func_L07_00333858(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);

/* Returns the turn from the target heading that takes a moby past an obstacle: whichever of the
   two tangents to the obstacle's collision circle is closer to the wanted heading. */
f32 func_L07_003330E8(u8 *moby, u8 *obstacle, f32 target_heading, f32 wanted_heading) {
    f32 radius = func_L07_00333858(obstacle);
    f32 distance = func_0038CF38(moby + 0x10, obstacle + 0x10) - radius;
    f32 dy, dx, bearing, half_width, heading_left, heading_right, left_error, right_error, chosen;

    if (distance < 0.0f)
        distance = 0.0f;
    dx = *(f32 *)(obstacle + 0x10) - *(f32 *)(moby + 0x10);
    dy = *(f32 *)(obstacle + 0x14) - *(f32 *)(moby + 0x14);
    bearing = func_0038D160(dx, dy);
    half_width = func_0038D160(distance, radius);
    heading_right = func_0038DB00(bearing, half_width);
    heading_left = func_0038DAB8(bearing, half_width);
    right_error = func_0038DBA0(wanted_heading, heading_right);
    left_error = func_0038DBA0(wanted_heading, heading_left);
    do {
    } while (0);
    chosen = heading_right;
    if (!(right_error < left_error))
        chosen = heading_left;
    return func_0038DB00(chosen, target_heading);
}
/* localdecomp:end func_L07_003330E8 */

/* localdecomp:start func_L07_00333200 */
extern u8 *D_L07_001E8C18[];
extern void func_L07_00332A90(u8 *);
extern s32 func_003FBBB0(u8 *, u8 *, s32, u8 *, s32);
extern f32 func_L01_0040E570(u8 *, u8 *);
extern void func_L07_00332BE0(u8 *);
extern s32 func_L07_00333878(u8 *);

/* Returns whether a moby may go straight to a point: no obstacle blocks the line and the point
   is within 24.8 units of the controller. */
s32 func_L07_00333200(u8 *controller, u8 *moby, u8 *point) {
    s32 clear;

    func_L07_00332A90(controller);
    clear = 1;
    if (func_003FBBB0(moby + 0x10, point, 9, moby, 0) != 0) {
        if (D_L07_001E8C18[0] != 0 && func_L07_00333878(D_L07_001E8C18[0]) != 0)
            clear = 0;
    }
    func_L07_00332BE0(controller);
    if (615.04f < func_L01_0040E570(controller + 0x10, point))
        clear = 0;
    return clear;
}
/* localdecomp:end func_L07_00333200 */

/* localdecomp:start func_L07_003332B8 */
extern void func_003C2880(void *);
/* Removes the moby if it is one of classes 0xABE (cone wave), 0x19F3, 0x1A9F or 0x1C81. Used as
   the fallback when cleaning up after a challenge. */
void func_L07_003332B8(u8 *moby) {
    switch (*(s16 *)(moby + 0xAA)) {
    case 0xABE:
    case 0x19F3:
    case 0x1A9F:
    case 0x1C81:
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L07_003332B8 */

/* localdecomp:start func_L07_00333310 */
extern s32 D_L07_001DEF40[1];
extern s32 func_L07_00333AB8(u8 *);
extern s32 func_L07_00333D20(void *);
extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);

/* Looks for a new target for an arena enemy when it has none, its target is gone, force is set,
   or on frames picked by the mask in its group block. */
void func_L07_00333310(void *moby, u8 *target_info, u8 *block, s32 team, u8 force) {
    s32 search = 0;
    s32 frame;

    if (*(s16 *)(target_info + 0x14) != 1 ||
        func_L07_00333AB8(*(void **)(target_info + 0x10)) != 0 || force != 0) {
        search = 1;
    }
    frame = D_L07_001DEF40[0];
    if (((((s32)moby >> 8) ^ frame) & *(u8 *)(block + 0x1F)) == 0) {
        search = 1;
    }
    if (search) {
        func_L01_00456C98(moby, 0.0f, 0.0f, 1.0f,
                           func_L07_00333D20(*(void **)block), 0, 1, 0, 0, team,
                           0, 0, 0);
    }
}
/* localdecomp:end func_L07_00333310 */

/* localdecomp:start func_L07_003333F8 */
/* Adds damage dealt to an enemy, given its health before and after, to the controller's totals,
   and counts a kill when the health after is zero or less. */
void func_L07_003333F8(void *controller, f32 health_before, f32 health_after) {
    f32 damage;
    void *pvars;

    if (!(health_before <= health_after)) {
        pvars = *(void **)((u8 *)controller + 0x68);
        damage = health_before - health_after;
        *(f32 *)((u8 *)pvars + 0xC0) = (f32) ((*(f32 *)((u8 *)pvars + 0xC0)) + damage);
        *(f32 *)((u8 *)pvars + 0xC4) = (f32) ((*(f32 *)((u8 *)pvars + 0xC4)) + damage);
        if (health_after <= 0.0f) {
            *(s32 *)((u8 *)pvars + 0xC8) = (s32) ((*(s32 *)((u8 *)pvars + 0xC8)) + 1);
            *(f32 *)((u8 *)pvars + 0xCC) = (f32) ((*(f32 *)((u8 *)pvars + 0xCC)) + 1.0f);
        }
    }
}
/* localdecomp:end func_L07_003333F8 */

/* localdecomp:start func_L07_00333460 */
extern u8 D_L07_002B0D40[];

/* Returns a challenge's objective record for a round. A challenge with one record for all rounds
   ignores the round; with per-round records, round -1 returns 0. */
s32 func_L07_00333460(s32 challenge, s32 round) {
    void *entry;

    entry = (challenge * 0x10) + D_L07_002B0D40;
    if ((*(u8 *)((u8 *)entry + 0xC)) != 0) {
        if (round == -1) {
            return 0;
        }
        return (*(s32 *)((u8 *)entry + 8)) + (round * 0xC);
    }
    return (*(s32 *)((u8 *)entry + 8));
}
/* localdecomp:end func_L07_00333460 */

/* localdecomp:start func_L07_003334A8 */
typedef struct { s32 ids[4]; } Ids_003334A8;
typedef struct { u8 pad0; u8 level; u8 pad2[0x82]; u16 h84; u8 pad86[0x6A]; } Row_003334A8;
extern s32 D_L07_001DF458_003334A8;
extern u8 *D_L07_001DF41C_003334A8;
extern Ids_003334A8 D_L07_001DD108;
__asm__(".extern D_L07_001DD108, 16");
__asm__(".extern D_L07_001DF458_003334A8, 4");
__asm__(".extern D_L07_001DF41C_003334A8, 16");
/* Returns 1 once a forced weapon has been useless for a while: out of ammo for more than a
   delay, and for some weapons only after what they placed or spawned is gone. The delay and the
   classes checked depend on the item and its level. */
s32 func_L07_003334A8(u8 *controller, s32 item) {
    extern s32 func_L07_003670F0(void);
    extern s32 func_L07_003337A8(s32 *);
    u8 *pvars=*(u8 **)(controller+0x68);
    s32 check;
    s32 delay;
    Ids_003334A8 classes;
    if (((Row_003334A8 *)D_L07_002C72C0)[D_001425C0[item]].h84==0 && item!=0x87) return 0;
    if (((s32 *)D_001427F0)[item]>0) {
        *(s16 *)(pvars+0xB6)=0;
        return 0;
    }
    check=0;
    classes=D_L07_001DD108;
    delay=100;
    switch(item) {
    case 0x7F: {
        s32 level=((Row_003334A8 *)D_L07_002C72C0)[D_001425C0[0x7F]].level;
        delay=150;
        if(level>=3) {
            classes.ids[0]=0x307;
            check=2;
            if(level>=4) classes.ids[1]=0x1CB8;
        } else check=1;
        break;
    }
    case 0x47: check=1; delay=137; break;
    case 0x87: {
        u16 *member;
        u8 *moby;
        if(controller[0x20]!=6 || func_L07_003670F0()) {
            *(s16 *)(pvars+0xB6)=0;
            return 0;
        }
        
        for(member=D_L07_0021C020[*(s32 *)(pvars+0x34)]; (*(s32 *)(pvars+0x34)&255)!=255 && *(s32 *)(pvars+0x34)<=D_L07_001DF458_003334A8 && member && ((s16)member[-1]>=0 || member==D_L07_0021C020[*(s32 *)(pvars+0x34)]); member++) {
            moby=D_L07_001DF41C_003334A8+((*member&0x7FFF)<<8);
            if(!moby) break;
            if(moby[0x20]!=1) {
                *(s16 *)(pvars+0xB6)=0;
                return 0;
            }
        }
        check=2;
        if(((Row_003334A8 *)D_L07_002C72C0)[D_001425C0[0x87]].level>=4) classes.ids[0]=0x1893;
        else classes.ids[0]=0x1872;
        break;
    }
    case 0x4F: check=2; classes.ids[0]=0x1867; break;
    case 0x5F: check=2; classes.ids[0]=0x186B; break;
    case 0x8F: return 0;
    }
    /* 0 fails at once, 1 after the delay, 2 after the delay once no moby of the listed classes
       is left. */
    switch(check) {
    case 0: return 1;
    case 2: if(func_L07_003337A8(classes.ids)) return 0;
    case 1:
        if(++*(s16 *)(pvars+0xB6)>delay) return 1;
        break;
    }
    return 0;
}
/* localdecomp:end func_L07_003334A8 */

/* localdecomp:start func_L07_003337A8 */
extern u8 *D_L07_001DF428_003337A8 __asm__("D_L07_001DF428");
__asm__(".extern D_L07_001DF428, 16");

/* Returns 1 if a moby above height 700 and not being removed has one of up to four class numbers
   (-1 ends the list). */
s32 func_L07_003337A8(s32 *classes) {
    u8 *moby;
    s32 i;

    for (moby = D_L07_001DF428_003337A8; moby != 0; moby = *(u8 **)(moby + 0x28)) {
        if (*(f32 *)(moby + 0x14) > 700.0f && moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
            s32 oclass = *(s16 *)(moby + 0xAA);

            for (i = 0; i < 4 && classes[i] != -1; i++) {
                if (classes[i] == oclass) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003337A8 */

/* localdecomp:start func_L07_00333858 */
/* Returns a moby's collision radius: the radius in its collision data times its scale, divided
   by 1024. */
f32 func_L07_00333858(void *moby) {
    return (*(f32 *)((u8 *)((*(void **)((u8 *)moby + 0x98))) + 0x2C)) * (*(f32 *)((u8 *)moby + 0x2C)) * 0.0009765625f;
}
/* localdecomp:end func_L07_00333858 */

/* localdecomp:start func_L07_00333878 */
/* Returns 1 for the obstacle classes 0x1C91, 0x1CC4 and 0x1D4C. */
s32 func_L07_00333878(u8 *moby) {
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1C91:
    case 0x1CC4:
    case 0x1D4C:
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00333878 */

/* localdecomp:start func_L07_003338C0 */
typedef struct { s32 f0; u8 *f4; s32 f8; s32 fC; } S_003338C0;
extern S_003338C0 D_L07_002B0D40_003338C0[];
/* Returns 1 if the record of the given challenge and round has a boss. */
s32 func_L07_003338C0(s32 challenge, s32 round) {
    u8 *bosses = D_L07_002B0D40_003338C0[challenge].f4 + round * 12 + 9;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (bosses[i] != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003338C0 */

/* localdecomp:start func_L07_00333918 */
/* Returns the enemy group block inside an arena enemy's pvars, at an offset that depends on its
   class, or 0 for other classes. */
u8 *func_L07_00333918(u8 *moby) {
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1769:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x195E:
        return *(u8 **)(moby + 0x68) + 0x270;
    case 0x19BD:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x19BE:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x19D2:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x1A18:
        return *(u8 **)(moby + 0x68) + 0x190;
    case 0x1A1C:
        return *(u8 **)(moby + 0x68) + 0x190;
    case 0x1A1F:
        return *(u8 **)(moby + 0x68) + 0x190;
    case 0x1D88:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x1D89:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x1D8A:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x1D8B:
        return *(u8 **)(moby + 0x68) + 0x240;
    case 0x1D8C:
        return *(u8 **)(moby + 0x68) + 0x270;
    }
    return 0;
}
/* localdecomp:end func_L07_00333918 */

/* localdecomp:start func_L07_00333A18 */
/* Returns 1 if the moby's class is one of the arena enemy classes that have a group block. */
s32 func_L07_00333A18(void *moby) {
    s16 oclass;

    oclass = *(s16 *)((u8 *)moby + 0xAA);
    switch (oclass) {
    case 0x19D2:
    case 0x195E:
    case 0x1769:
    case 0x19BD ... 0x19BE:
    case 0x1A18:
    case 0x1A1C:
    case 0x1A1F:
    case 0x1D88 ... 0x1D8C:
        return 1;
    default:
        return 0;
    }
}
/* localdecomp:end func_L07_00333A18 */

/* localdecomp:start func_L07_00333AB8 */
/* Returns 1 if a target is gone: a group enemy in moby state 1, or any other moby that is null
   or being removed. */
s32 func_L07_00333AB8(u8 *target) {
    s32 gone;
    if (func_L07_00333A18(target) != 0) {
        return target[0x20] == 1;
    }
    gone = 0;
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD) {
        gone = 1;
    }
    return gone;
}
/* localdecomp:end func_L07_00333AB8 */

/* localdecomp:start func_L07_00333B20 */
/* Returns the pvars block of an obstacle moby, or 0 for other classes. */
u8 *func_L07_00333B20(u8 *moby) {
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1C91:
    case 0x1CC4:
    case 0x1D4C:
        return *(u8 **)(moby + 0x68);
    }
    return 0;
}
/* localdecomp:end func_L07_00333B20 */

/* localdecomp:start func_L07_00333B68 */
/* Returns the pvars block of an enemy spawner (classes 0x19E7 and 0x1CF6), or 0. */
s32 func_L07_00333B68(void *moby) {
    s16 oclass;

    oclass = *(s16 *)((u8 *)moby + 0xAA);
    if ((oclass == 0x19E7) || (oclass == 0x1CF6)) {
        return (*(s32 *)((u8 *)moby + 0x68));
    }
    return 0;
}
/* localdecomp:end func_L07_00333B68 */

/* localdecomp:start func_L07_00333B90 */
extern u8 *D_L07_001DF428;

/* Counts the live class 0xCDB mobys above height 750, probably the items handed out by the item
   machines. */
s32 func_L07_00333B90(void) {
    u8 *moby = D_L07_001DF428;
    s32 count = 0;

    while (moby != 0) {
        if (*(s16 *)(moby + 0xAA) == 0xCDB && moby[0x20] < 0xFE && *(f32 *)(moby + 0x14) > 750.0f) {
            count++;
        }
        moby = *(u8 **)(moby + 0x28);
    }
    return count;
}
/* localdecomp:end func_L07_00333B90 */

/* localdecomp:start func_L07_00333BF8 */
extern u8 *D_L07_001DF41C_00333BF8;
extern s32 func_L07_003A3B40(u8 *p);

/* Returns 1 if any of the eight item machines has status 1, its alternative item being the one
   out. */
s32 func_L07_00333BF8(u8 *controller) {
    s32 *machine = (s32 *)(*(u8 **)(controller + 0x68) + 0x50);
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_L07_003A3B40(D_L07_001DF41C_00333BF8 + (*machine << 8)) == 1) {
            return 1;
        }
        machine++;
    }
    return 0;
}
/* localdecomp:end func_L07_00333BF8 */

/* localdecomp:start func_L07_00333C70 */
extern s32 D_L07_001DF600[2];
extern u8 D_L07_0021DB38[];
extern void func_0038CB78(void *, s32, s32);

/* If the next of two slots at D_L07_001DF600 is free, stores the moby there and clears its
   0x270-byte buffer; then advances the count in pvars. */
void func_L07_00333C70(u8 *controller, s32 moby) {
    u8 *pvars = *(u8 **)(controller + 0x68);
    s32 slot = pvars[0xA9];

    if (D_L07_001DF600[slot] == 0) {
        D_L07_001DF600[slot] = moby;
        func_0038CB78(&D_L07_0021DB38[slot * 0x270], 0, 0x270);
    }
    pvars[0xA9] = pvars[0xA9] + 1;
}
/* localdecomp:end func_L07_00333C70 */

/* localdecomp:start func_L07_00333CE0 */
/* from rac4-decomp's func_005011A8, renamed, constants adapted */
s32 func_L07_00333CE0(void *controller, s32 index) {
    u8 *pvars = *(u8 **)((u8 *)controller + 104);
    return *(s32 *)(pvars + (index << 2) + 0x1c);
}
/* localdecomp:end func_L07_00333CE0 */

/* localdecomp:start func_L07_00333CF8 */
typedef struct { u8 pad[0x38]; s32 a[1]; } S_00333CF8;
extern u8 *D_L07_001DF41C_00333CF8;
/* Returns the moby of lone enemy arg1. */
u8 *func_L07_00333CF8(void *controller, s32 index) {
    S_00333CF8 *pvars = *(S_00333CF8 **)((u8 *)controller + 0x68);
    return D_L07_001DF41C_00333CF8 + (pvars->a[index] << 8);
}
/* localdecomp:end func_L07_00333CF8 */

/* localdecomp:start func_L07_00333D20 */
/* Returns the controller's word at pvars+0x78, which enemies pass to their target search, or -1
   while it is in state 8. */
s32 func_L07_00333D20(void *controller) {
    u8 *pvars = *(u8 **)((u8 *)controller + 0x68);
    if (*((u8 *)controller + 0x20) == 8) {
        return -1;
    }
    return *(s32 *)(pvars + 0x78);
}
/* localdecomp:end func_L07_00333D20 */

/* localdecomp:start func_L07_00333D40 */
/* Calls the callback with the moby, if both are non-null. */
void func_L07_00333D40(s32 callback, u8 *moby) {
    if (callback != 0 && moby != 0) {
        ((void (*)(u8 *))callback)(moby);
    }
}
/* localdecomp:end func_L07_00333D40 */

/* localdecomp:start func_L07_00333D70 */
/* Picks an index in [start, start + count) by weight: returns the first whose running total of p
   exceeds limit, or -1. */
s32 func_L07_00333D70(u8 *weights, s32 roll, s32 count, s32 start) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        total += weights[start + i];
        if (roll < total)
            return start + i;
    }
    return -1;
}
/* localdecomp:end func_L07_00333D70 */

/* localdecomp:start func_L07_00333DB8 */
extern u16 *D_L07_0021C020[];
extern s32 D_L07_001DF458_00333DB8;
extern u8 *D_L07_001DF41C_00333DB8;
extern f32 D_L07_001E1EC0[];
extern u8 *func_L07_00333918(u8 *);
extern u8 *func_L01_00449020(u8 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L03_0032FB70(f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
/* Sets the angle an enemy should take around its target, in its group block. It limits how far
   it may circle each way so it stays inside the arena wall and spaced from group members of its
   class with the same target and token state; it prefers the camera's yaw when that is in reach,
   else the middle of the gap. Returns the two limits (2 pi when unlimited). */
void func_L07_00333DB8(u8 *controller, u8 *moby, f32 wall_margin, f32 *out_left, f32 *out_right) {
    u8 *block = func_L07_00333918(moby);
    f32 left = 100.0f;
    u8 *target_info = func_L01_00449020(moby);
    f32 right = 100.0f;
    f32 bearing, distance, x, y;
    u16 *q;
    u8 *other, *other_block, *other_target_info;
    if (*(u8 **)(target_info + 0x10) != 0) {
        f32 angle = func_0038D160(*(f32 *)(moby + 0x10) - *(f32 *)target_info, *(f32 *)(moby + 0x14) - *(f32 *)(target_info + 4));
        *(f32 *)(block + 0x10) = angle;
        bearing = func_L03_0032FB70(angle);
        if (wall_margin > 0.0f) {
            distance = 24.8f - func_0038CF38(controller + 0x10, target_info);
            if (distance < wall_margin) {
                f32 d, ang;
                u8 *p = *(u8 **)(target_info + 0x10);
                ang = func_0038D160(*(f32 *)(controller + 0x10) - *(f32 *)(p + 0x10), *(f32 *)(controller + 0x14) - *(f32 *)(p + 0x14));
                distance = distance / wall_margin * 1.5707964f + 1.5707964f;
                d = func_0038DB00(*(f32 *)(block + 0x10), func_0038DAB8(ang, distance));
                if (d < 0.0f) right = func_L03_0032FB70(-d);
                else right = 0.0f;
                d = func_0038DB00(*(f32 *)(block + 0x10), func_0038DB00(ang, distance));
                if (d > 0.0f) left = func_L03_0032FB70(d);
                else left = 0.0f;
            }
        }
        if (moby[0x21] != 0xFF) {
            for (q = D_L07_0021C020[moby[0x21]];
                 moby[0x21] != 0xFF && moby[0x21] <= D_L07_001DF458_00333DB8 && q != 0 &&
                 ((s16)q[-1] >= 0 || q == D_L07_0021C020[moby[0x21]]); q++) {
                other = D_L07_001DF41C_00333DB8 + ((*q & 0x7FFF) << 8);
                if (other == 0) break;
                if (other == moby || *(s16 *)(other + 0xAA) != *(s16 *)(moby + 0xAA)) continue;
                other_block = func_L07_00333918(other);
                other_target_info = func_L01_00449020(other);
                if (block[0x1C] == other_block[0x1C] && *(u8 **)(target_info + 0x10) == *(u8 **)(other_target_info + 0x10)) {
                    f32 d = bearing - func_L03_0032FB70(*(f32 *)(other_block + 0x10));
                    x = func_L03_0032FB70(d);
                    y = func_L03_0032FB70(-d);
                    if (x < left) left = x;
                    if (y < right) right = y;
                }
            }
        }
        if (left > 10.0f) {
            if (out_left) *out_left = 6.2831855f;
            if (out_right) *out_right = 6.2831855f;
            *(f32 *)(block + 0x14) = *(f32 *)(block + 0x10);
        } else {
            if (out_left) *out_left = left;
            if (out_right) *out_right = right;
            if (func_L03_0032FB70(bearing - func_L03_0032FB70(D_L07_001E1EC0[6])) < left) *(f32 *)(block + 0x14) = D_L07_001E1EC0[6];
            else *(f32 *)(block + 0x14) = func_0038DAB8(*(f32 *)(block + 0x10), (right - left) * 0.5f);
        }
    }
}
/* localdecomp:end func_L07_00333DB8 */
