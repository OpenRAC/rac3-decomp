#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005FC4C0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_005FC4C0;
typedef struct {
    V_005FC4C0 pos;
    u8 pad10[0x380 - 0x10];
    V_005FC4C0 rows[3];
} CutsceneGameCamera;
typedef struct {
    V_005FC4C0 pos;
    V_005FC4C0 rot;
} Ent_005FC4C0;
typedef struct {
    u8 pad0[0x38];
    s32 idx;
    u8 pad3C[0x64 - 0x3C];
    u8 *arr;
} CutsceneScenePlayer;
typedef struct {
    u8 pad0[0xB0];
    f32 fB0;
} CutsceneViewBlock;
extern CutsceneScenePlayer scene_player_mp;
extern CutsceneViewBlock mp_view_context;
extern u8 cutscene_camera_effects_enabled_mp;
extern f32 cutscene_camera_fov_scale_mp;
extern f32 cutscene_camera_pull_back_mp;
extern CutsceneGameCamera mp_game_cameras;
extern V_005FC4C0 mp_camera_shake_channels[];
extern void view_projection_setup_mp(void);
extern void func_0013D5C0(V_005FC4C0 *);
extern void mp_sce_vu0_rot_matrix_x(V_005FC4C0 *, V_005FC4C0 *, f32);
extern void func_0013D7B0(V_005FC4C0 *, V_005FC4C0 *, f32);
extern void mp_sce_vu0_rot_matrix_z(V_005FC4C0 *, V_005FC4C0 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void camera_shake_apply(s32, void *, s32);
extern void camera_view_publish_mp(s32);

/* Sets the camera from the current 32-byte keyframe of the cutscene (position, Euler rotation,
   field of view), applying screen shake, and returns the keyframe's byte at +0xC, which is
   probably a camera cut flag. */
s32 cutscene_camera_update_mp(void) {
    V_005FC4C0 matrix[4];
    V_005FC4C0 shake_offset;
    u8 *keyframe;
    V_005FC4C0 *rot;
    s32 cut;
    f32 fov;

    keyframe = scene_player_mp.arr + scene_player_mp.idx * 32;
    rot = (V_005FC4C0 *)(keyframe + 0x10);
    cut = keyframe[0xC];
    fov = rot->w;
    mp_view_context.fB0 = fov;
    if (cutscene_camera_effects_enabled_mp != 0) {
        mp_view_context.fB0 = fov * cutscene_camera_fov_scale_mp;
    }
    view_projection_setup_mp();
    mp_game_cameras.pos = *(V_005FC4C0 *)keyframe;
    func_0013D5C0(matrix);
    mp_sce_vu0_rot_matrix_x(matrix, matrix, rot->x);
    func_0013D7B0(matrix, matrix, rot->y);
    mp_sce_vu0_rot_matrix_z(matrix, matrix, rot->z);
    mp_game_cameras.rows[0].x = -matrix[2].x;
    mp_game_cameras.rows[1].x = -matrix[0].x;
    mp_game_cameras.rows[2].x = matrix[1].x;
    mp_game_cameras.rows[0].y = -matrix[2].y;
    mp_game_cameras.rows[1].y = -matrix[0].y;
    mp_game_cameras.rows[2].y = matrix[1].y;
    mp_game_cameras.rows[0].z = -matrix[2].z;
    mp_game_cameras.rows[1].z = -matrix[0].z;
    mp_game_cameras.rows[2].z = matrix[1].z;
    if (cutscene_camera_effects_enabled_mp != 0 && cutscene_camera_pull_back_mp != 0.0f) {
        shake_offset = mp_game_cameras.rows[0];
        vec_set_length(&shake_offset, &shake_offset, cutscene_camera_pull_back_mp);
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vsub.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(mp_game_cameras.pos) : "m"(shake_offset));
    }
    camera_shake_apply(0, &mp_camera_shake_channels[0], 0);
    camera_shake_apply(0, &mp_camera_shake_channels[1], 1);
    camera_shake_apply(0, &mp_camera_shake_channels[2], 2);
    camera_view_publish_mp(0);
    return cut;
}
/* localdecomp:end func_L39_005FC4C0 */
