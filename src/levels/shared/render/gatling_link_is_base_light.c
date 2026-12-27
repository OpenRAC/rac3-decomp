#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L40_00424B10 */
/*
 * Tells whether a moby is a Base Light (class 0xCBE).
 * @param arg0 the moby.
 */
s32 gatling_link_is_base_light(struct Moby *moby) {
    return (moby->oclass) == 0xCBE;
}
/* localdecomp:end func_L40_00424B10 */

/* localdecomp:start func_L40_00424B20 */
extern s32 gatling_link_is_base_light(struct Moby *arg0);
extern struct Moby *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern int *team_code_table[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x238];
    /* 0x238 */ s32 moby_index;
} GatlingLinkIsBaseLightMoby;


/*
 * Gives a gatling turret's team from the Base Light it is linked to (index in pVar +0x238); -1
 * when it has no link.
 * @param a0 the turret moby.
 */
s32 gatling_team_from_light(GatlingLinkIsBaseLightMoby *moby) {
    s32 team = -1;
    if (moby->moby_index >= 0) {
        if (gatling_link_is_base_light((u8 *)moby_array + (moby->moby_index << 8))) {
            s32 *light_pvar = moby_array[moby->moby_index].pvar;
            int *p = team_code_table[0] + light_pvar[0x1C / 4];
            team = p[0x22];
        }
    }
    return team;
}
/* localdecomp:end func_L40_00424B20 */

/* localdecomp:start func_L40_00424BA0 */

extern u8 *coll_hit_moby[];
extern u8 *coll_line(GatlingVec4 *a0, GatlingVec4 *a1, s32 a2, s32 a3, s32 t0);

/*
 * Casts a line (mask 18) from one point to another and returns the hit, except that hits on class
 * 4220, 4222 or 4290 (0x107C, 0x107E and 0x10C2: player vehicles) are ignored.
 * @param from the start.
 * @param to the end.
 * @param arg the moby to ignore.
 * @return the hit, or 0.
 */
u8 *sight_line_blocked_hit(GatlingVec4 *start, GatlingVec4 *end, s32 target_body) {
    GatlingVec4 p0;
    GatlingVec4 p1;
    u8 *hit;
    struct Moby *hit_moby;
    s16 class_id;

    p0 = *start;
    p1 = *end;
    hit = coll_line(&p0, &p1, 18, target_body, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0) {
            class_id = hit_moby->oclass;
            if (class_id == 4220 || class_id == 4222 || class_id == 4290) {
                hit = 0;
            }
        }
    }
    return hit;
}
/* localdecomp:end func_L40_00424BA0 */

/* localdecomp:start func_L40_00424C20 */
typedef struct {
    /* 0x000 */ u8 pad[0x2A0];
    /* 0x2A0 */ s32 unk_2A0;
} V_424328;
extern void moby_set_state(struct Moby *, s32, s32);

/*
 * Clears the turret's idle flag (pVar +0x2A0) and, when it is in state 1 or 4, goes to state 2.
 * @param m the turret moby.
 */
void gatling_turret_wake(struct Moby *moby) {
    V_424328 *pvar = moby->pvar;
    if (pvar->unk_2A0 != 0) {
        pvar->unk_2A0 = 0;
        if (moby->state == 1 || moby->state == 4) {
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L40_00424C20 */

/* localdecomp:start func_L40_00424C68 */
extern void gatling_turret_wake(struct Moby *m);
typedef struct {
    /* 0x000 */ u8 pad[0x220];
    /* 0x220 */ u32 uid;
    /* 0x224 */ u8 unk_224[0x2A0 - 0x224];
    /* 0x2A0 */ s32 unk_2A0;
} GatlingTargetWatchVars;
typedef struct {
    /* 0x000 */ u8 pad[3];
    /* 0x003 */ u8 type;
    /* 0x004 */ u8 unk_04[0x2D8 - 4];
    /* 0x2D8 */ u8 *ratchet;
    /* 0x2DC */ u8 *ratchet2;
} GatlingTargetGuber;
extern struct MobyGuber *guber_find(u32);
extern s32 mp_hero_is_connected(void *);

/*
 * Checks that the unit the turret tracks (UID in pVar +0x220) is alive; a vehicle counts as alive
 * when either occupant is. When it is not (or there is none), the idle flag is set and a turret in
 * state 2 or 3 goes to state 4; when it is alive again the turret wakes (gatling_turret_wake).
 * @param m the turret moby.
 */
void gatling_turret_check_target_alive(struct Moby *moby) {
    GatlingTargetWatchVars *pvar = moby->pvar;
    GatlingTargetGuber *target;
    s32 alive;

    if (pvar->uid == 0xFFFFFFFF) {
        gatling_turret_wake(moby);
        return;
    }
    alive = 1;
    target = (GatlingTargetGuber *)guber_find(pvar->uid);
    if (target != 0) {
        switch (target->type & 0xF) {
        case 3:
            if (target->ratchet != 0 || target->ratchet2 != 0) {
                s32 a = mp_hero_is_connected(target->ratchet);
                s32 b = mp_hero_is_connected(target->ratchet2);
                s32 any = 0;
                if (a != 0 || b != 0) {
                    any = 1;
                }
                alive = any;
            }
            break;
        case 0:
            alive = mp_hero_is_connected(target);
            break;
        }
    }
    if (alive == 0) {
        if (pvar->unk_2A0 == 0) {
            pvar->unk_2A0 = 1;
            if (moby->state == 2 || moby->state == 3) {
                moby_set_state(moby, 4, -1);
            }
        }
    } else if (pvar->unk_2A0 != 0) {
        gatling_turret_wake(moby);
    }
}
/* localdecomp:end func_L40_00424C68 */

/* localdecomp:start func_L40_00424D98 */
typedef struct MobyGuber MobyGuber;
typedef struct {
    u8 pad0[16];
    s32 (*fn)(MobyGuber *);
} MobyGuberVtable;
struct MobyGuber {
    u8 pad0[20];
    MobyGuberVtable *vt;
};

extern u8 *vehicle_find(u32);
extern MobyGuber *guber_find(u32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ s32 unk_2D0;
} GatlingLinkIsBaseLightUid;


/*
 * Returns the moby of a guber: for a vehicle (type 3) the word at +720 of its record, otherwise
 * the result of the guber's vtable slot 0x10 (get_moby). 0 when not found.
 * @param a0 the guber UID.
 */
s32 guber_moby_by_uid(u32 uid) {
    s32 result = 0;
    MobyGuber *guber;
    if (((uid >> 24) & 0xF) == 3) {
        result = ((GatlingLinkIsBaseLightUid *)vehicle_find(uid))->unk_2D0;
    } else {
        guber = guber_find(uid);
        if (guber != 0) {
            result = guber->vt->fn(guber);
        }
    }
    return result;
}
/* localdecomp:end func_L40_00424D98 */

/* localdecomp:start func_L40_00424E00 */
extern u8 *moby_guber_event_find(s32, s32, s32);
extern void guber_event_read(u8 *, void *, s32);

/*
 * Reads a kind-2 event of a moby (marking it read, +0x54 = 0): a float, and 8 bytes into the
 * second argument.
 * @param a0 the moby.
 * @param a1 receives 8 bytes.
 * @return the float, or 0.
 */
f32 moby_guber_event_read_value(s32 moby, void *out) {
    f32 value = 0.0f;
    u8 *event = moby_guber_event_find(moby, 2, 1);
    if (event != 0) {
        event[84] = 0;
        guber_event_read(event, &value, 4);
        guber_event_read(event, out, 8);
    }
    return value;
}
/* localdecomp:end func_L40_00424E00 */
