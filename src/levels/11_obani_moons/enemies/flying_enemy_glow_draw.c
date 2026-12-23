#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

typedef struct {
    char pad0[0x10];
    char pos[0x31 - 0x10];
    u8 unk31;
    char pad32[0x68 - 0x32];
    s32 vars;
    char pad6C[0x6F - 0x6C];
    u8 state;
    char pad70[0x96 - 0x70];
    u16 timer;
} FlyingEnemyMoby;

/* localdecomp:start func_L11_003A2CD0 */
#include "vu0.h"
typedef int q_3A2CD0 __attribute__((mode(TI)));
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
void swaying_platform_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *angles;
    vu0_v4 pos;
    vu0_v4 rot;
    vu0_v4 d;

    if (pvars != 0) {
        angles = moby + 0xF0;
        pos = *(vu0_v4 *)(moby + 0x10);
        rot = *(vu0_v4 *)angles;
        if (moby[0x20] == 0) {
            front_moby_wobble_init(moby, pvars + 0x70, 0, 0, &D_L11_001DE098, 0, 0, 0, &D_L11_001DE0B8, &D_L11_001DE0A8, 0);
            moby_set_state(moby, 1, -1);
        }
        moby_sway_update(moby, pvars + 0x70, 0);
        vec_sub_ba(&d, &pos, moby + 0x10);
        moby_record_motion(pvars + 0x30, &d, &rot, angles);
    }
}
/* localdecomp:end func_L11_003A2CD0 */

/* localdecomp:start func_L11_003A2DB0 */
#include "vu0.h"

typedef int q_3A2DB0 __attribute__((mode(TI)));

extern s32 hero_state[];
extern u8 *map_path_table[];
extern s16 zap_slots_obani[];
__asm__(".extern D_L11_001D66B0, 16");
extern u8 zero_vector;
__asm__(".extern D_001DE0C8_sda, 4");
extern s32 D_001DE0C8_sda;

