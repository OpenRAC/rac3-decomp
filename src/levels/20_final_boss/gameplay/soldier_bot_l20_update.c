#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/gameplay/soldier_bot_l20_update.h"
#include "structs/moby.h"
#include "structs/final_boss_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"
#include "pvars/soldier_bot.h"
#include "structs/enemy.h"



/* localdecomp:start func_L20_003FB630 */
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern void soldier_bot_anim_blend(void *, s32, s32, s32);

/* Blends the moby to its idle animation, unless it is in animation 0x12 or 0x13: 6 when pvar
   0x3F4 is 0, otherwise 5 or 4 depending on whether pvar 0x394 is set. */
void soldier_bot_l20_start_idle_anim(struct Moby *moby) {
    struct SoldierBotVars *pvars;

    pvars = moby->pvar;
    if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
        return;
    }
    if (pvars->legs_and_torso != 0) {
        if (pvars->fires_on_the_move != 0) {
            soldier_bot_anim_blend(moby, 5, 0, 8);
        } else {
            soldier_bot_anim_blend(moby, 4, 0, 8);
        }
    } else {
        soldier_bot_anim_blend(moby, 6, 0, 8);
    }
}
/* localdecomp:end func_L20_003FB630 */

/* localdecomp:start func_L20_003FB6A8 */
/*
 * `soldier_bot_l20_update`: a two-moby enemy's per-frame update on the final boss level (the moby
 * and its partner moby at pvar 0x3EC), a switch on the moby's mode (m+0x95: 0-5) and one on its
 * state (m+0x20: 1-18, with switch 3 on pvar 0x3E0 in state 10); 0.64 to `soldier_bot_update`,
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
 * and the q[0x350] store through a raw u128 cast (retail reloads `shape_group_table` after it).
 */


extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void teleport_fade_start(struct Moby *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 soldier_bot_l20_update_common(struct Moby *);
extern void moby_remove_front(struct Moby *);
extern s32 class_sound_play(s32, s32, struct Moby *, s32);
extern void soldier_bot_l20_remove(struct Moby *, s32);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_state_entered(struct Moby *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 timer_tick_short(u8 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern s32 moby_play_sound(s32, s32, struct Moby *);
extern s32 enemy_knockback_update(struct Moby *, u8 *);
extern f32 soldier_bot_distance_to_moby(struct Moby *, struct Moby *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern f32 soldier_bot_distance_to_point(struct Moby *, vu0_q *);
extern f32 soldier_bot_point_distance(struct Moby *, vu0_q *, vu0_q *);
extern s32 soldier_bot_face_point(struct Moby *, vu0_q *);
extern void walker_set_path(struct Moby *, struct MapPathTable *, s32, s32);
extern void moby_anim_blend_front(struct Moby *, s32, s32, s32);
extern s32 map_path_start_by_index(struct Moby *, s32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern struct DamageRecord *moby_damage_record(struct Moby *);
extern s32 timer_tick(u8 *);
extern s32 moby_group_count(s32, s32, s32);
extern s32 walker_jump_step(struct Moby *, f32, f32, f32);
extern void walker_step_in_place(struct Moby *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_distance(void *, void *);
extern void walker_step_facing_point(struct Moby *, u8 *);
extern void walker_step(struct Moby *, u8 *, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_atan2(f32, f32);
extern void walker_turn_towards(struct Moby *, f32);
extern void soldier_bot_l20_alert_group(struct Moby *);
extern void soldier_bot_l20_start_idle_anim(struct Moby *);
extern void nav_goal_set_moby(struct Moby *, struct Moby *, u8 *);
extern void nav_goal_update(struct Moby *, u8 *, s32, s32);
extern void walker_step_weaving(struct Moby *, u8 *, f32);
extern s32 soldier_bot_l20_target_ahead(struct Moby *);
extern s32 soldier_bot_path_clear_high(struct Moby *);
extern s32 soldier_bot_path_clear_low(struct Moby *);
extern s32 soldier_bot_is_in_flight_anim(struct Moby *);
extern s32 soldier_bot_l20_no_ally_in_line_of_fire(struct Moby *);
extern void walker_frame_move_to(struct Moby *, u8 *);
extern void nav_goal_set_point(struct Moby *, vu0_q *, u8 *);
extern void soldier_bot_l20_pick_mode(struct Moby *);
extern void soldier_bot_l20_fire(struct Moby *);
extern s32 soldier_bot_l20_walker_move(struct Moby *);
extern f32 moby_anim_frame_number(struct Moby *);
extern void moby_point_position_front(struct Moby *, s32, vu0_q *);
extern void segment_closest_point(vu0_q *, vu0_q *, vu0_q *, u8 *);
extern s32 ball_damage_pushed(struct Moby *, f32, vu0_q *, s32, f32, f32, s32, s32, s32);
extern void soldier_bot_l20_frame_end(struct Moby *);

extern s32 final_boss_phase_two_started;
extern s32 final_boss_defeated;
extern f32 soldier_bot_l20_combat_speed;
extern f32 soldier_bot_l20_combat_accel;
extern f32 soldier_bot_l20_combat_turn_speed;
extern f32 soldier_bot_l20_combat_turn_accel;
extern f32 soldier_bot_l20_patrol_speed;
extern f32 soldier_bot_l20_patrol_accel;
extern f32 soldier_bot_l20_patrol_turn_speed;
extern f32 soldier_bot_l20_patrol_turn_accel;
extern f32 soldier_bot_l20_flight_speed;
extern f32 soldier_bot_l20_flight_accel;
extern f32 soldier_bot_l20_flight_turn_speed;
extern f32 soldier_bot_l20_flight_turn_accel;
extern f32 soldier_bot_l20_launch_grow_step;
extern f32 soldier_bot_l20_jump_takeoff_frame;
extern f32 soldier_bot_l20_jump_apex_frame;
extern f32 soldier_bot_l20_jump_land_frame;
extern f32 soldier_bot_l20_repeat_fire_anim_speed;
extern f32 soldier_bot_l20_melee_reach;
extern f32 soldier_bot_l20_melee_anim_speed;
extern f32 soldier_bot_l20_melee_push;
extern f32 soldier_bot_l20_melee_hit_radius;
extern f32 soldier_bot_l20_moving_fire_anim_speed;
extern f32 soldier_bot_l20_ready_anim_speed;
extern f32 soldier_bot_l20_melee_start_distance;
extern f32 soldier_bot_l20_low_shot_distance;
extern f32 soldier_bot_l20_melee_hit_first_frame;
extern f32 soldier_bot_l20_melee_hit_last_frame;
extern f32 soldier_bot_l20_aim_tolerance_degrees;
extern f32 D_L20_001DF664;
extern f32 soldier_bot_l20_land_anim_height;
extern s32 soldier_bot_l20_ready_timeout;
extern s32 soldier_bot_l20_fire_delay;
extern s32 frame_counter;
extern u8 *shape_group_table;
extern struct CuboidTable *cuboid_table;
extern struct Moby *moby_array;
extern struct Moby *moby_array_d;
extern s32 moby_group_total;
extern s32 moby_group_total_d;
extern s16 *moby_groups[];
extern struct MapPathTable *map_path_table[];

__asm__(".extern D_L20_001DEBEC, 4");
__asm__(".extern D_L20_001DEBF0, 4");
__asm__(".extern D_L20_001DF5C0, 4");
__asm__(".extern D_L20_001DF5C4, 4");
__asm__(".extern D_L20_001DF5C8, 4");
__asm__(".extern D_L20_001DF5CC, 4");
__asm__(".extern D_L20_001DF5D0, 4");
__asm__(".extern D_L20_001DF5D4, 4");
__asm__(".extern D_L20_001DF5D8, 4");
__asm__(".extern D_L20_001DF5DC, 4");
__asm__(".extern D_L20_001DF5E0, 4");
__asm__(".extern D_L20_001DF5E4, 4");
__asm__(".extern D_L20_001DF5E8, 4");
__asm__(".extern D_L20_001DF5EC, 4");
__asm__(".extern D_L20_001DF610, 4");
__asm__(".extern D_L20_001DF618, 4");
__asm__(".extern D_L20_001DF61C, 4");
__asm__(".extern D_L20_001DF620, 4");
__asm__(".extern D_L20_001DF628, 4");
__asm__(".extern D_L20_001DF634, 4");
__asm__(".extern D_L20_001DF638, 4");
__asm__(".extern D_L20_001DF63C, 4");
__asm__(".extern D_L20_001DF640, 4");
__asm__(".extern D_L20_001DF644, 4");
__asm__(".extern D_L20_001DF648, 4");
__asm__(".extern D_L20_001DF64C, 4");
__asm__(".extern D_L20_001DF654, 4");
__asm__(".extern D_L20_001DF658, 4");
__asm__(".extern D_L20_001DF65C, 4");
__asm__(".extern D_L20_001DF660, 4");
__asm__(".extern D_L20_001DF664, 4");
__asm__(".extern D_L20_001DF670, 4");
__asm__(".extern D_L20_001DF668, 4");
__asm__(".extern D_L20_001DF66C, 4");
__asm__(".extern D_L20_001E02D8, 4");
__asm__(".extern D_L20_001E029C, 4");

#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x220];
    /* 0x220 */ vu0_q unk_220;
    /* 0x230 */ u8 pad_230[0x120];
    /* 0x350 */ vu0_q unk_350;
} SoldierBotL20UpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 *unk_40;
} SoldierBotL20UpdateShapeGroupTableView;


/* Returns 1 if a is less than b, else 0. */
static __inline__ s32 f_lt(f32 a, f32 b) { return a < b; }
/* Returns 1 if a is less than or equal to b, else 0. */
static __inline__ s32 f_le(f32 a, f32 b) { return a <= b; }

/* Per-frame update of a two-moby enemy (itself and the partner at pvar 0x3EC): handles death,
   then animation and state changes by sub-state and state, covering waking on a trigger, path
   following, attacks and the dive with damage. */
void soldier_bot_l20_update(struct Moby *moby) {
    struct SoldierBotVars *pvars;
    vu0_q point[1];
    vu0_q spA0;
    vu0_q spB0;
    vu0_q spC0;
    vu0_q spD0;
    vu0_q spE0;

    pvars = ((struct Moby *)moby)->pvar;
    if ((pvars->unk_3C8 != 0) && (moby->state == 7)) {
        return;
    }
    if (soldier_bot_l20_update_common(moby) != 0) {
        moby_remove_front(moby);
        return;
    }
    if (final_boss_phase_two_started == 0) {
        return;
    }
    if (final_boss_defeated != 0) {
        moby_remove_front(pvars->torso);
        moby_remove_front(moby);
        return;
    }
    if (pvars->delayed != 0) {
        moby->mode_flags |= 0x100;
    }
    if (pvars->damage.health <= 0.0f) {
        class_sound_play(9, 0, pvars->torso, 0x1610);
        soldier_bot_l20_remove(moby, 0);
        explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_front(moby);
        return;
    }
    switch (moby->behavior) {
    case 0:
        if ((moby_substate_entered(moby) != 0) && (pvars->alert_delay == 0)) {
            pvars->alert_delay = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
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
        if (((pvars->target_seen == 1) && (timer_tick_short(&pvars->alert_delay) != 0)) || (pvars->alerted != 0)) {
            pvars->torso->mode_flags &= 0xFFFD;
            pvars->torso->mode_flags &= 0xFFFB;
            moby_set_state(moby, 0xA, 2);
            if (pvars->waiting != 0) {
                teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->torso, &pvars->torso->position, &pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->waiting = 0;
            }
        }
        break;
    case 1:
        if ((pvars->target_seen == 1) || (pvars->alerted != 0)) {
            moby_set_state(moby, 0xA, 2);
        }
        break;
    case 2:
        if (moby_substate_entered(moby) != 0) {
            pvars->torso->mode_flags &= 0xFFFD;
            pvars->torso->mode_flags &= 0xFFFB;
            pvars->torso->mode_flags &= 0xFFFE;
            pvars->torso->mode_flags &= 0xFFBF;
            moby->mode_flags &= 0xFFBA;
        } else if (pvars->target_seen != 1) {
            moby_set_state(moby, 1, 1);
            soldier_bot_anim_blend(moby, 8, 0, 8);
            pvars->lose_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            if (moby->class_byte == 0) {
                if ((moby->group < moby_group_total_d) && (moby_groups[moby->group] != 0)) {
                    alert_group_e81e0(moby->group, 0);
                }
            }
        }
        break;
    case 3:
        if (moby_substate_entered(moby) != 0) {
            if (moby->class_byte == 0) {
                if ((moby->group < moby_group_total_d) && (moby_groups[moby->group] != 0)) {
                    alert_group_e81e0(moby->group, 0);
                }
            }
            if ((moby->prev_seq == 0x10) || (moby->cur_seq == 0x10)) {
                moby->anim_speed = D_L20_001DF664;
                pvars->torso->anim_speed = D_L20_001DF664;
            }
            moby_play_sound(4, 0, moby);
        }
        {
        s32 r = enemy_knockback_update(moby, &pvars->reaction);
        if (pvars->damage.health <= 0.0f) {
            soldier_bot_l20_remove(moby, 0);
            moby_play_sound(5, 0, moby);
            explosion_spawn(&moby->position, 0, 0xA, 0xA, 0xA, 0xA, 0x1E, 0, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_front(moby);
            return;
        }
        if (r & 2) {
            moby_set_state(moby, 0xA, 2);
            if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (soldier_bot_distance_to_moby(moby, pvars->target) < soldier_bot_l20_melee_start_distance)) {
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
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, soldier_bot_l20_patrol_accel * 0.00040000002f, soldier_bot_l20_patrol_speed * 0.020000001f,
                              soldier_bot_l20_patrol_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_patrol_turn_speed * 0.017453292f * 0.020000001f);
            if (pvars->patrol_path != -1) {
                struct MapPathTable *p;
                f32 d;
                u8 c;
                soldier_bot_anim_blend(moby, 4, 0, 8);
                p = map_path_table[pvars->patrol_path];
                point[0] = *(vu0_q *)&p->pts;
                d = soldier_bot_distance_to_point(moby, point);
                spA0 = ((vu0_q *)p)[p->count];
                c = f_lt(soldier_bot_distance_to_point(moby, &spA0), d);
                if (c) {
                    walker_set_path(moby, p, 0, p->count - 1);
                } else {
                    walker_set_path(moby, p, p->count - 1, 0);
                }
            } else if (pvars->flying != 0) {
                moby_anim_blend_front(moby, 0x13, 0, 0);
                moby_anim_blend_front(pvars->torso, 2, 0, 0);
                pvars->walker.flags |= 0x404;
            } else if (moby->behavior == 1) {
                soldier_bot_anim_blend(moby, 0, 0, 8);
            } else {
                soldier_bot_anim_blend(moby, 2, 0, 8);
            }
        }
        if (pvars->patrol_path != -1) {
            s32 r;
            if (pvars->delayed != 0) {
                r = map_path_start_by_index(moby, pvars->patrol_path);
            } else {
                r = walker_follow_path_by_index(moby, pvars->patrol_path);
            }
            if (r != 0) {
                moby_set_state(moby, 1, -1);
            }
        } else if (rand_below(0xFA) == 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                if (moby->behavior == 1) {
                    moby_anim_blend_front(pvars->torso, 1, 0, 8);
                } else {
                    moby_anim_blend_front(pvars->torso, 3, 0, 8);
                }
            } else if (moby->behavior == 1) {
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
        if (frame_counter >= 3) {
            struct Moby *t = &moby_array[pvars->wait_moby];
            struct DamageRecord *hp = moby_damage_record(t);
            if ((t == 0) || (t->state == 0xFE) || (t->state == 0xFD) || ((hp != 0) && (hp->health <= 0.0f))) {
                *(vu0_q *)&pvars->goal = *(vu0_q *)&((struct Moby *)&moby_array_d[pvars->wait_moby])->position;
                if (timer_tick(&pvars->appear_timer) != 0) {
                    pvars->waiting = 0;
                    pvars->wait_moby = -1;
                    moby_set_state(moby, 1, 0);
                    teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    teleport_fade_start(pvars->torso, &pvars->torso->position, &pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    pvars->torso->mode_flags |= 2;
                    pvars->torso->mode_flags |= 4;
                }
            }
        }
        break;
    case 4:
        if ((frame_counter >= 3) && (moby_group_count(pvars->wait_group, -1, 1) == 0)) {
            if (timer_tick(&pvars->appear_timer) != 0) {
                pvars->waiting = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->torso, &pvars->torso->position, &pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->torso->mode_flags |= 2;
                pvars->torso->mode_flags |= 4;
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            pvars->step = 0;
        }
        if (frame_counter >= 3) {
            if (pvars->step == 0) {
                if (pvars->group_left > 0) {
                    s16 *l;
                    pvars->step = 1;
                    l = moby_groups[moby->group];
                    if ((l != 0) && (moby->group < moby_group_total)) {
                        s16 *q = l;
                        do {
                            ((struct SoldierBotVars *)((struct Moby *)&moby_array[*q & 0x7FFF])->pvar)->group_left--;
                        } while (*q++ >= 0);
                    }
                }
                if (pvars->step == 0) {
                    break;
                }
            }
            if (timer_tick(&pvars->appear_timer) != 0) {
                pvars->waiting = 0;
                moby_set_state(moby, 1, 0);
                teleport_fade_start(moby, &moby->position, &moby->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                teleport_fade_start(pvars->torso, &pvars->torso->position, &pvars->torso->rotation, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->torso->mode_flags |= 2;
                pvars->torso->mode_flags |= 4;
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            pvars->reaction.light_hit_share = 2.0f;
            pvars->reaction.heavy_hit_share = 2.0f;
        }
        if (pvars->grow < 1.0f) {
            pvars->grow += soldier_bot_l20_launch_grow_step;
            if (pvars->grow > 1.0f) {
                pvars->grow = 1.0f;
            }
            moby->scale = moby->pclass->scale * pvars->grow;
            pvars->torso->scale = pvars->torso->pclass->scale * pvars->grow;
        }
        if (pvars->deployer != 0) {
            pvars->deployer->collision = 0;
        }
        if (walker_jump_step(moby, soldier_bot_l20_jump_takeoff_frame, soldier_bot_l20_jump_apex_frame, soldier_bot_l20_jump_land_frame) != 0) {
            moby->anim_speed = 1.0f;
            pvars->torso->anim_speed = 1.0f;
            walker_step_in_place(moby);
            pvars->reaction.heavy_hit_share = 0.3f;
            *(s32 *)&pvars->reaction.light_hit_share = 0;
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
            walker_set_params(moby, soldier_bot_l20_patrol_accel * 0.00040000002f, soldier_bot_l20_patrol_speed * 0.020000001f,
                              soldier_bot_l20_patrol_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_patrol_turn_speed * 0.017453292f * 0.020000001f);
        }
        {
        if (vec_distance_xy(&moby->position, &pvars->start_point) > 0.5f) {
            walker_step_facing_point(moby, &pvars->start_point);
        } else {
            walker_step(moby, &pvars->start_point, pvars->start_yaw);
        }
        if (pvars->target_seen == 1) {
            moby_set_state(moby, 0xA, 2);
        } else if (vec_distance_xy(&moby->position, &pvars->start_point) <= pvars->walker.stop_distance) {
            if (pvars->walker.turn_limit < fabs_asm(angle_between(moby->rotation.z, pvars->start_yaw))) {
                walker_turn_towards(moby, pvars->start_yaw);
            } else {
                walker_set_params(moby, soldier_bot_l20_combat_accel * 0.00040000002f, soldier_bot_l20_combat_speed * 0.020000001f,
                                  soldier_bot_l20_combat_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_combat_turn_speed * 0.017453292f * 0.020000001f);
                moby_set_state(moby, 1, 0);
                soldier_bot_anim_blend(moby, 0, 0, 8);
            }
        }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            f32 a;
            moby->pending_flags &= 0xFE;
            soldier_bot_l20_alert_group(moby);
            if (pvars->legs_and_torso != 0) {
                walker_set_params(moby, soldier_bot_l20_patrol_accel * 0.00040000002f, soldier_bot_l20_patrol_speed * 0.020000001f,
                                  soldier_bot_l20_patrol_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_patrol_turn_speed * 0.017453292f * 0.020000001f);
            } else if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                walker_set_params(moby, soldier_bot_l20_flight_accel * 0.00040000002f, soldier_bot_l20_flight_speed * 0.020000001f,
                                  soldier_bot_l20_flight_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_flight_turn_speed * 0.017453292f * 0.020000001f);
            } else {
                walker_set_params(moby, soldier_bot_l20_combat_accel * 0.00040000002f, soldier_bot_l20_combat_speed * 0.020000001f,
                                  soldier_bot_l20_combat_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_combat_turn_speed * 0.017453292f * 0.020000001f);
            }
            pvars->step = 0;
            a = rand_range(5.0f, 10.0f) * 0.017453292f;
            if (rand_below(2) != 0) {
                a = -a;
            }
            pvars->weave_yaw = a;
        }
        switch (*(u32 *)&pvars->move_mode) {
        case 0:
            {
            if (moby_state_entered(moby) != 0) {
                soldier_bot_l20_start_idle_anim(moby);
                nav_goal_set_moby(moby, pvars->target, &pvars->nav_goal.waypoint.x);
            }
            if (pvars->target != pvars->nav_goal.goal_moby) {
                nav_goal_set_moby(moby, pvars->target, &pvars->nav_goal.waypoint.x);
            }
            nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
            walker_step_weaving(moby, &pvars->nav_goal.waypoint.x, pvars->weave_yaw);
            if (soldier_bot_l20_target_ahead(moby) != 0) {
                if ((moby->state_time >= 0x33) && ((moby->state_time >= 0x65) || (rand_below(0x32) == 0)) && (soldier_bot_path_clear_high(moby) != 0)) {
                    if (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    }
                }
            }
            }
            break;
        case 1:
            if (moby_state_entered(moby) != 0) {
                soldier_bot_l20_start_idle_anim(moby);
                if (pvars->delayed == 0) {
                    nav_goal_set_moby(moby, pvars->target, &pvars->nav_goal.waypoint.x);
                }
            }
            if (pvars->delayed != 0) {
                walker_frame_move_to(moby, &pvars->target->position);
            } else {
                u8 *r = &pvars->nav_goal.waypoint.x;
                if (pvars->target != pvars->nav_goal.goal_moby) {
                    nav_goal_set_moby(moby, pvars->target, r);
                }
                nav_goal_update(moby, r, 0, 0);
                walker_step_weaving(moby, r, pvars->weave_yaw);
            }
            break;
        case 4:
            point[0] = *(vu0_q *)&pvars->goal;
            if (soldier_bot_distance_to_point(moby, point) < 0.75f) {
                if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
                    moby_set_state(moby, 0xD, -1);
                } else {
                    moby_set_state(moby, 0xB, -1);
                }
                *(s32 *)&moby->anim_speed = 0;
                *(s32 *)&pvars->torso->anim_speed = 0;
                pvars->shots = 0;
            } else {
                if (moby_state_entered(moby) != 0) {
                    soldier_bot_l20_start_idle_anim(moby);
                    if (pvars->delayed == 0) {
                        spA0 = *(vu0_q *)&pvars->goal;
                        nav_goal_set_point(moby, &spA0, &pvars->nav_goal.waypoint.x);
                    }
                }
                if (pvars->delayed != 0) {
                    walker_frame_move_to(moby, &pvars->goal);
                } else {
                    u8 *r = &pvars->nav_goal.waypoint.x;
                    nav_goal_update(moby, r, 0, 0);
                    walker_step_facing_point(moby, r);
                }
            }
            break;
        case 5:
            point[0] = *(vu0_q *)&pvars->goal;
            if (soldier_bot_distance_to_point(moby, point) < 0.75f) {
                pvars->unk_388 = -1;
                soldier_bot_l20_pick_mode(moby);
                moby_set_state(moby, 0xA, 2);
            } else {
                if (moby_state_entered(moby) != 0) {
                    soldier_bot_l20_start_idle_anim(moby);
                    if (pvars->delayed == 0) {
                        spA0 = *(vu0_q *)&pvars->goal;
                        nav_goal_set_point(moby, &spA0, &pvars->nav_goal.waypoint.x);
                    }
                }
                if (pvars->delayed != 0) {
                    walker_frame_move_to(moby, &pvars->goal);
                } else {
                    u8 *r = &pvars->nav_goal.waypoint.x;
                    nav_goal_update(moby, r, 0, 0);
                    walker_step_facing_point(moby, r);
                }
            }
            break;
        case 3:
            if (moby_state_entered(moby) != 0) {
                struct MapPathTable *p;
                soldier_bot_l20_start_idle_anim(moby);
                p = map_path_table[pvars->attack_path];
                if (pvars->mode_done != 0) {
                    f32 d;
                    u8 c;
                    point[0] = *(vu0_q *)&p->pts;
                    d = soldier_bot_distance_to_point(moby, point);
                    spA0 = ((vu0_q *)p)[p->count];
                    c = f_lt(soldier_bot_distance_to_point(moby, &spA0), d);
                    if (c) {
                        walker_set_path(moby, map_path_table[pvars->attack_path], 0, p->count - 1);
                    } else {
                        walker_set_path(moby, map_path_table[pvars->attack_path], p->count - 1, 0);
                    }
                    pvars->mode_done = 0;
                }
            }
            {
            s32 r;
            if (pvars->delayed != 0) {
                r = map_path_start_by_index(moby, pvars->attack_path);
            } else {
                r = walker_follow_path_by_index(moby, pvars->attack_path);
            }
            if (r != 0) {
                pvars->shots = 0;
                pvars->mode_done = 1;
                if (soldier_bot_path_clear_high(moby) != 0) {
                    if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (soldier_bot_path_clear_low(moby) == 0)) {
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
            if (moby_state_entered(moby) != 0) {
                struct MapPathTable *p;
                if (pvars->unk_3F8 != 0) {
                    if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (pvars->flying == 0)) {
                        moby_set_state(moby, 0x11, -1);
                    }
                } else {
                    soldier_bot_l20_start_idle_anim(moby);
                }
                p = map_path_table[pvars->enter_path];
                if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                    walker_set_params(moby, soldier_bot_l20_flight_accel * 0.00040000002f, pvars->enter_speed * 0.020000001f,
                                      soldier_bot_l20_flight_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_flight_turn_speed * 0.017453292f * 0.020000001f);
                }
                if (pvars->mode_done != 0) {
                    f32 d;
                    u8 c;
                    point[0] = *(vu0_q *)&p->pts;
                    d = soldier_bot_distance_to_point(moby, point);
                    spA0 = ((vu0_q *)p)[p->count];
                    c = f_lt(soldier_bot_distance_to_point(moby, &spA0), d);
                    if (c) {
                        walker_set_path(moby, map_path_table[pvars->enter_path], 0, p->count - 1);
                    } else {
                        walker_set_path(moby, map_path_table[pvars->enter_path], p->count - 1, 0);
                    }
                    pvars->mode_done = 0;
                }
            }
            {
            s32 r;
            if (pvars->delayed != 0) {
                r = map_path_start_by_index(moby, pvars->enter_path);
            } else {
                r = walker_follow_path_by_index(moby, pvars->enter_path);
            }
            if (r != 0) {
                pvars->mode_done = 1;
                pvars->enter_path = -1;
                soldier_bot_l20_pick_mode(moby);
                moby_set_state(moby, 0xA, 2);
                if ((pvars->unk_3F8 != 0) && (pvars->flying == 0)) {
                    moby_set_state(moby, 0x12, -1);
                }
            }
            }
            break;
        case 6:
            {
            s32 ok = moby_state_entered(moby);
            if (ok != 0) {
                soldier_bot_l20_start_idle_anim(moby);
                if (pvars->area != -1) {
                    if ((((SoldierBotL20UpdateShapeGroupTable *)shape_group_table)->e[pvars->area].cnt != 0) && (pvars->mode_done != 0)) {
                        s32 k;
                        pvars->mode_done = 0;
                        *(vu0_q *)&((SoldierBotL20UpdateData *)((u8 *)pvars))->unk_350 = *(vu0_q *)&((Cuboid *)((u8 *)cuboid_table + (*((SoldierBotL20UpdateShapeGroupTableView *)(shape_group_table + pvars->area * 0x30))->unk_40 << 7)))->position;
                        for (k = 0; k < ((SoldierBotL20UpdateShapeGroupTable *)shape_group_table)->e[pvars->area].cnt; k++) {
                            struct CuboidTable *s = &cuboid_table[(((SoldierBotL20UpdateShapeGroupTableView *)(shape_group_table + pvars->area * 0x30))->unk_40)[k]];
                            f32 d;
                            u8 c;
                            point[0] = s->pos;
                            spA0 = *(vu0_q *)&pvars->aim_point;
                            d = soldier_bot_point_distance(moby, point, &spA0);
                            spB0 = *(vu0_q *)&pvars->goal;
                            spC0 = *(vu0_q *)&((SoldierBotL20UpdateData *)((u8 *)pvars))->unk_220;
                            {
                            s32 r = (soldier_bot_point_distance(moby, &spB0, &spC0) < d) || (spD0 = *(vu0_q *)&pvars->goal, soldier_bot_distance_to_point(moby, &spD0) < 2.0f);
                            c = r;
                            }
                            if (c) {
                                spE0 = s->pos;
                                if (soldier_bot_distance_to_point(moby, &spE0) > 2.0f) {
                                    *(vu0_q *)&pvars->goal = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                if (vec_distance(&moby->position, &pvars->goal) < 1.0f) {
                    pvars->mode_done = 1;
                    if (soldier_bot_path_clear_high(moby) != 0) {
                        moby_set_state(moby, 0xB, -1);
                    } else {
                        moby_set_state(moby, 0xA, -1);
                    }
                } else {
                    walker_step_facing_point(moby, &pvars->goal);
                }
            } else if (vec_distance_xy(&moby->position, &pvars->goal) < 1.0f) {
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
                walker_frame_move_to(moby, &pvars->goal);
            } else {
                walker_step_facing_point(moby, &pvars->goal);
            }
            }
            break;
        }
        if (pvars->fires_on_the_move != 0) {
            if (pvars->flying != 0) {
                point[0] = *(vu0_q *)&pvars->aim_point;
                soldier_bot_face_point(moby, point);
            }
            if (pvars->fires_on_the_move != 0) {
                if ((pvars->torso->anim_flags & 2) && (pvars->step == 0) && (soldier_bot_l20_target_ahead(moby) != 0)) {
                    if ((((moby->class_byte == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0)) || (pvars->damage.infected != 0)) && (soldier_bot_path_clear_high(moby) != 0)) {
                        if ((moby->group < moby_group_total) && (moby_groups[moby->group] != 0)) {
                            alert_group_e81e0(moby->group, 1);
                            moby->class_byte = 0;
                        }
                        moby_anim_blend_front(pvars->torso, 7, 0, 8);
                        pvars->torso->anim_speed = soldier_bot_l20_moving_fire_anim_speed;
                        pvars->step = 1;
                        pvars->shots = 0;
                    }
                } else if ((pvars->step == 1) && (pvars->torso->anim_flags & 2)) {
                    moby_anim_blend_front(pvars->torso, 8, 0, 0);
                    pvars->torso->anim_speed = soldier_bot_l20_moving_fire_anim_speed;
                    pvars->step = 2;
                    soldier_bot_l20_fire(moby);
                } else if ((pvars->step == 2) && (pvars->torso->anim_flags & 2)) {
                    if (++pvars->shots >= 3) {
                        moby_anim_blend_front(pvars->torso, 0xA, 0, 0);
                        pvars->torso->anim_speed = soldier_bot_l20_moving_fire_anim_speed;
                        pvars->step = 3;
                    } else {
                        soldier_bot_l20_fire(moby);
                    }
                } else if ((pvars->step == 3) && (pvars->torso->anim_flags & 2)) {
                    if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                        moby_anim_blend_front(pvars->torso, 2, 0, 0);
                    } else if (pvars->legs_and_torso != 0) {
                        moby_anim_blend_front(pvars->torso, 5, 0, 0);
                    } else {
                        moby_anim_blend_front(pvars->torso, 6, 0, 0);
                    }
                    pvars->step = 0;
                    pvars->torso->anim_speed = 1.0f;
                    if ((moby->group < moby_group_total_d) && (moby_groups[moby->group] != 0)) {
                        alert_group_e81e0(moby->group, 0);
                    }
                }
            }
        }
        if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (vec_distance_xy(&moby->position, &pvars->target->position) < soldier_bot_l20_melee_start_distance)) {
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                moby_anim_blend_front(pvars->torso, 7, 0, 8);
                pvars->torso->anim_speed = soldier_bot_l20_ready_anim_speed;
            } else if (((vec_distance_xy(&moby->position, &pvars->target->position) < soldier_bot_l20_low_shot_distance) || (rand_below(2) != 0)) && (soldier_bot_path_clear_low(moby) != 0)) {
                if (soldier_bot_is_in_flight_anim(moby) == 0) {
                    soldier_bot_anim_blend(moby, 0xB, 0, 8);
                } else {
                    moby_anim_blend_front(pvars->torso, 7, 0, 8);
                    moby_anim_blend_front(moby, 0xC, 0, 8);
                    moby->anim_speed = soldier_bot_l20_ready_anim_speed;
                    pvars->torso->anim_speed = soldier_bot_l20_ready_anim_speed;
                }
            } else {
                soldier_bot_anim_blend(moby, 7, 0, 8);
                moby->anim_speed = soldier_bot_l20_ready_anim_speed;
                pvars->torso->anim_speed = soldier_bot_l20_ready_anim_speed;
            }
        }
        {
        f32 lim = 0.0f;
        if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
            lim = soldier_bot_l20_aim_tolerance_degrees * 0.017453292f;
        }
        if (lim < angle_between(moby->rotation.z, fast_atan2(pvars->aim_point.x - moby->position.x, pvars->aim_point.y - moby->position.y))) {
            point[0] = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point(moby, point);
        } else {
            soldier_bot_l20_walker_move(moby);
        }
        }
        if (pvars->torso->anim_flags & 2) {
            moby_set_state(moby, 0xC, -1);
            if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
                *(s32 *)&moby->anim_speed = 0;
            }
            *(s32 *)&pvars->torso->anim_speed = 0;
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                moby_anim_blend_front(pvars->torso, 8, 0, 0);
            } else if (soldier_bot_is_in_flight_anim(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xC, 0, 0);
            } else {
                soldier_bot_anim_blend(moby, 8, 0, 0);
            }
            moby->anim_speed = 1.0f;
            pvars->torso->anim_speed = 1.0f;
        }
        {
        f32 lim = 0.0f;
        if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
            lim = soldier_bot_l20_aim_tolerance_degrees * 0.017453292f;
        }
        if (lim < angle_between(moby->rotation.z, fast_atan2(pvars->aim_point.x - moby->position.x, pvars->aim_point.y - moby->position.y))) {
            point[0] = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point(moby, point);
        } else {
            soldier_bot_l20_walker_move(moby);
        }
        }
        if (((soldier_bot_l20_fire_delay * 5 + 2) / 6 < moby->state_time) && ((pvars->damage.infected != 0) || ((moby->class_byte == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0)))) {
            moby_set_state(moby, 0xE, -1);
            if ((moby->group < moby_group_total_d) && (moby_groups[moby->group] != 0)) {
                alert_group_e81e0(moby->group, 1);
                moby->class_byte = 0;
            }
        } else if (((soldier_bot_l20_ready_timeout * 5 + 2) / 6 < moby->state_time) || (soldier_bot_l20_target_ahead(moby) == 0)) {
            moby_set_state(moby, 0xA, 2);
            if (moby->class_byte == 0) {
                if ((moby->group < moby_group_total) && (moby_groups[moby->group] != 0)) {
                    alert_group_e81e0(moby->group, 0);
                }
            }
        } else if ((soldier_bot_l20_in_thruster_anim(moby) == 0) && (vec_distance_xy(&moby->position, &pvars->target->position) < soldier_bot_l20_melee_start_distance)) {
            moby_set_state(moby, 0xA, -1);
            moby_set_state(moby, 0x10, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            if (soldier_bot_is_in_flight_anim(moby) == 0) {
                pvars->step = 0;
                moby_anim_blend_front(moby, 0xB, 0, 8);
                moby_anim_blend_front(pvars->torso, 2, 0, 8);
            } else {
                pvars->step = 1;
                moby_anim_blend_front(moby, 0xC, 0, 8);
                moby_anim_blend_front(pvars->torso, 2, 0, 8);
            }
        }
        if (angle_between(moby->rotation.z, fast_atan2(pvars->aim_point.x - moby->position.x, pvars->aim_point.y - moby->position.y)) > soldier_bot_l20_aim_tolerance_degrees * 0.017453292f) {
            point[0] = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point(moby, point);
        } else {
            soldier_bot_l20_walker_move(moby);
        }
        if ((pvars->step == 0) && (moby->anim_flags & 2)) {
            pvars->step = 1;
            moby_anim_blend_front(moby, 0xC, 0, 8);
            moby_anim_blend_front(pvars->torso, 2, 0, 8);
        } else if ((pvars->step == 1) && (moby->state_time >= 0x65)) {
            if ((pvars->damage.infected != 0) || ((moby->class_byte == 0) && (soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0))) {
                if ((moby->group < moby_group_total_d) && (moby_groups[moby->group] != 0)) {
                    alert_group_e81e0(moby->group, 1);
                    moby->class_byte = 0;
                }
                if ((soldier_bot_path_clear_low(moby) != 0) && ((vec_distance_xy(&moby->position, &pvars->target->position) < soldier_bot_l20_low_shot_distance) || (rand_below(3) == 0))) {
                    moby_anim_blend_front(moby, 0xC, 0, 8);
                    moby_anim_blend_front(pvars->torso, 7, 0, 8);
                    pvars->step = 3;
                } else {
                    moby_anim_blend_front(moby, 0xE, 0, 8);
                    moby_anim_blend_front(pvars->torso, 7, 0, 8);
                    pvars->step = 3;
                }
            }
        } else if ((pvars->step == 2) && (moby->anim_flags & 2)) {
            soldier_bot_anim_blend(moby, 8, 0, 8);
            pvars->step = 3;
            moby->anim_speed = soldier_bot_l20_ready_anim_speed;
            pvars->torso->anim_speed = soldier_bot_l20_ready_anim_speed;
        } else if ((pvars->step == 3) && ((moby->anim_flags & 2) || (pvars->torso->anim_flags & 2))) {
            moby_set_state(moby, 0xC, -1);
            *(s32 *)&moby->anim_speed = 0;
            *(s32 *)&pvars->torso->anim_speed = 0;
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            pvars->alerted = 0;
            pvars->shots++;
            soldier_bot_l20_fire(moby);
            if (soldier_bot_l20_in_thruster_anim(moby) == 0) {
                moby_anim_blend_front(pvars->torso, 0xC, 0, 2);
                if (soldier_bot_is_in_flight_anim(moby) != 0) {
                    if (moby->cur_seq != 0xD) {
                        moby_anim_blend_front(moby, 0xD, 0, 2);
                    }
                } else if ((moby->prev_seq == 7) && (moby->cur_seq != 9)) {
                    moby_anim_blend_front(moby, 9, 0, 2);
                }
            }
            pvars->torso->anim_speed = soldier_bot_l20_repeat_fire_anim_speed;
            moby->anim_speed = soldier_bot_l20_repeat_fire_anim_speed;
        }
        soldier_bot_l20_walker_move(moby);
        if (pvars->torso->anim_flags & 2) {
            s32 go = 0;
            if ((soldier_bot_l20_no_ally_in_line_of_fire(moby) != 0) && (((soldier_bot_is_in_flight_anim(moby) != 0) && (soldier_bot_path_clear_low(moby) != 0)) || (soldier_bot_path_clear_high(moby) != 0))) {
                go = 1;
            }
            if ((pvars->shots < 0xA) && (go != 0)) {
                moby_set_state(moby, 0xE, -1);
            } else {
                pvars->shots = 0;
                pvars->alerted = 0;
                moby_set_state(moby, 0xF, -1);
            }
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            if (moby->class_byte == 0) {
                if ((moby->group < moby_group_total_d) && (moby_groups[moby->group] != 0)) {
                    alert_group_e81e0(moby->group, 0);
                }
            }
            if ((u32)(pvars->move_mode - 4) < 2) {
                if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                    moby_set_state(moby, 0xC, -1);
                } else {
                    if (soldier_bot_is_in_flight_anim(moby) != 0) {
                        moby_set_state(moby, 0xC, -1);
                    } else if (soldier_bot_path_clear_low(moby) == 0) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0xC, -1);
                    }
                    break;
                }
            } else if (soldier_bot_l20_in_thruster_anim(moby) != 0) {
                moby_anim_blend_front(pvars->torso, 0xE, 0, 8);
            } else if (soldier_bot_is_in_flight_anim(moby) != 0) {
                soldier_bot_anim_blend(moby, 0xE, 0, 8);
            } else {
                soldier_bot_anim_blend(moby, 0xA, 0, 8);
            }
        }
        soldier_bot_l20_walker_move(moby);
        if (pvars->torso->anim_flags & 2) {
            moby_set_state(moby, 0xA, 2);
            *(s32 *)&moby->anim_speed = 0;
            *(s32 *)&pvars->torso->anim_speed = 0;
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            nav_goal_set_moby(moby, pvars->target, &pvars->nav_goal.waypoint.x);
            if (soldier_bot_is_in_flight_anim(moby) == 0) {
                if (vec_distance_xy(&moby->position, &pvars->aim_point) <= soldier_bot_l20_melee_reach) {
                    pvars->step = 2;
                    if ((moby->prev_seq != 0xF) && (moby->cur_seq != 0xF)) {
                        soldier_bot_anim_blend(moby, 0xF, 0, 8);
                    }
                    moby->anim_speed = soldier_bot_l20_melee_anim_speed;
                    pvars->torso->anim_speed = soldier_bot_l20_melee_anim_speed;
                } else {
                    pvars->step = 1;
                    moby_anim_blend_front(moby, 6, 0, 8);
                }
            } else {
                pvars->step = 0;
                moby_anim_blend_front(moby, 0xE, 0, 8);
            }
        }
        if (pvars->step == 0) {
            u8 c;
            point[0] = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point(moby, point);
            if (moby->anim_flags & 2) {
                point[0] = *(vu0_q *)&pvars->aim_point;
                c = f_le(soldier_bot_distance_to_point(moby, point), soldier_bot_l20_melee_reach);
                if (!c) {
                    pvars->step = 1;
                    moby_anim_blend_front(moby, 6, 0, 0);
                } else {
                    pvars->step = 2;
                    soldier_bot_anim_blend(moby, 0xF, 0, 0);
                    moby->anim_speed = soldier_bot_l20_melee_anim_speed;
                    pvars->torso->anim_speed = soldier_bot_l20_melee_anim_speed;
                }
            }
        } else if (pvars->step == 1) {
            u8 c;
            if (pvars->delayed != 0) {
                walker_frame_move_to(moby, &pvars->target->position);
            } else {
                u8 *r = &pvars->nav_goal.waypoint.x;
                if (pvars->target != pvars->nav_goal.goal_moby) {
                    nav_goal_set_moby(moby, pvars->target, r);
                }
                nav_goal_update(moby, r, 0, 0);
                walker_step_facing_point(moby, r);
            }
            point[0] = *(vu0_q *)&pvars->aim_point;
            c = f_le(soldier_bot_distance_to_point(moby, point), soldier_bot_l20_melee_reach);
            if (c) {
                pvars->step = 2;
                soldier_bot_anim_blend(moby, 0xF, 0, 0);
                moby->anim_speed = soldier_bot_l20_melee_anim_speed;
                pvars->torso->anim_speed = soldier_bot_l20_melee_anim_speed;
            }
        } else if (pvars->step == 2) {
            f32 h = moby_anim_frame_number(moby);
            point[0] = *(vu0_q *)&pvars->aim_point;
            soldier_bot_face_point(moby, point);
            if ((soldier_bot_l20_melee_hit_first_frame < h) && (h < soldier_bot_l20_melee_hit_last_frame)) {
                moby_point_position_front(pvars->torso, 0, point);
                moby_point_position_front(pvars->torso, 1, &spA0);
                segment_closest_point(&spB0, point, &spA0, &pvars->aim_point);
                ball_damage_pushed(moby, soldier_bot_l20_melee_hit_radius, &spB0, 0x10001, (f32)pvars->damage.damage2, soldier_bot_l20_melee_push, 0, 1, 0);
            }
            if (pvars->torso->anim_flags & 2) {
                moby_set_state(moby, moby->prev_state, -1);
            }
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend_front(moby, 0x12, 0, 8);
            moby_anim_blend_front(pvars->torso, 2, 0, 8);
            pvars->walker.flags |= 0x404;
        }
        soldier_bot_l20_walker_move(moby);
        if (moby->anim_flags & 2) {
            moby_anim_blend_front(moby, 0x13, 0, 8);
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend_front(pvars->torso, 2, 0, 8);
            pvars->walker.flags &= ~4;
            pvars->walker.flags &= ~0x400;
        }
        soldier_bot_l20_walker_move(moby);
        if ((moby->prev_seq != 0x14) && (moby->cur_seq != 0x14)) {
            if (moby->position.z - pvars->walker.ground_z < soldier_bot_l20_land_anim_height) {
                moby_anim_blend_front(moby, 0x14, 0, 8);
            }
        } else if (moby->anim_flags & 2) {
            moby_set_state(moby, moby->prev_state, -1);
            *(s32 *)&moby->anim_speed = 0;
            *(s32 *)&pvars->torso->anim_speed = 0;
        }
        break;
    }
    soldier_bot_l20_frame_end(moby);
}
/* localdecomp:end func_L20_003FB6A8 */

/* localdecomp:start func_L20_003FDFE8 */
extern s32 soldier_bot_l20_init(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Shared per-frame work for the two-moby enemy: first-update setup, keeping the partner on joint
   0, hit reaction, color and damage record sharing, infection, and roster entry and target
   search. Returns 1 when the moby should be removed, else 0. */
s32 soldier_bot_l20_update_common(struct Moby * moby) {
    struct Moby *self = moby;

    struct SoldierBotVars *pvars = self->pvar;
    u8 previous_state;
    s32 in_alt_anim;
    s32 red;
    s32 green;
    s32 blue;

    if (self->state == 0) {
        if (soldier_bot_l20_init(self) != 0) {
            return 1;
        }
    }
    if (pvars->damage.swallowed != 0) {
        soldier_bot_l20_remove(self, 0);
        moby_remove(self);
        return 1;
    }
    if (pvars->torso != 0) {
        moby_point_position(self, 0, &pvars->torso->position);
        if ((*(unsigned long *)&self->update_dist & 0x104100000000L) != 0x4100000000L || self->collision != 0) {
            ((struct SoldierBotL20UpdateCommonRecord *)pvars->torso)->unk_F0 = 0;
            ((struct SoldierBotL20UpdateCommonRecord *)pvars->torso)->unk_F4 = 0;
            mat3_from_euler_vu0(pvars->torso->matrix, &pvars->torso->rotation);
            matrix_multiply(pvars->torso->matrix, self->matrix, pvars->torso->matrix);
        }
    }
    if (pvars->damage.life_state == 2) {
        soldier_bot_l20_remove(self, 0);
        return 1;
    }
    in_alt_anim = soldier_bot_l20_in_thruster_anim(self);
    previous_state = self->prev_state;
    if (enemy_take_hit(self, &*(u8 *)&pvars->reaction.pulse.timer, 0, 0, pvars->delayed) != 0) {
        if (self->prev_state == 2 || self->prev_state == 0x10 || self->prev_state == 0x11 || self->prev_state == 0x12) {
            self->prev_state = previous_state;
        }
        moby_anim_blend(self, self->cur_seq, 0, 2);
        moby_anim_blend(pvars->torso, pvars->torso->cur_seq, 0, 2);
        if (in_alt_anim != 0) {
            moby_anim_blend(self, self->cur_seq, 0, 0);
        }
        soldier_bot_l20_alert_group(self);
    }
    self->hit = 0xFF;
    if (pvars->torso != 0) {
        get_moby_color(self, &red, &green, &blue);
        moby_set_colour(pvars->torso, red, green, blue);
        moby_bangles_break_by_health(pvars->torso, ((struct SoldierBotL20UpdateCommonRecord *)pvars->torso)->unk_68 + 0x30, &pvars->damage.health);
    }
    enemy_infection_update(self, &pvars->damage.health, 0);
    if (pvars->damage.infected != 0) {
        pvars->legs_and_torso = 0;
        pvars->move_mode = 1;
        pvars->fires_on_the_move = 1;
        pvars->unk_398 = 0;
        if ((*(unsigned long *)&self->update_dist & 0x104100000000L) != 0x4100000000L || self->collision != 0) {
            if (0.0f < pvars->damage.health) {
                enemy_roster_add(self, 5);
            }
        }
        if (self->behavior == 0) {
            enemy_find_target(self, pvars->zone, pvars->zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(self, pvars->alert_zone, pvars->alert_zone_distance, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if ((*(unsigned long *)&self->update_dist & 0x104100000000L) != 0x4100000000L || self->collision != 0) {
            if (0.0f < pvars->damage.health) {
                enemy_roster_add(self, 3);
            }
        }
        if (self->behavior == 0) {
            enemy_find_target(self, pvars->zone, pvars->zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 1);
        } else {
            enemy_find_target(self, pvars->alert_zone, pvars->alert_zone_distance, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 1);
        }
    }
    return 0;
}
/* localdecomp:end func_L20_003FDFE8 */
