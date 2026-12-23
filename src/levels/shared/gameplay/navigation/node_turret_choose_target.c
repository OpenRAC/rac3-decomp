#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0055FC98 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} NodeTurretScrambleBuf;
typedef struct {
    u8 pad0[0x98];
    s32 f98;
} NodeTurretHeadMoby;
typedef struct {
    u8 pad0[0x200];
    u32 f200;
    u8 pad204[0x22C - 0x204];
    s32 team;
    s32 f230;
    u8 pad234[0x258 - 0x234];
    NodeTurretHeadMoby *r;
} NodeTurretChooseVars;
typedef struct {
    u8 pad0[0x2548];
    s32 team;
} NodeTurretRiderHero;
typedef struct {
    s32 f0;
    u8 pad4[0x2D0 - 4];
    u8 *f2D0;
    u8 pad2D4[4];
    NodeTurretRiderHero *f2D8;
    NodeTurretRiderHero *f2DC;
} NodeTurretTargetVehicle;
extern u8 hero_value_decode_table[];
extern void *node_turret_scan_players(void *, void *, void *);
extern u32 moby_guber_uid(void *);
extern u8 *moby_get_guber(void *);
extern NodeTurretTargetVehicle *vehicle_find_by_moby(s32);
/* Chooses the turret's target and returns its guber UID, or -1. It keeps the current one unless
   force is set, and skips dead or own-team heroes and vehicles. */
