#include "common.h"

/* localdecomp:start func_L39_0055D7F8 */
/* Returns 1 when the moby's class is 0x107E. */
s32 func_L39_0055D7F8(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x107e;
}
/* localdecomp:end func_L39_0055D7F8 */

/* localdecomp:start func_L39_0055D808 */
/* Returns 1 when the moby's class is 0xCBE (Base Light). */
s32 func_L39_0055D808(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0xCBE;
}
/* localdecomp:end func_L39_0055D808 */

/* localdecomp:start func_L39_0055D818 */
/* Returns 1 when the moby's class is 0x1A47 (Siege node column). */
s32 func_L39_0055D818(u8 *moby) {
    return *(s16 *)(moby + 0xAA) == 0x1A47;
}
/* localdecomp:end func_L39_0055D818 */

/* localdecomp:start func_L39_0055D828 */
typedef struct E_0055D828 {
    u8 pad0[0x34];
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 w98;
} E_0055D828;

typedef struct P_0055D828 {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x44 - 0x14];
    u16 h44;
} P_0055D828;

typedef struct R_0055D828 {
    s32 w0;
    s32 w4;
    s32 w8;
} R_0055D828;

typedef struct Q_0055D828 {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x200 - 0x36];
    u32 w200;
    s32 w204;
    s32 w208;
    u8 pad20C[0x220 - 0x20C];
    s32 w220;
    s32 w224;
    u8 pad228[0x24C - 0x228];
    s32 w24C;
    u8 pad250[0x258 - 0x250];
    E_0055D828 *p258;
} Q_0055D828;

typedef struct S_0055D828 {
    u8 pad0[0x24];
    P_0055D828 *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    Q_0055D828 *p68;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;
} S_0055D828;

extern s32 D_001A5DF8[];
__asm__(".extern D_L39_0024112C, 16");
extern s32 D_L39_0024112C;
__asm__(".extern D_L39_0024BF5C_0055D828, 16");
extern u8 *D_L39_0024BF5C_0055D828;
extern void func_L39_005F2FF8(void *, s32);
extern s32 func_L39_0055D808(u8 *);
extern s32 func_L39_0055D818(u8 *);

/* Puts a turret back to its fresh state: shows the base, hides the head, stops their sounds,
   clears the target and damage slot, restores health and schedules the next think in 50 frames. */
void func_L39_0055D828(S_0055D828 *turret) {
    P_0055D828 *pclass = turret->p24;
    Q_0055D828 *vars = turret->p68;
    s32 next_think;
    R_0055D828 *target = (R_0055D828 *)((u8 *)vars + 0x200);

    turret->h34 &= 0xFFBE;
    turret->h34 |= pclass->h44 & 0x1000;
    turret->w98 = pclass->w10;
    vars->p258->h34 |= 0x41;
    vars->p258->h34 &= 0xEFFF;
    vars->p258->w98 = 0;
    func_L39_005F2FF8(vars->p258, 1);
    turret->bA8 = 0xFF;
    target->w4 = 0;
    next_think = D_L39_0024112C + 0x32;
    target->w8 = D_001A5DF8[0];
    vars->w200 = 0xFFFFFFFF;
    vars->w224 = next_think;
    vars->w220 = 0;
    vars->f30 = vars->h34;
    if (vars->w24C >= 0) {
        if (func_L39_0055D808(D_L39_0024BF5C_0055D828 + (vars->w24C << 8)) == 0) {
            func_L39_0055D818(D_L39_0024BF5C_0055D828 + (vars->w24C << 8));
        }
    }
}
/* localdecomp:end func_L39_0055D828 */

/* localdecomp:start func_L39_0055D948 */
typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x43 - 0x36];
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x68 - 0x4C];
    u8 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
} Obj_0055D948;

typedef struct {
    u8 pad0[0x230];
    s32 f230;
    u8 pad234[0x258 - 0x234];
    Obj_0055D948 *f258;
} Aux_0055D948;

