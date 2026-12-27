#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_three_eyed_reinstate.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "vu0.h"
#include "structs/enemies_types.h"
#include "structs/cuboid.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

/* localdecomp:start func_L04_00362CE0 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Puts the Three-Eyed Tyhrranoid back into play at its home point and facing: restores its
   scale, collision and visibility, spawns its gun if it has none, and switches to state 0xB. */
void tyhrranoid_three_eyed_reinstate(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct MobyClass *moby_class;
    struct Moby *gun;
    s32 collision;
    pvars->damage.swallowed = 0;
    pvars->damage.sucked_in = 0;
    pvars->damage.infected = 0;
    qzero(&moby->rotation);
    moby_class = moby->pclass;
    moby->scale = moby_class->scale;
    moby->position = pvars->start_position;
    moby->rotation.z = pvars->yaw;
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= moby_class->mode_flags & 0x1000;
    collision = moby_class->collision;
    moby->mode_flags &= ~2;
    moby->collision = collision;
    if (pvars->gun == 0) {
        gun = moby_spawn(0x194E, 0x80);
        pvars->gun = gun;
        if (gun != 0) {
            moby_follow_parent(gun, moby);
            ((struct Moby *)pvars->gun)->draw_dist = moby->draw_dist;
            pvars->unk_240 = pvars->gun;
        }
    }
    moby_set_state(moby, 0xB, 3);
    if (moby->cur_seq != 3) {
        moby_anim_blend(moby, 3, 0, 0);
    }
    if (pvars->path_index2 != -1) {
        moby_set_state(moby, 9, -1);
    }
}
/* localdecomp:end func_L04_00362CE0 */

/* localdecomp:start func_L04_00362DF0 */
extern struct DamageRecord *moby_damage_record(void *);
extern struct HitReaction *moby_reaction_vars(struct Moby *);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
} TyhrranoidThreeEyedReinstateDamageRecord;


/* Puts the Tyhrranoid to sleep: refills its health, clears its damage and target records, hides
   it, turns off its collision and sounds, and switches to state 0x1A, substate 7. */
