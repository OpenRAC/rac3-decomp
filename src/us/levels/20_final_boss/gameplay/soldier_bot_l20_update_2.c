#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "pvars/soldier_bot.h"
#include "structs/enemy.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_q pos;
    /* 0x40 */ u8 unk_40[0x40];
} Spot;
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);

/* localdecomp:start func_L20_003F9418 */
/*
 * `soldier_bot_l20_update_us`: a two-moby enemy's per-frame update on the final boss level (the
 * moby and its partner moby at pvar 0x3EC), a switch on the moby's mode (m+0x95: 0-5) and one on
 * its state (m+0x20: 1-18, with switch 3 on pvar 0x3E0 in state 10); 0.64 to `soldier_bot_update`,
 * whose helpers `soldier_bot_is_in_flight_anim`..00355DD8 it calls. Needs @ps2as on its file (the
 * inline lui/ori/mtc1 float constants), vu0.h's fabs_asm (state 9's abs.s) and the .extern size
 * hints for the $gp scalars. What mattered at the end: - no pos/tgt locals for m+0x10 and
 * pv+0x350/0x360: every use is the expression, and GCSE's reaching register for m+0x10 is retail's
 * $s6 in states 9 and 10 (state 9's addiu $v0 / move $a0 / move $s6 triple is that copy; a C local
 * gives one instruction less or the wrong register); - state 13's two animation calls each in
 * their own arm with the arm's tail (partner call, state store): retail cross-jumps the identical
 * tails, which a call falling through to a label (the scheduler's USE after it) prevents; - the
 * moby array indexed as SoldierBotL20UpdateRecord[] (sizeof 0x100), sp90 an array (its address recomputed per call),
 * state 18's two-statement clear, case 6's record tested through the full expression at each use
 * and the q[0x350] store through a raw u128 cast (retail reloads D_L20_001DFE4C_003F9418 after
 * it).
 */


