#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/spline.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"
#include "pvars/soldier_bot.h"
#include "structs/moby.h"
#include "structs/enemy.h"


/* localdecomp:start func_L05_00355090 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 unk_40[0x40];
} MapCuboid;

extern s32 D_L05_001DFC58_00355090;
extern void *D_L05_0021DB60_00355090[];
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_frame_move_to(void *, void *);
extern s32 soldier_bot_is_flying(u8 *);
extern f32 soldier_bot_distance_to_point(u8 *, GatlingVec4 *);
extern s32 soldier_bot_point_in_close_range(u8 *, GatlingVec4 *);
extern s32 soldier_bot_can_fire(u8 *);
extern void soldier_bot_claim_fire_turn(u8 *);
extern void soldier_bot_release_fire_turn(u8 *);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);
extern s32 soldier_bot_no_ally_in_line_of_fire(u8 *);
extern void soldier_bot_start_move_anim_us(struct Moby *);
extern s32 soldier_bot_update_common_us(u8 *);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void soldier_bot_destroy(u8 *, s32);
extern void moby_remove_us(u8 *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 func_003883C8_00355090(void *);
extern s32 func_00388398_00355090(void *);
extern s32 func_L01_00459F10_00355090(void *, void *);
extern s32 func_L05_00354DA0_00355090(u8 *, vu0_v4 *);
extern void moby_set_state(void *, s32, s32);
extern void teleport_fade_start(struct Moby *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern s32 moby_state_entered(struct Moby *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern void walker_set_path(struct Moby *, struct Hero *, s32, s32);
extern s32 map_path_start_by_index(struct Moby *, s32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern s32 walker_turn_towards_point(struct Moby *, void *);
extern void walker_turn_towards_direction(struct Moby *, void *);
extern s32 rand_below_us(s32);
extern struct DamageRecord *moby_damage_record_us(struct Moby *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step_us(struct Moby *, f32, f32, f32);
extern f32 moby_anim_frame_number(struct Moby *);
extern void walker_step_in_place(struct Moby *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_distance_us(void *, void *);
extern s32 walker_step_facing_point(struct Moby *, void *);
extern void walker_step(struct Moby *, void *, f32);
extern f32 angle_between_us(f32, f32);
extern void walker_turn_towards(struct Moby *, f32);
extern f32 rand_range_us(f32, f32);
extern void nav_goal_set_moby(struct Moby *, struct Moby *, u8 *);
extern void nav_goal_update_us(struct Moby *, u8 *, s32, s32);
extern void walker_step_weaving(struct Moby *, u8 *, f32);
extern s32 soldier_bot_target_ahead(struct Moby *);
extern s32 soldier_bot_path_clear_high(struct Moby *);
extern s32 soldier_bot_path_clear_low(struct Moby *);
extern s32 soldier_bot_is_in_flight_anim(void *);
extern void nav_goal_set_point(struct Moby *, GatlingVec4 *, u8 *);
extern f32 dist2_xy(void *, void *);
extern void soldier_bot_pick_move_mode(struct Moby *);
extern f32 soldier_bot_point_distance(struct Moby *, GatlingVec4 *, GatlingVec4 *);
extern void soldier_bot_fire_us(u8 *);
extern s32 moby_is_point_in_front(u8 *, void *);
extern s32 soldier_bot_is_in_landing_anim(void *);
extern s32 camera_scripted_cond(struct Moby *);
extern f32 soldier_bot_distance_to_moby(struct Moby *, struct Moby *);
extern void moby_point_position_us(s32, s32, void *);
extern void vec_scale_us(void *, void *, f32);
extern void ball_damage_pushed(struct Moby *, f32, GatlingVec4 *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_torso_place_us(void *);
extern void soldier_bot_frame_end(u8 *);

extern s32 D_L05_001D6694_00355090;
extern s32 level_current_us;
extern s32 D_L05_001DBC20_00355090;
extern s32 D_L05_001DF740_00355090;
extern u8 *D_L05_001DFC1C_00355090;
extern SplinePath *D_L05_0021EE00_00355090[];
extern u8 *D_L05_001DF84C_00355090;
extern MapCuboid *D_L05_001DFD00_00355090;

typedef struct {
    /* 0x000 */ u8 pad_00[0x220];
    /* 0x220 */ vu0_q unk_220;
    /* 0x230 */ u8 pad_230[0x120];
    /* 0x350 */ vu0_q unk_350;
} SoldierBotUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 *unk_40;
} SoldierBotUpdateDataView;



/* Per-frame update of the Soldier Bot: its legs (this moby) and torso (pvars +0x3EC). Handles
   hiding and damage, alerting and shooting, the state machine that walks or flies it along paths
   and cuboids, then places the torso. */
