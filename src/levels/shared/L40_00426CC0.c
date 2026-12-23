#include "common.h"

/* declared by functions of L40_00426B60.c, which this file was cut from */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_426250;
typedef struct {
    u8 pad0[720];
    f32 *pos;
} Q426250;
typedef struct {
    u8 pad0[9508];
    f32 *pos;
    Q426250 *q;
    u8 pad252C[9544 - 9516];
    s32 team;
} P426250;
typedef struct {
    u8 pad0[16];
    s32 f10;
} V426250;
typedef struct {
    u8 pad0[36];
    V426250 *v;
    u8 pad28[152 - 40];
    s32 f98;
} A426250;
typedef struct {
    u8 pad0[596];
    f32 range;
    u8 pad258[636 - 600];
    s32 team;
} B426250;
extern s32 func_L39_006481F8(P426250 *p);
extern f32 func_L01_0040E548(void *a, void *b);
extern s32 func_L40_00424BA0(void *a, void *b, f32 *c);

/* localdecomp:start func_L40_00426CC0 */
typedef union Buf_00426CC0 {
    u8 b[8];
    u32 w[2];
} Buf_00426CC0;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_00426CC0;

extern u8 D_L40_003BFE20[];
extern void func_L39_005FF198(u8 *, u8 *, f32 *);
extern void func_003C2F58(void *, s32, void *);
extern u32 func_L39_0061D780(void *);
extern u8 *func_L39_0061D7B0(void *);
extern u8 *func_L39_00668620(void *);

/* gatling_choose_target: chooses the gatling turret's target: with force 0 returns -1 when it already has one; scans the players (gatling_scan_players) and maps the found one to its guber: a player of another team who is not dead (+0x19E6 is not 0x14) nor in the vehicle state (+0x19E4 is not 0x31) gives his UID;
 * a vehicle gives its UID when a rider of the other team sits in it (and it is not in state 7 or 10). Else -1.
 * @param turret the turret moby
 * @param force non-zero to ignore the current target
 * @return a UID, or -1 */
u32 func_L40_00426CC0(A426250 *turret, s32 force) {
    B426250 *vars = *(B426250 **)((u8 *)turret + 0x68);
    u32 old_target = *(u32 *)((u8 *)vars + 0x220);
    s32 team = vars->team;
    Vec4_00426CC0 gravity_up;
    Vec4_00426CC0 muzzle_position;
    f32 *target_moby;
    Vec4_00426CC0 *muzzle_point;
    u32 target_uid;
    u8 *target_guber;

    func_L39_005FF198(0, (u8 *)turret + 0x10, &gravity_up.x);
    func_003C2F58(turret, 3, &muzzle_position);
    muzzle_point = &muzzle_position;
    if (force == 0 && old_target != 0xFFFFFFFF) {
        return 0xFFFFFFFF;
    }
    turret->f98 = 0;
    target_moby = func_L40_00426B60(turret, vars, muzzle_point);
    turret->f98 = turret->v->f10;
    if (target_moby == 0) {
        return 0xFFFFFFFF;
    }
    target_uid = func_L39_0061D780(target_moby);
    target_guber = func_L39_0061D7B0(target_moby);
    if (target_guber == 0) {
        return 0xFFFFFFFF;
    }
    switch (target_guber[3] & 0xF) {
    case 0: {
        u32 state;

        if (target_uid == 0xFFFFFFFF) {
            return 0xFFFFFFFF;
        }
        if (*(s32 *)(target_guber + 0x2548) == team) {
            return 0xFFFFFFFF;
        }
        {
            u8 *state_byte = target_guber + 0x19E6;
            if (*state_byte == 0) {
                state = 0;
            } else {
                Buf_00426CC0 buf;
                u32 x;
                s32 key_index_byte = *state_byte;
                s32 key_offset = ((u32)state_byte - key_index_byte) & 7;
                s32 key_index = key_index_byte + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L40_003BFE20[key_index + ((key_offset + i) & 7) * 255];
                }
                x = buf.w[0] ^ (u32)state_byte;
                buf.w[0] = x;
                buf.w[1] ^= x;
                state = buf.w[1];
            }
        }
        if ((state ^ 0x14) == 0) {
            return 0xFFFFFFFF;
        }
        {
            u8 *state_byte = target_guber + 0x19E4;
            if (*state_byte == 0) {
                state = 0;
            } else {
                Buf_00426CC0 buf;
                u32 x;
                s32 key_index_byte = *state_byte;
                s32 key_offset = ((u32)state_byte - key_index_byte) & 7;
                s32 key_index = key_index_byte + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = D_L40_003BFE20[key_index + ((key_offset + i) & 7) * 255];
                }
                x = buf.w[0] ^ (u32)state_byte;
                buf.w[0] = x;
                buf.w[1] ^= x;
                state = buf.w[1];
            }
        }
        if ((state ^ 0x31) == 0) {
            return 0xFFFFFFFF;
        }
        return *(s32 *)target_guber;
    }
    case 3: {
        u8 *vehicle = func_L39_00668620(target_moby);

        if ((*(u8 **)(vehicle + 0x2D0))[0xBC] == 7 || (*(u8 **)(vehicle + 0x2D0))[0xBC] == 10) {
            return 0xFFFFFFFF;
        }
        if (*(u8 **)(vehicle + 0x2D8) != 0 || *(u8 **)(vehicle + 0x2DC) != 0) {
            if (*(u8 **)(vehicle + 0x2D8) != 0 && *(s32 *)(*(u8 **)(vehicle + 0x2D8) + 0x2548) == team) {
                return 0xFFFFFFFF;
            }
            if (*(u8 **)(vehicle + 0x2DC) != 0 && *(s32 *)(*(u8 **)(vehicle + 0x2DC) + 0x2548) == team) {
                return 0xFFFFFFFF;
            }
            return *(s32 *)vehicle;
        }
        break;
    }
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
    return 0xFFFFFFFF;
}
/* localdecomp:end func_L40_00426CC0 */