extern u16 *D_L39_002927E0[];
__asm__(".extern D_L39_0024BF5C, 16");
struct E_0055DB18;
extern struct E_0055DB18 *D_L39_0024BF5C;
extern s32 D_L39_0024BF98;
__asm__(".extern D_L39_0024BF98_b, 16");
extern s32 D_L39_0024BF98_b;
extern void func_L39_005F2FF8(void *, s32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
struct S_0055D828;
extern void func_L39_0055D828(struct S_0055D828 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Restores the turrets of one moby group: hides each and its head, then resets it and returns it
   to its idle state, or leaves it waiting in state 9 while something occupies its spot. */
void func_L39_0055D948(s32 group) {
    u16 *entry;
    u8 group_byte;
    Obj_0055D948 *turret;
    Aux_0055D948 *vars;

    if (group == 0xFF) {
        return;
    }
    entry = D_L39_002927E0[group];
    group_byte = group;
    if (group_byte == 0xFF) {
        return;
    }
    if (D_L39_0024BF98_b < group) {
        return;
    }
    if (entry == 0) {
        return;
    }
    do {
        turret = (Obj_0055D948 *)((u8 *)D_L39_0024BF5C + ((*entry & 0x7FFF) << 8));
        if (turret == 0) {
            return;
        }
        turret->f34 = (turret->f34 | 0x41) & 0xEFFF;
        turret->f98 = 0;
        vars = (Aux_0055D948 *)turret->f68;
        func_L39_005F2FF8(turret, 1);
        if (vars->f258 != 0) {
            vars->f258->f34 |= 0x41;
            vars->f258->f34 &= 0xEFFF;
            vars->f258->f98 = 0;
            func_L39_005F2FF8(vars->f258, 1);
        }
        if (func_003D4D00((u8 *)turret + 0x10, 1, 0, 0, 0.75f) == 0) {
            func_L39_0055D828((struct S_0055D828 *)turret);
            if (vars->f230 != 0) {
                func_L01_004450F0(turret, 3, -1);
            } else {
                if (turret->f43 != 0) {
                    func_003C3A10(turret, 0, 0, 1);
                }
                turret->f48 = 1.0f;
                func_L01_004450F0(turret, 1, -1);
            }
        } else {
            func_L01_004450F0(turret, 9, -1);
        }
        entry++;
        if (group_byte == 0xFF) {
            break;
        }
        if (D_L39_0024BF98 < group) {
            break;
        }
        if (entry == 0) {
            break;
        }
    } while ((s16)entry[-1] >= 0 || entry == D_L39_002927E0[group]);
}
/* localdecomp:end func_L39_0055D948 */

/* localdecomp:start func_L39_0055DB18 */
typedef struct T_0055DB18 {
    u8 pad[0x88];
    s32 w88[8];
    s32 wA8[8];
} T_0055DB18;
typedef struct Q_0055DB18 {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0xC];
    s32 f2C;
} Q_0055DB18;
typedef struct E_0055DB18 {
    u8 pad[0x68];
    Q_0055DB18 *f68;
    u8 pad2[0x100 - 0x6C];
} E_0055DB18;
typedef struct S_0055DB18 {
    u8 pad[0x24C];
    s32 f24C;
} S_0055DB18;
__asm__(".extern D_L39_0024BF5C, 16");
extern E_0055DB18 *D_L39_0024BF5C;
extern T_0055DB18 *D_L39_00352B4C[];
extern s32 func_L39_0055D808(u8 *);
extern s32 func_L39_0055D818(u8 *);

/* Returns the team of a turret from the moby it is linked to (pvars +0x24C): a Base Light's
   fixed team or a Siege node column's owner, or -1 with no usable link. */
s32 func_L39_0055DB18(S_0055DB18 *vars)
{
    s32 team = -1;
    if (vars->f24C >= 0) {
        if (func_L39_0055D808((u8 *)&D_L39_0024BF5C[vars->f24C])) {
            team = D_L39_00352B4C[0]->w88[D_L39_0024BF5C[vars->f24C].f68->f1C];
        } else if (func_L39_0055D818((u8 *)&D_L39_0024BF5C[vars->f24C])) {
            team = D_L39_00352B4C[0]->wA8[D_L39_0024BF5C[vars->f24C].f68->f2C];
        }
    }
    return team;
}
/* localdecomp:end func_L39_0055DB18 */

/* localdecomp:start func_L39_0055DBE8 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
/* Queues a type 0 guber event on the moby carrying a target UID, 250 ticks ahead. */
void func_L39_0055DBE8(s32 turret, s32 target_uid) {
    s32 payload;
    s32 event = func_L39_0066DCC8(turret, 0, 0, 250);
    payload = target_uid;
    func_L39_00662AA0(event, &payload, 4);
}
/* localdecomp:end func_L39_0055DBE8 */

/* localdecomp:start func_L39_0055DC30 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
typedef struct {
    u8 pad0[0x55];
    u8 b55;
} S_55D1B8;

extern S_55D1B8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
extern void func_L39_006626E8(S_55D1B8 *p);

/* Queues a type 1 guber event on the moby (the turret's destroyed event), then handles and drops
   a pending type 2 event when it carries data. */
void func_L39_0055DC30(s32 turret) {
    S_55D1B8 *pending;
    ((void (*)(s32 turret, s32 a1, s32 a2, s32 a3))func_L39_0066DCC8)(turret, 1, 0, 250);
    pending = func_L39_0066DD30(turret, 2, 0);
    if (pending != 0 && pending->b55 != 0) {
        func_L39_006626E8(pending);
    }
}
/* localdecomp:end func_L39_0055DC30 */

/* localdecomp:start func_L39_0055DC90 */
extern S_55D1B8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
/* Returns 1 when a type 0 guber event is queued for the moby. */
s32 func_L39_0055DC90(s32 moby) {
    return ((s32 (*)(s32, s32, s32))func_L39_0066DD30)(moby, 0, 0) != 0;
}
/* localdecomp:end func_L39_0055DC90 */

/* localdecomp:start func_L39_0055DCB8 */
extern S_55D1B8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
/* Returns 1 when a type 1 guber event is queued for the moby. */
s32 func_L39_0055DCB8(s32 moby) {
    return ((s32 (*)(s32, s32, s32))func_L39_0066DD30)(moby, 1, 0) != 0;
}
/* localdecomp:end func_L39_0055DCB8 */
