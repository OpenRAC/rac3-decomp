#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/enemy.h"

/* declared by functions of L40_00424920.c, which this file was cut from */
extern u8 *moby_guber_event_find(s32, s32, s32);

/* localdecomp:start func_L40_00424F88 */
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern void guber_event_write(s32 a0, void *a1, s32 a2);
/*
 * Sends the gatling turret's "set target" event (kind 0, delay 250) with the target UID (-1 for
 * none). gatling_turret_event reads it.
 * @param turret the turret moby
 * @param target_uid the new target.
 */
void gatling_event_send_set_target(s32 turret, s32 target_uid) {
    s32 uid_copy;
    s32 event = moby_guber_event_new(turret, 0, 0, 250);
    uid_copy = target_uid;
    guber_event_write(event, &uid_copy, 4);
}
/* localdecomp:end func_L40_00424F88 */

/* localdecomp:start func_L40_00424FD0 */
extern u8 *moby_guber_event_find(s32 a0, s32 a1, s32 a2);
extern void guber_event_remove(u8 *a0);

/*
 * Sends the turret's "destroyed" event (kind 1, delay 250) with the 8 bytes of damage each player
 * did; a pending kind-2 (damage) event, when it has data, is then handled and dropped
 * (`guber_event_remove`).
 * @param turret the turret moby
 * @param damage_by_player pointer to 8 bytes.
 */
void gatling_event_send_destroyed(s32 turret, s32 damage_by_player) {
    u8 *damage_event;

    ((void (*)(u8 *a0, s32 a1, s32 a2))guber_event_write)(((u8 * (*)(s32 a0, s32 a1, s32 a2, s32 a3))moby_guber_event_new)(turret, 1, 0, 250), damage_by_player, 8);
    damage_event = moby_guber_event_find(turret, 2, 0);
    if (damage_event != 0 && damage_event[85] != 0) {
        guber_event_remove(damage_event);
    }
}
/* localdecomp:end func_L40_00424FD0 */

/* localdecomp:start func_L40_00425050 */
/*
 * 1 when the turret has a queued event of kind 0 (set target).
 * @return 1 or 0.
 */
s32 gatling_event_pending_kind0(s32 turret) {
    return ((s32 (*)(s32, s32, s32))moby_guber_event_find)(turret, 0, 0) != 0;
}
/* localdecomp:end func_L40_00425050 */

/* localdecomp:start func_L40_00425078 */
/*
 * 1 when the turret has a queued event of kind 1 (destroyed).
 * @return 1 or 0.
 */
s32 gatling_event_pending_kind1(s32 turret) {
    return ((s32 (*)(s32, s32, s32))moby_guber_event_find)(turret, 1, 0) != 0;
}
/* localdecomp:end func_L40_00425078 */

/* localdecomp:start func_L40_004250A0 */
#include "vu0.h"


extern u8 siege_match_state[];
extern u8 ranger_debris_pieces[] __attribute__((section(".sdata")));
extern u8 *moby_array;

