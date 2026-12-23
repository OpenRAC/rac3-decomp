#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00644D08 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00644D08;

typedef union Buf_00644D08 {
    u8 b[8];
    u32 w[2];
} Buf_00644D08;

typedef struct MpPlayerCameraSettings {
    u8 pad0[0xA4];
    u8 bA4[4];
} MpPlayerCameraSettings;

extern MpPlayerCameraSettings mp_player_settings;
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
extern void hero_fp_gun_place_mp(u8 *);
extern void hero_eye_update_mp(void *);
extern void hero_camera_set_mp(u8 *, s32);

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static __inline__ u32 Dec_00644D08(u8 *handle) {
    Buf_00644D08 buf;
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

/* Returns whether the hero is in state 1 or 0x1D, or either flag at +0x24FE and +0x2500 is set. */
static __inline__ s32 Busy_00644D08(u8 *ratchet) {
    return DecEq_00644D08(ratchet + 0x19E4, 1) || DecEq_00644D08(ratchet + 0x19E4, 0x1D) ||
           ratchet[0x24FE] != 0 || ratchet[0x2500] != 0;
}

/* Runs the camera steering for the camera setting, aimed from a point at the hero's position
   plus 0.7 of the camera's vector at +0x1120. */
static __inline__ void Steer_00644D08(u8 *ratchet, s32 setting, f32 turn_scale) {
    V4_00644D08 point;

    vec_scale(&point, ratchet + 0x1120, 0.7f);
    vec_add_ab(&point, &point, ratchet + 0xA0);
    fps_cam_update_mp(ratchet + 0x11A0, *(void **)(ratchet + 0x2534), ratchet + 0x1180, ratchet + 0x1170, &point, setting, turn_scale);
}

/* Multiplayer hero camera update. A local player applies and publishes the chosen camera setting
   and a remote one takes it from its net data; then, in lock-strafe or first person, it steers
   the camera matrix at +0x11A0 and places the hand item, and it enters or leaves that camera
   mode (+0x1310) from input. */
void hero_camera_update_mp(u8 *ratchet) {
    s32 previous_mode;
    s32 button;
    s32 setting;
    f32 turn_scale;
    f32 pitch_degrees;
    f32 pitch_target;
    u8 busy;

    if (DecEq_00644D08(ratchet + 0x19E4, 0x31)) {
        return;
    }
    previous_mode = *(s32 *)(ratchet + 0x1310);
    if (ratchet[0x1A14] != 0) {
        if (DecEq_00644D08(ratchet + 0x19E4, 0x76)) {
            if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 0) {
                mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] = 0;
                hero_camera_set_mp(ratchet, 0);
                if (*(u8 **)(ratchet + 0x2558) != 0) {
                    *(u16 *)(*(u8 **)(*(u8 **)(ratchet + 0x2558) + 4) + 0x86) = 0;
                }
            }
        } else {
            if (camera_requested_mode[*(s32 *)(ratchet + 0x2544)] != mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] &&
                !DecEq_00644D08(ratchet + 0x19E6, 0x14) && !DecEq_00644D08(ratchet + 0x19E4, 0x7A) &&
                !DecEq_00644D08(ratchet + 0x19E4, 1) && !DecEq_00644D08(ratchet + 0x19E4, 0x1D)) {
                mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] = camera_requested_mode[*(s32 *)(ratchet + 0x2544)];
                hero_camera_set_mp(ratchet, camera_requested_mode[*(s32 *)(ratchet + 0x2544)]);
                if (*(u8 **)(ratchet + 0x2558) != 0) {
                    *(u16 *)(*(u8 **)(*(u8 **)(ratchet + 0x2558) + 4) + 0x86) =
                        camera_requested_mode[*(s32 *)(ratchet + 0x2544)];
                }
            }
        }
    } else {
        if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != *(u16 *)(*(u8 **)(*(u8 **)(ratchet + 0x2558) + 4) + 0x86)) {
            camera_requested_mode[*(s32 *)(ratchet + 0x2544)] = *(u16 *)(*(u8 **)(*(u8 **)(ratchet + 0x2558) + 4) + 0x86);
            mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] = camera_requested_mode[*(s32 *)(ratchet + 0x2544)];
            hero_camera_set_mp(ratchet, camera_requested_mode[*(s32 *)(ratchet + 0x2544)]);
        }
    }
    *(u16 *)(ratchet + 0x1280) &= 0xFFF7;
    if (*(s32 *)(ratchet + 0x1310) != 0) {
        button = *(u32 *)(*(u8 **)(ratchet + 0x2534) + 0x1A0) & hero_pad_button_for_mp(4, *(s32 *)(ratchet + 0x2544));
        if (button != 0 && *(s32 *)(ratchet + 0x1310) == 1 && (busy = Busy_00644D08(ratchet)) != 0) {
            hero_camera_set_mp(ratchet, 2);
            *(u16 *)(ratchet + 0x1280) |= 8;
        } else if (button == 0 && *(s32 *)(ratchet + 0x1310) == 2 &&
                   mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 1) {
            hero_camera_set_mp(ratchet, 1);
        }
    }
    if (ratchet[0x1A14] != 0) {
        V4_00644D08 mtx[4];

        copy_memory_aligned(ratchet + 0x1100, ratchet + 0x20, 0x30);
        *(V4_00644D08 *)(ratchet + 0x1120) = *(V4_00644D08 *)(*(u8 **)(ratchet + 0x2530) + 0x80);
        vec_set_length(ratchet + 0x1120, ratchet + 0x1120, 1.0f);
        vec3_cross(ratchet + 0x1110, ratchet + 0x1100, ratchet + 0x1120);
        vec_set_length(ratchet + 0x1110, ratchet + 0x1110, 1.0f);
        vec3_cross(ratchet + 0x1100, ratchet + 0x1120, ratchet + 0x1110);
        vec_set_length(ratchet + 0x1100, ratchet + 0x1100, 1.0f);
        mat4_identity(mtx);
        matrix_transpose_rotation(mtx, ratchet + 0x1100);
        copy_memory_aligned(ratchet + 0x1130, mtx, 0x30);
    }
    if (*(s32 *)(ratchet + 0x1310) != 0) {
        if (ratchet[0x1A14] != 0) {
            turn_scale = 1.0f;
            if (DecEq_00644D08(ratchet + 0x19E6, 0x14)) {
                turn_scale = 2.5f;
            }
            *(u16 *)(ratchet + 0x1282) = *(u16 *)(ratchet + 0x2548);
            if (*(f32 *)(ratchet + 0x48) > 0.99999f || DecEq_00644D08(ratchet + 0x19E4, 0x2B) ||
                DecEq_00644D08(ratchet + 0x19E4, 0x2C)) {
                fps_cam_frame_matrix_off(ratchet + 0x11A0);
            } else {
                fps_cam_frame_matrix_on(ratchet + 0x11A0);
            }
            setting = camera_requested_mode[*(s32 *)(ratchet + 0x2544)];
            if (setting == 0) {
                busy = Busy_00644D08(ratchet);
                if (busy) {
                    *(u16 *)(ratchet + 0x1280) |= 8;
                }
            }
            if (DecEq_00644D08(ratchet + 0x19E6, 3) || DecEq_00644D08(ratchet + 0x19E6, 0x14) ||
                DecEq_00644D08(ratchet + 0x19E4, 0x7A)) {
                pitch_degrees = 45.0f;
                if (DecEq_00644D08(ratchet + 0x19E6, 0x14) || DecEq_00644D08(ratchet + 0x19E4, 0x7A)) {
                    pitch_degrees = -10.0f;
                }
                pitch_target = -(pitch_degrees * 0.017453292f);
                if (*(f32 *)(ratchet + 0x1258) != pitch_target) {
                    approach_float((f32 *)(ratchet + 0x1258), pitch_target, 0.041887905f);
                }
            } else {
                if (*(f32 *)(ratchet + 0x1258) != -1.2217305f) {
                    approach_float((f32 *)(ratchet + 0x1258), -1.2217305f, 0.041887905f);
                }
            }
            Steer_00644D08(ratchet, setting, turn_scale);
            hero_eye_update_mp(ratchet);
        } else {
            hero_eye_update_mp(ratchet);
            copy_memory_aligned(ratchet + 0x11A0, ratchet + 0x23C0, 0x30);
            *(f32 *)(ratchet + 0x1200) = *(f32 *)(ratchet + 0x23B4);
            *(f32 *)(ratchet + 0x11E0) = *(f32 *)(ratchet + 0x23B8);
            dir_from_angles(ratchet + 0x1290, 1.0f, *(f32 *)(ratchet + 0x23B8), -*(f32 *)(ratchet + 0x23B4));
            if (*(f32 *)(ratchet + 0x48) > 0.99999f || DecEq_00644D08(ratchet + 0x19E4, 0x2B) ||
                DecEq_00644D08(ratchet + 0x19E4, 0x2C)) {
                *(u16 *)(ratchet + 0x1280) |= 2;
            } else {
                *(u16 *)(ratchet + 0x1280) &= 0xFFFD;
            }
            if (*(s32 *)(ratchet + 0x1288) != 0 && !(*(u16 *)(ratchet + 0x1280) & 2)) {
                V4_00644D08 tmp;

                vec_rotate_by_matrix(&tmp, ratchet + 0x1290, *(void **)(ratchet + 0x128C));
                *(f32 *)(ratchet + 0x11E0) = fast_atan2(tmp.x, tmp.y);
                *(f32 *)(ratchet + 0x1200) = -fast_atan2(vec_length_xy(&tmp), tmp.z);
            }
            vec_set_length(ratchet + 0x12B0, ratchet + 0x11A0, *(f32 *)(ratchet + 0x12C0));
            vec_add_ab(ratchet + 0x12B0, ratchet + 0x12B0, ratchet + 0x1180);
        }
        if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 0) {
            *(s16 *)(ratchet + 0x3E4) = 0;
        } else if (*(s32 *)(ratchet + 0x1310) == 2) {
            *(s16 *)(ratchet + 0x3E4) = 2;
        } else if (*(s32 *)(ratchet + 0x478) == 10) {
            *(s16 *)(ratchet + 0x3E4) = 0;
        } else {
            *(s16 *)(ratchet + 0x3E4) = 2;
        }
    } else {
        *(f32 *)(ratchet + 0x1200) = *(f32 *)(ratchet + 0x23B4);
        *(f32 *)(ratchet + 0x11E0) = *(f32 *)(ratchet + 0x23B8);
        mat3_from_euler_vu0(ratchet + 0x11A0, ratchet + 0x23B0);
        *(V4_00644D08 *)(ratchet + 0x1290) = *(V4_00644D08 *)(ratchet + 0x11A0);
        vec_set_length(ratchet + 0x11D0, ratchet + 0x40, *(f32 *)(ratchet + 0x132C));
        vec_add_ab(ratchet + 0x11D0, ratchet + 0x11D0, ratchet + 0xA0);
        if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 1) {
            V4_00644D08 tmp;

            vec_set_length(&tmp, ratchet + 0x1260, *(f32 *)(ratchet + 0x12C4));
            vec_rotate_by_matrix(&tmp, &tmp, ratchet + 0x11A0);
            vec_add_ab(ratchet + 0x11D0, ratchet + 0x11D0, &tmp);
        }
    }
    if (hero_camera_option_active_mp(ratchet) != 0 ||
        ((busy = Busy_00644D08(ratchet)) != 0 &&
         ((ratchet[0x1A0A] != 0 && ratchet[0x1A14] != 0) || (ratchet[0x1A14] == 0 && *(s32 *)(ratchet + 0x2F0) >= 9)))) {
        if (*(s32 *)(ratchet + 0x1310) == 0) {
            *(s32 *)(ratchet + 0x1310) = mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] != 0 ? mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] : 2;
            *(s32 *)(ratchet + 0x1308) = 0;
            *(s32 *)(ratchet + 0x130C) = 0;
            *(s32 *)(ratchet + 0x131C) = 0;
        }
    } else if ((busy = Busy_00644D08(ratchet)) == 0 && *(s32 *)(ratchet + 0x1310) != 0) {
        *(s32 *)(ratchet + 0x1310) = mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)];
        if (!DecEq_00644D08(ratchet + 0x19E4, 0x90)) {
            *(u16 *)(*(u8 **)(ratchet + 0x424) + 0x34) &= 0xFFFE;
            ratchet[0x1A0A] = 0;
        }
    }
    if (previous_mode == 2 && ratchet[0x1A14] != 0) {
        hero_fp_gun_place_mp(ratchet);
    }
}
/* localdecomp:end func_L39_00644D08 */

