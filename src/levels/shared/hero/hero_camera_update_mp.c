#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/mp_core_records.h"
#include "structs/shared_audio_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero_types.h"
#include "structs/globals_movie.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_00644D08 */
#include "vu0.h"


extern struct MpPlayerSettings mp_player_settings;
extern s32 camera_requested_mode[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table[];

extern void copy_memory_aligned(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length_xy(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern void mat4_identity(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void fps_cam_frame_matrix_on(u8 *);
extern void fps_cam_frame_matrix_off(u8 *);
extern void fps_cam_update_mp(void *, void *, void *, void *, void *, s32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 approach_float(f32 *, f32, f32);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 hero_camera_option_active_mp(void *);
extern void hero_fp_gun_place_mp(struct MpHero *);
extern void hero_eye_update_mp(void *);
extern void hero_camera_set_mp(struct MpHero *, s32);


/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static __inline__ u32 Dec_00644D08(u8 *handle) {
    HeroCameraUpdateView buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00644D08(u8 *handle, s32 value) {
    return Dec_00644D08(handle) == value;
}

/* Returns whether the hero is in state 1 or 0x1D, or either flag is set. */
static __inline__ s32 Busy_00644D08(struct MpHero *ratchet) {
    return DecEq_00644D08(&ratchet->state, 1) || DecEq_00644D08(&ratchet->state, 0x1D) ||
           ratchet->unk_24FE != 0 || ratchet->unk_2500 != 0;
}

/*
 * Runs the camera steering for the camera setting, aimed from a point at the hero's position plus
 * 0.7 of the camera's vector.
 */
static __inline__ void Steer_00644D08(struct MpHero *ratchet, s32 setting, f32 turn_scale) {
    vu0_v4 point;

    vec_scale(&point, &ratchet->aim_matrix_z, 0.7f);
    vec_add_ab(&point, &point, &ratchet->position);
    fps_cam_update_mp(&ratchet->look_cam_matrix, ratchet->pad, &ratchet->look_eye, &ratchet->outside_push2, &point, setting, turn_scale);
}

/*
 * Multiplayer hero camera update. A local player applies and publishes the chosen camera setting
 * and a remote one takes it from its net data; then, in lock-strafe or first person, it steers the
 * camera matrix and places the hand item, and it enters or leaves that camera mode from input.
 */
void hero_camera_update_mp(struct MpHero *ratchet) {
    s32 previous_mode;
    s32 button;
    s32 setting;
    f32 turn_scale;
    f32 pitch_degrees;
    f32 pitch_target;
    u8 busy;

    if (DecEq_00644D08(&ratchet->state, 0x31)) {
        return;
    }
    previous_mode = ratchet->look_cam_mode;
    if (ratchet->is_local != 0) {
        if (DecEq_00644D08(&ratchet->state, 0x76)) {
            if (mp_player_settings.time[ratchet->player_index] != 0) {
                mp_player_settings.time[ratchet->player_index] = 0;
                hero_camera_set_mp(ratchet, 0);
                if (ratchet->net_data != 0) {
                    ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)ratchet->net_data)->unk_04)->unk_86 = 0;
                }
            }
        } else {
            if (camera_requested_mode[ratchet->player_index] != mp_player_settings.time[ratchet->player_index] &&
                !DecEq_00644D08(ratchet->state_type, 0x14) && !DecEq_00644D08(&ratchet->state, 0x7A) &&
                !DecEq_00644D08(&ratchet->state, 1) && !DecEq_00644D08(&ratchet->state, 0x1D)) {
                mp_player_settings.time[ratchet->player_index] = camera_requested_mode[ratchet->player_index];
                hero_camera_set_mp(ratchet, camera_requested_mode[ratchet->player_index]);
                if (ratchet->net_data != 0) {
                    ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)ratchet->net_data)->unk_04)->unk_86 =
                        camera_requested_mode[ratchet->player_index];
                }
            }
        }
    } else {
        if (mp_player_settings.time[ratchet->player_index] != ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)ratchet->net_data)->unk_04)->unk_86) {
            camera_requested_mode[ratchet->player_index] = ((struct SquadBotHandleMessagesRecord *)((struct NetRecord *)ratchet->net_data)->unk_04)->unk_86;
            mp_player_settings.time[ratchet->player_index] = camera_requested_mode[ratchet->player_index];
            hero_camera_set_mp(ratchet, camera_requested_mode[ratchet->player_index]);
        }
    }
    ratchet->look_cam_flags &= 0xFFF7;
    if (ratchet->look_cam_mode != 0) {
        button = (u32)((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & hero_pad_button_for_mp(4, ratchet->player_index);
        if (button != 0 && ratchet->look_cam_mode == 1 && (busy = Busy_00644D08(ratchet)) != 0) {
            hero_camera_set_mp(ratchet, 2);
            ratchet->look_cam_flags |= 8;
        } else if (button == 0 && ratchet->look_cam_mode == 2 &&
                   mp_player_settings.time[ratchet->player_index] == 1) {
            hero_camera_set_mp(ratchet, 1);
        }
    }
    if (ratchet->is_local != 0) {
        vu0_v4 mtx[4];

        copy_memory_aligned(&ratchet->aim_matrix_x, &ratchet->matrix_x, 0x30);
        *(vu0_v4 *)&ratchet->aim_matrix_z = ((struct HeroCameraRecord *)ratchet->own_camera)->unk_80;
        vec_set_length(&ratchet->aim_matrix_z, &ratchet->aim_matrix_z, 1.0f);
        vec3_cross(&ratchet->aim_matrix_y, &ratchet->aim_matrix_x, &ratchet->aim_matrix_z);
        vec_set_length(&ratchet->aim_matrix_y, &ratchet->aim_matrix_y, 1.0f);
        vec3_cross(&ratchet->aim_matrix_x, &ratchet->aim_matrix_z, &ratchet->aim_matrix_y);
        vec_set_length(&ratchet->aim_matrix_x, &ratchet->aim_matrix_x, 1.0f);
        mat4_identity(mtx);
        matrix_transpose_rotation(mtx, &ratchet->aim_matrix_x);
        copy_memory_aligned(ratchet->unk_1130, mtx, 0x30);
    }
    if (ratchet->look_cam_mode != 0) {
        if (ratchet->is_local != 0) {
            turn_scale = 1.0f;
            if (DecEq_00644D08(ratchet->state_type, 0x14)) {
                turn_scale = 2.5f;
            }
            ratchet->team2 = ratchet->team;
            if (ratchet->matrix_z.z > 0.99999f || DecEq_00644D08(&ratchet->state, 0x2B) ||
                DecEq_00644D08(&ratchet->state, 0x2C)) {
                fps_cam_frame_matrix_off(&ratchet->look_cam_matrix);
            } else {
                fps_cam_frame_matrix_on(&ratchet->look_cam_matrix);
            }
            setting = camera_requested_mode[ratchet->player_index];
            if (setting == 0) {
                busy = Busy_00644D08(ratchet);
                if (busy) {
                    ratchet->look_cam_flags |= 8;
                }
            }
            if (DecEq_00644D08(ratchet->state_type, 3) || DecEq_00644D08(ratchet->state_type, 0x14) ||
                DecEq_00644D08(&ratchet->state, 0x7A)) {
                pitch_degrees = 45.0f;
                if (DecEq_00644D08(ratchet->state_type, 0x14) || DecEq_00644D08(&ratchet->state, 0x7A)) {
                    pitch_degrees = -10.0f;
                }
                pitch_target = -(pitch_degrees * 0.017453292f);
                if (ratchet->look_cam_limit_up != pitch_target) {
                    approach_float(&ratchet->look_cam_limit_up, pitch_target, 0.041887905f);
                }
            } else {
                if (ratchet->look_cam_limit_up != -1.2217305f) {
                    approach_float(&ratchet->look_cam_limit_up, -1.2217305f, 0.041887905f);
                }
            }
            Steer_00644D08(ratchet, setting, turn_scale);
            hero_eye_update_mp(ratchet);
        } else {
            hero_eye_update_mp(ratchet);
            copy_memory_aligned(&ratchet->look_cam_matrix, &ratchet->forward_23C0, 0x30);
            ratchet->look_cam_pitch = ratchet->look_angles.y;
            ratchet->look_cam_yaw = ratchet->look_angles.z;
            dir_from_angles(&ratchet->look_cam_facing, 1.0f, ratchet->look_angles.z, -ratchet->look_angles.y);
            if (ratchet->matrix_z.z > 0.99999f || DecEq_00644D08(&ratchet->state, 0x2B) ||
                DecEq_00644D08(&ratchet->state, 0x2C)) {
                ratchet->look_cam_flags |= 2;
            } else {
                ratchet->look_cam_flags &= 0xFFFD;
            }
            if (ratchet->unk_1288 != 0 && !(ratchet->look_cam_flags & 2)) {
                vu0_v4 tmp;

                vec_rotate_by_matrix(&tmp, &ratchet->look_cam_facing, ratchet->unk_128C);
                ratchet->look_cam_yaw = fast_atan2(tmp.x, tmp.y);
                ratchet->look_cam_pitch = -fast_atan2(vec_length_xy(&tmp), tmp.z);
            }
            vec_set_length(&ratchet->look_cam_aim_pos, &ratchet->look_cam_matrix, ratchet->look_cam_range);
            vec_add_ab(&ratchet->look_cam_aim_pos, &ratchet->look_cam_aim_pos, &ratchet->look_eye);
        }
        if (mp_player_settings.time[ratchet->player_index] == 0) {
            ratchet->lockon_strafing = 0;
        } else if (ratchet->look_cam_mode == 2) {
            ratchet->lockon_strafing = 2;
        } else if (ratchet->item_in_hand == 10) {
            ratchet->lockon_strafing = 0;
        } else {
            ratchet->lockon_strafing = 2;
        }
    } else {
        ratchet->look_cam_pitch = ratchet->look_angles.y;
        ratchet->look_cam_yaw = ratchet->look_angles.z;
        mat3_from_euler_vu0(&ratchet->look_cam_matrix, &ratchet->look_angles);
        *(vu0_v4 *)&ratchet->look_cam_facing = *(vu0_v4 *)&ratchet->look_cam_matrix;
        vec_set_length(&ratchet->unk_11D0, &ratchet->matrix_z, ratchet->look_eye_height);
        vec_add_ab(&ratchet->unk_11D0, &ratchet->unk_11D0, &ratchet->position);
        if (mp_player_settings.time[ratchet->player_index] == 1) {
            vu0_v4 tmp;

            vec_set_length(&tmp, &ratchet->look_cam_offset, ratchet->look_cam_offset_len);
            vec_rotate_by_matrix(&tmp, &tmp, &ratchet->look_cam_matrix);
            vec_add_ab(&ratchet->unk_11D0, &ratchet->unk_11D0, &tmp);
        }
    }
    if (hero_camera_option_active_mp(ratchet) != 0 ||
        ((busy = Busy_00644D08(ratchet)) != 0 &&
         ((ratchet->can_look != 0 && ratchet->is_local != 0) || (ratchet->is_local == 0 && ratchet->state_timer >= 9)))) {
        if (ratchet->look_cam_mode == 0) {
            ratchet->look_cam_mode = mp_player_settings.time[ratchet->player_index] != 0 ? mp_player_settings.time[ratchet->player_index] : 2;
            ratchet->unk_1308 = 0;
            ratchet->unk_130C = 0;
            *(s32 *)&ratchet->pull_back = 0;
        }
    } else if ((busy = Busy_00644D08(ratchet)) == 0 && ratchet->look_cam_mode != 0) {
        ratchet->look_cam_mode = mp_player_settings.time[ratchet->player_index];
        if (!DecEq_00644D08(&ratchet->state, 0x90)) {
            ((MpHeroUnk424 *)ratchet->unk_424)->unk_34 &= 0xFFFE;
            ratchet->can_look = 0;
        }
    }
    if (previous_mode == 2 && ratchet->is_local != 0) {
        hero_fp_gun_place_mp(ratchet);
    }
}
/* localdecomp:end func_L39_00644D08 */

/* localdecomp:start func_L39_006461B0 */
#include "vu0.h"


extern s32 D_001A5CDC __attribute__((section(".data")));
extern const f32 D_001DAA30_sda;
extern f32 hero_item_bob_rate_moving_mp;
extern s32 frame_count_mp;
extern u8 mp_weapon_view_offsets[];
extern u8 coll_hit_point_mp[];

extern void hero_hand_item_show_settled_mp(struct MpHero *a, struct Moby *b);
extern void moby_update_bounds(void *);
extern void mat4_from_mat3(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec4_transform(void *, void *, void *);
extern void matrix_from_angles(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void matrix_from_angles_xyz(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);

/* Places the item moby of slot 0 in front of the first-person camera from the weapon's offsets,
   with a small bob, and pulls it back when a ray finds something in the way. Also saves the
   camera and item transforms; in other camera modes it only updates the moby. */
void hero_fp_gun_place_mp(struct MpHero *ratchet) {
    struct Moby *item = ratchet->item_moby;
    s32 item_in_hand;
    s32 posing;
    u8 *weapon_offsets;
    f32 drop;
    f32 bob_rate;
    vu0_v4 camera_matrix[4];
    vu0_v4 rot[4];
    vu0_v4 pos;
    vu0_v4 tip_start;
    vu0_v4 tip_end;

    if (item == 0) {
        return;
    }
    if (item->oclass == 0x18AB) {
        hero_hand_item_show_settled_mp(ratchet, item);
        return;
    }
    item_in_hand = -1;
    if (ratchet->unk_474 == 2) {
        item_in_hand = ratchet->item_in_hand;
    }
    if (item_in_hand == 6 || item_in_hand == 12) {
        posing = 1;
    } else {
        posing = 0;
    }
    if (posing) {
        item->mode_flags |= 1;
        item->in_view = 0;
        if ((*(void (**)(void *))&item->update)) {
            ((*(void (**)(void *))&item->update))(item);
        }
        moby_update_bounds(item);
        return;
    }
    if (ratchet->look_cam_mode != 2) {
        if ((*(void (**)(void *))&item->update)) {
            ((*(void (**)(void *))&item->update))(item);
        }
        moby_update_bounds(item);
        return;
    }
    weapon_offsets = mp_weapon_view_offsets + ratchet->item_in_hand * 128;
    drop = 0.15f;
    if (D_001A5CDC == 2) {
        drop = 0.1f;
    }
    mat4_from_mat3(camera_matrix, &ratchet->look_cam_matrix);
    camera_matrix[3] = *(vu0_v4 *)&ratchet->unk_11D0;
    camera_matrix[3].w = 1.0f;
    pos = *(vu0_v4 *)weapon_offsets;
    pos.x += ratchet->unk_1318;
    pos.z -= drop;
    pos.y += 0.05f;
    bob_rate = (0.02f < ratchet->flat_speed ? hero_item_bob_rate_moving_mp : D_001DAA30_sda) * 0.017453292f * 0.020000001f;
    approach_float(&ratchet->unk_1324, bob_rate, 0.010053097f);
    ratchet->unk_1320 = angle_add(ratchet->unk_1320, ratchet->unk_1324);
    pos.z += fast_sin(ratchet->unk_1320) * 0.02f;
    vec4_transform(&item->position, &pos, camera_matrix);
    if (hero_camera_option_active_mp(ratchet) == 0) {
        vec_add_ab(&item->position, &item->position, &ratchet->carried);
    }
    matrix_from_angles(rot, weapon_offsets + 0x10);
    matrix_multiply(item->matrix, camera_matrix, rot);
    matrix_to_angles(item->matrix, &item->rotation);
    matrix_from_angles_xyz(ratchet->unk_1160, &item->rotation);
    item->matrix[0].w = item->matrix[1].w = item->matrix[2].w = 0.0f;
    if (ratchet->no_firing) {
        item->in_view = 0;
        item->mode_flags |= 1;
    } else {
        item->in_view = 1;
        item->mode_flags &= 0xFFFE;
    }
    moby_update_bounds(item);
    if (((u8)frame_count_mp ^ 1) & 1) {
        f32 s = 0.0009765625f;
        f32 reach = item->bsphere.w * s;

        vec_scale(&tip_start, item, s);
        vec_set_length(&tip_end, &item->matrix[1], reach * -1.2f);
        vec_add_ab(&tip_end, &tip_end, &tip_start);
        if (coll_line(ratchet->own_camera, &tip_end, 0, ratchet->body_moby, 0)) {
            ratchet->pull_back = ratchet->unk_1318 - reach + vec_distance(coll_hit_point_mp, &tip_start);
            if (ratchet->pull_back > 0.0f) {
                ratchet->pull_back = 0.0f;
            } else if (ratchet->pull_back < -1.5f) {
                ratchet->pull_back = -1.5f;
            }
        } else {
            ratchet->pull_back = 0.0f;
        }
    }
    approach_eased(&ratchet->unk_1318, (f32 *)ratchet->unk_1314, ratchet->pull_back, 0.006f, 0.006f, 0.10000001f);
    if (ratchet->look_cam_mode == 2) {
        copy_matrix_rows3(&ratchet->unk_380, camera_matrix);
        *(vu0_v4 *)&ratchet->aim_dir = camera_matrix[0];
        *(vu0_v4 *)&ratchet->unk_3C0 = ((struct HeroCameraRecord *)ratchet->own_camera)->unk_10;
    } else {
        vu0_q qu;

        vec_sub_ba(&ratchet->unk_380, &ratchet->look_cam_aim_pos, &ratchet->look_eye);
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(qu));
        __asm__("sqc2 %1, %0" : "=m"(tip_start) : "j"(qu));
        vec_set_length(&ratchet->unk_380, &ratchet->unk_380, 1.0f);
        vec3_cross(&ratchet->unk_390, &ratchet->unk_380, &tip_start);
        vec_set_length(&ratchet->unk_390, &ratchet->unk_390, 1.0f);
        vec3_cross(ratchet->unk_3A0, &ratchet->unk_390, &ratchet->unk_380);
        matrix_to_angles(&ratchet->unk_380, &ratchet->unk_3C0);
        *(vu0_v4 *)&ratchet->aim_dir = *(vu0_v4 *)&ratchet->unk_380;
    }
    if ((*(void (**)(void *))&item->update)) {
        ((*(void (**)(void *))&item->update))(item);
    }
    mat4_from_mat3(ratchet->unk_1340, item->matrix);
    *(vu0_v4 *)&ratchet->unk_1370 = *(vu0_v4 *)&item->position;
}
/* localdecomp:end func_L39_006461B0 */

/* localdecomp:start func_L39_00646660 */
#include "vu0.h"

extern s32 *D_001D5A10_sda;
extern void mat3_identity(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);


/*
 * Puts the item moby of slot 0 back on a saved transform: the first-person one when first_person
 * is set, else the third-person one, there also following the hero's squash scale. The wrench
 * (class 0x18AB, probably) is only shown or updated instead.
 */
void hero_hand_item_restore_mp(struct MpHero *ratchet, s32 first_person) {
    struct Moby *item = (u8 *)ratchet->item_moby;
    struct HeroHandItemRestoreSaved *saved;
    s32 item_in_hand;
    s32 posing;

    if (item == 0) {
        return;
    }
    item_in_hand = -1;
    if (ratchet->unk_474 == 2) {
        item_in_hand = ratchet->item_in_hand;
    }
    if (item_in_hand == 6 || item_in_hand == 12) {
        posing = 1;
    } else {
        posing = 0;
    }
    if (posing) {
        return;
    }
    if (item->oclass == 0x18AB) {
        if (first_person) {
            hero_hand_item_show_settled_mp(ratchet, item);
            if (item->prev_seq == item->cur_seq && item->prev_seq == 6) {
                return;
            }
            if (*D_001D5A10_sda < 2) {
                item->position.z += 0.6f;
            } else {
                item->position.z += 0.2f;
            }
        } else {
            item->in_view = 1;
            item->mode_flags &= 0xFFFE;
        }
        return;
    }
    saved = first_person ? ratchet->unk_1340 : ratchet->unk_1380;
    copy_matrix_rows3(item->matrix, saved);
    *(vu0_v4 *)&item->position = saved->unk_30;
    if (ratchet->unk_2488 != 0 && first_person == 0) {
        vu0_v4 rot[3];
        vu0_v4 scale;
        vu0_v4 mtx[3];
        vu0_v4 rel;

        mat3_identity(rot);
        scale = *(vu0_v4 *)&ratchet->unk_F0;
        if (scale.x < 0.0f) {
            scale.x = 0.0f;
        }
        if (scale.y < 0.0f) {
            scale.y = 0.0f;
        }
        if (scale.z < 0.0f) {
            scale.z = 0.0f;
        }
        vec_set_length(&rot[0], &rot[0], scale.x);
        vec_set_length(&rot[1], &rot[1], scale.y);
        vec_set_length(&rot[2], &rot[2], scale.z);
        matrix_multiply(mtx, rot, &ratchet->inverse_matrix);
        matrix_multiply(mtx, &ratchet->matrix_x, mtx);
        matrix_multiply(item->matrix, mtx, item->matrix);
        vec_sub_ba(&rel, &item->position, &ratchet->position);
        vec_rotate_by_matrix(&rel, &rel, mtx);
        vec_add_ab(&item->position, &rel, &ratchet->position);
        if (ratchet->unk_F0.x < 0.1f) {
            item->mode_flags |= 0x41;
        }
    }
    refresh_moby_spatial_bounds_from_basis(item);
    if ((u32)(ratchet->body_moby->prev_seq - 0x40) < 2) {
        item->bsphere.w += 1800.0f;
    }
}
/* localdecomp:end func_L39_00646660 */
