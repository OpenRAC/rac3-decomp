#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/crash_site_records.h"
#include "structs/gameplay_types.h"
#include "structs/hero.h"
#include "structs/enemy.h"

/* localdecomp:start func_L19_003AE060 */
#include "vu0.h"
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern int moby_state_entered(u8 *);
extern int moby_substate_entered(void *a0);
extern s32 rand_below_us(s32);
extern s32 timer_tick_short_us(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_is_triggered(void *);
extern void vec_scale_us(f32 *, void *, f32);
extern void moby_remove_us(void *p);
extern void moby_point_position_us(u8 *a0, s32 a1, u8 *a2);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_update_bounds_us(void *);
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern void nav_goal_set_moby(u8 *, u8 *, u8 *);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_group_set_triggered(s32, s32);
f32 *moby_damage_record_us(void *);                         /* extern */
f32 moby_anim_frame_number(void *);                  /* extern */
void moby_set_state(void *, s32, s32);    /* extern */
void moby_set_substate(void *, s32);         /* extern */
void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
void angle_spring(void *, f32, void *, s32, f32, f32, f32); /* extern */
s32 enemy_knockback_update(void *, void *);              /* extern */
void nav_goal_update_us(void *, void *, s32, s32); /* extern */
s32 walker_step_facing_point(void *, void *);          /* extern */
s32 walker_follow_path_by_index(void *, s32);                 /* extern */
s32 soldier_bot_path_clear_low(void *);                      /* extern */
void soldier_bot_release_fire_turn(void *);                  /* extern */
s32 soldier_may_fire(void *, void *);              /* extern */
s32 soldier_take_fire_turn(void *);                  /* extern */
s32 soldier_late_update_us(void *);                  /* extern */
s32 soldier_damage_update_us(void *);                      /* extern */
s32 soldier_pick_move_state(void *);                  /* extern */
s32 soldier_path_to_target_clear(void *, f32);             /* extern */
s32 soldier_smash_moby_ahead(void *);                  /* extern */
s32 soldier_fire_shot_us(void *);                      /* extern */
s32 soldier_explode(void *);                  /* extern */
s32 soldier_line_of_fire_clear(void *);                      /* extern */
extern u8 *area_table;
extern u8 *moby_array_base_thran_us;
extern s32 moby_group_total_thran_us;
extern u8 *D_001A73E8[];
extern u8 *cuboid_array_thran_us;
extern u8 *coll_hit_moby_thran_us[];
extern s32 moby_groups_thran_us[];
extern s32 *map_path_table_thran_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} SoldierUpdateEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} SoldierUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} SoldierUpdateAreaTable;





/*
 * Springs the moby's yaw toward the target position in its pvars, with the given spring gain and
 * damping.
 */
