#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0057B060 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u128_t pos;
    u128_t angles;
    u8 pad20[896 - 32];
    f32 forward[3];
    f32 pad38C;
    f32 left[3];
    f32 pad39C;
    f32 up[3];
    f32 pad3AC;
    f32 view_matrix[3][4];
    u128_t view_position;
    u8 pad3F0[1064 - 1008];
    f32 fov;
    u8 pad42C[1081 - 1068];
    u8 fov_easing;
    u8 pad43A[1120 - 1082];
} MpGameCamera;

typedef struct {
    u128_t pos;
    u128_t angles;
    u8 rows[48];
} ViewCamera;

extern s32 *mp_local_player_count;
extern MpGameCamera mp_game_cameras[];
extern ViewCamera view_camera_mp;
extern f32 view_half_fov_tangent[];
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void copy_qwords(void *, void *, s32);

/* Publishes a player's finished camera: sets the projection scale in split screen, builds the
   view matrix from the camera's rows and copies position, angles and rows to the shared view
   record. */
void camera_view_publish_mp(s32 player)
{
    MpGameCamera *camera;
    f32 half_fov;

    if (*mp_local_player_count >= 2) {
        if (mp_game_cameras[player].fov_easing == 1) {
            half_fov = mp_game_cameras[player].fov * 0.5f;
            view_half_fov_tangent[0] = fast_sin(half_fov) / fast_cos(half_fov);
        } else {
            view_half_fov_tangent[0] = 0.62f;
        }
    }
    camera = &mp_game_cameras[player];
    camera->view_matrix[0][0] = -camera->left[0];
    camera->view_matrix[1][0] = -camera->left[1];
    camera->view_matrix[2][0] = -camera->left[2];
    camera->view_matrix[0][1] = -camera->up[0];
    camera->view_matrix[1][1] = -camera->up[1];
    camera->view_matrix[2][1] = -camera->up[2];
    camera->view_matrix[0][2] = camera->forward[0];
    camera->view_matrix[1][2] = camera->forward[1];
    camera->view_matrix[2][2] = camera->forward[2];
    camera->view_position = camera->pos;
    view_camera_mp.pos = camera->pos;
    view_camera_mp.angles = mp_game_cameras[player].angles;
    copy_qwords(view_camera_mp.rows, mp_game_cameras[player].forward, 48);
}
/* localdecomp:end func_L39_0057B060 */

/* localdecomp:start func_L39_0057B1C0 */
#include "vu0.h"
typedef struct { u8 p0[0x20]; u8 state; u8 p21[3]; void *f24; u8 p28[0x98 - 0x28]; s32 collision; } CameraIgnoreMoby;
typedef struct { u128_t forward, left, up, position; } CameraModeResult;
typedef struct {
    u128_t pos;
    u8 p10[0x50 - 0x10];
    CameraModeResult *update_cur;
    s32 update_prev;
    u8 p58[0x2A0 - 0x58];
    s16 blend_state;
    u8 p2A2[0x380 - 0x2A2];
    u128_t forward;
    u128_t left;
    u128_t up;
    u8 p3B0[0x410 - 0x3B0];
    u128_t q410;
    u8 p420[0x454 - 0x420];
    s32 frame_count;
    s32 reset_timer;
    u8 p45C[0x460 - 0x45C];
} E_0057B1C0;
typedef struct { u8 p0[0xF4]; CameraIgnoreMoby *fF4; s32 pF8[2]; s32 state; } CameraHeroState;
extern CameraIgnoreMoby *camera_ignore_mobys_mp[16] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B940, 64");
extern u128_t D_L39_0024B900_0057B1C0[] __attribute__((section(".sdata")));
extern s32 mp_last_local_player_index;
extern s32 D_L39_00243200;
extern s32 D_001D7AE8_sda;
extern void front_camera_black_fade_update(s32);
extern void front_camera_white_flash_update(s32);
extern void camera_track_hero_update(s32, s32);
extern void camera_blend_start(s32);
extern void camera_blend_step(void *);
extern void matrix_to_angles(void *, void *);
extern void camera_shake_apply(s32, void *, s32);
extern void camera_underwater_update(s32);
extern void fog_update_from_volume(void *);
extern void timer_tick(void *);
extern void zoom_scaled_distances_set(s32);
extern void camera_collision_flags_update_mp(s32);
extern s32 camera_select_mp(s32);
extern void camera_fov_update_mp(s32);
void camera_view_publish_mp(s32);