/* localdecomp:start func_L39_006461B0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_006461B0;

extern s32 D_001A5CDC __attribute__((section(".data")));
extern const f32 D_001DAA30_sda;
extern f32 hero_item_bob_rate_moving_mp;
extern s32 frame_count_mp;
extern u8 mp_weapon_view_offsets[];
extern u8 coll_hit_point_mp[];

extern void hero_hand_item_show_settled_mp(u8 *a, u8 *b);
extern s32 hero_camera_option_active_mp(void *);
extern void moby_update_bounds(void *);
extern void mat4_from_mat3(void *, void *);
extern void copy_matrix_rows3(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec4_transform(void *, void *, void *);
extern void matrix_from_angles(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void matrix_from_angles_xyz(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);

/* Places the item moby of slot 0 in front of the first-person camera from the weapon's offsets,
   with a small bob, and pulls it back when a ray finds something in the way. Also saves the
   camera and item transforms; in other camera modes it only updates the moby. */
void hero_fp_gun_place_mp(u8 *ratchet) {
    u8 *item = *(u8 **)(ratchet + 0x450);
    s32 item_in_hand;
    s32 posing;
    u8 *weapon_offsets;
    f32 drop;
    f32 bob_rate;
    V4_006461B0 camera_matrix[4];
    V4_006461B0 rot[4];
    V4_006461B0 pos;
    V4_006461B0 tip_start;
    V4_006461B0 tip_end;

    if (item == 0) {
        return;
    }
    if (*(s16 *)(item + 0xAA) == 0x18AB) {
        hero_hand_item_show_settled_mp(ratchet, item);
        return;
    }
    item_in_hand = -1;
    if (*(s32 *)(ratchet + 0x474) == 2) {
        item_in_hand = *(s32 *)(ratchet + 0x478);
    }
    if (item_in_hand == 6 || item_in_hand == 12) {
        posing = 1;
    } else {
        posing = 0;
    }
    if (posing) {
        *(u16 *)(item + 0x34) |= 1;
        item[0x31] = 0;
        if (*(void (**)(void *))(item + 0x64)) {
            (*(void (**)(void *))(item + 0x64))(item);
        }
        moby_update_bounds(item);
        return;
    }
    if (*(s32 *)(ratchet + 0x1310) != 2) {
        if (*(void (**)(void *))(item + 0x64)) {
            (*(void (**)(void *))(item + 0x64))(item);
        }
        moby_update_bounds(item);
        return;
    }
    weapon_offsets = mp_weapon_view_offsets + *(s32 *)(ratchet + 0x478) * 128;
    drop = 0.15f;
    if (D_001A5CDC == 2) {
        drop = 0.1f;
    }
    mat4_from_mat3(camera_matrix, ratchet + 0x11A0);
    camera_matrix[3] = *(V4_006461B0 *)(ratchet + 0x11D0);
    camera_matrix[3].w = 1.0f;
    pos = *(V4_006461B0 *)weapon_offsets;
    pos.x += *(f32 *)(ratchet + 0x1318);
    pos.z -= drop;
    pos.y += 0.05f;
    bob_rate = (0.02f < *(f32 *)(ratchet + 0x1A4) ? hero_item_bob_rate_moving_mp : D_001DAA30_sda) * 0.017453292f * 0.020000001f;
    approach_float((f32 *)(ratchet + 0x1324), bob_rate, 0.010053097f);
    *(f32 *)(ratchet + 0x1320) = angle_add(*(f32 *)(ratchet + 0x1320), *(f32 *)(ratchet + 0x1324));
    pos.z += fast_sin(*(f32 *)(ratchet + 0x1320)) * 0.02f;
    vec4_transform(item + 0x10, &pos, camera_matrix);
    if (hero_camera_option_active_mp(ratchet) == 0) {
        vec_add_ab(item + 0x10, item + 0x10, ratchet + 0x180);
    }
    matrix_from_angles(rot, weapon_offsets + 0x10);
    matrix_multiply(item + 0xC0, camera_matrix, rot);
    matrix_to_angles(item + 0xC0, item + 0xF0);
    matrix_from_angles_xyz(ratchet + 0x1160, item + 0xF0);
    *(f32 *)(item + 0xCC) = *(f32 *)(item + 0xDC) = *(f32 *)(item + 0xEC) = 0.0f;
    if (ratchet[0x1A0B]) {
        item[0x31] = 0;
        *(u16 *)(item + 0x34) |= 1;
    } else {
        item[0x31] = 1;
        *(u16 *)(item + 0x34) &= 0xFFFE;
    }
    moby_update_bounds(item);
    if (((u8)frame_count_mp ^ 1) & 1) {
        f32 s = 0.0009765625f;
        f32 reach = *(f32 *)(item + 0xC) * s;

        vec_scale(&tip_start, item, s);
        vec_set_length(&tip_end, item + 0xD0, reach * -1.2f);
        vec_add_ab(&tip_end, &tip_end, &tip_start);
        if (coll_line(*(void **)(ratchet + 0x2530), &tip_end, 0, *(void **)(ratchet + 0x2524), 0)) {
            *(f32 *)(ratchet + 0x131C) = *(f32 *)(ratchet + 0x1318) - reach + vec_distance(coll_hit_point_mp, &tip_start);
            if (*(f32 *)(ratchet + 0x131C) > 0.0f) {
                *(f32 *)(ratchet + 0x131C) = 0.0f;
            } else if (*(f32 *)(ratchet + 0x131C) < -1.5f) {
                *(f32 *)(ratchet + 0x131C) = -1.5f;
            }
        } else {
            *(f32 *)(ratchet + 0x131C) = 0.0f;
        }
    }
    approach_eased((f32 *)(ratchet + 0x1318), (f32 *)(ratchet + 0x1314), *(f32 *)(ratchet + 0x131C), 0.006f, 0.006f, 0.10000001f);
    if (*(s32 *)(ratchet + 0x1310) == 2) {
        copy_matrix_rows3(ratchet + 0x380, camera_matrix);
        *(V4_006461B0 *)(ratchet + 0x3B0) = camera_matrix[0];
        *(V4_006461B0 *)(ratchet + 0x3C0) = *(V4_006461B0 *)(*(u8 **)(ratchet + 0x2530) + 0x10);
    } else {
        vu0_q qu;

        vec_sub_ba(ratchet + 0x380, ratchet + 0x12B0, ratchet + 0x1180);
        __asm__("vmr32.xyzw %0, $vf0" : "=j"(qu));
        __asm__("sqc2 %1, %0" : "=m"(tip_start) : "j"(qu));
        vec_set_length(ratchet + 0x380, ratchet + 0x380, 1.0f);
        vec3_cross(ratchet + 0x390, ratchet + 0x380, &tip_start);
        vec_set_length(ratchet + 0x390, ratchet + 0x390, 1.0f);
        vec3_cross(ratchet + 0x3A0, ratchet + 0x390, ratchet + 0x380);
        matrix_to_angles(ratchet + 0x380, ratchet + 0x3C0);
        *(V4_006461B0 *)(ratchet + 0x3B0) = *(V4_006461B0 *)(ratchet + 0x380);
    }
    if (*(void (**)(void *))(item + 0x64)) {
        (*(void (**)(void *))(item + 0x64))(item);
    }
    mat4_from_mat3(ratchet + 0x1340, item + 0xC0);
    *(V4_006461B0 *)(ratchet + 0x1370) = *(V4_006461B0 *)(item + 0x10);
}
/* localdecomp:end func_L39_006461B0 */

