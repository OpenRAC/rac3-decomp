#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_l39_follow_update_mp.h"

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
} MpFollowCameraObject;

typedef struct {
    u8 pad0[0x1C0];
    vu0_v4 unk1C0;
    u8 pad1D0[0x410 - 0x1D0];
    vu0_v4 unk410;
    u8 pad420[0x460 - 0x420];
} MpFollowCameraCarryView;

typedef struct {
    u8 pad0[0xA4];
    u8 unkA4[1];
} CameraSpeedSelections;

extern CameraSpeedSelections mp_player_settings;
extern s32 net_camera_speeds[][8];
extern f32 D_L39_00242398_0056F368[] __attribute__((section(".sdata")));
extern MpFollowCameraCarryView mp_game_cameras[];
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC_0056F368, 16");
extern s32 camera_tilted_up_frames_mp;
__asm__(".extern D_L39_0024B680_0056F368, 4");
extern f32 D_L39_0024B684_0056F368;
__asm__(".extern D_L39_0024B684_0056F368, 4");
extern f32 D_L39_0024B6EC_0056F368;
__asm__(".extern D_L39_0024B6EC_0056F368, 4");

extern void func_L39_005B8170_0056F368(void *, MpFollowCameraObject *);
extern u8 *hero_local_get(s32);
extern f32 func_L39_005914C8_0056F368(f32, f32);
extern void func_L39_00569510_0056F368(MpFollowCameraObject *, void *);
extern void camera_follow_settings_mp(MpFollowCameraObject *);
extern void camera_follow_update_mp(MpFollowCameraObject *);
extern void func_L39_0056F300_0056F368(MpFollowCameraObject *);
extern void func_L39_0056ADB0_0056F368(MpFollowCameraObject *);
extern void func_L39_005910D8_0056F368(void *, void *, void *, f32);
extern void func_L39_00591240_0056F368(void *, void *);
extern void func_L39_00590F60_0056F368(MpFollowCameraObject *, void *);

/* Per-frame update of the follow camera: looks up the player's camera speed setting, moves the
   camera's platform height towards the carry height by a limited step, runs the follow-camera
   stages, then eases the orientation from the old one while a blend counter is running. */
void camera_l39_follow_update_mp(MpFollowCameraObject *camera_object)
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
    func_L39_005B8170_0056F368(&start_rotation, camera_object);
    hero_index = *(s32 *)(hero_local_get(camera_object->player) + 0x2544);
    D_L39_00242398_0056F368[camera_object->player] =
        ((f32)net_camera_speeds[mp_player_settings.unkA4[hero_index]][hero_index] / 100.0f) * 0.0567232035f + 0.021816615f;
    src = &mp_game_cameras[camera_object->player].unk1C0;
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
    vec_add_ab(&ride_move, &carry, &mp_game_cameras[camera_object->player].unk410);
    f = mp_game_cameras[camera_object->player].unk1C0.w;
    if (non_flat_gravity_mp != 0) {
        f = 0.0f;
    }
    ride_move.w = func_L39_005914C8_0056F368(f, mp_game_cameras[camera_object->player].unk410.w);
    func_L39_00569510_0056F368(camera_object, &ride_move);
    camera_follow_settings_mp(camera_object);
    camera_follow_update_mp(camera_object);
    func_L39_0056F300_0056F368(camera_object);
    func_L39_0056ADB0_0056F368(camera_object);
    if ((s8)blend_data[0x10F] > 0) {
        blend_data[0x10F]--;
        func_L39_005B8170_0056F368(&end_rotation, camera_object);
        func_L39_005910D8_0056F368(&blended_rotation, &start_rotation, &end_rotation,
            D_L39_0024B684_0056F368 + (1.0f - D_L39_0024B684_0056F368) * (1.0f - (f32)(s8)blend_data[0x10F] / (f32)camera_tilted_up_frames_mp));
        func_L39_00591240_0056F368(&blended_rotation, blend_matrix);
        func_L39_00590F60_0056F368(camera_object, blend_matrix);
        camera_object->pos2 = camera_object->pos;
    } else {
        blend_data[0x10E] = 0;
    }
}
/* localdecomp:end func_L39_0056F368 */