/* Updates every local player's camera for the frame: selects the camera mode, blends or copies
   the mode's result, applies shake and field of view, and records the position. The mobys in the
   ignore list have their collision switched off meanwhile. */
void camera_update_all_mp(void)
{
    s32 saved_collision[16];
    s32 k;
    s32 j;
    s32 i;
    E_0057B1C0 *camera;
    CameraHeroState *hero_copy;
    CameraModeResult *update;
    CameraIgnoreMoby *moby;

    for (k = 0; k < 16; k++) {
        moby = camera_ignore_mobys_mp[k];
        if (moby != 0) {
            if (moby->state == 0xFE) {
                camera_ignore_mobys_mp[k] = 0;
            } else if (moby->state == 0xFD) {
                camera_ignore_mobys_mp[k] = 0;
            } else {
                saved_collision[k] = moby->collision;
                moby->collision = 0;
            }
        }
    }
    for (i = 0; i < *mp_local_player_count; i++) {
        camera = (E_0057B1C0 *)(i * 0x460 + (s32)mp_game_cameras);
        hero_copy = (CameraHeroState *)((u8 *)camera + 0x150);
        if (hero_copy->state == 0x31) {
            if (hero_copy->fF4 != 0) {
                hero_copy->fF4->collision = 0;
            }
        }
        camera->frame_count = camera->frame_count + 1;
        front_camera_black_fade_update(i);
        front_camera_white_flash_update(i);
        camera_collision_flags_update_mp(i);
        camera_track_hero_update(i, 0);
        camera_select_mp(i);
        update = camera->update_cur;
        if (camera->reset_timer > 0) {
            camera->blend_state = 0;
        }
        if ((u16)(camera->blend_state - 1) < 2) {
            camera_blend_start(camera->update_prev);
        }
        if (camera->blend_state == 3) {
            camera_blend_step(update);
        } else {
            camera->pos = update->position;
            camera->forward = update->forward;
            camera->left = update->left;
            camera->up = update->up;
        }
        matrix_to_angles(&camera->forward, (u8 *)camera + 0x10);
        camera_shake_apply(i, (u8 *)camera + 0x20, 0);
        camera_shake_apply(i, (u8 *)camera + 0x30, 1);
        camera_shake_apply(i, (u8 *)camera + 0x40, 2);
        camera_underwater_update(i);
        fog_update_from_volume(camera);
        camera_fov_update_mp(i);
        qzero(&camera->q410);
        if (hero_copy->state == 0x31) {
            if (hero_copy->fF4 != 0) {
                hero_copy->fF4->collision = *(s32 *)((u8 *)hero_copy->fF4->f24 + 0x10);
            }
        }
        D_L39_0024B900_0057B1C0[i] = camera->pos;
        timer_tick(&camera->reset_timer);
    }
    if (mp_last_local_player_index == 0 || (((E_0057B1C0 *)mp_game_cameras)->update_cur != 0 && *(s16 *)((u8 *)((E_0057B1C0 *)mp_game_cameras)->update_cur + 0x86) == 0x21)) {
        D_001D7AE8_sda = D_L39_00243200;
        zoom_scaled_distances_set(0);
        camera_view_publish_mp(0);
    }
    for (j = 0; j < 16; j++) {
        moby = camera_ignore_mobys_mp[j];
        if (moby != 0) {
            moby->collision = saved_collision[j];
        }
    }
}
/* localdecomp:end func_L39_0057B1C0 */
