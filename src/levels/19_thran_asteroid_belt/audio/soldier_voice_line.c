#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"

/* localdecomp:start func_L19_003AFB40 */
typedef struct { u8 pad[0x3C0]; s32 a[2]; } SoldierVoicePvars;
typedef struct { u8 pad24[0x24]; s32 x24; u8 pad28[0x44]; s32 x6C; u8 pad70[0x24]; s32 x94; } SoundStreamState;
extern SoundStreamState sound_stream_state;
extern s32 soldier_voice_pair_last_frame;
extern s32 soldier_voice_queue_last_frame;
extern s32 soldier_voice_pair_index;
extern s32 soldier_voice_queue_index;
__asm__(".extern D_L19_001E1970, 16");
extern s32 soldier_voice_queue;
extern s32 frame_counter;
extern s32 soldier_voice_line_active_thran;
extern s32 rand_below(s32);
extern void stream_voice_request(s32, u8 *);

/* Plays a soldier's voice line unless the voice stream is busy: mode 0 alternates its two lines
   (at most every 1000 frames), mode 2 cycles through the five shuffled ones (every 500 frames),
   mode 1 plays nothing. */
void soldier_voice_line(u8 *obj, s32 mode) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    s32 line;

    if (sound_stream_state.x6C != 0)
        return;
    if (sound_stream_state.x24 != -1)
        return;
    if (sound_stream_state.x94 != 0)
        return;
    line = -1;
    if (mode == 0 && rand_below(2) == 0 && soldier_voice_pair_last_frame + 1000 < frame_counter) {
        line = ((SoldierVoicePvars *)pvars)->a[soldier_voice_pair_index];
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
typedef int u128_t __attribute__((mode(TI)));
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern int moby_state_entered(u8 *);
extern int moby_substate_entered(void *a0);
extern s32 rand_below(s32);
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
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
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



/* Springs the moby's yaw (+0xF8) toward the target position in its pvars, with the given spring
   gain and damping. */
static __inline__ void aim_L19(u8 *moby, u8 *pvars, f32 gain, f32 damping) {
    angle_spring(moby + 0xF8, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)), pvars + 0x390, 0, gain, damping, 0.50265485f);
}

typedef struct { u8 b[0x30]; } T30_3AFCB0;
typedef struct { u8 pad[0x10]; u128_t pos; u8 rest[0xE0]; } MobyArrayEntry;
/* Main update of an enemy soldier: after damage handling, reacts to being triggered and runs its
   state machine (waiting, following paths and patrol points, jumping, chasing, shooting and
   melee). */
