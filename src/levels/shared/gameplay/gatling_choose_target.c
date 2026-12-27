#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/hero.h"

/* declared by functions of L40_00426B60.c, which this file was cut from */
typedef struct {
    u8 pad0[720];
    f32 *pos;
} GatlingScannedVehicle;
typedef struct {
    u8 pad_00[0x220];
    u32 target;
    u8 pad_224[0x30];
    f32 range;
    u8 pad258[636 - 600];
    s32 team;
} GatlingChooserVars;
extern s32 mp_hero_is_connected(struct Hero *p);
extern f32 vec_distance_squared(void *a, void *b);
extern s32 sight_line_blocked_hit(void *a, void *b, f32 *c);

/* localdecomp:start func_L40_00426CC0 */
typedef union GatlingScrambleBuf {
    u8 b[8];
    u32 w[2];
} GatlingScrambleBuf;


extern u8 scramble_table[];
extern void gravity_up_mp(u8 *, u8 *, f32 *);
extern void moby_point_position(void *, s32, void *);
extern u32 moby_guber_uid(void *);
extern struct GatlingChooseTargetTargetGuber *moby_get_guber(void *);
extern struct GatlingChooseTargetVehicle *vehicle_find_by_moby(void *);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2548];
    /* 0x2548 */ s32 unk_2548;
} GatlingChooseTargetVehicleUnk2D8;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2548];
    /* 0x2548 */ s32 unk_2548;
} GatlingChooseTargetVehicleUnk2DC;


/*
 * Chooses the gatling turret's target: with force 0 returns -1 when it already has one; scans the
 * players (gatling_scan_players) and maps the found one to its guber: a player of another team who
 * is not dead (+0x19E6 is not 0x14) nor in the vehicle state (+0x19E4 is not 0x31) gives his UID;
 * a vehicle gives its UID when a rider of the other team sits in it (and it is not in state 7 or
 * 10). Else -1.
 * @param turret the turret moby
 * @param force non-zero to ignore the current target
 * @return a UID, or -1.
 */
