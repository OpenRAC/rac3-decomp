#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/spline.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/shared_render_records.h"
#include "structs/render_types.h"
#include "structs/moby.h"
#include "structs/cuboid.h"
extern s32 D_L06_001DD2D8_00349B48;
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);

/* localdecomp:start func_L06_00349B48 */
extern struct Hero hero_us;
extern LevelAreaList *D_L06_001DEA4C_00349B48;
extern Cuboid *D_L06_001DEE80_00349B48;
extern s32 D_L06_001E8458_00349B48 __attribute__((section(".data")));
extern vu0_q D_L06_001E8460_00349B48;
extern void *D_L06_0021CB00_00349B48[];
extern f32 D_L06_001DD2D0_00349B48;
__asm__(".extern D_L06_001DD2D8_00349B48, 4");
__asm__(".extern D_L06_001DD2D0_00349B48, 4");
extern void func_L06_0034F0B8_00349B48(void *);
extern void timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_remove_us(void *);
extern f32 moby_anim_frame_number(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 approach_float_us(void *, f32, f32);
extern void approach_eased_us(void *, f32, void *, f32, f32, f32);
extern s32 level_chunk_is_current_at(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void nav_goal_set_moby(void *, void *, void *);
extern void walker_step_facing_point(void *, void *);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_frame_move_to(void *, void *);
extern void func_L01_0032FE90_00349B48(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 ninjabot_side_wall_check(u8 *);
extern s32 ninjabot_pre_update(u8 *);
extern void ninjabot_die(u8 *, s32);
extern void ninjabot_throw(void *, void *, void *, void *, s32, s32, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, f32, s32, f32, s32, s32, s32);
extern s32 vec_move_towards(void *, void *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 nav_goal_update_us(void *, void *, s32, s32);
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad_00[0x980];
    /* 0x980 */ vu0_q unk_980;
} NinjabotUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ s32 *unk_40;
} NinjabotUpdateDataView;


/*
 * Per-frame update of the Ninjabot. After the shared checks (which may remove it) it reacts to
 * hits, then picks the next state and animation from its AI mode, and runs the current state:
 * walking, jumping between points, attacking and throwing.
 */
void ninjabot_update_us(struct Moby *m) {
    WalkerThrowerUpdateView sp90;
    WalkerThrowerUpdateView spA0;
    WalkerThrowerUpdateView spB0;
    WalkerThrowerUpdateView spC0;
    WalkerThrowerUpdateView spD0;
    WalkerThrowerUpdateView spE0;
    WalkerThrowerUpdateView spF0;
    WalkerThrowerUpdateView sp100;
    WalkerThrowerUpdateView sp110;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_14;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f14_3;
    f32 angle;
    f32 distance;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 var_f0;
    f32 var_f22;
    s32 *path;
    s32 temp_a0_10;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a3;
    s32 temp_s0_2;
    s32 temp_s0_6;
    s32 temp_s2;
    s32 damage;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_10;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a1_5;
    s32 var_a1_6;
    s32 var_a1_7;
    s32 var_a1_8;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_condition_bit;
    s32 var_condition_bit_2;
    s32 var_condition_bit_3;
    s32 var_condition_bit_4;
    s32 var_condition_bit_5;
    s32 var_condition_bit_6;
    s32 var_condition_bit_7;
    s32 var_condition_bit_8;
    s32 var_condition_bit_9;
    s32 var_s2;
    u8 temp_a0;
    u8 temp_v0_2;
    u8 temp_v1;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 prev_seq;
    void *temp_a1_2;
    void *target;
    void *temp_s0;
    void *pos;
    void *temp_s0_11;
    void *temp_s0_12;
    void *temp_s0_13;
    void *temp_s0_14;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1_2;
    void *temp_s1_3;
    void *temp_s1_4;
    void *temp_s1_5;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s3;
    void *temp_s4;
    NinjabotPvarsRecord *pv;
    void *temp_s7_2;
    void *temp_v0_7;
    struct Moby *ratchet;
    struct Moby *temp_v0_9;
    void *temp_v1_6;
    void *var_a0_2;
    void *var_a0_3;
    void *point;
    void *var_s0;
    void *var_s1;

    pv = m->pvar;
    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    if ((pv->start_hidden != 0) && (m->state == 0x25)) {
        return;
    }
    if ((ninjabot_pre_update((u8 *)m) != 0) || (((NinjabotPvars *)pv)->d[0x908/8] != 0)) {
        moby_remove_us(m);
        return;
    }
    if ((pv->damage.health > 0.0f) && (hero_us.health <= 0) && (m->anim_flags & 2) && (m->behavior != 4)) {
        if (m->cur_seq != 0x12) {
            moby_anim_blend_us(m, 0x12, 0, 10);
        }
        moby_set_state(m, 0x18, 4);
        if ((void *)hero_us.attacker == m) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
            moby_set_state(m, 0x19, -1);
        }
    }
    if ((pv->reaction.death_sequence == 0xFF) && (pv->damage.health <= 0.0f)) {
        if ((m->group != 0xFF) && (m->class_byte == 0)) {
            alert_group_e81e0(m->group, 0);
            m->class_byte = 0;
        }
        ninjabot_die(((u8 *)m), 0);
        func_L01_0032FE90_00349B48(&m->position, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(m);
        return;
    }
    damage = (pv->damage.infected != 0) ? 0x10001 : 1;
    switch (m->behavior) {
    case 0:
        if ((pv->wait_group != -1) && (moby_group_count(pv->wait_group, -1, 1) != 0)) {
            break;
        }
        if ((pv->target_valid == 1) && (((s32 (*)(void *))timer_tick_short_us)(pv->ninjabot_react_delay) != 0)) {
            moby_set_state(m, 0xB, 2);
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, (s32)rand_range_us(6.0f, 12.0f));
            }
            if ((pv->unk_930 != 0) && (pv->start_path_index == -1)) {
                moby_set_state(m, 0xA, 2);
                if (m->cur_seq != 0xE) {
                    moby_anim_blend_us(m, 0xE, 0, 10);
                }
            }
            if (pv->dodge_side != 0) {
                s32 r = ninjabot_side_wall_check((u8 *)m);
                if (r == 1) {
                    if (m->cur_seq != 4) {
                        moby_anim_blend_us(m, 4, 0, 10);
                    }
                    moby_set_state(m, 0x1D, 2);
                    pv->dodge_side = 2;
                } else if (r == 2) {
                    if (m->cur_seq != 3) {
                        moby_anim_blend_us(m, 3, 0, 10);
                    }
                    moby_set_state(m, 0x1E, 2);
                    pv->dodge_side = 1;
                }
            }
            if (pv->jump_cuboid_index != -1) {
                moby_set_state(m, 0x11, 2);
                if (m->cur_seq != 7) {
                    moby_anim_blend_us(m, 7, 0, 10);
                }
            }
            {
            s32 n = pv->area_index;
            if ((n != -1) && (D_L06_001DEA4C_00349B48->e[n].cnt != 0)) {
                moby_set_state(m, 0xB, 2);
                if (m->cur_seq != 0xB) {
                    moby_anim_blend_us(m, 0xB, 0, (s32)rand_range_us(6.0f, 12.0f));
                }
            }
            }
            if (pv->unk_90C != 0) {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 0x1F, 2);
            }
            if (pv->unk_94C != 0) {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, 2);
            }
        } else if ((pv->ninjabot_alerted != 0) && (((s32 (*)(void *))timer_tick_short_us)(pv->ninjabot_react_delay) != 0)) {
            if (m->state == 2) {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, 2);
            } else {
                moby_set_state(m, 8, 1);
            }
            pv->ninjabot_alerted = 0;
            if (pv->ninjabot_give_up_timer < 0x12C) {
                pv->ninjabot_give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->target_valid == 1) {
            moby_set_state(m, 0xB, 2);
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 10);
            }
            if (m->state == 2) {
                if (m->cur_seq != 5) {
                    moby_anim_blend_us(m, 5, 0, 10);
                }
                moby_set_state(m, 0x20, 2);
            }
        }
        break;
    case 2:
        if ((pv->target_valid != 1) && (moby_substate_entered(m) == 0) && (m->state != 0x20)) {
            if (m->cur_seq != 0x11) {
                moby_anim_blend_us(m, 0x11, 0, 10);
            }
            moby_set_state(m, 8, 1);
            pv->ninjabot_give_up_timer = rand_int_us(0x244, 0x258);
        }
        break;
    case 3:
        {
        s32 r = enemy_knockback_update(m, &pv->reaction.pulse.timer);
        if (r & 1) {
            if ((m->group != 0xFF) && (m->class_byte == 0)) {
                alert_group_e81e0(m->group, 0);
                m->class_byte = 0;
            }
            ninjabot_die(((u8 *)m), 0);
            func_L01_0032FE90_00349B48(&m->position, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(m);
            return;
        }
        if (r & 2) {
            if (pv->target_valid == 1) {
                if (pv->jump_cuboid_index != -1) {
                    moby_set_state(m, 0x11, 2);
                    if (m->cur_seq != 7) {
                        moby_anim_blend_us(m, 7, 0, 8);
                    }
                } else {
                    moby_set_state(m, 0xE, 2);
                    if (m->cur_seq != 6) {
                        moby_anim_blend_us(m, 6, 0, 8);
                    }
                }
            } else {
                if (m->cur_seq != 0x11) {
                    moby_anim_blend_us(m, 0x11, 0, 10);
                }
                moby_set_state(m, 8, 1);
                pv->ninjabot_give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        if ((pv->reaction.death_sequence == 0xFF) && (pv->damage.health <= 0.0f)) {
            if ((m->group != 0xFF) && (m->class_byte == 0)) {
                alert_group_e81e0(m->group, 0);
                m->class_byte = 0;
            }
            ninjabot_die(((u8 *)m), 0);
            func_L01_0032FE90_00349B48(&m->position, 0, 0xA, 0xA, 0xA, 0xA, 0xF, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(m);
            return;
        }
        }
        break;
    }
    switch (m->state) {
                        case 1:
                        case 2:
                            break;
                        case 3:                     /* switch 2 */
                            if (m->anim_flags & 2) {
                                if (m->cur_seq != 9) {
                                    moby_anim_blend_us(m, 9, 0, 0);
                                }
                                moby_set_state(m, 4, -1);
                            }
                            break;
                        case 4:                     /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                walker_set_params(m, 0.0022222223f, 0.033333335f, 0.0069813174f, 0.20943953f);
                                angle = rand_angle_us();
                                temp_f21 = rand_range_us(7.0f, 8.0f);
                                qzero(&pv->wander_x);
                                pv->wander_x = fast_cos_us(angle) * temp_f21;
                                pv->wander_y = fast_sin_us(angle) * temp_f21;
                                vec_add_ab(&pv->wander_x, pv->pad_910, &pv->wander_x);
                            }
                            vec_set_length_us(&sp90, m->matrix, 3.0f);
                            vec_add_ab(&sp90, &sp90, &m->position);
                            walker_step_facing_point(m, &sp90);
                            walker_turn_towards(m, fast_atan2_us(pv->wander_x - m->position.x, pv->wander_y - m->position.y));
                            if (vec_distance_xy_us(&m->position, &pv->wander_x) < 0.5f) {
                                moby_set_state(m, 7, -1);
                                if (m->cur_seq != 1) {
                                    moby_anim_blend_us(m, 1, 1, 0xC);
                                }
                            }
                            break;
                        case 5:                     /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                temp_s0 = &m->position;
                                walker_set_params(m, 0.0022222223f, 0.033333335f, 0.0034906587f, 0.20943953f);
                                path = D_L06_0021CB00_00349B48[pv->patrol_path_index];
                                distance = vec_distance_xy_us(temp_s0, ((SplinePath *) path)->points);
                                if (vec_distance_xy_us(temp_s0, (u8 *)path + (*path * 0x10)) < distance) {
                                    walker_set_path(m, path, 0, *path - 1);
                                } else {
                                    walker_set_path(m, path, *path - 1, 0);
                                }
                            }
                            if (walker_follow_path_by_index(m, pv->patrol_path_index) != 0) {
                                moby_set_state(m, 7, -1);
                                if (m->cur_seq != 1) {
                                    moby_anim_blend_us(m, 1, 6, 4);
                                }
                            }
                            break;
                        case 6:                     /* switch 2 */
                            moby_state_entered(m);
                            if ((anim_frame_reached_us(m, 8.0f) != 0) && (m->prev_seq == 0xA)) {
                                if (m->cur_seq != 1) {
                                    moby_anim_blend_us(m, 1, 6, 4);
                                }
                                moby_set_state(m, 7, -1);
                                break;
                            }
                            break;
                        case 7:                     /* switch 2 */
                            if ((anim_frame_reached_us(m, 61.0f) != 0) && (m->prev_seq == 1)) {
                                if (m->cur_seq != 6) {
                                    moby_anim_blend_us(m, 6, 0, 0xC);
                                }
                                moby_set_state(m, 4, -1);
                                if (pv->patrol_path_index != -1) {
                                    moby_set_state(m, 5, -1);
                                    if (m->cur_seq != 6) {
                                        moby_anim_blend_us(m, 6, 0, 0xC);
                                    }
                                }
                            }
                            break;
                        case 8:                     /* switch 2 */
                            if (m->anim_flags & 2) {
                                if (m->cur_seq != 6) {
                                    moby_anim_blend_us(m, 6, 0, 6);
                                }
                                moby_set_state(m, 4, -1);
                                break;
                            }
                            break;
                        case 36:                    /* switch 2 */
                            if (m->prev_seq == 0x1B) {
                                temp_f0 = moby_anim_frame_number(m);
                                if ((temp_f0 > 8.0f) && (temp_f0 < 24.0f)) {
                                    f32 d = vec_distance_xy_us(&m->position, &pv->unk_220);
                                    vec_set_length_us(&spB0, m->matrix, (d - 1.25f) * 0.0625f);
                                    vec_add_ba(&sp90, &m->position, &spB0);
                                    if (temp_f0 < 20.0f) {
                                        walker_turn_towards(m, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y));
                                    }
                                }
                                if (temp_f0 > 16.0f) {
                                    moby_point_position_us(m, 0, &spB0);
                                    moby_point_position_us(m, 1, &spC0);
                                    temp_a1 = D_L06_001DD2D8_00349B48;
                                    temp_s0_2 = ((pv->trail_index - 2 + temp_a1) % temp_a1) * 0x10;
                                    vec_sub_ab(&spD0, ((u8 *)pv) + 0x2C0 + pv->trail_index * 0x10, ((u8 *)pv) + 0x2C0 + temp_s0_2);
                                    vec_set_length_us(&spD0, &spD0, 1.1f);
                                    spD0.f[2] = 1.0f;
                                    spD0.f[3] = 5627.925f;
                                    damage_info_fill(&spE0, m, damage, (f32) pv->damage.damage, &spD0);
                                    spF0.c[9] = 1;
                                    spF0.uh[5] = *(u16 *)&m->oclass;
                                    spF0.c[8] = 0;
                                    ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&spB0, &spC0, 9, m, &spE0);
                                    ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&spB0, ((u8 *)pv) + 0x2C0 + temp_s0_2, 9, m, &spE0);
                                }
                                if ((temp_f0 > 8.0f) && (temp_f0 < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f) + 3.5f, &pv->z_speed, 1.09375f, 0.175f, 0.74375004f);
                                }
                                if (temp_f0 == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((temp_f0 > 16.0f) && (temp_f0 < 24.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f), &pv->z_speed, 0.036458332f, 0.21875f, 0.65625f);
                                }
                                if ((temp_f0 > 8.0f) && (temp_f0 < 24.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &m->position);
                                    walker_move_by(m, &spA0);
                                }
                                if ((anim_frame_reached_us(m, 28.0f) != 0) && (hero_us.health > 0)) {
                                    if ((m->group != 0xFF) && (pv->damage.infected == 0)) {
                                        alert_group_e81e0((s32) m->group, 0);
                                        m->class_byte = 0U;
                                    }
                                    if (rand_below_us(2) != 0) {
                                        if (m->cur_seq != 4) {
                                            moby_anim_blend_us(m, 4, 0, 7);
                                        }
                                        moby_set_state(m, 0x1B, -1);
                                    } else {
                                        if (m->cur_seq != 3) {
                                            moby_anim_blend_us(m, 3, 0, 7);
                                        }
                                        moby_set_state(m, 0x1C, -1);
                                    }
                                    break;
                                }
                            }
                            break;
                        case 26:                    /* switch 2 */
                            if (m->prev_seq == 5) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 8.0f) && (t < 24.0f)) {
                                    vec_set_length_us(&spB0, m->matrix, -0.09375f);
                                    vec_add_ba(&sp90, &m->position, &spB0);
                                    walker_turn_towards(m, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y));
                                }
                                if ((t > 8.0f) && (t < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f) + D_L06_001DD2D0_00349B48, &pv->z_speed, (D_L06_001DD2D0_00349B48 * 0.125f) / 1.05f, (D_L06_001DD2D0_00349B48 * 0.125f) / 2.1f, D_L06_001DD2D0_00349B48 * 0.125f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 24.0f)) {
                                    f32 h = 0.5f;
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, h), &pv->z_speed, (D_L06_001DD2D0_00349B48 * 0.125f) / 12.0f, (D_L06_001DD2D0_00349B48 * 0.125f) * h, D_L06_001DD2D0_00349B48 * 0.125f);
                                }
                                if ((t > 8.0f) && (t < 24.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &m->position);
                                    walker_move_by(m, &spA0);
                                }
                                if (anim_frame_reached_us(m, 34.0f) != 0) {
                                    if (m->cur_seq != 0x1B) {
                                        moby_anim_blend_us(m, 0x1B, 6, 5);
                                    }
                                    moby_set_state(m, 0x24, -1);
                                }
                            }
                            break;
                        case 27:                    /* switch 2 */
                            if (m->prev_seq == 4) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_set_length_us(&spB0, &m->matrix[1], 0.1125f);
                                    vec_add_ba(&sp90, &m->position, &spB0);
                                    walker_turn_towards(m, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y));
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f) + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f), &pv->z_speed, 0.023809524f, 0.14285715f, 0.2857143f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &m->position);
                                    walker_move_by(m, &spA0);
                                }
                                if (anim_frame_reached_us(m, 36.0f) != 0) {
                                    if (m->cur_seq != 0x10) {
                                        moby_anim_blend_us(m, 0x10, 0, 7);
                                    }
                                    moby_set_state(m, 0x17, -1);
                                    if ((vec_distance_xy_us(&m->position, &pv->unk_220) <= 4.2f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                        if (m->cur_seq != 0xF) {
                                            moby_anim_blend_us(m, 0xF, 0xA, 6);
                                        }
                                        moby_set_state(m, 0x12, -1);
                                    }
                                }
                            }
                            break;
                        case 28:                    /* switch 2 */
                            if (m->prev_seq == 3) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_set_length_us(&spB0, &m->matrix[1], -0.1125f);
                                    vec_add_ba(&sp90, &m->position, &spB0);
                                    walker_turn_towards(m, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y));
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f) + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased_us(&sp90.f[2], raycast_down_height_us(&m->position, 0, 0, 0.5f), &pv->z_speed, 0.023809524f, 0.14285715f, 0.2857143f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &m->position);
                                    walker_move_by(m, &spA0);
                                }
                                if (anim_frame_reached_us(m, 36.0f) != 0) {
                                    if (m->cur_seq != 0x10) {
                                        moby_anim_blend_us(m, 0x10, 0, 7);
                                    }
                                    moby_set_state(m, 0x17, -1);
                                    if ((vec_distance_xy_us(&m->position, &pv->unk_220) <= 4.2f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                        if (m->cur_seq != 0xF) {
                                            moby_anim_blend_us(m, 0xF, 0xA, 6);
                                        }
                                        moby_set_state(m, 0x12, -1);
                                    }
                                }
                            }
                            break;
                        case 31:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                ((vu0_v4 *) pv)[146].w = (f32) m->rotation.z;
                                pv->jump_start_z = (f32) m->position.z;
                            }
                            if (m->prev_seq == 5) {
                                sp90.q = *(vu0_q *)&m->position;
                                spA0.q = *(vu0_q *)&m->position;
                                spA0.f[2] -= 1.0f;
                                sp90.f[2] += 15.0f;
                                if (coll_line_us(&spA0, &sp90, 0, m, 0) != 0) {
                                    sp90.q = D_L06_001E8460_00349B48;
                                }
                                temp_f0_5 = moby_anim_frame_number(m);
                                if ((temp_f0_5 > 8.0f) && (temp_f0_5 < 24.0f)) {
                                    spB0.q = *(vu0_q *)&m->position;
                                }
                                if ((temp_f0_5 > 8.0f) && (temp_f0_5 < 16.0f)) {
                                    temp_f0_6 = D_L06_001DD2D0_00349B48 * 0.125f;
                                    approach_eased_us(&spB0.f[2], sp90.f[2], &pv->z_speed, temp_f0_6 / 1.05f, temp_f0_6 / 2.1f, temp_f0_6 * 1.3f);
                                }
                                if (temp_f0_5 == 16.0f) {
                                    pv->z_speed = 0;
                                    m->rotation.z = angle_add_us(m->rotation.z, 3.1415927f);
                                }
                                if ((temp_f0_5 > 16.0f) && (temp_f0_5 < 24.0f)) {
                                    temp_f0_7 = D_L06_001DD2D0_00349B48 * 0.125f;
                                    approach_eased_us(&spB0.f[2], sp90.f[2], &pv->z_speed, temp_f0_7 / 1.05f, temp_f0_7 / 2.1f, temp_f0_7 * 1.3f);
                                }
                                if (temp_f0_5 > 8.0f) {
                                    if (temp_f0_5 < 24.0f) {
                                        approach_float_us(&m->rotation.y, 3.1415927f, 0.13962635f);
                                    }
                                }
                                if ((temp_f0_5 > 24.0f) && (pv->unk_930 == 0)) {
                                    pv->trail_count = (s32) (pv->trail_count + 1);
                                }
                                if ((temp_f0_5 > 8.0f) && (temp_f0_5 < 24.0f)) {
                                    vec_sub_ba(&spC0, &spB0, &m->position);
                                    vec_add_ab(&m->position, &m->position, &spC0);
                                }
                                if (anim_frame_reached_us(m, 35.0f) != 0) {
                                    if (m->cur_seq != 8) {
                                        moby_anim_blend_us(m, 8, 3, 7);
                                    }
                                    moby_set_state(m, 0x26, -1);
                                    if ((pv->unk_94C != 0) && (pv->target_valid != 1)) {
                                        moby_set_state(m, 2, 0);
                                        if (m->cur_seq != 0) {
                                            moby_anim_blend_us(m, 0, 0, 10);
                                        }
                                    }
                                }
                            }
                            break;
                        case 32:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                ((vu0_v4 *) pv)[146].w = (f32) m->rotation.z;
                                pv->jump_start_z = (f32) m->position.z;
                            }
                            if (m->prev_seq == 5) {
                                var_f22 = D_L06_001DD2D0_00349B48;
                                                                if (fabs_asm(pv->jump_start_z - raycast_down_height_us((&m->position), 0, 0, 0.1f)) > 16.0f) {
                                    var_f22 = 6.0f;
                                }
                                sp90.q = *(vu0_q *)&m->position;
                                spA0.q = *(vu0_q *)&m->position;
                                spA0.f[2] += 1.0f;
                                sp90.f[2] -= 5.0f;
                                if (coll_line_us(&spA0, &sp90, 2, m, 0) != 0) {
                                    sp90.q = D_L06_001E8460_00349B48;
                                }
                                temp_f0_8 = moby_anim_frame_number(m);
                                if ((temp_f0_8 > 8.0f) && (temp_f0_8 < 24.0f)) {
                                    spB0.q = *(vu0_q *)&m->position;
                                }
                                if ((temp_f0_8 > 8.0f) && (temp_f0_8 < 16.0f)) {
                                    temp_f0_9 = var_f22 * 0.125f;
                                    approach_eased_us(&spB0.f[2], sp90.f[2], &pv->z_speed, temp_f0_9 / 1.05f, temp_f0_9 / 2.1f, temp_f0_9 * 1.4f);
                                }
                                if (temp_f0_8 == 16.0f) {
                                    pv->z_speed = 0;
                                    m->rotation.z = angle_add_us(m->rotation.z, 3.1415927f);
                                }
                                if ((temp_f0_8 > 16.0f) && (temp_f0_8 < 24.0f)) {
                                    walker_turn_towards(m, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y));
                                    temp_f0_10 = var_f22 * 0.125f;
                                    approach_eased_us(&spB0.f[2], sp90.f[2], &pv->z_speed, temp_f0_10 / 1.05f, temp_f0_10 / 2.1f, temp_f0_10 * 1.4f);
                                }
                                if (temp_f0_8 > 8.0f) {
                                    if (temp_f0_8 < 24.0f) {
                                        approach_float_us(&m->rotation.y, 0.0f, 0.13962635f);
                                    }
                                }
                                if ((temp_f0_8 > 24.0f) && (pv->unk_930 == 0)) {
                                    pv->trail_count = (s32) (pv->trail_count + 1);
                                }
                                if ((temp_f0_8 > 8.0f) && (temp_f0_8 < 24.0f)) {
                                    vec_sub_ab(&spC0, &spB0, &m->position);
                                    walker_move_by(m, &spC0);
                                }
                                if (anim_frame_reached_us(m, 35.0f) != 0) {
                                    if (m->cur_seq != 0xF) {
                                        moby_anim_blend_us(m, 0xF, 0xA, 8);
                                    }
                                    moby_set_state(m, 0x12, -1);
                                    if (vec_distance_xy_us((&m->position), (&pv->unk_220)) > 3.0f) {
                                        if (m->cur_seq != 0x1B) {
                                            moby_anim_blend_us(m, 0x1B, 6, 5);
                                        }
                                        moby_set_state(m, 0x24, -1);
                                    }
                                    if (vec_distance_xy_us((&m->position), (&pv->unk_220)) > 6.0f) {
                                        moby_set_state(m, 0xB, 2);
                                        if (m->cur_seq != 0xB) {
                                            moby_anim_blend_us(m, 0xB, 0, 10);
                                        }
                                    }
                                }
                            }
                            break;
                        case 29:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                pv->unk_920 = *(vu0_q *)&m->matrix[1].x;
                            }
                            if (m->prev_seq == 4) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    f32 k = 0.1125f;
                                    spA0.q = *(vu0_q *)&m->position;
                                    vec_set_length_us(&spB0, &pv->unk_920, 3.0f);
                                    vec_add_ba(&spB0, &m->position, &spB0);
                                    if (coll_line_us(&m->position, &spB0, 0, m, 0) != 0) {
                                        spB0.q = D_L06_001E8460_00349B48;
                                    } else {
                                        spB0.q = *(vu0_q *)&m->position;
                                    }
                                    vec_move_towards(&spA0, &spB0, k + k);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased_us(&spA0.f[2], pv->jump_start_z + 2.0f + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased_us(&spA0.f[2], pv->jump_start_z + 2.0f + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float_us(&m->rotation, 1.5707964f, 0.06981318f);
                                }
                                if ((t > 23.0f) && (pv->unk_930 == 0)) {
                                    pv->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ba(&sp90, &spA0, &m->position);
                                    vec_add_ab(&m->position, &m->position, &sp90);
                                }
                                if (anim_frame_reached_us(m, 35.0f) != 0) {
                                    if (m->cur_seq != 8) {
                                        moby_anim_blend_us(m, 8, 3, 7);
                                    }
                                    moby_set_state(m, 0x26, -1);
                                }
                            }
                            break;
                        case 33:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                pv->unk_920 = *(vu0_q *)&m->matrix[2].x;
                            }
                            if (m->prev_seq == 4) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    WalkerThrowerUpdateView *a = &sp90;
                                    WalkerThrowerUpdateView *b = &spB0;
                                    u8 *p = &m->position;
                                    a->q = *(vu0_q *)p;
                                    vec_set_length_us(b, &pv->unk_920, 3.0f);
                                    vec_add_ba(b, p, b);
                                    if (coll_line_us(p, b, 0, m, 0) != 0) {
                                        b->q = D_L06_001E8460_00349B48;
                                    }
                                    vec_move_towards(a, b, 0.225f);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], pv->jump_start_z + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased_us(&sp90.f[2], pv->jump_start_z, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float_us(&m->rotation, 0.0f, 0.06981318f);
                                }
                                if ((t > 23.0f) && (pv->unk_930 == 0)) {
                                    pv->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &m->position);
                                    walker_move_by(m, &spA0);
                                }
                                if (anim_frame_reached_us(m, 35.0f) != 0) {
                                    moby_set_state(m, 0xB, 2);
                                    if (m->cur_seq != 0xB) {
                                        moby_anim_blend_us(m, 0xB, 0, 10);
                                    }
                                    if (pv->unk_930 != 0) {
                                        moby_set_state(m, 0xA, -1);
                                        if (m->cur_seq != 0xE) {
                                            moby_anim_blend_us(m, 0xE, 0, 10);
                                        }
                                    }
                                }
                            }
                            break;
                        case 30:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                pv->unk_920 = *(vu0_q *)&m->matrix[1].x;
                            }
                            if (m->prev_seq == 3) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    f32 k = 0.1125f;
                                    sp90.q = *(vu0_q *)&m->position;
                                    vec_set_length_us(&spB0, &pv->unk_920, -3.0f);
                                    vec_add_ba(&spB0, &m->position, &spB0);
                                    if (coll_line_us(&m->position, &spB0, 0, m, 0) != 0) {
                                        spB0.q = D_L06_001E8460_00349B48;
                                    } else {
                                        spB0.q = *(vu0_q *)&m->position;
                                    }
                                    vec_move_towards(&sp90, &spB0, k + k);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], pv->jump_start_z + 2.0f + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased_us(&sp90.f[2], pv->jump_start_z + 2.0f + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float_us(&m->rotation, -1.5707964f, 0.06981318f);
                                }
                                if ((t > 23.0f) && (pv->unk_930 == 0)) {
                                    pv->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vu0_q a, b, c, d, e, f, g;
                                    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(((struct NinjabotRecord *)((u8 *)m))->unk_10));
                                    __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&sp90));
                                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(b), "j"(a));
                                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&spA0) : "j"(c));
                                    __asm__("lqc2 %0, %1" : "=j"(d) : "m"(((struct NinjabotRecord *)((u8 *)m))->unk_10));
                                    __asm__("lqc2 %0, %1" : "=j"(e) : "m"(*(vu0_v4 *)&spA0));
                                    __asm__("vadd.xyz %0, %1, %2" : "=j"(g) : "j"(e), "j"(d));
                                    __asm__("sqc2 %1, %0" : "=m"(((struct NinjabotRecord *)((u8 *)m))->unk_10) : "j"(g));
                                }
                                if (anim_frame_reached_us(m, 35.0f) != 0) {
                                    if (m->cur_seq != 8) {
                                        moby_anim_blend_us(m, 8, 3, 7);
                                    }
                                    moby_set_state(m, 0x26, -1);
                                }
                            }
                            break;
                        case 34:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                pv->unk_920 = *(vu0_q *)&m->matrix[2].x;
                            }
                            if (m->prev_seq == 3) {
                                f32 t = moby_anim_frame_number(m);
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    WalkerThrowerUpdateView *a = &sp90;
                                    WalkerThrowerUpdateView *b = &spB0;
                                    u8 *p = &m->position;
                                    a->q = *(vu0_q *)p;
                                    vec_set_length_us(b, &pv->unk_920, 3.0f);
                                    vec_add_ba(b, p, b);
                                    if (coll_line_us(p, b, 0, m, 0) != 0) {
                                        b->q = D_L06_001E8460_00349B48;
                                    }
                                    vec_move_towards(a, b, 0.225f);
                                }
                                if ((t > 7.0f) && (t < 16.0f)) {
                                    approach_eased_us(&sp90.f[2], pv->jump_start_z + 2.0f, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if (t == 16.0f) {
                                    pv->z_speed = 0;
                                }
                                if ((t > 16.0f) && (t < 23.0f)) {
                                    approach_eased_us(&sp90.f[2], pv->jump_start_z, &pv->z_speed, 0.22222222f, 0.22222222f, 0.22222222f);
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    approach_float_us(&m->rotation, 0.0f, 0.06981318f);
                                }
                                if ((t > 23.0f) && (pv->unk_930 == 0)) {
                                    pv->trail_count++;
                                }
                                if ((t > 7.0f) && (t < 23.0f)) {
                                    vec_sub_ab(&spA0, &sp90, &m->position);
                                    walker_move_by(m, &spA0);
                                }
                                if (anim_frame_reached_us(m, 35.0f) != 0) {
                                    moby_set_state(m, 0xB, 2);
                                    if (m->cur_seq != 0xB) {
                                        moby_anim_blend_us(m, 0xB, 0, 10);
                                    }
                                    if (pv->unk_930 != 0) {
                                        moby_set_state(m, 0xA, -1);
                                        if (m->cur_seq != 0xE) {
                                            moby_anim_blend_us(m, 0xE, 0, 10);
                                        }
                                    }
                                }
                            }
                            break;
                        case 38:                    /* switch 2 */
                            if (m->anim_flags & 2) {
                                if (m->cur_seq != 9) {
                                    moby_anim_blend_us(m, 9, 0, 6);
                                }
                                moby_set_state(m, 0x27, -1);
                                break;
                            }
                            break;
                        case 39:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                walker_set_params(m, 0.0033333334f, 0.06666667f, 0.0069813174f, 0.20943953f);
                                pv->walker.flags = (s32) (pv->walker.flags | 4);
                                pv->walker.step_up = 0.7f;
                                pv->walker.step_down = 0.7f;
                                m->mode_flags = (u16) (m->mode_flags | 0x100);
                                pv->walker.max_slope = 12.566371f;
                                pv->walker.flags = (s32) (pv->walker.flags | 1);
                            }
                            vec_set_length_us(&sp90, m->matrix, 7.0f);
                            vec_add_ba(&sp90, &m->position, &sp90);
                            walker_frame_move_to(m, &pv->unk_220);
                            if ((vec_distance_xy_us(&m->position, &pv->unk_220) < 13.0f) && (pv->unk_90C == 0)) {
                                if (m->cur_seq != 0xA) {
                                    moby_anim_blend_us(m, 0xA, 2, 3);
                                }
                                moby_set_state(m, 0x28, -1);
                            }
                            if (pv->unk_90C != 0) {
                                if (vec_distance_xy_us(&m->position, &pv->unk_220) < 2.5f) {
                                    if (m->cur_seq != 0xA) {
                                        moby_anim_blend_us(m, 0xA, 2, 3);
                                    }
                                    moby_set_state(m, 0x28, -1);
                                    break;
                                }
                            }
                            break;
                        case 40:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                m->mode_flags = (u16) (m->mode_flags & 0xFEFF);
                                pv->walker.clearance = 0.5f;
                                pv->walker.radius = 0.7f;
                                pv->walker.step_up = 0.5f;
                                pv->walker.step_down = 1.0f;
                                pv->walker.max_slope = 0.7853982f;
                                pv->walker.turn_limit = 0.34906584f;
                                pv->walker.gravity = 0.0027222224f;
                                pv->walker.flags &= ~4;
                                pv->walker.flags &= ~1;
                            }
                            if ((anim_frame_reached_us(m, 8.0f) != 0) && (m->prev_seq == 0xA)) {
                                if (m->cur_seq != 0) {
                                    moby_anim_blend_us(m, 0, 0, 10);
                                }
                                moby_set_state(m, 0x23, -1);
                                if (pv->unk_90C != 0) {
                                    sp90.q = *(vu0_q *)&m->position;
                                    spA0.q = *(vu0_q *)&m->position;
                                    spA0.f[2] += 1.0f;
                                    sp90.f[2] -= 5.0f;
                                    if (coll_line_us(&spA0, &sp90, 0, m, 0) != 0) {
                                        if (D_L06_001E8458_00349B48 == 0) {
                                            moby_set_state(m, 0x20, -1);
                                            if (m->cur_seq != 5) {
                                                moby_anim_blend_us(m, 5, 5, 4);
                                            }
                                        }
                                    } else {
                                        moby_set_state(m, 0x20, -1);
                                        if (m->cur_seq != 5) {
                                            moby_anim_blend_us(m, 5, 5, 4);
                                        }
                                    }
                                }
                                temp_a0_4 = pv->dodge_side;
                                if (temp_a0_4 == 1) {
                                    moby_set_state(m, 0x21, -1);
                                    if (m->cur_seq != 4) {
                                        moby_anim_blend_us(m, 4, 0, 6);
                                    }
                                } else if (temp_a0_4 == 2) {
                                    moby_set_state(m, 0x22, -1);
                                    if (m->cur_seq != 3) {
                                        moby_anim_blend_us(m, 3, 0, 6);
                                    }
                                }
                            }
                            break;
                        case 35:                    /* switch 2 */
                            sp90.q = *(vu0_q *)&m->position;
                            spA0.q = *(vu0_q *)&m->position;
                            spA0.f[2] += 1.0f;
                            sp90.f[2] -= 5.0f;
                            if (coll_line_us(&spA0, &sp90, 0, m, 0) != 0) {
                                if (D_L06_001E8458_00349B48 == 0) {
                                    moby_set_state(m, 0x20, -1);
                                    if (m->cur_seq != 5) {
                                        moby_anim_blend_us(m, 5, 5, 4);
                                    }
                                }
                            } else {
                                moby_set_state(m, 0x20, -1);
                                if (m->cur_seq != 5) {
                                    moby_anim_blend_us(m, 5, 5, 4);
                                }
                            }
                            break;
                        case 10:                    /* switch 2 */
                            if ((moby_anim_frame_number(m) > 12.0f) && (m->prev_seq == 0xE)) {
                                pv->trail_count = (s32) (pv->trail_count + 1);
                            }
                            if ((anim_frame_reached_us(m, 25.0f) != 0) && (m->prev_seq == 0xE)) {
                                pv->trail_count = (s32) (pv->trail_count + 1);
                                moby_set_state(m, 0xB, -1);
                                if (m->cur_seq != 0xB) {
                                    moby_anim_blend_us(m, 0xB, 0, 6);
                                }
                            }
                            break;
                        case 11:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                walker_set_params(m, 0.005f, 0.13333334f, 0.0069813174f, 0.20943953f);
                                pv->walker.stop_distance = 2.5f;
                            }
                            if (m->anim_flags & 2) {
                                moby_set_state(m, 0xC, -1);
                                if (m->cur_seq != 0xC) {
                                    temp_s0_6 = rand_below_us(3);
                                    moby_anim_blend_us(m, 0xC, temp_s0_6, rand_below_us(4));
                                }
                                temp_v1_2 = pv->start_path_index;
                                if (temp_v1_2 != -1) {
                                    moby_set_state(m, 0x10, -1);
                                    break;
                                }
                                temp_a0_5 = pv->area_index;
                                if ((temp_a0_5 != temp_v1_2) && (D_L06_001DEA4C_00349B48->e[temp_a0_5].cnt != 0)) {
                                    moby_set_state(m, 0x16, -1);
                                    break;
                                }
                            }
                            break;
                        case 12:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                if ((m->group != 0xFF) && (pv->damage.infected == 0)) {
                                    alert_group_e81e0(m->group, 1);
                                    m->class_byte = 0;
                                }
                                nav_goal_set_moby(m, pv->target_moby, &pv->ninjabot_nav_goal.waypoint.x);
                            }
                            nav_goal_update_us(m, &pv->ninjabot_nav_goal.waypoint.x, 0, 0);
                            walker_step_facing_point(m, &pv->ninjabot_nav_goal.waypoint.x);
                            if (pv->target_moby != *(void **)&pv->ninjabot_nav_goal.goal_moby) {
                                nav_goal_set_moby(m, pv->target_moby, &pv->ninjabot_nav_goal.waypoint.x);
                            }
                            if (vec_distance_xy_us(&pv->ninjabot_nav_goal.waypoint.x, &pv->unk_220) < 1.0f) {
                                pv->walker.stop_distance = 2.5f;
                            } else {
                                pv->walker.stop_distance = 0.5f;
                            }
                            if (((vec_distance_xy_us(&m->position, &pv->unk_220) < 3.5f) && (anim_frame_reached_us(m, 14.0f) != 0)) || (m->class_byte != 0)) {
                                pv->walker.stop_distance = 1.5f;
                                moby_set_state(m, 0xD, -1);
                                if (m->cur_seq != 0xD) {
                                    moby_anim_blend_us(m, 0xD, 0, 5);
                                }
                            }
                            break;
                        case 13:                    /* switch 2 */
                            if (pv->unk_930 == 0) {
                                pv->trail_count = (s32) (pv->trail_count + 1);
                            }
                            if ((anim_frame_reached_us(m, 3.0f) != 0) && (m->prev_seq == 0xD)) {
                                if (m->cur_seq != 0x1C) {
                                    moby_anim_blend_us(m, 0x1C, 0, 6);
                                }
                                moby_set_state(m, 0x14, -1);
                                if ((pv->unk_930 != 0) && (pv->trail_count == 0)) {
                                    moby_set_state(m, 0xA, 2);
                                    if (m->cur_seq != 0xE) {
                                        moby_anim_blend_us(m, 0xE, 0, 10);
                                    }
                                }
                                if (m->class_byte != 0) {
                                    if (m->cur_seq != 0) {
                                        moby_anim_blend_us(m, 0, 0, 8);
                                    }
                                    moby_set_state(m, 9, -1);
                                }
                                temp_a0_6 = pv->area_index;
                                if ((temp_a0_6 != -1) && (D_L06_001DEA4C_00349B48->e[temp_a0_6].cnt != 0)) {
                                    moby_set_state(m, 0x15, -1);
                                    if (m->cur_seq != 0x14) {
                                        moby_anim_blend_us(m, 0x14, 0, 0xF);
                                    }
                                }
                            }
                            break;
                        case 9:                     /* switch 2 */
                            if (m->class_byte == 0) {
                                moby_set_state(m, 0xB, -1);
                                if (m->cur_seq != 0xB) {
                                    moby_anim_blend_us(m, 0xB, 0, 6);
                                }
                            }
                            if (m->prev_seq == 0) {
                                if (rand_below_us(3) == 0) {
                                    if (m->cur_seq != 0x10) {
                                        moby_anim_blend_us(m, 0x10, 0, 8);
                                    }
                                } else if (rand_below_us(2) != 0) {
                                    if (m->cur_seq != 0x11) {
                                        moby_anim_blend_us(m, 0x11, 0, 8);
                                    }
                                } else if (m->cur_seq != 0xE) {
                                    moby_anim_blend_us(m, 0xE, 0, 10);
                                }
                            }
                            if ((m->prev_seq == 0xE) && (m->anim_flags & 2)) {
                                if (rand_below_us(2) == 0) {
                                    if (m->cur_seq != 0x10) {
                                        moby_anim_blend_us(m, 0x10, 0, 8);
                                    }
                                } else if (m->cur_seq != 0x11) {
                                    moby_anim_blend_us(m, 0x11, 0, 8);
                                }
                            }
                            if ((m->prev_seq == 0x10) && (m->anim_flags & 2)) {
                                if (rand_below_us(2) == 0) {
                                    if (m->cur_seq != 0xE) {
                                        moby_anim_blend_us(m, 0xE, 0, 8);
                                    }
                                } else if (m->cur_seq != 0x11) {
                                    moby_anim_blend_us(m, 0x11, 0, 8);
                                }
                            }
                            if ((m->prev_seq == 0x11) && (m->anim_flags & 2)) {
                                rand_below_us(2);
                                if (m->cur_seq != 0x10) {
                                    moby_anim_blend_us(m, 0x10, 0, 8);
                                }
                            }
                            break;
                        case 14:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                walker_set_params(m, 0.0022222223f, 0.033333335f, 0.0069813174f, 0.20943953f);
                                pv->walker.stop_distance = 2.5f;
                            }
                            walker_step_facing_point(m, &pv->unk_220);
                            if (vec_distance_xy_us((&m->position), (&pv->unk_220)) <= 2.5f) {
                                if (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f) {
                                    if (m->cur_seq != 0x1C) {
                                        moby_anim_blend_us(m, 0x1C, 4, 6);
                                    }
                                    moby_set_state(m, 0x14, -1);
                                }
                            }
                            if ((vec_distance_xy_us((&m->position), (&pv->unk_220)) > 6.0f) || ((u16) m->state_time >= 0x12DU)) {
                                moby_set_state(m, 0xB, 2);
                                if (m->cur_seq != 0xB) {
                                    moby_anim_blend_us(m, 0xB, 0, 10);
                                }
                            }
                            if (m->class_byte != 0) {
                                moby_set_state(m, 9, -1);
                                if (m->cur_seq != 0) {
                                    moby_anim_blend_us(m, 0, 0, 10);
                                }
                            }
                            break;
                        case 16:                    /* switch 2 */
                            if (pv->unk_970 != 0) {
                                if (moby_state_entered(m) != 0) {
                                    if (m->cur_seq != 6) {
                                        moby_anim_blend_us(m, 6, 0, 8);
                                    }
                                    walker_set_params(m, 0.0022222223f, 0.033333335f, 0.0069813174f, 0.20943953f);
                                    pv->walker.stop_distance = 2.5f;
                                }
                                if (walker_follow_path_by_index(m, pv->start_path_index) == 0) {
                                    break;
                                }
                                if (pv->unk_930 == 0) {
                                    pv->start_path_index = -1;
                                    moby_set_state(m, 0xE, -1);
                                    if (m->cur_seq != 6) {
                                        moby_anim_blend_us(m, 6, 0, 8);
                                    }
                                }
                                if (pv->unk_930 != 0) {
                                    pv->start_path_index = -1;
                                    moby_set_state(m, 0xA, 2);
                                    if (m->cur_seq != 0xE) {
                                        moby_anim_blend_us(m, 0xE, 0, 10);
                                    }
                                }
                                if (vec_distance_xy_us(&m->position, &pv->unk_220) < 3.5f) {
                                    pv->start_path_index = -1;
                                    pv->walker.stop_distance = 1.5f;
                                    if (m->cur_seq != 0x1C) {
                                        moby_anim_blend_us(m, 0x1C, 0, 6);
                                    }
                                    moby_set_state(m, 0x14, -1);
                                    break;
                                }
                                {
                                s32 n = pv->area_index;
                                if ((n != -1) && (D_L06_001DEA4C_00349B48->e[n].cnt != 0)) {
                                    moby_set_state(m, 0x16, -1);
                                }
                                }
                            } else {
                                if (walker_follow_path_by_index(m, pv->start_path_index) != 0) {
                                    if (pv->unk_930 == 0) {
                                        pv->start_path_index = -1;
                                        moby_set_state(m, 0xC, -1);
                                    }
                                    if ((pv->unk_930 != 0) && (anim_frame_reached_us(m, 14.0f) != 0)) {
                                        pv->start_path_index = -1;
                                        moby_set_state(m, 0xD, -1);
                                        if (m->cur_seq != 0xD) {
                                            moby_anim_blend_us(m, 0xD, 0, 5);
                                        }
                                    }
                                    {
                                    s32 n = pv->area_index;
                                    if ((n != -1) && (D_L06_001DEA4C_00349B48->e[n].cnt != 0)) {
                                        moby_set_state(m, 0x16, -1);
                                    }
                                    }
                                }
                                if ((vec_distance_xy_us(&m->position, &pv->unk_220) < 3.5f) && (anim_frame_reached_us(m, 14.0f) != 0)) {
                                    pv->start_path_index = -1;
                                    pv->walker.stop_distance = 1.5f;
                                    moby_set_state(m, 0xD, -1);
                                    if (m->cur_seq != 0xD) {
                                        moby_anim_blend_us(m, 0xD, 0, 5);
                                    }
                                }
                            }
                            break;
                        case 15:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                walker_set_params(m, 0.0033333334f, 0.06666667f, 0.0069813174f, 0.20943953f);
                                pv->walker.stop_distance = 2.5f;
                                nav_goal_set_moby(m, pv->target_moby, (&pv->ninjabot_nav_goal.waypoint.x));
                            }
                            nav_goal_update_us(m, (&pv->ninjabot_nav_goal.waypoint.x), 0, 0);
                            walker_step_facing_point(m, (&pv->ninjabot_nav_goal.waypoint.x));
                            target = pv->target_moby;
                            if (target != pv->ninjabot_nav_goal.goal_moby) {
                                nav_goal_set_moby(m, target, (&pv->ninjabot_nav_goal.waypoint.x));
                            }
                            temp_s1_3 = &pv->unk_220;
                            if ((vec_distance_xy_us((&m->position), temp_s1_3) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                if (m->cur_seq != 0xF) {
                                    moby_anim_blend_us(m, 0xF, 0, 6);
                                }
                                moby_set_state(m, 0x12, -1);
                            }
                            if (vec_distance_xy_us((&m->position), temp_s1_3) > 8.0f) {
                                moby_set_state(m, 0xB, 2);
                                if (m->cur_seq != 0xB) {
                                    moby_anim_blend_us(m, 0xB, 0, 10);
                                }
                            }
                            if (m->class_byte != 0) {
                                moby_set_state(m, 9, -1);
                                if (m->cur_seq != 0) {
                                    moby_anim_blend_us(m, 0, 0, 10);
                                }
                            }
                            break;
                        case 17:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                walker_set_params(m, 0.0033333334f, 0.06666667f, 0.0069813174f, 0.20943953f);
                            }
                            pos = (u8 *)&*(vu0_q *)&D_L06_001DEE80_00349B48[pv->jump_cuboid_index].position;
                            point = pos;
                            if (vec_distance_xy_us(&m->position, pos) <= 1.0f) {
                                if (!(angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                    ratchet = pv->target_moby;
                                    walker_turn_towards(m, fast_atan2_us(ratchet->position.x - m->position.x, ratchet->position.y - m->position.y));
                                } else {
                                    moby_set_state(m, 0x15, -1);
                                    if (m->cur_seq != 0x14) {
                                        moby_anim_blend_us(m, 0x14, 0, 0xF);
                                    }
                                }
                            } else {
                                walker_step_facing_point(m, point);
                            }
                            break;
                        case 22:                    /* switch 2 */
                            if (moby_state_entered(m) != 0) {
                                s32 n;
                                walker_set_params(m, 0.005f, 0.13333334f, 0.0069813174f, 0.20943953f);
                                n = pv->area_index;
                                if ((n != -1) && (D_L06_001DEA4C_00349B48->e[n].cnt != 0)) {
                                    s32 k;
                                    *(vu0_q *)&((NinjabotUpdateData *)((u8 *)pv))->unk_980 = *(vu0_q *)&((Cuboid *)((u8 *)D_L06_001DEE80_00349B48 + (*((NinjabotUpdateDataView *)((u8 *)D_L06_001DEA4C_00349B48 + n * 0x30))->unk_40 << 7)))->position;
                                    for (k = 0; k < D_L06_001DEA4C_00349B48->e[pv->area_index].cnt; k++) {
                                        Cuboid *e = &D_L06_001DEE80_00349B48[D_L06_001DEA4C_00349B48->e[pv->area_index].list[k]];
                                        f32 d = vec_distance_xy_us(&*(vu0_q *)&e->position, &pv->unk_220);
                                        if (((vec_distance_xy_us(&pv->area_point, &pv->unk_220) < d) || (vec_distance_xy_us(&m->position, &pv->area_point) < 2.0f)) && (vec_distance_xy_us(&m->position, &*(vu0_q *)&e->position) > 2.0f)) {
                                            pv->area_point = *(vu0_q *)&e->position;
                                        }
                                    }
                                }
                                pv->walker.stop_distance = 0.5f;
                            }
                            if (vec_distance_xy_us(&m->position, &pv->area_point) < 1.0f) {
                                walker_turn_towards(m, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y));
                                if (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.27925268f) {
                                    moby_set_state(m, 0xD, -1);
                                    if (m->cur_seq != 0xD) {
                                        moby_anim_blend_us(m, 0xD, 0, 5);
                                    }
                                }
                            } else {
                                walker_step_facing_point(m, &pv->area_point);
                            }
                            break;
                        case 18:                    /* switch 2 */
                            moby_point_position_us(m, 0, &sp90);
                            moby_point_position_us(m, 1, &spA0);
                            temp_a1_5 = D_L06_001DD2D8_00349B48;
                            temp_s2 = ((pv->trail_index - 2 + temp_a1_5) % temp_a1_5) * 0x10;
                            vec_sub_ab(&spB0, ((u8 *)pv) + 0x2C0 + pv->trail_index * 0x10, ((u8 *)pv) + 0x2C0 + temp_s2);
                            vec_set_length_us(&spB0, &spB0, 2.5f);
                            spB0.f[2] = 1.0f;
                            spB0.f[3] = 5627.925f;
                            damage_info_fill(&spC0, m, damage, (f32) pv->damage.damage, &spB0);
                            spD0.c[9] = 1;
                            spD0.uh[5] = *(u16 *)&m->oclass;
                            spD0.c[8] = 0;
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&sp90, &spA0, 9, m, &spC0);
                            {
                            vu0_q a, b, c, d, e;
                            __asm__("lqc2 %0, %1" : "=j"(a) : "m"(((struct NinjabotRecord *)((u8 *)m))->unk_10));
                            __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)(((u8 *)pv) + 0x2C0 + temp_s2)));
                            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(((struct NinjabotRecord *)((u8 *)m))->unk_10));
                            __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "j"(b), "j"(a));
                            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&sp110) : "j"(d));
                            __asm__("lqc2 %0, %1" : "=j"(e) : "m"(*(vu0_v4 *)&spA0));
                            __asm__("vsub.xyz %0, %1, %2" : "=j"(e) : "j"(e), "j"(c));
                            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&spF0) : "j"(e));
                            }
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.2f);
                            vec_add_ab(&sp100, &sp100, &m->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&sp90, &sp100, 9, m, &spC0);
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.4f);
                            vec_add_ab(&sp100, &sp100, &m->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&sp90, &sp100, 9, m, &spC0);
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.6f);
                            vec_add_ab(&sp100, &sp100, &m->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&sp90, &sp100, 9, m, &spC0);
                            dir_turn_towards(&sp100, &sp110, &spF0, 0, 0.8f);
                            vec_add_ab(&sp100, &sp100, &m->position);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&sp90, &sp100, 9, m, &spC0);
                            ((s32 (*)(void *, void *, s32, void *, void *))coll_line_us)(&sp90, ((u8 *)pv) + (temp_s2 + 0x2C0), 9, m, &spC0);
                            if ((anim_frame_reached_us(m, 30.0f) != 0) && (m->prev_seq == 0xF) && (hero_us.health > 0)) {
                                if (rand_below_us(4) == 0) {
                                    if (rand_below_us(2) != 0) {
                                        if (m->cur_seq != 0x11) {
                                            moby_anim_blend_us(m, 0x11, 0xD, 8);
                                        }
                                    } else if (m->cur_seq != 0x10) {
                                        moby_anim_blend_us(m, 0x10, 0xA, 10);
                                    }
                                    moby_set_state(m, 0x17, -1);
                                    if ((void *)hero_us.attacker == m) {
                                        if (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.61086524f) {
                                            moby_set_state(m, 0x15, -1);
                                            if (m->cur_seq != 0x14) {
                                                moby_anim_blend_us(m, 0x14, 0, 0xF);
                                            }
                                        }
                                    }
                                }
                                if ((void *)hero_us.attacker != m) {
                                    if ((vec_distance_xy_us(&m->position, &pv->unk_220) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                        if (m->cur_seq != 0x13) {
                                            moby_anim_blend_us(m, 0x13, 0xA, 6);
                                        }
                                        moby_set_state(m, 0x13, -1);
                                        break;
                                    }
                                }
                            } else if (m->anim_flags & 2) {
                                if ((vec_distance_xy_us(&m->position, &pv->unk_220) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                    if (m->cur_seq != 0x13) {
                                        moby_anim_blend_us(m, 0x13, 8, 8);
                                    }
                                    moby_set_state(m, 0x13, -1);
                                    break;
                                }
                                if (m->cur_seq != 6) {
                                    moby_anim_blend_us(m, 6, 0, 10);
                                }
                                moby_set_state(m, 0xE, -1);
                                if (rand_below_us(5) == 0) {
                                    if (m->cur_seq != 0x1B) {
                                        moby_anim_blend_us(m, 0x1B, 6, 5);
                                    }
                                    moby_set_state(m, 0x24, -1);
                                }
                                if (((void *)hero_us.attacker == m) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.61086524f)) {
                                    moby_set_state(m, 0x15, -1);
                                    if (m->cur_seq != 0x14) {
                                        moby_anim_blend_us(m, 0x14, 0, 0xF);
                                    }
                                }
                            }
                            break;
                        case 20:                    /* switch 2 */
                            if ((anim_frame_reached_us(m, 30.0f) != 0) && (m->prev_seq == 0x1C) && (hero_us.health > 0)) {
                                if (((void *)hero_us.attacker != m) && (vec_distance_xy_us(&m->position, &pv->unk_220) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                    moby_set_state(m, 0x13, -1);
                                    if (m->cur_seq != 0x13) {
                                        moby_anim_blend_us(m, 0x13, 8, 6);
                                    }
                                } else {
                                    if (m->cur_seq != 0x1B) {
                                        moby_anim_blend_us(m, 0x1B, 0, 0xF);
                                    }
                                    moby_set_state(m, 0x24, -1);
                                }
                            }
                            if ((moby_anim_frame_number(m) > 12.0f) && (m->prev_seq == 0x1C)) {
                                ball_damage_pushed_at_joint(m, 8, 0.25f, (f32) pv->damage.damage2, damage, 2.5f, 0, 1, 0);
                                ball_damage_pushed_at_joint(m, 9, 0.45f, (f32) pv->damage.damage2, damage, 2.5f, 0, 1, 0);
                                ball_damage_pushed_at_joint(m, 7, 0.75f, (f32) pv->damage.damage2, damage, 2.5f, 0, 1, 0);
                            }
                            break;
                        case 19:                    /* switch 2 */
                            if (m->prev_seq != m->cur_seq) {
                                temp_v0_9 = pv->target_moby;
                                walker_turn_towards(m, fast_atan2_us(temp_v0_9->position.x - m->position.x, temp_v0_9->position.y - m->position.y));
                            }
                            if (moby_anim_frame_number(m) < 20.0f) {
                                ball_damage_pushed_at_joint(m, 4, 0.3f, (f32) pv->damage.damage3, damage, 2.0f, 0, 1, 0);
                            }
                            if ((anim_frame_reached_us(m, 25.0f) != 0) && (m->prev_seq == 0x13) && (hero_us.health > 0)) {
                                if ((void *)hero_us.attacker != m) {
                                    moby_set_state(m, 0x1A, -1);
                                    if (m->cur_seq != 5) {
                                        moby_anim_blend_us(m, 5, 5, 4);
                                    }
                                    break;
                                }
                                if (m->cur_seq != 0x1B) {
                                    moby_anim_blend_us(m, 0x1B, 0, 0xF);
                                }
                                moby_set_state(m, 0x24, -1);
                                break;
                            }
                            break;
                        case 21:                    /* switch 2 */
                            if ((anim_frame_reached_us(m, 15.5f) != 0) && (m->prev_seq == 0x14)) {
                                moby_point_position_us(m, 4, &spA0);
                                vec_sub_ab(&sp90, &pv->unk_220, &spA0);
                                vec_set_length_us(&sp90, &sp90, 0.4166667f);
                                if (pv->damage.infected != 0) {
                                    vec_set_length_us(&sp90, &sp90, 0.8333334f);
                                }
                                ninjabot_throw(m, &sp90, &spA0, &m->rotation, 1, 0, (f32) pv->damage.damage3);
                            }
                            if (anim_frame_reached_us(m, 26.0f) != 0) {
                                if (m->prev_seq == 0x14) {
                                    temp_s1_5 = &pv->unk_220;
                                    if (vec_distance_xy_us((&m->position), temp_s1_5) > 6.0f) {
                                        moby_set_state(m, 0xB, 2);
                                        if (m->cur_seq != 0xB) {
                                            moby_anim_blend_us(m, 0xB, 0, 6);
                                        }
                                    } else {
                                        if (m->cur_seq != 6) {
                                            moby_anim_blend_us(m, 6, 0, 10);
                                        }
                                        moby_set_state(m, 0xE, -1);
                                    }
                                    if (vec_distance_xy_us((&m->position), temp_s1_5) < 8.0f) {
                                        if (m->cur_seq != 0x1B) {
                                            moby_anim_blend_us(m, 0x1B, 0, 0xF);
                                        }
                                        moby_set_state(m, 0x24, -1);
                                    }
                                    if (pv->jump_cuboid_index != -1) {
                                        moby_set_state(m, 0x11, -1);
                                        if (m->cur_seq != 7) {
                                            moby_anim_blend_us(m, 7, 0, 6);
                                        }
                                    }
                                    temp_a0_10 = pv->area_index;
                                    if ((temp_a0_10 != -1) && (D_L06_001DEA4C_00349B48->e[temp_a0_10].cnt != 0)) {
                                        moby_set_state(m, 0xB, 2);
                                        if (m->cur_seq != 0xB) {
                                            moby_anim_blend_us(m, 0xB, 0, (s32)rand_range_us(6.0f, 12.0f));
                                        }
                                    }
                                }
                            }
                            break;
                        case 23:                    /* switch 2 */
                            prev_seq = m->prev_seq;
                            if (prev_seq == 0x10) {
                                if (m->anim_flags & 2) {
                                    if (m->cur_seq != 6) {
                                        moby_anim_blend_us(m, 6, 0, 8);
                                    }
                                    moby_set_state(m, 0xE, -1);
                                    if ((vec_distance_xy_us((&m->position), (&pv->unk_220)) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                        if (m->cur_seq != 0x13) {
                                            moby_anim_blend_us(m, 0x13, 8, 8);
                                        }
                                        moby_set_state(m, 0x13, -1);
                                    }
                                    if (vec_distance_xy_us((&m->position), (&pv->unk_220)) > 6.0f) {
                                        if (m->cur_seq != 7) {
                                            moby_anim_blend_us(m, 7, 0, 8);
                                        }
                                        moby_set_state(m, 0xF, -1);
                                        break;
                                    }
                                }
                            } else if (prev_seq == 0x11) {
                                if (anim_frame_reached_us(m, 38.0f) != 0) {
                                    if (m->cur_seq != 6) {
                                        moby_anim_blend_us(m, 6, 0, 8);
                                    }
                                    moby_set_state(m, 0xE, -1);
                                    if ((vec_distance_xy_us((&m->position), (&pv->unk_220)) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                        if (m->cur_seq != 0xF) {
                                            moby_anim_blend_us(m, 0xF, 0xA, 6);
                                        }
                                        moby_set_state(m, 0x12, -1);
                                    }
                                    if (vec_distance_xy_us((&m->position), (&pv->unk_220)) > 6.0f) {
                                        if (m->cur_seq != 7) {
                                            moby_anim_blend_us(m, 7, 0, 8);
                                        }
                                        moby_set_state(m, 0xF, -1);
                                        break;
                                    }
                                }
                            } else {
                                if (m->anim_flags & 2) {
                                    if (m->cur_seq != 6) {
                                        moby_anim_blend_us(m, 6, 0, 8);
                                    }
                                    moby_set_state(m, 0xE, -1);
                                    if ((vec_distance_xy_us(&m->position, &pv->unk_220) <= 2.5f) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < 0.43633232f)) {
                                        if (m->cur_seq != 0xF) {
                                            moby_anim_blend_us(m, 0xF, 0xA, 6);
                                        }
                                        moby_set_state(m, 0x12, -1);
                                        break;
                                    }
                                }
                            }
                            break;
                        case 24:                    /* switch 2 */
                            if ((anim_frame_reached_us(m, 27.0f) != 0) && (m->prev_seq == 0x12)) {
                                pv->trail_count = 0;
                                if (m->cur_seq != 0) {
                                    moby_anim_blend_us(m, 0, 0, 8);
                                }
                                moby_set_state(m, 0x19, -1);
                                break;
                            }
                            break;
                        case 25:                    /* switch 2 */
                            walker_turn_towards(m, fast_atan2_us(hero_us.pos.x - m->position.x, hero_us.pos.y - m->position.y));
                            break;
    }
    func_L06_0034F0B8_00349B48(m);
}
/* localdecomp:end func_L06_00349B48 */