extern s32 flying_enemy_common_update(u8 *);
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
extern void moby_set_state(void *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern void flying_enemy_die(u8 *);
extern void flying_enemy_frame_end(FlyingEnemyMoby *);
extern void moby_point_position(void *, s32, void *);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern s32 walker_l11_follow_path(u8 *, u8 *);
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
void flying_enemy_update(u8 *moby)
{
    vu0_v4 vec;
    vu0_v4 vec2;
    vu0_v4 vec3;
    vu0_v4 vec4;
    vu0_v4 mat[3];
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *p;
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
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        return;
    }
    p = *(u8 **)(moby + 0x24);
    *(u16 *)(moby + 0x34) &= 0xFFBE;
    *(u16 *)(moby + 0x34) |= *(u16 *)(p + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(p + 0x10);

    switch (moby[0x95]) {
    case 0:
        if (moby_substate_entered(moby) != 0) {
            *(u16 *)(pvars + 0x2D6) = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (((s32 (*)(void *))timer_tick_short)(pvars + 0x2D6) != 0) {
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 5);
                }
                moby_set_state(moby, 6, 2);
                if (*(s32 *)(pvars + 0x2F0) != -1) {
                    moby_set_state(moby, 4, -1);
                }
                break;
            }
        }
        if (*(s32 *)(pvars + 0x2D8) == 0) {
            break;
        }
        if (((s32 (*)(void *))timer_tick_short)(pvars + 0x2D6) == 0) {
            break;
        }
        moby_set_state(moby, 3, 1);
        *(s32 *)(pvars + 0x2D8) = 0;
        if (*(s32 *)(pvars + 0x2D0) < 250) {
            *(s32 *)(pvars + 0x2D0) = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 5);
            }
            moby_set_state(moby, 6, 2);
        } else if (*(s32 *)(pvars + 0x2D0) == 0) {
            moby_set_state(moby, 1, 0);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
        }
        break;
    case 2:
        if (*(s16 *)(pvars + 0x234) != 1 && moby_substate_entered(moby) == 0) {
            moby_set_state(moby, 1, 0);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            *(s32 *)(pvars + 0x2D0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        c = enemy_knockback_update(moby, pvars + 0x160);
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            flying_enemy_die(moby);
            moby_point_position(moby, 1, &vec);
            explosion_spawn(&vec, 0, 9, 9, 0xC, 0xC, 0x16, 0, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38,
                              0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38, 0xF78E38, 0);
            moby_remove(moby);
            return;
        }
        if (c & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                moby_set_state(moby, 6, 2);
            } else {
                moby_set_state(moby, 3, 1);
                *(s32 *)(pvars + 0x2D0) = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    switch (moby[0x20]) {
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        e = map_path_table[*(s32 *)(pvars + 0x2F0)];
        if (walker_l11_follow_path(moby, e) != 0) {
            moby_set_state(moby, 6, -1);
        }
        vec.z = gravity_height_at(moby + 0x10);
        vec2.z = gravity_height_at(e + 0x10 + (*(s16 *)(pvars + 0x13A) << 4));
        if (vec.z < vec2.z) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, -*(f32 *)(pvars + 0x2DC));
        } else if (vec2.z < vec.z && fabs_asm(vec.z - *(f32 *)(pvars + 0x100)) > 0.1f) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, *(f32 *)(pvars + 0x2DC));
        }
        if (fabs_asm(vec2.z - vec.z) < 1.0f) {
            if (*(f32 *)(pvars + 0x2DC) > 0.010000001f) {
                *(f32 *)(pvars + 0x2DC) -= 0.0016000001f;
            }
        } else if (*(f32 *)(pvars + 0x2DC) < 0.080000006f) {
            *(f32 *)(pvars + 0x2DC) += 0.0012f;
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0064000003f, 0.060000002f, 0.010053097f, 0.25132743f);
            if (moby[0x21] != 0xFF) {
                alert_group_e81e0(moby[0x21], 1);
            }
        }
        walker_gravity_move_to(moby, pvars + 0x220);
        vec.z = gravity_height_at(moby + 0x10);
        vec2.z = gravity_height_at(*(u8 **)(pvars + 0x230) + 0x10);
        if (vec.z < vec2.z) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, -*(f32 *)(pvars + 0x2DC));
        } else if (vec2.z < vec.z && fabs_asm(vec.z - *(f32 *)(pvars + 0x100)) > 0.1f) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, *(f32 *)(pvars + 0x2DC));
        }
        if (fabs_asm(vec2.z - vec.z) < 1.0f) {
            if (*(f32 *)(pvars + 0x2DC) > 0.010000001f) {
                *(f32 *)(pvars + 0x2DC) -= 0.0016000001f;
            }
        } else if (*(f32 *)(pvars + 0x2DC) < 0.080000006f) {
            *(f32 *)(pvars + 0x2DC) += 0.0012f;
        }
        vec_sub_ba(&vec3, pvars + 0x220, moby + 0x10);
        d = moby_relative_yaw_abs((s32)moby, &vec3, 0);
        if (vec_distance(moby + 0x10, pvars + 0x220) < 3.0f && d < 0.2617994f &&
            fabs_asm(vec2.z - vec.z) < 2.0f) {
            moby_set_state(moby, 7, -1);
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            vec_random_direction_length(&vec, 0.0f, 0.5f);
            vec_add_ab(pvars + 0x300, &vec, pvars + 0x310);
            *(s32 *)(pvars + 0x320) = rand_int(0x5A, 0x82);
        }
        walker_gravity_move_to(moby, pvars + 0x300);
        vec_sub_ba(&vec, moby + 0x10, pvars + 0x300);
        d = moby_relative_yaw_abs((s32)moby, &vec, 0);
        if (vec_distance(moby + 0x10, pvars + 0x300) < 3.0f || ((s32 (*)(void *))timer_tick)(pvars + 0x320) != 0) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 5:
        {
        f32 f5, g5;
        if (moby_state_entered(moby) != 0) {
            f5 = rand_angle();
            g5 = rand_range(4.0f, 8.0f);
            qzero(pvars + 0x2E0);
            *(f32 *)(pvars + 0x2E0) = fast_cos(f5) * g5;
            *(f32 *)(pvars + 0x2E4) = fast_sin(f5) * g5;
            vec_add_ab(pvars + 0x2E0, pvars + 0x2E0, pvars + 0x310);
            *(s16 *)(pvars + 0x2D4) = rand_int(0x12C, 0x212);
            walker_set_params(moby, 0.0032000002f, 0.030000001f, 0.010053097f, 0.25132743f);
        }
        walker_gravity_move_to(moby, pvars + 0x2E0);
        if (vec_distance(moby + 0x10, pvars + 0x2E0) < 0.75f) {
            f5 = rand_angle();
            g5 = rand_range(2.0f, 6.0f);
            qzero(pvars + 0x2E0);
            *(f32 *)(pvars + 0x2E0) = fast_cos(f5) * g5;
            *(f32 *)(pvars + 0x2E4) = fast_sin(f5) * g5;
            vec_add_ab(pvars + 0x2E0, pvars + 0x2E0, pvars + 0x310);
        }
        if (moby[0xBC] == 0) {
            moby_set_state(moby, 6, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        }
        break;
    case 8:
        vec.z = gravity_height_at(moby + 0x10);
        vec2.z = gravity_height_at(*(u8 **)(pvars + 0x230) + 0x10);
        if (vec2.z < vec.z && fabs_asm(vec.z - *(f32 *)(pvars + 0x100)) > 0.2f) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, 0.060000002f);
        }
        if (anim_frame_reached(moby, 4.0f) != 0) {
            *(q_3A2DB0 *)(pvars + 0x2E0) = *(q_3A2DB0 *)(pvars + 0x220);
        }
        if (moby_anim_frame_number(moby) < 6.0f || moby[0x42] != 4) {
            moby_point_position(moby, 3, &vec3);
            {
                f32 f = rand_range(0.75f, 1.2f) * *(f32 *)(pvars + 0x2F8);
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, *(f32 *)(pvars + 0x2F8), f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
            }
            {
                f32 f = *(f32 *)(pvars + 0x2F8) * 0.3f;
                f32 g = rand_range(0.3f, 0.65f) * *(f32 *)(pvars + 0x2F8);
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
            }
            moby_point_position(moby, 4, &vec3);
            {
                f32 f = rand_range(0.75f, 1.2f) * *(f32 *)(pvars + 0x2F8);
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, *(f32 *)(pvars + 0x2F8), f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
            }
            {
                f32 f = *(f32 *)(pvars + 0x2F8) * 0.3f;
                f32 g = rand_range(0.3f, 0.65f) * *(f32 *)(pvars + 0x2F8);
                s32 n = rand_range_signed(1.0f, 4.0f);
                particle_spawn_sparkle(&vec3, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
            }
            *(f32 *)(pvars + 0x2F8) += 0.026f;
        }
        if (anim_frame_reached(moby, 8.0f) != 0) {
            moby_play_sound(1, 0, moby);
            moby_point_position(moby, 3, &vec3);
            vec_sub_ba(&vec4, pvars + 0x2E0, &vec3);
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
            scoutbot_zap(&vec3, moby, *(u8 **)(pvars + 0x230), &vec4, 3, idx);
            moby_point_position(moby, 4, &vec3);
            vec_sub_ba(&vec4, pvars + 0x2E0, &vec3);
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
            scoutbot_zap(&vec3, moby, *(u8 **)(pvars + 0x230), &vec4, 4, idx);
        }
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x21] != 0xFF) {
                alert_group_e81e0(moby[0x21], 0);
            }
            moby_set_state(moby, 9, -1);
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 8);
            }
        }
        break;
    case 7:
        vec_sub_ba(&vec, moby + 0x10, pvars + 0x220);
        d = moby_relative_yaw_abs((s32)moby, &vec, 0);
        if (d > 0.17453292f) {
            vec_sub_ba(&vec2, pvars + 0x220, moby + 0x10);
            d = moby_relative_yaw((s32)moby, &vec2, 0);
            out[0] = 0;
            angle_approach(out, d, pvars + 0x2FC, 0, 0.010053097f, 0.010053097f, 3.1415927f);
            qzero(&vec3);
            vec3.z = *(f32 *)(pvars + 0x2FC);
            mat3_from_euler_vu0(mat, &vec3);
            matrix_multiply(moby + 0xC0, moby + 0xC0, mat);
        }
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x2F8) = 0;
        }
        vec2.z = gravity_height_at(moby + 0x10);
        vec3.z = gravity_height_at(*(u8 **)(pvars + 0x230) + 0x10);
        if (vec2.z < vec3.z) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, -*(f32 *)(pvars + 0x2DC));
        } else if (vec3.z < vec2.z && fabs_asm(vec2.z - *(f32 *)(pvars + 0x100)) > 0.1f) {
            offset_down_gravity(moby + 0x10, moby + 0x10, moby + 0x10, *(f32 *)(pvars + 0x2DC));
        }
        if (fabs_asm(vec3.z - vec2.z) < 1.0f) {
            if (*(f32 *)(pvars + 0x2DC) > 0.010000001f) {
                *(f32 *)(pvars + 0x2DC) -= 0.0016000001f;
            }
        } else if (*(f32 *)(pvars + 0x2DC) < 0.080000006f) {
            *(f32 *)(pvars + 0x2DC) += 0.0012f;
        }
        {
        moby_point_position(moby, 4, &vec4);
        {
            f32 f = rand_range(0.75f, 1.2f) * *(f32 *)(pvars + 0x2F8);
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, *(f32 *)(pvars + 0x2F8), f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
        }
        {
            f32 f = *(f32 *)(pvars + 0x2F8) * 0.3f;
            f32 g = rand_range(0.3f, 0.65f) * *(f32 *)(pvars + 0x2F8);
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
        }
        moby_point_position(moby, 3, &vec4);
        {
            f32 f = rand_range(0.75f, 1.2f) * *(f32 *)(pvars + 0x2F8);
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, *(f32 *)(pvars + 0x2F8), f, D_001DE0C8_sda, 0, n,
                          &zero_vector, 0.0f, 0);
        }
        {
            f32 f = *(f32 *)(pvars + 0x2F8) * 0.3f;
            f32 g = rand_range(0.3f, 0.65f) * *(f32 *)(pvars + 0x2F8);
            s32 n = rand_range_signed(1.0f, 4.0f);
            particle_spawn_sparkle(&vec4, 2, f, g, 0x7F7F7F7F, 0, n, &zero_vector, 0.0f, 0);
        }
        }
        if (*(u16 *)(moby + 0x96) >= 0x44) {
            if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, 8);
            }
            moby_set_state(moby, 8, -1);
        }
        *(f32 *)(pvars + 0x2F8) += 0.026f;
        break;
    }
    flying_enemy_frame_end((FlyingEnemyMoby *)moby);
}
/* localdecomp:end func_L11_003A2DB0 */

