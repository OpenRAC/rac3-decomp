#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/enemies_types.h"
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L11_003A1278 */
#include "vu0.h"


extern s32 hero_state_us[];
extern u8 *D_L11_0021CB80_003A1278[];
extern s16 D_L11_002A2730_003A1278[];
__asm__(".extern D_L11_001D66B0_003A1278, 16");
extern u8 D_L11_001D66B0_003A1278;
__asm__(".extern D_001DE0F8_sda, 4");
extern s32 D_001DE0F8_sda;

extern s32 flying_enemy_common_update(struct Moby *);
extern void moby_remove_us(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void timer_tick_short_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern void flying_enemy_die(struct Moby *);
extern void flying_enemy_frame_end(FlyingEnemyMoby *);
extern void moby_point_position_us(void *, s32, void *);
extern void func_L01_0032FE90_003A1278(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 walker_l11_follow_path(struct Moby *, u8 *);
extern f32 gravity_height_at(void *);
extern void offset_down_gravity_us(void *, void *, void *, f32);
extern f32 moby_relative_yaw_abs(s32, void *, s32);
extern f32 moby_relative_yaw(s32, void *, s32);
extern f32 vec_distance_us(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(void *, void *);
extern void vec_random_direction_length(void *, f32, f32);
extern void timer_tick_us(s32);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_signed_us(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void scoutbot_zap_us(void *, void *, void *, void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);

/* Update of a flying enemy. It runs its alert states (idle, patrol path, chase, attack, drift),
   matches its height to its target along gravity, puffs thruster particles and fires a zap from
   two of its joints. */
void flying_enemy_update_us(struct Moby *a0)
{
    vu0_v4 vec;
    vu0_v4 vec2;
    vu0_v4 vec3;
    vu0_v4 vec4;
    vu0_v4 mat[3];
    struct FlyingEnemyVars *v = a0->pvar;
    struct MobyClass *p;
    u8 *e;
    f32 d;
    f32 r;
    s32 i;
    s32 idx;
    s32 n;
    s32 k;
    s32 c;
    s32 out[4];

    if (flying_enemy_common_update(a0) != 0) {
        moby_remove_us(a0);
        return;
    }
    if (hero_state_us[0] == 0x31) {
        a0->collision = 0;
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a0, 1);
        return;
    }
    p = a0->pclass;
    a0->mode_flags &= 0xFFBE;
    a0->mode_flags |= p->mode_flags & 0x1000;
    a0->collision = p->collision;

    switch (a0->behavior) {
    case 0:
        if (moby_substate_entered(a0) != 0) {
            v->react_delay = rand_int_us(0, 0x1E);
        }
        if (v->target_info.valid == 1) {
            if (((s32 (*)(void *))timer_tick_short_us)(&v->react_delay) != 0) {
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 6);
                }
                moby_set_state(a0, 6, 2);
                if (v->map_path_index != -1) {
                    moby_set_state(a0, 4, -1);
                }
                break;
            }
        }
        if (v->alerted == 0) {
            break;
        }
        if (((s32 (*)(void *))timer_tick_short_us)(&v->react_delay) == 0) {
            break;
        }
        moby_set_state(a0, 3, 1);
        v->alerted = 0;
        if (v->give_up_timer < 300) {
            v->give_up_timer = rand_int_us(0x1E0, 0x258);
        }
        break;
    case 1:
        if (v->target_info.valid == 1) {
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 6);
            }
            moby_set_state(a0, 6, 2);
        } else if (v->give_up_timer == 0) {
            moby_set_state(a0, 1, 0);
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 0);
            }
        }
        break;
    case 2:
        if (v->target_info.valid != 1 && moby_substate_entered(a0) == 0) {
            moby_set_state(a0, 1, 0);
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 0);
            }
            v->give_up_timer = rand_int_us(0x244, 0x258);
        }
        break;
    case 3:
        c = enemy_knockback_update(a0, &v->reaction);
        if (v->damage.health <= 0.0f) {
            flying_enemy_die(a0);
            moby_point_position_us(a0, 1, &vec);
            func_L01_0032FE90_003A1278(&vec, 0, 9, 9, 0xC, 0xC, 0x16, 0, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38,
                              0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38, 0);
            moby_remove_us(a0);
            return;
        }
        if (c & 2) {
            if (v->target_info.valid == 1) {
                moby_set_state(a0, 6, 2);
            } else {
                moby_set_state(a0, 3, 1);
                v->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    switch (a0->state) {
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        e = D_L11_0021CB80_003A1278[v->map_path_index];
        if (walker_l11_follow_path(a0, e) != 0) {
            moby_set_state(a0, 6, -1);
        }
        vec.z = gravity_height_at(&a0->position);
        vec2.z = gravity_height_at(e + 0x10 + (v->walker.path_end_point << 4));
        if (vec.z < vec2.z) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, -v->distance);
        } else if (vec2.z < vec.z && fabs_asm(vec.z - v->walker.ground_z) > 0.1f) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, v->distance);
        }
        if (fabs_asm(vec2.z - vec.z) < 1.0f) {
            if (v->distance > 0.008333334f) {
                v->distance -= 0.0011111111f;
            }
        } else if (v->distance < 0.06666667f) {
            v->distance += 0.00083333335f;
        }
        break;
    case 6:
        if (moby_state_entered(a0) != 0) {
            walker_set_params(a0, 0.0044444446f, 0.050000004f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            if (a0->group != 0xFF) {
                alert_group_e81e0(a0->group, 1);
            }
        }
        walker_gravity_move_to(a0, &v->target_info.position);
        vec.z = gravity_height_at(&a0->position);
        vec2.z = gravity_height_at((u8 *)v->target_info.target + 0x10);
        if (vec.z < vec2.z) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, -v->distance);
        } else if (vec2.z < vec.z && fabs_asm(vec.z - v->walker.ground_z) > 0.1f) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, v->distance);
        }
        if (fabs_asm(vec2.z - vec.z) < 1.0f) {
            if (v->distance > 0.008333334f) {
                v->distance -= 0.0011111111f;
            }
        } else if (v->distance < 0.06666667f) {
            v->distance += 0.00083333335f;
        }
        vec_sub_ba(&vec3, &v->target_info.position, &a0->position);
        d = moby_relative_yaw_abs((s32)a0, &vec3, 0);
        if (vec_distance_us(&a0->position, &v->target_info.position) < 3.0f && d < (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME) &&
            fabs_asm(vec2.z - vec.z) < 2.0f) {
            moby_set_state(a0, 7, -1);
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
        }
        break;
    case 9:
        if (moby_state_entered(a0) != 0) {
            vec_random_direction_length(&vec, 0.0f, 0.5f);
            vec_add_ab(&v->goal_300, &vec, &v->position);
            v->unk_320 = rand_int_us(0x5A, 0x82);
        }
        walker_gravity_move_to(a0, &v->goal_300);
        vec_sub_ba(&vec, &a0->position, &v->goal_300);
        d = moby_relative_yaw_abs((s32)a0, &vec, 0);
        if (vec_distance_us(&a0->position, &v->goal_300) < 3.0f || ((s32 (*)(void *))timer_tick_us)(&v->unk_320) != 0) {
            moby_set_state(a0, 6, -1);
        }
        break;
    case 5:
        {
        f32 f5, g5;
        if (moby_state_entered(a0) != 0) {
            f5 = rand_angle_us();
            g5 = rand_range_us(4.0f, 8.0f);
            qzero(&v->goal_2E0);
            v->goal_2E0.x = fast_cos_us(f5) * g5;
            v->goal_2E0.y = fast_sin_us(f5) * g5;
            vec_add_ab(&v->goal_2E0, &v->goal_2E0, &v->position);
            v->unk_2D4 = rand_int_us(0x12C, 0x212);
            walker_set_params(a0, 0.0022222223f, 0.025000002f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        walker_gravity_move_to(a0, &v->goal_2E0);
        if (vec_distance_us(&a0->position, &v->goal_2E0) < 0.75f) {
            f5 = rand_angle_us();
            g5 = rand_range_us(2.0f, 6.0f);
            qzero(&v->goal_2E0);
            v->goal_2E0.x = fast_cos_us(f5) * g5;
            v->goal_2E0.y = fast_sin_us(f5) * g5;
            vec_add_ab(&v->goal_2E0, &v->goal_2E0, &v->position);
        }
        if (a0->class_byte == 0) {
            moby_set_state(a0, 6, -1);
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
        }
        }
        break;
    case 8:
        vec.z = gravity_height_at(&a0->position);
        vec2.z = gravity_height_at((u8 *)v->target_info.target + 0x10);
        if (vec2.z < vec.z && fabs_asm(vec.z - v->walker.ground_z) > 0.2f) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, 0.050000004f);
        }
        if (anim_frame_reached_us(a0, 4.0f) != 0) {
            v->goal_2E0 = v->target_info.position;
        }
        if (moby_anim_frame_number(a0) < 6.0f || a0->prev_seq != 4) {
            moby_point_position_us(a0, 3, &vec3);
            {
                f32 f = rand_range_us(0.75f, 1.2f) * v->color;
                s32 n = rand_range_signed_us(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 3, v->color, f, D_001DE0F8_sda, 0, n,
                          &D_L11_001D66B0_003A1278, 0.0f, 0);
            }
            {
                f32 f = v->color * 0.3f;
                f32 g = rand_range_us(0.3f, 0.65f) * v->color;
                s32 n = rand_range_signed_us(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 3, f, g, 0x7F7F7F7F, 0, n, &D_L11_001D66B0_003A1278, 0.0f, 0);
            }
            moby_point_position_us(a0, 4, &vec3);
            {
                f32 f = rand_range_us(0.75f, 1.2f) * v->color;
                s32 n = rand_range_signed_us(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 3, v->color, f, D_001DE0F8_sda, 0, n,
                          &D_L11_001D66B0_003A1278, 0.0f, 0);
            }
            {
                f32 f = v->color * 0.3f;
                f32 g = rand_range_us(0.3f, 0.65f) * v->color;
                s32 n = rand_range_signed_us(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 3, f, g, 0x7F7F7F7F, 0, n, &D_L11_001D66B0_003A1278, 0.0f, 0);
            }
            v->color += 0.021666666f;
        }
        if (anim_frame_reached_us(a0, 8.0f) != 0) {
            moby_play_sound_us(1, 0, a0);
            moby_point_position_us(a0, 3, &vec3);
            vec_sub_ba(&vec4, &v->goal_2E0, &vec3);
            vec_scale_us(&vec4, &vec4, 1.5f);
            if (vec_length_us(&vec4) > 2.75f) {
                vec_set_length_us(&vec4, &vec4, 2.75f);
            }
            vec_add_ab(&vec4, &vec4, &vec3);
            idx = 0;
            for (i = 0; i < 10; i++) {
                if (D_L11_002A2730_003A1278[i * 4] == 0) {
                    idx = i;
                    break;
                }
            }
            scoutbot_zap_us(&vec3, a0, v->target_info.target, &vec4, 3, idx);
            moby_point_position_us(a0, 4, &vec3);
            vec_sub_ba(&vec4, &v->goal_2E0, &vec3);
            vec_scale_us(&vec4, &vec4, 1.5f);
            if (vec_length_us(&vec4) > 2.75f) {
                vec_set_length_us(&vec4, &vec4, 2.75f);
            }
            vec_add_ab(&vec4, &vec4, &vec3);
            idx = 0;
            for (i = 0; i < 10; i++) {
                if (D_L11_002A2730_003A1278[i * 4] == 0) {
                    idx = i;
                    break;
                }
            }
            scoutbot_zap_us(&vec3, a0, v->target_info.target, &vec4, 4, idx);
        }
        if ((a0->anim_flags & 2) != 0) {
            if (a0->group != 0xFF) {
                alert_group_e81e0(a0->group, 0);
            }
            moby_set_state(a0, 9, -1);
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 10);
            }
        }
        break;
    case 7:
        vec_sub_ba(&vec, &a0->position, &v->target_info.position);
        d = moby_relative_yaw_abs((s32)a0, &vec, 0);
        if (d > DEG_TO_RAD(10.0f)) {
            vec_sub_ba(&vec2, &v->target_info.position, &a0->position);
            d = moby_relative_yaw((s32)a0, &vec2, 0);
            out[0] = 0;
            angle_approach(out, d, &v->goal_2FC, 0, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, 3.1415927f);
            qzero(&vec3);
            vec3.z = v->goal_2FC;
            mat3_from_euler_vu0_us(mat, &vec3);
            matrix_multiply_us(a0->matrix, a0->matrix, mat);
        }
        if (moby_state_entered(a0) != 0) {
            *(s32 *)&v->color = 0;
        }
        vec2.z = gravity_height_at(&a0->position);
        vec3.z = gravity_height_at((u8 *)v->target_info.target + 0x10);
        if (vec2.z < vec3.z) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, -v->distance);
        } else if (vec3.z < vec2.z && fabs_asm(vec2.z - v->walker.ground_z) > 0.1f) {
            offset_down_gravity_us(&a0->position, &a0->position, &a0->position, v->distance);
        }
        if (fabs_asm(vec3.z - vec2.z) < 1.0f) {
            if (v->distance > 0.008333334f) {
                v->distance -= 0.0011111111f;
            }
        } else if (v->distance < 0.06666667f) {
            v->distance += 0.00083333335f;
        }
        {
        moby_point_position_us(a0, 4, &vec4);
        {
            f32 f = rand_range_us(0.75f, 1.2f) * v->color;
            s32 n = rand_range_signed_us(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 3, v->color, f, D_001DE0F8_sda, 0, n,
                          &D_L11_001D66B0_003A1278, 0.0f, 0);
        }
        {
            f32 f = v->color * 0.3f;
            f32 g = rand_range_us(0.3f, 0.65f) * v->color;
            s32 n = rand_range_signed_us(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 3, f, g, 0x7F7F7F7F, 0, n, &D_L11_001D66B0_003A1278, 0.0f, 0);
        }
        moby_point_position_us(a0, 3, &vec4);
        {
            f32 f = rand_range_us(0.75f, 1.2f) * v->color;
            s32 n = rand_range_signed_us(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 3, v->color, f, D_001DE0F8_sda, 0, n,
                          &D_L11_001D66B0_003A1278, 0.0f, 0);
        }
        {
            f32 f = v->color * 0.3f;
            f32 g = rand_range_us(0.3f, 0.65f) * v->color;
            s32 n = rand_range_signed_us(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 3, f, g, 0x7F7F7F7F, 0, n, &D_L11_001D66B0_003A1278, 0.0f, 0);
        }
        }
        if (a0->state_time >= 0x51) {
            if (a0->cur_seq != 4) {
                moby_anim_blend_us(a0, 4, 0, 10);
            }
            moby_set_state(a0, 8, -1);
        }
        v->color += 0.021666666f;
        break;
    }
    flying_enemy_frame_end((FlyingEnemyMoby *)a0);
}
/* localdecomp:end func_L11_003A1278 */