void soldier_update(void *moby) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 var_5_4;
    s32 links_left;
    s32 var_6;
    s32 var_7;
    f32 var_f0;
    f32 *victim_health;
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
    u8 *route;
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
    u8 *victim;
    u8 *moby_pos;
    u8 *walk_pos;
    u8 *goal;
    u8 *point;
    u8 *pvars;
    u8 *child;
    u8 *link;
    u8 *pclass;
    u8 *target_pos;

    pvars = *(void* *)(moby + 0x68);
    child = *(void* *)(pvars + 0x39C);
    if (child != 0) {
        *(s32 *)(child + 0x98) = 0;
        moby_update_bounds(*(void* *)(pvars + 0x39C));
    }
    if (soldier_damage_update(moby) == 0) {
        anim_state = *(u8 *)(moby + 0x95);
        switch (anim_state) {                          /* switch 1; irregular */
        case 0:
            *(s32 *)(pvars + 0x398) = 1;
            if (*(s16 *)(pvars + 0x234) == 1 || (moby_is_triggered(moby) != 0 && timer_tick_short(pvars + 0x3A0) != 0)) {
                group = *(u8 *)(moby + 0x21);
                if ((s32) group < moby_group_total && moby_groups[group] != 0) {
                    moby_group_set_triggered(group, 1);
                }
                spawn_state = *(u8 *)(moby + 0x20);
                if (spawn_state == 4) {
                    moby_set_state(moby, 8, 6);
                } else if (spawn_state == 5) {
                    moby_set_state(moby, 9, 6);
                } else if (*(s16 *)(pvars + 0x3A6) != 0) {
                    moby_set_state(moby, 3, 6);
                } else if (*(s16 *)(pvars + 0x234) == 1) {
                    moby_set_state(moby, 0xC, 2);
                } else {
                    moby_set_state(moby, 0xC, 1);
                }
            }
            break;
        case 1:
            moby_set_triggered(moby, 0);
            if (*(s16 *)(pvars + 0x234) == anim_state) {
                patrol_group = *(u8 *)(moby + 0x21);
                if ((s32) patrol_group < moby_group_total && moby_groups[patrol_group] != 0) {
                    moby_group_set_triggered(patrol_group, 1);
                }
                moby_set_state(moby, 0xC, 2);
            }
            break;
        case 2:                                     /* switch 1 */
            moby_set_triggered(moby, 0);
            soldier_smash_moby_ahead(moby);
            if (*(s16 *)(pvars + 0x234) == 0) {
                if (*(u8 *)(moby + 0x20) == 0xC) {
                    moby_set_state(moby, 6, 1);
                } else if (moby_state_entered(moby) == 0) {
                    moby_set_substate(moby, 1);
                    *(s32 *)(pvars + 0x398) = 6;
                }
            } else if (((cur_state = *(u8 *)(moby + 0x20)) != 0x13) && (cur_state != 0x19) && (vec_distance_xy(moby + 0x10, pvars + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(moby + 0x18) + 1.0f) - *(f32 *)(pvars + 0x228)) <= 1.5f)) {
                soldier_bot_release_fire_turn(moby);
                moby_set_state(moby, 0x13, -1);
            }
            if (*(s32 *)(pvars + 0x370) != 0) {
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
            }
            break;
        case 3:
            *(s16 *)(pvars + 0x3AE) = 0;
            if (moby_substate_entered(moby) != 0) {
                soldier_bot_release_fire_turn(moby);
                landing_group = *(u8 *)(moby + 0x21);
                if ((s32) landing_group < moby_group_total && moby_groups[landing_group] != 0) {
                    moby_group_set_triggered(landing_group, 1);
                }
                *(f32 *)(moby + 0x48) = 1.0f;
            }
            if (enemy_knockback_update(moby, pvars + 0x160) & 2) {
                if (*(s16 *)(pvars + 0x234) == 0) {
                    moby_set_state(moby, 6, 1);
                } else {
                    last_anim_state = *(u8 *)(moby + 0x94);
                    if (last_anim_state == 5) {
                        moby_set_state(moby, 9, 2);
                    } else if (last_anim_state == 1 || last_anim_state == 4) {
                        moby_set_state(moby, 0xC, 2);
                    } else {
                        moby_set_state(moby, *(s32 *)(pvars + 0x398), 2);
                    }
                }
            }
            break;
        }
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            soldier_explode(moby);
            moby_remove(moby);
        } else {
            state = *(u8 *)(moby + 0x20);
            switch (state) {                     /* switch 4 */
            case 1:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    if (*(s16 *)(pvars + 0x3A6) != 0) {
                        *(s32 *)(moby + 0x98) = 0;
                        *(u16 *)(moby + 0x34) = (u16) ((*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF);
                        moby_sounds_stop(moby, 1);
                    }
                    moby_anim_blend(moby, 0, 0, 8);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    if (rand_below(250) == 0) {
                        moby_anim_blend(moby, 1, 0, 0);
                    } else {
                        moby_anim_blend(moby, 0, 0, 0);
                    }
                }
                break;
            case 2:                                 /* switch 4 */
                victim = moby_array + (*(s32 *)(pvars + 0x37C) << 8);
                *(s16 *)(pvars + 0x3AE) = 0;
                victim_health = moby_damage_record(victim);
                if ((victim == 0) || (victim_state = *(u8 *)(victim + 0x20), (victim_state == 0xFE)) || (victim_state == 0xFD) || ((victim_health != 0) && (*victim_health <= 0.0f)) || ((*(s16 *)(victim + 0xAA) == 0x1AB8) && (*(u8 *)(victim + 0x95) == 5))) {
                    *(u128_t *)(pvars + 0x340) = ((MobyArrayEntry *)moby_array)[*(s32 *)(pvars + 0x37C)].pos;
                    hold_frames = *(s32 *)(pvars + 0x388) - 1;
                    *(s32 *)(pvars + 0x388) = hold_frames;
                    if (hold_frames == 0) {
                        *(s32 *)(pvars + 0x37C) = -1;
                        moby_set_state(moby, 1, 0);
                        moby_set_triggered(moby, 1);
                        teleport_fade_start(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    }
                }
                break;
            case 3:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                frames_left = *(s32 *)(pvars + 0x388) - 1;
                *(s32 *)(pvars + 0x388) = frames_left;
                if (frames_left == 0) {
                    if (*(s16 *)(pvars + 0x234) == 1) {
                        moby_set_state(moby, 0xC, 2);
                    } else {
                        moby_set_state(moby, 6, 1);
                    }
                    moby_set_triggered(moby, 1);
                    teleport_fade_start(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    *(s16 *)(pvars + 0x3A6) = 0;
                }
                break;
            case 4:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 2, 0, 0x19);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    if (*(s16 *)(pvars + 0x37A) != 0 && *(u16 *)(moby + 0x96) >= 0x191U && (rand_below(8) == 0 || *(u16 *)(moby + 0x96) >= 0x3E9U)) {
                        moby_anim_blend(moby, 1, 0, 0x11);
                        *(u16 *)(moby + 0x96) = 0U;
                    } else {
                        moby_anim_blend(moby, 2, 0, 0x19);
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                *(f32 *)(pvars + 0x1B8) = 2.0f;
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (u16) (*(u16 *)(moby + 0x34) & 0xEFFF);
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 3, 0, 0);
                    *(u128_t *)(pvars + 0x340) = *(u128_t *)(moby + 0x10);
                    *(f32 *)(pvars + 0x34C) = 0.0f;
                    *(s32 *)(moby + 0x48) = 0;
                    *(f32 *)(moby + 0x18) = (f32) (*(f32 *)(moby + 0x18) - 4.0f);
                }
                break;
            case 6:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    *(u16 *)(pvars + 0x394) = 0x3E8U;
                    moby_anim_blend(moby, 1, 0, 8);
                }
                wait_left = *(u16 *)(pvars + 0x394) - 1;
                *(u16 *)(pvars + 0x394) = wait_left;
                if ((wait_left << 0x10) == 0) {
                    if (*(s16 *)(pvars + 0x3AA) != 0) {
                        moby_set_state(moby, 4, 0);
                    } else {
                        moby_set_state(moby, 1, 0);
                    }
                }
                break;
            case 8:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if ((moby_state_entered(moby) != 0) && (*(u8 *)(moby + 0x42) == 2)) {
                    moby_anim_blend(moby, 3, 0, 0);
                    *(f32 *)(moby + 0x48) = 0.75f;
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_set_state(moby, 0xC, 2);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
                break;
            case 9:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    pclass = *(void* *)(moby + 0x24);
                    mode_flags = *(u16 *)(moby + 0x34) & 0xFFBE;
                    *(u16 *)(moby + 0x34) = mode_flags;
                    *(u16 *)(moby + 0x34) = (u16) (mode_flags | (*(u16 *)(pclass + 0x44) & 0x1000));
                    *(s32 *)(moby + 0x98) = (s32) *(s32 *)(pclass + 0x10);
                    *(f32 *)(moby + 0x48) = 1.0f;
                    *(f32 *)(pvars + 0x34C) = 0.0f;
                }
                fall_time = *(f32 *)(pvars + 0x34C) + 0.02f;
                *(f32 *)(pvars + 0x34C) = fall_time;
                *(f32 *)(moby + 0x18) = (f32) ((*(f32 *)(pvars + 0x348) - 4.0f) + (fall_time * fall_time * 18.3f));
                if ((u16) *(u16 *)(moby + 0x96) >= 0x16U) {
                    moby_set_state(moby, 0xA, -1);
                    *(f32 *)(pvars + 0x34C) = 0.0f;
                }
                break;
            case 10:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
                    *(u16 *)(moby + 0x34) = (u16) (*(u16 *)(moby + 0x34) | 0x1000);
                    moby_anim_blend(moby, 4, 0, 8);
                }
                jump_time = *(f32 *)(pvars + 0x34C) + 0.02f;
                *(f32 *)(pvars + 0x34C) = jump_time;
                vec_scale(&v10.x, moby + 0xC0, jump_time * 0.0f);
                vec_add_ba(moby + 0x10, &v10, pvars + 0x340);
                height = *(f32 *)(moby + 0x18) + ((15.0f - (jump_time * 25.0f)) * jump_time);
                *(f32 *)(moby + 0x18) = height;
                floor_height = *(f32 *)(pvars + 0x348);
                if (height <= floor_height) {
                    *(f32 *)(moby + 0x18) = floor_height;
                    moby_set_state(moby, 0xB, -1);
                }
                break;
            case 11:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    *(f32 *)(pvars + 0x1B8) = 1.0f;
                    moby_anim_blend(moby, 5, 0, 0);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_set_state(moby, 0xC, 2);
                }
                break;
            case 12:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (*(s32 *)(pvars + 0x364) != -1) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    soldier_pick_move_state(moby);
                }
                break;
            case 13:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0xD;
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (*(s16 *)(pvars + 0x378) != 0) {
                        ground_path = map_path_table[*(s32 *)(pvars + 0x364)];
                        walker_set_path(moby, ground_path, *ground_path - 1, 0);
                        *(s16 *)(pvars + 0x378) = 0;
                    }
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x364)) != 0) {
                    *(s16 *)(pvars + 0x378) = 1;
                    *(s32 *)(pvars + 0x364) = -1;
                    soldier_pick_move_state(moby);
                }
                break;
            case 16:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0x10;
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (*(s16 *)(pvars + 0x378) != 0) {
                        moby_pos = moby + 0x10;
                        path = map_path_table[*(s32 *)(pvars + 0x360)];
                        first_distance = vec_distance_xy(moby_pos, path + 4);
                        if (vec_distance_xy(moby_pos, path + (*path << 2)) < first_distance) {
                            walker_set_path(moby, path, 0, *path - 1);
                        } else {
                            walker_set_path(moby, path, *path - 1, 0);
                        }
                    }
                    *(s16 *)(pvars + 0x378) = 0;
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x360)) != 0) {
                    moby_set_state(moby, 0xF, -1);
                    *(s16 *)(pvars + 0x378) = 1;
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
                    *(s32 *)(pvars + 0x398) = 0xE;
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (*(s16 *)(pvars + 0x378) != 0) {
                        walk_pos = moby + 0x10;
                        walk_path = map_path_table[*(s32 *)(pvars + 0x360)];
                        walk_first_distance = vec_distance_xy(walk_pos, walk_path + 4);
                        if (vec_distance_xy(walk_pos, walk_path + (*walk_path << 2)) < walk_first_distance) {
                            walker_set_path(moby, walk_path, 0, *walk_path - 1);
                        } else {
                            walker_set_path(moby, walk_path, *walk_path - 1, 0);
                        }
                    }
                    *(s16 *)(pvars + 0x378) = 0;
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (walker_follow_path_by_index(moby, *(s32 *)(pvars + 0x360)) != 0) {
                    if (*(s16 *)(pvars + 0x3AC) != 0) {
                        *(s32 *)(pvars + 0x398) = 0x10;
                    }
                    *(s16 *)(pvars + 0x378) = 1;
                    moby_set_state(moby, 0x14, -1);
                }
                break;
            case 17:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0x11;
                    moby_anim_blend(moby, 0, 0, 0xC);
                }
                *(s16 *)(pvars + 0x3AE) = 0;
                goal = pvars + 0x340;
                if (vec_distance_xy(moby + 0x10, goal) < 1.0f) {
                    moby_set_state(moby, 0x14, -1);
                } else {
                    walker_step_facing_point(moby, goal);
                }
                break;
            case 18:
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0x12;
                    moby_anim_blend(moby, 0, 0, 0xC);
                    if (*(u8 *)(moby + 0x94) != 0x1D) {
                        point_index = 0;
                        *(u128_t *)(pvars + 0x340) = *(u128_t *)(pvars + 0x220);
                        current_point = *(s16 *)(pvars + 0x380);
                        while (route = area_table + *(s32 *)(pvars + 0x36C) * 0x30, point_index < *(s16 *)(route + 0x32)) {
                                if (point_index != current_point) {
                                    point = cuboids + (*(s32 *)(*(u8 **)(area_table + *(s32 *)(pvars + 0x36C) * 0x30 + 0x40) + point_index * 4) << 7);
                                    point_distance = vec_distance_xy(point + 0x30, pvars + 0x220);
                                    if (vec_distance_xy(pvars + 0x340, pvars + 0x220) < point_distance) {
                                        *(u128_t *)(pvars + 0x340) = *(u128_t *)(point + 0x30);
                                        *(s16 *)(pvars + 0x380) = point_index;
                                    }
                                }
                            point_index += 1;
                        }
                    }
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (vec_distance_xy((moby + 0x10), (pvars + 0x340)) < 1.0f) {
                    moby_set_state(moby, 0x14, -1);
                } else {
                    walker_step_facing_point(moby, (pvars + 0x340));
                }
                break;
            case 20:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    *(s16 *)(pvars + 0x396) = 0;
                    moby_anim_blend(moby, 8, 0, 8);
                }
                if ((*(u8 *)(moby + 0x43) == 8) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
                aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                if ((soldier_may_fire(moby, pvars) != 0) && (*(u8 *)(moby + 0x60) & 2)) {
                    soldier_take_fire_turn(moby);
                    if (*(u8 *)(moby + 0x43) == 6) {
                        moby_set_state(moby, 0x16, -1);
                    } else {
                        moby_set_state(moby, 0x17, -1);
                    }
                }
                break;
            case 22:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 8, 0, 8);
                    *(f32 *)(moby + 0x48) = 10.0f;
                }
                aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_set_state(moby, 0x17, -1);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
                break;
            case 26:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(pvars + 0x38C) = (s32) *(s32 *)(pvars + 0x384);
                    moby_anim_blend(moby, 0xA, 0, 0);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_set_state(moby, 0x18, -1);
                }
                break;
            case 23:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    if (soldier_line_of_fire_clear(moby) == 0) {
                        soldier_bot_release_fire_turn(moby);
                        *(s32 *)(pvars + 0x38C) = (s32) *(s32 *)(pvars + 0x384);
                        moby_set_state(moby, 0x18, -1);
                    }
                    if (*(s16 *)(pvars + 0x396) == 0) {
                        soldier_voice_line(moby, 1);
                    }
                    shot_count = *(u16 *)(pvars + 0x396) + 1;
                    *(s16 *)(pvars + 0x396) = shot_count;
                    if ((s16)shot_count >= 4) {
                        moby_anim_blend(moby, 8, 0, 8);
                        *(f32 *)(moby + 0x48) = 2.0f;
                    } else {
                        moby_anim_blend(moby, 9, 0, 0);
                        *(f32 *)(moby + 0x48) = 2.0f;
                    }
                }
                link = D_001A73E8[0];
                links_left = 5;
                while (link != 0) {
                    next = *(u8 **)(link + 0xB8);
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
                if (*(u8 *)(moby + 0x20) != 0x1B) {
                    aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                    if (*(s16 *)(pvars + 0x396) < 4 && soldier_fire_shot(moby) == 0) {
                        *(s16 *)(pvars + 0x396) = 4;
                        moby_set_state(moby, 0x17, -1);
                    } else if (*(u8 *)(moby + 0x60) & 2) {
                        if (*(s16 *)(pvars + 0x396) >= 4) {
                            moby_set_state(moby, 0x1A, -1);
                        } else {
                            moby_set_state(moby, 0x17, -1);
                        }
                    }
                }
                break;
            case 27:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    *(s32 *)(pvars + 0x38C) = (s32) *(s32 *)(pvars + 0x384);
                    *(f32 *)(moby + 0x48) = 1.0f;
                    moby_anim_blend(moby, 0xB, 0, 0);
                    soldier_voice_line(moby, 2);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_set_state(moby, 0x18, -1);
                }
                break;
            case 24:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                soldier_bot_release_fire_turn(moby);
                *(f32 *)(moby + 0x48) = 1.0f;
                moby_set_state(moby, *(s32 *)(pvars + 0x398), -1);
                break;
            case 19:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 0, 0, 0xC);
                    nav_goal_set_moby(moby, *(s32 *)(pvars + 0x230), pvars + 0x240);
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                nav_goal_update(moby, pvars + 0x240, 0, 0);
                walker_step_facing_point(moby, pvars + 0x240);
                if ((vec_distance_xy(moby + 0x10, pvars + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(moby + 0x18) + 1.0f) - *(f32 *)(pvars + 0x228)) <= 1.5f)) {
                    moby_set_state(moby, 0x19, -1);
                }
                break;
            case 25:
                *(s16 *)(pvars + 0x3AE) = 0;
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 7, 0, 8);
                    soldier_voice_line(moby, 1);
                }
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                swing_frame = (f32) (s32) moby_anim_frame_number(moby);
                if (swing_frame >= 13.0f && swing_frame <= 15.0f) {
                    moby_point_position(moby, 3, &v10);
                    vec_sub_ba(&v10, &v10, moby + 0x10);
                    vec_scale(&v10.x, &v10, 0.6f);
                    vec_add_ab(&v10, &v10, moby + 0x10);
                    v10.z += 0.3f;
                    ball_damage_pushed(moby, &v10, (*(u8 *)(pvars + 0x5F) != 0) ? 0x10001 : 1, 0, 1, 0, 1.4f, (f32) *(u8 *)(pvars + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    soldier_voice_line(moby, 2);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_set_state(moby, *(s32 *)(pvars + 0x398), -1);
                }
                break;
            case 30:                                /* switch 4 */
                if (moby_state_entered(moby) != 0) {
                    walker_set_params(moby, 0.0120000001f, 0.0300000012f, 0.00013962634f, 0.100530975f);
                    moby_anim_blend(moby, 0xE, 0, 8);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    moby_anim_blend(moby, 0xF, 0, 0xA7);
                    *(f32 *)(moby + 0x48) = 100.0f;
                    moby_set_state(moby, 0x1F, -1);
                }
                break;
            case 31:                                /* switch 4 */
                if ((moby_state_entered(moby) != 0) && ((u32) (*(u8 *)(moby + 0x42) - 0xE) >= 2U)) {
                    anim = *(u8 *)(moby + 0x43);
                    if (anim != 0xF) {
                        if (anim != 0xE) {
                        moby_anim_blend(moby, 0xF, 0, 8);
                        *(f32 *)(moby + 0x48) = 2.0f;
                        }
                    }
                }
                if ((*(u8 *)(moby + 0x60) & 2) && (*(s16 *)(pvars + 0x234) == 1)) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    moby_set_state(moby, 0x20, -1);
                }
                break;
            case 32:
                if (moby_state_entered(moby) != 0) {
                    moby_anim_blend(moby, 0x10, 0, 8);
                    nav_goal_set_moby(moby, *(s32 *)(pvars + 0x230), pvars + 0x240);
                }
                if (*(s16 *)(pvars + 0x234) == 0) {
                    moby_anim_blend(moby, 0xF, 0, 8);
                    moby_set_state(moby, 0x1F, -1);
                }
                {
                vu0_v4 *a = &v10;
                vu0_v4 *b = &v20;
                *(u128_t *)a = *(u128_t *)(moby + 0x10);
                v10.z += 0.1f;
                vec_scale(&b->x, moby + 0xC0, 1.0f);
                vec_add_ab(b, b, a);
                if (coll_line(a, b, 16, moby, 0) != 0) {
                    if (coll_hit_moby[0] != 0 && *(s16 *)(coll_hit_moby[0] + 0xAA) == 0x1D61) {
                        *(f32 *)(moby + 0x18) += 0.020000001f;
                    }
                }
                }
                target_pos = pvars + 0x220;
                walker_step_facing_point(moby, target_pos);
                if (vec_distance_xy(moby + 0x10, target_pos) <= 2.8f && fabs_asm((*(f32 *)(moby + 0x18) + 1.0f) - *(f32 *)(pvars + 0x228)) <= 1.5f && soldier_path_to_target_clear(moby, 0.2f) != 0) {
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
                    vec_sub_ba(&v20, &v10, moby + 0x10);
                    vec_scale(&v20.x, &v20, 0.7f);
                    vec_add_ab(&v10, &v20, moby + 0x10);
                    ball_damage_pushed(moby, &v10, 1, 0, 1, 0, 0.8f, (f32) *(u8 *)(pvars + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    soldier_voice_line(moby, 2);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1730;
extern s32 soldier_voice_pair_last_frame;
extern s32 soldier_voice_queue_last_frame;
extern s32 soldier_voice_pair_index;
extern s32 soldier_voice_queue_index;
__asm__(".extern D_L19_001E1970, 16");
extern s32 soldier_voice_queue;
extern s32 rand_below(s32);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Initializes a soldier: shuffles its five voice lines, sets its movement, health and reaction
   values, drops it to the ground, spawns its child moby (class 0x1D62) and picks the starting
   state. Returns 0. */
s32 soldier_init(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    s32 lines[5];
    s32 i;
    s32 pick;
    s32 count;
    s32 line;
    u8 *child;

    soldier_voice_pair_index = rand_below(2);
    soldier_voice_queue_index = 0;
    soldier_voice_pair_last_frame = -500;
    soldier_voice_queue_last_frame = -500;
    for (i = 0; i < 3; i++)
        lines[i] = ((s32 *)(pvars + 0x3B4))[i];
    for (i = 0; i < 2; i++)
        lines[i + 3] = ((s32 *)(pvars + 0x3C8))[i];
    count = 0;
    for (i = 5; i > 0; i--) {
        pick = rand_below(i);
        line = lines[pick];
        lines[pick] = lines[i - 1];
        (&soldier_voice_queue)[count++] = line;
    }
    *(s32 *)(pvars + 0x384) = (*(s32 *)(pvars + 0x384) * 5 + 2) / 6;
    *(f32 *)(pvars + 0x1BC) = 2.0f;
    pvars[0x170] = 0x1D;
    pvars[0x1A8] = 3;
    pvars[0x1D7] = 1;
    *(s16 *)(pvars + 0x378) = 1;
    *(f32 *)(pvars + 0x1B8) = 0.3f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x70) = 1.0f;
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 1.75f;
    *(f32 *)(pvars + 0x80) = 1.65806282f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392000005f;
    *(s32 *)(pvars + 0x370) = 1;
    *(s32 *)(pvars + 0xA8) |= 0x10;
    walker_set_params(self, 0.006f, 0.15f, 0.0100530973f, 0.251327425f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    pvars[0x3F] = 0;
    *(f32 *)(self + 0x18) = raycast_down_height_front(self + 0x10, 0, 0, 0.5f);
    *(f32 *)(pvars + 0x40) = 2.0f;
    pvars[0x3E] = 1;
    pvars[0x3F] = 0;
    child = moby_spawn(0x1D62, 0);
    *(u8 **)(pvars + 0x39C) = child;
    *(V4_3B1730 *)(child + 0x10) = *(V4_3B1730 *)(self + 0x10);
    if (*(s32 *)(pvars + 0x37C) != -1) {
        moby_set_state(self, 2, 4);
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(self + 0x98) = 0;
        moby_sounds_stop(self, 1);
    } else if (*(s16 *)(pvars + 0x3A8) != 0) {
        moby_set_state(self, 5, 0);
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(self + 0x98) = 0;
        moby_sounds_stop(self, 1);
    } else if (*(s16 *)(pvars + 0x3AA) != 0) {
        moby_set_state(self, 4, 0);
    } else {
        moby_set_state(self, 1, 0);
    }
    moby_anim_blend(self, 0, 0, 0);
    *(s16 *)(self + 0x7C) = 0x1EFF;
    *(s16 *)(pvars + 0x380) = -1;
    *(s16 *)(pvars + 0x382) = 4;
    *(s32 *)(pvars + 0x398) = 12;
    return 0;
}
/* localdecomp:end func_L19_003B1730 */
