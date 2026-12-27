#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/levels/single/d_l05_001e2700.h"
#include "names/variants/levels/shared/gameplay/soldier_bot_face_point.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "pvars/soldier_bot.h"
#include "pvars/shared_render.h"
#include "structs/enemy.h"

typedef struct {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x1AC];
    /* 0x3EC */ struct Moby *q;
    /* 0x3F0 */ u8 unk_3F0[0x18];
    /* 0x408 */ s16 aim_pitch;
    /* 0x40A */ s16 aim_yaw;
    /* 0x40C */ u8 unk_40C[4];
    /* 0x410 */ SoldierBotJointLayer r;
} SoldierBotTorsoPlaceView;



/* localdecomp:start func_L05_00355DD8 */
extern f32 fast_atan2(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern void walker_frame_move_to(void *, void *);

/* Keeps the bot where it stands while turning it towards the point; with pvars +0x3DA set it
   only holds its position through the walker. */
void soldier_bot_face_point(struct Moby *moby, vu0_v4 *point) {
    vu0_v4 point_copy = *point;
    vu0_v4 offset;
    if (((struct SoldierBotAlertGroupVars2 *)moby->pvar)->unk_3DA == 0) {
        f32 x = point_copy.x;
        f32 y = point_copy.y;
        walker_step_in_place_yaw(moby, fast_atan2(x - moby->position.x, y - moby->position.y));
    } else {
        vec_sub_ab(&offset, &point_copy, &moby->position);
        walker_frame_move_to(moby, &moby->position);
    }
}
/* localdecomp:end func_L05_00355DD8 */

/* localdecomp:start func_L05_00355E58 */
extern f32 soldier_bot_distance_to_point(struct Moby *, GatlingVec4 *);
extern s32 float_within(f32, f32, f32);
/* Returns 1 when the point is under 3 units away and about level with 1 unit above the moby
   (tolerance 1.5): probably melee range. */
s32 soldier_bot_point_in_close_range(struct Moby *moby, GatlingVec4 *point) {
    s32 result = 0;
    GatlingVec4 point_copy;
    point_copy = *point;
    if (soldier_bot_distance_to_point(moby, &point_copy) < 3.0f) {
        result = float_within(moby->position.z + 1.0f, point->f[2], 1.5f) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_00355E58 */

/* localdecomp:start func_L05_00355EE8 */
extern s32 soldier_bot_is_flying(struct Moby *a0);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void soldier_bot_anim_blend();

/* Starts the bot's moving animation: on torso only (sequence 5) when flying, otherwise on legs
   and torso, sequence 5 or 6 by pvars +0x3F4. */
void soldier_bot_start_move_anim(struct Moby *moby) {
    struct SoldierBotVars *pvars = moby->pvar;
    if (soldier_bot_is_flying((u8 *)moby) == 0) {
        if (pvars->legs_and_torso != 0) {
            soldier_bot_anim_blend(moby, 5, 0, 8);
        } else {
            soldier_bot_anim_blend(moby, 6, 0, 8);
        }
    } else {
        moby_anim_blend(pvars->torso, 5, 0, 8);
    }
}
/* localdecomp:end func_L05_00355EE8 */

/* localdecomp:start func_L05_00355F60 */
extern s32 soldier_bot_has_line_of_fire(struct Moby *);
extern s32 soldier_bot_no_ally_in_line_of_fire(struct Moby *);

/* Returns whether the bot may fire: with pvars byte +0x5F set (infected) it needs a line of
   fire; otherwise it needs its group's firing turn (+0xBC zero) and no other Soldier Bot in the
   way. */
s32 soldier_bot_can_fire(struct Moby *moby) {
    s32 result;
    if (((u8 *)moby->pvar)[95] != 0) {
        return soldier_bot_has_line_of_fire(moby);
    }
    result = 0;
    if (moby->class_byte == 0) {
        result = soldier_bot_no_ally_in_line_of_fire(moby) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_00355F60 */

/* localdecomp:start func_L05_00355FB0 */
extern s32 moby_group_total;
extern void *moby_groups[];
extern void alert_group_e81e0(s32, s32);
/* Takes the firing turn for the moby's group: if the moby's byte +0xBC is 0, sets it to 1 on
   every group member and back to 0 on the moby itself. */
void soldier_bot_claim_fire_turn(struct Moby *moby) {
    if (moby->class_byte == 0) {
        s32 group = moby->group;
        if (group < moby_group_total && moby_groups[group] != 0) {
            alert_group_e81e0(group, 1);
            moby->class_byte = 0;
        }
    }
}
/* localdecomp:end func_L05_00355FB0 */

/* localdecomp:start func_L05_00356018 */
/* Gives up the firing turn: if the moby holds it (byte +0xBC is 0), clears that byte on every
   member of its group. */
void soldier_bot_release_fire_turn(struct Moby *moby) {
    if (moby->class_byte == 0) {
        u8 group = moby->group;
        if (group < moby_group_total && ((s32 *)&moby_groups)[group] != 0) {
            alert_group_e81e0(group, 0);
        }
    }
}
/* localdecomp:end func_L05_00356018 */

/* localdecomp:start func_L05_00356070 */
extern f32 frame_load;
extern f32 D_L05_001DF6D0;

/* Returns 1 when both floats D_L05_001DF6D0 and `frame_load` are below the limit. */
s32 frame_load_below(f32 limit) {
    s32 result;

    result = 0;
    if ((D_L05_001DF6D0 < limit) && (frame_load < limit)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_00356070 */

/* localdecomp:start func_L05_003560A8 */
__asm__(".extern D_L05_001DD600, 8");
extern u8 D_L05_001DD600[8];
/* When a1 is 2, stores 12 through a2 and returns the data at D_L05_001DD600; otherwise returns
   0. */
u8 *func_L05_003560A8(s32 a0, s32 a1, s32 *a2) {
    if (a1 == 2) {
        *a2 = 12;
        return D_L05_001DD600;
    }
    return 0;
}
/* localdecomp:end func_L05_003560A8 */

/* localdecomp:start func_L05_003560C8 */

extern s32 soldier_bot_is_flying(struct Moby *);
extern s32 soldier_bot_point_in_close_range(struct Moby *, GatlingVec4 *);
extern s32 soldier_bot_can_fire(struct Moby *);
extern void soldier_bot_claim_fire_turn(struct Moby *);
extern void soldier_bot_release_fire_turn(struct Moby *);
extern void soldier_bot_start_move_anim(struct Moby *);
extern s32 soldier_bot_update_common(u8 *);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void soldier_bot_destroy(struct Moby *, s32);
extern void moby_remove(u8 *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 rand_int(s32, s32);
extern s32 timer_tick_short_003560C8(void *);
extern s32 timer_tick_003560C8(void *);
extern s32 walker_frame_move_to_003560C8(void *, void *);
extern s32 soldier_bot_face_point_003560C8(u8 *, vu0_v4 *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(struct Moby *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern s32 moby_state_entered(struct Moby *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern void walker_set_path(struct Moby *, struct MapPathTable *, s32, s32);
extern s32 map_path_start_by_index(struct Moby *, s32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern s32 walker_turn_towards_point(struct Moby *, void *);
extern void walker_turn_towards_direction(struct Moby *, void *);
extern s32 rand_below(s32);
extern struct DamageRecord *moby_damage_record(struct Moby *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step(struct Moby *, f32, f32, f32);
extern f32 moby_anim_frame_number(struct Moby *);
extern void walker_step_in_place(struct Moby *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern s32 walker_step_facing_point(struct Moby *, void *);
extern void walker_step(struct Moby *, void *, f32);
extern f32 angle_between(f32, f32);
extern void walker_turn_towards(struct Moby *, f32);
extern f32 rand_range(f32, f32);
extern void nav_goal_set_moby(struct Moby *, struct Moby *, u8 *);
extern void nav_goal_update(struct Moby *, u8 *, s32, s32);
extern void walker_step_weaving(struct Moby *, u8 *, f32);
extern s32 soldier_bot_target_ahead();
extern s32 soldier_bot_path_clear_high(struct Moby *);
extern s32 soldier_bot_path_clear_low(struct Moby *);
extern s32 soldier_bot_is_in_flight_anim(void *);
extern void nav_goal_set_point(struct Moby *, GatlingVec4 *, u8 *);
extern f32 dist2_xy(void *, void *);
extern void soldier_bot_pick_move_mode();
extern f32 soldier_bot_point_distance(struct Moby *, GatlingVec4 *, GatlingVec4 *);
extern void soldier_bot_fire(struct Moby *);
extern s32 moby_is_point_in_front();
extern s32 soldier_bot_is_in_landing_anim(void *);
extern s32 camera_scripted_cond(struct Moby *);
extern f32 soldier_bot_distance_to_moby(struct Moby *, struct Moby *);
extern void moby_point_position(s32, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void ball_damage_pushed(struct Moby *, f32, GatlingVec4 *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_torso_place();
extern void soldier_bot_frame_end(struct Moby *);

extern s32 game_mode_current;
extern s32 level_current;
extern s32 D_L05_001DBBE0;
extern s32 frame_counter;
extern u8 *moby_array;
extern struct MapPathTable *map_path_table[];
extern u8 *areas;
extern Cuboid *cuboids;


typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 *unk_40;
} SoldierBotFacePointAreas;


/* Per-frame update of the Soldier Bot: its legs (this moby) and torso (pvars +0x3EC). Handles
   hiding and damage, alerting and shooting, the state machine that walks or flies it along paths
   and cuboids, then places the torso. */
void soldier_bot_update(struct Moby *moby) {
    struct SoldierBotVars *pvars;
    s32 anim_done;
    GatlingVec4 sp10;
    GatlingVec4 sp20;
    GatlingVec4 sp30;
    GatlingVec4 sp40;
    GatlingVec4 sp50;
    GatlingVec4 sp60;

    pvars = moby->pvar;
    if ((pvars->waiting != 0) && ((*(u8 *)&moby->mode_flags ^ 1) & 1)) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if ((pvars != 0) && (pvars->torso != 0)) {
            pvars->torso->mode_flags |= 0x41;
            pvars->torso->mode_flags &= 0xEFFF;
            pvars->torso->collision = 0;
            moby_sounds_stop(pvars->torso, 1);
            pvars->torso->mode_flags |= 4;
            pvars->torso->mode_flags |= 2;
        }
    }
    if (soldier_bot_update_common((u8 *)moby) != 0) {
        return;
    }
    if (game_mode_current == 2) {
        if ((*(u8 *)&moby->mode_flags ^ 1) & 1) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->torso->mode_flags |= 0x41;
            pvars->torso->mode_flags &= 0xEFFF;
            pvars->torso->collision = 0;
            moby_sounds_stop(pvars->torso, 1);
            pvars->cutscene_hidden = 1;
        }
        return;
    }
    if (pvars->cutscene_hidden != 0) {
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        pvars->torso->mode_flags &= 0xFFBE;
        pvars->torso->mode_flags |= pvars->torso->pclass->mode_flags & 0x1000;
        pvars->torso->collision = pvars->torso->pclass->collision;
        pvars->cutscene_hidden = 0;
    }
    if (pvars->delayed != 0) {
        moby->mode_flags |= 0x100;
    }
    if (pvars->damage.health <= 0.0f) {
        moby_play_sound(5, 0, moby);
        soldier_bot_destroy((u8 *)moby, 0);
        moby_remove((u8 *)moby);
        return;
    }
    if ((*(u8 *)&moby->mode_flags ^ 1) & 1) {
        D_L05_001DBBE0 |= 1;
        if (moby->collision == 0) {
            moby->collision = moby->pclass->collision;
            moby->mode_flags |= 0x1000;
        }
    }
    /* Sub-state: the alert and shooting posture, run alongside the state below. */
    switch (moby->behavior) {
    case 0:
        if ((moby_substate_entered(moby) != 0) && (pvars->alert_delay == 0)) {
            if (!((pvars->waiting != 0) && (pvars->appear_timer < 0))) {
                pvars->alert_delay = (rand_int(0, 0x1E) * 5 + 2) / 6;
            }
            if (level_current != 0x11) {
                pvars->appear_timer = 0;
            }
        }
        if ((pvars->target_seen == 1) && (timer_tick_short_003560C8((u8 *)&pvars->alert_delay) != 0)) {
            if (pvars->waiting != 0) {
                if (pvars->appear_timer >= 0) {
                    moby->behavior = 1;
                    break;
                }
                moby->mode_flags &= 0xFFBE;
                moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
                moby->collision = moby->pclass->collision;
                pvars->torso->mode_flags &= 0xFFBE;
                pvars->torso->mode_flags |= pvars->torso->pclass->mode_flags & 0x1000;
                pvars->torso->collision = pvars->torso->pclass->collision;
                pvars->waiting = 0;
            }
            pvars->torso->mode_flags &= 0xFFFD;
            pvars->torso->mode_flags &= 0xFFFB;
            moby_set_state(moby, 0xA, 2);
        }
        break;
    case 1:
        if (pvars->waiting != 0) {
            if (timer_tick_003560C8((u8 *)&pvars->appear_timer) != 0) {
                teleport_fade_start(moby, (u8 *)&moby->position, (u8 *)&moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->torso, (u8 *)&pvars->torso->position, (u8 *)&pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->waiting = 0;
                moby_set_state(moby, 0xA, 2);
            }
        } else if (pvars->target_seen == 1) {
            moby_set_state(moby, 0xA, 2);
        } else if (timer_tick_003560C8((u8 *)&pvars->lose_timer) != 0) {
            moby_set_state(moby, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars->torso->mode_flags &= 0xFFFD;
            pvars->torso->mode_flags &= 0xFFFB;
            pvars->torso->mode_flags &= 0xFFFE;
            pvars->torso->mode_flags &= 0xFFBF;
            moby->mode_flags &= 0xFFBA;
        } else if ((pvars->target_seen != 1) && (pvars->move_mode != 2)) {
            moby_set_state(moby, 1, 1);
            soldier_bot_anim_blend(moby, 8, 0, 8);
            pvars->lose_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            soldier_bot_release_fire_turn((u8 *)moby);
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0) {
            soldier_bot_release_fire_turn((u8 *)moby);
            if ((moby->prev_seq == 0x10) || (moby->cur_seq == 0x10)) {
                moby->anim_speed = 2.0f;
                pvars->torso->anim_speed = 2.0f;
            }
            moby_play_sound(7, 0, moby);
        }
        {
            s32 r = enemy_knockback_update(moby, (u8 *)&pvars->reaction);
            if (pvars->damage.health <= 0.0f) {
                soldier_bot_destroy((u8 *)moby, 0);
                moby_play_sound(5, 0, moby);
                moby_remove((u8 *)moby);
                return;
            }
            if (r & 2) {
                moby->anim_speed = 1.0f;
                pvars->torso->anim_speed = 1.0f;
                moby_set_state(moby, 0xA, 2);
                if ((soldier_bot_is_flying((u8 *)moby) == 0) && (soldier_bot_point_in_close_range((u8 *)moby, (GatlingVec4 *)((u8 *)&pvars->aim_point)) != 0)) {
                    moby_set_state(moby, 0x10, -1);
                    soldier_bot_anim_blend(moby, 0xF, 3, 2);
                }
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    /* Main state. */
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            u8 a;
            u8 b;
            pvars->torso->state = 4;
            walker_set_params(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
            a = 0;
            b = 0;
            if ((pvars->patrol_path != -1) && (moby->behavior == 0)) {
                struct MapPathTable *p;
                f32 d;
                u8 c;
                if (pvars->flying != 0) {
                    a = 0x13;
                    b = 2;
                    pvars->walker.flags |= 0x414;
                } else {
                    a = 4;
                    b = 4;
                }
                p = map_path_table[pvars->patrol_path];
                sp10.q = *(vu0_q *)&p->pts;
                d = soldier_bot_distance_to_point((u8 *)moby, &sp10);
                sp20.q = ((vu0_q *)p)[p->count];
                {
                    s32 t = soldier_bot_distance_to_point((u8 *)moby, &sp20) < d;
                    c = t;
                }
                if (c) {
                    walker_set_path(moby, p, 0, p->count - 1);
                } else {
                    walker_set_path(moby, p, p->count - 1, 0);
                }
            } else {
                if (moby->behavior != 0) {
                    a = 2;
                    b = 2;
                }
                if (pvars->flying != 0) {
                    b = 2;
                }
                if (moby->prev_seq == 9) {
                    b = 8;
                    a = 8;
                } else if (moby->prev_seq == 0xD) {
                    b = 0xC;
                    a = 0xC;
                } else if (pvars->torso->prev_seq == 9) {
                    a = 8;
                    b = 8;
                } else if (((pvars->torso->prev_seq == 8) || (pvars->torso->prev_seq == 0xC)) && (moby->prev_seq != 0xFF)) {
                    b = pvars->torso->prev_seq;
                    a = moby->prev_seq;
                }
                if (pvars->flying != 0) {
                    pvars->walker.flags |= 0x414;
                    a = 0x13;
                }
            }
            if ((b == 8) || (b == 0xC)) {
                pvars->torso->state = 0;
            }
            if (moby->cur_seq != a) {
                moby_anim_blend(moby, a, 0, 8);
            }
            if (pvars->torso->cur_seq != b) {
                moby_anim_blend(pvars->torso, b, 0, 8);
            }
        }
        if ((pvars->patrol_path != -1) && (moby->behavior == 0)) {
            s32 r;
            if (pvars->delayed != 0) {
                r = map_path_start_by_index(moby, pvars->patrol_path);
            } else {
                r = walker_follow_path_by_index(moby, pvars->patrol_path);
            }
            if (r != 0) {
                moby_set_state(moby, 1, -1);
            } else if (soldier_bot_is_flying((u8 *)moby) != 0) {
                walker_turn_towards_point(moby, &((vu0_q *)&map_path_table[pvars->patrol_path]->pts)[pvars->walker.path_point]);
            }
        } else if (rand_below(0xFA) == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            pvars->torso->state = 4;
            if (soldier_bot_is_flying((u8 *)moby) != 0) {
                moby_anim_blend(pvars->torso, 3, 0, 0xC);
            } else if (moby->behavior == 0) {
                soldier_bot_anim_blend(moby, 1, 0, 8);
            } else {
                soldier_bot_anim_blend(moby, 3, 0, 8);
            }
        }
        if (pvars->torso->anim_flags & 2) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 3:
        if ((pvars->waiting != 0) && ((*(u8 *)&moby->mode_flags ^ 1) & 1)) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->torso->mode_flags |= 0x41;
            pvars->torso->mode_flags &= 0xEFFF;
            pvars->torso->collision = 0;
            moby_sounds_stop(pvars->torso, 1);
            pvars->torso->mode_flags |= 2;
            pvars->torso->mode_flags |= 4;
        }
        pvars->torso->state = 0x10;
        if (frame_counter >= 3) {
            struct Moby *t = (struct Moby *)(moby_array + pvars->wait_moby * 0x100);
            struct DamageRecord *hp = moby_damage_record(t);
            if ((t == 0) || (t->state == 0xFE) || (t->state == 0xFD) || ((hp != 0) && (hp->health <= 0.0f))) {
                *(vu0_q *)&pvars->goal = *(vu0_q *)&((struct Moby *)(moby_array + pvars->wait_moby * 0x100))->position;
                if (timer_tick_003560C8((u8 *)&pvars->appear_timer) != 0) {
                    pvars->waiting = 0;
                    pvars->wait_moby = -1;
                    moby_set_state(moby, 1, 0);
                    teleport_fade_start(moby, (u8 *)&moby->position, (u8 *)&moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    teleport_fade_start(pvars->torso, (u8 *)&pvars->torso->position, (u8 *)&pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    pvars->torso->mode_flags |= 2;
                    pvars->torso->mode_flags |= 4;
                }
            }
        }
        break;
    case 4:
        pvars->torso->state = 0x10;
        if ((frame_counter >= 3) && (moby_group_count(pvars->wait_group, -1, 1) == 0)) {
            if (timer_tick_003560C8((u8 *)&pvars->appear_timer) != 0) {
                pvars->waiting = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, (u8 *)&moby->position, (u8 *)&moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->torso, (u8 *)&pvars->torso->position, (u8 *)&pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->torso->mode_flags |= 2;
                pvars->torso->mode_flags |= 4;
            }
        }
        break;
    case 5:
        pvars->torso->state = 0x10;
        if (moby_state_entered(moby) != 0) {
            pvars->step = 0;
        }
        if (frame_counter >= 3) {
            if (pvars->step == 0) {
                if (pvars->group_left > 0) {
                    pvars->step = 1;
                    if (moby->group != 0xFF) {
                        s16 *q = ((s16 **)moby_groups)[moby->group];
                        while ((moby->group != 0xFF) && (moby->group <= moby_group_total) && (q != 0)
                               && ((q[-1] >= 0) || (q == ((s16 **)moby_groups)[moby->group]))) {
                            struct Moby *e = (struct Moby *)(moby_array + ((*q & 0x7FFF) << 8));
                            if (e == 0) {
                                break;
                            }
                            if ((e->oclass == 0x1625) && (e->pvar != 0)) {
                                ((struct SoldierBotVars *)e->pvar)->group_left--;
                            }
                            q++;
                        }
                    }
                }
                if (pvars->step == 0) {
                    break;
                }
            }
            if (timer_tick_003560C8((u8 *)&pvars->appear_timer) != 0) {
                pvars->waiting = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, (u8 *)&moby->position, (u8 *)&moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->torso, (u8 *)&pvars->torso->position, (u8 *)&pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->torso->mode_flags |= 2;
                pvars->torso->mode_flags |= 4;
            }
        }
        break;
    case 7:
        pvars->torso->state = 0x10;
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->reaction.light_hit_share = 2.0f;
            pvars->reaction.heavy_hit_share = 2.0f;
        }
        if (pvars->grow < 1.0f) {
            pvars->grow += 0.018000001f;
            if (pvars->grow > 1.0f) {
                pvars->grow = 1.0f;
            }
            moby->scale = moby->pclass->scale * pvars->grow;
            pvars->torso->scale = pvars->torso->pclass->scale * pvars->grow;
        }
        if (pvars->deployer != 0) {
            pvars->deployer->collision = 0;
        }
        if ((walker_jump_step(moby, 1.0f, 5.0f, 11.0f) != 0) || (moby_anim_frame_number(moby) > 20.0f)) {
            moby->anim_speed = 1.0f;
            pvars->torso->anim_speed = 1.0f;
            walker_step_in_place(moby);
            pvars->reaction.heavy_hit_share = 0.5f;
            pvars->reaction.light_hit_share = 0.2f;
            if (pvars->unk_3BA != 0) {
                moby_set_state(moby, 9, 5);
                soldier_bot_anim_blend(moby, 4, 0, 8);
            } else {
                moby_set_state(moby, 1, 0);
                soldier_bot_anim_blend(moby, 0, 0, 8);
            }
        } else if (pvars->torso != 0) {
            pvars->torso->anim_speed = moby->anim_speed;
        }
        if (pvars->deployer != 0) {
            pvars->deployer->collision = pvars->deployer->pclass->collision;
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
        }
        if (vec_distance_xy((u8 *)&moby->position, (u8 *)&pvars->start_point) > 0.5f) {
            walker_step_facing_point(moby, (u8 *)&pvars->start_point);
        } else {
            walker_step(moby, (u8 *)&pvars->start_point, pvars->start_yaw);
        }
        if (pvars->target_seen == 1) {
            moby_set_state(moby, 0xA, 2);
        } else if (vec_distance_xy((u8 *)&moby->position, (u8 *)&pvars->start_point) <= pvars->walker.stop_distance) {
            if (pvars->walker.turn_limit < fabs_asm(angle_between(moby->rotation.z, pvars->start_yaw))) {
                walker_turn_towards(moby, pvars->start_yaw);
            } else {
                walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
                moby_set_state(moby, 1, 0);
                soldier_bot_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            f32 a;
            moby->pending_flags &= 0xFE;
            if (pvars->legs_and_torso != 0) {
                walker_set_params(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
            } else if (soldier_bot_is_flying((u8 *)moby) != 0) {
                walker_set_params(moby, 0.012f, 0.15f, 0.0069813174f, 0.17453294f);
            } else {
                walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
            }
            pvars->step = 0;
            a = rand_range(5.0f, 10.0f) * 0.017453292f;
            if (rand_below(2) != 0) {
                a = -a;
            }
            pvars->weave_yaw = a;
        }
        /* Movement mode chosen by `soldier_bot_pick_move_mode`. */
        switch (*(u32 *)&pvars->move_mode) {
        case 0:
            {
                if (moby_state_entered(moby) != 0) {
                    pvars->torso->state = 4;
                    soldier_bot_start_move_anim((struct Moby *)moby);
                    nav_goal_set_moby(moby, pvars->target, (u8 *)&pvars->nav_goal.waypoint.x);
                }
                if (pvars->target != pvars->nav_goal.goal_moby) {
                    nav_goal_set_moby(moby, pvars->target, (u8 *)&pvars->nav_goal.waypoint.x);
                }
                nav_goal_update(moby, (u8 *)&pvars->nav_goal.waypoint.x, 0, 0);
                walker_step_weaving(moby, (u8 *)&pvars->nav_goal.waypoint.x, pvars->weave_yaw);
                if ((soldier_bot_target_ahead(moby) != 0) && (moby->state_time >= 0x33)
                    && ((moby->state_time >= 0x65) || (rand_below(0x32) == 0)) && (soldier_bot_path_clear_high(moby) != 0)) {
                    if (soldier_bot_no_ally_in_line_of_fire((u8 *)moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    }
                }
            }
            break;
        case 1:
            if (moby_state_entered(moby) != 0) {
                s16 s;
                pvars->torso->state = 4;
                s = pvars->legs_and_torso;
                pvars->legs_and_torso = 0;
                walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
                soldier_bot_start_move_anim((struct Moby *)moby);
                pvars->legs_and_torso = s;
                if (pvars->delayed == 0) {
                    nav_goal_set_moby(moby, pvars->target, (u8 *)&pvars->nav_goal.waypoint.x);
                }
            }
            if (pvars->delayed != 0) {
                walker_frame_move_to(moby, (u8 *)&pvars->target->position);
            } else {
                u8 *r = (u8 *)&pvars->nav_goal.waypoint.x;
                if (pvars->target != pvars->nav_goal.goal_moby) {
                    nav_goal_set_moby(moby, pvars->target, r);
                }
                nav_goal_update(moby, r, 0, 0);
                walker_step_weaving(moby, r, pvars->weave_yaw);
            }
            break;
        case 4:
            sp10.q = *(vu0_q *)&pvars->goal;
            if (soldier_bot_distance_to_point((u8 *)moby, &sp10) < 0.75f) {
                pvars->torso->state = 1;
                if ((soldier_bot_is_flying((u8 *)moby) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    moby_set_state(moby, 0xB, -1);
                }
                if (soldier_bot_is_flying((u8 *)moby) == 0) {
                    *(s32 *)&moby->anim_speed = 0;
                }
                *(s32 *)&pvars->torso->anim_speed = 0;
                pvars->shots = 0;
            } else {
                s32 r;
                if (moby_state_entered(moby) != 0) {
                    pvars->torso->state = 4;
                    soldier_bot_start_move_anim((struct Moby *)moby);
                    if (pvars->delayed == 0) {
                        sp20.q = *(vu0_q *)&pvars->goal;
                        nav_goal_set_point(moby, &sp20, (u8 *)&pvars->nav_goal.waypoint.x);
                    }
                }
                if (pvars->delayed != 0) {
                    r = walker_frame_move_to_003560C8(moby, (u8 *)&pvars->goal);
                } else {
                    nav_goal_update(moby, (u8 *)&pvars->nav_goal.waypoint.x, 0, 0);
                    r = walker_step_facing_point(moby, (u8 *)&pvars->nav_goal.waypoint.x);
                    if (soldier_bot_is_flying((u8 *)moby) != 0) {
                        if (pvars->step != 0) {
                            walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
                        } else if (dist2_xy((u8 *)&moby->position, (u8 *)&pvars->goal) < 25.0f) {
                            vec_sub_ab(&sp20, (u8 *)&pvars->aim_point, (u8 *)&pvars->goal);
                            walker_turn_towards_direction(moby, &sp20);
                        } else {
                            walker_turn_towards_point(moby, (u8 *)&pvars->goal);
                        }
                    }
                }
                if (r & 3) {
                    pvars->walker.blocked_frames++;
                }
                if (pvars->walker.blocked_frames > 0x32) {
                    *(vu0_q *)&pvars->goal = *(vu0_q *)&moby->position;
                }
            }
            break;
        case 3:
            {
                s32 r;
                if (moby_state_entered(moby) != 0) {
                    struct MapPathTable *p;
                    pvars->torso->state = 4;
                    soldier_bot_start_move_anim((struct Moby *)moby);
                    p = map_path_table[pvars->attack_path];
                    if (pvars->mode_done != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = *(vu0_q *)&p->pts;
                        d = soldier_bot_distance_to_point((u8 *)moby, &sp10);
                        sp20.q = ((vu0_q *)p)[p->count];
                        {
                            s32 t = soldier_bot_distance_to_point((u8 *)moby, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(moby, map_path_table[pvars->attack_path], 0, p->count - 1);
                        } else {
                            walker_set_path(moby, map_path_table[pvars->attack_path], p->count - 1, 0);
                        }
                        pvars->mode_done = 0;
                    }
                }
                if (pvars->delayed != 0) {
                    r = map_path_start_by_index(moby, pvars->attack_path);
                } else {
                    r = walker_follow_path_by_index(moby, pvars->attack_path);
                }
                if (soldier_bot_is_flying((u8 *)moby) != 0) {
                    struct SoldierBotRecord3 *pf = (struct SoldierBotRecord3 *)((u8 *)&pvars->walker.radius);
                    if (pvars->step != 0) {
                        walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
                    } else if (dist2_xy((u8 *)&moby->position, &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8]) < 25.0f) {
                        if (pf->unk_C8 > pf->unk_CA) {
                            vec_sub_ab(&sp10, &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8 - 1], &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8]);
                        } else if (pf->unk_CA > pf->unk_C8) {
                            vec_sub_ab(&sp10, &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8 + 1], &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8]);
                        } else {
                            vec_sub_ab(&sp10, (u8 *)&pvars->aim_point, &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8]);
                        }
                        walker_turn_towards_direction(moby, &sp10);
                    } else {
                        walker_turn_towards_point(moby, &((vu0_q *)&map_path_table[pvars->attack_path]->pts)[pf->unk_C8]);
                    }
                }
                if (r != 0) {
                    pvars->shots = 0;
                    pvars->mode_done = 1;
                    if (soldier_bot_path_clear_high(moby) != 0) {
                        if ((soldier_bot_is_flying((u8 *)moby) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
                            moby_set_state(moby, 0xD, -1);
                        } else {
                            moby_set_state(moby, 0xB, -1);
                        }
                    } else {
                        moby_set_state(moby, 0xA, -1);
                    }
                }
            }
            break;
        case 2:
            {
                s32 r;
                if (moby_state_entered(moby) != 0) {
                    struct MapPathTable *p;
                    pvars->torso->state = 4;
                    if ((pvars->unk_3F8 != 0) && (soldier_bot_is_flying((u8 *)moby) == 0) && (pvars->flying == 0)) {
                        moby_set_state(moby, 0x11, -1);
                    } else {
                        soldier_bot_start_move_anim((struct Moby *)moby);
                    }
                    p = map_path_table[pvars->enter_path];
                    if (soldier_bot_is_flying((u8 *)moby) != 0) {
                        walker_set_params(moby, 0.012f, pvars->enter_speed * 0.020000001f, 0.0069813174f, 0.17453294f);
                    }
                    if (pvars->mode_done != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = *(vu0_q *)&p->pts;
                        d = soldier_bot_distance_to_point((u8 *)moby, &sp10);
                        sp20.q = ((vu0_q *)p)[p->count];
                        {
                            s32 t = soldier_bot_distance_to_point((u8 *)moby, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(moby, map_path_table[pvars->enter_path], 0, p->count - 1);
                        } else {
                            walker_set_path(moby, map_path_table[pvars->enter_path], p->count - 1, 0);
                        }
                        pvars->mode_done = 0;
                    }
                }
                if (pvars->delayed != 0) {
                    r = map_path_start_by_index(moby, pvars->enter_path);
                } else {
                    r = walker_follow_path_by_index(moby, pvars->enter_path);
                }
                if (soldier_bot_is_flying((u8 *)moby) != 0) {
                    struct SoldierBotRecord3 *pf = (struct SoldierBotRecord3 *)((u8 *)&pvars->walker.radius);
                    if (pvars->step != 0) {
                        walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
                    } else if (dist2_xy((u8 *)&moby->position, &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8]) < 25.0f) {
                        if (pf->unk_C8 > pf->unk_CA) {
                            vec_sub_ab(&sp10, &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8 - 1], &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8]);
                        } else if (pf->unk_CA > pf->unk_C8) {
                            vec_sub_ab(&sp10, &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8 + 1], &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8]);
                        } else {
                            vec_sub_ab(&sp10, (u8 *)&pvars->aim_point, &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8]);
                        }
                        walker_turn_towards_direction(moby, &sp10);
                    } else {
                        walker_turn_towards_point(moby, &((vu0_q *)&map_path_table[pvars->enter_path]->pts)[pf->unk_C8]);
                    }
                }
                if (r != 0) {
                    pvars->mode_done = 1;
                    pvars->enter_path = -1;
                    if (pvars->unk_40C != 0) {
                        pvars->legs_and_torso = 0;
                    }
                    soldier_bot_pick_move_mode(moby);
                    moby_set_state(moby, 0xA, 2);
                    if ((pvars->unk_3F8 != 0) && (pvars->flying == 0)) {
                        moby_set_state(moby, 0x12, -1);
                    }
                }
            }
            break;
        case 5:
            if (moby_state_entered(moby) != 0) {
                pvars->torso->state = 4;
                soldier_bot_start_move_anim((struct Moby *)moby);
                if (pvars->area != -1) {
                    if ((((Zones *)areas)->a[pvars->area].n != 0) && (pvars->mode_done != 0)) {
                        s32 k;
                        pvars->mode_done = 0;
                        *(vu0_q *)&((struct SoldierBotVars *)(u8 *)pvars)->goal = *(vu0_q *)&((Cuboid *)((u8 *)cuboids + (*((SoldierBotFacePointAreas *)(areas + pvars->area * 0x30))->unk_40 << 7)))->position;
                        for (k = 0; k < ((Zones *)areas)->a[pvars->area].n; k++) {
                            Cuboid *s = &cuboids[(((SoldierBotFacePointAreas *)(areas + pvars->area * 0x30))->unk_40)[k]];
                            f32 d;
                            u8 c;
                            sp10.q = *(vu0_q *)&s->position;
                            sp20.q = *(vu0_q *)&pvars->aim_point;
                            d = soldier_bot_point_distance(moby, &sp10, &sp20);
                            sp30.q = *(vu0_q *)&pvars->goal;
                            sp40.q = *(vu0_q *)&((struct SoldierBotVars *)(u8 *)pvars)->aim_point;
                            {
                                s32 r = (soldier_bot_point_distance(moby, &sp30, &sp40) < d)
                                    || (sp50.q = *(vu0_q *)&pvars->goal, soldier_bot_distance_to_point((u8 *)moby, &sp50) < 2.0f);
                                c = r;
                            }
                            if (c) {
                                sp60.q = *(vu0_q *)&s->position;
                                if (soldier_bot_distance_to_point((u8 *)moby, &sp60) > 2.0f) {
                                    *(vu0_q *)&pvars->goal = *(vu0_q *)&s->position;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_is_flying((u8 *)moby) != 0) {
                if (vec_distance((u8 *)&moby->position, (u8 *)&pvars->goal) < 1.0f) {
                    pvars->shots = 0;
                    pvars->mode_done = 1;
                    if (soldier_bot_path_clear_high(moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    } else {
                        moby_set_state(moby, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(moby, (u8 *)&pvars->goal);
                    if (soldier_bot_is_flying((u8 *)moby) != 0) {
                        if (pvars->step != 0) {
                            walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
                        } else if (dist2_xy((u8 *)&moby->position, (u8 *)&pvars->goal) < 25.0f) {
                            vec_sub_ab(&sp10, (u8 *)&pvars->aim_point, (u8 *)&pvars->goal);
                            walker_turn_towards_direction(moby, &sp10);
                        } else {
                            walker_turn_towards_point(moby, (u8 *)&pvars->goal);
                        }
                    }
                }
            } else if (vec_distance_xy((u8 *)&moby->position, (u8 *)&pvars->goal) < 1.0f) {
                pvars->shots = 0;
                pvars->mode_done = 1;
                if (soldier_bot_path_clear_high(moby) != 0) {
                    if (soldier_bot_path_clear_low(moby) == 0) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0xB, -1);
                    }
                } else {
                    moby_set_state(moby, 0xA, -1);
                }
            } else if (pvars->delayed != 0) {
                walker_frame_move_to(moby, (u8 *)&pvars->goal);
            } else {
                walker_step_facing_point(moby, (u8 *)&pvars->goal);
            }
            break;
        }
        if (pvars->fires_on_the_move != 0) {
            if ((pvars->torso->anim_flags & 2) && (pvars->step == 0) && (soldier_bot_target_ahead(moby) != 0)) {
                if ((soldier_bot_can_fire((u8 *)moby) != 0) && (soldier_bot_path_clear_high(moby) != 0)) {
                    pvars->torso->state = 3;
                    soldier_bot_claim_fire_turn((u8 *)moby);
                    moby_anim_blend(pvars->torso, 7, 0, 4);
                    pvars->torso->anim_speed = 2.0f;
                    pvars->step = 1;
                    pvars->shots = 0;
                }
            } else if ((pvars->step == 1) && (pvars->torso->anim_flags & 2)) {
                {
                    pvars->torso->state = 3;
                    moby_anim_blend(pvars->torso, 8, 0, 0);
                    pvars->torso->anim_speed = 2.0f;
                    pvars->step = 2;
                    soldier_bot_fire((u8 *)moby);
                }
            } else if ((pvars->step == 2) && (pvars->torso->anim_flags & 2)) {
                {
                    pvars->torso->state = 3;
                    pvars->shots++;
                    if (pvars->shots >= 3) {
                        pvars->torso->state = 4;
                        pvars->shots = 0;
                        if (soldier_bot_is_flying((u8 *)moby) != 0) {
                            moby_anim_blend(pvars->torso, 2, 0, 0xC);
                        } else if (pvars->legs_and_torso != 0) {
                            moby_anim_blend(pvars->torso, 5, 0, 0xC);
                        } else {
                            moby_anim_blend(pvars->torso, 6, 0, 0xC);
                        }
                        pvars->torso->anim_speed = 1.0f;
                        pvars->step = 3;
                    } else {
                        soldier_bot_fire((u8 *)moby);
                    }
                }
            } else if ((pvars->step == 3) && (pvars->torso->anim_flags & 2)) {
                {
                    pvars->step = 0;
                    soldier_bot_release_fire_turn((u8 *)moby);
                }
            }
        }
        if ((soldier_bot_is_flying((u8 *)moby) == 0) && (soldier_bot_point_in_close_range((u8 *)moby, (GatlingVec4 *)((u8 *)&pvars->aim_point)) != 0)) {
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_is_flying((u8 *)moby) != 0) {
                moby_anim_blend(pvars->torso, 8, 0, 0x11);
            } else if ((pvars->torso->prev_seq != 8) && (pvars->torso->prev_seq != 0xC)
                       && (moby_is_point_in_front(moby, (u8 *)&pvars->aim_point) == 0)) {
                if (soldier_bot_is_in_flight_anim(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xE, 0, 8);
                } else if (soldier_bot_path_clear_low(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xB, 0, 8);
                } else {
                    moby_set_state(moby, 0xD, -1);
                    break;
                }
            } else {
                if (((soldier_bot_distance_to_moby(moby, pvars->target) < 8.0f) || (rand_below(2) != 0)) && (soldier_bot_path_clear_low(moby) != 0)) {
                    if (soldier_bot_is_in_flight_anim(moby) == 0) {
                        soldier_bot_anim_blend(moby, 0xB, 0, 8);
                    } else {
                        if ((pvars->torso->prev_seq != 8) && (pvars->torso->prev_seq != 0xC)) {
                            moby_anim_blend(pvars->torso, 7, 0, 8);
                        } else {
                            moby_anim_blend(pvars->torso, 0xC, 0, 8);
                        }
                        moby_anim_blend(moby, 0xC, 0, 8);
                    }
                } else if (soldier_bot_is_in_flight_anim(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xE, 0, 8);
                } else {
                    u8 c = pvars->torso->prev_seq;
                    if (c != 8) {
                        soldier_bot_anim_blend(moby, 7, 0, 8);
                    } else {
                        moby_anim_blend(pvars->torso, 8, 0, 8);
                        if (moby->prev_seq != c) {
                            moby_anim_blend(moby, 7, 0, 8);
                        } else {
                            moby_anim_blend(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        if (soldier_bot_is_flying((u8 *)moby) != 0) {
            walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
            pvars->torso->state = 2;
        }
        if (soldier_bot_is_in_landing_anim(moby) != 0) {
            sp10.q = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point_003560C8((u8 *)moby, (vu0_v4 *)&sp10);
            pvars->torso->state = 0;
        } else {
            camera_scripted_cond(moby);
            pvars->torso->state = 1;
        }
        if (soldier_bot_is_flying((u8 *)moby) != 0) {
            anim_done = pvars->torso->anim_flags & 2;
        } else {
            anim_done = moby->anim_flags & 2;
        }
        if (anim_done != 0) {
            if (soldier_bot_is_in_flight_anim(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xC, 0, 0);
            } else {
                moby_anim_blend(pvars->torso, 8, 0, 0);
                if (soldier_bot_is_flying((u8 *)moby) == 0) {
                    moby_anim_blend(moby, 8, 0, 0);
                }
            }
            moby_set_state(moby, 0xC, -1);
        }
        break;
    case 12:
        {
            pvars->torso->state = 3;
            pvars->shots = 0;
            if (soldier_bot_is_flying((u8 *)moby) != 0) {
                walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
            }
            if (moby_is_point_in_front(moby, (u8 *)&pvars->aim_point) == 0) {
                sp10.q = *(vu0_q *)&pvars->aim_point;
                soldier_bot_face_point_003560C8((u8 *)moby, (vu0_v4 *)&sp10);
            } else {
                camera_scripted_cond(moby);
            }
            if ((soldier_bot_is_flying((u8 *)moby) == 0) && (soldier_bot_point_in_close_range((u8 *)moby, (GatlingVec4 *)((u8 *)&pvars->aim_point)) != 0)) {
                moby_set_state(moby, 0x10, -1);
                break;
            }
            if ((moby->state_time >= 0x3F) && (soldier_bot_can_fire((u8 *)moby) != 0)) {
                moby_set_state(moby, 0xE, -1);
                soldier_bot_claim_fire_turn((u8 *)moby);
                break;
            }
            if ((moby->state_time < 0xFB) && (soldier_bot_target_ahead(moby) != 0)) {
                break;
            }
            if (pvars->move_mode == 4) {
                sp10.q = *(vu0_q *)&pvars->goal;
                if (0.75f < soldier_bot_distance_to_point((u8 *)moby, &sp10)) {
                    moby_set_state(moby, 0xA, -1);
                } else {
                    moby_set_state(moby, 0xB, -1);
                }
            } else {
                moby_set_state(moby, 0xA, -1);
            }
            pvars->alerted = 0;
            soldier_bot_release_fire_turn((u8 *)moby);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->torso->state = 4;
            if (soldier_bot_is_in_flight_anim(moby) == 0) {
                pvars->step = 0;
                moby_anim_blend(moby, 0xB, 0, 8);
                moby_anim_blend(pvars->torso, 2, 0, 8);
            } else {
                pvars->step = 1;
                moby_anim_blend(moby, 0xC, 0, 8);
                moby_anim_blend(pvars->torso, 2, 0, 8);
            }
        }
        if ((soldier_bot_is_in_landing_anim(moby) != 0) || (moby_is_point_in_front(moby, (u8 *)&pvars->aim_point) == 0)) {
            sp10.q = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point_003560C8((u8 *)moby, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(moby);
        }
        if ((pvars->step == 0) && (moby->anim_flags & 2)) {
            pvars->step = 1;
            moby_anim_blend(moby, 0xC, 0, 8);
            moby_anim_blend(pvars->torso, 2, 0, 8);
        } else if ((pvars->step == 1) && (moby->state_time >= 0x65)) {
            if ((pvars->damage.infected != 0) || ((moby->class_byte == 0) && (soldier_bot_no_ally_in_line_of_fire((u8 *)moby) != 0))) {
                soldier_bot_claim_fire_turn((u8 *)moby);
                if ((soldier_bot_path_clear_low(moby) != 0)
                    && ((vec_distance_xy((u8 *)&moby->position, (u8 *)&pvars->target->position) < 8.0f) || (rand_below(3) == 0))) {
                    moby_anim_blend(moby, 0xC, 0, 8);
                    moby_anim_blend(pvars->torso, 7, 0, 8);
                    pvars->step = 3;
                } else {
                    moby_anim_blend(moby, 0xE, 0, 8);
                    moby_anim_blend(pvars->torso, 7, 0, 8);
                    pvars->step = 3;
                }
            }
        } else if ((pvars->step == 2) && (moby->anim_flags & 2)) {
            {
                soldier_bot_anim_blend(moby, 8, 0, 8);
                pvars->step = 3;
                moby->anim_speed = 1.0f;
                pvars->torso->anim_speed = 1.0f;
            }
        } else if (pvars->step == 3) {
            if ((moby->anim_flags & 2) || (pvars->torso->anim_flags & 2)) {
                if (soldier_bot_is_in_flight_anim(moby) != 0) {
                    soldier_bot_anim_blend(moby, 0xC, 0, 0);
                } else {
                    soldier_bot_anim_blend(moby, 8, 0, 8);
                }
                moby_set_state(moby, 0xC, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->shots++;
            soldier_bot_fire((u8 *)moby);
            if (soldier_bot_is_flying((u8 *)moby) == 0) {
                if (soldier_bot_is_in_flight_anim(moby) != 0) {
                    if (moby->cur_seq != 0xD) {
                        moby_anim_blend(moby, 0xD, 0, 0);
                    }
                } else if (moby->cur_seq != 9) {
                    moby_anim_blend(moby, 9, 0, 0);
                }
            }
            pvars->torso->anim_speed = 12.0f;
            moby->anim_speed = 12.0f;
            if (pvars->shots == 5) {
                moby_anim_blend(pvars->torso, 9, 0, 0);
                pvars->torso->anim_speed = moby->anim_speed = 1.0f;
            }
        }
        if (soldier_bot_is_flying((u8 *)moby) != 0) {
            walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
            pvars->torso->state = 0;
        } else {
            camera_scripted_cond(moby);
        }
        if (soldier_bot_is_flying((u8 *)moby) != 0) {
            anim_done = pvars->torso->anim_flags & 2;
        } else {
            anim_done = moby->anim_flags & 2;
        }
        if (anim_done != 0) {
            if (pvars->shots < 5) {
                moby_set_state(moby, 0xE, -1);
                break;
            }
            soldier_bot_release_fire_turn((u8 *)moby);
            pvars->shots = 0;
            pvars->alerted = 0;
            if (pvars->move_mode == 4) {
                if (soldier_bot_is_flying((u8 *)moby) != 0) {
                    moby_set_state(moby, 0xC, -1);
                    moby_anim_blend(pvars->torso, 8, 0, 2);
                } else if (soldier_bot_is_in_flight_anim(moby) != 0) {
                    moby_set_state(moby, 0xC, -1);
                    soldier_bot_anim_blend(moby, 0xC, 0, 2);
                    break;
                } else {
                    soldier_bot_anim_blend(moby, 8, 0, 2);
                    if (soldier_bot_path_clear_low(moby) == 0) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_is_flying((u8 *)moby) != 0) {
                moby_anim_blend(pvars->torso, 2, 0, 0x11);
            } else if (soldier_bot_is_in_flight_anim(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xE, 0, 0);
            } else {
                soldier_bot_anim_blend(moby, 0xA, 0, 0);
            }
            moby_set_state(moby, 0xF, -1);
        }
        break;
    case 15:
        if (soldier_bot_is_flying((u8 *)moby) != 0) {
            walker_turn_towards_point(moby, (u8 *)&pvars->aim_point);
            pvars->torso->state = 0;
        } else if (soldier_bot_is_in_landing_anim(moby) != 0) {
            sp10.q = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point_003560C8((u8 *)moby, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(moby);
        }
        if (pvars->torso->anim_flags & 2) {
            moby_set_state(moby, 0xA, 2);
            if (soldier_bot_is_flying((u8 *)moby) == 0) {
                *(s32 *)&moby->anim_speed = 0;
            }
            *(s32 *)&pvars->torso->anim_speed = 0;
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            pvars->torso->state = 0;
            walker_set_params(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
            nav_goal_set_moby(moby, pvars->target, (u8 *)&pvars->nav_goal.waypoint.x);
            pvars->step = 2;
            if ((moby->prev_seq != 0xF) && (moby->cur_seq != 0xF)) {
                soldier_bot_anim_blend(moby, 0xF, 0, 2);
            }
            moby->anim_speed = 2.0f;
            pvars->torso->anim_speed = 2.0f;
        }
        if (pvars->step == 0) {
            sp10.q = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point_003560C8((u8 *)moby, (vu0_v4 *)&sp10);
            if (moby->anim_flags & 2) {
                sp10.q = *(vu0_q *)&pvars->aim_point;
                if (soldier_bot_distance_to_point((u8 *)moby, &sp10) <= 2.5f) {
                    pvars->step = 2;
                    soldier_bot_anim_blend(moby, 0xF, 0, 0);
                    moby->anim_speed = 2.0f;
                    pvars->torso->anim_speed = 2.0f;
                } else {
                    pvars->step = 1;
                    soldier_bot_anim_blend(moby, 6, 0, 0);
                }
            }
        } else if (pvars->step == 1) {
            if (pvars->delayed != 0) {
                walker_frame_move_to(moby, (u8 *)&pvars->target->position);
            } else {
                u8 *r = (u8 *)&pvars->nav_goal.waypoint.x;
                if (pvars->target != pvars->nav_goal.goal_moby) {
                    nav_goal_set_moby(moby, pvars->target, r);
                }
                nav_goal_update(moby, r, 0, 0);
                walker_step_facing_point(moby, r);
            }
            sp10.q = *(vu0_q *)&pvars->aim_point;
            if (soldier_bot_distance_to_point((u8 *)moby, &sp10) <= 2.5f) {
                pvars->step = 2;
                soldier_bot_anim_blend(moby, 0xF, 0, 0);
                moby->anim_speed = 2.0f;
                pvars->torso->anim_speed = 2.0f;
            }
        } else if (pvars->step == 2) {
            f32 a = moby_anim_frame_number(moby);
            sp10.q = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point_003560C8((u8 *)moby, (vu0_v4 *)&sp10);
            if ((a > 15.0f) && (a < 20.0f)) {
                moby_point_position((s32)pvars->torso, 0, &sp20);
                moby_point_position((s32)pvars->torso, 1, &sp10);
                vec_add_ab(&sp30, &sp10, &sp20);
                vec_scale(&sp30, &sp30, 0.5f);
                ball_damage_pushed(moby, 1.3f, &sp30, (pvars->damage.infected != 0) ? 0x10001 : 1, (f32)pvars->damage.damage2, 1.5f, 0, 1, 0);
            }
            if (pvars->torso->anim_flags & 2) {
                if (moby->prev_state == 0xE) {
                    moby->prev_state = 0xF;
                } else if (moby->prev_state == 0xC) {
                    moby->prev_state = 0xB;
                }
                moby_set_state(moby, moby->prev_state, -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            pvars->torso->state = 4;
            moby_anim_blend(moby, 0x12, 0, 8);
            moby_anim_blend(pvars->torso, 2, 0, 8);
            pvars->walker.flags |= 0x414;
        }
        camera_scripted_cond(moby);
        if (moby->anim_flags & 2) {
            moby_anim_blend(moby, 0x13, 0, 8);
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            pvars->torso->state = 4;
            moby_anim_blend(pvars->torso, 2, 0, 8);
            pvars->walker.flags &= ~0x414;
        }
        walker_step_in_place(moby);
        if ((moby->prev_seq != 0x14) && (moby->cur_seq != 0x14)) {
            if ((moby->position.z - pvars->walker.ground_z) < 0.05f) {
                moby_anim_blend(moby, 0x14, 0, 8);
            }
        } else if (moby->anim_flags & 2) {
            moby_set_state(moby, moby->prev_state, -1);
            *(s32 *)&moby->anim_speed = 0;
            *(s32 *)&pvars->torso->anim_speed = 0;
        }
        break;
    }
    if ((soldier_bot_is_flying((u8 *)moby) != 0) && (pvars != 0) && (pvars->torso != 0)) {
        pvars->torso->state &= 0xFE;
    }
    soldier_bot_torso_place(moby);
    soldier_bot_frame_end((u8 *)moby);
}
/* localdecomp:end func_L05_003560C8 */

/* localdecomp:start func_L05_00358FF8 */



extern f32 soldier_bot_aim_pivot_height;
extern f32 soldier_bot_aim_pivot_height_anims_11_13;
extern f32 soldier_bot_aim_pitch_limit;
extern f32 soldier_bot_aim_min_forward;
extern f32 soldier_bot_torso_aim_turn_step;
extern f32 soldier_bot_torso_rest_turn_step;
extern f32 soldier_bot_torso_up_follow_step;
__asm__(".extern D_L05_001DD60C, 4");
__asm__(".extern D_L05_001DD610, 4");
__asm__(".extern D_L05_001DD614, 4");
__asm__(".extern D_L05_001DD618, 4");
__asm__(".extern D_L05_001DD61C, 4");
__asm__(".extern D_L05_001DD620, 4");
__asm__(".extern D_L05_001DD624, 4");

extern void mat3_from_euler_vu0(void *, void *);
extern void moby_pose_chain(void *, s32, void *, void *);
extern void mat4_from_mat3(void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern f32 lensq_cc2e8(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void joint_layer_hook(void *, s32, void *);
extern f32 angle_spring(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);

/* Puts the Soldier Bot's torso on a joint of its legs with damped following, turns it towards
   the target or straight ahead within limits, and pitches the aiming joint layer. */
void soldier_bot_torso_place(struct Moby *moby) {
    SoldierBotTorsoPlaceView *pvars;
    struct Moby *torso;
    SoldierBotJointLayer *aim_layer;
    s16 *yaw_state;
    SoldierBotJointMatrices joint_matrix;
    vu0_v4 up, forward, vA0, vB0, vC0, vD0, vE0;
    s32 loc;
    f32 fa, fb;
    f32 f20, f21, f22, f23, len, dot, lenA, lenB;
    vu0_v4 *pc;

    pvars = moby->pvar;
    torso = pvars->q;
    yaw_state = &pvars->aim_yaw;
    if (!(moby->mode_flags & 0x100)) {
        mat3_from_euler_vu0(&moby->matrix[0], &moby->rotation);
    }
    if (torso->state & 8) {
        qzero(&torso->rotation);
        torso->state &= 0xFC;
        pvars->aim_yaw = 0;
        pvars->aim_pitch = 0;
    }
    loc = 0;
    moby_pose_chain(moby, 1, &loc, &joint_matrix);
    vec_scale(&joint_matrix.pos, &joint_matrix.pos, moby->scale * 0.0009765625f);
    mat4_from_mat3(&joint_matrix.forward2, &moby->matrix[0]);
    joint_matrix.pos2 = moby->position;
    mat4_multiply(&joint_matrix, &joint_matrix.forward2, &joint_matrix);
    torso->position = joint_matrix.pos;
    if (torso->state & 0x10) {
        return;
    }
    if (torso->state & 4) {
        up = joint_matrix.unk_20;
        if (pvars->aim_pitch != 1) {
            vA0 = torso->matrix[2];
            vec_sub_ab(&vB0, &up, &vA0);
            lenA = lensq_cc2e8(&vB0);
            f20 = (((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f));
            if (float_within(0.0f, lenA, f20)) {
                pvars->aim_pitch = 1;
            } else {
                pvars->aim_pitch = 0;
                vec_scale(&vB0, &vB0, sqrt_asm(f20 / lenA));
                vec_add_ab(&up, &vB0, &vA0);
                vec_set_length(&up, &up, 1.0f);
            }
        }
    } else {
        up = joint_matrix.unk_60;
        if (pvars->aim_pitch != 2) {
            vA0 = torso->matrix[2];
            vec_sub_ab(&vB0, &up, &vA0);
            lenB = lensq_cc2e8(&vB0);
            f20 = (((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_up_follow_step * 5.0f + 2.0f) / 6.0f));
            if (float_within(0.0f, lenB, f20)) {
                pvars->aim_pitch = 2;
            } else {
                pvars->aim_pitch = 0;
                vec_scale(&vB0, &vB0, sqrt_asm(f20 / lenB));
                vec_add_ab(&up, &vB0, &vA0);
                vec_set_length(&up, &up, 1.0f);
            }
        }
    }
    *(vu0_q *)&torso->matrix[2] = *(vu0_q *)&up;
    f21 = (((soldier_bot_torso_aim_turn_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_aim_turn_step * 5.0f + 2.0f) / 6.0f));
    if (soldier_bot_is_in_landing_anim(torso)) {
        f21 = f21 * 4.0f;
    }
    if (torso->state & 1) {
        vec_sub_ba(&forward, &pvars->target_info.position, &torso->position);
        f23 = 0.0f;
        dot = vec3_dot(&up, &forward);
        vec_scale(&vA0, &up, dot);
        vec_sub_ba(&forward, &forward, &vA0);
        vB0 = joint_matrix.forward2;
        dot = vec3_dot(&up, &vB0);
        vec_scale(&vA0, &up, dot);
        vec_sub_ab(&vB0, &vB0, &vA0);
        f20 = vec3_dot(&vB0, &forward);
        if (f20 < f23) {
            dot = lensq_cc2e8(&vB0);
            vec_scale(&vA0, &vB0, f20 / dot);
            vec_sub_ab(&forward, &forward, &vA0);
        }
        f22 = 1.0f;
        vec_set_length(&forward, &forward, f22);
        vC0 = torso->matrix[0];
        dot = vec3_dot(&forward, &vC0);
        if (dot < 0.96f) {
            *yaw_state = 0;
        }
        if (*yaw_state != 2) {
            dot = vec3_dot(&up, &vC0);
            vec_scale(&vA0, &up, dot);
            vec_sub_ba(&vC0, &vC0, &vA0);
            vec_set_length(&vC0, &vC0, f22);
            vec_sub_ab(&vD0, &forward, &vC0);
            f20 = lensq_cc2e8(&vD0);
            if (float_within(f23, f20, f21)) {
                *yaw_state = 2;
            } else {
                *yaw_state = 0;
                vec_scale(&vD0, &vD0, sqrt_asm(f21 / f20));
                vec_add_ab(&forward, &vD0, &vC0);
                vec_set_length(&forward, &forward, f22);
            }
        }
    } else {
        if (torso->state & 4) {
            forward = joint_matrix.forward;
        } else {
            forward = joint_matrix.forward2;
        }
        f22 = 1.0f;
        dot = vec3_dot(&up, &forward);
        vec_scale(&vA0, &up, dot);
        vec_sub_ab(&forward, &forward, &vA0);
        vec_set_length(&forward, &forward, f22);
        if (*yaw_state != 1) {
            vB0 = torso->matrix[0];
            dot = vec3_dot(&up, &vB0);
            vec_scale(&vA0, &up, dot);
            vec_sub_ba(&vB0, &vB0, &vA0);
            vec_set_length(&vB0, &vB0, f22);
            vec_sub_ab(&vC0, &forward, &vB0);
            len = lensq_cc2e8(&vC0);
            f20 = (((soldier_bot_torso_rest_turn_step * 5.0f + 2.0f) / 6.0f) * ((soldier_bot_torso_rest_turn_step * 5.0f + 2.0f) / 6.0f));
            if (float_within(0.0f, len, f20)) {
                *yaw_state = 1;
            } else {
                *yaw_state = 0;
                vec_scale(&vC0, &vC0, sqrt_asm(f20 / len));
                vec_add_ab(&forward, &vC0, &vB0);
                vec_set_length(&forward, &forward, f22);
            }
        }
    }
    torso->matrix[0] = forward;
    pc = &torso->matrix[0];
    vec3_cross(&torso->matrix[1], &forward, &up);
    aim_layer = &pvars->r;
    f21 = 0.0f;
    if (torso->state & 2) {
        matrix_invert_rotation(&vA0, pc);
        f20 = soldier_bot_aim_pivot_height;
        if (soldier_bot_is_in_flight_anim(moby)) {
            f20 = soldier_bot_aim_pivot_height_anims_11_13;
        }
        vec_scale(&vD0, &moby->matrix[2], f20);
        vec_add_ba(&vE0, &vD0, &moby->position);
        vec_sub_ba(&vD0, &pvars->target_info.position, &vE0);
        vec_set_length(&vD0, &vD0, 1.0f);
        vec_rotate_by_matrix(&vD0, &vD0, &vA0);
        if (vD0.x < soldier_bot_aim_min_forward) {
            if (vD0.z < 0.0f) {
                f21 = -soldier_bot_aim_pitch_limit;
            } else {
                f21 = soldier_bot_aim_pitch_limit;
            }
        } else {
            f21 = fast_atan2(vD0.x, vD0.z);
        }
        f21 = f21 * 0.5f;
    }
    if (aim_layer->unk_01 == 0) {
        joint_layer_hook(torso, 5, aim_layer);
    }
    fa = aim_layer->unk_2C;
    fb = aim_layer->unk_3C;
    angle_spring(&fa, f21, &fb, 0.369333357f, 0.693333387f, 0.0f, 0);
    aim_layer->unk_2C = fa;
    aim_layer->unk_3C = fb;
    loc = 5;
    moby_pose_chain(torso, 1, &loc, &joint_matrix);
    matrix_invert_rotation(&vA0, &joint_matrix);
    aim_layer->unk_10 = vB0;
    vec_scale(&aim_layer->unk_10, &aim_layer->unk_10, fast_sin(fa));
    aim_layer->unk_10.w = fast_cos(fa);
}
/* localdecomp:end func_L05_00358FF8 */

/* localdecomp:start func_L05_00359878 */


extern s32 soldier_bot_init(u8 *);
extern void soldier_bot_alert_group(struct Moby *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Soldier Bot update: first-frame setup, death, hit reactions, group
   alerting, infection, team listing and target search. Returns 1 when the caller should do
   nothing more this frame. */
s32 soldier_bot_update_common(u8 *moby_bytes) {
    struct Moby *moby = (struct Moby *)moby_bytes;
    struct SoldierBotVars *pvars = (struct SoldierBotVars *)moby->pvar;
    s32 color[3];
    s32 reaction;
    s32 flying;
    u8 previous_state;
    f32 old_health;

    if (moby->state == 0 && soldier_bot_init(moby_bytes) != 0) {
        return 1;
    }
    if (level_current == 0xE) {
        moby->lod_dist = 0;
        if (pvars->torso != 0) {
            pvars->torso->lod_dist = 0;
        }
    }
    if (pvars->damage.sucked_in != 0 || pvars->damage.swallowed != 0 || pvars->damage.life_state == 2) {
        soldier_bot_destroy(moby_bytes, 0);
        moby_remove(moby_bytes);
        return 1;
    }
    flying = soldier_bot_is_flying(moby_bytes);
    old_health = pvars->damage.health;
    previous_state = moby->prev_state;
    reaction = enemy_take_hit(moby, (u8 *)&pvars->reaction, 0, 0, pvars->delayed);
    if (old_health != pvars->damage.health) {
        soldier_bot_alert_group(moby_bytes);
    }
    if (reaction != 0) {
        if (reaction != 1) {
            if (moby->prev_state == 2 || moby->prev_state == 0x10 || moby->prev_state == 0x11 || moby->prev_state == 0x12) {
                moby->prev_state = previous_state;
            }
            if (moby->prev_state == 0xE) {
                moby->prev_state = 0xF;
            } else if (moby->prev_state == 0xC) {
                moby->prev_state = 0xB;
            }
            if (moby->cur_seq < 0x12) {
                moby_anim_blend(pvars->torso, moby->cur_seq, 0, 2);
            }
            if (flying != 0 || pvars->flying != 0) {
                moby_anim_blend(moby, 0x13, 0, 0);
            }
        }
    }
    moby->hit = 0xFF;
    if (pvars->torso != 0) {
        get_moby_color(moby, &color[0], &color[1], &color[2]);
        moby_set_colour(pvars->torso, color[0], color[1], color[2]);
    }
    enemy_infection_update(moby, &pvars->damage.health, 0);
    if (pvars->damage.infected != 0) {
        soldier_bot_release_fire_turn(moby_bytes);
        if ((*(unsigned long *)&moby->update_dist & 0x104100000000UL) != 0x4100000000UL || moby->collision != 0) {
            if (pvars->damage.health > 0.0f) {
                enemy_roster_add(moby, 5);
            }
        }
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone, pvars->zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
            return 0;
        } else {
            enemy_find_target(moby, pvars->alert_zone, pvars->alert_zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
        return 0;
    }
    if ((*(unsigned long *)&moby->update_dist & 0x104100000000UL) != 0x4100000000UL || moby->collision != 0) {
        if (pvars->damage.health > 0.0f) {
            enemy_roster_add(moby, 3);
        }
    }
    if (pvars->alerted != 0) {
        enemy_find_target(moby, -1, 255.0f, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else if (moby->behavior == 0) {
        enemy_find_target(moby, pvars->zone, pvars->zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else {
        enemy_find_target(moby, pvars->alert_zone, pvars->alert_zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L05_00359878 */

/* localdecomp:start func_L05_00359C78 */
typedef int Pair_359C78 __attribute__((mode(DI)));
extern struct Moby *moby_spawn(int,int);
extern void moby_update_bounds(void*);
extern void mat3_from_euler_vu0(void*,void*);

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ short unk_32;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ int *unk_40;
} SoldierBotFacePointDataView;

/* Hides the Soldier Bot and its torso: no collision, not drawn, sounds stopped, and two more
   flags set on the torso. */
static inline void show_359C78(struct Moby *moby, struct SoldierBotVars *pvars) {
 moby->collision=0;
 moby->mode_flags=(moby->mode_flags|0x41)&0xefff;
 moby_sounds_stop((struct Moby *)moby,1);
 pvars->torso->mode_flags|=0x41;
 pvars->torso->mode_flags&=0xefff;
 pvars->torso->collision=0;
 moby_sounds_stop((struct Moby *)pvars->torso,1);
 pvars->torso->mode_flags|=2;
 pvars->torso->mode_flags|=4;
}
/* First-frame setup of the Soldier Bot: fills its pvars, spawns and attaches the torso moby
   (class 0x1610) and picks the starting state from the pvars. Returns 1 if no torso could be
   spawned and the bot was removed. */
s32 soldier_bot_init(u8 *moby_bytes) {
 struct Moby *moby=(struct Moby *)moby_bytes;
 struct SoldierBotVars *pvars=moby->pvar;
 struct Moby *torso;
 pvars->reaction.behavior=3;
 pvars->unk_3C0=(pvars->unk_3C0*5+2)/6;
 pvars->reaction.state=6;
 pvars->reaction.light_hit_sequence=16;
 pvars->reaction.heavy_hit_sequence=17;
 pvars->reaction.probe_range=0.6875f;
 pvars->reaction.probe_offset=0.9375f;
 pvars->reaction.hit_speed=0.30000001192092896f;
 pvars->reaction.hit_up_speed=0.020000001415610313f;
 pvars->reaction.hit_acceleration=0.006000000052154064f;
 pvars->reaction.hit_fall_acceleration=0.026000000536441803f;
 pvars->reaction.damping=0.000800000037997961f;
 pvars->reaction.repel=0.150000006f;
 pvars->reaction.hit_frames[0]=6;
 pvars->reaction.hit_frames[1]=12;
 pvars->walker.boundary_path=pvars->unk_404;
 pvars->reaction.finish_frame=27;
 pvars->reaction.hit_frames[2]=6;
 pvars->reaction.hit_frames[3]=12;
 pvars->reaction.heavy_hit_share=0.5f;
 pvars->reaction.light_hit_share=0.200000003f;
 pvars->reaction.collision_id=pvars->unk_404;
 pvars->walker.radius=0.6875f;
 pvars->walker.clearance=0.3125f;
 pvars->reaction.no_flinch=1;
 pvars->reaction.light_hit_key=0;
 pvars->reaction.heavy_hit_key=0;
 *(s16 *)&pvars->reaction.flags=0;
 pvars->reaction.checks_ground=1;
 pvars->walker.step_up=1.25f;
 pvars->walker.step_down=2.1875f;
 pvars->walker.max_slope=1.658062816f;
 pvars->walker.turn_limit=0.8726646304f;
 pvars->walker.gravity=0.003920000046491623f;

 walker_set_params((struct Moby *)moby,0.012000000104308128f,0.15000000596046448f,0.020943952724337578f,0.1745329350233078f);
 pvars->damage.look_distance=20;
 pvars->damage.look_height=14;
 if(!pvars->damage.max_health) {pvars->damage.max_health=10;pvars->damage.health=10.0f;}
 pvars->damage.life_state=1;
 pvars->damage.hit_sound=0;
 pvars->damage.suckable=0;
 pvars->damage.aim_height=1.6f;
 torso=moby_spawn(0x1610,0x80);
 pvars->torso=torso;
 if(!torso) {moby_remove(moby_bytes);return 1;}
 if(pvars->unk_40E)torso->mode_flags &=0xfbff;
 pvars->torso->parent=moby;
 pvars->torso->position=moby->position;
 pvars->torso->rotation=moby->rotation;
 pvars->torso->light=moby->light;
 moby_update_bounds(pvars->torso);
 *(u16 *)&pvars->torso->draw_dist=*(u16 *)&moby->draw_dist;
 pvars->torso->update_dist=moby->update_dist;
 pvars->torso->mode_flags|=0x100;
 pvars->torso->position=moby->position;
 pvars->torso->rotation=moby->rotation;
 mat3_from_euler_vu0((char *)pvars->torso+0xc0,&pvars->torso->rotation);
 pvars->unk_240=pvars->torso;
 *(s16 *)&pvars->torso->bangles=7;
 pvars->mode_done=1;
 moby->scale=moby->pclass->scale*1.25f;
 pvars->torso->scale=pvars->torso->pclass->scale*1.25f;
 if(pvars->area!=-1) {
  SoldierBotFacePointDataView *p=areas+pvars->area*0x30;
  if(p->unk_32==1) {
   int value=*p->unk_40;
   pvars->area=-1;
   pvars->unk_388=value;
  }
 }
 soldier_bot_pick_move_mode((struct Moby *)moby);
 if(pvars->unk_3B8) {
  pvars->start_point=moby->position;
  pvars->start_yaw=moby->rotation.z;
  moby_set_state(moby,7,4);
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->wait_moby!=-1) {
  moby_set_state(moby,3,4);
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->wait_group!=-1) {
  if(pvars->unk_3AC) {
   moby_set_state(moby,4,4);
   pvars->torso->mode_flags|=2;
   pvars->torso->mode_flags|=4;
  } else {
   moby_set_state(moby,5,4);
   pvars->group_left=0;
  }
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->waiting) {
  moby_set_state(moby,7,0);
  soldier_bot_anim_blend(moby,2,0,0);
  show_359C78(moby,pvars);
  goto configured;
 }

hidden:
 moby_set_state(moby,1,0);
 soldier_bot_anim_blend(moby,0,0,0);
configured:
 if(pvars->unk_3C8) {
  moby->collision=0;
  moby->mode_flags=(moby->mode_flags|0x41)&0xefff;
  moby_sounds_stop((struct Moby *)moby,1);
  pvars->torso->mode_flags|=0x41;
  pvars->torso->mode_flags&=0xefff;
  pvars->torso->collision=0;
  moby_sounds_stop((struct Moby *)pvars->torso,1);
  moby->mode_flags|=6;
  pvars->torso->mode_flags|=2;
  pvars->torso->mode_flags|=4;
 }
 if(pvars->delayed) {
  pvars->walker.flags|=4;
  pvars->walker.step_up=0.7f;
  pvars->walker.step_down=0.7f;
  moby->mode_flags|=0x100;
  pvars->walker.max_slope=12.566371f;
  pvars->walker.flags|=1;
 }
 if(pvars->flying) {
  pvars->fires_on_the_move=1;
  pvars->reaction.heavy_hit_share=1.0f;
  pvars->reaction.light_hit_share=0.2f;
  moby_anim_blend(moby,19,0,0);
  moby_anim_blend(pvars->torso,2,0,0);
  moby_anim_blend(moby,19,0,1);
  moby_anim_blend(pvars->torso,2,0,1);
  pvars->walker.flags|=0x414;
 }
 return 0;
}
/* localdecomp:end func_L05_00359C78 */

/* localdecomp:start func_L05_0035A2B0 */
extern s32 moby_group_total_0035A2B0;
__asm__(".extern D_L05_001DFBD8_0035A2B0, 16");
extern u8 *moby_array_0035A2B0;
__asm__(".extern D_L05_001DFB9C_0035A2B0, 16");
extern u16 *moby_groups_0035A2B0[];

/* Returns the first Soldier Bot in state 7 in moby group n, or 0. */
struct Moby *soldier_bot_group_find_state7(s32 group) {
    u16 *member;
    struct Moby *moby;
    member = moby_groups_0035A2B0[group];
    for (;;) {
        if ((group & 0xFF) == 0xFF) break;
        if (moby_group_total_0035A2B0 < group) break;
        if (member == 0) break;
        if ((s16)member[-1] < 0 && member != moby_groups_0035A2B0[group]) break;
        moby = moby_array_0035A2B0 + ((*member & 0x7FFF) << 8);
        if (moby == 0)
            break;
        if (moby->oclass == 0x1625 && moby->state == 7)
            return moby;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L05_0035A2B0 */

/* localdecomp:start func_L05_0035A380 */
extern void moby_anim_cut(void *, s32, s32);

/* Deploys a hidden Soldier Bot at pos with the given yaw: restores drawing and collision for
   legs and torso, starts them at half size in state 8 and records the deploying moby in pvars
   +0x3F0. */
void soldier_bot_deploy(struct Moby *moby, u8 *pos, s32 deployer, f32 yaw)
{
    vu0_v4 rotation;
    struct SoldierBot2Vars *pvars;

    qzero(&rotation);
    rotation.z = yaw;
    pvars = moby->pvar;
    *(vu0_q *)&moby->position = *(vu0_q *)pos;
    moby->rotation = rotation;
    mat3_from_euler_vu0(&moby->matrix[0], &rotation);
    *(vu0_q *)&pvars->moby->position = *(vu0_q *)pos;
    pvars->moby->rotation = rotation;
    mat3_from_euler_vu0(pvars->moby->matrix, &rotation);
    moby->mode_flags &= ~0x41;
    moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
    moby->collision = moby->pclass->collision;
    pvars->moby->mode_flags &= ~0x41;
    pvars->moby->mode_flags |= pvars->moby->pclass->mode_flags & 0x1000;
    pvars->moby->collision = pvars->moby->pclass->collision;
    pvars->moby->state = 0xC;
    pvars->moby->mode_flags &= ~2;
    pvars->moby->mode_flags &= ~4;
    pvars->grow = 0.5f;
    moby->scale = moby->pclass->scale * pvars->grow;
    pvars->moby->scale = pvars->moby->pclass->scale * pvars->grow;
    pvars->deployer = deployer;
    vec_scale(&pvars->walker_velocity, &moby->matrix[0], 0.080000006f);
    pvars->unk_100 = 0;
    pvars->ground_moby = 0;
    pvars->ground_z = 0;
    pvars->walker_velocity.z = 0.040000003f;
    qzero(&pvars->ground_normal);
    pvars->ground_material = -1;
    moby_set_state(moby, 8, 5);
    moby_anim_cut(moby, 0x11, 1);
    moby_anim_cut(&pvars->moby->bsphere, 0x11, 1);
}
/* localdecomp:end func_L05_0035A380 */

/* localdecomp:start func_L05_0035A558 */
/* Clears the deploying moby recorded in pvars +0x3F0. */
void soldier_bot_clear_deployer(struct Moby *moby) {
    ((struct SoldierBotAlertGroupVars2 *)moby->pvar)->unk_3F0 = 0;
}
/* localdecomp:end func_L05_0035A558 */

/* localdecomp:start func_L05_0035A568 */
#include "vu0.h"


extern s32 machine_gun_enemy_kill_count;
extern s32 moby_group_total_0035A568;
extern u8 *moby_array_0035A568;
extern void *moby_groups_0035A568[];
extern u8 triple_beam_aim_offset_from[8];
extern void skill_point_award(s32);
extern s32 frame_load_below_0035A568(f32);
extern void moby_debris_throw(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_killed(void *, s32, s32);
extern void soldier_bot_release_fire_turn_0035A568(struct Moby *);

/* Destroys the Soldier Bot: unless quiet, spawns the explosion, awards the kill and bumps pvars
   +0x39C on the group's other bots; then removes the torso and gives up the firing turn. It does
   not remove the legs moby. */
void soldier_bot_destroy(struct Moby *moby, s32 quiet) {
    struct SoldierBotDestroyVars *pvars = moby->pvar;
    u16 *member;
    struct Moby *other;

    if (level_current == 0x11 && (pvars->damage.sucked_in != 0 || pvars->damage.weapon == 0x87)) {
        machine_gun_enemy_kill_count = machine_gun_enemy_kill_count + 1;
        if (machine_gun_enemy_kill_count >= 0x28) {
            skill_point_award(0x13);
        }
    }
    if (quiet == 0) {
        if (pvars->damage.sucked_in == 0 && pvars->damage.swallowed == 0) {
            if (pvars->damage.life_state != 2) {
                vu0_v4 pos;
                s32 debris_variant = 1;
                s32 debris_mask = 7;
                s32 size;

                if ((u8 *)(void *)pvars->moby != 0) {
                    pos = ((struct Moby *)pvars->moby)->position;
                    debris_mask = 0x7F;
                    debris_variant = 2;
                } else {
                    pos = moby->position;
                }
                if (frame_load_below_0035A568(1.0f) != 0 || pvars->legs_and_torso != 0) {
                    debris_variant = 0;
                }
                if (frame_load_below_0035A568(1.4f) != 0) {
                    moby_debris_throw(moby, debris_mask, triple_beam_aim_offset_from, 3, debris_variant, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
                }
                size = pvars->legs_and_torso != 0 ? 3 : 7;
                explosion_spawn((u8 *)&pos, 0, size, size, size, size, size + 5, 0, 0.9f, 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
        moby_killed(moby, 0, 3);
        if (moby->group != 0xFF) {
            member = moby_groups_0035A568[moby->group];
            while (moby->group != 0xFF && moby->group <= moby_group_total_0035A568 && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_groups_0035A568[moby->group])) {
                other = moby_array_0035A568 + ((*member & 0x7FFF) << 8);
                if (other == 0)
                    break;
                if (other->oclass == 0x1625 && (u8 *)other->pvar != 0)
                    (((struct SoldierBotAlertGroupVars2 *)other->pvar)->counter)++;
                member++;
            }
        }
    }
    if ((u8 *)(void *)pvars->moby != 0) {
        moby_remove(pvars->moby);
        pvars->moby = 0;
    }
    soldier_bot_release_fire_turn_0035A568(moby);
}
/* localdecomp:end func_L05_0035A568 */

/* localdecomp:start func_L05_0035A880 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *a, void *b, s32 c, s32 d, f32 e);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(struct Moby *);
extern void soldier_bot_thruster_particles(struct Moby *);
extern void soldier_bot_draw_joint_glows(u8 *);
extern void soldier_bot_draw_thruster_glows(u8 *);
extern void draw_callback2_add(void *, struct Moby *);
extern u8 camera_position[];

/* End of the Soldier Bot's frame: ticks its timers, aims the joint layer, probes the ground when
   near and queues the glow draws (plus thruster effects when flying). */
void soldier_bot_frame_end(struct Moby *moby) {
    struct SoldierBot2Vars *pvars = moby->pvar;
    timer_tick(pvars->unk_3D0);
    timer_tick_short(pvars->unk_3D4);
    if (moby->state_time < 0xFFFF) {
        (moby->state_time)++;
    }
    joint_layer_target_scale_by_flag(&pvars->moby->bsphere, pvars->layer, 3, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
        if (moby->in_view != 0) {
            if (soldier_bot_is_flying(moby)) {
                soldier_bot_thruster_particles(moby);
                draw_callback2_add(soldier_bot_draw_thruster_glows, moby);
            }
            draw_callback2_add(soldier_bot_draw_joint_glows, moby);
        }
    }
}
/* localdecomp:end func_L05_0035A880 */

/* localdecomp:start func_L05_0035A980 */

/* Alerts the bot's moby group: sets pvars +0x3D8 on members of the same class and pvars +0x8D8
   on class 0x1619 members. A bot with no group sets only its own. */
void soldier_bot_alert_group(struct Moby *moby) {
    u16 *member;
    struct Moby *other;
    if (moby->group == 0xFF) {
        ((struct SoldierBotAlertGroupVars2 *)moby->pvar)->unk_3D8 = 1;
        return;
    }
    member = moby_groups[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == moby->oclass)
            ((struct SoldierBotAlertGroupVars2 *)other->pvar)->unk_3D8 = 1;
        if (other->oclass == 0x1619)
            ((struct NinjabotAlertGroupVars *)other->pvar)->unk_8D8 = 1;
        member++;
    }
}
/* localdecomp:end func_L05_0035A980 */

/* localdecomp:start func_L05_0035AA68 */
typedef struct {
    /* 0x000 */ u8 pad[0x3EC];
    /* 0x3EC */ void *moby;
} V_359930;
/* Blends both the legs and the torso to the same animation; the three arguments are sequence,
   keyframe and ticks. */
void soldier_bot_anim_blend(struct Moby *moby, s32 sequence, s32 keyframe, s32 ticks) {
    V_359930 *pvars = moby->pvar;
    moby_anim_blend(moby, sequence, keyframe, ticks);
    moby_anim_blend(pvars->moby, sequence, keyframe, ticks);
}
/* localdecomp:end func_L05_0035AA68 */

/* localdecomp:start func_L05_0035AAC8 */
extern s32 soldier_bot_point_in_close_range(struct Moby *a0, GatlingVec4 *a1);
extern s32 moby_is_point_in_front(struct Moby *, u8 *);
/* Returns 1 when the target point (pvars +0x220) is not in close range and is in front of the
   bot. */
s32 soldier_bot_target_ahead(struct Moby *moby) {
    s32 result = 0;
    u8 *target = moby->pvar + 0x220;
    if (((s32 (*)(struct Moby *, u8 *))soldier_bot_point_in_close_range)(moby, target) == 0) {
        result = moby_is_point_in_front(moby, target) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_0035AAC8 */

/* localdecomp:start func_L05_0035AB28 */
extern u8 *coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Casts a line 3 units towards the target, level, from height h above the moby. Returns 1 if it
   is clear or hits the target moby or a Soldier Bot. */
s32 soldier_bot_short_line_check(struct Moby *moby, f32 height)
{
    vu0_v4 from;
    vu0_v4 to;
    struct SoldierBot2Vars *pvars;
    struct Moby *hit_moby;
    s32 result;

    *(vu0_q *)&from = *(vu0_q *)&moby->position;
    pvars = moby->pvar;
    from.z += height;
    vec_sub_ba(&to, &pvars->target_info.position, &from);
    to.z = 0.0f;
    vec_set_length(&to, &to, 3.0f);
    vec_add_ab(&to, &to, &from);
    if (coll_line(&from, &to, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_hit_moby[0];
    result = 0;
    if (hit_moby != 0 && (hit_moby->oclass == 0x1625 || hit_moby == (u8 *)(void *)pvars->target_info.target)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_0035AB28 */

/* localdecomp:start func_L05_0035AC08 */
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);

/* Returns 1 when the line from the torso's point 0 to the target is clear or hits the target
   moby. A class 0x186D moby hit by it is put in state 4 unless in state 2 or 5. */
s32 soldier_bot_has_line_of_fire(struct Moby *moby)
{
    struct SoldierBot2Vars *pvars;
    vu0_v4 muzzle;
    vu0_v4 target;
    struct Moby *hit_moby;
    s32 hit;
    s32 result;

    pvars = moby->pvar;
    moby_point_position((s32)pvars->moby, 0, &muzzle);
    *(vu0_q *)&target = *(vu0_q *)&pvars->target_info.position;
    moby_list_coll_on();
    hit = coll_line(&muzzle, &target, 0x10, moby, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit == 0) {
        return 1;
    }
    {
        u8 *blocker = coll_hit_moby[0];
        result = 0;
        if (blocker != 0) {
            result = blocker == (u8 *)(void *)pvars->target_info.target;
        }
    }
    return result;
}
/* localdecomp:end func_L05_0035AC08 */

/* localdecomp:start func_L05_0035ACD8 */

/* Returns 0 only when the line from the torso's point 0 to the target hits a Soldier Bot that is
   not the target, otherwise 1. */
s32 soldier_bot_no_ally_in_line_of_fire(struct Moby *moby)
{
    struct SoldierBot2Vars *pvars;
    struct Moby *hit_moby;
    s32 muzzle[4];

    pvars = moby->pvar;
    moby_point_position((s32)pvars->moby, 0, muzzle);
    if (coll_line(muzzle, &pvars->target_info.position, 0, moby, 0)) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby->oclass == 5669) {
            return hit_moby == (u8 *)(void *)pvars->target_info.target;
        }
    }
    return 1;
}
/* localdecomp:end func_L05_0035ACD8 */

/* localdecomp:start func_L05_0035AD60 */
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern void projectile_1c33_spawn(void *, void *, void *, void *, f32);

/* Fires one shot (class 0x1C33) from the torso towards the target, scattered at random about one
   time in four unless there is a line of fire, and plays sound 3. */
void soldier_bot_fire(struct Moby *moby)
{
    struct SoldierBot2Vars *pvars;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 barrel;
    vu0_v4 target;
    vu0_v4 scatter;
    vu0_v4 muzzle_matrix[4];

    pvars = moby->pvar;
    target = pvars->target_info.position;
    /* Without a line of fire, one shot in four gets the random offset. */
    if (rand_below(4) == 0 && soldier_bot_has_line_of_fire(moby) == 0) {
        vec_random_direction_length(&scatter, 0.8f, 1.2f);
        if (rand_below(2)) {
            scatter.x = -scatter.x;
        }
        if (rand_below(2)) {
            scatter.y = -scatter.y;
        }
        vec_add_ab(&target, &target, &scatter);
    }
    moby_point_position((s32)pvars->moby, 0, &muzzle);
    moby_joint_matrix(&pvars->moby->bsphere, 0, muzzle_matrix);
    vec_set_length(&barrel, muzzle_matrix, 0.1f);
    vec_add_ba(&muzzle, &muzzle, &barrel);
    vec_sub_ab(&velocity, &target, &muzzle);
    vec_set_length(&velocity, &velocity, 0.200000018f);
    projectile_1c33_spawn(moby, pvars->target_info.target, &muzzle, &velocity, pvars->damage);
    moby_play_sound(3, 0, moby);
}
/* localdecomp:end func_L05_0035AD60 */

/* localdecomp:start func_L05_0035AEC8 */
#include "vu0.h"
extern u8 *cuboids_0035AEC8;
__asm__(".extern D_L05_001DFC80_0035AEC8, 4");
typedef struct {
    /* 0x00 */ u8 pad[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 pad4[0x2C];
} T_35AEC8;
extern T_35AEC8 *areas_0035AEC8;
__asm__(".extern D_L05_001DF7CC_0035AEC8, 16");
typedef struct {
    u8 pad0[0x350];
    vu0_q unk_350;
    u8 pad360[0x20];
    s32 unk_380;
    s32 unk_384;
    s32 unk_388;
    s32 unk_38C;
    u8 pad390[8];
    s32 unk_398;
    u8 pad39c[8];
    s32 unk_3A4;
    u8 pad3a8[0x38];
    s32 move_mode;
    u8 pad3e4[0x18];
    s32 unk_3FC;
} S_35AEC8;


/*
 * Picks the movement mode (pvars +0x3E0) from which paths, cuboid or area the pvars name, and sets
 * the destination when the mode is a single point.
 */
void soldier_bot_pick_move_mode(struct Moby *moby) {
    S_35AEC8 *pvars = moby->pvar;
    T_35AEC8 *area;
    pvars->move_mode = 1;
    if (pvars->unk_384 != -1) {
        pvars->move_mode = 2;
    } else if (pvars->unk_388 != -1) {
        pvars->move_mode = 4;
        pvars->unk_350 = *(vu0_q *)&((Cuboid *)((pvars->unk_388 << 7) + (s32)cuboids_0035AEC8))->position;
    } else if (pvars->unk_380 != -1) {
        pvars->move_mode = 3;
    } else if (pvars->unk_38C != -1 && (area = areas_0035AEC8 + pvars->unk_38C, area[1].unk_02 != 0)) {
        pvars->move_mode = 5;
    } else if (pvars->unk_398 != 0 || pvars->unk_3FC != 0) {
        pvars->move_mode = 4;
        pvars->unk_350 = *(vu0_q *)&moby->position;
    }
    if (pvars->unk_3A4 != -1 && *(long *)&pvars->unk_380 == -1 && *(long *)&pvars->unk_388 == *(long *)&pvars->unk_380) {
        pvars->move_mode = 4;
    }
}
/* localdecomp:end func_L05_0035AEC8 */

/* localdecomp:start func_L05_0035AFB8 */
/* PROVISIONAL, VU0 j-constraint form (docs/wiki/Matching-Patterns.md, "VU0 j-form") */
/* The add, the copy into t and the sub interleave with the call setup, so each VU0 instruction is
 * its own statement. The copy loads into y, the add's used-up operand, so it stays after the vadd;
 * t and d are TImode operands (as in "*(vu0_q *)&d = ..." copies) so the sub loads p before t. */
extern void vec4_transform(void *, void *, void *);
extern void vec_jitter(void *, f32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 view_position;
__asm__(".extern D_L05_001DD670, 8");
extern u8 soldier_bot_thruster_offsets[8];
__asm__(".extern D_L05_001DD650, 8");
extern u8 soldier_bot_thruster_particle_spec[8];

/* Emits the flying bot's exhaust: five particles at each of two offsets from the torso's point
   2, thrown downward in the bot's axes with a little jitter. */
void soldier_bot_thruster_particles(struct Moby *moby)
{
    struct SoldierBot2Vars *pvars;
    s32 i;
    s32 j;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    vu0_v4 d;
    vu0_v4 t;

    pvars = moby->pvar;
    *(vu0_q *)&velocity = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position((s32)pvars->moby, 2, &position);
        moby_joint_matrix(&pvars->moby->bsphere, 2, joint_matrix);
        vec4_transform(&offset, soldier_bot_thruster_offsets + i * 0x10, joint_matrix);
        {
            vu0_q x, y, a, u, w;
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(position));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(a) : "j"(x), "j"(y));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(view_position));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&t) : "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(position) : "j"(a));
            __asm__("lqc2 %0, %1" : "=j"(u) : "m"(position));
            __asm__("lqc2 %0, %1" : "=j"(w) : "m"(*(vu0_q *)&t));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(u) : "j"(w), "j"(u));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&d) : "j"(u));
        }
        vec_set_length(&d, &d, 0.0f);
        vec_add_ab(&position, &position, &d);
        for (j = 0; j < 5; j++) {
            vec_jitter(&position, 0.0f);
            /* BUG: both limits are the same, so this is always 0.0, here and below. */
            velocity.x = rand_range(0.0f, 0.0f) * 0.020000001f;
            velocity.y = rand_range(0.0f, 0.0f) * 0.020000001f;
            velocity.z = rand_range(-15.0f, -16.0f) * 0.020000001f;
            vec_rotate_by_matrix(&velocity, &velocity, moby->matrix);
            particle_spawn_type_56(&position, &velocity, soldier_bot_thruster_particle_spec, rand_below(2), rand_below(3) - 1);
        }
    }
}
/* localdecomp:end func_L05_0035AFB8 */