/* localdecomp:start func_L11_003A40B8 */
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_point_position(void *, s32, void *);
extern void fx_billboard(void *, int, int, int, float, float, float);

/* Draw callback of the flying enemy: pulses its light color, with a pair of colors chosen by
   alert state and attack, and draws a glow billboard on joint 0. */
void flying_enemy_glow_draw(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 buf[0x10];
    u8 state;

    if (moby[0x95] == 0) {
        *(s32 *)(pvars + 0x324) = colour_pulse_step(pvars + 0x328, 0x40108010, 0x40042004, 0.16755162f);
    } else if (moby[0x95] == 2) {
        state = moby[0x20];
        if (state == 6 || state == 8 || state == 7) {
            *(s32 *)(pvars + 0x324) = colour_pulse_step(pvars + 0x328, 0x40101080, 0x40040420, 0.16755162f);
        } else {
            *(s32 *)(pvars + 0x324) = colour_pulse_step(pvars + 0x328, 0x40108080, 0x40084040, 0.16755162f);
        }
    } else {
        *(s32 *)(pvars + 0x324) = colour_pulse_step(pvars + 0x328, 0x40108080, 0x40084040, 0.16755162f);
    }
    *(s32 *)(moby + 0x78) = colour_lerp(*(s32 *)(pvars + 0x324), *(s32 *)(moby + 0x78), 0.90400004f);
    moby_point_position(moby, 0, buf);
    fx_billboard(buf, 0xB, *(s32 *)(moby + 0x78), 1, 0.25f, 0.08f, 0.0f);
}
/* localdecomp:end func_L11_003A40B8 */

