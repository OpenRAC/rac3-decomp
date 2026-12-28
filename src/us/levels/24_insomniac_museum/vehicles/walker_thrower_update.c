#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/render_types.h"
#include "structs/hero.h"
#include "structs/enemy.h"

extern s32 D_L24_001E8F58_003510A0[];

/* localdecomp:start func_L24_003510A0 */
extern s32 D_L24_001DF0C0_003510A0;
extern u8 *D_L24_001DF51C_003510A0;
typedef struct {
    /* 0x00 */ u8 pad0[0x80];
} MuseumCuboid;
extern MuseumCuboid *D_L24_001DF600_003510A0;
extern void *D_L24_0021D600_003510A0[];
extern f32 D_L24_001DD558_003510A0;
__asm__(".extern D_L24_001DD558_003510A0, 4");
extern f32 D_L24_001DD55C_003510A0;
__asm__(".extern D_L24_001DD55C_003510A0, 4");
extern f32 D_L24_001DD560_003510A0;
__asm__(".extern D_L24_001DD560_003510A0, 4");
extern f32 D_L24_001DD564_003510A0;
__asm__(".extern D_L24_001DD564_003510A0, 4");
extern f32 D_L24_001DD568_003510A0;
__asm__(".extern D_L24_001DD568_003510A0, 4");
extern f32 walker_thrower_patrol_accel_us;
__asm__(".extern D_L24_001DD56C, 4");
extern f32 D_L24_001DD570_003510A0;
__asm__(".extern D_L24_001DD570_003510A0, 4");
extern f32 D_L24_001DD574_003510A0;
__asm__(".extern D_L24_001DD574_003510A0, 4");
extern f32 D_L24_001DD578_003510A0;
__asm__(".extern D_L24_001DD578_003510A0, 4");
extern f32 D_L24_001DD57C_003510A0;
__asm__(".extern D_L24_001DD57C_003510A0, 4");
extern f32 D_L24_001DD580_003510A0;
__asm__(".extern D_L24_001DD580_003510A0, 4");
extern f32 D_L24_001DD584_003510A0;
__asm__(".extern D_L24_001DD584_003510A0, 4");
extern f32 D_L24_001DD590_003510A0;
__asm__(".extern D_L24_001DD590_003510A0, 4");
extern f32 D_L24_001DD594_003510A0;
__asm__(".extern D_L24_001DD594_003510A0, 4");
extern f32 D_L24_001DD598_003510A0;
__asm__(".extern D_L24_001DD598_003510A0, 4");
extern f32 D_L24_001DD59C_003510A0;
__asm__(".extern D_L24_001DD59C_003510A0, 4");
extern f32 D_L24_001DD5A0_003510A0;
__asm__(".extern D_L24_001DD5A0_003510A0, 4");
extern f32 D_L24_001DD5A4_003510A0;
__asm__(".extern D_L24_001DD5A4_003510A0, 4");
extern f32 D_L24_001DD5A8_003510A0;
__asm__(".extern D_L24_001DD5A8_003510A0, 4");
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_remove_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 approach_float_us(void *, f32, f32);
extern void approach_eased_us(void *, f32, void *, f32, f32, f32);
extern s32 collision_hit_material_us();
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, f32, s32, f32, s32, s32, s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 height_above_ground(void *, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 nav_goal_update_us(void *, void *, s32, s32);
extern void nav_goal_set_moby(void *, void *, void *);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_weaving(void *, void *, f32);
extern void walker_step_in_place(void *);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 walker_move_by(void *, void *);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void particle_spawn_falling_us(void *, void *, s32, s32);
extern void particle_spawn_ripple(void *, void *, s32, f32, f32);
extern void moby_killed_default(void *);
extern void thrown_object_spawn(void *, void *, void *, void *, s32, f32, f32);
extern s32 walker_thrower_pre_update(void);
extern void walker_thrower_post_update_us(void *);
extern s32 walker_find_throwable();
extern s32 walker_check_ledge(void *);
#include "vu0.h"
/* Per-frame behavior update of a walking creature that follows paths, leaps between cuboids,
   picks up and throws nearby objects and attacks its target. */
void walker_thrower_update_us(struct Moby *m) {
    WalkerThrowerUpdateView sp00;
    WalkerThrowerUpdateView sp10;
    WalkerThrowerUpdateView sp20;
    u8 *posz;
    WalkerThrowerUpdateView sp30;
    WalkerThrowerUpdateView sp40;
    s32 var_4;
    s32 var_5;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_4;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 var_5_9;
    s32 var_f13;
    s32 var_f14;
    s32 var_f15;
    struct DamageRecord *temp_4_8;
    f32 temp_4_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 distance;
    f32 temp_f20_2;
    f32 angle;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f12;
    f32 var_f20;
    s32 *temp_18;
    s32 temp_16_9;
    s32 temp_2_7;
    s32 temp_4_3;
    s32 var_16_2;
    s32 var_18;
    s32 var_2;
    s32 var_2_2;
    s32 var_2_3;
    s32 var_condition_bit;
    u16 mode_flags;
    u16 temp_3_4;
    u32 var_3;
    u8 temp_3;
    u8 temp_3_2;
    u8 temp_3_5;
    u8 state;
    u8 behavior;
    u8 temp_3_8;
    u8 temp_4;
    void *temp_16;
    void *point;
    void *hero_data;
    void *temp_16_4;
    void *temp_16_5;
    void *temp_16_6;
    void *temp_16_7;
    void *temp_16_8;
    void *temp_18_2;
    NinjabotPvarsRecord *pv;
    void *temp_2;
    struct Moby *ratchet;
    void *temp_2_3;
    void *temp_2_4;
    void *temp_2_5;
    struct Moby *temp_2_6;
    void *temp_4_4;
    struct Moby *moby;
    struct MobyClass *temp_4_6;
    struct MobyClass *temp_4_7;
    void *temp_5;
    void *target;
    void *temp_5_3;
    void *temp_5_4;
    void *temp_5_5;
    void *temp_5_6;
    void *temp_6;
    void *var_5_8;

    pv = m->pvar;
    if (walker_thrower_pre_update() != 0) {
        return;
    }
    sp00.q = *(vu0_q *)&m->position;
    switch (m->behavior) {
    case 0:
        if ((moby_substate_entered(m) != 0) && (pv->react_delay == 0)) {
            pv->react_delay = rand_int_us(0, 0x28);
        }
        if ((pv->target_valid == 1) && (timer_tick_short_us(&pv->react_delay) != 0)) {
            pv->walker.turn_limit = DEG_TO_RAD(4.0f);
            moby_set_state(m, 0xD, 2);
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 10);
            }
            if (pv->map_path_index != 0) {
                moby_set_state(m, 0x14, 2);
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 10);
                }
                if (pv->map_path_index == 2) {
                    moby_set_state(m, 0x15, -1);
                }
            }
            if (pv->cuboid_index != -1) {
                moby_set_state(m, 8, -1);
                if (m->cur_seq != 7) {
                    moby_anim_blend_us(m, 7, 0, 6);
                }
            }
        } else if ((pv->alerted != 0) && (timer_tick_short_us(&pv->react_delay) != 0) && (pv->map_path_index == 0)) {
            m->behavior = 1;
            m->pending_flags &= 0xFD;
            pv->alerted = 0;
            if (pv->give_up_timer < 0x12C) {
                pv->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->target_valid == 1) {
            pv->walker.turn_limit = DEG_TO_RAD(4.0f);
            moby_set_state(m, 0xD, 2);
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 0, 10);
            }
        }
        break;
    case 2:
        if ((pv->target_valid != 1) && (m->state != 0x14) && (m->state != 0xE) && (m->state != 0x10)) {
            if (m->cur_seq != 7) {
                moby_anim_blend_us(m, 7, 0, 10);
            }
            moby_set_state(m, 9, 1);
            pv->last_target_position = *(vu0_q *)&pv->unk_220;
            pv->give_up_timer = rand_int_us(0x244, 0x258);
        }
        break;
    case 3:
        {
            s32 r;
            pv->reaction.checks_ground = 1;
            r = enemy_knockback_update(m, &pv->reaction.pulse.timer);
            if (r & 1) {
                moby_killed_default(m);
                death_list_add(m, 0, 0);
                return;
            }
            if (r & 2) {
                if (pv->target_valid == 1) {
                    if (walker_find_throwable(m) != 0) {
                        moby_set_state(m, 0xD, 2);
                        if (m->cur_seq != 6) {
                            moby_anim_blend_us(m, 6, 0, 10);
                        }
                    } else {
                        moby_set_state(m, 0xC, 2);
                        if (m->cur_seq != 7) {
                            moby_anim_blend_us(m, 7, 0, 10);
                        }
                    }
                } else {
                    if (m->cur_seq != 7) {
                        moby_anim_blend_us(m, 7, 0, 10);
                    }
                    moby_set_state(m, 9, 1);
                    pv->last_target_position = *(vu0_q *)&pv->unk_220;
                    pv->give_up_timer = rand_int_us(0x244, 0x258);
                }
            }
        }
        break;
    case 4:
        m->position.z -= 0.200000018f;
        break;
    }
                switch (m->state) {                    /* switch 2 */
                case 1:
                case 26:
                    break;
                case 2:                             /* switch 2 */
                    pv->walker.turn_limit = DEG_TO_RAD(35.0f);
                    walker_set_params(m, walker_thrower_patrol_accel_us * 0.000277777785f, D_L24_001DD568_003510A0 * NTSC_FRAME_TIME, D_L24_001DD574_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD570_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                    if (walker_follow_path(m, D_L24_0021D600_003510A0[pv->path_index]) != 0) {
                        moby_set_state(m, 4, -1);
                        if (m->cur_seq != 2) {
                            moby_anim_blend_us(m, 2, 0, 20);
                        }
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (m->anim_flags & 2) {
                        temp_4_3 = pv->path_index;
                        if (temp_4_3 != -1) {
                            temp_16 = &m->position;
                            temp_18 = D_L24_0021D600_003510A0[temp_4_3];
                            distance = vec_distance_xy_us(temp_16, (u8 *)temp_18 + 0x10);
                            if (vec_distance_xy_us(temp_16, (u8 *)temp_18 + (*temp_18 * 0x10)) < distance) {
                                walker_set_path(m, D_L24_0021D600_003510A0[pv->path_index], 0, *temp_18 - 1);
                            } else {
                                walker_set_path(m, D_L24_0021D600_003510A0[pv->path_index], *temp_18 - 1, 0);
                            }
                            moby_set_state(m, 2, -1);
                            if (m->cur_seq != 4) {
                                moby_anim_blend_us(m, 4, 0, 20);
                            }
                        } else {
                            moby_set_state(m, 6, -1);
                            if (m->cur_seq != 4) {
                                moby_anim_blend_us(m, 4, 0, 20);
                            }
                        }
                    }
                    walker_step_in_place_yaw(m, m->rotation.z);
                    break;
                case 6:                             /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        walker_set_params(m, walker_thrower_patrol_accel_us * 0.000277777785f, D_L24_001DD568_003510A0 * NTSC_FRAME_TIME, D_L24_001DD574_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD570_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                        vec_random_direction_length(&sp10, 4.0f, 6.0f);
                        vec_add_ab(pv->pad_300, &sp10, &m->position);
                    }
                    point = pv->pad_300;
                    walker_step_facing_point(m, point);
                    if (vec_distance_xy_us(&m->position, point) < 2.0f) {
                        moby_set_state(m, 4, -1);
                        if (m->cur_seq != 2) {
                            moby_anim_blend_us(m, 2, 0, 20);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        walker_set_params(m, D_L24_001DD55C_003510A0 * 0.000277777785f, D_L24_001DD558_003510A0 * NTSC_FRAME_TIME, D_L24_001DD564_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD560_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                    }
                    walker_step_facing_point(m, (&pv->last_target_position));
                    if (walker_check_ledge(m) == 1) {
                        moby_set_state(m, 0x18, -1);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 15);
                        }
                    }
                    if ((vec_distance_xy_us(&m->position, (&pv->last_target_position)) < 6.0f) || (pv->timer >= 0x10)) {
                        moby_set_state(m, 0xA, -1);
                        if (m->cur_seq != 0xB) {
                            moby_anim_blend_us(m, 0xB, 0, 8);
                        }
                    }
                    break;
                case 10:                             /* switch 2 */
                    if (m->anim_flags & 2) {
                        moby_set_state(m, 4, -1);
                        if (m->cur_seq != 1) {
                            moby_anim_blend_us(m, 1, 0, 8);
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        walker_set_params(m, D_L24_001DD55C_003510A0 * 0.000277777785f, D_L24_001DD558_003510A0 * NTSC_FRAME_TIME, D_L24_001DD564_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD560_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                    }
                    hero_data = (u8 *)&D_L24_001DF600_003510A0[pv->cuboid_index];
                    temp_18_2 = hero_data + 0x30;
                    if (vec_distance_xy_us((&m->position), temp_18_2) < 0.5f) {
                        walker_turn_towards(m, ((struct Hero *)hero_data)->unk_78);
                    } else {
                        walker_step_facing_point(m, temp_18_2);
                    }
                    if ((vec_distance_xy_us((&m->position), hero_data + 0x30) < 0.5f) && (angle_between_us(m->rotation.z, ((struct Hero *)hero_data)->unk_78) < DEG_TO_RAD(10.0f))) {
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 10);
                        }
                        moby_set_state(m, 0x18, -1);
                    }
                    break;
                case 12:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        if (m->cur_seq == 7) {
                            walker_set_params(m, D_L24_001DD55C_003510A0 * 0.000277777785f, D_L24_001DD558_003510A0 * NTSC_FRAME_TIME, D_L24_001DD564_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD560_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                        } else {
                            walker_set_params(m, walker_thrower_patrol_accel_us * 0.000277777785f, D_L24_001DD568_003510A0 * NTSC_FRAME_TIME, D_L24_001DD574_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD570_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                        }
                        nav_goal_set_moby(m, pv->target_moby, (&pv->nav_goal.waypoint.x));
                        pv->weave_angle = (f32) (rand_range_signed_us(D_L24_001DD5A4_003510A0, D_L24_001DD5A8_003510A0) * DEG_TO_RAD(1.0f));
                    }
                    if (walker_check_ledge(m) == 1) {
                        moby_set_state(m, 0x18, -1);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 15);
                        }
                    }
                    if ((pv->timer >= 4) && (walker_check_ledge(m) == 1)) {
                        moby_set_state(m, 0x18, -1);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 5);
                        }
                    }
                    target = pv->target_moby;
                    if (target != pv->nav_goal.goal_moby) {
                        nav_goal_set_moby(m, target, (&pv->nav_goal.waypoint.x));
                    }
                    nav_goal_update_us(m, (&pv->nav_goal.waypoint.x), 0, 0);
                    walker_step_weaving(m, (&pv->nav_goal.waypoint.x), pv->weave_angle);
                    if ((vec_distance_xy_us(&m->position, &pv->unk_220) < D_L24_001DD57C_003510A0) && (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) < (D_L24_001DD578_003510A0 * DEG_TO_RAD(1.0f)))) {
                        if (rand_below_us(2) != 0) {
                            if (m->cur_seq != 0xF) {
                                moby_anim_blend_us(m, 0xF, 0, 10);
                            }
                            moby_set_state(m, 0x12, -1);
                        } else {
                            if (m->cur_seq != 0x10) {
                                moby_anim_blend_us(m, 0x10, 0, 10);
                            }
                            moby_set_state(m, 0x12, -1);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    if (((u32) (m->prev_seq - 8) < 2U) && (pv->held_moby == 0) && (moby_anim_frame_number(m) > 9.0f) && (moby_point_position_us(m, 0, &sp10), (coll_sphere_push(&sp10, 1, m, D_L24_001DD580_003510A0) != 0))) {
                        struct Hero *e = (struct Hero *) D_L24_001E8F58_003510A0[0];
                        if ((e != 0) && (e == pv->pickup_moby)) {
                            pv->held_moby = e;
                            *(s32 *)&e->rot.z = 0;
                            moby = pv->pickup_moby;
                            if (moby->oclass == 0x1663) {
                                moby->class_byte = 1;
                            }
                        }
                    }
                    if (pv->pickup_moby != 0) {
                        walker_step_in_place_yaw(m, fast_atan2_us(*(f32 *)&((struct Hero *)(pv->pickup_moby))->unk_10 - m->position.x, ((struct Moby *)(pv->pickup_moby))->position.y - m->position.y));
                    } else {
                        walker_step_in_place(m);
                    }
                    if (anim_frame_reached_us(m, 18.0f) != 0) {
                        if (pv->held_moby != 0) {
                            moby_set_state(m, 0x10, -1);
                            if (m->cur_seq != 0xA) {
                                moby_anim_blend_us(m, 0xA, 0, (s32) rand_range_us(6.0f, 10.0f));
                            }
                        } else if (walker_find_throwable(m) != 0) {
                            moby_set_state(m, 0xD, -1);
                            if (vec_distance_xy_us(&m->position, pv->pickup_moby + 0x10) < 6.0f) {
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else if (m->cur_seq != 6) {
                                moby_anim_blend_us(m, 6, 0, 10);
                            }
                        }
                    }
                    temp_2 = pv->pickup_moby;
                    if ((temp_2 == 0) || (temp_3 = *(u8 *)&((struct Hero *)temp_2)->unk_20, (temp_3 == 0xFE)) || (temp_3 == 0xFD)) {
                        if (walker_find_throwable(m) != 0) {
                            moby_set_state(m, 0xD, -1);
                            if (vec_distance_xy_us(&m->position, pv->pickup_moby + 0x10) < 6.0f) {
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else if (m->cur_seq != 6) {
                                moby_anim_blend_us(m, 6, 0, 10);
                            }
                        } else {
                            moby_set_state(m, 0xC, -1);
                            if ((pv->damage.infected == 0) && (vec_distance_xy_us(&m->position, pv->target_moby + 0x10) < 6.0f)) {
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else if (m->cur_seq != 7) {
                                moby_anim_blend_us(m, 7, 0, 10);
                            }
                        }
                        if (pv->unk_33C != 0) {
                            moby_set_state(m, 0xB, -1);
                            if (m->cur_seq != 4) {
                                moby_anim_blend_us(m, 4, 0, 15);
                            }
                            pv->unk_33C = 0;
                        }
                    }
                    if (pv->unk_2F0 != 0) {
                        moby_set_state(m, 0xC, -1);
                        if ((pv->damage.infected == 0) && (vec_distance_xy_us(&m->position, pv->target_moby + 0x10) < 6.0f)) {
                            if (m->cur_seq != 4) {
                                moby_anim_blend_us(m, 4, 0, 10);
                            }
                        } else if (m->cur_seq != 7) {
                            moby_anim_blend_us(m, 7, 0, 10);
                        }
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (walker_target_line_clear(((u8 *)m)) != 0) {
                        if (m->cur_seq != 0xA) {
                            moby_anim_blend_us(m, 0xA, 0, (s32) rand_range_us(6.0f, 10.0f));
                        }
                        moby_set_state(m, 0x10, -1);
                    } else {
                        moby_set_state(m, 0x11, -1);
                        if (m->cur_seq != 5) {
                            moby_anim_blend_us(m, 5, 0, 6);
                        }
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        walker_set_params(m, walker_thrower_patrol_accel_us * 0.000277777785f, D_L24_001DD568_003510A0 * NTSC_FRAME_TIME, D_L24_001DD574_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD570_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                    }
                    walker_step_weaving(m, &pv->unk_220, DEG_TO_RAD(25.0f));
                    if (walker_target_line_clear(((u8 *)m)) != 0) {
                        if (m->cur_seq != 0xA) {
                            moby_anim_blend_us(m, 0xA, 0, (s32) rand_range_us(6.0f, 10.0f));
                        }
                        moby_set_state(m, 0x10, -1);
                    }
                    break;
                case 16:                            /* switch 2 */
                    ratchet = pv->target_moby;
                    walker_turn_towards(m, fast_atan2_us(ratchet->position.x - m->position.x, ratchet->position.y - m->position.y));
                    if ((m->prev_seq == 0xA) && (anim_frame_reached_us(m, 16.5f) != 0)) {
                        vec_sub_ab(&sp10, &pv->unk_220, &((struct Moby *)pv->held_moby)->position);
                        vec_set_length_us(&sp10, &sp10, D_L24_001DD59C_003510A0 * NTSC_FRAME_TIME);
                        sp10.f[2] = ballistic_launch_vz(pv->held_moby + 0x10, &pv->unk_220, 0, D_L24_001DD59C_003510A0 * NTSC_FRAME_TIME, -(D_L24_001DD5A0_003510A0 * 0.000277777785f));
                        temp_6 = pv->held_moby;
                        thrown_object_spawn(m, &sp10, temp_6 + 0x10, temp_6 + 0xF0, ((struct Moby *)(pv->pickup_moby))->oclass, D_L24_001DD5A0_003510A0 * 0.000277777785f, (f32) pv->damage.damage2);
                        moby_remove_us(pv->held_moby);
                        pv->held_moby = 0;
                    }
                    if (m->anim_flags & 2) {
                        if (rand_below_us(2) != 0) {
                            if (m->cur_seq != 0xB) {
                                moby_anim_blend_us(m, 0xB, 0, 10);
                            }
                            moby_set_state(m, 0x13, -1);
                            break;
                        }
                        if (walker_find_throwable(m) != 0) {
                            moby_set_state(m, 0xD, -1);
                            if (m->cur_seq != 6) {
                                moby_anim_blend_us(m, 6, 0, 10);
                            }
                            if ((vec_distance_xy_us(&m->position, pv->pickup_moby + 0x10) < 6.0f) && (m->cur_seq != 4)) {
                                moby_anim_blend_us(m, 4, 0, 10);
                            }
                        } else {
                            moby_set_state(m, 0xC, -1);
                            if ((pv->damage.infected == 0) && (vec_distance_xy_us(&m->position, pv->target_moby + 0x10) < 6.0f)) {
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else if (m->cur_seq != 7) {
                                moby_anim_blend_us(m, 7, 0, 10);
                            }
                            if (pv->unk_33C != 0) {
                                moby_set_state(m, 0xB, -1);
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 15);
                                }
                                pv->unk_33C = 0;
                            }
                        }
                    }
                    break;
                case 19:                            /* switch 2 */
                    if (m->anim_flags & 2) {
                        if (walker_find_throwable(m) != 0) {
                            moby_set_state(m, 0xD, -1);
                            if (m->cur_seq != 6) {
                                moby_anim_blend_us(m, 6, 0, 10);
                            }
                            if ((vec_distance_xy_us(&m->position, pv->pickup_moby + 0x10) < 6.0f) && (m->cur_seq != 4)) {
                                moby_anim_blend_us(m, 4, 0, 10);
                            }
                        } else {
                            moby_set_state(m, 0xC, -1);
                            if ((pv->damage.infected == 0) && (vec_distance_xy_us(&m->position, pv->target_moby + 0x10) < 6.0f)) {
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else if (m->cur_seq != 7) {
                                moby_anim_blend_us(m, 7, 0, 10);
                            }
                            if (pv->unk_33C != 0) {
                                moby_set_state(m, 0xB, -1);
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 15);
                                }
                                pv->unk_33C = 0;
                            }
                        }
                    }
                    break;
                case 13:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        if (m->cur_seq == 7) {
                            walker_set_params(m, D_L24_001DD55C_003510A0 * 0.000277777785f, D_L24_001DD558_003510A0 * NTSC_FRAME_TIME, D_L24_001DD564_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD560_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                        } else {
                            walker_set_params(m, walker_thrower_patrol_accel_us * 0.000277777785f, D_L24_001DD568_003510A0 * NTSC_FRAME_TIME, D_L24_001DD574_003510A0 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L24_001DD570_003510A0 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                        }
                        if (pv->pickup_moby != 0) {
                            nav_goal_set_moby(m, pv->pickup_moby, &pv->nav_goal.waypoint.x);
                        }
                    }
                    if (pv->unk_2F0 != 0) {
                        moby_set_state(m, 0xC, -1);
                        if ((pv->damage.infected == 0) && (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) < 6.0f)) {
                            if (m->cur_seq != 4) {
                                moby_anim_blend_us(m, 4, 0, 10);
                            }
                        } else if (m->cur_seq != 7) {
                            moby_anim_blend_us(m, 7, 0, 10);
                        }
                    } else {
                        struct Moby *t = pv->pickup_moby;
                        if ((t == 0) || (t->state == 0xFE) || (t->state == 0xFD)) {
                            if (walker_find_throwable(m) != 0) {
                                moby_set_state(m, 0xD, -1);
                                if (m->cur_seq != 6) {
                                    moby_anim_blend_us(m, 6, 0, 10);
                                }
                                if ((vec_distance_xy_us(&m->position, &((struct Moby *)pv->pickup_moby)->position) < 6.0f) && (m->cur_seq != 4)) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else {
                                moby_set_state(m, 0xC, -1);
                                if ((pv->damage.infected == 0) && (vec_distance_xy_us(&m->position, &((struct Moby *)pv->target_moby)->position) < 6.0f)) {
                                    if (m->cur_seq != 4) {
                                        moby_anim_blend_us(m, 4, 0, 10);
                                    }
                                } else if (m->cur_seq != 7) {
                                    moby_anim_blend_us(m, 7, 0, 10);
                                }
                                if (pv->unk_33C != 0) {
                                    moby_set_state(m, 0xB, -1);
                                    if (m->cur_seq != 4) {
                                        moby_anim_blend_us(m, 4, 0, 15);
                                    }
                                    pv->unk_33C = 0;
                                }
                            }
                        } else {
                            if (t != pv->nav_goal.goal_moby) {
                                nav_goal_set_moby(m, t, &pv->nav_goal.waypoint.x);
                            }
                            nav_goal_update_us(m, &pv->nav_goal.waypoint.x, 0, 0);
                            walker_step_facing_point(m, &pv->nav_goal.waypoint.x);
                            if (((struct Moby *)pv->pickup_moby)->oclass == 0x1663) {
                                if ((vec_distance_xy_us(&m->position, &((struct Moby *)pv->pickup_moby)->position) < D_L24_001DD594_003510A0) && (angle_between_us(m->rotation.z, fast_atan2_us(*(f32 *)&((struct Hero *)pv->pickup_moby)->unk_10 - m->position.x, ((struct Moby *)pv->pickup_moby)->position.y - m->position.y)) < (D_L24_001DD590_003510A0 * DEG_TO_RAD(1.0f)))) {
                                    if (fabs_asm(m->position.z - ((struct Moby *)pv->pickup_moby)->position.z) < D_L24_001DD598_003510A0) {
                                        if (m->cur_seq != 8) {
                                            moby_anim_blend_us(m, 8, 0, 10);
                                        }
                                        moby_set_state(m, 0xE, -1);
                                    } else {
                                        if (m->cur_seq != 9) {
                                            moby_anim_blend_us(m, 9, 0, 10);
                                        }
                                        moby_set_state(m, 0xE, -1);
                                    }
                                }
                            } else if ((vec_distance_xy_us(&m->position, &((struct Moby *)pv->pickup_moby)->position) < D_L24_001DD594_003510A0) && (angle_between_us(m->rotation.z, fast_atan2_us(*(f32 *)&((struct Hero *)pv->pickup_moby)->unk_10 - m->position.x, ((struct Moby *)pv->pickup_moby)->position.y - m->position.y)) < (D_L24_001DD590_003510A0 * DEG_TO_RAD(1.0f)))) {
                                if ((fabs_asm(m->position.z - ((struct Moby *)pv->pickup_moby)->position.z) < D_L24_001DD598_003510A0) || (((struct Moby *)pv->pickup_moby)->oclass == 0x1663)) {
                                    if (m->cur_seq != 8) {
                                        moby_anim_blend_us(m, 8, 0, 10);
                                    }
                                    moby_set_state(m, 0xE, -1);
                                } else {
                                    if (m->cur_seq != 9) {
                                        moby_anim_blend_us(m, 9, 0, 10);
                                    }
                                    moby_set_state(m, 0xE, -1);
                                }
                            } else if (*(u8 *)&D_L24_001DF0C0_003510A0 == (u8)((s32)m >> 8)) {
                                moby_set_triggered(pv->pickup_moby, 0);
                                walker_find_throwable(m);
                            }
                            if (walker_check_ledge(m) == 1) {
                                moby_set_state(m, 0x18, -1);
                                if (m->cur_seq != 3) {
                                    moby_anim_blend_us(m, 3, 0, 15);
                                }
                            }
                        }
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_2_6 = pv->target_moby;
                    walker_step_in_place_yaw(m, fast_atan2_us(temp_2_6->position.x - m->position.x, temp_2_6->position.y - m->position.y));
                    if (m->anim_flags & 2) {
                        if ((vec_distance_xy_us((&m->position), &pv->unk_220) > D_L24_001DD57C_003510A0) || (angle_between_us(m->rotation.z, fast_atan2_us(pv->unk_220 - m->position.x, pv->unk_224 - m->position.y)) > (D_L24_001DD578_003510A0 * DEG_TO_RAD(1.0f)))) {
                            if ((pv->damage.infected == 0) && (vec_distance_xy_us((&m->position), pv->target_moby + 0x10) < 6.0f)) {
                                if (m->cur_seq != 4) {
                                    moby_anim_blend_us(m, 4, 0, 10);
                                }
                            } else if (m->cur_seq != 7) {
                                moby_anim_blend_us(m, 7, 0, 10);
                            }
                            moby_set_state(m, 0xC, -1);
                        } else if (rand_below_us(2) != 0) {
                            if (m->cur_seq != 0xF) {
                                moby_anim_blend_us(m, 0xF, 0, 10);
                            }
                            moby_set_state(m, 0x12, -1);
                        } else {
                            if (m->cur_seq != 0x10) {
                                moby_anim_blend_us(m, 0x10, 0, 10);
                            }
                            moby_set_state(m, 0x12, -1);
                        }
                    }
                    if ((moby_anim_frame_number(m) > 10.0f) && (m->prev_seq == 0xF)) {
                        ball_damage_pushed_at_joint(m, 0, D_L24_001DD580_003510A0, (f32) pv->damage.damage, (pv->damage.infected != 0) ? 0x08010001 : 0x08000001, D_L24_001DD584_003510A0, 0, 1, 0);
                    } else if ((moby_anim_frame_number(m) > 10.0f) && (m->prev_seq == 0x10)) {
                        ball_damage_pushed_at_joint(m, 1, D_L24_001DD580_003510A0, (f32) pv->damage.damage, (pv->damage.infected != 0) ? 0x08010001 : 0x08000001, D_L24_001DD584_003510A0, 0, 1, 0);
                    }
                    break;
                case 24:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        sp10.f[0] = fast_cos_us(m->rotation.z) * 7.5f;
                        temp_f0 = fast_sin_us(m->rotation.z) * 7.5f;
                        sp10.f[2] = 0.0f;
                        sp10.f[1] = temp_f0;
                        vec_add_ab(&sp10, &m->position, &sp10);
                        pv->landing_z = raycast_down_height_us(&sp10, 0, 0, 0.5f);
                        pv->takeoff_z = (f32) m->position.z;
                    }
                    if (m->prev_seq == 3) {
                        f32 t;
                        m->anim_speed = 1.0f;
                        t = moby_anim_frame_number(m);
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length_us(&sp30, m->matrix, 0.3409091f);
                            vec_add_ba(&sp10, &m->position, &sp30);
                        }
                        if ((t > 11.0f) && (t < 17.0f)) {
                            approach_eased_us(&sp10.f[2], pv->landing_z + 1.5f, &pv->z_speed2, NTSC_FRAME_TIME, 0.11904763f, 0.25f);
                        }
                        if (t == 17.0f) {
                            pv->z_speed2 = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            if (fabs_asm(pv->landing_z - pv->takeoff_z) > 6.0f) {
                                m->anim_speed = 0.35f;
                            } else {
                                m->anim_speed = 0.8f;
                            }
                            approach_eased_us(&sp10.f[2], pv->landing_z, &pv->z_speed2, (0.3f / 14.0f), 0.15f, 0.3f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&sp20, &sp10, &m->position);
                            walker_move_by(m, &sp20);
                        }
                        if (m->anim_flags & 2) {
                            pv->walker.turn_limit = DEG_TO_RAD(4.0f);
                            moby_set_state(m, 0xD, 2);
                            if (m->cur_seq != 6) {
                                moby_anim_blend_us(m, 6, 0, 10);
                            }
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        temp_4_6 = *(void **)&m->pclass;
                        mode_flags = m->mode_flags & 0xFFBE;
                        m->mode_flags = mode_flags;
                        m->mode_flags = (u16) (mode_flags | (temp_4_6->mode_flags & 0x1000));
                        m->collision = (s32) temp_4_6->collision;
                    }
                    if (m->prev_seq == 3) {
                        f32 t = moby_anim_frame_number(m);
                        temp_16_6 = (u8 *)&D_L24_001DF600_003510A0[(t < 17.0f) ? pv->unk_324 : pv->unk_328];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length_us(&sp30, m->matrix, 0.18181819f);
                            vec_add_ba(&sp10, &m->position, &sp30);
                        } else {
                            m->anim_speed = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t < 17.0f) {
                                m->anim_speed = 0.5f;
                                approach_eased_us(&sp10.f[2], ((struct Hero *)temp_16_6)->unk_38 + 1.5f, &pv->z_speed2, 0.25f, 0.03125f, 0.375f);
                            }
                        }
                        if (t == 17.0f) {
                            pv->z_speed2 = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            approach_float_us(&m->anim_speed, 0.75f, 0.2f);
                            approach_eased_us(&sp10.f[2], ((struct Hero *)temp_16_6)->unk_38, &pv->z_speed2, 0.3f, 0.3f, 0.48000002f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&sp20, &sp10, &m->position);
                            walker_move_by(m, &sp20);
                        }
                        if (anim_frame_reached_us(m, 31.0f) != 0) {
                            m->anim_speed = 1.0f;
                            pv->walker.turn_limit = DEG_TO_RAD(4.0f);
                            if (m->cur_seq != 8) {
                                moby_anim_blend_us(m, 8, 0, 10);
                            }
                            moby_set_state(m, 0xE, 2);
                            pv->reaction.checks_ground = 1;
                        }
                    }
                    break;
                case 11:                            /* switch 2 */
                    sp10.f[0] = 443.82f;
                    sp10.f[2] = 21.11f;
                    sp10.f[1] = 137.81f;
                    walker_turn_towards(m, fast_atan2_us(443.82f - m->position.x, 137.81f - m->position.y));
                    if (angle_between_us(m->rotation.z, fast_atan2_us(sp10.f[0] - m->position.x, sp10.f[1] - m->position.y)) < DEG_TO_RAD(6.0f)) {
                        moby_set_state(m, 0x18, -1);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 15);
                        }
                        pv->unk_33C = 0;
                    }
                    break;
                case 21:                            /* switch 2 */
                    if (moby_state_entered(m) != 0) {
                        temp_4_7 = *(void **)&m->pclass;
                        temp_3_4 = m->mode_flags & 0xFFBE;
                        m->mode_flags = temp_3_4;
                        m->mode_flags = (u16) (temp_3_4 | (temp_4_7->mode_flags & 0x1000));
                        m->collision = (s32) temp_4_7->collision;
                    }
                    if (m->prev_seq == 3) {
                        f32 t = moby_anim_frame_number(m);
                        temp_16_7 = (u8 *)&D_L24_001DF600_003510A0[(t < 17.0f) ? pv->unk_324 : pv->unk_328];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_set_length_us(&sp30, m->matrix, 0.18181819f);
                            vec_add_ba(&sp10, &m->position, &sp30);
                        } else {
                            m->anim_speed = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t <= 17.0f) {
                                m->anim_speed = 0.75f;
                                approach_eased_us(&sp10.f[2], ((struct Hero *)temp_16_7)->unk_38 + 1.5f, &pv->z_speed2, 0.25f, 0.013888889f, 0.275f);
                            }
                        }
                        if (t == 17.0f) {
                            pv->z_speed2 = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            approach_float_us(&m->anim_speed, 1.0f, 0.075f);
                            approach_eased_us(&sp10.f[2], ((struct Hero *)temp_16_7)->unk_38, &pv->z_speed2, 0.060000002f, 0.90000004f, 0.96000004f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&sp20, &sp10, &m->position);
                            walker_move_by(m, &sp20);
                        }
                        if (anim_frame_reached_us(m, 31.0f) != 0) {
                            m->anim_speed = 1.0f;
                            pv->walker.turn_limit = DEG_TO_RAD(4.0f);
                            if (m->cur_seq != 8) {
                                moby_anim_blend_us(m, 8, 0, 10);
                            }
                            moby_set_state(m, 0xE, 2);
                            pv->reaction.checks_ground = 1;
                        }
                    }
                    break;
                case 7:                             /* switch 2 */
                    if (((s32) D_L24_001DF0C0_003510A0 >= 3) && ((temp_16_8 = D_L24_001DF51C_003510A0 + (pv->watched_moby_index << 8), temp_4_8 = moby_damage_record_us(temp_16_8), (temp_16_8 == 0)) || (temp_3_5 = *(u8 *)&((struct Hero *)temp_16_8)->unk_20, (temp_3_5 == 0xFE)) || (temp_3_5 == 0xFD) || (temp_4_8->health <= 0.0f)) && (pv->target_valid == 1)) {
                        moby_set_state(m, 0x14, 2);
                        if (m->cur_seq != 3) {
                            moby_anim_blend_us(m, 3, 0, 10);
                        }
                    }
                    break;
                }
            vec_sub_ba(&sp10, &m->position, &sp00);
            if ((vec_length_xy_us(&sp10) < 0.0500000045f) && ((state = m->state, (state == 0xC)) || (state == 9) || (state == 0xD))) {
                pv->timer = (s32) (pv->timer + 1);
            } else {
                timer_tick_us(&pv->timer);
            }
            if (((u32) (m->state - 0x14) >= 2U) && (height_above_ground(&m->position, 0, 0) < 0.1f)) {
                behavior = m->behavior;
                if (behavior != 4) {
                if ((behavior != 3) && ((collision_hit_material_us() == 0) || (collision_hit_material_us() == 1))) {
                    moby_set_state(m, 0x17, 4);
                    if (m->cur_seq != 0xE) {
                        moby_anim_blend_us(m, 0xE, 6, 6);
                    }
                    posz = &m->position.z;
                    sp20.q = *(vu0_q *)&m->position;
                    fx_ring_spawn_level(&sp20, 3, 3.25f, 1.025f);
                    for (var_16_2 = 2; var_16_2 >= 0; var_16_2--) {
                        sp30.f[0] = m->position.x + rand_range_us(-0.3f, 0.3f);
                        temp_f1 = m->position.y + rand_range_us(-0.3f, 0.3f);
                        sp30.f[2] = m->position.z;
                        sp30.f[1] = temp_f1;
                        particle_spawn_ripple(&sp30, posz, -1, rand_range_us(0.5f, 0.75f), 5250.0f);
                    }
                    var_18 = 0xF;
                    do {
                        var_18 -= 1;
                        angle = rand_angle_us();
                        temp_f20_2 = rand_range_us(0, 0.0500000045f);
                        sp30.f[0] = fast_cos_us(angle) * temp_f20_2;
                        sp30.f[1] = fast_sin_us(angle) * temp_f20_2;
                        sp30.f[2] = rand_range_us(0.0500000045f, 0.13333334f);
                        sp40.f[0] = m->position.x + (sp30.f[0] * 8.0f);
                        sp40.f[1] = m->position.y + (sp30.f[0] * 8.0f);
                        sp40.f[2] = m->position.z - rand_range_us(0, 0.2f);
                        temp_16_9 = rand_below_us(2);
                        particle_spawn_falling_us(&sp40, &sp30, temp_16_9, rand_int_us(0x5A, 0x78));
                    } while (var_18 >= 0);
                }
                }
            }
            walker_thrower_post_update_us(m);
}
/* localdecomp:end func_L24_003510A0 */
