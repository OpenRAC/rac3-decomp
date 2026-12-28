#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_blend_back_exit_mp.h"
#include "structs/globals_camera.h"
#include "structs/camera.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00572FD0 */
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 arr[1];
} CameraBlendPlayerCountersMp;
typedef struct {
    /* 0x00 */ u8 pad0[0x7E];
    /* 0x7E */ s16 ending;
    /* 0x80 */ u8 pad80[4];
    /* 0x84 */ s16 record_index;
    /* 0x86 */ u8 pad86[0x94 - 0x86];
    /* 0x94 */ s32 player;
} CameraBlendObjectViewMp;
extern struct GameCamera mp_game_cameras[];
__asm__(".extern D_L39_0024B850, 16");
extern struct LevelCamerasMp *level_cameras_mp;
extern struct MpHero *hero_local_get(s32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);

/* Leaves the camera: unless the hero's ride is in state 5 or 3, stages a 0.018 blend back to the
   previous camera, clears the player's counter in the camera's settings and restores the default
   field of view. */
void camera_blend_back_exit_mp(CameraBlendObjectViewMp *camera_object) {
    s32 player = camera_object->player;
    struct MpHero *ratchet = hero_local_get(player);
    CameraBlendPlayerCountersMp *pvars = (CameraBlendPlayerCountersMp *)level_cameras_mp[camera_object->record_index].info;
    struct GameCamera *camera;
    if (*(s32 *)&ratchet->vehicle != 0) {
        if (ratchet->vehicle_mode == 5) return;
        if (ratchet->vehicle_mode == 3) return;
    }
    camera = &mp_game_cameras[player];
    camera->blend_kind = 0;
    camera_object->ending = 2;
    camera->next_pos_rate = 0.018f;
    camera->next_rot_rate = 0.018f;
    camera->req_class = 0;
    ratchet->camera_request = 0;
    pvars->arr[player] = 0;
    camera_fov_set(player, 30, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
}
/* localdecomp:end func_L39_00572FD0 */