/* localdecomp:start func_L11_003A41E0 */
extern u8 sound_slots_base[];
extern s32 flying_enemy_init(u8 *);
extern void flying_enemy_die(u8 *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* The flying enemy's per-frame housekeeping: runs setup on the first frame, keeps its looping
   sound playing, takes hits and infection, and registers it as an enemy looking for a target.
   Returns 1 when it has died and should be removed. */
s32 flying_enemy_common_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 idx;
    u8 *e;

    if (moby[0x20] == 0 && flying_enemy_init(moby) != 0) {
        return 1;
    }
    if (pvars[0x3E] == 2) {
        goto die;
    }
    if (0.0f < *(f32 *)(pvars + 0x30)) {
        idx = *(s32 *)(pvars + 0x2F4);
        if (idx == -1) {
            goto spawn;
        }
        e = sound_slots_base + (idx << 7);
        if (*(u8 **)(e + 0xDC) != moby || e[0xD0] == 0) {
spawn:
            *(s32 *)(pvars + 0x2F4) = moby_play_sound(0, 4, moby);
        }
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        tyhrranoid_saucer_alert_group(moby);
    }
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
die:
        flying_enemy_die(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        enemy_roster_add(moby, 5);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        enemy_roster_add(moby, 3);
        if (moby[0x95] == 0) {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003A41E0 */

/* localdecomp:start func_L11_003A4410 */
typedef int q_3A4410 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A4410;
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Sets up the flying enemy's pvars (walker limits, 1 health) and starts it in state 1. Always
   returns 0. */
s32 flying_enemy_init(u8 *moby)
{
    u8 *pvars;
    V4_3A4410 m[4];

    *(s32 *)(moby + 0x78) = 0x7F7F1010;
    pvars = *(u8 **)(moby + 0x68);
    *(q_3A4410 *)(pvars + 0x310) = *(q_3A4410 *)(moby + 0x10);
    gravity_direction(moby + 0x10, m, 0);
    matrix_align_to_down(moby + 0xC0, &m[0], &m[1]);
    pvars[0x170] = 0xA;
    pvars[0x1A8] = 3;
    pvars[0x1DB] = 0xFF;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(f32 *)(pvars + 0x9C) = 0.0f;
    *(s32 *)(pvars + 0xA8) |= 1;
    *(f32 *)(pvars + 0x70) = 0.45f;
    *(f32 *)(pvars + 0x74) = 0.5f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 60.0f;
    *(f32 *)(pvars + 0x80) = 1.3089969f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    walker_set_params(moby, 0.0064000003f, 0.060000002f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 1;
        *(f32 *)(pvars + 0x30) = 1.0f;
    }
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    *(f32 *)(pvars + 0x40) = 0.75f;
    moby_set_state(moby, 1, 0);
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A4410 */

/* localdecomp:start func_L11_003A45D0 */
__asm__(".extern D_L11_001D66B0, 16");
extern u8 zero_vector;
extern u8 sound_slots_base[];
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Death of the flying enemy: stops its looping sound, plays the death sound, throws debris and
   records the kill. */
void flying_enemy_die(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot = *(s32 *)(pvars + 0x2F4);
    u8 *e;

    if (sound_slot != -1) {
        e = sound_slots_base + (sound_slot << 7);
        if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 0x2F4) = -1;
    moby_play_sound(5, 0, moby);
    func_L01_00451FE0(moby, 0x7FFF, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L11_003A45D0 */

/* localdecomp:start func_L11_003A46C8 */
extern u8 game_cameras[];
extern void timer_tick(s32);
extern void timer_tick_short(s32);
extern void flying_enemy_glow_draw(u8 *);
extern void draw_callback2_add(void (*)(u8 *), void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* End of the flying enemy's frame: ticks its timers and frame counter, queues the glow draw,
   scales a joint, and probes the ground when it is within 32 units of the point at
   `game_cameras`. */
void flying_enemy_frame_end(FlyingEnemyMoby *moby) {
    s32 pvars;
    u16 frames;

    pvars = moby->vars;
    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    frames = moby->timer;
    if (frames <= 0xFFFEU) {
        moby->timer = (u16) (frames + 1);
    }
    draw_callback2_add(flying_enemy_glow_draw, moby);
    joint_layer_target_scale_by_flag(moby, (u8 *)pvars + 0x240, 2, 1, 2.5f);
    if (moby->unk31 != 0 && vec_distance_squared(game_cameras, &moby->pos) < 1024.0f) {
        moby_ground_probe(moby);
        moby->state = 30;
    }
}
/* localdecomp:end func_L11_003A46C8 */