void soldier_bot_update_us(struct Moby *m) {
    struct SoldierBotVars *pv;
    s32 f;
    GatlingVec4 sp10;
    GatlingVec4 sp20;
    GatlingVec4 sp30;
    GatlingVec4 sp40;
    GatlingVec4 sp50;
    GatlingVec4 sp60;

    pv = m->pvar;
    if ((pv->waiting != 0) && ((*(u8 *)&m->mode_flags ^ 1) & 1)) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        if ((pv != 0) && (pv->torso != 0)) {
            pv->torso->mode_flags |= 0x41;
            pv->torso->mode_flags &= 0xEFFF;
            pv->torso->collision = 0;
            moby_sounds_stop(pv->torso, 1);
            pv->torso->mode_flags |= 4;
            pv->torso->mode_flags |= 2;
        }
    }
    if (soldier_bot_update_common_us((u8 *)m) != 0) {
        return;
    }
    if (D_L05_001D6694_00355090 == 2) {
        if ((*(u8 *)&m->mode_flags ^ 1) & 1) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            pv->torso->mode_flags |= 0x41;
            pv->torso->mode_flags &= 0xEFFF;
            pv->torso->collision = 0;
            moby_sounds_stop(pv->torso, 1);
            pv->cutscene_hidden = 1;
        }
        return;
    }
    if (pv->cutscene_hidden != 0) {
        m->mode_flags &= 0xFFBE;
        m->mode_flags |= m->pclass->mode_flags & 0x1000;
        m->collision = m->pclass->collision;
        pv->torso->mode_flags &= 0xFFBE;
        pv->torso->mode_flags |= pv->torso->pclass->mode_flags & 0x1000;
        pv->torso->collision = pv->torso->pclass->collision;
        pv->cutscene_hidden = 0;
    }
    if (pv->delayed != 0) {
        m->mode_flags |= 0x100;
    }
    if (pv->damage.health <= 0.0f) {
        moby_play_sound_us(5, 0, m);
        soldier_bot_destroy((u8 *)m, 0);
        moby_remove_us((u8 *)m);
        return;
    }
    if ((*(u8 *)&m->mode_flags ^ 1) & 1) {
        D_L05_001DBC20_00355090 |= 1;
        if (m->collision == 0) {
            m->collision = m->pclass->collision;
            m->mode_flags |= 0x1000;
        }
    }
    switch (m->behavior) {
    case 0:
        if ((moby_substate_entered(m) != 0) && (pv->alert_delay == 0)) {
            if (!((pv->waiting != 0) && (pv->appear_timer < 0))) {
                pv->alert_delay = rand_int_us(0, 0x1E);
            }
            if (level_current_us != 0x11) {
                pv->appear_timer = 0;
            }
        }
        if ((pv->target_seen == 1) && (func_003883C8_00355090((u8 *)&pv->alert_delay) != 0)) {
            if (pv->waiting != 0) {
                if (pv->appear_timer >= 0) {
                    m->behavior = 1;
                    break;
                }
                m->mode_flags &= 0xFFBE;
                m->mode_flags |= m->pclass->mode_flags & 0x1000;
                m->collision = m->pclass->collision;
                pv->torso->mode_flags &= 0xFFBE;
                pv->torso->mode_flags |= pv->torso->pclass->mode_flags & 0x1000;
                pv->torso->collision = pv->torso->pclass->collision;
                pv->waiting = 0;
            }
            pv->torso->mode_flags &= 0xFFFD;
            pv->torso->mode_flags &= 0xFFFB;
            moby_set_state(m, 0xA, 2);
        }
        break;
    case 1:
        if (pv->waiting != 0) {
            if (func_00388398_00355090((u8 *)&pv->appear_timer) != 0) {
                teleport_fade_start(m, (u8 *)&m->position, (u8 *)&m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->torso, (u8 *)&pv->torso->position, (u8 *)&pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->waiting = 0;
                moby_set_state(m, 0xA, 2);
            }
        } else if (pv->target_seen == 1) {
            moby_set_state(m, 0xA, 2);
        } else if (func_00388398_00355090((u8 *)&pv->lose_timer) != 0) {
            moby_set_state(m, 1, 0);
        }
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            pv->torso->mode_flags &= 0xFFFD;
            pv->torso->mode_flags &= 0xFFFB;
            pv->torso->mode_flags &= 0xFFFE;
            pv->torso->mode_flags &= 0xFFBF;
            m->mode_flags &= 0xFFBA;
        } else if ((pv->target_seen != 1) && (pv->move_mode != 2)) {
            moby_set_state(m, 1, 1);
            soldier_bot_anim_blend(m, 8, 0, 10);
            pv->lose_timer = rand_int_us(0x244, 0x258);
            soldier_bot_release_fire_turn((u8 *)m);
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0) {
            soldier_bot_release_fire_turn((u8 *)m);
            if ((m->prev_seq == 0x10) || (m->cur_seq == 0x10)) {
                m->anim_speed = 2.0f;
                pv->torso->anim_speed = 2.0f;
            }
            moby_play_sound_us(7, 0, m);
        }
        {
            s32 r = enemy_knockback_update(m, (u8 *)&pv->reaction);
            if (pv->damage.health <= 0.0f) {
                soldier_bot_destroy((u8 *)m, 0);
                moby_play_sound_us(5, 0, m);
                moby_remove_us((u8 *)m);
                return;
            }
            if (r & 2) {
                m->anim_speed = 1.0f;
                pv->torso->anim_speed = 1.0f;
                moby_set_state(m, 0xA, 2);
                if ((soldier_bot_is_flying((u8 *)m) == 0) && (soldier_bot_point_in_close_range((u8 *)m, (GatlingVec4 *)((u8 *)&pv->aim_point)) != 0)) {
                    moby_set_state(m, 0x10, -1);
                    soldier_bot_anim_blend(m, 0xF, 3, 3);
                }
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    switch (m->state) {
    case 1:
        if (moby_state_entered(m) != 0) {
            u8 a;
            u8 b;
            pv->torso->state = 4;
            walker_set_params(m, 0.008333333768f, 0.04333333299f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
            a = 0;
            b = 0;
            if ((pv->patrol_path != -1) && (m->behavior == 0)) {
                SplinePath *p;
                f32 d;
                u8 c;
                if (pv->flying != 0) {
                    a = 0x13;
                    b = 2;
                    pv->walker.flags |= 0x414;
                } else {
                    a = 4;
                    b = 4;
                }
                p = D_L05_0021EE00_00355090[pv->patrol_path];
                sp10.q = *(vu0_q *)p->points;
                d = soldier_bot_distance_to_point((u8 *)m, &sp10);
                sp20.q = ((vu0_q *)p)[p->count];
                {
                    s32 t = soldier_bot_distance_to_point((u8 *)m, &sp20) < d;
                    c = t;
                }
                if (c) {
                    walker_set_path(m, p, 0, p->count - 1);
                } else {
                    walker_set_path(m, p, p->count - 1, 0);
                }
            } else {
                if (m->behavior != 0) {
                    a = 2;
                    b = 2;
                }
                if (pv->flying != 0) {
                    b = 2;
                }
                if (m->prev_seq == 9) {
                    b = 8;
                    a = 8;
                } else if (m->prev_seq == 0xD) {
                    b = 0xC;
                    a = 0xC;
                } else if (pv->torso->prev_seq == 9) {
                    a = 8;
                    b = 8;
                } else if (((pv->torso->prev_seq == 8) || (pv->torso->prev_seq == 0xC)) && (m->prev_seq != 0xFF)) {
                    b = pv->torso->prev_seq;
                    a = m->prev_seq;
                }
                if (pv->flying != 0) {
                    pv->walker.flags |= 0x414;
                    a = 0x13;
                }
            }
            if ((b == 8) || (b == 0xC)) {
                pv->torso->state = 0;
            }
            if (m->cur_seq != a) {
                moby_anim_blend_us(m, a, 0, 10);
            }
            if (pv->torso->cur_seq != b) {
                moby_anim_blend_us(pv->torso, b, 0, 10);
            }
        }
        if ((pv->patrol_path != -1) && (m->behavior == 0)) {
            s32 r;
            if (pv->delayed != 0) {
                r = map_path_start_by_index(m, pv->patrol_path);
            } else {
                r = walker_follow_path_by_index(m, pv->patrol_path);
            }
            if (r != 0) {
                moby_set_state(m, 1, -1);
            } else if (soldier_bot_is_flying((u8 *)m) != 0) {
                walker_turn_towards_point(m, &D_L05_0021EE00_00355090[pv->patrol_path]->points[pv->walker.path_point]);
            }
        } else if (rand_below_us(0x12C) == 0) {
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            pv->torso->state = 4;
            if (soldier_bot_is_flying((u8 *)m) != 0) {
                moby_anim_blend_us(pv->torso, 3, 0, 15);
            } else if (m->behavior == 0) {
                soldier_bot_anim_blend(m, 1, 0, 10);
            } else {
                soldier_bot_anim_blend(m, 3, 0, 10);
            }
        }
        if (pv->torso->anim_flags & 2) {
            moby_set_state(m, m->prev_state, -1);
        }
        break;
    case 3:
        if ((pv->waiting != 0) && ((*(u8 *)&m->mode_flags ^ 1) & 1)) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            pv->torso->mode_flags |= 0x41;
            pv->torso->mode_flags &= 0xEFFF;
            pv->torso->collision = 0;
            moby_sounds_stop(pv->torso, 1);
            pv->torso->mode_flags |= 2;
            pv->torso->mode_flags |= 4;
        }
        pv->torso->state = 0x10;
        if (D_L05_001DF740_00355090 >= 3) {
            struct Moby *t = (struct Moby *)(D_L05_001DFC1C_00355090 + pv->wait_moby * 0x100);
            struct DamageRecord *hp = moby_damage_record_us(t);
            if ((t == 0) || (t->state == 0xFE) || (t->state == 0xFD) || ((hp != 0) && (hp->health <= 0.0f))) {
                *(vu0_q *)&pv->goal = *(vu0_q *)&((struct Moby *)(D_L05_001DFC1C_00355090 + pv->wait_moby * 0x100))->position;
                if (func_00388398_00355090((u8 *)&pv->appear_timer) != 0) {
                    pv->waiting = 0;
                    pv->wait_moby = -1;
                    moby_set_state(m, 1, 0);
                    teleport_fade_start(m, (u8 *)&m->position, (u8 *)&m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                    teleport_fade_start(pv->torso, (u8 *)&pv->torso->position, (u8 *)&pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                    pv->torso->mode_flags |= 2;
                    pv->torso->mode_flags |= 4;
                }
            }
        }
        break;
    case 4:
        pv->torso->state = 0x10;
        if ((D_L05_001DF740_00355090 >= 3) && (moby_group_count(pv->wait_group, -1, 1) == 0)) {
            if (func_00388398_00355090((u8 *)&pv->appear_timer) != 0) {
                pv->waiting = 0;
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, (u8 *)&m->position, (u8 *)&m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->torso, (u8 *)&pv->torso->position, (u8 *)&pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->torso->mode_flags |= 2;
                pv->torso->mode_flags |= 4;
            }
        }
        break;
    case 5:
        pv->torso->state = 0x10;
        if (moby_state_entered(m) != 0) {
            pv->step = 0;
        }
        if (D_L05_001DF740_00355090 >= 3) {
            if (pv->step == 0) {
                if (pv->group_left > 0) {
                    pv->step = 1;
                    if (m->group != 0xFF) {
                        s16 *q = ((s16 **)D_L05_0021DB60_00355090)[m->group];
                        while ((m->group != 0xFF) && (m->group <= D_L05_001DFC58_00355090) && (q != 0)
                               && ((q[-1] >= 0) || (q == ((s16 **)D_L05_0021DB60_00355090)[m->group]))) {
                            struct Moby *e = (struct Moby *)(D_L05_001DFC1C_00355090 + ((*q & 0x7FFF) << 8));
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
                if (pv->step == 0) {
                    break;
                }
            }
            if (func_00388398_00355090((u8 *)&pv->appear_timer) != 0) {
                pv->waiting = 0;
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, (u8 *)&m->position, (u8 *)&m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->torso, (u8 *)&pv->torso->position, (u8 *)&pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->torso->mode_flags |= 2;
                pv->torso->mode_flags |= 4;
            }
        }
        break;
    case 7:
        pv->torso->state = 0x10;
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->reaction.light_hit_share = 2.0f;
            pv->reaction.heavy_hit_share = 2.0f;
        }
        if (pv->grow < 1.0f) {
            pv->grow += 0.0150000006f;
            if (pv->grow > 1.0f) {
                pv->grow = 1.0f;
            }
            m->scale = m->pclass->scale * pv->grow;
            pv->torso->scale = pv->torso->pclass->scale * pv->grow;
        }
        if (pv->deployer != 0) {
            pv->deployer->collision = 0;
        }
        if ((walker_jump_step_us(m, 1.0f, 5.0f, 11.0f) != 0) || (moby_anim_frame_number(m) > 20.0f)) {
            m->anim_speed = 1.0f;
            pv->torso->anim_speed = 1.0f;
            walker_step_in_place(m);
            pv->reaction.heavy_hit_share = 0.5f;
            pv->reaction.light_hit_share = 0.2f;
            if (pv->unk_3BA != 0) {
                moby_set_state(m, 9, 5);
                soldier_bot_anim_blend(m, 4, 0, 10);
            } else {
                moby_set_state(m, 1, 0);
                soldier_bot_anim_blend(m, 0, 0, 10);
            }
        } else if (pv->torso != 0) {
            pv->torso->anim_speed = m->anim_speed;
        }
        if (pv->deployer != 0) {
            pv->deployer->collision = pv->deployer->pclass->collision;
        }
        break;
    case 9:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.008333333768f, 0.04333333299f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
        }
        if (vec_distance_xy_us((u8 *)&m->position, (u8 *)&pv->start_point) > 0.5f) {
            walker_step_facing_point(m, (u8 *)&pv->start_point);
        } else {
            walker_step(m, (u8 *)&pv->start_point, pv->start_yaw);
        }
        if (pv->target_seen == 1) {
            moby_set_state(m, 0xA, 2);
        } else if (vec_distance_xy_us((u8 *)&m->position, (u8 *)&pv->start_point) <= pv->walker.stop_distance) {
            if (pv->walker.turn_limit < fabs_asm(angle_between_us(m->rotation.z, pv->start_yaw))) {
                walker_turn_towards(m, pv->start_yaw);
            } else {
                walker_set_params(m, 0.008333333768f, 0.125f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
                moby_set_state(m, 1, 0);
                soldier_bot_anim_blend(m, 0, 0, 10);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            f32 a;
            m->pending_flags &= 0xFE;
            if (pv->legs_and_torso != 0) {
                walker_set_params(m, 0.008333333768f, 0.04333333299f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
            } else if (soldier_bot_is_flying((u8 *)m) != 0) {
                walker_set_params(m, 0.008333333768f, 0.125f, (DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
            } else {
                walker_set_params(m, 0.008333333768f, 0.125f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
            }
            pv->step = 0;
            a = rand_range_us(5.0f, 10.0f) * DEG_TO_RAD(1.0f);
            if (rand_below_us(2) != 0) {
                a = -a;
            }
            pv->weave_yaw = a;
        }
        switch (*(u32 *)&pv->move_mode) {
        case 0:
            {
                if (moby_state_entered(m) != 0) {
                    pv->torso->state = 4;
                    soldier_bot_start_move_anim_us((struct Moby *)m);
                    nav_goal_set_moby(m, pv->target, (u8 *)&pv->nav_goal.waypoint.x);
                }
                if (pv->target != pv->nav_goal.goal_moby) {
                    nav_goal_set_moby(m, pv->target, (u8 *)&pv->nav_goal.waypoint.x);
                }
                nav_goal_update_us(m, (u8 *)&pv->nav_goal.waypoint.x, 0, 0);
                walker_step_weaving(m, (u8 *)&pv->nav_goal.waypoint.x, pv->weave_yaw);
                if ((soldier_bot_target_ahead(m) != 0) && (m->state_time >= 0x3D)
                    && ((m->state_time >= 0x79) || (rand_below_us(0x3C) == 0)) && (soldier_bot_path_clear_high(m) != 0)) {
                    if (soldier_bot_no_ally_in_line_of_fire((u8 *)m) != 0) {
                        moby_set_state(m, 0xB, -1);
                    }
                }
            }
            break;
        case 1:
            if (moby_state_entered(m) != 0) {
                s16 s;
                pv->torso->state = 4;
                s = pv->legs_and_torso;
                pv->legs_and_torso = 0;
                walker_set_params(m, 0.008333333768f, 0.125f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
                soldier_bot_start_move_anim_us((struct Moby *)m);
                pv->legs_and_torso = s;
                if (pv->delayed == 0) {
                    nav_goal_set_moby(m, pv->target, (u8 *)&pv->nav_goal.waypoint.x);
                }
            }
            if (pv->delayed != 0) {
                walker_frame_move_to(m, (u8 *)&pv->target->position);
            } else {
                u8 *r = (u8 *)&pv->nav_goal.waypoint.x;
                if (pv->target != pv->nav_goal.goal_moby) {
                    nav_goal_set_moby(m, pv->target, r);
                }
                nav_goal_update_us(m, r, 0, 0);
                walker_step_weaving(m, r, pv->weave_yaw);
            }
            break;
        case 4:
            sp10.q = *(vu0_q *)&pv->goal;
            if (soldier_bot_distance_to_point((u8 *)m, &sp10) < 0.75f) {
                pv->torso->state = 1;
                if ((soldier_bot_is_flying((u8 *)m) == 0) && (soldier_bot_path_clear_low(m) == 0)) {
                    moby_set_state(m, 0xD, -1);
                } else {
                    moby_set_state(m, 0xB, -1);
                }
                if (soldier_bot_is_flying((u8 *)m) == 0) {
                    *(s32 *)&m->anim_speed = 0;
                }
                *(s32 *)&pv->torso->anim_speed = 0;
                pv->shots = 0;
            } else {
                s32 r;
                if (moby_state_entered(m) != 0) {
                    pv->torso->state = 4;
                    soldier_bot_start_move_anim_us((struct Moby *)m);
                    if (pv->delayed == 0) {
                        sp20.q = *(vu0_q *)&pv->goal;
                        nav_goal_set_point(m, &sp20, (u8 *)&pv->nav_goal.waypoint.x);
                    }
                }
                if (pv->delayed != 0) {
                    r = func_L01_00459F10_00355090(m, (u8 *)&pv->goal);
                } else {
                    nav_goal_update_us(m, (u8 *)&pv->nav_goal.waypoint.x, 0, 0);
                    r = walker_step_facing_point(m, (u8 *)&pv->nav_goal.waypoint.x);
                    if (soldier_bot_is_flying((u8 *)m) != 0) {
                        if (pv->step != 0) {
                            walker_turn_towards_point(m, (u8 *)&pv->aim_point);
                        } else if (dist2_xy((u8 *)&m->position, (u8 *)&pv->goal) < 25.0f) {
                            vec_sub_ab(&sp20, (u8 *)&pv->aim_point, (u8 *)&pv->goal);
                            walker_turn_towards_direction(m, &sp20);
                        } else {
                            walker_turn_towards_point(m, (u8 *)&pv->goal);
                        }
                    }
                }
                if (r & 3) {
                    pv->walker.blocked_frames++;
                }
                if (pv->walker.blocked_frames > 0x3C) {
                    *(vu0_q *)&pv->goal = *(vu0_q *)&m->position;
                }
            }
            break;
        case 3:
            {
                s32 r;
                if (moby_state_entered(m) != 0) {
                    SplinePath *p;
                    pv->torso->state = 4;
                    soldier_bot_start_move_anim_us((struct Moby *)m);
                    p = D_L05_0021EE00_00355090[pv->attack_path];
                    if (pv->mode_done != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = *(vu0_q *)p->points;
                        d = soldier_bot_distance_to_point((u8 *)m, &sp10);
                        sp20.q = ((vu0_q *)p)[p->count];
                        {
                            s32 t = soldier_bot_distance_to_point((u8 *)m, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->attack_path], 0, p->count - 1);
                        } else {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->attack_path], p->count - 1, 0);
                        }
                        pv->mode_done = 0;
                    }
                }
                if (pv->delayed != 0) {
                    r = map_path_start_by_index(m, pv->attack_path);
                } else {
                    r = walker_follow_path_by_index(m, pv->attack_path);
                }
                if (soldier_bot_is_flying((u8 *)m) != 0) {
                    struct SoldierBotRecord3 *pf = (struct SoldierBotRecord3 *)((u8 *)&pv->walker.radius);
                    if (pv->step != 0) {
                        walker_turn_towards_point(m, (u8 *)&pv->aim_point);
                    } else if (dist2_xy((u8 *)&m->position, &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8]) < 25.0f) {
                        if (pf->unk_C8 > pf->unk_CA) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8 - 1], &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8]);
                        } else if (pf->unk_CA > pf->unk_C8) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8 + 1], &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8]);
                        } else {
                            vec_sub_ab(&sp10, (u8 *)&pv->aim_point, &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8]);
                        }
                        walker_turn_towards_direction(m, &sp10);
                    } else {
                        walker_turn_towards_point(m, &D_L05_0021EE00_00355090[pv->attack_path]->points[pf->unk_C8]);
                    }
                }
                if (r != 0) {
                    pv->shots = 0;
                    pv->mode_done = 1;
                    if (soldier_bot_path_clear_high(m) != 0) {
                        if ((soldier_bot_is_flying((u8 *)m) == 0) && (soldier_bot_path_clear_low(m) == 0)) {
                            moby_set_state(m, 0xD, -1);
                        } else {
                            moby_set_state(m, 0xB, -1);
                        }
                    } else {
                        moby_set_state(m, 0xA, -1);
                    }
                }
            }
            break;
        case 2:
            {
                s32 r;
                if (moby_state_entered(m) != 0) {
                    SplinePath *p;
                    pv->torso->state = 4;
                    if ((pv->unk_3F8 != 0) && (soldier_bot_is_flying((u8 *)m) == 0) && (pv->flying == 0)) {
                        moby_set_state(m, 0x11, -1);
                    } else {
                        soldier_bot_start_move_anim_us((struct Moby *)m);
                    }
                    p = D_L05_0021EE00_00355090[pv->enter_path];
                    if (soldier_bot_is_flying((u8 *)m) != 0) {
                        walker_set_params(m, 0.008333333768f, pv->enter_speed * NTSC_FRAME_TIME, (DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
                    }
                    if (pv->mode_done != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = *(vu0_q *)p->points;
                        d = soldier_bot_distance_to_point((u8 *)m, &sp10);
                        sp20.q = ((vu0_q *)p)[p->count];
                        {
                            s32 t = soldier_bot_distance_to_point((u8 *)m, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->enter_path], 0, p->count - 1);
                        } else {
                            walker_set_path(m, D_L05_0021EE00_00355090[pv->enter_path], p->count - 1, 0);
                        }
                        pv->mode_done = 0;
                    }
                }
                if (pv->delayed != 0) {
                    r = map_path_start_by_index(m, pv->enter_path);
                } else {
                    r = walker_follow_path_by_index(m, pv->enter_path);
                }
                if (soldier_bot_is_flying((u8 *)m) != 0) {
                    struct SoldierBotRecord3 *pf = (struct SoldierBotRecord3 *)((u8 *)&pv->walker.radius);
                    if (pv->step != 0) {
                        walker_turn_towards_point(m, (u8 *)&pv->aim_point);
                    } else if (dist2_xy((u8 *)&m->position, &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8]) < 25.0f) {
                        if (pf->unk_C8 > pf->unk_CA) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8 - 1], &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8]);
                        } else if (pf->unk_CA > pf->unk_C8) {
                            vec_sub_ab(&sp10, &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8 + 1], &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8]);
                        } else {
                            vec_sub_ab(&sp10, (u8 *)&pv->aim_point, &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8]);
                        }
                        walker_turn_towards_direction(m, &sp10);
                    } else {
                        walker_turn_towards_point(m, &D_L05_0021EE00_00355090[pv->enter_path]->points[pf->unk_C8]);
                    }
                }
                if (r != 0) {
                    pv->mode_done = 1;
                    pv->enter_path = -1;
                    if (pv->unk_40C != 0) {
                        pv->legs_and_torso = 0;
                    }
                    soldier_bot_pick_move_mode(m);
                    moby_set_state(m, 0xA, 2);
                    if ((pv->unk_3F8 != 0) && (pv->flying == 0)) {
                        moby_set_state(m, 0x12, -1);
                    }
                }
            }
            break;
        case 5:
            if (moby_state_entered(m) != 0) {
                pv->torso->state = 4;
                soldier_bot_start_move_anim_us((struct Moby *)m);
                if (pv->area != -1) {
                    if ((((Zones *)D_L05_001DF84C_00355090)->a[pv->area].n != 0) && (pv->mode_done != 0)) {
                        s32 k;
                        pv->mode_done = 0;
                        *(vu0_q *)&((SoldierBotUpdateData *)(u8 *)pv)->unk_350 = *(vu0_q *)&((Cuboid *)((u8 *)D_L05_001DFD00_00355090 + (*((SoldierBotUpdateDataView *)(D_L05_001DF84C_00355090 + pv->area * 0x30))->unk_40 << 7)))->position;
                        for (k = 0; k < ((Zones *)D_L05_001DF84C_00355090)->a[pv->area].n; k++) {
                            MapCuboid *s = &D_L05_001DFD00_00355090[(((SoldierBotUpdateDataView *)(D_L05_001DF84C_00355090 + pv->area * 0x30))->unk_40)[k]];
                            f32 d;
                            u8 c;
                            sp10.q = s->pos;
                            sp20.q = *(vu0_q *)&pv->aim_point;
                            d = soldier_bot_point_distance(m, &sp10, &sp20);
                            sp30.q = *(vu0_q *)&pv->goal;
                            sp40.q = ((SoldierBotUpdateData *)(u8 *)pv)->unk_220;
                            {
                                s32 r = (soldier_bot_point_distance(m, &sp30, &sp40) < d)
                                    || (sp50.q = *(vu0_q *)&pv->goal, soldier_bot_distance_to_point((u8 *)m, &sp50) < 2.0f);
                                c = r;
                            }
                            if (c) {
                                sp60.q = s->pos;
                                if (soldier_bot_distance_to_point((u8 *)m, &sp60) > 2.0f) {
                                    *(vu0_q *)&pv->goal = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_is_flying((u8 *)m) != 0) {
                if (vec_distance_us((u8 *)&m->position, (u8 *)&pv->goal) < 1.0f) {
                    pv->shots = 0;
                    pv->mode_done = 1;
                    if (soldier_bot_path_clear_high(m) != 0) {
                        moby_set_state(m, 0xB, -1);
                    } else {
                        moby_set_state(m, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(m, (u8 *)&pv->goal);
                    if (soldier_bot_is_flying((u8 *)m) != 0) {
                        if (pv->step != 0) {
                            walker_turn_towards_point(m, (u8 *)&pv->aim_point);
                        } else if (dist2_xy((u8 *)&m->position, (u8 *)&pv->goal) < 25.0f) {
                            vec_sub_ab(&sp10, (u8 *)&pv->aim_point, (u8 *)&pv->goal);
                            walker_turn_towards_direction(m, &sp10);
                        } else {
                            walker_turn_towards_point(m, (u8 *)&pv->goal);
                        }
                    }
                }
            } else if (vec_distance_xy_us((u8 *)&m->position, (u8 *)&pv->goal) < 1.0f) {
                pv->shots = 0;
                pv->mode_done = 1;
                if (soldier_bot_path_clear_high(m) != 0) {
                    if (soldier_bot_path_clear_low(m) == 0) {
                        moby_set_state(m, 0xD, -1);
                    } else {
                        moby_set_state(m, 0xB, -1);
                    }
                } else {
                    moby_set_state(m, 0xA, -1);
                }
            } else if (pv->delayed != 0) {
                walker_frame_move_to(m, (u8 *)&pv->goal);
            } else {
                walker_step_facing_point(m, (u8 *)&pv->goal);
            }
            break;
        }
        if (pv->fires_on_the_move != 0) {
            if ((pv->torso->anim_flags & 2) && (pv->step == 0) && (soldier_bot_target_ahead(m) != 0)) {
                if ((soldier_bot_can_fire((u8 *)m) != 0) && (soldier_bot_path_clear_high(m) != 0)) {
                    pv->torso->state = 3;
                    soldier_bot_claim_fire_turn((u8 *)m);
                    moby_anim_blend_us(pv->torso, 7, 0, 5);
                    pv->torso->anim_speed = 2.0f;
                    pv->step = 1;
                    pv->shots = 0;
                }
            } else if ((pv->step == 1) && (pv->torso->anim_flags & 2)) {
                {
                    pv->torso->state = 3;
                    moby_anim_blend_us(pv->torso, 8, 0, 0);
                    pv->torso->anim_speed = 2.0f;
                    pv->step = 2;
                    soldier_bot_fire_us((u8 *)m);
                }
            } else if ((pv->step == 2) && (pv->torso->anim_flags & 2)) {
                {
                    pv->torso->state = 3;
                    pv->shots++;
                    if (pv->shots >= 3) {
                        pv->torso->state = 4;
                        pv->shots = 0;
                        if (soldier_bot_is_flying((u8 *)m) != 0) {
                            moby_anim_blend_us(pv->torso, 2, 0, 15);
                        } else if (pv->legs_and_torso != 0) {
                            moby_anim_blend_us(pv->torso, 5, 0, 15);
                        } else {
                            moby_anim_blend_us(pv->torso, 6, 0, 15);
                        }
                        pv->torso->anim_speed = 1.0f;
                        pv->step = 3;
                    } else {
                        soldier_bot_fire_us((u8 *)m);
                    }
                }
            } else if ((pv->step == 3) && (pv->torso->anim_flags & 2)) {
                {
                    pv->step = 0;
                    soldier_bot_release_fire_turn((u8 *)m);
                }
            }
        }
        if ((soldier_bot_is_flying((u8 *)m) == 0) && (soldier_bot_point_in_close_range((u8 *)m, (GatlingVec4 *)((u8 *)&pv->aim_point)) != 0)) {
            moby_set_state(m, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            if (soldier_bot_is_flying((u8 *)m) != 0) {
                moby_anim_blend_us(pv->torso, 8, 0, 20);
            } else if ((pv->torso->prev_seq != 8) && (pv->torso->prev_seq != 0xC)
                       && (moby_is_point_in_front((u8 *)m, (u8 *)&pv->aim_point) == 0)) {
                if (soldier_bot_is_in_flight_anim(m) != 0) {
                    soldier_bot_anim_blend(m, 0xE, 0, 10);
                } else if (soldier_bot_path_clear_low(m) != 0) {
                    soldier_bot_anim_blend(m, 0xB, 0, 10);
                } else {
                    moby_set_state(m, 0xD, -1);
                    break;
                }
            } else {
                if (((soldier_bot_distance_to_moby(m, pv->target) < 8.0f) || (rand_below_us(2) != 0)) && (soldier_bot_path_clear_low(m) != 0)) {
                    if (soldier_bot_is_in_flight_anim(m) == 0) {
                        soldier_bot_anim_blend(m, 0xB, 0, 10);
                    } else {
                        if ((pv->torso->prev_seq != 8) && (pv->torso->prev_seq != 0xC)) {
                            moby_anim_blend_us(pv->torso, 7, 0, 10);
                        } else {
                            moby_anim_blend_us(pv->torso, 0xC, 0, 10);
                        }
                        moby_anim_blend_us(m, 0xC, 0, 10);
                    }
                } else if (soldier_bot_is_in_flight_anim(m) != 0) {
                    soldier_bot_anim_blend(m, 0xE, 0, 10);
                } else {
                    u8 c = pv->torso->prev_seq;
                    if (c != 8) {
                        soldier_bot_anim_blend(m, 7, 0, 10);
                    } else {
                        moby_anim_blend_us(pv->torso, 8, 0, 10);
                        if (m->prev_seq != c) {
                            moby_anim_blend_us(m, 7, 0, 10);
                        } else {
                            moby_anim_blend_us(m, 8, 0, 10);
                        }
                    }
                }
            }
        }
        if (soldier_bot_is_flying((u8 *)m) != 0) {
            walker_turn_towards_point(m, (u8 *)&pv->aim_point);
            pv->torso->state = 2;
        }
        if (soldier_bot_is_in_landing_anim(m) != 0) {
            sp10.q = *(vu0_q *)&pv->aim_point;
            func_L05_00354DA0_00355090((u8 *)m, (vu0_v4 *)&sp10);
            pv->torso->state = 0;
        } else {
            camera_scripted_cond(m);
            pv->torso->state = 1;
        }
        if (soldier_bot_is_flying((u8 *)m) != 0) {
            f = pv->torso->anim_flags & 2;
        } else {
            f = m->anim_flags & 2;
        }
        if (f != 0) {
            if (soldier_bot_is_in_flight_anim(m) != 0) {
                soldier_bot_anim_blend(m, 0xC, 0, 0);
            } else {
                moby_anim_blend_us(pv->torso, 8, 0, 0);
                if (soldier_bot_is_flying((u8 *)m) == 0) {
                    moby_anim_blend_us(m, 8, 0, 0);
                }
            }
            moby_set_state(m, 0xC, -1);
        }
        break;
    case 12:
        {
            pv->torso->state = 3;
            pv->shots = 0;
            if (soldier_bot_is_flying((u8 *)m) != 0) {
                walker_turn_towards_point(m, (u8 *)&pv->aim_point);
            }
            if (moby_is_point_in_front((u8 *)m, (u8 *)&pv->aim_point) == 0) {
                sp10.q = *(vu0_q *)&pv->aim_point;
                func_L05_00354DA0_00355090((u8 *)m, (vu0_v4 *)&sp10);
            } else {
                camera_scripted_cond(m);
            }
            if ((soldier_bot_is_flying((u8 *)m) == 0) && (soldier_bot_point_in_close_range((u8 *)m, (GatlingVec4 *)((u8 *)&pv->aim_point)) != 0)) {
                moby_set_state(m, 0x10, -1);
                break;
            }
            if ((m->state_time >= 0x4C) && (soldier_bot_can_fire((u8 *)m) != 0)) {
                moby_set_state(m, 0xE, -1);
                soldier_bot_claim_fire_turn((u8 *)m);
                break;
            }
            if ((m->state_time < 0x12D) && (soldier_bot_target_ahead(m) != 0)) {
                break;
            }
            if (pv->move_mode == 4) {
                sp10.q = *(vu0_q *)&pv->goal;
                if (0.75f < soldier_bot_distance_to_point((u8 *)m, &sp10)) {
                    moby_set_state(m, 0xA, -1);
                } else {
                    moby_set_state(m, 0xB, -1);
                }
            } else {
                moby_set_state(m, 0xA, -1);
            }
            pv->alerted = 0;
            soldier_bot_release_fire_turn((u8 *)m);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            pv->torso->state = 4;
            if (soldier_bot_is_in_flight_anim(m) == 0) {
                pv->step = 0;
                moby_anim_blend_us(m, 0xB, 0, 10);
                moby_anim_blend_us(pv->torso, 2, 0, 10);
            } else {
                pv->step = 1;
                moby_anim_blend_us(m, 0xC, 0, 10);
                moby_anim_blend_us(pv->torso, 2, 0, 10);
            }
        }
        if ((soldier_bot_is_in_landing_anim(m) != 0) || (moby_is_point_in_front((u8 *)m, (u8 *)&pv->aim_point) == 0)) {
            sp10.q = *(vu0_q *)&pv->aim_point;
            func_L05_00354DA0_00355090((u8 *)m, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(m);
        }
        if ((pv->step == 0) && (m->anim_flags & 2)) {
            pv->step = 1;
            moby_anim_blend_us(m, 0xC, 0, 10);
            moby_anim_blend_us(pv->torso, 2, 0, 10);
        } else if ((pv->step == 1) && (m->state_time >= 0x79)) {
            if ((pv->damage.infected != 0) || ((m->class_byte == 0) && (soldier_bot_no_ally_in_line_of_fire((u8 *)m) != 0))) {
                soldier_bot_claim_fire_turn((u8 *)m);
                if ((soldier_bot_path_clear_low(m) != 0)
                    && ((vec_distance_xy_us((u8 *)&m->position, (u8 *)&pv->target->position) < 8.0f) || (rand_below_us(3) == 0))) {
                    moby_anim_blend_us(m, 0xC, 0, 10);
                    moby_anim_blend_us(pv->torso, 7, 0, 10);
                    pv->step = 3;
                } else {
                    moby_anim_blend_us(m, 0xE, 0, 10);
                    moby_anim_blend_us(pv->torso, 7, 0, 10);
                    pv->step = 3;
                }
            }
        } else if ((pv->step == 2) && (m->anim_flags & 2)) {
            {
                soldier_bot_anim_blend(m, 8, 0, 10);
                pv->step = 3;
                m->anim_speed = 1.0f;
                pv->torso->anim_speed = 1.0f;
            }
        } else if (pv->step == 3) {
            if ((m->anim_flags & 2) || (pv->torso->anim_flags & 2)) {
                if (soldier_bot_is_in_flight_anim(m) != 0) {
                    soldier_bot_anim_blend(m, 0xC, 0, 0);
                } else {
                    soldier_bot_anim_blend(m, 8, 0, 10);
                }
                moby_set_state(m, 0xC, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            pv->shots++;
            soldier_bot_fire_us((u8 *)m);
            if (soldier_bot_is_flying((u8 *)m) == 0) {
                if (soldier_bot_is_in_flight_anim(m) != 0) {
                    if (m->cur_seq != 0xD) {
                        moby_anim_blend_us(m, 0xD, 0, 0);
                    }
                } else if (m->cur_seq != 9) {
                    moby_anim_blend_us(m, 9, 0, 0);
                }
            }
            pv->torso->anim_speed = 12.0f;
            m->anim_speed = 12.0f;
            if (pv->shots == 5) {
                moby_anim_blend_us(pv->torso, 9, 0, 0);
                pv->torso->anim_speed = m->anim_speed = 1.0f;
            }
        }
        if (soldier_bot_is_flying((u8 *)m) != 0) {
            walker_turn_towards_point(m, (u8 *)&pv->aim_point);
            pv->torso->state = 0;
        } else {
            camera_scripted_cond(m);
        }
        if (soldier_bot_is_flying((u8 *)m) != 0) {
            f = pv->torso->anim_flags & 2;
        } else {
            f = m->anim_flags & 2;
        }
        if (f != 0) {
            if (pv->shots < 5) {
                moby_set_state(m, 0xE, -1);
                break;
            }
            soldier_bot_release_fire_turn((u8 *)m);
            pv->shots = 0;
            pv->alerted = 0;
            if (pv->move_mode == 4) {
                if (soldier_bot_is_flying((u8 *)m) != 0) {
                    moby_set_state(m, 0xC, -1);
                    moby_anim_blend_us(pv->torso, 8, 0, 3);
                } else if (soldier_bot_is_in_flight_anim(m) != 0) {
                    moby_set_state(m, 0xC, -1);
                    soldier_bot_anim_blend(m, 0xC, 0, 3);
                    break;
                } else {
                    soldier_bot_anim_blend(m, 8, 0, 3);
                    if (soldier_bot_path_clear_low(m) == 0) {
                        moby_set_state(m, 0xD, -1);
                    } else {
                        moby_set_state(m, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_is_flying((u8 *)m) != 0) {
                moby_anim_blend_us(pv->torso, 2, 0, 20);
            } else if (soldier_bot_is_in_flight_anim(m) != 0) {
                soldier_bot_anim_blend(m, 0xE, 0, 0);
            } else {
                soldier_bot_anim_blend(m, 0xA, 0, 0);
            }
            moby_set_state(m, 0xF, -1);
        }
        break;
    case 15:
        if (soldier_bot_is_flying((u8 *)m) != 0) {
            walker_turn_towards_point(m, (u8 *)&pv->aim_point);
            pv->torso->state = 0;
        } else if (soldier_bot_is_in_landing_anim(m) != 0) {
            sp10.q = *(vu0_q *)&pv->aim_point;
            func_L05_00354DA0_00355090((u8 *)m, (vu0_v4 *)&sp10);
        } else {
            camera_scripted_cond(m);
        }
        if (pv->torso->anim_flags & 2) {
            moby_set_state(m, 0xA, 2);
            if (soldier_bot_is_flying((u8 *)m) == 0) {
                *(s32 *)&m->anim_speed = 0;
            }
            *(s32 *)&pv->torso->anim_speed = 0;
        }
        break;
    case 16:
        if (moby_state_entered(m) != 0) {
            pv->torso->state = 0;
            walker_set_params(m, 0.008333333768f, 0.125f, (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
            nav_goal_set_moby(m, pv->target, (u8 *)&pv->nav_goal.waypoint.x);
            pv->step = 2;
            if ((m->prev_seq != 0xF) && (m->cur_seq != 0xF)) {
                soldier_bot_anim_blend(m, 0xF, 0, 3);
            }
            m->anim_speed = 2.0f;
            pv->torso->anim_speed = 2.0f;
        }
        if (pv->step == 0) {
            sp10.q = *(vu0_q *)&pv->aim_point;
            func_L05_00354DA0_00355090((u8 *)m, (vu0_v4 *)&sp10);
            if (m->anim_flags & 2) {
                sp10.q = *(vu0_q *)&pv->aim_point;
                if (soldier_bot_distance_to_point((u8 *)m, &sp10) <= 2.5f) {
                    pv->step = 2;
                    soldier_bot_anim_blend(m, 0xF, 0, 0);
                    m->anim_speed = 2.0f;
                    pv->torso->anim_speed = 2.0f;
                } else {
                    pv->step = 1;
                    soldier_bot_anim_blend(m, 6, 0, 0);
                }
            }
        } else if (pv->step == 1) {
            if (pv->delayed != 0) {
                walker_frame_move_to(m, (u8 *)&pv->target->position);
            } else {
                u8 *r = (u8 *)&pv->nav_goal.waypoint.x;
                if (pv->target != pv->nav_goal.goal_moby) {
                    nav_goal_set_moby(m, pv->target, r);
                }
                nav_goal_update_us(m, r, 0, 0);
                walker_step_facing_point(m, r);
            }
            sp10.q = *(vu0_q *)&pv->aim_point;
            if (soldier_bot_distance_to_point((u8 *)m, &sp10) <= 2.5f) {
                pv->step = 2;
                soldier_bot_anim_blend(m, 0xF, 0, 0);
                m->anim_speed = 2.0f;
                pv->torso->anim_speed = 2.0f;
            }
        } else if (pv->step == 2) {
            f32 a = moby_anim_frame_number(m);
            sp10.q = *(vu0_q *)&pv->aim_point;
            func_L05_00354DA0_00355090((u8 *)m, (vu0_v4 *)&sp10);
            if ((a > 15.0f) && (a < 20.0f)) {
                moby_point_position_us((s32)pv->torso, 0, &sp20);
                moby_point_position_us((s32)pv->torso, 1, &sp10);
                vec_add_ab(&sp30, &sp10, &sp20);
                vec_scale_us(&sp30, &sp30, 0.5f);
                ball_damage_pushed(m, 1.3f, &sp30, (pv->damage.infected != 0) ? 0x10001 : 1, (f32)pv->damage.damage2, 1.5f, 0, 1, 0);
            }
            if (pv->torso->anim_flags & 2) {
                if (m->prev_state == 0xE) {
                    m->prev_state = 0xF;
                } else if (m->prev_state == 0xC) {
                    m->prev_state = 0xB;
                }
                moby_set_state(m, m->prev_state, -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(m) != 0) {
            pv->torso->state = 4;
            moby_anim_blend_us(m, 0x12, 0, 10);
            moby_anim_blend_us(pv->torso, 2, 0, 10);
            pv->walker.flags |= 0x414;
        }
        camera_scripted_cond(m);
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, 0x13, 0, 10);
            moby_set_state(m, m->prev_state, -1);
        }
        break;
    case 18:
        if (moby_state_entered(m) != 0) {
            pv->torso->state = 4;
            moby_anim_blend_us(pv->torso, 2, 0, 10);
            pv->walker.flags &= ~0x414;
        }
        walker_step_in_place(m);
        if ((m->prev_seq != 0x14) && (m->cur_seq != 0x14)) {
            if ((m->position.z - pv->walker.ground_z) < 0.05f) {
                moby_anim_blend_us(m, 0x14, 0, 10);
            }
        } else if (m->anim_flags & 2) {
            moby_set_state(m, m->prev_state, -1);
            *(s32 *)&m->anim_speed = 0;
            *(s32 *)&pv->torso->anim_speed = 0;
        }
        break;
    }
    if ((soldier_bot_is_flying((u8 *)m) != 0) && (pv != 0) && (pv->torso != 0)) {
        pv->torso->state &= 0xFE;
    }
    soldier_bot_torso_place_us(m);
    soldier_bot_frame_end((u8 *)m);
}
/* localdecomp:end func_L05_00355090 */