/* localdecomp:start func_L40_00426F68 */
/* from rac3's func_L39_0055FF88 */
typedef struct {
    u8 pad0[0x19E6];
    u8 b19E6;
    u8 pad19E7[0x2548 - 0x19E7];
    s32 f2548;
} U_00426F68;
typedef struct {
    f32 f0[4];
    Vec4_426250 pos;
    u8 pad20[0x90 - 0x20];
    U_00426F68 *f90;
    u8 pad94[0xBC - 0x94];
    u8 bBC;
} O_00426F68;
typedef struct {
    u8 pad0[0x2D0];
    O_00426F68 *f2D0;
    u8 pad2D4[4];
    void *f2D8;
    void *f2DC;
} E_00426F68;
typedef struct O2_00426F68 O2_00426F68;
typedef struct {
    u8 pad0[0x10];
    O_00426F68 *(*fn)(O2_00426F68 *);
} VT_00426F68;
struct O2_00426F68 {
    u8 pad0[0x14];
    VT_00426F68 *vt;
};
typedef struct {
    u8 pad0[0x220];
    u32 f220;
    u8 pad224[0x258 - 0x224];
    f32 f258;
    u8 pad25C[0x27C - 0x25C];
    s32 f27C;
} C_00426F68;
typedef struct {
    u8 pad0[0x24];
    V426250 *v;
    u8 pad28[0x68 - 0x28];
    C_00426F68 *f68;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
} A_00426F68;

extern u8 D_L40_003BFE20[];
extern void func_003C2F58(void *m, s32 a1, void *pos);
extern E_00426F68 *func_L39_006685D8(u32);
extern O2_00426F68 *func_L39_0061D1D8(u32);

typedef union {
    Vec4_426250 v;
    u8 b[8];
    u32 w[2];
} T_00426F68;

/* gatling_recheck_target: checks the turret's current target (UID in pVar +0x220): a vehicle target needs a living rider and a state other than 7 or 10; a player must be alive, of another team and visible; the target must be within the turret's range (+0x258) and in line of sight.
 * Otherwise it asks gatling_choose_target (force 1) for a new one.
 * @return the target UID to keep, a new one, or -1 */
s32 func_L40_00426F68(A_00426F68 *turret) {
    C_00426F68 *vars = turret->f68;
    Vec4_426250 muzzle_position;
    T_00426F68 tmp;
    O_00426F68 *target_body = 0;
    u32 target_uid = vars->f220;
    s32 type;

    func_003C2F58(turret, 3, &muzzle_position);
    type = (target_uid >> 24) & 0xF;
    if (type == 3) {
        E_00426F68 *vehicle = func_L39_006685D8(target_uid);
        s32 first_rider_ok = func_L39_006481F8(vehicle->f2D8);
        s32 second_rider_ok = func_L39_006481F8(vehicle->f2DC);
        if (vehicle->f2D0->bBC == 7 || vehicle->f2D0->bBC == 10 || (vehicle->f2D8 == 0 && vehicle->f2DC == 0) || (first_rider_ok == 0 && second_rider_ok == 0)) {
            target_uid = -1;
            target_body = 0;
        } else {
            target_body = vehicle->f2D0;
        }
    } else {
        O2_00426F68 *target_guber = func_L39_0061D1D8(vars->f220);
        U_00426F68 *target_player;
        s32 own_team;
        u8 *state_byte;
        u32 state;
        if (target_guber != 0) {
            target_body = target_guber->vt->fn(target_guber);
        }
        if (target_body == 0 || type != 0) {
            goto fail;
        }
        target_player = target_body->f90;
        own_team = vars->f27C;
        if (target_player == 0) {
            goto fail;
        }
        state_byte = &target_player->b19E6;
        if (target_player->b19E6 == 0) {
            state = 0;
        } else {
            u8 *dst = tmp.b;
            s32 i;
            s32 key_offset;
            s32 key_index;
            key_index = target_player->b19E6 + 1;
            state = target_player->b19E6;
            key_offset = ((s32)state_byte - state) & 7;
            for (i = 0; i < 40; i += 5) {
                *dst++ = D_L40_003BFE20[key_index + ((key_offset + i) & 7) * 255];
            }
            tmp.w[0] ^= (u32)state_byte;
            tmp.w[1] ^= tmp.w[0];
            state = tmp.w[1];
        }
        if ((state ^ 0x14) != 0 && target_player->f2548 != own_team && func_L39_006481F8((P426250 *)target_player) != 0) {
            goto done;
        }
fail:
        target_uid = -1;
        target_body = 0;
done:;
    }
    if (target_body != 0) {
        f32 distance = func_L01_0040E548(&target_body->pos, &muzzle_position);
        if (vars->f258 < distance) {
            target_uid = -1;
        } else {
            tmp.v.x = target_body->f0[0] * 0.0009765625f;
            tmp.v.y = target_body->f0[1] * 0.0009765625f;
            tmp.v.z = target_body->f0[2] * 0.0009765625f;
            tmp.v.w = 0.0f;
            turret->f98 = 0;
            if (func_L40_00424BA0(&muzzle_position, &tmp.v, (f32 *)target_body) != 0) {
                target_uid = -1;
                target_body = 0;
            }
            turret->f98 = turret->v->f10;
        }
    }
    if (target_uid == -1) {
        target_uid = func_L40_00426CC0((A426250 *)turret, 1);
    }
    return target_uid;
}
/* localdecomp:end func_L40_00426F68 */
