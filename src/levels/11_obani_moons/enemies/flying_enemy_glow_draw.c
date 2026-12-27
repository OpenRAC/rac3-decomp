#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/obani_moons_records.h"
#include "structs/sound.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L11_003A2CD0 */
#include "vu0.h"
__asm__(".extern D_L11_001DE098, 4");
__asm__(".extern D_L11_001DE0A8, 1");
__asm__(".extern D_L11_001DE0B8, 4");
extern f32 D_L11_001DE098;
extern u8 D_L11_001DE0A8;
extern f32 D_L11_001DE0B8;
extern void front_moby_wobble_init(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *, s32);
extern void moby_sway_update(void *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of a moby that sways like a sprung platform: sets up the sway record on the first
   frame, steps it, and records this frame's motion for moving collision. */
void swaying_platform_update(struct Moby *moby)
{
    struct VarsRecord *pvars = moby->pvar;
    u8 *angles;
    vu0_v4 pos;
    vu0_v4 rot;
    vu0_v4 d;

    if (pvars != 0) {
        angles = &moby->rotation;
        pos = moby->position;
        rot = *(vu0_v4 *)angles;
        if (moby->state == 0) {
            front_moby_wobble_init(moby, pvars->unk_70, 0, 0, &D_L11_001DE098, 0, 0, 0, &D_L11_001DE0B8, &D_L11_001DE0A8, 0);
            moby_set_state(moby, 1, -1);
        }
        moby_sway_update(moby, pvars->unk_70, 0);
        vec_sub_ba(&d, &pos, &moby->position);
        moby_record_motion(&pvars->unk_30, &d, &rot, angles);
    }
}
/* localdecomp:end func_L11_003A2CD0 */

/* localdecomp:start func_L11_003A2DB0 */
#include "vu0.h"


extern s32 hero_state[];
extern u8 *map_path_table[];
extern s16 zap_slots_obani[];
__asm__(".extern D_L11_001D66B0, 16");
extern u8 zero_vector;
__asm__(".extern D_001DE0C8_sda, 4");
extern s32 D_001DE0C8_sda;

extern s32 flying_enemy_common_update(struct Moby *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void timer_tick_short(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern void flying_enemy_die(struct Moby *);
extern void flying_enemy_frame_end(struct Moby *);
extern void moby_point_position(void *, s32, void *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 walker_l11_follow_path(struct Moby *, u8 *);
extern f32 gravity_height_at(void *);
extern void offset_down_gravity(void *, void *, void *, f32);
extern f32 moby_relative_yaw_abs(s32, void *, s32);
extern f32 moby_relative_yaw(s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_gravity_move_to(void *, void *);
extern void vec_random_direction_length(void *, f32, f32);
extern void timer_tick(s32);
extern s32 anim_frame_reached(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void scoutbot_zap(void *, void *, void *, void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);

/* Update of a flying enemy. It runs its alert states (idle, patrol path, chase, attack, drift),
   matches its height to its target along gravity, puffs thruster particles and fires a zap from
   two of its joints. */
void flying_enemy_update(struct Moby *moby)
{
    vu0_v4 vec;
    vu0_v4 vec2;
    vu0_v4 vec3;
    vu0_v4 vec4;
    vu0_v4 mat[3];
    struct FlyingEnemyVars *pvars = moby->pvar;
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

    if (flying_enemy_common_update(moby) != 0) {
        moby_remove(moby);
        return;
    }
    if (hero_state[0] == 0x31) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        return;
    }
    p = moby->pclass;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= p->mode_flags & 0x1000;
    moby->collision = p->collision;

    switch (moby->behavior) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            pvars->react_delay = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->target_info.valid == 1) {
            if (((s32 (*)(void *))timer_tick_short)(&pvars->react_delay) != 0) {
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 5);
                }
                moby_set_state(moby, 6, 2);
                if (pvars->map_path_index != -1) {
                    moby_set_state(moby, 4, -1);
                }
                break;
            }
        }
        if (pvars->alerted == 0) {
            break;
        }
        if (((s32 (*)(void *))timer_tick_short)(&pvars->react_delay) == 0) {
            break;
        }
        moby_set_state(moby, 3, 1);
        pvars->alerted = 0;
        if (pvars->give_up_timer < 250) {
            pvars->give_up_timer = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 5);
            }
            moby_set_state(moby, 6, 2);
        } else if (pvars->give_up_timer == 0) {
            moby_set_state(moby, 1, 0);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
        }
        break;
    case 2:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 1, 0);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        c = enemy_knockback_update(moby, &pvars->reaction);
        if (pvars->damage.health <= 0.0f) {
            flying_enemy_die(moby);
            moby_point_position(moby, 1, &vec);
            explosion_spawn(&vec, 0, 9, 9, 0xC, 0xC, 0x16, 0, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38,
                              0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38, 0);
            moby_remove(moby);
            return;
        }
        if (c & 2) {
            if (pvars->target_info.valid == 1) {
                moby_set_state(moby, 6, 2);
            } else {
                moby_set_state(moby, 3, 1);
                pvars->give_up_timer = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    switch (moby->state) {
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        e = map_path_table[pvars->map_path_index];
        if (walker_l11_follow_path(moby, e) != 0) {
            moby_set_state(moby, 6, -1);
        }
        vec.z = gravity_height_at(&moby->position);
        vec2.z = gravity_height_at(e + 0x10 + (pvars->walker.path_end_point << 4));
        if (vec.z < vec2.z) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, -pvars->distance);
        } else if (vec2.z < vec.z && fabs_asm(vec.z - pvars->walker.ground_z) > 0.1f) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, pvars->distance);
        }
        if (fabs_asm(vec2.z - vec.z) < 1.0f) {
            if (pvars->distance > 0.010000001f) {
                pvars->distance -= 0.0016000001f;
            }
        } else if (pvars->distance < 0.080000006f) {
            pvars->distance += 0.0012f;
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0064000003f, 0.060000002f, 0.010053097f, 0.25132743f);
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 1);
            }
        }
        walker_gravity_move_to(moby, &pvars->target_info.position);
        vec.z = gravity_height_at(&moby->position);
        vec2.z = gravity_height_at((u8 *)pvars->target_info.target + 0x10);
        if (vec.z < vec2.z) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, -pvars->distance);
        } else if (vec2.z < vec.z && fabs_asm(vec.z - pvars->walker.ground_z) > 0.1f) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, pvars->distance);
        }
        if (fabs_asm(vec2.z - vec.z) < 1.0f) {
            if (pvars->distance > 0.010000001f) {
                pvars->distance -= 0.0016000001f;
            }
        } else if (pvars->distance < 0.080000006f) {
            pvars->distance += 0.0012f;
        }
        vec_sub_ba(&vec3, &pvars->target_info.position, &moby->position);
        d = moby_relative_yaw_abs((s32)moby, &vec3, 0);
        if (vec_distance(&moby->position, &pvars->target_info.position) < 3.0f && d < 0.2617994f &&
            fabs_asm(vec2.z - vec.z) < 2.0f) {
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            vec_random_direction_length(&vec, 0.0f, 0.5f);
            vec_add_ab(&pvars->goal_300, &vec, &pvars->position);
            pvars->unk_320 = rand_int(0x5A, 0x82);
        }
        walker_gravity_move_to(moby, &pvars->goal_300);
        vec_sub_ba(&vec, &moby->position, &pvars->goal_300);
        d = moby_relative_yaw_abs((s32)moby, &vec, 0);
        if (vec_distance(&moby->position, &pvars->goal_300) < 3.0f || ((s32 (*)(void *))timer_tick)(&pvars->unk_320) != 0) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 5:
        {
        f32 f5, g5;
        if (moby_state_entered(moby) != 0) {
            f5 = rand_angle();
            g5 = rand_range(4.0f, 8.0f);
            qzero(&pvars->goal_2E0);
            pvars->goal_2E0.x = fast_cos(f5) * g5;
            pvars->goal_2E0.y = fast_sin(f5) * g5;
            vec_add_ab(&pvars->goal_2E0, &pvars->goal_2E0, &pvars->position);
            pvars->unk_2D4 = rand_int(0x12C, 0x212);
            walker_set_params(moby, 0.0032000002f, 0.030000001f, 0.010053097f, 0.25132743f);
        }
        walker_gravity_move_to(moby, &pvars->goal_2E0);
        if (vec_distance(&moby->position, &pvars->goal_2E0) < 0.75f) {
            f5 = rand_angle();
            g5 = rand_range(2.0f, 6.0f);
            qzero(&pvars->goal_2E0);
            pvars->goal_2E0.x = fast_cos(f5) * g5;
            pvars->goal_2E0.y = fast_sin(f5) * g5;
            vec_add_ab(&pvars->goal_2E0, &pvars->goal_2E0, &pvars->position);
        }
        if (moby->class_byte == 0) {
            moby_set_state(moby, 6, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        }
        break;
    case 8:
        vec.z = gravity_height_at(&moby->position);
        vec2.z = gravity_height_at((u8 *)pvars->target_info.target + 0x10);
        if (vec2.z < vec.z && fabs_asm(vec.z - pvars->walker.ground_z) > 0.2f) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, 0.060000002f);
        }
        if (anim_frame_reached(moby, 4.0f) != 0) {
            pvars->goal_2E0 = pvars->target_info.position;
        }
        if (moby_anim_frame_number(moby) < 6.0f || moby->prev_seq != 4) {
            moby_point_position(moby, 3, &vec3);
            {
                f32 f = rand_range(0.75f, 1.2f) * pvars->color;
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, pvars->color, f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
            }
            {
                f32 f = pvars->color * 0.3f;
                f32 g = rand_range(0.3f, 0.65f) * pvars->color;
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
            }
            moby_point_position(moby, 4, &vec3);
            {
                f32 f = rand_range(0.75f, 1.2f) * pvars->color;
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, pvars->color, f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
            }
            {
                f32 f = pvars->color * 0.3f;
                f32 g = rand_range(0.3f, 0.65f) * pvars->color;
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
            }
            pvars->color += 0.026f;
        }
        if (anim_frame_reached(moby, 8.0f) != 0) {
            moby_play_sound(1, 0, moby);
            moby_point_position(moby, 3, &vec3);
            vec_sub_ba(&vec4, &pvars->goal_2E0, &vec3);
            vec_scale(&vec4, &vec4, 1.5f);
            if (vec_length(&vec4) > 2.75f) {
                vec_set_length(&vec4, &vec4, 2.75f);
            }
            vec_add_ab(&vec4, &vec4, &vec3);
            idx = 0;
            for (i = 0; i < 10; i++) {
                if (zap_slots_obani[i * 4] == 0) {
                    idx = i;
                    break;
                }
            }
            scoutbot_zap(&vec3, moby, pvars->target_info.target, &vec4, 3, idx);
            moby_point_position(moby, 4, &vec3);
            vec_sub_ba(&vec4, &pvars->goal_2E0, &vec3);
            vec_scale(&vec4, &vec4, 1.5f);
            if (vec_length(&vec4) > 2.75f) {
                vec_set_length(&vec4, &vec4, 2.75f);
            }
            vec_add_ab(&vec4, &vec4, &vec3);
            idx = 0;
            for (i = 0; i < 10; i++) {
                if (zap_slots_obani[i * 4] == 0) {
                    idx = i;
                    break;
                }
            }
            scoutbot_zap(&vec3, moby, pvars->target_info.target, &vec4, 4, idx);
        }
        if ((moby->anim_flags & 2) != 0) {
            if (moby->group != 0xFF) {
                alert_group_e81e0(moby->group, 0);
            }
            moby_set_state(moby, 9, -1);
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 7:
        vec_sub_ba(&vec, &moby->position, &pvars->target_info.position);
        d = moby_relative_yaw_abs((s32)moby, &vec, 0);
        if (d > 0.17453292f) {
            vec_sub_ba(&vec2, &pvars->target_info.position, &moby->position);
            d = moby_relative_yaw((s32)moby, &vec2, 0);
            out[0] = 0;
            angle_approach(out, d, &pvars->goal_2FC, 0, 0.010053097f, 0.010053097f, 3.1415927f);
            qzero(&vec3);
            vec3.z = pvars->goal_2FC;
            mat3_from_euler_vu0(mat, &vec3);
            matrix_multiply(moby->matrix, moby->matrix, mat);
        }
        if (moby_state_entered(moby) != 0) {
            *(s32 *)&pvars->color = 0;
        }
        vec2.z = gravity_height_at(&moby->position);
        vec3.z = gravity_height_at((u8 *)pvars->target_info.target + 0x10);
        if (vec2.z < vec3.z) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, -pvars->distance);
        } else if (vec3.z < vec2.z && fabs_asm(vec2.z - pvars->walker.ground_z) > 0.1f) {
            offset_down_gravity(&moby->position, &moby->position, &moby->position, pvars->distance);
        }
        if (fabs_asm(vec3.z - vec2.z) < 1.0f) {
            if (pvars->distance > 0.010000001f) {
                pvars->distance -= 0.0016000001f;
            }
        } else if (pvars->distance < 0.080000006f) {
            pvars->distance += 0.0012f;
        }
        {
        moby_point_position(moby, 4, &vec4);
        {
            f32 f = rand_range(0.75f, 1.2f) * pvars->color;
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, pvars->color, f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
        }
        {
            f32 f = pvars->color * 0.3f;
            f32 g = rand_range(0.3f, 0.65f) * pvars->color;
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
        }
        moby_point_position(moby, 3, &vec4);
        {
            f32 f = rand_range(0.75f, 1.2f) * pvars->color;
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, pvars->color, f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
        }
        {
            f32 f = pvars->color * 0.3f;
            f32 g = rand_range(0.3f, 0.65f) * pvars->color;
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
        }
        }
        if (moby->state_time >= 0x44) {
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 8, -1);
        }
        pvars->color += 0.026f;
        break;
    }
    flying_enemy_frame_end((FlyingEnemyMoby *)moby);
}
/* localdecomp:end func_L11_003A2DB0 */

