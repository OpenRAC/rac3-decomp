#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/audio_types.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/hero.h"
#include "structs/enemy.h"

/* localdecomp:start func_L19_003AFB40 */
extern StreamState sound_stream_state;
extern s32 soldier_voice_pair_last_frame;
extern s32 soldier_voice_queue_last_frame;
extern s32 soldier_voice_pair_index;
extern s32 soldier_voice_queue_index;
__asm__(".extern D_L19_001E1970, 16");
extern s32 soldier_voice_queue;
extern s32 frame_counter;
extern s32 soldier_voice_line_active_thran;
extern s32 rand_below(s32);
extern void stream_voice_request(s32, struct Moby *);

/* Plays a soldier's voice line unless the voice stream is busy: mode 0 alternates its two lines
   (at most every 1000 frames), mode 2 cycles through the five shuffled ones (every 500 frames),
   mode 1 plays nothing. */
void soldier_voice_line(struct Moby *obj, s32 mode) {
    SoldierVoicePvars *pvars = obj->pvar;
    s32 line;

    if (sound_stream_state.channels[1].handle != 0)
        return;
    if (sound_stream_state.voice_request != -1)
        return;
    if (sound_stream_state.channels[2].handle != 0)
        return;
    line = -1;
    if (mode == 0 && rand_below(2) == 0 && soldier_voice_pair_last_frame + 1000 < frame_counter) {
        line = pvars->a[soldier_voice_pair_index];
        soldier_voice_pair_index = soldier_voice_pair_index + 1;
        if (soldier_voice_pair_index >= 2)
            soldier_voice_pair_index = 0;
        soldier_voice_pair_last_frame = frame_counter;
    } else if (mode == 1) {
    } else if (mode == 2) {
        if (rand_below(2) == 0 && soldier_voice_queue_last_frame + 500 < frame_counter) {
            line = (&soldier_voice_queue)[soldier_voice_queue_index++];
            if (soldier_voice_queue_index >= 5)
                soldier_voice_queue_index = 0;
            soldier_voice_queue_last_frame = frame_counter;
        }
    }
    if (line != -1) {
        stream_voice_request(line + 2000, obj);
        soldier_voice_line_active_thran = 1;
    }
}
/* localdecomp:end func_L19_003AFB40 */

/* localdecomp:start func_L19_003AFCB0 */
#include "vu0.h"
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern int moby_state_entered(u8 *);
extern int moby_substate_entered(void *a0);
extern s32 timer_tick_short(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_is_triggered(void *);
extern void vec_scale(f32 *, void *, f32);
extern void moby_remove(void *p);
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(u8 *, s32);
extern void nav_goal_set_moby(u8 *, u8 *, u8 *);
extern void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_group_set_triggered(s32, s32);
f32 *moby_damage_record(void *);                         /* extern */
f32 moby_anim_frame_number(void *);                  /* extern */
void moby_set_state(void *, s32, s32);    /* extern */
void moby_set_substate(void *, s32);         /* extern */
void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
void angle_spring(void *, f32, void *, s32, f32, f32, f32); /* extern */
s32 enemy_knockback_update(void *, void *);              /* extern */
void nav_goal_update(void *, void *, s32, s32); /* extern */
s32 walker_step_facing_point(void *, void *);          /* extern */
s32 walker_follow_path_by_index(void *, s32);                 /* extern */
s32 soldier_bot_path_clear_low(void *);                      /* extern */
void soldier_bot_release_fire_turn(void *);                  /* extern */
s32 soldier_may_fire(void *, void *);              /* extern */
s32 soldier_take_fire_turn(void *);                  /* extern */
s32 soldier_late_update(void *);                  /* extern */
s32 soldier_damage_update(void *);                      /* extern */
s32 soldier_pick_move_state(void *);                  /* extern */
s32 soldier_path_to_target_clear(void *, f32);             /* extern */
s32 soldier_smash_moby_ahead(void *);                  /* extern */
s32 soldier_fire_shot(void *);                      /* extern */
s32 soldier_explode(void *);                  /* extern */
s32 soldier_line_of_fire_clear(void *);                      /* extern */
extern u8 *area_table;
extern u8 *moby_array;
extern s32 moby_group_total;
extern u8 *D_001A73E8[];
extern u8 *cuboids;
extern u8 *coll_hit_moby[];
extern s32 moby_groups[];
extern s32 *map_path_table[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} SoldierVoiceLineRoute;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} SoldierVoiceLinePoint;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} SoldierVoiceLineAreaTable;


