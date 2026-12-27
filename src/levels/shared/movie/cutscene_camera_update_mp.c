#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_movie.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_005FC4C0 */
extern struct ScenePlayerMp scene_player_mp;
extern struct MpViewContext mp_view_context;
extern u8 cutscene_camera_effects_enabled_mp;
extern f32 cutscene_camera_fov_scale_mp;
extern f32 cutscene_camera_pull_back_mp;
extern struct GameCamera mp_game_cameras;
extern vu0_v4 mp_camera_shake_channels[];
extern void view_projection_setup_mp(void);
extern void func_0013D5C0(vu0_v4 *);
extern void mp_sce_vu0_rot_matrix_x(vu0_v4 *, vu0_v4 *, f32);
extern void func_0013D7B0(vu0_v4 *, vu0_v4 *, f32);
extern void mp_sce_vu0_rot_matrix_z(vu0_v4 *, vu0_v4 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void camera_shake_apply(s32, void *, s32);
extern void camera_view_publish_mp(s32);

/*
 * Sets the camera from the current 32-byte keyframe of the cutscene (position, Euler rotation,
 * field of view), applying screen shake, and returns the keyframe's byte, which is probably a
 * camera cut flag.
 */
s32 cutscene_camera_update_mp(void) {
    vu0_v4 matrix[4];
    vu0_v4 shake_offset;
    u8 *keyframe;
    vu0_v4 *rot;
    s32 cut;
    f32 fov;

    keyframe = scene_player_mp.arr + scene_player_mp.chunk_frame * 32;
    rot = (vu0_v4 *)(keyframe + 0x10);
    cut = keyframe[0xC];
    fov = rot->w;
    mp_view_context.unk_B0 = fov;
    if (cutscene_camera_effects_enabled_mp != 0) {
        mp_view_context.unk_B0 = fov * cutscene_camera_fov_scale_mp;
    }
    view_projection_setup_mp();
    *(vu0_v4 *)&mp_game_cameras.position.x = *(vu0_v4 *)keyframe;
    func_0013D5C0(matrix);
    mp_sce_vu0_rot_matrix_x(matrix, matrix, rot->x);
    func_0013D7B0(matrix, matrix, rot->y);
    mp_sce_vu0_rot_matrix_z(matrix, matrix, rot->z);
    mp_game_cameras.forward.x = -matrix[2].x;
    mp_game_cameras.left.x = -matrix[0].x;
    mp_game_cameras.up.x = matrix[1].x;
    mp_game_cameras.forward.y = -matrix[2].y;
    mp_game_cameras.left.y = -matrix[0].y;
    mp_game_cameras.up.y = matrix[1].y;
    mp_game_cameras.forward.z = -matrix[2].z;
    mp_game_cameras.left.z = -matrix[0].z;
    mp_game_cameras.up.z = matrix[1].z;
    if (cutscene_camera_effects_enabled_mp != 0 && cutscene_camera_pull_back_mp != 0.0f) {
        shake_offset = *(vu0_v4 *)&mp_game_cameras.forward.x;
        vec_set_length(&shake_offset, &shake_offset, cutscene_camera_pull_back_mp);
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(*(vu0_v4 *)&mp_game_cameras.position.x) : "m"(shake_offset));
    }
    camera_shake_apply(0, &mp_camera_shake_channels[0], 0);
    camera_shake_apply(0, &mp_camera_shake_channels[1], 1);
    camera_shake_apply(0, &mp_camera_shake_channels[2], 2);
    camera_view_publish_mp(0);
    return cut;
}
/* localdecomp:end func_L39_005FC4C0 */
