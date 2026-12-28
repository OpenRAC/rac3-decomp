#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/mp_core_records.h"
#include "structs/shared_audio_records.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero_types.h"
#include "structs/globals_movie.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_006424D8 */


extern struct MpPlayerSettings mp_player_settings_us;
extern s32 camera_requested_mode_us[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table_us[];

extern void copy_memory_aligned_us(void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_length_xy_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void mat4_identity_us(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_transpose_rotation_us(void *, void *);
extern void fps_cam_frame_matrix_on(u8 *);
extern void fps_cam_frame_matrix_off(u8 *);
extern void fps_cam_update_mp_us(void *, void *, void *, void *, void *, s32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 hero_pad_button_for_mp_us(s32, s32);
extern s32 hero_camera_option_active_mp_us(void *);
extern void hero_fp_gun_place_mp_us(struct MpHero *);
extern void hero_eye_update_mp_us(void *);
extern void hero_camera_set_mp_us(struct MpHero *, s32);


/* An empty handle gives 0. */
static __inline__ u32 Dec_00644D08(u8 *q) {
    HeroCameraUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00644D08(u8 *q, s32 v) {
    return Dec_00644D08(q) == v;
}

/* Returns whether the hero is in state 1 or 0x1D, or either flag is set. */
static __inline__ s32 Busy_00644D08(u8 *a) {
    return DecEq_00644D08(a + 0x19E4, 1) || DecEq_00644D08(a + 0x19E4, 0x1D) ||
           a[0x24FE] != 0 || a[0x2500] != 0;
}

/*
 * Runs the camera steering for the camera setting, aimed from a point at the hero's position plus
 * 0.7 of the camera's vector.
 */
static __inline__ void Steer_00644D08(struct MpHero *a, s32 v, f32 scale) {
    vu0_v4 tmp;

    vec_scale_us(&tmp, &a->aim_matrix_z, 0.7f);
    vec_add_ab(&tmp, &tmp, &a->position);
    fps_cam_update_mp_us(&a->look_cam_matrix, a->pad, &a->look_eye, &a->outside_push2, &tmp, v, scale);
}

/*
 * Multiplayer hero camera update. A local player applies and publishes the chosen camera setting
 * and a remote one takes it from its net data; then, in lock-strafe or first person, it steers the
 * camera matrix and places the hand item, and it enters or leaves that camera mode from input.
 */
void hero_camera_update_mp_us(struct MpHero *a) {
    s32 old;
    s32 c;
    s32 v;
    f32 scale;
    f32 ang;
    f32 t;
    u8 busy;

    if (DecEq_00644D08(&a->state, 0x31)) {
        return;
    }
    old = a->look_cam_mode;
    if (a->is_local != 0) {
        if (DecEq_00644D08(&a->state, 0x76)) {
            if (mp_player_settings_us.time[a->player_index] != 0) {
                mp_player_settings_us.time[a->player_index] = 0;
                hero_camera_set_mp_us(a, 0);
                if (a->net_data != 0) {
                    ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)a->net_data)->unk_04)->unk_86 = 0;
                }
            }
        } else {
            if (camera_requested_mode_us[a->player_index] != mp_player_settings_us.time[a->player_index] &&
                !DecEq_00644D08(a->state_type, 0x14) && !DecEq_00644D08(&a->state, 0x7A) &&
                !DecEq_00644D08(&a->state, 1) && !DecEq_00644D08(&a->state, 0x1D)) {
                mp_player_settings_us.time[a->player_index] = camera_requested_mode_us[a->player_index];
                hero_camera_set_mp_us(a, camera_requested_mode_us[a->player_index]);
                if (a->net_data != 0) {
                    ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)a->net_data)->unk_04)->unk_86 =
                        camera_requested_mode_us[a->player_index];
                }
            }
        }
    } else {
        if (mp_player_settings_us.time[a->player_index] != ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)a->net_data)->unk_04)->unk_86) {
            camera_requested_mode_us[a->player_index] = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)a->net_data)->unk_04)->unk_86;
            mp_player_settings_us.time[a->player_index] = camera_requested_mode_us[a->player_index];
            hero_camera_set_mp_us(a, camera_requested_mode_us[a->player_index]);
        }
    }
    a->look_cam_flags &= 0xFFF7;
    if (a->look_cam_mode != 0) {
        c = (u32)((struct MenuReadButtonsRepeatRecord *)a->pad)->unk_1A0 & hero_pad_button_for_mp_us(4, a->player_index);
        if (c != 0 && a->look_cam_mode == 1 && (busy = Busy_00644D08(a)) != 0) {
            hero_camera_set_mp_us(a, 2);
            a->look_cam_flags |= 8;
        } else if (c == 0 && a->look_cam_mode == 2 &&
                   mp_player_settings_us.time[a->player_index] == 1) {
            hero_camera_set_mp_us(a, 1);
        }
    }
    if (a->is_local != 0) {
        vu0_v4 mtx[4];

        copy_memory_aligned_us(&a->aim_matrix_x, &a->matrix_x, 0x30);
        *(vu0_v4 *)&a->aim_matrix_z = ((struct HeroCameraRecord *)a->own_camera)->unk_80;
        vec_set_length_us(&a->aim_matrix_z, &a->aim_matrix_z, 1.0f);
        vec3_cross_us(&a->aim_matrix_y, &a->aim_matrix_x, &a->aim_matrix_z);
        vec_set_length_us(&a->aim_matrix_y, &a->aim_matrix_y, 1.0f);
        vec3_cross_us(&a->aim_matrix_x, &a->aim_matrix_z, &a->aim_matrix_y);
        vec_set_length_us(&a->aim_matrix_x, &a->aim_matrix_x, 1.0f);
        mat4_identity_us(mtx);
        matrix_transpose_rotation_us(mtx, &a->aim_matrix_x);
        copy_memory_aligned_us(a->unk_1130, mtx, 0x30);
    }
    if (a->look_cam_mode != 0) {
        if (a->is_local != 0) {
            scale = 1.0f;
            if (DecEq_00644D08(a->state_type, 0x14)) {
                scale = 2.5f;
            }
            a->team2 = a->team;
            if (a->matrix_z.z > 0.99999f || DecEq_00644D08(&a->state, 0x2B) ||
                DecEq_00644D08(&a->state, 0x2C)) {
                fps_cam_frame_matrix_off(&a->look_cam_matrix);
            } else {
                fps_cam_frame_matrix_on(&a->look_cam_matrix);
            }
            v = camera_requested_mode_us[a->player_index];
            if (v == 0) {
                busy = Busy_00644D08(a);
                if (busy) {
                    a->look_cam_flags |= 8;
                }
            }
            if (DecEq_00644D08(a->state_type, 3) || DecEq_00644D08(a->state_type, 0x14) ||
                DecEq_00644D08(&a->state, 0x7A)) {
                ang = 45.0f;
                if (DecEq_00644D08(a->state_type, 0x14) || DecEq_00644D08(&a->state, 0x7A)) {
                    ang = -10.0f;
                }
                t = -(ang * DEG_TO_RAD(1.0f));
                if (a->look_cam_limit_up != t) {
                    approach_float_us(&a->look_cam_limit_up, t, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
                }
            } else {
                if (a->look_cam_limit_up != -DEG_TO_RAD(70.0f)) {
                    approach_float_us(&a->look_cam_limit_up, -DEG_TO_RAD(70.0f), DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
                }
            }
            Steer_00644D08(a, v, scale);
            hero_eye_update_mp_us(a);
        } else {
            hero_eye_update_mp_us(a);
            copy_memory_aligned_us(&a->look_cam_matrix, &a->forward_23C0, 0x30);
            a->look_cam_pitch = a->look_angles.y;
            a->look_cam_yaw = a->look_angles.z;
            dir_from_angles_us(&a->look_cam_facing, 1.0f, a->look_angles.z, -a->look_angles.y);
            if (a->matrix_z.z > 0.99999f || DecEq_00644D08(&a->state, 0x2B) ||
                DecEq_00644D08(&a->state, 0x2C)) {
                a->look_cam_flags |= 2;
            } else {
                a->look_cam_flags &= 0xFFFD;
            }
            if (a->unk_1288 != 0 && !(a->look_cam_flags & 2)) {
                vu0_v4 tmp;

                vec_rotate_by_matrix_us(&tmp, &a->look_cam_facing, a->unk_128C);
                a->look_cam_yaw = fast_atan2_us(tmp.x, tmp.y);
                a->look_cam_pitch = -fast_atan2_us(vec_length_xy_us(&tmp), tmp.z);
            }
            vec_set_length_us(&a->look_cam_aim_pos, &a->look_cam_matrix, a->look_cam_range);
            vec_add_ab(&a->look_cam_aim_pos, &a->look_cam_aim_pos, &a->look_eye);
        }
        if (mp_player_settings_us.time[a->player_index] == 0) {
            a->lockon_strafing = 0;
        } else if (a->look_cam_mode == 2) {
            a->lockon_strafing = 2;
        } else if (a->item_in_hand == 10) {
            a->lockon_strafing = 0;
        } else {
            a->lockon_strafing = 2;
        }
    } else {
        a->look_cam_pitch = a->look_angles.y;
        a->look_cam_yaw = a->look_angles.z;
        mat3_from_euler_vu0_us(&a->look_cam_matrix, &a->look_angles);
        *(vu0_v4 *)&a->look_cam_facing = *(vu0_v4 *)&a->look_cam_matrix;
        vec_set_length_us(&a->unk_11D0, &a->matrix_z, a->look_eye_height);
        vec_add_ab(&a->unk_11D0, &a->unk_11D0, &a->position);
        if (mp_player_settings_us.time[a->player_index] == 1) {
            vu0_v4 tmp;

            vec_set_length_us(&tmp, &a->look_cam_offset, a->look_cam_offset_len);
            vec_rotate_by_matrix_us(&tmp, &tmp, &a->look_cam_matrix);
            vec_add_ab(&a->unk_11D0, &a->unk_11D0, &tmp);
        }
    }
    if (hero_camera_option_active_mp_us(a) != 0 ||
        ((busy = Busy_00644D08(a)) != 0 &&
         ((a->can_look != 0 && a->is_local != 0) || (a->is_local == 0 && a->state_timer >= 11)))) {
        if (a->look_cam_mode == 0) {
            a->look_cam_mode = mp_player_settings_us.time[a->player_index] != 0 ? mp_player_settings_us.time[a->player_index] : 2;
            a->unk_1308 = 0;
            a->unk_130C = 0;
            *(s32 *)&a->pull_back = 0;
        }
    } else if ((busy = Busy_00644D08(a)) == 0 && a->look_cam_mode != 0) {
        a->look_cam_mode = mp_player_settings_us.time[a->player_index];
        if (!DecEq_00644D08(&a->state, 0x90)) {
            ((MpHeroUnk424 *)a->unk_424)->unk_34 &= 0xFFFE;
            a->can_look = 0;
        }
    }
    if (old == 2 && a->is_local != 0) {
        hero_fp_gun_place_mp_us(a);
    }
}
/* localdecomp:end func_L39_006424D8 */
