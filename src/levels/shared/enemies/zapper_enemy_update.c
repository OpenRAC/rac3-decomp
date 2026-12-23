#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/zapper_enemy_update.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C0EA8 */
extern s32 zapper_common_update(u8 *);
extern void moby_remove(void *);
extern void zapper_respawn(u8 *);
extern void zapper_effects_update(u8 *);
extern void zapper_die(u8 *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);
extern s32 timer_tick_short(void *);
extern void moby_group_alert_class(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern void alert_group_e81e0(s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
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
extern void moby_play_sound(s32, s32, void *);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern void scoutbot_zap(void *, void *, void *, void *, s32, s32);

extern s32 level_current;
__asm__(".extern D_001D545C, 4");
/* `level_current_003C0EA8` (with `.extern ..., 16`) is a per-function alias: retail reads 0x1D545C
 * with lui twice and through $gp once in this function, so one name cannot serve all three. */
extern s32 level_current_003C0EA8;
__asm__(".extern D_001D545C_003C0EA8, 16");
extern s32 zapper_explosion_color;
__asm__(".extern D_L05_001DEB00, 4");
extern s32 zapper_sparkle_color;
__asm__(".extern D_L05_001DEB04, 4");
extern s32 map_path_table[];
extern u8 zero_vector_phoenix_attack;
extern s16 zap_path_rebuild_timers[][4];

/* Picks a new wander target at a random angle, min_distance to max_distance from the home point
   at pvars+0x310. */
static __inline__ void target_003C0EA8(u8 *pvars, f32 min_distance, f32 max_distance) {
    f32 angle = rand_angle();
    f32 distance = rand_range(min_distance, max_distance);

    qzero(pvars + 0x2E0);
    *(f32 *)(pvars + 0x2E0) = fast_cos(angle) * distance;
    *(f32 *)(pvars + 0x2E4) = fast_sin(angle) * distance;
    vec_add_ab(pvars + 0x2E0, pvars + 0x2E0, pvars + 0x310);
}

/* Switches the enemy to its flying movement settings. */
static __inline__ void fly_003C0EA8(u8 *moby, u8 *pvars) {
    *(s32 *)(pvars + 0xA8) |= 4;
    *(f32 *)(pvars + 0x78) = 0.7f;
    *(f32 *)(pvars + 0x7C) = 0.7f;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(f32 *)(pvars + 0x80) = 12.566371f;
    *(s32 *)(pvars + 0xA8) |= 1;
}

/* Update for an enemy that shoots zaps from two joints. It wanders around its home point, moves
   in on its target on foot or flying, charges up and fires, and can first follow a path. */
void zapper_enemy_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 turn_mtx[3];
    f32 turn_rate;
    s32 r;
    f32 gap;
    f32 range;

    if (zapper_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }

    /* First the behavior mode at +0x95 decides which state to enter. */
    switch (moby[0x95]) {
    case 0:
        if (moby_substate_entered(moby) != 0 && *(s16 *)(pvars + 0x2D6) == 0) {
            *(s16 *)(pvars + 0x2D6) = (rand_int(0, 30) * 5 + 2) / 6;
        }
        if (*(s16 *)(pvars + 0x234) == 1 && timer_tick_short(pvars + 0x2D6) != 0) {
            moby_group_alert_class(moby);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 5);
            }
            moby_set_state(moby, 7, 2);
            if (*(s32 *)(pvars + 0x2F0) != -1) {
                moby_set_state(moby, 5, -1);
            }
        } else if (*(s32 *)(pvars + 0x2D8) != 0 && *(s16 *)(pvars + 0x2D6) == 0) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                moby_group_alert_class(moby);
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 5);
                }
                moby_set_state(moby, 7, 2);
                if (*(s32 *)(pvars + 0x2F0) != -1) {
                    moby_set_state(moby, 5, -1);
                }
            } else {
                moby_set_state(moby, 2, 1);
            }
            *(s32 *)(pvars + 0x2D8) = 0;
            if (*(s32 *)(pvars + 0x2D0) < 250) {
                *(s32 *)(pvars + 0x2D0) = (rand_int(480, 600) * 5 + 2) / 6;
            }
        }
        if (*(s32 *)(pvars + 0x2D8) != 0 && *(s16 *)(pvars + 0x234) != 1) {
            timer_tick_short(pvars + 0x2D6);
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 5);
            }
            moby_set_state(moby, 7, 2);
        } else if (*(s32 *)(pvars + 0x2D0) == 0) {
            moby_set_state(moby, 2, 0);
        }
        break;
    case 2:
        if (*(s16 *)(pvars + 0x234) == 1 || moby_substate_entered(moby) != 0) {
            break;
        }
        goto wake;
    case 3:
        r = enemy_knockback_update(moby, pvars + 0x160);
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            if (moby[0x21] != 0xFF) {
                alert_group_e81e0(moby[0x21], 0);
            }
            zapper_die(moby);
            moby_point_position(moby, 1, &v90);
            explosion_spawn(&v90, 0, 9, 9, 12, 12, 22, 0, 0.23f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0,
                              0x10000, 0, zapper_explosion_color, zapper_explosion_color, zapper_explosion_color, zapper_explosion_color,
                              zapper_explosion_color,
                              zapper_explosion_color, zapper_explosion_color, zapper_explosion_color, zapper_explosion_color, 0);
            if (*(s32 *)(pvars + 0x324) == 0) {
                moby_remove(moby);
            } else {
                zapper_respawn(moby);
            }
            return;
        }
        if (r & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                moby_set_state(moby, 7, 2);
            } else {
            wake:
                moby_set_state(moby, 4, 1);
                *(s32 *)(pvars + 0x2D0) = (rand_int(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }

    /* Then the current state runs. */
    switch (moby[0x20]) {
    case 2:
        if (moby[0x60] & 2) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            target_003C0EA8(pvars, 4.0f, 8.0f);
            *(s16 *)(pvars + 0x2D4) = rand_int(300, 530);
            if (*(s32 *)(pvars + 0x2F4) != 0) {
                fly_003C0EA8(moby, pvars);
            }
            walker_set_params(moby, 0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f);
        }
        if (*(s32 *)(pvars + 0x2F4) != 0) {
            vec_set_length(&vA0, moby + 0xC0, 3.0f);
            vec_add_ba(&v90, moby + 0x10, &vA0);
            walker_frame_move_to(moby, &v90);
            if (angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(pvars + 0x2E0) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(pvars + 0x2E4) - *(f32 *)(moby + 0x14))) > 0.17453292f) {
                f32 turn = 0.09075713f;

                vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xE0, turn);
                vec_rotate_axis(moby + 0xD0, moby + 0xD0, moby + 0xE0, turn);
                *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0xC0), *(f32 *)(moby + 0xC4));
            }
        } else {
            f32 *rz;
            f32 ang;

            walker_step(moby, pvars + 0x2E0, *(f32 *)(moby + 0xF8));
            rz = (f32 *)(moby + 0xF8);
            ang = fast_atan2(*(f32 *)(pvars + 0x2E0) - *(f32 *)(moby + 0x10),
                                *(f32 *)(pvars + 0x2E4) - *(f32 *)(moby + 0x14));
            angle_approach(rz, pvars + 0x2FC, ang, 0.0018151426f, 0.0018151426f, 0.020943953f, 0);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x2E0) < 0.75f) {
            target_003C0EA8(pvars, 2.0f, 6.0f);
        }
        if (timer_tick_short(pvars + 0x2D4) != 0) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, 8);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 5:
        if (*(s32 *)(pvars + 0x2F4) != 0) {
            if (walker_l04_follow_path(moby, map_path_table[*(s32 *)(pvars + 0x2F0)]) != 0 ||
                vec_distance_xy(moby + 0x10, pvars + 0x220) < 5.0f) {
                moby_set_state(moby, 7, -1);
            }
            break;
        }
        *(s32 *)(pvars + 0xA8) |= 0x400;
        if (walker_follow_path(moby, map_path_table[*(s32 *)(pvars + 0x2F0)]) == 0) {
            if (level_current_003C0EA8 != 6) {
                break;
            }
            if (!(vec_distance_xy(moby + 0x10, pvars + 0x220) < 5.0f)) {
                break;
            }
        }
        *(vu0_q *)(pvars + 0x310) = *(vu0_q *)(moby + 0x10);
        *(s32 *)(pvars + 0xA8) &= ~0x400;
        moby_set_state(moby, 7, -1);
        if (level_current_003C0EA8 == 6) {
            fly_003C0EA8(moby, pvars);
        }
        if (*(s32 *)(pvars + 0x2C0) != -1) {
            if (level_current != 6) {
                *(s32 *)(pvars + 0x2F4) = 1;
            }
            fly_003C0EA8(moby, pvars);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            target_003C0EA8(pvars, 4.0f, 8.0f);
            *(s16 *)(pvars + 0x2D4) = rand_int(300, 530);
            if (*(s32 *)(pvars + 0x2F4) != 0) {
                fly_003C0EA8(moby, pvars);
            }
            walker_set_params(moby, 0.0032000002f, 0.050000004f, 0.010053097f, 0.25132743f);
        }
        if (*(s32 *)(pvars + 0x2F4) != 0) {
            vec_set_length(&vA0, moby + 0xC0, 3.0f);
            vec_add_ba(&v90, moby + 0x10, &vA0);
            walker_frame_move_to(moby, &v90);
            if (angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(pvars + 0x2E0) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(pvars + 0x2E4) - *(f32 *)(moby + 0x14))) > 0.17453292f) {
                f32 turn = 0.09075713f;

                vec_rotate_axis(moby + 0xC0, moby + 0xC0, moby + 0xE0, turn);
                vec_rotate_axis(moby + 0xD0, moby + 0xD0, moby + 0xE0, turn);
                *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0xC0), *(f32 *)(moby + 0xC4));
            }
        } else {
            f32 *rz;
            f32 ang;

            walker_step(moby, pvars + 0x2E0, *(f32 *)(moby + 0xF8));
            rz = (f32 *)(moby + 0xF8);
            ang = fast_atan2(*(f32 *)(pvars + 0x2E0) - *(f32 *)(moby + 0x10),
                                *(f32 *)(pvars + 0x2E4) - *(f32 *)(moby + 0x14));
            angle_approach(rz, pvars + 0x2FC, ang, 0.0018151426f, 0.0018151426f, 0.020943953f, 0);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x2E0) < 0.75f) {
            target_003C0EA8(pvars, 2.0f, 6.0f);
        }
        if (moby[0xBC] == 0) {
            moby_set_state(moby, 7, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0064000003f, 0.10000001f, 0.010053097f, 0.25132743f);
            if (moby[0xBC] == 0) {
                if (moby[0x21] != 0xFF) {
                    alert_group_e81e0(moby[0x21], 1);
                }
            } else {
                moby_set_state(moby, 6, -1);
                if (moby[0x43] != 0) {
                    moby_anim_blend(moby, 0, 0, 8);
                }
            }
        }
        if (*(s32 *)(pvars + 0x2F4) != 0) {
            walker_frame_move_to(moby, pvars + 0x220);
            vec_sub_ba(&v90, moby + 0x10, pvars + 0x220);
            gap = vec_distance_xy(moby + 0x10, pvars + 0x220);
            range = 1.8f;
        } else {
            walker_step_facing_point(moby, pvars + 0x220);
            if (!(vec_distance_xy(moby + 0x10, pvars + 0x220) < 1.8f)) {
                break;
            }
            gap = angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            range = 0.2617994f;
        }
        if (gap < range) {
            moby_set_state(moby, 8, -1);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            vec_random_direction_length(&v90, 0.0f, 0.5f);
            vec_add_ab(pvars + 0x300, &v90, pvars + 0x310);
        }
        if (*(s32 *)(pvars + 0x2F4) != 0) {
            walker_frame_move_to(moby, pvars + 0x300);
            vec_sub_ba(&v90, moby + 0x10, pvars + 0x300);
        } else {
            walker_step_facing_point(moby, pvars + 0x300);
        }
        if (vec_distance_xy(moby + 0x10, pvars + 0x300) < 0.5f) {
            moby_set_state(moby, 7, -1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            *(f32 *)(pvars + 0x2F8) = 0.0f;
        }
        walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                           *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        if (*(s32 *)(pvars + 0x2F4) != 0 &&
            angle_between(*(f32 *)(moby + 0xF8),
                          fast_atan2(*(f32 *)(pvars + 0x2E0) - *(f32 *)(moby + 0x10),
                                        *(f32 *)(pvars + 0x2E4) - *(f32 *)(moby + 0x14))) > 0.17453292f) {
            vec_sub_ba(&v90, pvars + 0x220, moby + 0x10);
            gap = moby_relative_yaw(moby, &v90, 0);
            turn_rate = 0.0f;
            angle_approach(&turn_rate, pvars + 0x2FC, gap, 0.010053097f, 0.010053097f, 3.1415927f, 0);
            qzero(&vA0);
            vA0.z = *(f32 *)(pvars + 0x2FC);
            mat3_from_euler_vu0(turn_mtx, &vA0);
            matrix_multiply(moby + 0xC0, moby + 0xC0, turn_mtx);
        }
        if (moby_state_entered(moby) != 0) {
            *(f32 *)(pvars + 0x2F8) = 0.0f;
            *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0xC0), *(f32 *)(moby + 0xC4));
            moby_play_sound(6, 0, moby);
        }
        {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position(moby, 3, &v90);
                c = rand_range(s0, s1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, *(f32 *)(pvars + 0x2F8), c, zapper_sparkle_color, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
                a = *(f32 *)(pvars + 0x2F8) * t0;
                b = rand_range(t0, t1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position(moby, 4, &v90);
                c = rand_range(s0, s1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, *(f32 *)(pvars + 0x2F8), c, zapper_sparkle_color, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
                a = *(f32 *)(pvars + 0x2F8) * t0;
                b = rand_range(t0, t1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
            }
        }
        if (*(u16 *)(moby + 0x96) >= 0x22) {
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 9, -1);
        }
        *(f32 *)(pvars + 0x2F8) += 0.026f;
        break;
    /* Charge up and fire one zap from each of joints 3 and 4. */
    case 9:
        if (anim_frame_reached(moby, 4.0f) != 0) {
            *(vu0_q *)(pvars + 0x2E0) = *(vu0_q *)(pvars + 0x220);
        }
        if (moby_anim_frame_number(moby) < 6.0f || moby[0x42] != 4) {
            f32 s0 = 0.75f, s1 = 1.2f, n0 = 1.0f, n1 = 4.0f, z = 0.0f, t0 = 0.3f, t1 = 0.65f;

            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position(moby, 3, &v90);
                c = rand_range(s0, s1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, *(f32 *)(pvars + 0x2F8), c, zapper_sparkle_color, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
                a = *(f32 *)(pvars + 0x2F8) * t0;
                b = rand_range(t0, t1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
            }
            {
                f32 a;
                f32 b;
                f32 c;

                moby_point_position(moby, 4, &v90);
                c = rand_range(s0, s1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, *(f32 *)(pvars + 0x2F8), c, zapper_sparkle_color, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
                a = *(f32 *)(pvars + 0x2F8) * t0;
                b = rand_range(t0, t1) * *(f32 *)(pvars + 0x2F8);
                particle_spawn_sparkle(&v90, 2, a, b, 0x7F7F7F7F, 0, (s32)rand_range_signed(n0, n1), &zero_vector_phoenix_attack, z, 0);
            }
            *(f32 *)(pvars + 0x2F8) += 0.026f;
        }
        if (anim_frame_reached(moby, 8.0f) != 0) {
            s32 i;
            s32 slot;

            moby_play_sound(1, 0, moby);
            moby_point_position(moby, 3, &v90);
            vec_sub_ba(&vA0, pvars + 0x2E0, &v90);
            vec_scale(&vA0, &vA0, 1.5f);
            if (vec_length(&vA0) > 2.75f) {
                vec_set_length(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (zap_path_rebuild_timers[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            scoutbot_zap(&v90, moby, *(void **)(pvars + 0x230), &vA0, 3, slot);
            moby_point_position(moby, 4, &v90);
            vec_sub_ba(&vA0, pvars + 0x2E0, &v90);
            vec_scale(&vA0, &vA0, 1.5f);
            if (vec_length(&vA0) > 2.75f) {
                vec_set_length(&vA0, &vA0, 2.75f);
            }
            vec_add_ab(&vA0, &vA0, &v90);
            slot = 0;
            for (i = 0; i < 10; i++) {
                if (zap_path_rebuild_timers[i][0] == 0) {
                    slot = i;
                    break;
                }
            }
            scoutbot_zap(&v90, moby, *(void **)(pvars + 0x230), &vA0, 4, slot);
        }
        if (moby[0x60] & 2) {
            if (moby[0x21] != 0xFF) {
                alert_group_e81e0(moby[0x21], 0);
            }
            moby_set_state(moby, 10, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    }
    zapper_effects_update(moby);
}
/* localdecomp:end func_L05_003C0EA8 */