u32 node_turret_choose_target(u8 *turret, s32 force) {
    NodeTurretChooseVars *vars = *(NodeTurretChooseVars **)(turret + 0x68);
    u8 eye[16] __attribute__((aligned(16)));
    void *list[12];
    u32 buf[2];
    u8 *b;
    s32 i2;
    s32 team = vars->team;
    u32 current = vars->f200;
    void *candidate;
    u8 *guber;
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

    *(u128_t *)eye = *(u128_t *)(turret + 0x10);
    *(f32 *)(eye + 8) = *(f32 *)(eye + 8) + 0.5f;
    if (current != 0xFFFFFFFF && force == 0) {
        return 0xFFFFFFFF;
    }
    if (team == -2) {
        return 0xFFFFFFFF;
    }
    saved = vars->r->f98;
    vars->r->f98 = 0;
    n = 0;
    candidate = node_turret_scan_players(turret, vars, eye);
    if (candidate != 0) {
        list[0] = candidate;
        n = 1;
    }
    vars->r->f98 = saved;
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
        switch (guber[3] & 0xF) {
        case 0:
            if (vars->f230 != 0) {
                continue;
            }
            if (*(s32 *)(guber + 0x2548) == team) {
                continue;
            }
            p1 = guber + 0x19E6;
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
            p2 = guber + 0x19E4;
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
            if (vehicle->f2D0[0xBC] == 7) {
                continue;
            }
            if (vehicle->f2D0[0xBC] == 10) {
                continue;
            }
            if (vehicle->f2D8 == 0) {
                if (vehicle->f2DC == 0) {
                    continue;
                }
            } else if (vehicle->f2D8->team == team) {
                continue;
            }
            if (vehicle->f2DC != 0 && vehicle->f2DC->team == team) {
                continue;
            }
            return vehicle->f0;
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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0055FF88;
typedef struct {
    u8 pad0[0x19E6];
    u8 b19E6;
    u8 pad19E7[0x2548 - 0x19E7];
    s32 f2548;
} NodeTurretCheckedHero;
typedef struct {
    u8 pad0[0x10];
    V4_0055FF88 pos;
    u8 pad20[0x90 - 0x20];
    NodeTurretCheckedHero *f90;
    u8 pad94[0xBC - 0x94];
    u8 bBC;
} NodeTurretCheckedMoby;
typedef struct {
    u8 pad0[0x2D0];
    NodeTurretCheckedMoby *f2D0;
    u8 pad2D4[4];
    void *f2D8;
    void *f2DC;
} NodeTurretCheckedVehicle;
typedef struct NodeTurretCheckedGuber NodeTurretCheckedGuber;
typedef struct {
    u8 pad0[0x10];
    NodeTurretCheckedMoby *(*fn)(NodeTurretCheckedGuber *);
} NodeTurretCheckedGuberVtable;
struct NodeTurretCheckedGuber {
    u8 pad0[0x14];
    NodeTurretCheckedGuberVtable *vt;
};
typedef struct {
    u8 pad0[0x200];
    u32 f200;
    u8 pad204[8];
    f32 f20C;
    u8 pad210[0x22C - 0x210];
    s32 f22C;
    u8 pad230[0x254 - 0x230];
    f32 f254;
} NodeTurretRangeVars;
typedef struct {
    u8 pad0[0x10];
    V4_0055FF88 f10;
    u8 pad20[0x68 - 0x20];
    NodeTurretRangeVars *f68;
} NodeTurretMoby;

extern u8 hero_value_decode_table[];
extern NodeTurretCheckedVehicle *vehicle_find(u32);
extern NodeTurretCheckedGuber *guber_find(u32);
extern s32 mp_hero_is_connected(void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 func_L39_0055D7F8(void *);
extern u32 node_turret_choose_target(u8 *, s32);

/* Re-checks the current target and returns its UID while it is still valid (alive, enemy and in
   range); otherwise returns a freshly chosen one. */
s32 node_turret_recheck_target(NodeTurretMoby *turret) {
    NodeTurretRangeVars *vars = turret->f68;
    V4_0055FF88 pos;
    NodeTurretCheckedMoby *target = 0;
    u32 target_uid = vars->f200;
    s32 type = (target_uid >> 24) & 0xF;

    pos = turret->f10;
    if (type == 3) {
        NodeTurretCheckedVehicle *vehicle = vehicle_find(target_uid);
        s32 a = mp_hero_is_connected(vehicle->f2D8);
        s32 b = mp_hero_is_connected(vehicle->f2DC);
        if (vehicle->f2D0->bBC == 7 || vehicle->f2D0->bBC == 10 || (vehicle->f2D8 == 0 && vehicle->f2DC == 0) || (a == 0 && b == 0)) {
            target_uid = -1;
            target = 0;
        } else {
            target = vehicle->f2D0;
        }
    } else {
        NodeTurretCheckedGuber *guber = guber_find(vars->f200);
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
        ratchet = target->f90;
        team = vars->f22C;
        if (ratchet == 0) {
            goto fail;
        }
        p = &ratchet->b19E6;
        if (ratchet->b19E6 == 0) {
            v = 0;
        } else {
            u8 buf[8];
            u8 *dst = buf;
            s32 i;
            s32 x;
            s32 k;
            k = ratchet->b19E6 + 1;
            v = ratchet->b19E6;
            x = ((s32)p - v) & 7;
            for (i = 0; i < 40; i += 5) {
                *dst++ = hero_value_decode_table[k + ((x + i) & 7) * 255];
            }
            ((u32 *)buf)[0] ^= (u32)p;
            ((u32 *)buf)[1] ^= ((u32 *)buf)[0];
            v = ((u32 *)buf)[1];
        }
        if ((v ^ 0x14) != 0 && ratchet->f2548 != team && mp_hero_is_connected(ratchet) != 0) {
            goto done;
        }
fail:
        target_uid = -1;
        target = 0;
done:;
    }
    if (target != 0) {
        f32 d = vec_distance_squared(&target->pos, &pos);
        if (func_L39_0055D7F8(target) == 0 ? vars->f254 < d : vars->f20C < d) {
            target_uid = -1;
        }
    }
    if (target_uid == -1) {
        target_uid = node_turret_choose_target((u8 *)turret, 1);
    }
    return target_uid;
}
/* localdecomp:end func_L39_0055FF88 */
