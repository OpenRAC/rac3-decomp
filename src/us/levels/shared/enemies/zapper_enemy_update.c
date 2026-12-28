#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BEE80 */
extern s32 zapper_common_update(struct Moby *);
extern void moby_remove_us(void *);
extern void zapper_respawn(struct Moby *);
extern void zapper_effects_update_us(struct Moby *);
extern void zapper_die(struct Moby *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 rand_range_signed_us(f32, f32);
extern s32 timer_tick_short_us(void *);
extern void func_L05_003C0E30_003BEE80(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void alert_group_e81e0(s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_frame_move_to(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern s32 walker_l04_follow_path(void *, s32);
extern s32 walker_follow_path(void *, s32);
extern s32 walker_turn_towards(void *, f32);
extern f32 moby_relative_yaw(void *, void *, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void moby_play_sound_us(s32, s32, void *);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void scoutbot_zap_us(void *, void *, void *, void *, s32, s32);

extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
/* D_001D545C_003BEE80 (with `.extern ..., 16`) is a per-function alias: retail reads 0x1D545C
 * with lui twice and through $gp once in this function, so one name cannot serve all three. */
extern s32 D_001D545C_003BEE80;
__asm__(".extern D_001D545C_003BEE80, 16");
extern s32 zapper_explosion_color_us;
__asm__(".extern D_L05_001DEB40, 4");
extern s32 zapper_sparkle_color_us;
__asm__(".extern D_L05_001DEB44, 4");
extern s32 map_path_table_daxx_us[];
extern u8 D_L05_001D66B0;
extern s16 zap_path_rebuild_timers_us[][4];

/* A new target at a random angle, lo to hi from the home point p+0x310. */
static __inline__ void target_003C0EA8(struct ZapperVars *p, f32 lo, f32 hi) {
    f32 a = rand_angle_us();
    f32 r = rand_range_us(lo, hi);

    qzero(&p->goal_2E0);
    p->goal_2E0.x = fast_cos_us(a) * r;
    p->goal_2E0.y = fast_sin_us(a) * r;
    vec_add_ab(&p->goal_2E0, &p->goal_2E0, &p->position);
}

/* Switches the enemy to its flying movement settings. */
static __inline__ void fly_003C0EA8(struct Moby *m, struct ZapperVars *p) {
    p->move_flags |= 4;
    p->step_up = 0.7f;
    p->step_down = 0.7f;
    m->mode_flags |= 0x100;
    p->max_slope = DEG_TO_RAD(720.0f);
    p->move_flags |= 1;
}

/* Update for an enemy that shoots zaps from two joints. It wanders around its home point, moves
   in on its target on foot or flying, charges up and fires, and can first follow a path. */
void zapper_enemy_update_us(struct Moby *m) {
    struct ZapperVars *p = m->pvar;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 mB0[3];
    f32 fE0;
    s32 r;
    f32 d;
    f32 lim;

    if (zapper_common_update(m) != 0) {
        moby_remove_us(m);
        return;
    }

    switch (m->behavior) {
    case 0:
        if (moby_substate_entered(m) != 0 && p->timer_2D6 == 0) {
            p->timer_2D6 = rand_int_us(0, 30);
        }
        if (p->target_info.valid == 1 && timer_tick_short_us(&p->timer_2D6) != 0) {
            func_L05_003C0E30_003BEE80(m);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 6);
            }
            moby_set_state(m, 7, 2);
            if (p->map_path_index != -1) {
                moby_set_state(m, 5, -1);
            }
        } else if (p->unk_2D8 != 0 && p->timer_2D6 == 0) {
            if (p->target_info.valid == 1) {
                func_L05_003C0E30_003BEE80(m);
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 6);
                }
                moby_set_state(m, 7, 2);
                if (p->map_path_index != -1) {
                    moby_set_state(m, 5, -1);
                }
            } else {
                moby_set_state(m, 2, 1);
            }
            p->unk_2D8 = 0;
            if (p->timer_2D0 < 300) {
                p->timer_2D0 = rand_int_us(480, 600);
            }
        }
        if (p->unk_2D8 != 0 && p->target_info.valid != 1) {
            timer_tick_short_us(&p->timer_2D6);
        }
        break;
    case 1:
        if (p->target_info.valid == 1) {
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 6);
            }
            moby_set_state(m, 7, 2);
        } else if (p->timer_2D0 == 0) {
            moby_set_state(m, 2, 0);
        }
        break;
    case 2:
        if (p->target_info.valid == 1 || moby_substate_entered(m) != 0) {
            break;
        }
        goto wake;
    case 3:
        r = enemy_knockback_update(m, &p->reaction);
        if (p->damage.health <= 0.0f) {
            if (m->group != 0xFF) {
                alert_group_e81e0(m->group, 0);
            }
            zapper_die(m);
            moby_point_position_us(m, 1, &v90);
            explosion_spawn_us(&v90, 0, 9, 9, 12, 12, 22, 0, 0.23f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us,
                              zapper_explosion_color_us,
                              zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us, zapper_explosion_color_us, 0);
            if (p->unk_324 == 0) {
                moby_remove_us(m);
            } else {
                zapper_respawn(m);
            }
            return;
        }
        if (r & 2) {
            if (p->target_info.valid == 1) {
                moby_set_state(m, 7, 2);
            } else {
            wake:
                moby_set_state(m, 4, 1);
                p->timer_2D0 = rand_int_us(580, 600);
            }
        }
        break;
    }

    switch (m->state) {
    case 2:
        if (m->anim_flags & 2) {
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            target_003C0EA8(p, 4.0f, 8.0f);
            p->timer_2D4 = rand_int_us(300, 530);
            if (p->unk_2F4 != 0) {
                fly_003C0EA8(m, p);
            }
            walker_set_params(m, 0.00222222228f, 0.0416666679f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (p->unk_2F4 != 0) {
            vec_set_length_us(&vA0, m->matrix, 3.0f);
            vec_add_ba(&v90, &m->position, &vA0);
            walker_frame_move_to(m, &v90);
            if (angle_between_us(m->rotation.z,
                              fast_atan2_us(p->goal_2E0.x - m->position.x,
                                            p->goal_2E0.y - m->position.y)) > DEG_TO_RAD(10.0f)) {
                f32 turn = DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME;

                vec_rotate_axis_us(m->matrix, m->matrix, &m->matrix[2], turn);
                vec_rotate_axis_us(&m->matrix[1], &m->matrix[1], &m->matrix[2], turn);
                m->rotation.z = fast_atan2_us(m->matrix[0].x, m->matrix[0].y);
            }
        } else {
            f32 *rz;
            f32 ang;

            walker_step(m, &p->goal_2E0, m->rotation.z);
            rz = &m->rotation.z;
            ang = fast_atan2_us(p->goal_2E0.x - m->position.x,
                                p->goal_2E0.y - m->position.y);
            angle_approach(rz, &p->rate, ang, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, 0);
        }
        if (vec_distance_xy_us(&m->position, &p->goal_2E0) < 0.75f) {
            target_003C0EA8(p, 2.0f, 6.0f);
        }
        if (timer_tick_short_us(&p->timer_2D4) != 0) {
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
            moby_set_state(m, 2, -1);
        }
        break;
    case 5:
        if (p->unk_2F4 != 0) {
            if (walker_l04_follow_path(m, map_path_table_daxx_us[p->map_path_index]) != 0 ||
                vec_distance_xy_us(&m->position, &p->target_info.position) < 5.0f) {
                moby_set_state(m, 7, -1);
            }
            break;
        }
        p->move_flags |= 0x400;
        if (walker_follow_path(m, map_path_table_daxx_us[p->map_path_index]) == 0) {
            if (D_001D545C_003BEE80 != 6) {
                break;
            }
            if (vec_distance_xy_us(&m->position, &p->target_info.position) < 5.0f) {
            } else {
                break;
            }
        }
        p->position = m->position;
        p->move_flags &= ~0x400;
        moby_set_state(m, 7, -1);
        if (D_001D545C_003BEE80 == 6) {
            fly_003C0EA8(m, p);
        }
        if (p->zone_2C0 != -1) {
            if (level_current_us != 6) {
                p->unk_2F4 = 1;
            }
            fly_003C0EA8(m, p);
        }
        break;
    case 6:
        if (moby_state_entered(m) != 0) {
            target_003C0EA8(p, 4.0f, 8.0f);
            p->timer_2D4 = rand_int_us(300, 530);
            if (p->unk_2F4 != 0) {
                fly_003C0EA8(m, p);
            }
            walker_set_params(m, 0.00222222228f, 0.0416666679f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (p->unk_2F4 != 0) {
            vec_set_length_us(&vA0, m->matrix, 3.0f);
            vec_add_ba(&v90, &m->position, &vA0);
            walker_frame_move_to(m, &v90);
            if (angle_between_us(m->rotation.z,
                              fast_atan2_us(p->goal_2E0.x - m->position.x,
                                            p->goal_2E0.y - m->position.y)) > DEG_TO_RAD(10.0f)) {
                f32 turn = DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME;

                vec_rotate_axis_us(m->matrix, m->matrix, &m->matrix[2], turn);
                vec_rotate_axis_us(&m->matrix[1], &m->matrix[1], &m->matrix[2], turn);
                m->rotation.z = fast_atan2_us(m->matrix[0].x, m->matrix[0].y);
            }
        } else {
            f32 *rz;
            f32 ang;

            walker_step(m, &p->goal_2E0, m->rotation.z);
            rz = &m->rotation.z;
            ang = fast_atan2_us(p->goal_2E0.x - m->position.x,
                                p->goal_2E0.y - m->position.y);
            angle_approach(rz, &p->rate, ang, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, 0);
        }
        if (vec_distance_xy_us(&m->position, &p->goal_2E0) < 0.75f) {
            target_003C0EA8(p, 2.0f, 6.0f);
        }
        if (m->class_byte == 0) {
            moby_set_state(m, 7, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00444444455f, 0.0833333358f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            if (m->class_byte == 0) {
                if (m->group != 0xFF) {
                    alert_group_e81e0(m->group, 1);
                }
            } else {
                moby_set_state(m, 6, -1);
                if (m->cur_seq != 0) {
                    moby_anim_blend_us(m, 0, 0, 10);
                }
            }
        }
        if (p->unk_2F4 != 0) {
            walker_frame_move_to(m, &p->target_info.position);
            vec_sub_ba(&v90, &m->position, &p->target_info.position);
            d = vec_distance_xy_us(&m->position, &p->target_info.position);
            lim = 1.8f;
        } else {
            walker_step_facing_point(m, &p->target_info.position);
            if (vec_distance_xy_us(&m->position, &p->target_info.position) < 1.8f) {
            } else {
                break;
            }
            d = angle_between_us(m->rotation.z,
                              fast_atan2_us(p->target_info.position.x - m->position.x,
                                            p->target_info.position.y - m->position.y));
            lim = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
        }
        if (d < lim) {
            moby_set_state(m, 8, -1);
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 10);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            vec_random_direction_length(&v90, 0.0f, 0.5f);
            vec_add_ab(&p->goal_300, &v90, &p->position);
        }
        if (p->unk_2F4 != 0) {
            walker_frame_move_to(m, &p->goal_300);
            vec_sub_ba(&v90, &m->position, &p->goal_300);
        } else {
            walker_step_facing_point(m, &p->goal_300);
        }
        if (vec_distance_xy_us(&m->position, &p->goal_300) < 0.5f) {
            moby_set_state(m, 7, -1);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            p->color = 0.0f;
        }
        walker_turn_towards(m, fast_atan2_us(p->target_info.position.x - m->position.x,
                                           p->target_info.position.y - m->position.y));
        if (p->unk_2F4 != 0 &&
            angle_between_us(m->rotation.z,
                          fast_atan2_us(p->goal_2E0.x - m->position.x,
                                        p->goal_2E0.y - m->position.y)) > DEG_TO_RAD(10.0f)) {
            vec_sub_ba(&v90, &p->target_info.position, &m->position);
            d = moby_relative_yaw(m, &v90, 0);
            fE0 = 0.0f;
            angle_approach(&fE0, &p->rate, d, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, 3.1415927f, 0);
            qzero(&vA0);
            vA0.z = p->rate;
            mat3_from_euler_vu0_us(mB0, &vA0);
            matrix_multiply_us(m->matrix, m->matrix, mB0);
        }
        if (moby_state_entered(m) != 0) {
            p->color = 0.0f;
            m->rotation.z = fast_atan2_us(m->matrix[0].x, m->matrix[0].y);
            moby_play_sound_us(6, 0, m);
        }
        {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position_us(m, 3, &v90);
                c = rand_range_us(s0, s1) * p->color;
                particle_spawn_sparkle(&v90, 3, p->color, c, zapper_sparkle_color_us, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
                a = p->color * t0;
                b = rand_range_us(t0, t1) * p->color;
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position_us(m, 4, &v90);
                c = rand_range_us(s0, s1) * p->color;
                particle_spawn_sparkle(&v90, 3, p->color, c, zapper_sparkle_color_us, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
                a = p->color * t0;
                b = rand_range_us(t0, t1) * p->color;
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
            }
        }
        if (m->state_time >= 41) {
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, 0, 10);
            }
            moby_set_state(m, 9, -1);
        }
        p->color += 0.0216666665f;
        break;
    case 9:
        if (anim_frame_reached_us(m, 4.0f) != 0) {
            p->goal_2E0 = p->target_info.position;
        }
        if (moby_anim_frame_number(m) < 6.0f || m->prev_seq != 4) {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position_us(m, 3, &v90);
                c = rand_range_us(s0, s1) * p->color;
                particle_spawn_sparkle(&v90, 3, p->color, c, zapper_sparkle_color_us, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
                a = p->color * t0;
                b = rand_range_us(t0, t1) * p->color;
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position_us(m, 4, &v90);
                c = rand_range_us(s0, s1) * p->color;
                particle_spawn_sparkle(&v90, 3, p->color, c, zapper_sparkle_color_us, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
                a = p->color * t0;
                b = rand_range_us(t0, t1) * p->color;
                particle_spawn_sparkle(&v90, 3, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed_us(n0, n1), &D_L05_001D66B0, z, 0);
            }
            p->color += 0.0216666665f;
        }
        if (anim_frame_reached_us(m, 8.0f) != 0) {
            s32 i;
            s32 slot;

            moby_play_sound_us(1, 0, m);
            moby_point_position_us(m, 3, &v90);
            vec_sub_ba(&vA0, &p->goal_2E0, &v90);
            vec_scale_us(&vA0, &vA0, 1.5f);
            if (vec_length_us(&vA0) > 2.75f) {
                vec_set_length_us(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (zap_path_rebuild_timers_us[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            scoutbot_zap_us(&v90, m, p->target_info.target, &vA0, 3, slot);
            moby_point_position_us(m, 4, &v90);
            vec_sub_ba(&vA0, &p->goal_2E0, &v90);
            vec_scale_us(&vA0, &vA0, 1.5f);
            if (vec_length_us(&vA0) > 2.75f) {
                vec_set_length_us(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (zap_path_rebuild_timers_us[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            scoutbot_zap_us(&v90, m, p->target_info.target, &vA0, 4, slot);
        }
        if (m->anim_flags & 2) {
            if (m->group != 0xFF) {
                alert_group_e81e0(m->group, 0);
            }
            moby_set_state(m, 10, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
        }
        break;
    }
    zapper_effects_update_us(m);
}
/* localdecomp:end func_L05_003BEE80 */