void tyhrranoid_three_eyed_go_dormant(struct Moby *moby) {
    s32 i;
    TyhrranoidThreeEyedReinstateDamageRecord *damage_record;
    struct HitReaction *target_info;
    moby->unk_7F = 0;
    damage_record = moby_damage_record(moby);
    *(f32 *)damage_record = damage_record->unk_04;
    target_info = moby_reaction_vars(moby);
    target_info->flags = 0;
    target_info->pulse.to[0] = 0;
    target_info->pulse.to[2] = 0;
    target_info->pulse.to[1] = 0;
    enemy_find_target(moby, -1, 0, 0, 0, 0, 3, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    moby->collision = 0;
    moby->hit = 0xFF;
    moby->mode_flags = (moby->mode_flags | 0x43) & ~0x1000;
    moby_sounds_stop(moby, 1);
    for (i = 0; i < 0x34; i++) {
        if (sound_slot_active_for_moby(moby, i) != 0) {
            sound_stop(i);
        }
    }
    moby_set_state(moby, 0x1A, 7);
}
/* localdecomp:end func_L04_00362DF0 */

/* localdecomp:start func_L04_00362EF0 */
/* Returns 1 when the moby is dormant (substate 7, state 0x1A). */
u8 tyhrranoid_three_eyed_is_dormant(struct Moby *moby) {
    long dormant = 0;
    if (moby->behavior == 7) {
        s32 t = moby->state == 0x1A;
        dormant = t;
    }
    return dormant;
}
/* localdecomp:end func_L04_00362EF0 */

/* localdecomp:start func_L04_00362F18 */
extern s32 moby_substate_entered(void *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 tyhrranoid_three_eyed_target_behind_post(struct Moby *, void *);
extern s32 moby_is_triggered(void *);
extern void moby_play_sound(s32, s32, void *);
extern u8 *shape_group_table;
extern u8 *moby_array;


/*
 * Checks for reasons to leave the current behavior and returns 1 if it did: with a target (+0x234
 * == 1), its trigger moby (if it has one) set and a short random delay over, it enters an attack
 * state; if a group mate raised the alert flag it enters state 6. Inside the alert area it moves
 * to state 10.
 */
s32 tyhrranoid_three_eyed_check_combat_start(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    TyhrranoidThreeEyedReinstateAlertArea *alert_area;
    s32 released;
    if (moby_substate_entered(moby) != 0 && pvars->unk_374 == 0 && pvars->timer_2F6 == 0) {
        /* (n * 5 + 2) / 6 turns a count of 60 Hz frames into 50 Hz frames. */
        pvars->timer_2F6 = (rand_int(0, 40) * 5 + 2) / 6;
    }
    released = 1;
    if (pvars->moby_index != -1 && moby_is_triggered(moby_array + (pvars->moby_index << 8)) == 0) {
        released = 0;
    }
    if (pvars->target_info.valid == 1 && released != 0 && timer_tick_short(&pvars->timer_2F6) != 0) {
        if (pvars->unk_504 != 0) {
            moby_play_sound(2, 0, moby);
        }
        moby_set_state(moby, 0xB, 3);
        if (pvars->path_index2 != -1) {
            moby_set_state(moby, 9, -1);
        } else if (pvars->unk_304 != -1) {
            moby_set_state(moby, 10, -1);
        } else if (pvars->area_index_38C != -1 && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0)) {
            moby_set_state(moby, 10, -1);
        } else if (pvars->unk_308 != 0 && pvars->damage.infected == 0) {
            if (0.5f < vec_distance_xy(&moby->position, &pvars->start_position)) {
                moby_set_state(moby, 10, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, 0xD, -1);
            }
        }
        if (pvars->unk_4E8 != 0) {
            moby_set_state(moby, 0xC, -1);
        }
        return 1;
    }
    if (pvars->unk_4D8 != 0) {
        if (pvars->area_index_4D4 != -1 && (alert_area = shape_group_table + pvars->area_index_4D4 * 0x30, alert_area->unk_32 != 0)) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            moby_set_state(moby, 10, 4);
        }
        return 0;
    }
    if (pvars->unk_2F8 != 0 && timer_tick_short(&pvars->timer_2F6) != 0) {
        moby_set_state(moby, 6, 2);
        pvars->unk_2F8 = 0;
        if (pvars->timer_2F0 < 0xFA) {
            pvars->timer_2F0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362F18 */

/* localdecomp:start func_L04_003631D0 */
extern s32 level_current;

/* Like the check above without the alert flag: once it has a target and a short random delay has
   run out, picks an attack state and returns 1. */
s32 tyhrranoid_three_eyed_check_combat_start_no_alert(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    if (moby_substate_entered(moby) != 0 && pvars->unk_374 == 0 && pvars->timer_2F6 == 0) {
        if (level_current == 0x1D) {
            pvars->path_index2 = -1;
        }
        pvars->timer_2F6 = (rand_int(0, 40) * 5 + 2) / 6;
    }
    if (pvars->target_info.valid != 1) {
        return 0;
    }
    if (timer_tick_short(&pvars->timer_2F6) != 0) {
        if (level_current != 0x1D || pvars->unk_4D8 == 0) {
            moby_set_state(moby, 0xB, 3);
            if (pvars->path_index2 != -1) {
                moby_set_state(moby, 9, -1);
            } else if (pvars->unk_304 != -1 || (pvars->area_index_38C != -1 && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0))) {
                moby_set_state(moby, 10, -1);
            } else if (pvars->unk_308 != 0 && pvars->damage.infected == 0) {
                if (0.5f < vec_distance_xy(&moby->position, &pvars->start_position)) {
                    moby_set_state(moby, 10, -1);
                } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                    moby_set_state(moby, 0x12, -1);
                } else {
                    moby_set_state(moby, 0xD, -1);
                }
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003631D0 */

/* localdecomp:start func_L04_00363388 */

/*
 * With a target (+0x234 == 1), picks an attack state right away and returns 1. Otherwise, inside
 * the alert area, moves to state 10, substate 4, and returns 0.
 */
s32 tyhrranoid_three_eyed_check_combat_start_now(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    TyhrranoidThreeEyedReinstateAlertArea *alert_area;
    if (pvars->target_info.valid == 1) {
        moby_set_state(moby, 0xB, 3);
        if (pvars->path_index2 != -1) {
            moby_set_state(moby, 9, -1);
        } else if (pvars->unk_304 != -1) {
            moby_set_state(moby, 0xA, -1);
        } else if (pvars->area_index_38C != -1
            && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0)) {
            moby_set_state(moby, 0xA, -1);
        } else if (pvars->unk_308 != 0 && pvars->damage.infected == 0) {
            if (0.5f < vec_distance_xy(&moby->position, &pvars->start_position)) {
                moby_set_state(moby, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, 0xD, -1);
            }
        }
        if (pvars->unk_4E4 != 0) {
            moby_set_state(moby, 0xD, -1);
        }
        return 1;
    }
    if (pvars->unk_4D8 != 0 && pvars->area_index_4D4 != -1
        && (alert_area = shape_group_table + pvars->area_index_4D4 * 0x30, alert_area->unk_32 != 0)) {
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        moby_set_state(moby, 0xA, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_00363388 */

/* localdecomp:start func_L04_00363520 */
extern void alert_group_e81e0(s32, s32);

/* On entering the substate with no target, goes back to non-combat behavior (walking to the
   start point, standing, or state 6) and returns 1. On level 0x1D it can instead head into the
   alert area. */
s32 tyhrranoid_three_eyed_check_lost_target(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    TyhrranoidThreeEyedReinstateAlertArea *alert_area;
    if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0) {
        if (moby->group != 0xFF) {
            alert_group_e81e0(moby->group, 0);
        }
        if (pvars->path_index2 == -1) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 8);
            }
            moby_set_state(moby, 4, 2);
            if (pvars->unk_318 != 0) {
                moby_set_state(moby, 7, -1);
            }
            if (pvars->unk_4E4 != 0) {
                if (moby->cur_seq != 1) {
                    moby_anim_blend(moby, 1, 0, 8);
                }
                moby_set_state(moby, 4, 2);
            }
        } else {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            moby_set_state(moby, 6, 2);
        }
        pvars->timer_2F0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        return 1;
    }
    if (level_current == 0x1D && pvars->unk_4D8 != 0 && pvars->area_index_4D4 != -1
        && (alert_area = shape_group_table + pvars->area_index_4D4 * 0x30, alert_area->unk_32 != 0)) {
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
        moby_set_state(moby, 10, 4);
    }
    return 0;
}
/* localdecomp:end func_L04_00363520 */

/* localdecomp:start func_L04_003636F0 */
extern s32 anim_frame_reached(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern void tyhrranoid_three_eyed_die(struct Moby *);
extern void death_list_add(void *, s32, void *);
extern void tyhrranoid_two_eyed_death_callback(void *);

/* Runs the knockback update. Returns 5 and removes the enemy if it died from the knockback or a
   fall; returns 1 after recovering from a hit, having picked the next state; otherwise 0. */
s32 tyhrranoid_three_eyed_check_knockback(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    s32 knockback;
    if (pvars->damage.health <= 0.0f) {
        pvars->probe_offset = pvars->probe_range = 1.25f;
    }
    pvars->walker.max_slope = 0.785398185f;
    knockback = enemy_knockback_update(moby, pvars->unk_160);
    pvars->walker.max_slope = 1.48352981f;
    if ((knockback & 1) || (moby->prev_seq == 0x15 && anim_frame_reached(moby, 23.0f) != 0)
        || (pvars->damage.health <= 0.0f && moby->state_time > 100)) {
        tyhrranoid_three_eyed_die(moby);
        death_list_add(moby, 0, tyhrranoid_two_eyed_death_callback);
        return 5;
    }
    if (knockback & 2) {
        if (pvars->target_info.valid == 1) {
            if (pvars->unk_304 != -1) {
                moby_set_state(moby, 0xA, 3);
            } else if (pvars->unk_308 != 0 && pvars->damage.infected == 0) {
                if (0.5f < vec_distance_xy(&moby->position, &pvars->start_position)) {
                    moby_set_state(moby, 0xA, 3);
                } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                    moby_set_state(moby, 0x12, 3);
                } else {
                    moby_set_state(moby, 0xD, 3);
                }
            } else if (pvars->area_index_38C != -1
                && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0)) {
                moby_set_state(moby, 0xA, 3);
            } else {
                moby_set_state(moby, 0xB, 3);
            }
        } else {
            moby_set_state(moby, 6, 2);
            pvars->timer_2F0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            if (*(long *)&pvars->blocker_index != -1) {
                moby_set_state(moby, 5, 6);
            }
            if (pvars->path_index != -1) {
                moby_set_state(moby, 2, -1);
            } else if (pvars->unk_318 == 0) {
                moby_set_state(moby, 4, -1);
            } else if (pvars->unk_4E4 != 0) {
                moby_set_state(moby, 3, -1);
            }
        }
        pvars->damage.unk_31[0] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003636F0 */

/* localdecomp:start func_L04_003639A0 */
extern s32 moby_group_count(s32, s32, s32);

/*
 * Waits for the moby to be destroyed and the moby group to be cleared (or for a target to appear),
 * then sets state 1 and returns 2; returns 0 while still waiting.
 */
s32 tyhrranoid_three_eyed_wait_for_release(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    s32 released = 1;
    s32 blocker_index = pvars->blocker_index;
    struct Moby *blocker;
    struct DamageRecord *damage_record;
    if (blocker_index != -1) {
        blocker = moby_array + (blocker_index << 8);
        if (blocker != 0 && blocker->state != 0xFE && blocker->state != 0xFD) {
            damage_record = moby_damage_record(blocker);
            if (damage_record == 0 || 0.0f < *(f32 *)damage_record) {
                released = 0;
            }
        }
    }
    if (pvars->group != -1 && moby_group_count(pvars->group, -1, 1) != 0) {
        released = 0;
    }
    if (released != 0 || pvars->target_info.valid == 1) {
        pvars->blocker_index = -1;
        pvars->group = -1;
        pvars->unk_2E0 = pvars->unk_2E8;
        moby_set_state(moby, 1, 1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003639A0 */

/* localdecomp:start func_L04_00363AA0 */
extern s32 moby_state_entered();
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);

/* Walks along the patrol path. When the path is done, switches to state 3 and returns 1. */
s32 tyhrranoid_three_eyed_patrol_walk(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0024f, 0.040000003f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
    }
    if (walker_follow_path_by_index(moby, pvars->path_index) != 0) {
        moby_set_state(moby, 3, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363AA0 */

/* localdecomp:start func_L04_00363B60 */
extern f32 rand_range(f32, f32);
extern s32 map_path_start_by_index(void *, s32, s32, s32);
extern s32 *map_path_table[];

/* Plays an idle animation at a random speed. When it ends, turns back along the patrol path
   (state 2), or without a path goes to state 4; returns 1 then. */
s32 tyhrranoid_three_eyed_patrol_pause(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    s32 *path;
    f32 distance_to_start;
    if (moby_state_entered(moby) != 0) {
        moby->anim_speed = rand_range(0.85000002f, 1.15f);
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, (s32)((rand_range(4.0f, 12.0f) * 5.0f + 2.0f) / 6.0f));
        }
    }
    if (moby->anim_flags & 2) {
        if (pvars->path_index != -1) {
            path = map_path_table[pvars->path_index];
            moby_set_state(moby, 2, -1);
            distance_to_start = vec_distance_xy(&moby->position, path + 4);
            if (vec_distance_xy(&moby->position, path + path[0] * 4) < distance_to_start) {
                map_path_start_by_index(moby, pvars->path_index, 0, path[0] - 1);
            } else {
                map_path_start_by_index(moby, pvars->path_index, path[0] - 1, 0);
            }
        } else {
            moby_set_state(moby, 4, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00363B60 */

/* localdecomp:start func_L04_00363D00 */
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_step(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 timer_tick(void *);

/*
 * Wanders between random points 2 to 6 units from home, staying inside the wander area if there is
 * one. After a random time switches to state 3 and returns 1.
 */
s32 tyhrranoid_three_eyed_wander(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    f32 angle;
    f32 radius;
    u8 *goal;
    u8 *goal_again;
    if (moby_state_entered(moby) != 0) {
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        goal = &pvars->wander_point;
        angle = rand_angle();
        radius = rand_range(2.0f, 6.0f);
        qzero(&pvars->wander_point);
        pvars->wander_point.x = fast_cos(angle) * radius;
        pvars->wander_point.y = fast_sin(angle) * radius;
        vec_add_ab(&pvars->wander_point, &pvars->wander_point, &pvars->start_position);
        if (pvars->zone != -1 && point_in_shape_group(goal, pvars->zone) == 0) {
            pvars->wander_point = pvars->start_position;
        }
        pvars->timer_360 = rand_int(0x12C, 0x212);
        walker_set_params(moby, 0.0024f, 0.040000003f, 0.010053097f, 0.25132743f);
    }
    if (pvars->unk_4E4 == 0) {
        goal_again = &pvars->wander_point;
        walker_step(moby, goal_again, moby->rotation.z);
        angle_approach(&moby->rotation.z, fast_atan2(pvars->wander_point.x - moby->position.x, pvars->wander_point.y - moby->position.y), pvars->unk_370, 0.0018151426f, 0.0018151426f, 0.034906588f, 0);
        if (vec_distance_xy(&moby->position, goal_again) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(2.0f, 6.0f);
            qzero(&pvars->wander_point);
            pvars->wander_point.x = fast_cos(angle) * radius;
            pvars->wander_point.y = fast_sin(angle) * radius;
            vec_add_ab(&pvars->wander_point, &pvars->wander_point, &pvars->start_position);
            if (pvars->zone != -1 && point_in_shape_group(goal_again, pvars->zone) == 0) {
                pvars->wander_point = pvars->start_position;
            }
        }
        if (timer_tick(&pvars->timer_360) == 0) {
            return 0;
        }
    }
    moby_set_state(moby, 3, -1);
    return 1;
}
/* localdecomp:end func_L04_00363D00 */

/* localdecomp:start func_L04_00363F80 */
extern s32 walker_l04_follow_path(struct Moby *, s32 *);
extern void matrix_to_angles(void *, void *);


/*
 * Runs along the path. At its end, or within 6 units of the target, drops the path, picks the next
 * combat state and returns 1. With +0x4E4 set it follows the path in 3D.
 */
s32 tyhrranoid_three_eyed_run_path(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    TyhrranoidThreeEyedReinstateAlertArea *patrol_area;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, 8);
        }
    }
    if (pvars->unk_4E4 != 0) {
        if (walker_l04_follow_path(moby, map_path_table[pvars->path_index2]) == 0
            && (!(vec_distance_xy(&moby->position, &pvars->target_info.position) < 6.0f) || pvars->unk_4A4 != 0)) {
            return 0;
        }
        if (pvars->unk_508 != 0) {
            moby->mode_flags &= ~0x100;
            matrix_to_angles(moby->matrix, &moby->rotation);
            pvars->unk_4E4 = 0;
        }
        pvars->path_index2 = -1;
        if (pvars->unk_304 != -1) {
            moby_set_state(moby, 0xA, -1);
        } else if (pvars->area_index_38C != -1 && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0)) {
            moby_set_state(moby, 0xA, -1);
        } else if (pvars->unk_308 != 0 && pvars->damage.infected == 0) {
            if (0.5f < vec_distance_xy(&moby->position, &pvars->start_position)) {
                moby_set_state(moby, 0xA, -1);
            } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
                moby_set_state(moby, 0x12, -1);
            } else {
                moby_set_state(moby, 0xD, -1);
            }
        } else {
            moby_set_state(moby, 0xB, -1);
        }
        if (level_current == 0x10 && pvars->unk_4E4 != 0) {
            moby_set_state(moby, 0xD, -1);
        }
        return 1;
    }
    if (walker_follow_path_by_index(moby, pvars->path_index2) == 0
        && (!(vec_distance_xy(&moby->position, &pvars->target_info.position) < 6.0f) || pvars->unk_4A4 != 0)) {
        return 0;
    }
    if (pvars->unk_508 != 0) {
        pvars->unk_4E4 = 0;
    }
    pvars->path_index2 = -1;
    if (pvars->unk_304 != -1) {
        moby_set_state(moby, 0xA, -1);
    } else if (pvars->area_index_38C != -1 && (patrol_area = shape_group_table + pvars->area_index_38C * 0x30, patrol_area->unk_32 != 0)) {
        moby_set_state(moby, 0xA, -1);
    } else if (pvars->unk_308 != 0 && pvars->damage.infected == 0) {
        if (0.5f < vec_distance_xy(&moby->position, &pvars->start_position)) {
            moby_set_state(moby, 0xA, -1);
        } else if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
            moby_set_state(moby, 0x12, -1);
        } else {
            moby_set_state(moby, 0xD, -1);
        }
    } else {
        moby_set_state(moby, 0xB, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_00363F80 */

/* localdecomp:start func_L04_003642B8 */

extern s32 level_current_003642B8;
__asm__(".extern D_001D545C_003642B8, 4");
extern f32 tyhrranoid_three_eyed_leap_forward_speed;
extern f32 tyhrranoid_three_eyed_leap_rise_speed;
extern f32 tyhrranoid_three_eyed_leap_takeoff_frame;
extern s32 tyhrranoid_three_eyed_leap_sequence;
__asm__(".extern D_L04_001DD748, 4");
__asm__(".extern D_L04_001DD74C, 4");
__asm__(".extern D_L04_001DD73C, 4");
__asm__(".extern D_L04_001DD738, 4");
extern u8 *cuboid_table;
__asm__(".extern D_L04_001DFE80, 16");
__asm__(".extern D_L04_001DFA4C, 16");
extern u8 coll_result_normal[];

extern void nav_goal_set_point(void *, void *, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_anim_cut(void *, s32, s32);
extern s32 walker_turn_towards(void *, f32);
extern void nav_goal_update(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern void walker_frame_move_to(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} TyhrranoidThreeEyedReinstatePoint;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} TyhrranoidThreeEyedReinstatePoint2;


typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} TyhrranoidThreeEyedReinstateShapeGroupTable;


/* Moves to a goal point, choosing from the area's points ones that lie farther from the target.
   Leaps off a ledge if the ground ahead drops away (state 0x1B); on arrival switches to state
   0x12 or 0xD and returns 1. */
s32 tyhrranoid_three_eyed_move_to_point(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    u8 *area_now;
    u8 *area_now2;
    u8 *point;
    u8 *point2;
    struct HeroPosition *goal;
    s32 i1;
    s32 i2;
    s32 area_index;
    s32 leap;
    f32 point_distance;
    f32 normal_elevation;
    f32 ground_z;
    f32 min_ground_z;
    f32 leap_speed;
    f32 leap_rise;
    TyhrranoidLedgeProbe probe;
    vu0_v4 ground_normal;

    if (moby_state_entered(moby) != 0) {
        if (pvars->unk_4E4 != 0) {
            if ((moby->mode_flags & 0x100) != 0 && level_current_003642B8 != 0x16) {
                matrix_to_angles(moby->matrix, &moby->rotation);
                moby->mode_flags &= 0xFEFF;
            }
        }
        if (moby->behavior == 4 || (level_current_003642B8 == 0x1D && pvars->unk_4D8 != 0)) {
            area_index = pvars->area_index_4D4;
            if (area_index != -1) {
                area = shape_group_table + area_index * 0x30;
                if (area->unk_32 != 0) {
                    *(vu0_q *)&pvars->start_position = *(vu0_q *)&((Cuboid *)(cuboid_table + (*area->unk_40 << 7)))->position;
                    {
                        for (i1 = 0; i1 < ((TyhrranoidThreeEyedReinstateAlertArea *)(area_now = shape_group_table + pvars->area_index_4D4 * 0x30))->unk_32; i1++) {
                            point = cuboid_table + (((s32 *)(((TyhrranoidThreeEyedReinstateShapeGroupTable *)(shape_group_table + pvars->area_index_4D4 * 0x30))->unk_40))[i1] << 7);
                            point_distance = vec_distance_xy(point + 0x30, &pvars->target_info.position);
                            if (vec_distance_xy(&pvars->start_position, &pvars->target_info.position) < point_distance || vec_distance_xy(&moby->position, &pvars->start_position) < 2.0f) {
                                if (2.0f < vec_distance_xy(&moby->position, point + 0x30)) {
                                    *(vu0_q *)&pvars->start_position = ((TyhrranoidThreeEyedReinstatePoint *)point)->unk_30;
                                }
                            }
                        }
                    }
                }
            }
        } else {
            area_index = pvars->area_index_38C;
            if (area_index != -1) {
                area = shape_group_table + area_index * 0x30;
                if (area->unk_32 != 0) {
                    *(vu0_q *)&pvars->start_position = *(vu0_q *)&((Cuboid *)(cuboid_table + (*area->unk_40 << 7)))->position;
                    {
                        for (i2 = 0; i2 < ((TyhrranoidThreeEyedReinstateAlertArea *)(area_now2 = shape_group_table + pvars->area_index_38C * 0x30))->unk_32; i2++) {
                            point2 = cuboid_table + (((s32 *)(((TyhrranoidThreeEyedReinstateShapeGroupTable *)(shape_group_table + pvars->area_index_38C * 0x30))->unk_40))[i2] << 7);
                            point_distance = vec_distance_xy(point2 + 0x30, &pvars->target_info.position);
                            if (vec_distance_xy(&pvars->start_position, &pvars->target_info.position) < point_distance || vec_distance_xy(&moby->position, &pvars->start_position) < 2.0f) {
                                if (2.0f < vec_distance_xy(&moby->position, point2 + 0x30)) {
                                    *(vu0_q *)&pvars->start_position = ((TyhrranoidThreeEyedReinstatePoint2 *)point2)->unk_30;
                                }
                            }
                        }
                    }
                }
            }
        }
        probe.position = pvars->start_position;
        nav_goal_set_point(moby, &probe, &pvars->nav_goal.waypoint.x);
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, (rand_int(4, 6) * 5 + 2) / 6);
        }
    }
    probe.position = moby->position;
    probe.d.x = fast_cos(moby->rotation.z);
    probe.d.y = fast_sin(moby->rotation.z);
    probe.d.z = 0.0f;
    vec_add_ab(&probe.position, &probe.position, &probe.d);
    probe.a = probe.position;
    probe.b = probe.position;
    probe.a.z = 0.01f;
    probe.b.z += 3.0f;
    ground_z = raycast_down_height_front(&probe, 0x22, 0, 0.5f);
    leap = 0;
    if (ground_z < moby->position.z && pvars->walker.step_down < fabs_asm(ground_z - moby->position.z)) {
        probe.d.x = fast_cos(moby->rotation.z) * 3.0f;
        probe.d.y = fast_sin(moby->rotation.z) * 3.0f;
        probe.d.z = 0.0f;
        vec_add_ab(&probe.position, &moby->position, &probe.d);
        ground_z = raycast_down_height_front(&probe, 0x22, 0, 6.0f);
        min_ground_z = moby->position.z - 14.0f;
        *(vu0_q *)&ground_normal = *(vu0_q *)coll_result_normal;
        normal_elevation = fast_atan2(ground_normal.z, vec_length_xy(&ground_normal));
        leap = 2;
        if (min_ground_z < ground_z && normal_elevation < 1.2217305f) {
            leap = 1;
        }
    }
    if (leap != 0) {
        if (level_current_003642B8 != 0x16 && pvars->unk_4E4 == 0) {
            vec_scale(&pvars->walker.velocity, moby->matrix, tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f);
            leap_speed = tyhrranoid_three_eyed_leap_forward_speed * 0.020000001f;
            leap_rise = tyhrranoid_three_eyed_leap_rise_speed * 0.020000001f;
            pvars->launcher = 0;
            *(s32 *)&pvars->walker.ground_z = 0;
            pvars->walker.ground_moby = 0;
            pvars->walker.ground_surface = 0;
            qzero(&pvars->walker.ground_normal);
            pvars->walker.ground_material = -1;
            pvars->walker.speed = leap_speed;
            pvars->appear_scale = 1.0f;
            pvars->walker.velocity.z = leap_rise;
            moby_set_state(moby, 0x1B, 8);
            moby_anim_cut(moby, tyhrranoid_three_eyed_leap_sequence, (s32)tyhrranoid_three_eyed_leap_takeoff_frame);
            return 1;
        }
    }
    goal = &pvars->start_position;
    if (vec_distance_xy(&moby->position, goal) <= 0.5f) {
        if (pvars->unk_308 != 0) {
            walker_turn_towards(moby, pvars->yaw);
        }
        if (tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
            moby_set_state(moby, 0x12, -1);
        } else {
            moby_set_state(moby, 0xD, -1);
        }
        return 1;
    }
    if (pvars->unk_4E4 == 0) {
        goal = &pvars->nav_goal.waypoint.x;
        nav_goal_update(moby, goal, 0, 0);
        walker_step_facing_point(moby, goal);
        if (pvars->walker.speed < pvars->walker.max_speed * 0.8f) {
            pvars->nav_goal.stuck_frames = pvars->nav_goal.stuck_frames + 1;
        }
    } else {
        walker_frame_move_to(moby, goal);
    }
    return 0;
}
/* localdecomp:end func_L04_003642B8 */

/* localdecomp:start func_L04_003649B8 */
extern void nav_goal_set_moby(void *, s32, void *);
extern f32 angle_between(f32, f32);

/* Chases the target along the navigation mesh. Once within 15 units and facing it to within 10
   degrees, switches to state 0xD and returns 1. */
s32 tyhrranoid_three_eyed_chase(struct Moby *moby) {
    struct TyhrranoidThreeEyed2Vars *pvars = moby->pvar;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, (rand_int(8, 14) * 5 + 2) / 6);
        }
        nav_goal_set_moby(moby, pvars->target, &pvars->nav_goal.waypoint.x);
    }
    if (pvars->unk_4E4 == 0) {
        pvars->nav_goal.goal_moby = pvars->target;
        nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
        walker_step_facing_point(moby, &pvars->nav_goal.waypoint.x);
    }
    if (pvars->unk_120 < pvars->unk_98 * 0.8f) {
        (pvars->nav_goal.stuck_frames)++;
    }
    if (pvars->target != pvars->nav_goal.goal_moby) {
        nav_goal_set_moby(moby, pvars->target, &pvars->nav_goal.waypoint.x);
    }
    if (vec_distance_xy(&moby->position, &pvars->unk_220) < 15.0f
        && angle_between(moby->rotation.z, fast_atan2(pvars->unk_220.x - moby->position.x, pvars->unk_220.y - moby->position.y)) < 0.17453292f) {
        moby_set_state(moby, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003649B8 */

/* localdecomp:start func_L04_00364B90 */
extern void vec_set_length(void *, void *, f32);

/*
 * Runs straight ahead. Switches to state 0xD and returns 1 when the target is near and in front,
 * or when the timer runs out.
 */
s32 tyhrranoid_three_eyed_run_forward(struct Moby *moby) {
    struct TyhrranoidThreeEyed2Vars *pvars = moby->pvar;
    vu0_v4 ahead;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 3) {
            moby_anim_blend(moby, 3, 0, (rand_int(8, 0xE) * 5 + 2) / 6);
        }
    }
    ahead = moby->matrix[0];
    vec_set_length(&ahead, &ahead, 2.0f);
    vec_add_ab(&ahead, &ahead, &moby->position);
    walker_frame_move_to(moby, &ahead);
    if (level_current != 0x16 && vec_distance_xy(&moby->position, &pvars->unk_220) < 15.0f
        && angle_between(moby->rotation.z, fast_atan2(pvars->unk_220.x - moby->position.x, pvars->unk_220.y - moby->position.y)) < 0.17453292f) {
        moby_set_state(moby, 0xD, -1);
        return 1;
    }
    if (timer_tick(&pvars->timer_4E8) != 0) {
        pvars->timer_4E8 = 1;
        moby_set_state(moby, 0xD, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00364B90 */

/* localdecomp:start func_L04_00364D38 */
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_asin(f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);

/*
 * Turns to face the target while playing the aiming animation; in the free-orientation mode on
 * level 0x10 it also pitches toward it. Returns 2 when the animation ends and it switches to state
 * 0xE.
 */
s32 tyhrranoid_three_eyed_take_aim(struct Moby *moby) {
    struct TyhrranoidThreeEyed2Vars *pvars = moby->pvar;
    vu0_v4 frame[3];
    vu0_v4 to_target;
    vu0_v4 turn_matrix[3];
    vu0_v4 angles;
    vu0_v4 current;
    f32 pitch;
    if (moby_state_entered(moby) != 0) {
        pvars->goal = 0;
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, 8);
        }
        if (pvars->unk_4E4 != 0) {
            matrix_to_angles(moby->matrix, &moby->rotation);
        }
    }
    walker_turn_towards(moby, fast_atan2(pvars->unk_220.x - moby->position.x, pvars->unk_220.y - moby->position.y));
    if (pvars->unk_4E4 != 0 && level_current == 0x10) {
        matrix_invert_rotation(frame, moby->matrix);
        vec_sub_ab(&to_target, &pvars->unk_220, &moby->position);
        vec_rotate_by_matrix(&to_target, &to_target, frame);
        to_target.z = 0.0f;
        vec_set_length(&to_target, &to_target, 1.0f);
        pitch = fast_asin(to_target.y);
        {
            f32 y = pvars->unk_88;
            f32 z = pvars->unk_8C;
            f32 x = pvars->unk_84;
            current.x = 0.0f;
            angle_approach(&current, pitch, &pvars->goal, x, y, z, 0);
        }
        qzero(&angles);
        angles.z = *(f32 *)&pvars->goal;
        mat3_from_euler_vu0(turn_matrix, &angles);
        matrix_multiply(moby->matrix, moby->matrix, turn_matrix);
    }
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 0xE, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364D38 */

/* localdecomp:start func_L04_00364EC0 */
extern void moby_joint_matrix(void *, s32, void *);
extern void muzzle_flash_spawn(void *, void *, void *, f32);
extern void bolt_projectile_spawn(void *, void *, void *, s32, f32);
__asm__(".extern D_L04_001DD6E4, 4");
extern f32 tyhrranoid_three_eyed_shot_speed;

/* Attack state: tracks the target and fires a shot on animation frames 3, 7, 11 and 15, each
   angled lower by a different amount. Switches to the volley (0xF) or the melee attack (0x10)
   when that applies, returning 2. */
s32 tyhrranoid_three_eyed_burst_fire(struct Moby *moby) {
    struct TyhrranoidThreeEyed2Vars *pvars = moby->pvar;
    s32 ready;
    if (moby_state_entered(moby) != 0) {
        pvars->goal = 0;
        pvars->timer_4AC = 0x32;
        if (moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, 8);
        }
    }
    walker_turn_towards(moby, fast_atan2(pvars->unk_220.x - moby->position.x, pvars->unk_220.y - moby->position.y));
    if (pvars->unk_4E4 != 0) {
        {
            vu0_v4 m0[3];
            vu0_v4 d;
            vu0_v4 m1[3];
            vu0_v4 v;
            vu0_v4 w;
            f32 f;
            matrix_invert_rotation(m0, moby->matrix);
            vec_sub_ab(&d, &pvars->unk_220, &moby->position);
            vec_rotate_by_matrix(&d, &d, m0);
            d.z = 0.0f;
            vec_set_length(&d, &d, 1.0f);
            f = fast_asin(d.y);
            {
                f32 y = pvars->unk_88;
                f32 z = pvars->unk_8C;
                f32 x = pvars->unk_84;
                w.x = 0.0f;
                angle_approach(&w, f, &pvars->goal, x, y, z, 0);
            }
            qzero(&v);
            v.z = *(f32 *)&pvars->goal;
            mat3_from_euler_vu0(m1, &v);
            matrix_multiply(moby->matrix, moby->matrix, m1);
        }
    }
    if (moby->group == 0xFF) {
        ready = 1;
    } else {
        ready = moby->class_byte == 0;
        if (timer_tick(&pvars->timer_4AC) == 0) {
            ready = 0;
        }
    }
    if (anim_frame_reached(moby, 16.0f) != 0 && moby->prev_seq == 5 && moby_state_entered(moby) == 0 && ready != 0) {
        if (moby->group != 0xFF) {
            alert_group_e81e0(moby->group, 1);
        }
        moby_set_state(moby, 0xF, -1);
        return 2;
    }
    if (level_current != 0x10 && level_current != 0xD && ready != 0
        && (anim_frame_reached(moby, 3.0f) != 0 || anim_frame_reached(moby, 7.0f) != 0
            || anim_frame_reached(moby, 11.0f) != 0 || anim_frame_reached(moby, 15.0f) != 0)
        && moby->prev_seq == 5) {
        vu0_v4 v;
        vu0_v4 m[4];
        vu0_v4 a;
        vu0_v4 b;
        moby_joint_matrix(pvars->unk_2FC, 0, m);
        moby_play_sound(0, 0, moby);
        a = m[3];
        b = m[0];
        muzzle_flash_spawn(moby, &a, &b, 0.649999976f);
        vec_set_length(&v, &m[0], tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
        if (anim_frame_reached(moby, 3.0f) != 0) {
            v.z -= 0.200000003f;
        }
        if (anim_frame_reached(moby, 7.0f) != 0) {
            v.z -= 0.150000006f;
        }
        if (anim_frame_reached(moby, 11.0f) != 0) {
            v.z -= 0.100000001f;
        }
        if (anim_frame_reached(moby, 15.0f) != 0) {
            v.z -= 0.0500000007f;
        }
        bolt_projectile_spawn(moby, &v, &m[3], 1, 1.0f);
    }
    if (vec_distance_xy(&moby->position, &pvars->unk_220) < 2.5f && ready == 0 && pvars->unk_4E4 == 0) {
        moby_set_state(moby, 0x10, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364EC0 */

/* localdecomp:start func_L04_003652B8 */
extern f32 moby_anim_frame_number(void *);
extern void moby_point_position(void *, s32, void *);
extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Melee attack: between animation frames 14 and 19 damages along two points, one on the gun and
   one on the body. Returns 2 when the animation ends and it switches to state 0xD. */
s32 tyhrranoid_three_eyed_melee(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    vu0_v4 body_point;
    vu0_v4 gun_point;
    f32 frame;
    if (moby_state_entered(moby) != 0 && moby->cur_seq != 0x16) {
        moby_anim_blend(moby, 0x16, 0, 5);
    }
    frame = moby_anim_frame_number(moby);
    if (14.0f <= frame && frame < 19.0f && moby->prev_seq == 0x16) {
        moby_point_position(pvars->gun, 0, &gun_point);
        moby_point_position(moby, 0, &body_point);
        ball_damage_pushed(moby, 0.5f, &gun_point, 1, pvars->damage.damage2, 1.0f, 0, 1, 0);
        ball_damage_pushed(moby, 0.5f, &body_point, 1, pvars->damage.damage2, 1.0f, 0, 1, 0);
    }
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 0xD, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003652B8 */

/* localdecomp:start func_L04_00365438 */
extern void tyhrranoid_three_eyed_volley_fire(struct Moby *, struct TyhrranoidThreeEyedVars *, s32, s32);
extern s32 rand_below(s32);
__asm__(".extern D_L04_001DD6E8, 4");
extern f32 tyhrranoid_three_eyed_volley_shot_frames[] __attribute__((section(".sdata")));

/* Fires a volley of up to four shots, one as each animation frame in a table is reached. When
   the animation ends, picks the next state and returns 2. */
s32 tyhrranoid_three_eyed_volley(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    s32 shot;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    if (moby_state_entered(moby) != 0) {
        if (moby->cur_seq != 6) {
            moby_anim_blend(moby, 6, 0, (rand_int(4, 10) * 5 + 2) / 6);
        }
        pvars->shot = -1;
        do { } while (0); /* an empty (compiled-out) macro */
    }
    for (shot = pvars->shot; shot < 4; shot++) {
        if (anim_frame_reached(moby, tyhrranoid_three_eyed_volley_shot_frames[shot]) != 0 && moby->prev_seq == 6) {
            pvars->shot = shot;
            tyhrranoid_three_eyed_volley_fire(moby, pvars, shot, 4);
        }
    }
    if (moby->anim_flags & 2) {
        if (moby->group != 0xFF) {
            alert_group_e81e0(moby->group, 0);
        }
        if (pvars->area_index_38C != -1 && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0)) {
            moby_set_state(moby, 10, -1);
        }
        if (moby->behavior == 4) {
            moby_set_state(moby, 10, -1);
        }
        if (rand_below(3) != 0 || pvars->area_index_38C == -1) {
            moby_set_state(moby, 0x11, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365438 */

/* localdecomp:start func_L04_003655E8 */

/* Plays a pause animation; after frame 50 moves on to repositioning, chasing or aiming, and
   returns 2. */
s32 tyhrranoid_three_eyed_recover(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct TyhrranoidThreeEyedMoveToPointArea *area;
    if (moby_state_entered(moby) != 0) {
        if (moby->cur_seq != 0x13) {
            moby_anim_blend(moby, 0x13, 0, (rand_int(6, 10) * 5 + 2) / 6);
        }
        moby->anim_speed = rand_range(0.899999976f, 1.5f);
    }
    if (anim_frame_reached(moby, 50.0f) != 0) {
        if (pvars->unk_304 != -1 || tyhrranoid_three_eyed_target_behind_post(moby, pvars) != 0) {
            moby_set_state(moby, 0xA, -1);
            if (vec_distance_xy(&moby->position, &pvars->start_position) != 0.0f) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 0xC);
                }
                moby_set_state(moby, 0xD, -1);
            }
        } else if (pvars->area_index_38C != -1
            && (area = (struct TyhrranoidThreeEyedMoveToPointArea *)(shape_group_table + pvars->area_index_38C * 0x30), area->unk_32 != 0)) {
            moby_set_state(moby, 0xA, -1);
        } else {
            moby_set_state(moby, 0xB, -1);
            if (vec_distance_xy(&moby->position, &pvars->target_info.position) < 17.0f) {
                if (moby->cur_seq != 4) {
                    moby_anim_blend(moby, 4, 0, 8);
                }
                moby_set_state(moby, 0xD, -1);
            }
        }
        if (moby->behavior == 4) {
            moby_set_state(moby, 0xA, -1);
        }
        if (pvars->unk_4E8 != 0 || (level_current == 0x10 && pvars->unk_4E4 != 0)) {
            moby_set_state(moby, 0xD, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_003655E8 */

/* localdecomp:start func_L04_00365818 */
extern f32 vec3_dot(void *, void *);

/* Turns to the firing post's facing. Once aligned, starts stepping out to one side (state 0x13
   or 0x16; in mode 2 the side nearer the target) and returns 2. */
s32 tyhrranoid_three_eyed_face_post(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    vu0_v4 to_target;
    s32 side;
    if (moby_state_entered(moby) != 0 && moby->cur_seq != 3) {
        moby_anim_blend(moby, 3, 0, 5);
    }
    walker_turn_towards(moby, pvars->yaw);
    if (moby->rotation.z == pvars->yaw) {
        side = pvars->unk_308;
        if (side == 2) {
            vec_sub_ab(&to_target, &pvars->target_info.position, &pvars->start_position);
            side = 0.0f < vec3_dot(&to_target, &pvars->unk_330) ? -1 : 1;
        }
        if (side == 1) {
            moby_set_state(moby, 0x13, -1);
        } else {
            moby_set_state(moby, 0x16, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365818 */

/* localdecomp:start func_L04_00365910 */
extern void tyhrranoid_three_eyed_guard_move(struct Moby *, struct TyhrranoidThreeEyedVars *, f32);
__asm__(".extern D_L04_001DD6D0, 4");
__asm__(".extern D_L04_001DD6D4, 4");
extern f32 tyhrranoid_three_eyed_lean_out_speed;
extern f32 tyhrranoid_three_eyed_lean_out_accel;

/* Steps out from the firing post to the negative side while facing the target. Returns 2 when
   the animation ends and it switches to state 0x14. Probably leaning out from cover. */
s32 tyhrranoid_three_eyed_step_out_negative(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_out_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_out_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 0xB) {
            moby_anim_blend(moby, 0xB, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
        if ((moby->mode_flags & 0x8000) && moby->cur_seq != 7) {
            moby_anim_blend(moby, 7, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (3.0f < frame && frame < 12.0f) {
        tyhrranoid_three_eyed_guard_move(moby, pvars, -1.0f);
    }
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 0x14, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365910 */

/* localdecomp:start func_L04_00365A98 */
__asm__(".extern D_L04_001DD708, 4");
extern f32 tyhrranoid_three_eyed_negative_lean_shot_frames[] __attribute__((section(".sdata")));

/* Fires up to six shots on table-driven animation frames after stepping to the negative side,
   then switches to state 0x15 and returns 2. */
s32 tyhrranoid_three_eyed_fire_negative_side(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    f32 gun_matrix[16];
    s32 shot;
    if (moby_state_entered(moby) != 0) {
        moby_joint_matrix(pvars->gun, 0, gun_matrix);
        if (moby->cur_seq != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 0);
        }
        if ((moby->mode_flags & 0x8000) && moby->cur_seq != 9) {
            moby_anim_blend(moby, 9, 0, 0);
        }
        pvars->shot = -1;
    }
    for (shot = pvars->shot; shot < 6; shot++) {
        if (anim_frame_reached(moby, tyhrranoid_three_eyed_negative_lean_shot_frames[shot]) != 0) {
            pvars->shot = shot;
            tyhrranoid_three_eyed_volley_fire(moby, pvars, shot, 6);
        }
    }
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 0x15, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365A98 */

/* localdecomp:start func_L04_00365BC0 */
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
__asm__(".extern D_L04_001DD6D8, 4");
__asm__(".extern D_L04_001DD6DC, 4");
extern f32 tyhrranoid_three_eyed_lean_back_speed;
extern f32 tyhrranoid_three_eyed_lean_back_accel;

/* Steps back to the firing post from the negative side. When the animation ends, switches to
   state 0xD or 0x12 and returns 2. */
s32 tyhrranoid_three_eyed_step_back_negative(struct Moby *moby) {
    struct TyhrranoidThreeEyedStepBackVars *pvars = moby->pvar;
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_back_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_back_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        pvars->unk_A4 = 0.0f;
        if (moby->cur_seq != 0xE) {
            moby_anim_blend(moby, 0xE, 0, 4);
        }
        if ((moby->mode_flags & 0x8000) && moby->cur_seq != 0xA) {
            moby_anim_blend(moby, 0xA, 0, 4);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (12.0f < frame && frame < 19.0f) {
        walker_step_with_params(moby, &pvars->target, 0x10, fast_atan2(pvars->target - moby->position.x, pvars->unk_324 - moby->position.y), -1.0f, -1.0f, -1.0f);
    }
    if (moby->anim_flags & 2) {
        pvars->unk_A4 = 0.5f;
        if (0.5f < pvars->unk_13C || tyhrranoid_three_eyed_target_behind_post(moby, pvars) == 0) {
            moby_set_state(moby, 0xD, -1);
        } else {
            moby_set_state(moby, 0x12, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365BC0 */

/* localdecomp:start func_L04_00365D80 */
__asm__(".extern D_L04_001DD6D0, 4");
__asm__(".extern D_L04_001DD6D4, 4");

/* Steps out from the firing post to the positive side while facing the target. Returns 2 when
   the animation ends and it switches to state 0x17. */
s32 tyhrranoid_three_eyed_step_out_positive(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_out_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_out_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        if (moby->cur_seq != 7) {
            moby_anim_blend(moby, 7, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
        if ((moby->mode_flags & 0x8000) && moby->cur_seq != 0xB) {
            moby_anim_blend(moby, 0xB, 0, (rand_int(6, 0xC) * 5 + 2) / 6);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (3.0f < frame && frame < 12.0f) {
        tyhrranoid_three_eyed_guard_move(moby, pvars, 1.0f);
    }
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 0x17, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365D80 */

/* localdecomp:start func_L04_00365F08 */
__asm__(".extern D_L04_001DD720, 4");
extern f32 tyhrranoid_three_eyed_positive_lean_shot_frames[] __attribute__((section(".sdata")));

/* Fires up to six shots on table-driven animation frames after stepping to the positive side,
   then switches to state 0x18 and returns 2. */
s32 tyhrranoid_three_eyed_fire_positive_side(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    f32 gun_matrix[16];
    s32 shot;
    if (moby_state_entered(moby) != 0) {
        moby_joint_matrix(pvars->gun, 0, gun_matrix);
        if (moby->cur_seq != 9) {
            moby_anim_blend(moby, 9, 0, 0);
        }
        if ((moby->mode_flags & 0x8000) && moby->cur_seq != 0xD) {
            moby_anim_blend(moby, 0xD, 0, 0);
        }
        pvars->shot = -1;
    }
    for (shot = pvars->shot; shot < 6; shot++) {
        if (anim_frame_reached(moby, tyhrranoid_three_eyed_positive_lean_shot_frames[shot]) != 0) {
            pvars->shot = shot;
            tyhrranoid_three_eyed_volley_fire(moby, pvars, shot, 6);
        }
    }
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 0x18, -1);
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00365F08 */

/* localdecomp:start func_L04_00366030 */
__asm__(".extern D_L04_001DD6D8, 4");
__asm__(".extern D_L04_001DD6DC, 4");

/* Steps back to the firing post from the positive side, turning to the post's facing. When the
   animation ends, switches to state 0xD or 0x12 and returns 2. */
s32 tyhrranoid_three_eyed_step_back_positive(struct Moby *moby) {
    struct TyhrranoidThreeEyedStepBackVars *pvars = moby->pvar;
    f32 frame;
    if (moby_state_entered(moby) != 0) {
        walker_set_params(moby, tyhrranoid_three_eyed_lean_back_accel * 0.00040000002f, tyhrranoid_three_eyed_lean_back_speed * 0.020000001f, 0.010053097f, 0.25132743f);
        pvars->unk_A4 = 0.0f;
        if (moby->cur_seq != 0xA) {
            moby_anim_blend(moby, 0xA, 0, 4);
        }
        if ((moby->mode_flags & 0x8000) && moby->cur_seq != 0xE) {
            moby_anim_blend(moby, 0xE, 0, 4);
        }
    }
    frame = moby_anim_frame_number(moby);
    if (12.0f < frame && frame < 19.0f) {
        walker_step_with_params(moby, &pvars->target, 0x10, fast_atan2(pvars->target - moby->position.x, pvars->unk_324 - moby->position.y), -1.0f, -1.0f, -1.0f);
        walker_turn_towards(moby, pvars->yaw);
    }
    if (moby->anim_flags & 2) {
        pvars->unk_A4 = 0.5f;
        if (0.5f < pvars->unk_13C || tyhrranoid_three_eyed_target_behind_post(moby, pvars) == 0) {
            moby_set_state(moby, 0xD, -1);
        } else {
            moby_set_state(moby, 0x12, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00366030 */

/* localdecomp:start func_L04_00366200 */
extern s32 walker_jump_step(void *, f32, f32, f32);
extern void walker_step_in_place(void *);
__asm__(".extern D_L04_001DD738, 4");
__asm__(".extern D_L04_001DD73C, 4");
__asm__(".extern D_L04_001DD740, 4");
__asm__(".extern D_L04_001DD744, 4");
__asm__(".extern D_L04_001DD754, 4");
__asm__(".extern D_L04_001DD758, 4");
__asm__(".extern D_L04_001DD75C, 4");
__asm__(".extern D_L04_001DD760, 4");
extern f32 tyhrranoid_three_eyed_leap_apex_frame;
extern f32 tyhrranoid_three_eyed_leap_land_frame;
extern f32 tyhrranoid_three_eyed_air_grow_rate;
extern f32 tyhrranoid_three_eyed_air_drag;
extern f32 tyhrranoid_three_eyed_air_gravity_switch_speed;
extern f32 tyhrranoid_three_eyed_air_fade_in_rate;


/* Flying leap or launch: the enemy and its gun grow to full size and fade in while falling. On
   landing it resumes normal behavior and returns 1; otherwise 0. */
s32 tyhrranoid_three_eyed_airborne(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    struct Moby *launcher;
    struct TyhrranoidThreeEyedRecord *gun;
    struct TyhrranoidThreeEyedRecord *gun_fade;
    u8 alpha;
    f32 rise_limit;
    s32 new_alpha;
    f32 rise_speed;
    f32 drag;
    if (moby_state_entered(moby) != 0) {
        pvars->heavy_hit_share = pvars->light_hit_share = 2.0f;
    }
    if (pvars->appear_scale < 1.0f) {
        pvars->appear_scale += tyhrranoid_three_eyed_air_grow_rate * 0.0200000014f;
        if (1.0f < pvars->appear_scale) {
            pvars->appear_scale = 1.0f;
        }
        moby->scale = moby->pclass->scale * pvars->appear_scale;
        gun = pvars->gun;
        if (gun != 0) {
            gun->scale = ((TyhrranoidThreeEyedRecordUnk24 *)gun->pclass)->unk_24 * pvars->appear_scale;
        }
    }
    alpha = moby->opacity;
    if (alpha < 0x7F) {
        new_alpha = alpha + (s32)(tyhrranoid_three_eyed_air_fade_in_rate * 0.0200000014f * 127.0f);
        moby->opacity = new_alpha;
        if ((s8)moby->opacity < 0) {
            moby->opacity = 0x7F;
        }
        if (moby->opacity == 0x7F) {
            moby->mode_flags &= 0xD7FF;
        }
        gun_fade = pvars->gun;
        if (gun_fade != 0) {
            gun_fade->opacity = moby->opacity;
            gun_fade = pvars->gun;
            if (gun_fade->opacity == 0x7F) {
                gun_fade->mode_flags &= 0xD7FF;
            }
        }
    }
    drag = (tyhrranoid_three_eyed_air_drag - 1.0f) * 1.20000005f + 1.0f;
    rise_speed = pvars->walker.velocity.z;
    pvars->walker.velocity.z = 0.0f;
    pvars->walker.speed *= drag;
    vec_set_length(&pvars->walker.velocity, &pvars->walker.velocity, pvars->walker.speed);
    rise_limit = tyhrranoid_three_eyed_air_gravity_switch_speed * 0.0200000014f;
    pvars->walker.velocity.z = rise_speed;
    pvars->walker.gravity = 0.0160000008f;
    if (rise_limit < rise_speed) {
        pvars->walker.gravity = 0.00400000019f;
    }
    if (pvars->launcher != 0) {
        ((struct Moby *)pvars->launcher)->collision = 0;
    }
    if (walker_jump_step(moby, tyhrranoid_three_eyed_leap_takeoff_frame, tyhrranoid_three_eyed_leap_apex_frame, tyhrranoid_three_eyed_leap_land_frame) != 0) {
        moby->anim_speed = 1.0f;
        walker_step_in_place(moby);
        pvars->heavy_hit_share = 0.75f;
        pvars->light_hit_share = 0.200000003f;
        pvars->walker.gravity = 0.00800000038f;
        if (pvars->unk_380 != 0) {
            moby_set_state(moby, 0xA, -1);
        } else {
            moby_set_state(moby, 1, 1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
            if (pvars->blocker_index != -1) {
                moby_set_state(moby, 5, 6);
            } else if (pvars->path_index != -1) {
                moby_set_state(moby, 2, -1);
            } else if (pvars->unk_318 == 0) {
                moby_set_state(moby, 4, -1);
            }
        }
        if (pvars->path_index2 != -1) {
            moby_set_state(moby, 9, -1);
        }
        launcher = pvars->launcher;
        if (launcher != 0) {
            launcher->collision = launcher->pclass->collision;
        }
        return 1;
    }
    if (tyhrranoid_three_eyed_leap_land_frame < moby_anim_frame_number(moby)) {
        pvars->heavy_hit_share = 0.75f;
        pvars->light_hit_share = 0.200000003f;
    }
    launcher = pvars->launcher;
    if (launcher != 0) {
        launcher->collision = launcher->pclass->collision;
    }
    if (anim_frame_reached(moby, 18.0f) != 0 && moby->prev_seq == tyhrranoid_three_eyed_leap_sequence) {
        moby->position.z = pvars->walker.ground_z;
        qzero(&pvars->walker.velocity);
    }
    return 0;
}
/* localdecomp:end func_L04_00366200 */

/* localdecomp:start func_L04_003665C0 */

/* When the current animation ends, goes back to idle or patrol behavior and returns 1. */
s32 tyhrranoid_three_eyed_finish_reaction(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    if (moby->anim_flags & 2) {
        moby_set_state(moby, 1, 1);
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (*(long *)&pvars->blocker_index != -1) {
            moby_set_state(moby, 5, 6);
        } else if (pvars->path_index != -1) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->unk_318 == 0) {
            moby_set_state(moby, 4, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_003665C0 */

/* localdecomp:start func_L04_00366690 */

/* Walks back to the start point. Within half a unit switches to state 8 and returns 1. */
s32 tyhrranoid_three_eyed_return_to_start(struct Moby *moby) {
    struct TyhrranoidThreeEyedVars *pvars = moby->pvar;
    vu0_v4 start;
    if (moby_state_entered(moby) != 0) {
        if (moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, 8);
        }
        walker_set_params(moby, 0.0024f, 0.040000003f, 0.010053097f, 0.25132743f);
        start = pvars->unk_490;
        nav_goal_set_point(moby, &start, &pvars->nav_goal.waypoint.x);
    }
    if (pvars->unk_4E4 == 0) {
        nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
        walker_step_facing_point(moby, &pvars->nav_goal.waypoint.x);
    }
    if (vec_distance_xy(&moby->position, &pvars->unk_490) < 0.5f) {
        moby_set_state(moby, 8, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00366690 */

/* localdecomp:start func_L04_003667B0 */
void moby_anim_blend(void *, s32, s32, s32);
s32 moby_state_entered();

/* Stands in the idle animation; always returns 0. */
s32 tyhrranoid_three_eyed_stand_idle(struct Moby *moby) {
    if ((moby_state_entered() != 0) && ((moby->cur_seq) != 0)) {
        moby_anim_blend(moby, 0, 0, 8);
    }
    return 0;
}
/* localdecomp:end func_L04_003667B0 */
