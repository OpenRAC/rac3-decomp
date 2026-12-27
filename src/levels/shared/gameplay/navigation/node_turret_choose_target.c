#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_0055FC98 */
typedef struct {
    u8 pad0[0x200];
    u32 unk_200;
    u8 pad204[0x22C - 0x204];
    s32 team;
    s32 unk_230;
    u8 pad234[0x258 - 0x234];
    struct Moby *r;
} NodeTurretChooseVars;
typedef struct {
    s32 unk_00;
    u8 pad4[0x2D0 - 4];
    u8 *unk_2D0;
    u8 pad2D4[4];
    struct Hero *unk_2D8;
    struct Hero *unk_2DC;
} NodeTurretTargetVehicle;
extern u8 hero_value_decode_table[];
extern void *node_turret_scan_players(void *, void *, void *);
extern u32 moby_guber_uid(void *);
extern struct NodeTurretChooseGuber *moby_get_guber(void *);
extern NodeTurretTargetVehicle *vehicle_find_by_moby(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NodeTurretChooseTargetEye;

/* Chooses the turret's target and returns its guber UID, or -1. It keeps the current one unless
   force is set, and skips dead or own-team heroes and vehicles. */
u32 node_turret_choose_target(struct Moby *turret, s32 force) {
    NodeTurretChooseVars *vars = turret->pvar;
    u8 eye[16] __attribute__((aligned(16)));
    void *list[12];
    u32 buf[2];
    u8 *b;
    s32 i2;
    s32 team = vars->team;
    u32 current = vars->unk_200;
    void *candidate;
    struct NodeTurretChooseGuber *guber;
    NodeTurretTargetVehicle *vehicle;
    s32 n;
    u8 *p1;
    u8 *p2;
    long t1;
    long t2;
    s32 x;
    s32 i;
    s32 saved;
    u32 id;

    *(vu0_q *)eye = *(vu0_q *)&turret->position;
    ((NodeTurretChooseTargetEye *)eye)->unk_08 = ((NodeTurretChooseTargetEye *)eye)->unk_08 + 0.5f;
    if (current != 0xFFFFFFFF && force == 0) {
        return 0xFFFFFFFF;
    }
    if (team == -2) {
        return 0xFFFFFFFF;
    }
    saved = vars->r->collision;
    vars->r->collision = 0;
    n = 0;
    candidate = node_turret_scan_players(turret, vars, eye);
    if (candidate != 0) {
        list[0] = candidate;
        n = 1;
    }
    vars->r->collision = saved;
    if (candidate == 0) {
        return 0xFFFFFFFF;
    }
    for (i = 0; i < n; i++) {
        candidate = list[i];
        if (candidate == 0) {
            return 0xFFFFFFFF;
        }
        id = moby_guber_uid(candidate);
        guber = moby_get_guber(candidate);
        if (guber == 0) {
            continue;
        }
        switch (guber->unk_03 & 0xF) {
        case 0:
            if (vars->unk_230 != 0) {
                continue;
            }
            if (guber->unk_2548 == team) {
                continue;
            }
            p1 = &guber->unk_04[6626];
            x = 0;
            t1 = *p1;
            if (t1 != 0) {
                s32 m;
                s32 k;
                s32 n = *p1;
                m = n + 1;
                k = ((s32)p1 - n) & 7;
                b = (u8 *)buf;
                for (i2 = 0; i2 < 40; i2 += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i2) & 7) * 255];
                }
                buf[0] ^= (u32)p1;
                buf[1] ^= buf[0];
                x = buf[1];
            }
            if ((x ^ 0x14) == 0) {
                continue;
            }
            p2 = &guber->unk_04[6624];
            x = 0;
            t2 = *p2;
            if (t2 != 0) {
                s32 m;
                s32 k;
                s32 n = *p2;
                m = n + 1;
                k = ((s32)p2 - n) & 7;
                b = (u8 *)buf;
                for (i2 = 0; i2 < 40; i2 += 5) {
                    *b++ = hero_value_decode_table[m + ((k + i2) & 7) * 255];
                }
                buf[0] ^= (u32)p2;
                buf[1] ^= buf[0];
                x = buf[1];
            }
            if ((x ^ 0x31) == 0) {
                continue;
            }
            if (id != 0xFFFFFFFF) {
                return *(s32 *)guber;
            }
            break;
        case 3:
            vehicle = vehicle_find_by_moby((s32)candidate);
            if (vehicle->unk_2D0[0xBC] == 7) {
                continue;
            }
            if (vehicle->unk_2D0[0xBC] == 10) {
                continue;
            }
            if (vehicle->unk_2D8 == 0) {
                if (vehicle->unk_2DC == 0) {
                    continue;
                }
            } else if (vehicle->unk_2D8->team == team) {
                continue;
            }
            if (vehicle->unk_2DC != 0 && vehicle->unk_2DC->team == team) {
                continue;
            }
            return vehicle->unk_00;
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        }
    }
    return 0xFFFFFFFF;
}
/* localdecomp:end func_L39_0055FC98 */

