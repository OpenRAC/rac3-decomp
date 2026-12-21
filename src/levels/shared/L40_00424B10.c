#include "common.h"

/* localdecomp:start func_L40_00424B10 */
/* gatling_link_is_base_light: Tells whether a moby is a Base Light (class 0xCBE).
 * @param arg0 the moby.
 */
s32 func_L40_00424B10(void *moby) {
    return (*(s16 *)((u8 *)moby + 0xAA)) == 0xCBE;
}
/* localdecomp:end func_L40_00424B10 */

/* localdecomp:start func_L40_00424B20 */
extern s32 func_L40_00424B10(void *arg0);
extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 16");
extern int *D_L40_0035746C[];
typedef struct { u8 pad[0x68]; s32 *state; u8 pad2[0x100 - 0x6C]; } M_00424B20;

/* gatling_team_from_light: Gives a gatling turret's team from the Base Light it is linked to (index in pVar +0x238); -1 when it has no link.
 * @param a0 the turret moby.
 */
s32 func_L40_00424B20(u8 *moby) {
    s32 team = -1;
    if (*(s32 *)(moby + 0x238) >= 0) {
        if (func_L40_00424B10(D_L40_0024845C + (*(s32 *)(moby + 0x238) << 8))) {
            s32 *light_pvar = ((M_00424B20 *)D_L40_0024845C)[*(s32 *)(moby + 0x238)].state;
            int *p = D_L40_0035746C[0] + light_pvar[0x1C / 4];
            team = p[0x22];
        }
    }
    return team;
}
/* localdecomp:end func_L40_00424B20 */

/* localdecomp:start func_L40_00424BA0 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern u8 *D_L40_0025B998[];
extern u8 *func_003D3CB0(Vec4 *a0, Vec4 *a1, s32 a2, s32 a3, s32 t0);

/* sight_line_blocked_hit: Casts a line (mask 18) from one point to another and returns the hit, except that hits on class 4220, 4222 or 4290 (0x107C, 0x107E and 0x10C2: player vehicles) are ignored.
 * @param from the start.
 * @param to the end.
 * @param arg the moby to ignore.
 * @return the hit, or 0.
 */
u8 *func_L40_00424BA0(Vec4 *start, Vec4 *end, s32 arg) {
    Vec4 p0;
    Vec4 p1;
    u8 *hit;
    u8 *hit_moby;
    s16 class_id;

    p0 = *start;
    p1 = *end;
    hit = func_003D3CB0(&p0, &p1, 18, arg, 0);
    if (hit != 0) {
        hit_moby = D_L40_0025B998[0];
        if (hit_moby != 0) {
            class_id = *(s16 *)(hit_moby + 170);
            if (class_id == 4220 || class_id == 4222 || class_id == 4290) {
                hit = 0;
            }
        }
    }
    return hit;
}
/* localdecomp:end func_L40_00424BA0 */

/* localdecomp:start func_L40_00424C20 */
typedef struct { u8 pad[0x2A0]; s32 f2A0; } V_424328;
typedef struct { u8 pad[0x20]; u8 state; u8 p21[0x47]; V_424328 *vars; } S_424328;
extern void func_L01_004450F0(S_424328 *, s32, s32);

/* gatling_turret_wake: Clears the turret's idle flag (pVar +0x2A0) and, when it is in state 1 or 4, goes to state 2.
 * @param m the turret moby.
 */