u32 gatling_choose_target(struct Moby *turret, s32 force) {
    GatlingChooserVars *vars = turret->pvar;
    u32 old_target = vars->target;
    s32 team = vars->team;
    vu0_v4 world_up;
    vu0_v4 muzzle_position;
    f32 *target_moby;
    vu0_v4 *muzzle_point;
    u32 target_uid;
    struct GatlingChooseTargetTargetGuber *target_guber;

    gravity_up_mp(0, &turret->position, &world_up.x);
    moby_point_position(turret, 3, &muzzle_position);
    muzzle_point = &muzzle_position;
    if (force == 0 && old_target != 0xFFFFFFFF) {
        return 0xFFFFFFFF;
    }
    turret->collision = 0;
    target_moby = gatling_scan_players(turret, vars, muzzle_point);
    turret->collision = ((GatlingMobyClass *)turret->pclass)->collision;
    if (target_moby == 0) {
        return 0xFFFFFFFF;
    }
    target_uid = moby_guber_uid(target_moby);
    target_guber = moby_get_guber(target_moby);
    if (target_guber == 0) {
        return 0xFFFFFFFF;
    }
    switch (target_guber->unk_03 & 0xF) {
    case 0: {
        u32 state;

        if (target_uid == 0xFFFFFFFF) {
            return 0xFFFFFFFF;
        }
        if (target_guber->unk_2548 == team) {
            return 0xFFFFFFFF;
        }
        {
            u8 *state_byte = &target_guber->unk_04[6626];
            if (*state_byte == 0) {
                state = 0;
            } else {
                GatlingScrambleBuf buf;
                u32 x;
                s32 key_index_byte = *state_byte;
                s32 key_offset = ((u32)state_byte - key_index_byte) & 7;
                s32 key_index = key_index_byte + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = scramble_table[key_index + ((key_offset + i) & 7) * 255];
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
            u8 *state_byte = &target_guber->unk_04[6624];
            if (*state_byte == 0) {
                state = 0;
            } else {
                GatlingScrambleBuf buf;
                u32 x;
                s32 key_index_byte = *state_byte;
                s32 key_offset = ((u32)state_byte - key_index_byte) & 7;
                s32 key_index = key_index_byte + 1;
                s32 i;
                u8 *d = buf.b;
                for (i = 0; i < 40; i += 5) {
                    *d++ = scramble_table[key_index + ((key_offset + i) & 7) * 255];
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
        struct GatlingChooseTargetVehicle *vehicle = vehicle_find_by_moby(target_moby);

        if ((*(u8 **)&vehicle->unk_04[716])[0xBC] == 7 || (*(u8 **)&vehicle->unk_04[716])[0xBC] == 10) {
            return 0xFFFFFFFF;
        }
        if (vehicle->unk_2D8 != 0 || vehicle->unk_2DC != 0) {
            if (vehicle->unk_2D8 != 0 && ((GatlingChooseTargetVehicleUnk2D8 *)vehicle->unk_2D8)->unk_2548 == team) {
                return 0xFFFFFFFF;
            }
            if (vehicle->unk_2DC != 0 && ((GatlingChooseTargetVehicleUnk2DC *)vehicle->unk_2DC)->unk_2548 == team) {
                return 0xFFFFFFFF;
            }
            return vehicle->unk_00;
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
/* from rac3's `node_turret_recheck_target` */
typedef struct {
    u8 pad0[0x19E6];
    u8 unk_19E6;
    u8 pad19E7[0x2548 - 0x19E7];
    s32 team;
} GatlingCheckedHero;
typedef struct {
    u8 pad0[0x2D0];
    struct Moby *target_body;
    u8 pad2D4[4];
    void *ratchet;
    void *ratchet2;
} GatlingCheckedVehicle;
typedef struct GatlingCheckedGuber GatlingCheckedGuber;
typedef struct {
    u8 pad0[0x10];
    struct Moby *(*fn)(GatlingCheckedGuber *);
} GatlingCheckedGuberVtable;
struct GatlingCheckedGuber {
    u8 pad0[0x14];
    GatlingCheckedGuberVtable *vt;
};
typedef struct {
    u8 pad0[0x220];
    u32 unk_220;
    u8 pad224[0x258 - 0x224];
    f32 unk_258;
    u8 pad25C[0x27C - 0x25C];
    s32 own_team;
} GatlingRecheckVars;

extern void moby_point_position(void *m, s32 a1, void *pos);
extern GatlingCheckedVehicle *vehicle_find(u32);
extern GatlingCheckedGuber *guber_find(u32);

typedef union {
    vu0_v4 v;
    u8 b[8];
    u32 w[2];
} GatlingRecheckScratch;

/*
 * Checks the turret's current target (UID in pVar +0x220): a vehicle target needs a living rider
 * and a state other than 7 or 10; a player must be alive, of another team and visible; the target
 * must be within the turret's range and in line of sight. Otherwise it asks gatling_choose_target
 * (force 1) for a new one.
 * @return the target UID to keep, a new one, or -1.
 */
s32 gatling_recheck_target(struct Moby *turret) {
    GatlingRecheckVars *vars = turret->pvar;
    vu0_v4 muzzle_position;
    GatlingRecheckScratch tmp;
    struct Moby *target_body = 0;
    u32 target_uid = vars->unk_220;
    s32 type;

    moby_point_position(turret, 3, &muzzle_position);
    type = (target_uid >> 24) & 0xF;
    if (type == 3) {
        GatlingCheckedVehicle *vehicle = vehicle_find(target_uid);
        s32 first_rider_ok = mp_hero_is_connected(vehicle->ratchet);
        s32 second_rider_ok = mp_hero_is_connected(vehicle->ratchet2);
        if (vehicle->target_body->class_byte == 7 || vehicle->target_body->class_byte == 10 || (vehicle->ratchet == 0 && vehicle->ratchet2 == 0) || (first_rider_ok == 0 && second_rider_ok == 0)) {
            target_uid = -1;
            target_body = 0;
        } else {
            target_body = vehicle->target_body;
        }
    } else {
        GatlingCheckedGuber *target_guber = guber_find(vars->unk_220);
        GatlingCheckedHero *target_player;
        s32 own_team;
        u8 *state_byte;
        u32 state;
        if (target_guber != 0) {
            target_body = target_guber->vt->fn(target_guber);
        }
        if (target_body == 0 || type != 0) {
            goto fail;
        }
        target_player = target_body->guber;
        own_team = vars->own_team;
        if (target_player == 0) {
            goto fail;
        }
        state_byte = &target_player->unk_19E6;
        if (target_player->unk_19E6 == 0) {
            state = 0;
        } else {
            u8 *dst = tmp.b;
            s32 i;
            s32 key_offset;
            s32 key_index;
            key_index = target_player->unk_19E6 + 1;
            state = target_player->unk_19E6;
            key_offset = ((s32)state_byte - state) & 7;
            for (i = 0; i < 40; i += 5) {
                *dst++ = scramble_table[key_index + ((key_offset + i) & 7) * 255];
            }
            tmp.w[0] ^= (u32)state_byte;
            tmp.w[1] ^= tmp.w[0];
            state = tmp.w[1];
        }
        if ((state ^ 0x14) != 0 && target_player->team != own_team && mp_hero_is_connected((struct Hero *)target_player) != 0) {
            goto done;
        }
fail:
        target_uid = -1;
        target_body = 0;
done:;
    }
    if (target_body != 0) {
        f32 distance = vec_distance_squared(&target_body->position, &muzzle_position);
        if (vars->unk_258 < distance) {
            target_uid = -1;
        } else {
            tmp.v.x = target_body->bsphere.x * 0.0009765625f;
            tmp.v.y = target_body->bsphere.y * 0.0009765625f;
            tmp.v.z = target_body->bsphere.z * 0.0009765625f;
            tmp.v.w = 0.0f;
            turret->collision = 0;
            if (sight_line_blocked_hit(&muzzle_position, &tmp.v, (f32 *)target_body) != 0) {
                target_uid = -1;
                target_body = 0;
            }
            turret->collision = ((GatlingMobyClass *)turret->pclass)->collision;
        }
    }
    if (target_uid == -1) {
        target_uid = gatling_choose_target(turret, 1);
    }
    return target_uid;
}
/* localdecomp:end func_L40_00426F68 */
