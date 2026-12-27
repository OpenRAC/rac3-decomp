#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/globals_network.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"
#include "structs/camera.h"

/*
 * NTSC-U version of `hero_place_mp`: data at NTSC-U addresses (`mp_player_settings_us`,
 * `mp_network_state_us`).
 */
/* localdecomp:start func_L39_00635680 */


extern void hero_drop_flag_mp_us(void *, s32);
extern void pad_history_clear(s32);
extern void matrix_from_angles_us(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void clear_moby_transform_history(void *);
extern void hero_fire_anim_stop_mp(void *);
extern void hero_joint_springs_reset_mp(void *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern void hero_l39_ground_probe_mp(void *);
extern f32 vec_distance_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void fps_cam_init_us(void *, vu0_v4 *, f32, f32, s32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);
extern void hero_eye_update_mp_us(void *);
extern void camera_reset_follow_mp(s32, s32);
extern void moby_apply_nearest_environment_mp(void *);
extern void copy_memory_aligned_us(void *, void *, s32);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern u8 hero_value_decode_table_us[];

extern struct GameCamera mp_game_cameras_us;
__asm__(".extern D_L39_0024DF80, 16");
extern struct MpPlayerSettings mp_player_settings_us;
extern struct MpNetworkState mp_network_state_us;
extern s32 net_app_channel_10_us;

/* Places the multiplayer hero at a position (clamped into 2..1021 on each axis) and rotation and
   resets his matrices, trails, camera and movement; new_state other than -1 is entered through
   the hero's vtable. A local hero also sends the placement to the network on the first client
   that may. */
void hero_place_mp_us(struct FlagRecord *self, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    HeroPlaceViewMp *s = self;
    vu0_v4 *pos = a1;
    vu0_v4 *rot = a2;
    f32 save;
    HeroPlaceDecodeBuf buf;
    u8 *q;
    u32 r;
    s32 eq;

    if (s->is_local != 0 && s->unk_251C != 0) {
        hero_drop_flag_mp_us(s, 1);
    }
    if (a5 != 0) {
        pad_history_clear(s->unk_2534);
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
    s->position = *pos;
    s->body_moby->unk_10 = *pos;
    s->rotation = *rot;
    matrix_from_angles_us(&s->matrix_x, &s->rotation);
    mat3_from_euler_vu0_us(s->body_moby->unk_C0, &s->rotation);
    s->look_cam_facing = s->matrix_x;
    s->look_cam_yaw = s->rotation.z;
    s->unk_1200 = 0;
    if (s->matrix_z.z < 0.866f) {
        s->gravity_mode = 1;
    }
    hero_point_local_mp((u8 *)s, s->body_center, 1, 0.0f, 0.0f, 0.7f);
    s->vt->unk_30(s);
    clear_moby_transform_history(s->hero_trail);
    clear_moby_transform_history(s->item_trail);
    s->air_frames = 1;
    hero_fire_anim_stop_mp(s);
    hero_joint_springs_reset_mp(s);
    if (a3 != -1) {
        s->vt->unk_34(s, a3, 1, 1, 1);
    }
    hero_anim_snap_mp(s, s->body_moby->sequence, s->body_moby->keyframe);

    q = &s->unk_19E6;
    if (*q == 0) {
        r = 0;
    } else {
        s32 n, k, m, i;
        u8 *d;
        u32 x, y;

        n = *q;
        k = ((u32)q - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        x = buf.w[0] ^ (u32)q;
        y = buf.w[1] ^ x;
        buf.w[0] = x;
        buf.w[1] = y;
        r = y;
    }
    eq = (r == 0x11);
    if (eq) {
        mp_game_cameras_us.unk_450 = 1;
    } else {
        mp_game_cameras_us.unk_450 = 0;
    }
    hero_l39_ground_probe_mp(s);
    if (vec_distance_us(&s->position, &s->ground_point) < 1.0f) {
        s->position = s->ground_point;
    }
    {
        save = s->save;
        if (mp_player_settings_us.time[s->player_index] == 1) {
            s->look_eye_height = 2.0f;
        } else {
            s->look_eye_height = 1.15f;
        }
        vec_set_length_us(&buf.eye, &s->matrix_z, s->look_eye_height);
        vec_add_ab(&buf.eye, &buf.eye, &s->position);
        fps_cam_init_us(s->unk_11A0, &buf.eye, s->rotation.z, 0.0f, s->unk_424);
        if (s->is_local != 0) {
            s->local_player2 = s->local_player;
        } else {
            s->local_player2 = 0;
        }
        s->unk_1334 = 0;
        s->player_index2 = s->player_index;
        if (s->matrix_z.z > 0.99f) {
            s->look_cam_flags |= 2;
        } else {
            s->look_cam_flags &= ~2;
        }
        fps_cam_reset(s->unk_11A0, &buf.eye, s->rotation.z, 0.0f);
    }
    hero_eye_update_mp_us(s);
    s->own_camera->unk_458 = 1;
    s->save = save;
    if (a4 != 0 && s->is_local != 0) {
        camera_reset_follow_mp(s->own_camera->unk_50->player, 1);
    }
    moby_apply_nearest_environment_mp(s->body_moby);
    if (s->is_local != 0) {
        HeroPlaceMessage m;

        m.player_index = s->player_index;
        copy_memory_aligned_us(m.pos, pos, 12);
        copy_memory_aligned_us(m.rot, rot, 12);
        m.clear_pad = a5;
        m.state = a3;
        m.unk_1E = a6;
        m.unk_01 = s->unk_1A15;
        m.unk_03 = s->unk_44ED;
        if (mp_network_state_us.offline == 0) {
            dme_send_app_us(mp_network_state_us.reliable | 0x40, mp_network_state_us.connection, -1, net_app_channel_10_us, 0x20, &m);
        }
        s->position_x = s->position.x;
        s->position_y = s->position.y;
        s->position_z = s->position.z;
    }
}
/* localdecomp:end func_L39_00635680 */