void func_L40_00424C20(S_424328 *moby) {
    V_424328 *pvar = moby->vars;
    if (pvar->f2A0 != 0) {
        pvar->f2A0 = 0;
        if (moby->state == 1 || moby->state == 4) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L40_00424C20 */

/* localdecomp:start func_L40_00424C68 */
extern void func_L40_00424C20(S_424328 *m);
typedef struct { u8 pad[0x220]; u32 f220; u8 p224[0x2A0 - 0x224]; s32 f2A0; } V_00424C68;
typedef struct { u8 pad[3]; u8 type; u8 p4[0x2D8 - 4]; u8 *f2D8; u8 *f2DC; } O_00424C68;
extern struct O_4244A0 *func_L39_0061D1D8(u32);
extern s32 func_L39_006481F8(void *);

/* gatling_turret_check_target_alive: Checks that the unit the turret tracks (UID in pVar +0x220) is alive; a vehicle counts as alive when either occupant is. When it is not (or there is none), the idle flag (+0x2A0) is set and a turret in state 2 or 3 goes to state 4;
 * when it is alive again the turret wakes (gatling_turret_wake).
 * @param m the turret moby.
 */
void func_L40_00424C68(S_424328 *moby) {
    V_00424C68 *pvar = (V_00424C68 *)moby->vars;
    O_00424C68 *target;
    s32 alive;

    if (pvar->f220 == 0xFFFFFFFF) {
        func_L40_00424C20(moby);
        return;
    }
    alive = 1;
    target = (O_00424C68 *)func_L39_0061D1D8(pvar->f220);
    if (target != 0) {
        switch (target->type & 0xF) {
        case 3:
            if (target->f2D8 != 0 || target->f2DC != 0) {
                s32 a = func_L39_006481F8(target->f2D8);
                s32 b = func_L39_006481F8(target->f2DC);
                s32 any = 0;
                if (a != 0 || b != 0) {
                    any = 1;
                }
                alive = any;
            }
            break;
        case 0:
            alive = func_L39_006481F8(target);
            break;
        }
    }
    if (alive == 0) {
        if (pvar->f2A0 == 0) {
            pvar->f2A0 = 1;
            if (moby->state == 2 || moby->state == 3) {
                func_L01_004450F0(moby, 4, -1);
            }
        }
    } else if (pvar->f2A0 != 0) {
        func_L40_00424C20(moby);
    }
}
/* localdecomp:end func_L40_00424C68 */

/* localdecomp:start func_L40_00424D98 */
typedef struct O_4244A0 O_4244A0;
typedef struct {
    u8 pad0[16];
    s32 (*fn)(O_4244A0 *);
} V_4244A0;
struct O_4244A0 {
    u8 pad0[20];
    V_4244A0 *vt;
};

extern u8 *func_L39_006685D8(u32);
extern O_4244A0 *func_L39_0061D1D8(u32);

/* guber_moby_by_uid: Returns the moby of a guber: for a vehicle (type 3) the word at +720 of its record, otherwise the result of the guber's vtable slot 0x10 (get_moby). 0 when not found.
 * @param a0 the guber UID.
 */
s32 func_L40_00424D98(u32 uid) {
    s32 result = 0;
    O_4244A0 *guber;
    if (((uid >> 24) & 0xF) == 3) {
        result = *(s32 *)(func_L39_006685D8(uid) + 720);
    } else {
        guber = func_L39_0061D1D8(uid);
        if (guber != 0) {
            result = guber->vt->fn(guber);
        }
    }
    return result;
}
/* localdecomp:end func_L40_00424D98 */

/* localdecomp:start func_L40_00424E00 */
extern u8 *func_L39_0066DD30(s32, s32, s32);
extern void func_L39_00662B18(u8 *, void *, s32);

/* moby_guber_event_read_value: Reads a kind-2 event of a moby (marking it read, +0x54 = 0): a float, and 8 bytes into the second argument.
 * @param a0 the moby.
 * @param a1 receives 8 bytes.
 * @return the float, or 0.
 */
f32 func_L40_00424E00(s32 moby, void *out) {
    f32 value = 0.0f;
    u8 *event = func_L39_0066DD30(moby, 2, 1);
    if (event != 0) {
        event[84] = 0;
        func_L39_00662B18(event, &value, 4);
        func_L39_00662B18(event, out, 8);
    }
    return value;
}
/* localdecomp:end func_L40_00424E00 */