/* localdecomp:start func_L11_003A40B8 */
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draw callback of the flying enemy: pulses its light color, with a pair of colors chosen by
   alert state and attack, and draws a glow billboard on joint 0. */
void flying_enemy_glow_draw(struct Moby *moby)
{
    struct FlyingEnemyGlowVars *pvars = moby->pvar;
    u8 buf[0x10];
    u8 state;

    if (moby->behavior == 0) {
        pvars->color = colour_pulse_step(pvars->phase, 0x40108010, 0x40042004, 0.16755162f);
    } else if (moby->behavior == 2) {
        state = moby->state;
        if (state == 6 || state == 8 || state == 7) {
            pvars->color = colour_pulse_step(pvars->phase, 0x40101080, 0x40040420, 0.16755162f);
        } else {
            pvars->color = colour_pulse_step(pvars->phase, 0x40108080, 0x40084040, 0.16755162f);
        }
    } else {
        pvars->color = colour_pulse_step(pvars->phase, 0x40108080, 0x40084040, 0.16755162f);
    }
    moby->glow_color = colour_lerp(pvars->color, moby->glow_color, 0.90400004f);
    moby_point_position(moby, 0, buf);
    fx_billboard(buf, 0xB, moby->glow_color, 1, 0.25f, 0.08f, 0.0f);
}
/* localdecomp:end func_L11_003A40B8 */

