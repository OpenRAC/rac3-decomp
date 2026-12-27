#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_network.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/camera.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */

/* localdecomp:start func_L39_00637EC8 */
#include "vu0.h"


extern void hero_drop_flag_mp(void *, s32);
extern void pad_history_clear(s32);
extern void matrix_from_angles(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void hero_fire_anim_stop_mp(void *);
extern void hero_joint_springs_reset_mp(void *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern void hero_l39_ground_probe_mp(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fps_cam_init(void *, vu0_v4 *, f32, f32, s32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);
extern void hero_eye_update_mp(void *);
extern void camera_reset_follow_mp(s32, s32);
extern void moby_apply_nearest_environment_mp(void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern u8 hero_value_decode_table[];

extern struct GameCamera mp_game_cameras;
__asm__(".extern D_L39_0024DE80, 16");
extern struct MpPlayerSettings mp_player_settings;
extern struct MpNetworkState mp_network_state;
extern s32 net_app_channel_10;

/* Places the multiplayer hero at a position (clamped into 2..1021 on each axis) and rotation and
   resets his matrices, trails, camera and movement; new_state other than -1 is entered through
   the hero's vtable. A local hero also sends the placement to the network on the first client
   that may. */
void hero_place_mp(struct FlagRecord *hero_ptr, void *position, void *rotation, s32 new_state, s32 reset_camera, s32 clear_pad, s32 extra) {
    HeroPlaceViewMp *ratchet = hero_ptr;
    vu0_v4 *pos = position;
    vu0_v4 *rot = rotation;
    f32 save;
    HeroPlaceDecodeBuf buf;
    u8 *q;
    u32 r;
    s32 in_state_type_11;

    if (ratchet->is_local != 0 && ratchet->unk_251C != 0) {
        hero_drop_flag_mp(ratchet, 1);
    }
    if (clear_pad != 0) {
        pad_history_clear(ratchet->unk_2534);
    }
    if (pos->x < 2.0f || pos->x > 1021.0f || pos->y < 2.0f || pos->y > 1021.0f ||
        pos->z < 2.0f || pos->z > 1021.0f) {
        if (pos->x < 2.0f) pos->x = 2.0f;
        if (pos->x > 1021.0f) pos->x = 1021.0f;
        if (pos->y < 2.0f) pos->y = 2.0f;
        if (pos->y > 1021.0f) pos->y = 1021.0f;
        if (pos->z < 2.0f) pos->z = 2.0f;
        if (pos->z > 1021.0f) pos->z = 1021.0f;
    }
    ratchet->position = *pos;
    ratchet->body_moby->unk_10 = *pos;
    ratchet->rotation = *rot;
    matrix_from_angles(&ratchet->matrix_x, &ratchet->rotation);
    mat3_from_euler_vu0(ratchet->body_moby->unk_C0, &ratchet->rotation);
    ratchet->look_cam_facing = ratchet->matrix_x;
    ratchet->look_cam_yaw = ratchet->rotation.z;
    ratchet->unk_1200 = 0;
    if (ratchet->matrix_z.z < 0.866f) {
        ratchet->gravity_mode = 1;
    }
    hero_point_local_mp((u8 *)ratchet, ratchet->body_center, 1, 0.0f, 0.0f, 0.7f);
    ratchet->vt->unk_30(ratchet);
    clear_moby_transform_history(ratchet->hero_trail);
    clear_moby_transform_history(ratchet->item_trail);
    ratchet->air_frames = 1;
    hero_fire_anim_stop_mp(ratchet);
    hero_joint_springs_reset_mp(ratchet);
    if (new_state != -1) {
        ratchet->vt->unk_34(ratchet, new_state, 1, 1, 1);
    }
    hero_anim_snap_mp(ratchet, ratchet->body_moby->sequence, ratchet->body_moby->keyframe);

    q = &ratchet->unk_19E6;
    if (*q == 0) {
        r = 0;
    } else {
        s32 n, k, msg, i;
        u8 *d;
        u32 x, y;

        n = *q;
        k = ((u32)q - n) & 7;
        msg = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[msg + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    in_state_type_11 = (r == 0x11);
    if (in_state_type_11) {
        mp_game_cameras.unk_450 = 1;
    } else {
        mp_game_cameras.unk_450 = 0;
    }
    hero_l39_ground_probe_mp(ratchet);
    /* Keeps the earlier position when the new one is within 1 unit of it. */
    if (vec_distance(&ratchet->position, &ratchet->ground_point) < 1.0f) {
        ratchet->position = ratchet->ground_point;
    }
    {
        save = ratchet->save;
        if (mp_player_settings.time[ratchet->player_index] == 1) {
            ratchet->look_eye_height = 2.0f;
        } else {
            ratchet->look_eye_height = 1.15f;
        }
        vec_set_length(&buf.eye, &ratchet->matrix_z, ratchet->look_eye_height);
        vec_add_ab(&buf.eye, &buf.eye, &ratchet->position);
        fps_cam_init(ratchet->unk_11A0, &buf.eye, ratchet->rotation.z, 0.0f, ratchet->unk_424);
        if (ratchet->is_local != 0) {
            ratchet->local_player2 = ratchet->local_player;
        } else {
            ratchet->local_player2 = 0;
        }
        ratchet->unk_1334 = 0;
        ratchet->player_index2 = ratchet->player_index;
        if (ratchet->matrix_z.z > 0.99f) {
            ratchet->look_cam_flags |= 2;
        } else {
            ratchet->look_cam_flags &= ~2;
        }
        fps_cam_reset(ratchet->unk_11A0, &buf.eye, ratchet->rotation.z, 0.0f);
    }
    hero_eye_update_mp(ratchet);
    ratchet->own_camera->unk_458 = 1;
    ratchet->save = save;
    if (reset_camera != 0 && ratchet->is_local != 0) {
        camera_reset_follow_mp(ratchet->own_camera->unk_50->player, 1);
    }
    moby_apply_nearest_environment_mp(ratchet->body_moby);
    if (ratchet->is_local != 0) {
        HeroPlaceMessage msg;

        msg.player_index = ratchet->player_index;
        copy_memory_aligned(msg.pos, pos, 12);
        copy_memory_aligned(msg.rot, rot, 12);
        msg.clear_pad = clear_pad;
        msg.state = new_state;
        msg.unk_1E = extra;
        msg.unk_01 = ratchet->unk_1A15;
        msg.unk_03 = ratchet->unk_44ED;
        if (mp_network_state.offline == 0) {
            dme_send_app(mp_network_state.reliable | 0x40, mp_network_state.connection, -1, net_app_channel_10, 0x20, &msg);
        }
        ratchet->position_x = ratchet->position.x;
        ratchet->position_y = ratchet->position.y;
        ratchet->position_z = ratchet->position.z;
    }
}
/* localdecomp:end func_L39_00637EC8 */