static __inline__ void aim_L19(struct Moby *a0, struct AimL19Vars *p, f32 c1, f32 c2) {
    angle_spring(&a0->rotation.z, fast_atan2_us(p->unk_220 - a0->position.x, p->unk_224 - a0->position.y), &p->unk_390, 0, c1, c2, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
}

/* Main update of an enemy soldier: after damage handling, reacts to being triggered and runs its
   state machine (waiting, following paths and patrol points, jumping, chasing, shooting and
   melee). */
void soldier_update_us(struct Moby *moby) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 var_5_4;
    s32 var_5_9;
    s32 var_6;
    s32 var_7;
    f32 var_f0;
    struct DamageRecord *temp_4;
    f32 home_z;
    f32 point_w;
    f32 point_z;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 distance;
    f32 temp_f20_3;
    f32 temp_f20_4;
    s16 current_point;
    s16 temp_2_5;
    s32 var_17;
    s32 *path;
    s32 *temp_17_2;
    s32 *temp_5_4;
    s32 hold_frames;
    s32 temp_3_5;
    s32 temp_4_3;
    s32 shot_count;
    s32 var_5;
    s32 var_5_10;
    u8 *next;
    SoldierUpdateEntry *entry;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 wait_left;
    u16 temp_3_6;
    u8 temp_16;
    u8 state;
    u8 temp_3;
    u8 temp_3_2;
    u8 temp_3_3;
    u8 temp_3_4;
    u8 temp_3_7;
    u8 group;
    u8 temp_5_2;
    u8 temp_5_3;
    struct Moby *temp_16_2;
    u8 *temp_16_3;
    u8 *temp_16_4;
    u8 *point;
    u8 *temp_16_6;
    struct SoldierVars *pvars;
    struct SoldierLink *child;
    struct SoldierLink *temp_2_6;
    struct SoldierPclass *temp_4_2;
    u8 *aim;

    pvars = *(void* *)(&moby->pvar);
    child = pvars->child;
    if (child != 0) {
        child->collision = 0;
        moby_update_bounds_us(pvars->child);
    }
    if (soldier_damage_update_us(moby) == 0) {
        temp_16 = moby->behavior;
        switch (temp_16) {                          /* switch 1; irregular */
        case 0:
            pvars->state = 1;
            if (pvars->target_info.valid == 1 || (moby_is_triggered(moby) != 0 && timer_tick_short_us(pvars->unk_3A0) != 0)) {
                group = moby->group;
                if (group < moby_group_total_thran_us && moby_groups_thran_us[group] != 0) {
                    moby_group_set_triggered(group, 1);
                }
                temp_3 = moby->state;
                if (temp_3 == 4) {
                    moby_set_state(moby, 8, 6);
                } else if (temp_3 == 5) {
                    moby_set_state(moby, 9, 6);
                } else if (pvars->unk_3A6 != 0) {
                    moby_set_state(moby, 3, 6);
                } else if (pvars->target_info.valid == 1) {
                    moby_set_state(moby, 0xC, 2);
                } else {
                    moby_set_state(moby, 0xC, 1);
                }
            }
            break;
        case 1:
            moby_set_triggered(moby, 0);
            if (pvars->target_info.valid == temp_16) {
                temp_5_3 = moby->group;
                if (temp_5_3 < moby_group_total_thran_us && moby_groups_thran_us[temp_5_3] != 0) {
                    moby_group_set_triggered(temp_5_3, 1);
                }
                moby_set_state(moby, 0xC, 2);
            }
            break;
        case 2:                                     /* switch 1 */
            moby_set_triggered(moby, 0);
            soldier_smash_moby_ahead(moby);
            if (pvars->target_info.valid == 0) {
                if (moby->state == 0xC) {
                    moby_set_state(moby, 6, 1);
                } else if (moby_state_entered(moby) == 0) {
                    moby_set_substate(moby, 1);
                    pvars->state = 6;
                }
            } else if (((temp_3_3 = moby->state) != 0x13) && (temp_3_3 != 0x19) && (vec_distance_xy_us(&moby->position, &pvars->target_info.position) <= 4.0f) && (fabs_asm((moby->position.z + 1.0f) - pvars->target_info.position.z) <= 1.5f)) {
                soldier_bot_release_fire_turn(moby);
                moby_set_state(moby, 0x13, -1);
            }
            if (pvars->unk_370 != 0) {
                aim_L19(moby, pvars, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED));
            }
            break;
        case 3:
            pvars->unk_3AE = 0;
            if (moby_substate_entered(moby) != 0) {
                soldier_bot_release_fire_turn(moby);
                temp_5_2 = moby->group;
                if (temp_5_2 < moby_group_total_thran_us && moby_groups_thran_us[temp_5_2] != 0) {
                    moby_group_set_triggered(temp_5_2, 1);
                }
                moby->anim_speed = 1.0f;
            }
            if (enemy_knockback_update(moby, &pvars->reaction) & 2) {
                if (pvars->target_info.valid == 0) {
                    moby_set_state(moby, 6, 1);
                } else {
                    temp_3_2 = moby->prev_state;
                    if (temp_3_2 == 5) {
                        moby_set_state(moby, 9, 2);
                    } else if (temp_3_2 == 1 || temp_3_2 == 4) {
                        moby_set_state(moby, 0xC, 2);
                    } else {
                        moby_set_state(moby, pvars->state, 2);
                    }
                }
            }
            break;
        }
        if (pvars->damage.health <= 0.0f) {
            soldier_explode(moby);
            moby_remove_us(moby);
        } else {
            state = moby->state;
            switch (state) {                     /* switch 4 */
            case 1:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    if (pvars->unk_3A6 != 0) {
                        moby->collision = 0;
                        moby->mode_flags = (u16) ((moby->mode_flags | 0x41) & 0xEFFF);
                        moby_sounds_stop(moby, 1);
                    }
                    moby_anim_blend_us(moby, 0, 0, 10);
                }
                if (moby->anim_flags & 2) {
                    if (rand_below_us(300) == 0) {
                        moby_anim_blend_us(moby, 1, 0, 0);
                    } else {
                        moby_anim_blend_us(moby, 0, 0, 0);
                    }
                }
                break;
            case 2:                                 /* switch 4 */
                temp_16_2 = moby_array_base_thran_us + (pvars->moby_index << 8);
                pvars->unk_3AE = 0;
                temp_4 = moby_damage_record_us(temp_16_2);
                if ((temp_16_2 == 0) || (temp_3_4 = temp_16_2->state, (temp_3_4 == 0xFE)) || (temp_3_4 == 0xFD) || ((temp_4 != 0) && (temp_4->health <= 0.0f)) || ((temp_16_2->oclass == 0x1AB8) && (temp_16_2->behavior == 5))) {
                    *(vu0_q *)&pvars->point = ((MobyArrayEntry *)moby_array_base_thran_us)[pvars->moby_index].pos;
                    temp_3_5 = pvars->hold_frames - 1;
                    pvars->hold_frames = temp_3_5;
                    if (temp_3_5 == 0) {
                        pvars->moby_index = -1;
                        moby_set_state(moby, 1, 0);
                        moby_set_triggered(moby, 1);
                        teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                    }
                }
                break;
            case 3:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                hold_frames = pvars->hold_frames - 1;
                pvars->hold_frames = hold_frames;
                if (hold_frames == 0) {
                    if (pvars->target_info.valid == 1) {
                        moby_set_state(moby, 0xC, 2);
                    } else {
                        moby_set_state(moby, 6, 1);
                    }
                    moby_set_triggered(moby, 1);
                    teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                    pvars->unk_3A6 = 0;
                }
                break;
            case 4:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend_us(moby, 2, 0, 30);
                }
                if (moby->anim_flags & 2) {
                    if (pvars->unk_37A != 0 && moby->state_time >= 481U && (rand_below_us(10) == 0 || moby->state_time >= 1201U)) {
                        moby_anim_blend_us(moby, 1, 0, 20);
                        moby->state_time = 0U;
                    } else {
                        moby_anim_blend_us(moby, 2, 0, 30);
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                pvars->reaction.light_hit_share = 2.0f;
                moby->collision = 0;
                moby->mode_flags = (u16) (moby->mode_flags & 0xEFFF);
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend_us(moby, 3, 0, 0);
                    pvars->point = moby->position;
                    pvars->point.w = 0.0f;
                    *(s32 *)&moby->anim_speed = 0;
                    moby->position.z = (f32) (moby->position.z - 4.0f);
                }
                break;
            case 6:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->wait_left = 1200U;
                    moby_anim_blend_us(moby, 1, 0, 10);
                }
                wait_left = pvars->wait_left - 1;
                pvars->wait_left = wait_left;
                if ((wait_left << 0x10) == 0) {
                    if (pvars->unk_3AA != 0) {
                        moby_set_state(moby, 4, 0);
                    } else {
                        moby_set_state(moby, 1, 0);
                    }
                }
                break;
            case 8:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if ((moby_state_entered(moby) != 0) && (moby->prev_seq == 2)) {
                    moby_anim_blend_us(moby, 3, 0, 0);
                    moby->anim_speed = 0.75f;
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0xC, 2);
                    moby->anim_speed = 1.0f;
                }
                break;
            case 9:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    temp_4_2 = *(void* *)(&moby->pclass);
                    temp_3_6 = moby->mode_flags & 0xFFBE;
                    moby->mode_flags = temp_3_6;
                    moby->mode_flags = (u16) (temp_3_6 | (temp_4_2->unk_44 & 0x1000));
                    moby->collision = temp_4_2->collision;
                    moby->anim_speed = 1.0f;
                    pvars->point.w = 0.0f;
                }
                point_w = pvars->point.w + NTSC_FRAME_TIME;
                pvars->point.w = point_w;
                moby->position.z = (f32) ((pvars->point.z - 4.0f) + (point_w * point_w * 18.3f));
                if (moby->state_time >= 27U) {
                    moby_set_state(moby, 0xA, -1);
                    pvars->point.w = 0.0f;
                }
                break;
            case 10:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby->collision = moby->pclass->collision;
                    moby->mode_flags = (u16) (moby->mode_flags | 0x1000);
                    moby_anim_blend_us(moby, 4, 0, 10);
                }
                temp_f20 = pvars->point.w + NTSC_FRAME_TIME;
                pvars->point.w = temp_f20;
                vec_scale_us(&v10.x, &moby->matrix[0], temp_f20 * 0.0f);
                vec_add_ba(&moby->position, &v10, &pvars->point);
                home_z = moby->position.z + ((15.0f - (temp_f20 * 25.0f)) * temp_f20);
                moby->position.z = home_z;
                point_z = pvars->point.z;
                if (home_z <= point_z) {
                    moby->position.z = point_z;
                    moby_set_state(moby, 0xB, -1);
                }
                break;
            case 11:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->reaction.light_hit_share = 1.0f;
                    moby_anim_blend_us(moby, 5, 0, 0);
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0xC, 2);
                }
                break;
            case 12:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (pvars->map_path_index2 != -1) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    soldier_pick_move_state(moby);
                }
                break;
            case 13:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0xD;
                    moby_anim_blend_us(moby, 0, 0, 15);
                    if (pvars->unk_378 != 0) {
                        temp_5_4 = map_path_table_thran_us[pvars->map_path_index2];
                        walker_set_path(moby, temp_5_4, *temp_5_4 - 1, 0);
                        pvars->unk_378 = 0;
                    }
                }
                pvars->unk_3AE = 1;
                if (walker_follow_path_by_index(moby, pvars->map_path_index2) != 0) {
                    pvars->unk_378 = 1;
                    pvars->map_path_index2 = -1;
                    soldier_pick_move_state(moby);
                }
                break;
            case 16:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0x10;
                    moby_anim_blend_us(moby, 0, 0, 15);
                    if (pvars->unk_378 != 0) {
                        temp_16_3 = &moby->position;
                        path = map_path_table_thran_us[pvars->map_path_index];
                        distance = vec_distance_xy_us(temp_16_3, path + 4);
                        if (vec_distance_xy_us(temp_16_3, path + (*path << 2)) < distance) {
                            walker_set_path(moby, path, 0, *path - 1);
                        } else {
                            walker_set_path(moby, path, *path - 1, 0);
                        }
                    }
                    pvars->unk_378 = 0;
                }
                pvars->unk_3AE = 1;
                if (walker_follow_path_by_index(moby, pvars->map_path_index) != 0) {
                    moby_set_state(moby, 0xF, -1);
                    pvars->unk_378 = 1;
                }
                break;
            case 15:                                /* switch 4 */
                if (soldier_may_fire(moby, pvars) != 0) {
                    soldier_take_fire_turn(moby);
                    moby_set_state(moby, 0xE, -1);
                } else {
                    if (moby_state_entered(moby) != 0) {
                        moby_anim_blend_us(moby, 6, 0, 10);
                    }
                    aim_L19(moby, pvars, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED));
                }
                break;
            case 14:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0xE;
                    moby_anim_blend_us(moby, 0, 0, 15);
                    if (pvars->unk_378 != 0) {
                        temp_16_4 = &moby->position;
                        temp_17_2 = map_path_table_thran_us[pvars->map_path_index];
                        temp_f20_3 = vec_distance_xy_us(temp_16_4, temp_17_2 + 4);
                        if (vec_distance_xy_us(temp_16_4, temp_17_2 + (*temp_17_2 << 2)) < temp_f20_3) {
                            walker_set_path(moby, temp_17_2, 0, *temp_17_2 - 1);
                        } else {
                            walker_set_path(moby, temp_17_2, *temp_17_2 - 1, 0);
                        }
                    }
                    pvars->unk_378 = 0;
                }
                pvars->unk_3AE = 1;
                if (walker_follow_path_by_index(moby, pvars->map_path_index) != 0) {
                    if (pvars->unk_3AC != 0) {
                        pvars->state = 0x10;
                    }
                    pvars->unk_378 = 1;
                    moby_set_state(moby, 0x14, -1);
                }
                break;
            case 17:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0x11;
                    moby_anim_blend_us(moby, 0, 0, 15);
                }
                pvars->unk_3AE = 0;
                point = &pvars->point;
                if (vec_distance_xy_us(&moby->position, point) < 1.0f) {
                    moby_set_state(moby, 0x14, -1);
                } else {
                    walker_step_facing_point(moby, point);
                }
                break;
            case 18:
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0x12;
                    moby_anim_blend_us(moby, 0, 0, 15);
                    if (moby->prev_state != 0x1D) {
                        var_17 = 0;
                        *(vu0_q *)&pvars->point = *(vu0_q *)&pvars->target_info.position;
                        current_point = pvars->current_point;
                        while (entry = area_table + pvars->route * 0x30, var_17 < entry->unk_32) {
                                if (var_17 != current_point) {
                                    temp_16_6 = cuboid_array_thran_us + (((s32 *)(((SoldierUpdateAreaTable *)(area_table + pvars->route * 0x30))->unk_40))[var_17] << 7);
                                    temp_f20_4 = vec_distance_xy_us(temp_16_6 + 0x30, &pvars->target_info.position);
                                    if (vec_distance_xy_us(&pvars->point, &pvars->target_info.position) < temp_f20_4) {
                                        *(vu0_q *)&pvars->point = ((SoldierUpdateData *)temp_16_6)->unk_30;
                                        pvars->current_point = var_17;
                                    }
                                }
                            var_17 += 1;
                        }
                    }
                }
                pvars->unk_3AE = 1;
                if (vec_distance_xy_us((&moby->position), (&pvars->point)) < 1.0f) {
                    moby_set_state(moby, 0x14, -1);
                } else {
                    walker_step_facing_point(moby, (&pvars->point));
                }
                break;
            case 20:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->shot_count = 0;
                    moby_anim_blend_us(moby, 8, 0, 10);
                }
                if ((moby->cur_seq == 8) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_anim_blend_us(moby, 6, 0, 10);
                }
                aim_L19(moby, pvars, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED));
                if ((soldier_may_fire(moby, pvars) != 0) && (moby->anim_flags & 2)) {
                    soldier_take_fire_turn(moby);
                    if (moby->cur_seq == 6) {
                        moby_set_state(moby, 0x16, -1);
                    } else {
                        moby_set_state(moby, 0x17, -1);
                    }
                }
                break;
            case 22:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend_us(moby, 8, 0, 10);
                    moby->anim_speed = 10.0f;
                }
                aim_L19(moby, pvars, DEG_TO_RAD(48.0f) * NTSC_FRAME_TIME, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED));
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0x17, -1);
                    moby->anim_speed = 1.0f;
                }
                break;
            case 26:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->timer_38C = pvars->timer_38_c;
                    moby_anim_blend_us(moby, 0xA, 0, 0);
                    moby->anim_speed = 1.0f;
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0x18, -1);
                }
                break;
            case 23:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    if (soldier_line_of_fire_clear(moby) == 0) {
                        soldier_bot_release_fire_turn(moby);
                        pvars->timer_38C = pvars->timer_38_c;
                        moby_set_state(moby, 0x18, -1);
                    }
                    if (pvars->shot_count == 0) {
                        soldier_voice_line_us(moby, 1);
                    }
                    shot_count = (u16)pvars->shot_count + 1;
                    pvars->shot_count = shot_count;
                    if ((s16)shot_count >= 4) {
                        moby_anim_blend_us(moby, 8, 0, 10);
                        moby->anim_speed = 2.0f;
                    } else {
                        moby_anim_blend_us(moby, 9, 0, 0);
                        moby->anim_speed = 2.0f;
                    }
                }
                temp_2_6 = D_001A73E8[0];
                var_5_9 = 5;
                while (temp_2_6 != 0) {
                    next = temp_2_6->next;
                    if (next == temp_2_6) {
                        break;
                    }
                    var_5_9 -= 1;
                    if (var_5_9 == 0) {
                        break;
                    }
                    if (temp_2_6 == moby) {
                        moby_set_state(moby, 0x1B, -1);
                        break;
                    }
                    temp_2_6 = next;
                }
                if (moby->state != 0x1B) {
                    aim_L19(moby, pvars, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED));
                    if (pvars->shot_count < 4 && soldier_fire_shot_us(moby) == 0) {
                        pvars->shot_count = 4;
                        moby_set_state(moby, 0x17, -1);
                    } else if (moby->anim_flags & 2) {
                        if (pvars->shot_count >= 4) {
                            moby_set_state(moby, 0x1A, -1);
                        } else {
                            moby_set_state(moby, 0x17, -1);
                        }
                    }
                }
                break;
            case 27:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->timer_38C = pvars->timer_38_c;
                    moby->anim_speed = 1.0f;
                    moby_anim_blend_us(moby, 0xB, 0, 0);
                    soldier_voice_line_us(moby, 2);
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0x18, -1);
                }
                break;
            case 24:                                /* switch 4 */
                pvars->unk_3AE = 0;
                soldier_bot_release_fire_turn(moby);
                moby->anim_speed = 1.0f;
                moby_set_state(moby, pvars->state, -1);
                break;
            case 19:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend_us(moby, 0, 0, 15);
                    nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint.x);
                }
                pvars->unk_3AE = 1;
                nav_goal_update_us(moby, &pvars->nav_goal.waypoint.x, 0, 0);
                walker_step_facing_point(moby, &pvars->nav_goal.waypoint.x);
                if ((vec_distance_xy_us(&moby->position, &pvars->target_info.position) <= 4.0f) && (fabs_asm((moby->position.z + 1.0f) - pvars->target_info.position.z) <= 1.5f)) {
                    moby_set_state(moby, 0x19, -1);
                }
                break;
            case 25:
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend_us(moby, 7, 0, 10);
                    soldier_voice_line_us(moby, 1);
                }
                aim_L19(moby, pvars, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED));
                temp_f1_3 = (f32) (s32) moby_anim_frame_number(moby);
                if (temp_f1_3 >= 13.0f && temp_f1_3 <= 15.0f) {
                    moby_point_position_us(moby, 3, &v10);
                    vec_sub_ba(&v10, &v10, &moby->position);
                    vec_scale_us(&v10.x, &v10, 0.6f);
                    vec_add_ab(&v10, &v10, &moby->position);
                    v10.z += 0.3f;
                    ball_damage_pushed(moby, &v10, (pvars->damage.infected != 0) ? 0x10001 : 1, 0, 1, 0, 1.4f, (f32) pvars->damage.damage2, 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    soldier_voice_line_us(moby, 2);
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, pvars->state, -1);
                }
                break;
            case 30:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    walker_set_params(moby, 0.00833333377f, 0.0250000022f, (DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(288.0f) * NTSC_FRAME_TIME);
                    moby_anim_blend_us(moby, 0xE, 0, 10);
                }
                if (moby->anim_flags & 2) {
                    moby_anim_blend_us(moby, 0xF, 0, 200);
                    moby->anim_speed = 100.0f;
                    moby_set_state(moby, 0x1F, -1);
                }
                break;
            case 31:                                /* switch 4 */
                if ((moby_state_entered(moby) != 0) && ((u32) (moby->prev_seq - 0xE) >= 2U)) {
                    temp_3_7 = moby->cur_seq;
                    if (temp_3_7 != 0xF) {
                        if (temp_3_7 != 0xE) {
                        moby_anim_blend_us(moby, 0xF, 0, 10);
                        moby->anim_speed = 2.0f;
                        }
                    }
                }
                if ((moby->anim_flags & 2) && (pvars->target_info.valid == 1)) {
                    moby->anim_speed = 1.0f;
                    moby_set_state(moby, 0x20, -1);
                }
                break;
            case 32:
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend_us(moby, 0x10, 0, 10);
                    nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint.x);
                }
                if (pvars->target_info.valid == 0) {
                    moby_anim_blend_us(moby, 0xF, 0, 10);
                    moby_set_state(moby, 0x1F, -1);
                }
                {
                vu0_v4 *a = &v10;
                vu0_v4 *b = &v20;
                *(vu0_q *)a = *(vu0_q *)&moby->position;
                v10.z += 0.1f;
                vec_scale_us(&b->x, &moby->matrix[0], 1.0f);
                vec_add_ab(b, b, a);
                if (coll_line_us(a, b, 16, moby, 0) != 0) {
                    if (coll_hit_moby_thran_us[0] != 0 && ((struct Moby *)coll_hit_moby_thran_us[0])->oclass == 0x1D61) {
                        moby->position.z += NTSC_FRAME_TIME;
                    }
                }
                }
                aim = &pvars->target_info.position;
                walker_step_facing_point(moby, aim);
                if (vec_distance_xy_us(&moby->position, aim) <= 2.8f && fabs_asm((moby->position.z + 1.0f) - pvars->target_info.position.z) <= 1.5f && soldier_path_to_target_clear(moby, 0.2f) != 0) {
                    moby_set_state(moby, 0x21, -1);
                }
                break;
            case 33:
                if (moby_state_entered(moby) != 0) {
                    soldier_voice_line_us(moby, 1);
                    moby_anim_blend_us(moby, 0x11, 0, 10);
                }
                aim_L19(moby, pvars, (DEG_TO_RAD(880.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME_SQUARED));
                temp_f1_4 = (f32) (s32) moby_anim_frame_number(moby);
                if (temp_f1_4 >= 9.0f && temp_f1_4 <= 13.0f) {
                    moby_point_position_us(moby, 2, &v10);
                    vec_sub_ba(&v20, &v10, &moby->position);
                    vec_scale_us(&v20.x, &v20, 0.7f);
                    vec_add_ab(&v10, &v20, &moby->position);
                    ball_damage_pushed(moby, &v10, 1, 0, 1, 0, 0.8f, (f32) pvars->damage.damage2, 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    soldier_voice_line_us(moby, 2);
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0x1F, -1);
                }
                break;
            }
            soldier_late_update_us(moby);
        }
    }
}
/* localdecomp:end func_L19_003AE060 */
