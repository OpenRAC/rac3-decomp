#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_l39_follow_update_mp.h"
#include "structs/globals_movie.h"
#include "structs/camera_types.h"
#include "structs/mp_hero.h"
#include "structs/camera.h"

/* localdecomp:start func_L39_0056F368 */
#include "vu0.h"

typedef struct {
    vu0_q pos;
    u8 pad10[0x30];
    vu0_q pos2;
    u8 pad50[0x20];
    u8 *pvars;
    u8 pad74[0x20];
    s32 player;
    f32 platform_z;
} CameraL39FollowUpdateMpFollowCameraObject;


extern struct MpPlayerSettings mp_player_settings;
extern s32 net_camera_speeds[][8];
extern f32 D_L39_00242398_0056F368[] __attribute__((section(".sdata")));
extern struct GameCamera mp_game_cameras[];
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC_0056F368, 16");
extern s32 camera_tilted_up_frames_mp;
__asm__(".extern D_L39_0024B680_0056F368, 4");
extern f32 D_L39_0024B684_0056F368;
__asm__(".extern D_L39_0024B684_0056F368, 4");
extern f32 D_L39_0024B6EC_0056F368;
__asm__(".extern D_L39_0024B6EC_0056F368, 4");

extern void matrix_rotation_to_quaternion(void *, CameraL39FollowUpdateMpFollowCameraObject *);
extern u8 *hero_local_get(s32);
extern f32 angle_add(f32, f32);
extern void camera_platform_ride(CameraL39FollowUpdateMpFollowCameraObject *, void *);
extern void camera_follow_settings_mp(CameraL39FollowUpdateMpFollowCameraObject *);
extern void camera_follow_update_mp(CameraL39FollowUpdateMpFollowCameraObject *);
extern void camera_follow_arm_update(CameraL39FollowUpdateMpFollowCameraObject *);
extern void camera_end_of_frame(CameraL39FollowUpdateMpFollowCameraObject *);
extern void quat_nlerp_shortest(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void copy_matrix_rows3(CameraL39FollowUpdateMpFollowCameraObject *, void *);

/* Per-frame update of the follow camera: looks up the player's camera speed setting, moves the
   camera's platform height towards the carry height by a limited step, runs the follow-camera
   stages, then eases the orientation from the old one while a blend counter is running. */
void camera_l39_follow_update_mp(CameraL39FollowUpdateMpFollowCameraObject *camera_object)
{
    vu0_v4 start_rotation;
    vu0_v4 blended_rotation;
    vu0_v4 end_rotation;
    vu0_v4 ride_move;
    vu0_v4 carry;
    vu0_v4 *src;
    f32 blend_matrix[16];
    u8 *blend_data;
    s32 hero_index;
    f32 height_step;
    f32 f;

    blend_data = camera_object->pvars + 0x60;
    matrix_rotation_to_quaternion(&start_rotation, camera_object);
    hero_index = ((struct MpHero *)hero_local_get(camera_object->player))->player_index;
    D_L39_00242398_0056F368[camera_object->player] =
        ((f32)net_camera_speeds[mp_player_settings.time[hero_index]][hero_index] / 100.0f) * 0.0567232035f + 0.021816615f;
    src = &*(vu0_v4 *)&mp_game_cameras[camera_object->player].hero_carry.x;
    carry = *src;
    height_step = carry.z - camera_object->platform_z;
    if (height_step > 0.0f) {
        if (height_step > D_L39_0024B6EC_0056F368 * 0.0200000014f) {
            height_step = D_L39_0024B6EC_0056F368 * 0.0200000014f;
        }
    } else if (height_step < 0.0f) {
        if (height_step < -(D_L39_0024B6EC_0056F368 * 0.0200000014f)) {
            height_step = -(D_L39_0024B6EC_0056F368 * 0.0200000014f);
        }
    }
    camera_object->platform_z = camera_object->platform_z + height_step;
    if (carry.z == 0.0f) {
        if (fabsf(camera_object->platform_z) <= D_L39_0024B6EC_0056F368 * 0.0200000014f) {
            camera_object->platform_z = 0.0f;
        }
    }
    carry.z = camera_object->platform_z;
    vec_add_ab(&ride_move, &carry, &mp_game_cameras[camera_object->player].unk_410);
    f = mp_game_cameras[camera_object->player].hero_carry.w;
    if (non_flat_gravity_mp != 0) {
        f = 0.0f;
    }
    ride_move.w = angle_add(f, mp_game_cameras[camera_object->player].unk_410.w);
    camera_platform_ride(camera_object, &ride_move);
    camera_follow_settings_mp(camera_object);
    camera_follow_update_mp(camera_object);
    camera_follow_arm_update(camera_object);
    camera_end_of_frame(camera_object);
    if ((s8)blend_data[0x10F] > 0) {
        blend_data[0x10F]--;
        matrix_rotation_to_quaternion(&end_rotation, camera_object);
        quat_nlerp_shortest(&blended_rotation, &start_rotation, &end_rotation,
            D_L39_0024B684_0056F368 + (1.0f - D_L39_0024B684_0056F368) * (1.0f - (f32)(s8)blend_data[0x10F] / (f32)camera_tilted_up_frames_mp));
        mat4_from_quat_frontbin(&blended_rotation, blend_matrix);
        copy_matrix_rows3(camera_object, blend_matrix);
        camera_object->pos2 = camera_object->pos;
    } else {
        blend_data[0x10E] = 0;
    }
}
/* localdecomp:end func_L39_0056F368 */