/* localdecomp:start func_L11_003A41E0 */
extern u8 sound_slots_base[];
extern s32 flying_enemy_init(struct Moby *);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* The flying enemy's per-frame housekeeping: runs setup on the first frame, keeps its looping
   sound playing, takes hits and infection, and registers it as an enemy looking for a target.
   Returns 1 when it has died and should be removed. */
s32 flying_enemy_common_update(struct Moby *moby)
{
    struct FlyingEnemyVars *pvars = moby->pvar;
    s32 idx;
    struct SoundSlot *e;

    if (moby->state == 0 && flying_enemy_init(moby) != 0) {
        return 1;
    }
    if (pvars->damage.life_state == 2) {
        goto die;
    }
    if (0.0f < pvars->damage.health) {
        idx = pvars->sound_slot;
        if (idx == -1) {
            goto spawn;
        }
        e = sound_slots_base + (idx << 7);
        if (e->owner != moby || e->state == 0) {
spawn:
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
    }
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        tyhrranoid_saucer_alert_group(moby);
    }
    enemy_infection_update(moby, &pvars->damage, 0);
    if (pvars->damage.swallowed != 0) {
die:
        flying_enemy_die(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        enemy_roster_add(moby, 5);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby->behavior == 0) {
            enemy_find_target(moby, pvars->zone_2C0, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2C4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone_2C8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->scale_2CC, 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003A41E0 */

/* localdecomp:start func_L11_003A4410 */
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);

/* Sets up the flying enemy's pvars (walker limits, 1 health) and starts it in state 1. Always
   returns 0. */
s32 flying_enemy_init(struct Moby *moby)
{
    struct FlyingEnemyVars *pvars;
    vu0_v4 m[4];

    moby->glow_color = 0x7F7F1010;
    pvars = moby->pvar;
    pvars->position = moby->position;
    gravity_direction(&moby->position, m, 0);
    matrix_align_to_down(moby->matrix, &m[0], &m[1]);
    pvars->reaction.state = 0xA;
    pvars->reaction.behavior = 3;
    pvars->reaction.finish_frame = 0xFF;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    moby->mode_flags |= 0x100;
    pvars->walker.gravity = 0.0f;
    pvars->walker.flags |= 1;
    pvars->walker.radius = 0.45f;
    pvars->walker.clearance = 0.5f;
    pvars->walker.step_up = 0.5f;
    pvars->walker.step_down = 60.0f;
    pvars->walker.max_slope = 1.3089969f;
    pvars->walker.turn_limit = 0.34906584f;
    walker_set_params(moby, 0.0064000003f, 0.060000002f, 0.010053097f, 0.25132743f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.max_health = 1;
        pvars->damage.health = 1.0f;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.aim_height = 0.75f;
    moby_set_state(moby, 1, 0);
    if (moby->cur_seq != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A4410 */

/* localdecomp:start func_L11_003A45D0 */
__asm__(".extern D_L11_001D66B0, 16");
extern void sound_stop(s32);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Death of the flying enemy: stops its looping sound, plays the death sound, throws debris and
   records the kill. */
void flying_enemy_die(struct Moby *moby)
{
    struct FlyingEnemyVars *pvars = moby->pvar;
    s32 sound_slot = pvars->sound_slot;
    struct SoundSlot *e;

    if (sound_slot != -1) {
        e = sound_slots_base + (sound_slot << 7);
        if (e->owner == moby && e->state != 0) {
            sound_stop(sound_slot);
        }
    }
    pvars->sound_slot = -1;
    moby_play_sound(5, 0, moby);
    crate_debris_spawn(moby, 0x7FFF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L11_003A45D0 */

/* localdecomp:start func_L11_003A46C8 */
extern u8 game_cameras[];
extern void flying_enemy_glow_draw(struct Moby *);
extern void draw_callback2_add(void (*)(u8 *), void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* End of the flying enemy's frame: ticks its timers and frame counter, queues the glow draw,
   scales a joint, and probes the ground when it is within 32 units of the point at
   `game_cameras`. */
void flying_enemy_frame_end(struct Moby *moby) {
    s32 pvars;
    u16 frames;

    pvars = (s32)moby->pvar;
    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    frames = moby->state_time;
    if (frames <= 0xFFFEU) {
        moby->state_time = (u16) (frames + 1);
    }
    draw_callback2_add(flying_enemy_glow_draw, moby);
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x240, 2, 1, 2.5f);
    if (moby->in_view != 0 && vec_distance_squared(game_cameras, &moby->position) < 1024.0f) {
        moby_ground_probe(moby);
        moby->shadow_range = 30;
    }
}
/* localdecomp:end func_L11_003A46C8 */