/* localdecomp:start func_L39_00646660 */
#include "vu0.h"

extern s32 *D_001D5A10_sda;
extern void hero_hand_item_show_settled_mp(u8 *a, u8 *b);
extern void copy_matrix_rows3(void *, void *);
extern void mat3_identity(void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00646660;

/* Puts the item moby of slot 0 back on a saved transform: the first-person one (+0x1340) when
   first_person is set, else the third-person one (+0x1380), there also following the hero's
   squash scale. The wrench (class 0x18AB, probably) is only shown or updated instead. */
void hero_hand_item_restore_mp(u8 *ratchet, s32 first_person) {
    u8 *item = *(u8 **)(ratchet + 0x450);
    u8 *saved;
    s32 item_in_hand;
    s32 posing;

    if (item == 0) {
        return;
    }
    item_in_hand = -1;
    if (*(s32 *)(ratchet + 0x474) == 2) {
        item_in_hand = *(s32 *)(ratchet + 0x478);
    }
    if (item_in_hand == 6 || item_in_hand == 12) {
        posing = 1;
    } else {
        posing = 0;
    }
    if (posing) {
        return;
    }
    if (*(s16 *)(item + 0xAA) == 0x18AB) {
        if (first_person) {
            hero_hand_item_show_settled_mp(ratchet, item);
            if (item[0x42] == item[0x43] && item[0x42] == 6) {
                return;
            }
            if (*D_001D5A10_sda < 2) {
                *(f32 *)(item + 0x18) += 0.6f;
            } else {
                *(f32 *)(item + 0x18) += 0.2f;
            }
        } else {
            item[0x31] = 1;
            *(u16 *)(item + 0x34) &= 0xFFFE;
        }
        return;
    }
    saved = first_person ? ratchet + 0x1340 : ratchet + 0x1380;
    copy_matrix_rows3(item + 0xC0, saved);
    *(V4_00646660 *)(item + 0x10) = *(V4_00646660 *)(saved + 0x30);
    if (*(s16 *)(ratchet + 0x2488) != 0 && first_person == 0) {
        V4_00646660 rot[3];
        V4_00646660 scale;
        V4_00646660 mtx[3];
        V4_00646660 rel;

        mat3_identity(rot);
        scale = *(V4_00646660 *)(ratchet + 0xF0);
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
        matrix_multiply(mtx, rot, ratchet + 0x60);
        matrix_multiply(mtx, ratchet + 0x20, mtx);
        matrix_multiply(item + 0xC0, mtx, item + 0xC0);
        vec_sub_ba(&rel, item + 0x10, ratchet + 0xA0);
        vec_rotate_by_matrix(&rel, &rel, mtx);
        vec_add_ab(item + 0x10, &rel, ratchet + 0xA0);
        if (*(f32 *)(ratchet + 0xF0) < 0.1f) {
            *(u16 *)(item + 0x34) |= 0x41;
        }
    }
    refresh_moby_spatial_bounds_from_basis(item);
    if ((u32)((*(u8 **)(ratchet + 0x2524))[0x42] - 0x40) < 2) {
        *(f32 *)(item + 0xC) += 1800.0f;
    }
}
/* localdecomp:end func_L39_00646660 */