/*
 * Springs the moby's yaw toward the target position in its pvars, with the given spring gain and
 * damping.
 */
static __inline__ void aim_L19(struct Moby *moby, struct AimL19Vars *pvars, f32 gain, f32 damping) {
    angle_spring(&moby->rotation.z, fast_atan2(pvars->unk_220 - moby->position.x, pvars->unk_224 - moby->position.y), &pvars->unk_390, 0, gain, damping, 0.50265485f);
}

/* Main update of an enemy soldier: after damage handling, reacts to being triggered and runs its
   state machine (waiting, following paths and patrol points, jumping, chasing, shooting and
   melee). */
void soldier_update(struct Moby *moby) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 var_5_4;
    s32 links_left;
    s32 var_6;
    s32 var_7;
    f32 var_f0;
    struct DamageRecord *victim_health;
    f32 height;
    f32 fall_time;
    f32 floor_height;
    f32 swing_frame;
    f32 shot_frame;
    f32 jump_time;
    f32 first_distance;
    f32 walk_first_distance;
    f32 point_distance;
    s16 current_point;
    s16 temp_2_5;
    s32 point_index;
    s32 *path;
    s32 *walk_path;
    s32 *ground_path;
    s32 frames_left;
    s32 hold_frames;
    s32 temp_4_3;
    s32 shot_count;
    s32 var_5;
    s32 var_5_10;
    u8 *next;
    SoldierVoiceLineRoute *route;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 wait_left;
    u16 mode_flags;
    u8 anim_state;
    u8 state;
    u8 spawn_state;
    u8 last_anim_state;
    u8 cur_state;
    u8 victim_state;
    u8 anim;
    u8 group;
    u8 landing_group;
    u8 patrol_group;
    struct Moby *victim;
    u8 *moby_pos;
    u8 *walk_pos;
    u8 *goal;
    u8 *point;
    struct SoldierVars *pvars;
    struct Moby *child;
    struct SoldierLink *link;
    struct SoldierPclass *pclass;
    u8 *target_pos;

    pvars = *(void* *)(&moby->pvar);
    child = pvars->child;
    if (child != 0) {
        child->collision = 0;
        moby_update_bounds(pvars->child);
    }
    if (soldier_damage_update(moby) == 0) {
        anim_state = moby->behavior;
        switch (anim_state) {                          /* switch 1; irregular */
        case 0:
            pvars->state = 1;
            if (pvars->target_info.valid == 1 || (moby_is_triggered(moby) != 0 && timer_tick_short(pvars->unk_3A0) != 0)) {
                group = moby->group;
                if (group < moby_group_total && moby_groups[group] != 0) {
                    moby_group_set_triggered(group, 1);
                }
                spawn_state = moby->state;
                if (spawn_state == 4) {
                    moby_set_state(moby, 8, 6);
                } else if (spawn_state == 5) {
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
            if (pvars->target_info.valid == anim_state) {
                patrol_group = moby->group;
                if (patrol_group < moby_group_total && moby_groups[patrol_group] != 0) {
                    moby_group_set_triggered(patrol_group, 1);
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
            } else if (((cur_state = moby->state) != 0x13) && (cur_state != 0x19) && (vec_distance_xy(&moby->position, &pvars->target_info.position) <= 4.0f) && (fabs_asm((moby->position.z + 1.0f) - pvars->target_info.position.z) <= 1.5f)) {
                soldier_bot_release_fire_turn(moby);
                moby_set_state(moby, 0x13, -1);
            }
            if (pvars->unk_370 != 0) {
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
            }
            break;
        case 3:
            pvars->unk_3AE = 0;
            if (moby_substate_entered(moby) != 0) {
                soldier_bot_release_fire_turn(moby);
                landing_group = moby->group;
                if (landing_group < moby_group_total && moby_groups[landing_group] != 0) {
                    moby_group_set_triggered(landing_group, 1);
                }
                moby->anim_speed = 1.0f;
            }
            if (enemy_knockback_update(moby, &pvars->reaction) & 2) {
                if (pvars->target_info.valid == 0) {
                    moby_set_state(moby, 6, 1);
                } else {
                    last_anim_state = moby->prev_state;
                    if (last_anim_state == 5) {
                        moby_set_state(moby, 9, 2);
                    } else if (last_anim_state == 1 || last_anim_state == 4) {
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
            moby_remove(moby);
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
                    moby_anim_blend(moby, 0, 0, 8);
                }
                if (moby->anim_flags & 2) {
                    if (rand_below(250) == 0) {
                        moby_anim_blend(moby, 1, 0, 0);
                    } else {
                        moby_anim_blend(moby, 0, 0, 0);
                    }
                }
                break;
            case 2:                                 /* switch 4 */
                victim = moby_array + (pvars->moby_index << 8);
                pvars->unk_3AE = 0;
                victim_health = moby_damage_record(victim);
                if ((victim == 0) || (victim_state = victim->state, (victim_state == 0xFE)) || (victim_state == 0xFD) || ((victim_health != 0) && (victim_health->health <= 0.0f)) || ((victim->oclass == 0x1AB8) && (victim->behavior == 5))) {
                    *(vu0_q *)&pvars->point = ((MobyArrayEntry *)moby_array)[pvars->moby_index].pos;
                    hold_frames = pvars->hold_frames - 1;
                    pvars->hold_frames = hold_frames;
                    if (hold_frames == 0) {
                        pvars->moby_index = -1;
                        moby_set_state(moby, 1, 0);
                        moby_set_triggered(moby, 1);
                        teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    }
                }
                break;
            case 3:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                frames_left = pvars->hold_frames - 1;
                pvars->hold_frames = frames_left;
                if (frames_left == 0) {
                    if (pvars->target_info.valid == 1) {
                        moby_set_state(moby, 0xC, 2);
                    } else {
                        moby_set_state(moby, 6, 1);
                    }
                    moby_set_triggered(moby, 1);
                    teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    pvars->unk_3A6 = 0;
                }
                break;
            case 4:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 2, 0, 0x19);
                }
                if (moby->anim_flags & 2) {
                    if (pvars->unk_37A != 0 && moby->state_time >= 0x191U && (rand_below(8) == 0 || moby->state_time >= 0x3E9U)) {
                        moby_anim_blend(moby, 1, 0, 0x11);
                        moby->state_time = 0U;
                    } else {
                        moby_anim_blend(moby, 2, 0, 0x19);
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                pvars->reaction.light_hit_share = 2.0f;
                moby->collision = 0;
                moby->mode_flags = (u16) (moby->mode_flags & 0xEFFF);
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 3, 0, 0);
                    pvars->point = moby->position;
                    pvars->point.w = 0.0f;
                    *(s32 *)&moby->anim_speed = 0;
                    moby->position.z = (f32) (moby->position.z - 4.0f);
                }
                break;
            case 6:                                 /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->wait_left = 0x3E8U;
                    moby_anim_blend(moby, 1, 0, 8);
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
                    moby_anim_blend(moby, 3, 0, 0);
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
                    pclass = *(void* *)(&moby->pclass);
                    mode_flags = moby->mode_flags & 0xFFBE;
                    moby->mode_flags = mode_flags;
                    moby->mode_flags = (u16) (mode_flags | (pclass->unk_44 & 0x1000));
                    moby->collision = pclass->collision;
                    moby->anim_speed = 1.0f;
                    pvars->point.w = 0.0f;
                }
                fall_time = pvars->point.w + 0.02f;
                pvars->point.w = fall_time;
                moby->position.z = (f32) ((pvars->point.z - 4.0f) + (fall_time * fall_time * 18.3f));
                if (moby->state_time >= 0x16U) {
                    moby_set_state(moby, 0xA, -1);
                    pvars->point.w = 0.0f;
                }
                break;
            case 10:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby->collision = moby->pclass->collision;
                    moby->mode_flags = (u16) (moby->mode_flags | 0x1000);
                    moby_anim_blend(moby, 4, 0, 8);
                }
                jump_time = pvars->point.w + 0.02f;
                pvars->point.w = jump_time;
                vec_scale(&v10.x, &moby->matrix[0], jump_time * 0.0f);
                vec_add_ba(&moby->position, &v10, &pvars->point);
                height = moby->position.z + ((15.0f - (jump_time * 25.0f)) * jump_time);
                moby->position.z = height;
                floor_height = pvars->point.z;
                if (height <= floor_height) {
                    moby->position.z = floor_height;
                    moby_set_state(moby, 0xB, -1);
                }
                break;
            case 11:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->reaction.light_hit_share = 1.0f;
                    moby_anim_blend(moby, 5, 0, 0);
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
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (pvars->unk_378 != 0) {
                        ground_path = map_path_table[pvars->map_path_index2];
                        walker_set_path(moby, ground_path, *ground_path - 1, 0);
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
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (pvars->unk_378 != 0) {
                        moby_pos = &moby->position;
                        path = map_path_table[pvars->map_path_index];
                        first_distance = vec_distance_xy(moby_pos, path + 4);
                        if (vec_distance_xy(moby_pos, path + (*path << 2)) < first_distance) {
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
                        moby_anim_blend(moby, 6, 0, 8);
                    }
                    aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                }
                break;
            case 14:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0xE;
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (pvars->unk_378 != 0) {
                        walk_pos = &moby->position;
                        walk_path = map_path_table[pvars->map_path_index];
                        walk_first_distance = vec_distance_xy(walk_pos, walk_path + 4);
                        if (vec_distance_xy(walk_pos, walk_path + (*walk_path << 2)) < walk_first_distance) {
                            walker_set_path(moby, walk_path, 0, *walk_path - 1);
                        } else {
                            walker_set_path(moby, walk_path, *walk_path - 1, 0);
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
                    moby_anim_blend(moby, 0, 0, 0xC);
                }
                pvars->unk_3AE = 0;
                goal = &pvars->point;
                if (vec_distance_xy(&moby->position, goal) < 1.0f) {
                    moby_set_state(moby, 0x14, -1);
                } else {
                    walker_step_facing_point(moby, goal);
                }
                break;
            case 18:
                if (moby_state_entered(moby) != 0) {
                    pvars->state = 0x12;
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (moby->prev_state != 0x1D) {
                        point_index = 0;
                        *(vu0_q *)&pvars->point = *(vu0_q *)&pvars->target_info.position;
                        current_point = pvars->current_point;
                        while (route = area_table + pvars->route * 0x30, point_index < route->unk_32) {
                                if (point_index != current_point) {
                                    point = cuboids + (((s32 *)(((SoldierVoiceLineAreaTable *)(area_table + pvars->route * 0x30))->unk_40))[point_index] << 7);
                                    point_distance = vec_distance_xy(point + 0x30, &pvars->target_info.position);
                                    if (vec_distance_xy(&pvars->point, &pvars->target_info.position) < point_distance) {
                                        *(vu0_q *)&pvars->point = ((SoldierVoiceLinePoint *)point)->unk_30;
                                        pvars->current_point = point_index;
                                    }
                                }
                            point_index += 1;
                        }
                    }
                }
                pvars->unk_3AE = 1;
                if (vec_distance_xy((&moby->position), (&pvars->point)) < 1.0f) {
                    moby_set_state(moby, 0x14, -1);
                } else {
                    walker_step_facing_point(moby, (&pvars->point));
                }
                break;
            case 20:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->shot_count = 0;
                    moby_anim_blend(moby, 8, 0, 8);
                }
                if ((moby->cur_seq == 8) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
                aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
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
                    moby_anim_blend(moby, 8, 0, 8);
                    moby->anim_speed = 10.0f;
                }
                aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0x17, -1);
                    moby->anim_speed = 1.0f;
                }
                break;
            case 26:                                /* switch 4 */
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    pvars->timer_38C = pvars->timer_38_c;
                    moby_anim_blend(moby, 0xA, 0, 0);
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
                        soldier_voice_line(moby, 1);
                    }
                    shot_count = (u16)pvars->shot_count + 1;
                    pvars->shot_count = shot_count;
                    if ((s16)shot_count >= 4) {
                        moby_anim_blend(moby, 8, 0, 8);
                        moby->anim_speed = 2.0f;
                    } else {
                        moby_anim_blend(moby, 9, 0, 0);
                        moby->anim_speed = 2.0f;
                    }
                }
                link = D_001A73E8[0];
                links_left = 5;
                while (link != 0) {
                    next = link->next;
                    if (next == link) {
                        break;
                    }
                    links_left -= 1;
                    if (links_left == 0) {
                        break;
                    }
                    if (link == moby) {
                        moby_set_state(moby, 0x1B, -1);
                        break;
                    }
                    link = next;
                }
                if (moby->state != 0x1B) {
                    aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                    if (pvars->shot_count < 4 && soldier_fire_shot(moby) == 0) {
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
                    moby_anim_blend(moby, 0xB, 0, 0);
                    soldier_voice_line(moby, 2);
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
                    moby_anim_blend(moby, 0, 0, 0xC);
                    nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint.x);
                }
                pvars->unk_3AE = 1;
                nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
                walker_step_facing_point(moby, &pvars->nav_goal.waypoint.x);
                if ((vec_distance_xy(&moby->position, &pvars->target_info.position) <= 4.0f) && (fabs_asm((moby->position.z + 1.0f) - pvars->target_info.position.z) <= 1.5f)) {
                    moby_set_state(moby, 0x19, -1);
                }
                break;
            case 25:
                pvars->unk_3AE = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 7, 0, 8);
                    soldier_voice_line(moby, 1);
                }
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                swing_frame = (f32) (s32) moby_anim_frame_number(moby);
                if (swing_frame >= 13.0f && swing_frame <= 15.0f) {
                    moby_point_position(moby, 3, &v10);
                    vec_sub_ba(&v10, &v10, &moby->position);
                    vec_scale(&v10.x, &v10, 0.6f);
                    vec_add_ab(&v10, &v10, &moby->position);
                    v10.z += 0.3f;
                    ball_damage_pushed(moby, &v10, (pvars->damage.infected != 0) ? 0x10001 : 1, 0, 1, 0, 1.4f, (f32) pvars->damage.damage2, 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    soldier_voice_line(moby, 2);
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, pvars->state, -1);
                }
                break;
            case 30:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    walker_set_params(moby, 0.0120000001f, 0.0300000012f, 0.00013962634f, 0.100530975f);
                    moby_anim_blend(moby, 0xE, 0, 8);
                }
                if (moby->anim_flags & 2) {
                    moby_anim_blend(moby, 0xF, 0, 0xA7);
                    moby->anim_speed = 100.0f;
                    moby_set_state(moby, 0x1F, -1);
                }
                break;
            case 31:                                /* switch 4 */
                if ((moby_state_entered(moby) != 0) && ((u32) (moby->prev_seq - 0xE) >= 2U)) {
                    anim = moby->cur_seq;
                    if (anim != 0xF) {
                        if (anim != 0xE) {
                        moby_anim_blend(moby, 0xF, 0, 8);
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
                    moby_anim_blend(moby, 0x10, 0, 8);
                    nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint.x);
                }
                if (pvars->target_info.valid == 0) {
                    moby_anim_blend(moby, 0xF, 0, 8);
                    moby_set_state(moby, 0x1F, -1);
                }
                {
                vu0_v4 *a = &v10;
                vu0_v4 *b = &v20;
                *(vu0_q *)a = *(vu0_q *)&moby->position;
                v10.z += 0.1f;
                vec_scale(&b->x, &moby->matrix[0], 1.0f);
                vec_add_ab(b, b, a);
                if (coll_line(a, b, 16, moby, 0) != 0) {
                    if (coll_hit_moby[0] != 0 && ((struct Moby *)coll_hit_moby[0])->oclass == 0x1D61) {
                        moby->position.z += 0.020000001f;
                    }
                }
                }
                target_pos = &pvars->target_info.position;
                walker_step_facing_point(moby, target_pos);
                if (vec_distance_xy(&moby->position, target_pos) <= 2.8f && fabs_asm((moby->position.z + 1.0f) - pvars->target_info.position.z) <= 1.5f && soldier_path_to_target_clear(moby, 0.2f) != 0) {
                    moby_set_state(moby, 0x21, -1);
                }
                break;
            case 33:
                if (moby_state_entered(moby) != 0) {
                    soldier_voice_line(moby, 1);
                    moby_anim_blend(moby, 0x11, 0, 8);
                }
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                shot_frame = (f32) (s32) moby_anim_frame_number(moby);
                if (shot_frame >= 9.0f && shot_frame <= 13.0f) {
                    moby_point_position(moby, 2, &v10);
                    vec_sub_ba(&v20, &v10, &moby->position);
                    vec_scale(&v20.x, &v20, 0.7f);
                    vec_add_ab(&v10, &v20, &moby->position);
                    ball_damage_pushed(moby, &v10, 1, 0, 1, 0, 0.8f, (f32) pvars->damage.damage2, 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    soldier_voice_line(moby, 2);
                }
                if (moby->anim_flags & 2) {
                    moby_set_state(moby, 0x1F, -1);
                }
                break;
            }
            soldier_late_update(moby);
        }
    }
}
/* localdecomp:end func_L19_003AFCB0 */