/* localdecomp:start func_L39_0055FF88 */
typedef struct {
    u8 pad0[0x19E6];
    u8 unk_19E6;
    u8 pad19E7[0x2548 - 0x19E7];
    s32 team;
} NodeTurretCheckedHero;
typedef struct {
    u8 pad0[0x2D0];
    struct Moby *target;
    u8 pad2D4[4];
    void *ratchet;
    void *ratchet2;
} NodeTurretCheckedVehicle;
typedef struct NodeTurretCheckedGuber NodeTurretCheckedGuber;
typedef struct {
    u8 pad0[0x10];
    struct Moby *(*fn)(NodeTurretCheckedGuber *);
} NodeTurretCheckedGuberVtable;
struct NodeTurretCheckedGuber {
    u8 pad0[0x14];
    NodeTurretCheckedGuberVtable *vt;
};
typedef struct {
    u8 pad0[0x200];
    u32 unk_200;
    u8 pad204[8];
    f32 unk_20C;
    u8 pad210[0x22C - 0x210];
    s32 team;
    u8 pad230[0x254 - 0x230];
    f32 unk_254;
} NodeTurretRangeVars;

extern NodeTurretCheckedVehicle *vehicle_find(u32);
extern NodeTurretCheckedGuber *guber_find(u32);
extern s32 mp_hero_is_connected(void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 turret_is_class_107e(void *);
extern u32 node_turret_choose_target(struct Moby *, s32);

/* Re-checks the current target and returns its UID while it is still valid (alive, enemy and in
   range); otherwise returns a freshly chosen one. */
s32 node_turret_recheck_target(struct Moby *turret) {
    NodeTurretRangeVars *vars = *(NodeTurretRangeVars **)&turret->pvar;
    vu0_v4 pos;
    struct Moby *target = 0;
    u32 target_uid = vars->unk_200;
    s32 type = (target_uid >> 24) & 0xF;

    pos = turret->position;
    if (type == 3) {
        NodeTurretCheckedVehicle *vehicle = vehicle_find(target_uid);
        s32 a = mp_hero_is_connected(vehicle->ratchet);
        s32 b = mp_hero_is_connected(vehicle->ratchet2);
        if (vehicle->target->class_byte == 7 || vehicle->target->class_byte == 10 || (vehicle->ratchet == 0 && vehicle->ratchet2 == 0) || (a == 0 && b == 0)) {
            target_uid = -1;
            target = 0;
        } else {
            target = vehicle->target;
        }
    } else {
        NodeTurretCheckedGuber *guber = guber_find(vars->unk_200);
        NodeTurretCheckedHero *ratchet;
        s32 team;
        u8 *p;
        u32 v;
        if (guber != 0) {
            target = guber->vt->fn(guber);
        }
        if (target == 0 || type != 0) {
            goto fail;
        }
        ratchet = target->guber;
        team = vars->team;
        if (ratchet == 0) {
            goto fail;
        }
        p = &ratchet->unk_19E6;
        if (ratchet->unk_19E6 == 0) {
            v = 0;
        } else {
            u8 buf[8];
            u8 *dst = buf;
            s32 i;
            s32 x;
            s32 k;
            k = ratchet->unk_19E6 + 1;
            v = ratchet->unk_19E6;
            x = ((s32)p - v) & 7;
            for (i = 0; i < 40; i += 5) {
                *dst++ = hero_value_decode_table[k + ((x + i) & 7) * 255];
            }
            ((u32 *)buf)[0] ^= (u32)p;
            ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
            v = ((u32 *)buf)[1];
        }
        if ((v ^ 0x14) != 0 && ratchet->team != team && mp_hero_is_connected(ratchet) != 0) {
            goto done;
        }
fail:
        target_uid = -1;
        target = 0;
done:;
    }
    if (target != 0) {
        f32 d = vec_distance_squared(&target->position, &pos);
        if (turret_is_class_107e(target) == 0 ? vars->unk_254 < d : vars->unk_20C < d) {
            target_uid = -1;
        }
    }
    if (target_uid == -1) {
        target_uid = node_turret_choose_target(turret, 1);
    }
    return target_uid;
}
/* localdecomp:end func_L39_0055FF88 */