extern void func_L01_0032FE90_003F9418(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void teleport_fade_start(struct Moby *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 soldier_bot_l20_update_common_us(struct Moby *);
extern void moby_remove_us(struct Moby *);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void soldier_bot_l20_remove(struct Moby *, s32);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 timer_tick_short_us(u8 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 moby_play_sound_us(s32, s32, struct Moby *);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern f32 soldier_bot_distance_to_moby(struct Moby *, struct Moby *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern f32 soldier_bot_distance_to_point(struct Moby *, vu0_q *);
extern f32 soldier_bot_point_distance(struct Moby *, vu0_q *, vu0_q *);
extern s32 soldier_bot_face_point(struct Moby *, vu0_q *);
extern void walker_set_path(struct Moby *, struct Hero *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern s32 map_path_start_by_index(struct Moby *, s32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern struct DamageRecord *moby_damage_record_us(struct Moby *);
extern s32 timer_tick_us(u8 *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step_us(struct Moby *, f32, f32, f32);
extern void walker_step_in_place(struct Moby *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_distance_us(void *, void *);
extern void walker_step_facing_point(struct Moby *, u8 *);
extern void walker_step(struct Moby *, u8 *, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern void walker_turn_towards(struct Moby *, f32);
extern void soldier_bot_l20_alert_group(struct Moby *);
extern void soldier_bot_l20_start_idle_anim_us(struct Moby *);
extern void nav_goal_set_moby(struct Moby *, struct Moby *, u8 *);
extern void nav_goal_update_us(struct Moby *, u8 *, s32, s32);
extern void walker_step_weaving(struct Moby *, u8 *, f32);
extern s32 soldier_bot_l20_target_ahead(struct Moby *);
extern s32 soldier_bot_path_clear_high(struct Moby *);
extern s32 soldier_bot_path_clear_low(struct Moby *);
extern s32 soldier_bot_is_in_flight_anim(struct Moby *);
extern s32 soldier_bot_l20_no_ally_in_line_of_fire(struct Moby *);
extern void walker_frame_move_to(struct Moby *, u8 *);
extern void nav_goal_set_point(struct Moby *, vu0_q *, u8 *);
extern void soldier_bot_l20_pick_mode(struct Moby *);
extern void enemy_pair_fire_us(struct Moby *);
extern s32 soldier_bot_l20_walker_move(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern void moby_point_position_us(struct Moby *, s32, vu0_q *);
extern void segment_closest_point(vu0_q *, vu0_q *, vu0_q *, u8 *);
extern s32 ball_damage_pushed(struct Moby *, f32, vu0_q *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_l20_frame_end_us(struct Moby *);

extern s32 final_boss_phase_two_started_us;
extern s32 final_boss_defeated_us;
extern f32 soldier_bot_l20_combat_speed_us;
extern f32 soldier_bot_l20_combat_accel_us;
extern f32 soldier_bot_l20_combat_turn_speed_us;
extern f32 soldier_bot_l20_combat_turn_accel_us;
extern f32 D_L20_001DF610_003F9418;
extern f32 soldier_bot_l20_patrol_accel_us;
extern f32 D_L20_001DF618_003F9418;
extern f32 D_L20_001DF61C_003F9418;
extern f32 D_L20_001DF620_003F9418;
extern f32 soldier_bot_l20_flight_accel_us;
extern f32 D_L20_001DF628_003F9418;
extern f32 soldier_bot_l20_flight_turn_accel_us;
extern f32 soldier_bot_l20_launch_grow_step_us;
extern f32 D_L20_001DF658_003F9418;
extern f32 D_L20_001DF65C_003F9418;
extern f32 D_L20_001DF660_003F9418;
extern f32 D_L20_001DF668_003F9418;
extern f32 soldier_bot_l20_melee_reach_us;
extern f32 soldier_bot_l20_melee_anim_speed_us;
extern f32 soldier_bot_l20_melee_push_us;
extern f32 soldier_bot_l20_melee_hit_radius_us;
extern f32 soldier_bot_l20_moving_fire_anim_speed_us;
extern f32 soldier_bot_l20_ready_anim_speed_us;
extern f32 soldier_bot_l20_melee_start_distance_us;
extern f32 soldier_bot_l20_low_shot_distance_us;
extern f32 soldier_bot_l20_melee_hit_first_frame_us;
extern f32 soldier_bot_l20_melee_hit_last_frame_us;
extern f32 soldier_bot_l20_aim_tolerance_degrees_us;
extern f32 D_L20_001DF6A4;
extern f32 soldier_bot_l20_land_anim_height_us;
extern s32 soldier_bot_l20_ready_timeout_us;
extern s32 soldier_bot_l20_fire_delay_us;
extern s32 D_L20_001DFD40_003F9418;
extern u8 *D_L20_001DFE4C_003F9418;
extern Spot *D_L20_001E0380_003F9418;
extern struct Moby *D_L20_001E029C_003F9418;
extern struct Moby *D_L20_001E029C_d;
extern s32 D_L20_001E02D8_003F9418;
extern s32 D_L20_001E02D8_d;
extern s16 *D_L20_0021CFE0_003F9418[];
extern struct MapPathTable *D_L20_0021E880_003F9418[];

__asm__(".extern D_L20_001DEC2C, 4");
__asm__(".extern D_L20_001DEC30, 4");
__asm__(".extern D_L20_001DF600, 4");
__asm__(".extern D_L20_001DF604, 4");
__asm__(".extern D_L20_001DF608, 4");
__asm__(".extern D_L20_001DF60C, 4");
__asm__(".extern D_L20_001DF610_003F9418, 4");
__asm__(".extern D_L20_001DF614, 4");
__asm__(".extern D_L20_001DF618_003F9418, 4");
__asm__(".extern D_L20_001DF61C_003F9418, 4");
__asm__(".extern D_L20_001DF620_003F9418, 4");
__asm__(".extern D_L20_001DF624, 4");
__asm__(".extern D_L20_001DF628_003F9418, 4");
__asm__(".extern D_L20_001DF62C, 4");
__asm__(".extern D_L20_001DF650, 4");
__asm__(".extern D_L20_001DF658_003F9418, 4");
__asm__(".extern D_L20_001DF65C_003F9418, 4");
__asm__(".extern D_L20_001DF660_003F9418, 4");
__asm__(".extern D_L20_001DF668_003F9418, 4");
__asm__(".extern D_L20_001DF674, 4");
__asm__(".extern D_L20_001DF678, 4");
__asm__(".extern D_L20_001DF67C, 4");
__asm__(".extern D_L20_001DF680, 4");
__asm__(".extern D_L20_001DF684, 4");
__asm__(".extern D_L20_001DF688, 4");
__asm__(".extern D_L20_001DF68C, 4");
__asm__(".extern D_L20_001DF694, 4");
__asm__(".extern D_L20_001DF698, 4");
__asm__(".extern D_L20_001DF69C, 4");
__asm__(".extern D_L20_001DF6A0, 4");
__asm__(".extern D_L20_001DF6A4, 4");
__asm__(".extern D_L20_001DF6B0, 4");
__asm__(".extern D_L20_001DF6A8, 4");
__asm__(".extern D_L20_001DF6AC, 4");
__asm__(".extern D_L20_001E02D8_003F9418, 4");
__asm__(".extern D_L20_001E029C_003F9418, 4");

#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x220];
    /* 0x220 */ vu0_q unk_220;
    /* 0x230 */ u8 pad_230[0x120];
    /* 0x350 */ vu0_q unk_350;
} SoldierBotL20Update2Data;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 *unk_40;
} SoldierBotL20Update2DataView;


/* Returns 1 if a is less than b, else 0. */
static __inline__ s32 f_lt(f32 a, f32 b) { return a < b; }
/* Returns 1 if a is less than or equal to b, else 0. */
static __inline__ s32 f_le(f32 a, f32 b) { return a <= b; }

/* Per-frame update of a two-moby enemy (itself and the partner at pvar 0x3EC): handles death,
   then animation and state changes by sub-state and state, covering waking on a trigger, path
   following, attacks and the dive with damage. */
void soldier_bot_l20_update_us(struct Moby *m) {
    struct SoldierBotVars *pv;
    vu0_q point[1];
    vu0_q spA0;
    vu0_q spB0;
    vu0_q spC0;
    vu0_q spD0;
    vu0_q spE0;

    pv = ((struct Moby *)m)->pvar;
    if ((pv->unk_3C8 != 0) && (m->state == 7)) {
        return;
    }
    if (soldier_bot_l20_update_common_us(m) != 0) {
        moby_remove_us(m);
        return;
    }
    if (final_boss_phase_two_started_us == 0) {
        return;
    }
    if (final_boss_defeated_us != 0) {
        moby_remove_us(pv->torso);
        moby_remove_us(m);
        return;
    }
    if (pv->delayed != 0) {
        m->mode_flags |= 0x100;
    }
    if (pv->damage.health <= 0.0f) {
        class_sound_play(9, 0, pv->torso, 0x1610);
        soldier_bot_l20_remove(m, 0);
        func_L01_0032FE90_003F9418(&m->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(m);
        return;
    }
    switch (m->behavior) {
    case 0:
        if ((moby_substate_entered(m) != 0) && (pv->alert_delay == 0)) {
            pv->alert_delay = rand_int_us(0, 0x1E);
        }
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
        if (((pv->target_seen == 1) && (timer_tick_short_us(&pv->alert_delay) != 0)) || (pv->alerted != 0)) {
            pv->torso->mode_flags &= 0xFFFD;
            pv->torso->mode_flags &= 0xFFFB;
            moby_set_state(m, 0xA, 2);
            if (pv->waiting != 0) {
                teleport_fade_start(m, &m->position, &m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->torso, &pv->torso->position, &pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->waiting = 0;
            }
        }
        break;
    case 1:
        if ((pv->target_seen == 1) || (pv->alerted != 0)) {
            moby_set_state(m, 0xA, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            pv->torso->mode_flags &= 0xFFFD;
            pv->torso->mode_flags &= 0xFFFB;
            pv->torso->mode_flags &= 0xFFFE;
            pv->torso->mode_flags &= 0xFFBF;
            m->mode_flags &= 0xFFBA;
        } else if (pv->target_seen != 1) {
            moby_set_state(m, 1, 1);
            soldier_bot_anim_blend(m, 8, 0, 10);
            pv->lose_timer = rand_int_us(0x244, 0x258);
            if (m->class_byte == 0) {
                if ((m->group < D_L20_001E02D8_d) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                    alert_group_e81e0(m->group, 0);
                }
            }
        }
        break;
    case 3:
        if (moby_substate_entered(m) != 0) {
            if (m->class_byte == 0) {
                if ((m->group < D_L20_001E02D8_d) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                    alert_group_e81e0(m->group, 0);
                }
            }
            if ((m->prev_seq == 0x10) || (m->cur_seq == 0x10)) {
                m->anim_speed = D_L20_001DF6A4;
                pv->torso->anim_speed = D_L20_001DF6A4;
            }
            moby_play_sound_us(4, 0, m);
        }
        {
        s32 r = enemy_knockback_update(m, &pv->reaction);
        if (pv->damage.health <= 0.0f) {
            soldier_bot_l20_remove(m, 0);
            moby_play_sound_us(5, 0, m);
            func_L01_0032FE90_003F9418(&m->position, 0, 0xA, 0xA, 0xA, 0xA, 0x1E, 0, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(m);
            return;
        }
        if (r & 2) {
            moby_set_state(m, 0xA, 2);
            if ((soldier_bot_l20_in_thruster_anim(m) == 0) && (soldier_bot_distance_to_moby(m, pv->target) < soldier_bot_l20_melee_start_distance_us)) {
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
            walker_set_params(m, soldier_bot_l20_patrol_accel_us * 0.00027777778450399637f, D_L20_001DF610_003F9418 * NTSC_FRAME_TIME,
                              D_L20_001DF61C_003F9418 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L20_001DF618_003F9418 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
            if (pv->patrol_path != -1) {
                struct MapPathTable *p;
                f32 d;
                u8 c;
                soldier_bot_anim_blend(m, 4, 0, 10);
                p = D_L20_0021E880_003F9418[pv->patrol_path];
                point[0] = *(vu0_q *)&p->pts[0];
                d = soldier_bot_distance_to_point(m, point);
                spA0 = ((vu0_q *)p)[*(s32 *)&p->count];
                c = f_lt(soldier_bot_distance_to_point(m, &spA0), d);
                if (c) {
                    walker_set_path(m, p, 0, *(s32 *)&p->count - 1);
                } else {
                    walker_set_path(m, p, *(s32 *)&p->count - 1, 0);
                }
            } else if (pv->flying != 0) {
                moby_anim_blend_us(m, 0x13, 0, 0);
                moby_anim_blend_us(pv->torso, 2, 0, 0);
                pv->walker.flags |= 0x404;
            } else if (m->behavior == 1) {
                soldier_bot_anim_blend(m, 0, 0, 10);
            } else {
                soldier_bot_anim_blend(m, 2, 0, 10);
            }
        }
        if (pv->patrol_path != -1) {
            s32 r;
            if (pv->delayed != 0) {
                r = map_path_start_by_index(m, pv->patrol_path);
            } else {
                r = walker_follow_path_by_index(m, pv->patrol_path);
            }
            if (r != 0) {
                moby_set_state(m, 1, -1);
            }
        } else if (rand_below_us(0x12C) == 0) {
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                if (m->behavior == 1) {
                    moby_anim_blend_us(pv->torso, 1, 0, 10);
                } else {
                    moby_anim_blend_us(pv->torso, 3, 0, 10);
                }
            } else if (m->behavior == 1) {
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
        if (D_L20_001DFD40_003F9418 >= 3) {
            struct Moby *t = &D_L20_001E029C_003F9418[pv->wait_moby];
            struct DamageRecord *hp = moby_damage_record_us(t);
            if ((t == 0) || (t->state == 0xFE) || (t->state == 0xFD) || ((hp != 0) && (hp->health <= 0.0f))) {
                *(vu0_q *)&pv->goal = *(vu0_q *)&((struct Moby *)&D_L20_001E029C_d[pv->wait_moby])->position;
                if (timer_tick_us(&pv->appear_timer) != 0) {
                    pv->waiting = 0;
                    pv->wait_moby = -1;
                    moby_set_state(m, 1, 0);
                    teleport_fade_start(m, &m->position, &m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                    teleport_fade_start(pv->torso, &pv->torso->position, &pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                    pv->torso->mode_flags |= 2;
                    pv->torso->mode_flags |= 4;
                }
            }
        }
        break;
    case 4:
        if ((D_L20_001DFD40_003F9418 >= 3) && (moby_group_count(pv->wait_group, -1, 1) == 0)) {
            if (timer_tick_us(&pv->appear_timer) != 0) {
                pv->waiting = 0;
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, &m->position, &m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->torso, &pv->torso->position, &pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->torso->mode_flags |= 2;
                pv->torso->mode_flags |= 4;
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            pv->step = 0;
        }
        if (D_L20_001DFD40_003F9418 >= 3) {
            if (pv->step == 0) {
                if (pv->group_left > 0) {
                    s16 *l;
                    pv->step = 1;
                    l = D_L20_0021CFE0_003F9418[m->group];
                    if ((l != 0) && (m->group < D_L20_001E02D8_003F9418)) {
                        s16 *q = l;
                        do {
                            ((struct SoldierBotVars *)((struct Moby *)&D_L20_001E029C_003F9418[*q & 0x7FFF])->pvar)->group_left--;
                        } while (*q++ >= 0);
                    }
                }
                if (pv->step == 0) {
                    break;
                }
            }
            if (timer_tick_us(&pv->appear_timer) != 0) {
                pv->waiting = 0;
                moby_set_state(m, 1, 0);
                teleport_fade_start(m, &m->position, &m->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                teleport_fade_start(pv->torso, &pv->torso->position, &pv->torso->rotation, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
                pv->torso->mode_flags |= 2;
                pv->torso->mode_flags |= 4;
            }
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            pv->reaction.light_hit_share = 2.0f;
            pv->reaction.heavy_hit_share = 2.0f;
        }
        if (pv->grow < 1.0f) {
            pv->grow += soldier_bot_l20_launch_grow_step_us;
            if (pv->grow > 1.0f) {
                pv->grow = 1.0f;
            }
            m->scale = m->pclass->scale * pv->grow;
            pv->torso->scale = pv->torso->pclass->scale * pv->grow;
        }
        if (pv->deployer != 0) {
            pv->deployer->collision = 0;
        }
        if (walker_jump_step_us(m, D_L20_001DF658_003F9418, D_L20_001DF65C_003F9418, D_L20_001DF660_003F9418) != 0) {
            m->anim_speed = 1.0f;
            pv->torso->anim_speed = 1.0f;
            walker_step_in_place(m);
            pv->reaction.heavy_hit_share = 0.3f;
            *(s32 *)&pv->reaction.light_hit_share = 0;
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
            walker_set_params(m, soldier_bot_l20_patrol_accel_us * 0.00027777778450399637f, D_L20_001DF610_003F9418 * NTSC_FRAME_TIME,
                              D_L20_001DF61C_003F9418 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L20_001DF618_003F9418 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
        {
        if (vec_distance_xy_us(&m->position, &pv->start_point) > 0.5f) {
            walker_step_facing_point(m, &pv->start_point);
        } else {
            walker_step(m, &pv->start_point, pv->start_yaw);
        }
        if (pv->target_seen == 1) {
            moby_set_state(m, 0xA, 2);
        } else if (vec_distance_xy_us(&m->position, &pv->start_point) <= pv->walker.stop_distance) {
            if (pv->walker.turn_limit < fabs_asm(angle_between_us(m->rotation.z, pv->start_yaw))) {
                walker_turn_towards(m, pv->start_yaw);
            } else {
                walker_set_params(m, soldier_bot_l20_combat_accel_us * 0.00027777778450399637f, soldier_bot_l20_combat_speed_us * NTSC_FRAME_TIME,
                                  soldier_bot_l20_combat_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, soldier_bot_l20_combat_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                moby_set_state(m, 1, 0);
                soldier_bot_anim_blend(m, 0, 0, 10);
            }
        }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            f32 a;
            m->pending_flags &= 0xFE;
            soldier_bot_l20_alert_group(m);
            if (pv->legs_and_torso != 0) {
                walker_set_params(m, soldier_bot_l20_patrol_accel_us * 0.00027777778450399637f, D_L20_001DF610_003F9418 * NTSC_FRAME_TIME,
                                  D_L20_001DF61C_003F9418 * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L20_001DF618_003F9418 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
            } else if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                walker_set_params(m, soldier_bot_l20_flight_accel_us * 0.00027777778450399637f, D_L20_001DF620_003F9418 * NTSC_FRAME_TIME,
                                  soldier_bot_l20_flight_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L20_001DF628_003F9418 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
            } else {
                walker_set_params(m, soldier_bot_l20_combat_accel_us * 0.00027777778450399637f, soldier_bot_l20_combat_speed_us * NTSC_FRAME_TIME,
                                  soldier_bot_l20_combat_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, soldier_bot_l20_combat_turn_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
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
                soldier_bot_l20_start_idle_anim_us(m);
                nav_goal_set_moby(m, pv->target, &pv->nav_goal.waypoint.x);
            }
            if (pv->target != pv->nav_goal.goal_moby) {
                nav_goal_set_moby(m, pv->target, &pv->nav_goal.waypoint.x);
            }
            nav_goal_update_us(m, &pv->nav_goal.waypoint.x, 0, 0);
            walker_step_weaving(m, &pv->nav_goal.waypoint.x, pv->weave_yaw);
            if (soldier_bot_l20_target_ahead(m) != 0) {
                if ((m->state_time >= 0x3D) && ((m->state_time >= 0x79) || (rand_below_us(0x3C) == 0)) && (soldier_bot_path_clear_high(m) != 0)) {
                    if (soldier_bot_l20_no_ally_in_line_of_fire(m) != 0) {
                        moby_set_state(m, 0xB, -1);
                    }
                }
            }
            }
            break;
        case 1:
            if (moby_state_entered(m) != 0) {
                soldier_bot_l20_start_idle_anim_us(m);
                if (pv->delayed == 0) {
                    nav_goal_set_moby(m, pv->target, &pv->nav_goal.waypoint.x);
                }
            }
            if (pv->delayed != 0) {
                walker_frame_move_to(m, &pv->target->position);
            } else {
                u8 *r = &pv->nav_goal.waypoint.x;
                if (pv->target != pv->nav_goal.goal_moby) {
                    nav_goal_set_moby(m, pv->target, r);
                }
                nav_goal_update_us(m, r, 0, 0);
                walker_step_weaving(m, r, pv->weave_yaw);
            }
            break;
        case 4:
            point[0] = *(vu0_q *)&pv->goal;
            if (soldier_bot_distance_to_point(m, point) < 0.75f) {
                if ((soldier_bot_l20_in_thruster_anim(m) == 0) && (soldier_bot_path_clear_low(m) == 0)) {
                    moby_set_state(m, 0xD, -1);
                } else {
                    moby_set_state(m, 0xB, -1);
                }
                *(s32 *)&m->anim_speed = 0;
                *(s32 *)&pv->torso->anim_speed = 0;
                pv->shots = 0;
            } else {
                if (moby_state_entered(m) != 0) {
                    soldier_bot_l20_start_idle_anim_us(m);
                    if (pv->delayed == 0) {
                        spA0 = *(vu0_q *)&pv->goal;
                        nav_goal_set_point(m, &spA0, &pv->nav_goal.waypoint.x);
                    }
                }
                if (pv->delayed != 0) {
                    walker_frame_move_to(m, &pv->goal);
                } else {
                    u8 *r = &pv->nav_goal.waypoint.x;
                    nav_goal_update_us(m, r, 0, 0);
                    walker_step_facing_point(m, r);
                }
            }
            break;
        case 5:
            point[0] = *(vu0_q *)&pv->goal;
            if (soldier_bot_distance_to_point(m, point) < 0.75f) {
                pv->unk_388 = -1;
                soldier_bot_l20_pick_mode(m);
                moby_set_state(m, 0xA, 2);
            } else {
                if (moby_state_entered(m) != 0) {
                    soldier_bot_l20_start_idle_anim_us(m);
                    if (pv->delayed == 0) {
                        spA0 = *(vu0_q *)&pv->goal;
                        nav_goal_set_point(m, &spA0, &pv->nav_goal.waypoint.x);
                    }
                }
                if (pv->delayed != 0) {
                    walker_frame_move_to(m, &pv->goal);
                } else {
                    u8 *r = &pv->nav_goal.waypoint.x;
                    nav_goal_update_us(m, r, 0, 0);
                    walker_step_facing_point(m, r);
                }
            }
            break;
        case 3:
            if (moby_state_entered(m) != 0) {
                struct MapPathTable *p;
                soldier_bot_l20_start_idle_anim_us(m);
                p = D_L20_0021E880_003F9418[pv->attack_path];
                if (pv->mode_done != 0) {
                    f32 d;
                    u8 c;
                    point[0] = *(vu0_q *)&p->pts[0];
                    d = soldier_bot_distance_to_point(m, point);
                    spA0 = ((vu0_q *)p)[*(s32 *)&p->count];
                    c = f_lt(soldier_bot_distance_to_point(m, &spA0), d);
                    if (c) {
                        walker_set_path(m, D_L20_0021E880_003F9418[pv->attack_path], 0, *(s32 *)&p->count - 1);
                    } else {
                        walker_set_path(m, D_L20_0021E880_003F9418[pv->attack_path], *(s32 *)&p->count - 1, 0);
                    }
                    pv->mode_done = 0;
                }
            }
            {
            s32 r;
            if (pv->delayed != 0) {
                r = map_path_start_by_index(m, pv->attack_path);
            } else {
                r = walker_follow_path_by_index(m, pv->attack_path);
            }
            if (r != 0) {
                pv->shots = 0;
                pv->mode_done = 1;
                if (soldier_bot_path_clear_high(m) != 0) {
                    if ((soldier_bot_l20_in_thruster_anim(m) == 0) && (soldier_bot_path_clear_low(m) == 0)) {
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
            if (moby_state_entered(m) != 0) {
                struct MapPathTable *p;
                if (pv->unk_3F8 != 0) {
                    if ((soldier_bot_l20_in_thruster_anim(m) == 0) && (pv->flying == 0)) {
                        moby_set_state(m, 0x11, -1);
                    }
                } else {
                    soldier_bot_l20_start_idle_anim_us(m);
                }
                p = D_L20_0021E880_003F9418[pv->enter_path];
                if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                    walker_set_params(m, soldier_bot_l20_flight_accel_us * 0.00027777778450399637f, pv->enter_speed * NTSC_FRAME_TIME,
                                      soldier_bot_l20_flight_turn_accel_us * DEG_TO_RAD(1.0f) * 0.00027777778450399637f, D_L20_001DF628_003F9418 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                }
                if (pv->mode_done != 0) {
                    f32 d;
                    u8 c;
                    point[0] = *(vu0_q *)&p->pts[0];
                    d = soldier_bot_distance_to_point(m, point);
                    spA0 = ((vu0_q *)p)[*(s32 *)&p->count];
                    c = f_lt(soldier_bot_distance_to_point(m, &spA0), d);
                    if (c) {
                        walker_set_path(m, D_L20_0021E880_003F9418[pv->enter_path], 0, *(s32 *)&p->count - 1);
                    } else {
                        walker_set_path(m, D_L20_0021E880_003F9418[pv->enter_path], *(s32 *)&p->count - 1, 0);
                    }
                    pv->mode_done = 0;
                }
            }
            {
            s32 r;
            if (pv->delayed != 0) {
                r = map_path_start_by_index(m, pv->enter_path);
            } else {
                r = walker_follow_path_by_index(m, pv->enter_path);
            }
            if (r != 0) {
                pv->mode_done = 1;
                pv->enter_path = -1;
                soldier_bot_l20_pick_mode(m);
                moby_set_state(m, 0xA, 2);
                if ((pv->unk_3F8 != 0) && (pv->flying == 0)) {
                    moby_set_state(m, 0x12, -1);
                }
            }
            }
            break;
        case 6:
            {
            s32 ok = moby_state_entered(m);
            if (ok != 0) {
                soldier_bot_l20_start_idle_anim_us(m);
                if (pv->area != -1) {
                    if ((((SoldierBotL20UpdateShapeGroupTable *)D_L20_001DFE4C_003F9418)->e[pv->area].cnt != 0) && (pv->mode_done != 0)) {
                        s32 k;
                        pv->mode_done = 0;
                        *(vu0_q *)&((SoldierBotL20Update2Data *)((u8 *)pv))->unk_350 = *(vu0_q *)&((Cuboid *)((u8 *)D_L20_001E0380_003F9418 + (*((SoldierBotL20Update2DataView *)(D_L20_001DFE4C_003F9418 + pv->area * 0x30))->unk_40 << 7)))->position;
                        for (k = 0; k < ((SoldierBotL20UpdateShapeGroupTable *)D_L20_001DFE4C_003F9418)->e[pv->area].cnt; k++) {
                            Spot *s = &D_L20_001E0380_003F9418[(((SoldierBotL20Update2DataView *)(D_L20_001DFE4C_003F9418 + pv->area * 0x30))->unk_40)[k]];
                            f32 d;
                            u8 c;
                            point[0] = s->pos;
                            spA0 = *(vu0_q *)&pv->aim_point;
                            d = soldier_bot_point_distance(m, point, &spA0);
                            spB0 = *(vu0_q *)&pv->goal;
                            spC0 = *(vu0_q *)&((SoldierBotL20Update2Data *)((u8 *)pv))->unk_220;
                            {
                            s32 r = (soldier_bot_point_distance(m, &spB0, &spC0) < d) || (spD0 = *(vu0_q *)&pv->goal, soldier_bot_distance_to_point(m, &spD0) < 2.0f);
                            c = r;
                            }
                            if (c) {
                                spE0 = s->pos;
                                if (soldier_bot_distance_to_point(m, &spE0) > 2.0f) {
                                    *(vu0_q *)&pv->goal = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                if (vec_distance_us(&m->position, &pv->goal) < 1.0f) {
                    pv->mode_done = 1;
                    if (soldier_bot_path_clear_high(m) != 0) {
                        moby_set_state(m, 0xB, -1);
                    } else {
                        moby_set_state(m, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(m, &pv->goal);
                }
            } else if (vec_distance_xy_us(&m->position, &pv->goal) < 1.0f) {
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
                walker_frame_move_to(m, &pv->goal);
            } else {
                walker_step_facing_point(m, &pv->goal);
            }
            }
            break;
        }
        if (pv->fires_on_the_move != 0) {
            if (pv->flying != 0) {
                point[0] = *(vu0_q *)&pv->aim_point;
                soldier_bot_face_point(m, point);
            }
            if (pv->fires_on_the_move != 0) {
                if ((pv->torso->anim_flags & 2) && (pv->step == 0) && (soldier_bot_l20_target_ahead(m) != 0)) {
                    if ((((m->class_byte == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(m) != 0)) || (pv->damage.infected != 0)) && (soldier_bot_path_clear_high(m) != 0)) {
                        if ((m->group < D_L20_001E02D8_003F9418) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                            alert_group_e81e0(m->group, 1);
                            m->class_byte = 0;
                        }
                        moby_anim_blend_us(pv->torso, 7, 0, 10);
                        pv->torso->anim_speed = soldier_bot_l20_moving_fire_anim_speed_us;
                        pv->step = 1;
                        pv->shots = 0;
                    }
                } else if ((pv->step == 1) && (pv->torso->anim_flags & 2)) {
                    moby_anim_blend_us(pv->torso, 8, 0, 0);
                    pv->torso->anim_speed = soldier_bot_l20_moving_fire_anim_speed_us;
                    pv->step = 2;
                    enemy_pair_fire_us(m);
                } else if ((pv->step == 2) && (pv->torso->anim_flags & 2)) {
                    if (++pv->shots >= 3) {
                        moby_anim_blend_us(pv->torso, 0xA, 0, 0);
                        pv->torso->anim_speed = soldier_bot_l20_moving_fire_anim_speed_us;
                        pv->step = 3;
                    } else {
                        enemy_pair_fire_us(m);
                    }
                } else if ((pv->step == 3) && (pv->torso->anim_flags & 2)) {
                    if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                        moby_anim_blend_us(pv->torso, 2, 0, 0);
                    } else if (pv->legs_and_torso != 0) {
                        moby_anim_blend_us(pv->torso, 5, 0, 0);
                    } else {
                        moby_anim_blend_us(pv->torso, 6, 0, 0);
                    }
                    pv->step = 0;
                    pv->torso->anim_speed = 1.0f;
                    if ((m->group < D_L20_001E02D8_d) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                        alert_group_e81e0(m->group, 0);
                    }
                }
            }
        }
        if ((soldier_bot_l20_in_thruster_anim(m) == 0) && (vec_distance_xy_us(&m->position, &pv->target->position) < soldier_bot_l20_melee_start_distance_us)) {
            moby_set_state(m, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                moby_anim_blend_us(pv->torso, 7, 0, 10);
                pv->torso->anim_speed = soldier_bot_l20_ready_anim_speed_us;
            } else if (((vec_distance_xy_us(&m->position, &pv->target->position) < soldier_bot_l20_low_shot_distance_us) || (rand_below_us(2) != 0)) && (soldier_bot_path_clear_low(m) != 0)) {
                if (soldier_bot_is_in_flight_anim(m) == 0) {
                    soldier_bot_anim_blend(m, 0xB, 0, 10);
                } else {
                    moby_anim_blend_us(pv->torso, 7, 0, 10);
                    moby_anim_blend_us(m, 0xC, 0, 10);
                    m->anim_speed = soldier_bot_l20_ready_anim_speed_us;
                    pv->torso->anim_speed = soldier_bot_l20_ready_anim_speed_us;
                }
            } else {
                soldier_bot_anim_blend(m, 7, 0, 10);
                m->anim_speed = soldier_bot_l20_ready_anim_speed_us;
                pv->torso->anim_speed = soldier_bot_l20_ready_anim_speed_us;
            }
        }
        {
        f32 lim = 0.0f;
        if (soldier_bot_l20_in_thruster_anim(m) == 0) {
            lim = soldier_bot_l20_aim_tolerance_degrees_us * DEG_TO_RAD(1.0f);
        }
        if (lim < angle_between_us(m->rotation.z, fast_atan2_us(pv->aim_point.x - m->position.x, pv->aim_point.y - m->position.y))) {
            point[0] = *(vu0_q *)&pv->aim_point;
            soldier_bot_face_point(m, point);
        } else {
            soldier_bot_l20_walker_move(m);
        }
        }
        if (pv->torso->anim_flags & 2) {
            moby_set_state(m, 0xC, -1);
            if (soldier_bot_l20_in_thruster_anim(m) == 0) {
                *(s32 *)&m->anim_speed = 0;
            }
            *(s32 *)&pv->torso->anim_speed = 0;
        }
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                moby_anim_blend_us(pv->torso, 8, 0, 0);
            } else if (soldier_bot_is_in_flight_anim(m) != 0) {
                soldier_bot_anim_blend(m, 0xC, 0, 0);
            } else {
                soldier_bot_anim_blend(m, 8, 0, 0);
            }
            m->anim_speed = 1.0f;
            pv->torso->anim_speed = 1.0f;
        }
        {
        f32 lim = 0.0f;
        if (soldier_bot_l20_in_thruster_anim(m) == 0) {
            lim = soldier_bot_l20_aim_tolerance_degrees_us * DEG_TO_RAD(1.0f);
        }
        if (lim < angle_between_us(m->rotation.z, fast_atan2_us(pv->aim_point.x - m->position.x, pv->aim_point.y - m->position.y))) {
            point[0] = *(vu0_q *)&pv->aim_point;
            soldier_bot_face_point(m, point);
        } else {
            soldier_bot_l20_walker_move(m);
        }
        }
        if ((soldier_bot_l20_fire_delay_us < m->state_time) && ((pv->damage.infected != 0) || ((m->class_byte == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(m) != 0)))) {
            moby_set_state(m, 0xE, -1);
            if ((m->group < D_L20_001E02D8_d) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                alert_group_e81e0(m->group, 1);
                m->class_byte = 0;
            }
        } else if ((soldier_bot_l20_ready_timeout_us < m->state_time) || (soldier_bot_l20_target_ahead(m) == 0)) {
            moby_set_state(m, 0xA, 2);
            if (m->class_byte == 0) {
                if ((m->group < D_L20_001E02D8_003F9418) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                    alert_group_e81e0(m->group, 0);
                }
            }
        } else if ((soldier_bot_l20_in_thruster_anim(m) == 0) && (vec_distance_xy_us(&m->position, &pv->target->position) < soldier_bot_l20_melee_start_distance_us)) {
            moby_set_state(m, 0xA, -1);
            moby_set_state(m, 0x10, -1);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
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
        if (angle_between_us(m->rotation.z, fast_atan2_us(pv->aim_point.x - m->position.x, pv->aim_point.y - m->position.y)) > soldier_bot_l20_aim_tolerance_degrees_us * DEG_TO_RAD(1.0f)) {
            point[0] = *(vu0_q *)&pv->aim_point;
            soldier_bot_face_point(m, point);
        } else {
            soldier_bot_l20_walker_move(m);
        }
        if ((pv->step == 0) && (m->anim_flags & 2)) {
            pv->step = 1;
            moby_anim_blend_us(m, 0xC, 0, 10);
            moby_anim_blend_us(pv->torso, 2, 0, 10);
        } else if ((pv->step == 1) && (m->state_time >= 0x79)) {
            if ((pv->damage.infected != 0) || ((m->class_byte == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(m) != 0))) {
                if ((m->group < D_L20_001E02D8_d) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                    alert_group_e81e0(m->group, 1);
                    m->class_byte = 0;
                }
                if ((soldier_bot_path_clear_low(m) != 0) && ((vec_distance_xy_us(&m->position, &pv->target->position) < soldier_bot_l20_low_shot_distance_us) || (rand_below_us(3) == 0))) {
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
            soldier_bot_anim_blend(m, 8, 0, 10);
            pv->step = 3;
            m->anim_speed = soldier_bot_l20_ready_anim_speed_us;
            pv->torso->anim_speed = soldier_bot_l20_ready_anim_speed_us;
        } else if ((pv->step == 3) && ((m->anim_flags & 2) || (pv->torso->anim_flags & 2))) {
            moby_set_state(m, 0xC, -1);
            *(s32 *)&m->anim_speed = 0;
            *(s32 *)&pv->torso->anim_speed = 0;
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            pv->alerted = 0;
            pv->shots++;
            enemy_pair_fire_us(m);
            if (soldier_bot_l20_in_thruster_anim(m) == 0) {
                moby_anim_blend_us(pv->torso, 0xC, 0, 3);
                if (soldier_bot_is_in_flight_anim(m) != 0) {
                    if (m->cur_seq != 0xD) {
                        moby_anim_blend_us(m, 0xD, 0, 3);
                    }
                } else if ((m->prev_seq == 7) && (m->cur_seq != 9)) {
                    moby_anim_blend_us(m, 9, 0, 3);
                }
            }
            pv->torso->anim_speed = D_L20_001DF668_003F9418;
            m->anim_speed = D_L20_001DF668_003F9418;
        }
        soldier_bot_l20_walker_move(m);
        if (pv->torso->anim_flags & 2) {
            s32 go = 0;
            if ((soldier_bot_l20_no_ally_in_line_of_fire(m) != 0) && (((soldier_bot_is_in_flight_anim(m) != 0) && (soldier_bot_path_clear_low(m) != 0)) || (soldier_bot_path_clear_high(m) != 0))) {
                go = 1;
            }
            if ((pv->shots < 0xA) && (go != 0)) {
                moby_set_state(m, 0xE, -1);
            } else {
                pv->shots = 0;
                pv->alerted = 0;
                moby_set_state(m, 0xF, -1);
            }
        }
        break;
    case 15:
        if (moby_state_entered(m) != 0) {
            if (m->class_byte == 0) {
                if ((m->group < D_L20_001E02D8_d) && (D_L20_0021CFE0_003F9418[m->group] != 0)) {
                    alert_group_e81e0(m->group, 0);
                }
            }
            if ((u32)(pv->move_mode - 4) < 2) {
                if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                    moby_set_state(m, 0xC, -1);
                } else {
                    if (soldier_bot_is_in_flight_anim(m) != 0) {
                        moby_set_state(m, 0xC, -1);
                    } else if (soldier_bot_path_clear_low(m) == 0) {
                        moby_set_state(m, 0xD, -1);
                    } else {
                        moby_set_state(m, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_l20_in_thruster_anim(m) != 0) {
                moby_anim_blend_us(pv->torso, 0xE, 0, 10);
            } else if (soldier_bot_is_in_flight_anim(m) != 0) {
                soldier_bot_anim_blend(m, 0xE, 0, 10);
            } else {
                soldier_bot_anim_blend(m, 0xA, 0, 10);
            }
        }
        soldier_bot_l20_walker_move(m);
        if (pv->torso->anim_flags & 2) {
            moby_set_state(m, 0xA, 2);
            *(s32 *)&m->anim_speed = 0;
            *(s32 *)&pv->torso->anim_speed = 0;
        }
        break;
    case 16:
        if (moby_state_entered(m) != 0) {
            nav_goal_set_moby(m, pv->target, &pv->nav_goal.waypoint.x);
            if (soldier_bot_is_in_flight_anim(m) == 0) {
                if (vec_distance_xy_us(&m->position, &pv->aim_point) <= soldier_bot_l20_melee_reach_us) {
                    pv->step = 2;
                    if ((m->prev_seq != 0xF) && (m->cur_seq != 0xF)) {
                        soldier_bot_anim_blend(m, 0xF, 0, 10);
                    }
                    m->anim_speed = soldier_bot_l20_melee_anim_speed_us;
                    pv->torso->anim_speed = soldier_bot_l20_melee_anim_speed_us;
                } else {
                    pv->step = 1;
                    moby_anim_blend_us(m, 6, 0, 10);
                }
            } else {
                pv->step = 0;
                moby_anim_blend_us(m, 0xE, 0, 10);
            }
        }
        if (pv->step == 0) {
            u8 c;
            point[0] = *(vu0_q *)&pv->aim_point;
            soldier_bot_face_point(m, point);
            if (m->anim_flags & 2) {
                point[0] = *(vu0_q *)&pv->aim_point;
                c = f_le(soldier_bot_distance_to_point(m, point), soldier_bot_l20_melee_reach_us);
                if (!c) {
                    pv->step = 1;
                    moby_anim_blend_us(m, 6, 0, 0);
                } else {
                    pv->step = 2;
                    soldier_bot_anim_blend(m, 0xF, 0, 0);
                    m->anim_speed = soldier_bot_l20_melee_anim_speed_us;
                    pv->torso->anim_speed = soldier_bot_l20_melee_anim_speed_us;
                }
            }
        } else if (pv->step == 1) {
            u8 c;
            if (pv->delayed != 0) {
                walker_frame_move_to(m, &pv->target->position);
            } else {
                u8 *r = &pv->nav_goal.waypoint.x;
                if (pv->target != pv->nav_goal.goal_moby) {
                    nav_goal_set_moby(m, pv->target, r);
                }
                nav_goal_update_us(m, r, 0, 0);
                walker_step_facing_point(m, r);
            }
            point[0] = *(vu0_q *)&pv->aim_point;
            c = f_le(soldier_bot_distance_to_point(m, point), soldier_bot_l20_melee_reach_us);
            if (c) {
                pv->step = 2;
                soldier_bot_anim_blend(m, 0xF, 0, 0);
                m->anim_speed = soldier_bot_l20_melee_anim_speed_us;
                pv->torso->anim_speed = soldier_bot_l20_melee_anim_speed_us;
            }
        } else if (pv->step == 2) {
            f32 h = moby_anim_frame_number(m);
            point[0] = *(vu0_q *)&pv->aim_point;
            soldier_bot_face_point(m, point);
            if ((soldier_bot_l20_melee_hit_first_frame_us < h) && (h < soldier_bot_l20_melee_hit_last_frame_us)) {
                moby_point_position_us(*(struct Moby * *)&pv->torso, 0, point);
                moby_point_position_us(*(struct Moby * *)&pv->torso, 1, &spA0);
                segment_closest_point(&spB0, point, &spA0, &pv->aim_point);
                ball_damage_pushed(m, soldier_bot_l20_melee_hit_radius_us, &spB0, 0x10001, (f32)pv->damage.damage2, soldier_bot_l20_melee_push_us, 0, 1, 0);
            }
            if (pv->torso->anim_flags & 2) {
                moby_set_state(m, m->prev_state, -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(m, 0x12, 0, 10);
            moby_anim_blend_us(*(struct Moby * *)&pv->torso, 2, 0, 10);
            pv->walker.flags |= 0x404;
        }
        soldier_bot_l20_walker_move(m);
        if (m->anim_flags & 2) {
            moby_anim_blend_us(m, 0x13, 0, 10);
            moby_set_state(m, m->prev_state, -1);
        }
        break;
    case 18:
        if (moby_state_entered(m) != 0) {
            moby_anim_blend_us(*(struct Moby * *)&pv->torso, 2, 0, 10);
            pv->walker.flags &= ~4;
            pv->walker.flags &= ~0x400;
        }
        soldier_bot_l20_walker_move(m);
        if ((m->prev_seq != 0x14) && (m->cur_seq != 0x14)) {
            if (m->position.z - pv->walker.ground_z < soldier_bot_l20_land_anim_height_us) {
                moby_anim_blend_us(m, 0x14, 0, 10);
            }
        } else if (m->anim_flags & 2) {
            moby_set_state(m, m->prev_state, -1);
            *(s32 *)&m->anim_speed = 0;
            *(s32 *)&pv->torso->anim_speed = 0;
        }
        break;
    }
    soldier_bot_l20_frame_end_us(m);
}
/* localdecomp:end func_L20_003F9418 */