extern void guber_event_read(void *, void *, s32);
extern s32 guber_moby_by_uid(s32);
extern void moby_set_state(void *, s32, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern void vec_scale(void *, void *, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void tie_hide_nearest(void *, s32);

static inline void acc8(u8 *b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        ((struct { u8 _p[0x58]; f32 a[8]; } *)siege_match_state)->a[i] += b[i];
    }
}

/* gatling_turret_event: the gatling turret's guber event handler. Kind 0: the target UID (pVar +0x220) with the event's time, ignoring an older one; resolves it to a moby and aims there, or goes to state 4 (retract) for none.
 * Kind 1: destroyed: adds the 8 damage bytes to the per-player damage totals (`siege_match_state` +0x58), explodes (when in view), clears its health and goes to state 5 and hides its three linked parts.
 * Kind 2: takes the damage float off its health and adds the damage bytes. (The dead clamp at the end of kind 2 is a FAKEMATCH, see its comment.)
 * @param turret the turret moby
 * @param event the event */
void gatling_turret_event(struct Moby *turret, u32 *event) {
    struct ClassL40_004250a0Vars *pvars = turret->pvar;
    struct ClassL40_004250a0NetVars *net_vars = &pvars->unk_220;
    struct Moby *target_moby;
    struct DamageRecord *x;
    u8 *turret_pos;
    struct Moby *part1;
    struct Moby *part2;
    struct Moby *part3;
    s32 part_index;
    u32 event_time;
    vu0_v4 v;
    vu0_v4 blast_sphere;
    f32 damage;

    pvars->unk_2A0 = 0;
    switch (event[0] & 0xF) {
    case 0:
        if (net_vars->unk_08 != 0) {
            return;
        }
        event_time = event[1] + (event[0] >> 13);
        if (net_vars->event_time >= (s32)event_time) {
            return;
        }
        net_vars->event_time = event_time;
        guber_event_read(event, net_vars, 4);
        if (pvars->unk_220 != -1) {
            if ((pvars->target_moby = guber_moby_by_uid(pvars->unk_220)) != 0) {
                if (turret->state == 1 || turret->state == 4) {
                    moby_set_state(turret, 2, -1);
                }
                target_moby = pvars->target_moby;
                pvars->position = target_moby->position;
                x = moby_damage_record(target_moby);
                if (x != 0) {
                    vec_scale(&v, (u8 *)pvars->target_moby + 0xE0, x->aim_height * -0.5f);
                    vec_add_ab(&pvars->position, &pvars->position, &v);
                }
                pvars->position2 = pvars->position;
                return;
            }
            if (turret->state == 1) {
                return;
            }
            moby_set_state(turret, 4, -1);
            return;
        } else {
            pvars->target_moby = 0;
            if (turret->state == 1) {
                return;
            }
            moby_set_state(turret, 4, -1);
            return;
        }
    case 1:
        guber_event_read(event, &v, 8);
        acc8((u8 *)&v);
        if (turret->state != 5) {
            turret_pos = &turret->position;
            blast_sphere = *(vu0_v4 *)turret_pos;
            blast_sphere.w = 3.5f;
            if (sphere_in_view_mp(&blast_sphere, 0, turret->update_dist) != -1) {
                moby_play_sound_mp(1, 0, turret);
                explosion_spawn(turret_pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_break_apart(turret, 0x1FF, ranger_debris_pieces, 1, 0x23, -1.0f, 3.0f, 7.0f, 6.0f, 12.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            }
            moby_set_state(turret, 5, -1);
        }
        net_vars->unk_08 = 1;
        net_vars->unk_0C = event[1];
        net_vars->unk_00 = -1;
        pvars->new_health = 0.0f;
        pvars->target_moby = 0;
        turret->collision = 0;
        turret->mode_flags = (turret->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop_mp(turret, 1);
        part_index = pvars->part_index_284;
        if (part_index >= 0) {
            part1 = (struct Moby *)moby_array;
            part1 = (struct Moby *)((u8 *)part1 + (part_index << 8));
            part1->collision = 0;
            part1->mode_flags = (part1->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(part1, 1);
            tie_hide_nearest(part1, pvars->group_290);
        }
        part_index = pvars->part_index_288;
        if (part_index >= 0) {
            part2 = (struct Moby *)moby_array;
            part2 = (struct Moby *)((u8 *)part2 + (part_index << 8));
            part2->collision = 0;
            part2->mode_flags = (part2->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(part2, 1);
            tie_hide_nearest(part2, pvars->group_294);
        }
        part_index = pvars->part_index_28C;
        if (part_index >= 0) {
            part3 = (struct Moby *)moby_array;
            part3 = (struct Moby *)((u8 *)part3 + (part_index << 8));
            part3->collision = 0;
            part3->mode_flags = (part3->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop_mp(part3, 1);
            tie_hide_nearest(part3, pvars->group_298);
        }
        break;
    case 2:
        guber_event_read(event, &damage, 4);
        guber_event_read(event, &v, 8);
        acc8((u8 *)&v);
        if (net_vars->unk_08 == 0) {
            if ((s32)event[1] > net_vars->unk_0C) {
                f32 hp = pvars->new_health;
                f32 max_health = (f32)pvars->max_health;
                f32 health_left = hp - damage;
                f32 new_health;
                if (0.0f < health_left) {
                    new_health = health_left;
                } else {
                    new_health = 0.0f;
                }
                pvars->new_health = new_health;
                /* Dead store (hp is not read again), and the only use of cap, the s16 at vars + 0x34
                 * (`moby_guber_event_write_value` compares the damage it sends with 0.05 of it). flow deletes `hp = cap`;
                 * the emptied branch, its compare and cap's lh/cvt stay until after allocation. In global-alloc
                 * cap holds $f2 and the compare keeps hp live past the result, so hp takes $f3 and res $f4:
                 * retail's lwc1 $f3 / swc1 $f4 with $f2 unused. flow2 deletes the branch, the compare and the
                 * loads, so none of them is in the output. Retail's empty $f2 needs a float value that is
                 * allocated and then deleted after reload, which no live form gives. Retail does not show which
                 * value the original compared: any float read before the clamp and compared with the old health
                 * gives the same code; this one is a field the class has. Precedents:
                 * rac2 src/levels/11_joba/L11_004456A0-g8.c and src/game/00326A10-g8.c (a value read only for a
                 * dead test: "its load and compare go at flow2, after allocation", leaving a register unused);
                 * rac3 `shuttle_fly_path` and `rider_carrier_move` (dead clamps whose branch and compare go after
                 * allocation; in `rider_carrier_move` the compare keeps a value live so global.c picks another
                 * register). */
                /* FAKEMATCH: dead clamp (hp is not read again); the branch keeps hp live so global-alloc gives retail's $f3/$f4 */
                if (hp > max_health) {
                    hp = max_health;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_004250A0 */
