#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00572FD0 */
typedef struct { u8 pad0[0x24C]; s32 requested_class; u8 pad250[0x2A3 - 0x250]; u8 blend_kind; u8 pad2A4[0x2B8 - 0x2A4]; f32 next_rot_rate; u8 pad2BC[0x2C8 - 0x2BC]; f32 next_pos_rate; u8 pad2CC[0x460 - 0x2CC]; } CameraBlendViewSlotMp;
typedef struct { u8 pad0[0x20]; s32 arr[1]; } CameraBlendPlayerCountersMp;
typedef struct { u8 pad0[0x1C]; CameraBlendPlayerCountersMp *info; } CameraBlendRecordMp;
typedef struct { u8 pad0[0x2450]; s32 f2450; u8 pad2454[0x2528 - 0x2454]; s32 f2528; u8 pad252C[0x254C - 0x252C]; s32 f254C; } CameraBlendHeroViewMp;
typedef struct { u8 pad0[0x7E]; s16 ending; u8 pad80[4]; s16 record_index; u8 pad86[0x94 - 0x86]; s32 player; } CameraBlendObjectViewMp;
extern CameraBlendViewSlotMp mp_game_cameras[];
__asm__(".extern D_L39_0024B850, 16");
extern CameraBlendRecordMp *level_cameras_mp;
extern CameraBlendHeroViewMp *hero_local_get(s32);
extern void func_L39_005789E0(s32, s32, s32, f32, f32, f32, f32);

/* Leaves the camera: unless the hero's ride is in state 5 or 3, stages a 0.018 blend back to the
   previous camera, clears the player's counter in the camera's settings and restores the default
   field of view. */
void camera_blend_back_exit_mp(CameraBlendObjectViewMp *camera_object) {
    s32 player = camera_object->player;
    CameraBlendHeroViewMp *ratchet = hero_local_get(player);
    CameraBlendPlayerCountersMp *pvars = level_cameras_mp[camera_object->record_index].info;
    CameraBlendViewSlotMp *camera;
    if (ratchet->f2528 != 0) {
        if (ratchet->f254C == 5) return;
        if (ratchet->f254C == 3) return;
    }
    camera = &mp_game_cameras[player];
    camera->blend_kind = 0;
    camera_object->ending = 2;
    camera->next_pos_rate = 0.018f;
    camera->next_rot_rate = 0.018f;
    camera->requested_class = 0;
    ratchet->f2450 = 0;
    pvars->arr[player] = 0;
    func_L39_005789E0(player, 30, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
}
/* localdecomp:end func_L39_00572FD0 */