/* localdecomp:start func_L19_003B1730 */
__asm__(".extern D_L19_001E1970, 16");
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Initializes a soldier: shuffles its five voice lines, sets its movement, health and reaction
   values, drops it to the ground, spawns its child moby (class 0x1D62) and picks the starting
   state. Returns 0. */
s32 soldier_init(struct Moby *self) {
    struct SoldierVars *pvars = self->pvar;
    s32 lines[5];
    s32 i;
    s32 pick;
    s32 count;
    s32 line;
    struct Moby *child;

    soldier_voice_pair_index = rand_below(2);
    soldier_voice_queue_index = 0;
    soldier_voice_pair_last_frame = -500;
    soldier_voice_queue_last_frame = -500;
    for (i = 0; i < 3; i++)
        lines[i] = ((s32 *)pvars->unk_3B4)[i];
    for (i = 0; i < 2; i++)
        lines[i + 3] = ((s32 *)&pvars->unk_3B4[20])[i];
    count = 0;
    for (i = 5; i > 0; i--) {
        pick = rand_below(i);
        line = lines[pick];
        lines[pick] = lines[i - 1];
        (&soldier_voice_queue)[count++] = line;
    }
    pvars->timer_38_c = (pvars->timer_38_c * 5 + 2) / 6;
    pvars->reaction.heavy_hit_share = 2.0f;
    pvars->reaction.state = 0x1D;
    pvars->reaction.behavior = 3;
    pvars->reaction.no_flinch = 1;
    pvars->unk_378 = 1;
    pvars->reaction.light_hit_share = 0.3f;
    pvars->clearance = 0.25f;
    pvars->walker_radius = 1.0f;
    pvars->step_up = 1.0f;
    pvars->step_down = 1.75f;
    pvars->max_slope = 1.65806282f;
    pvars->turn_limit = 0.34906584f;
    pvars->gravity = 0.00392000005f;
    pvars->unk_370 = 1;
    pvars->walker_flags |= 0x10;
    walker_set_params(self, 0.006f, 0.15f, 0.0100530973f, 0.251327425f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 100;
        pvars->damage.health = 100.0f;
    }
    pvars->damage.suckable = 0;
    self->position.z = raycast_down_height_front(&self->position, 0, 0, 0.5f);
    pvars->damage.aim_height = 2.0f;
    pvars->damage.life_state = 1;
    pvars->damage.suckable = 0;
    child = moby_spawn(0x1D62, 0);
    pvars->child = child;
    child->position = *(vu0_v4 *)&self->position;
    if (pvars->moby_index != -1) {
        moby_set_state(self, 2, 4);
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        self->collision = 0;
        moby_sounds_stop(self, 1);
    } else if (pvars->unk_3A8 != 0) {
        moby_set_state(self, 5, 0);
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        self->collision = 0;
        moby_sounds_stop(self, 1);
    } else if (pvars->unk_3AA != 0) {
        moby_set_state(self, 4, 0);
    } else {
        moby_set_state(self, 1, 0);
    }
    moby_anim_blend(self, 0, 0, 0);
    self->bangles = 0x1EFF;
    pvars->current_point = -1;
    pvars->unk_382 = 4;
    pvars->state = 12;
    return 0;
}
/* localdecomp:end func_L19_003B1730 */
