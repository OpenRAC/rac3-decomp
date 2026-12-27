#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/level_11.h"
#include "structs/camera.h"
#include "structs/obani_moons_records.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L11_003C3650 */
extern struct GameCameras game_cameras[];
/* Sets the follow camera's lateral spring for a player, probably its gain and damping; a zero
   leaves that value unchanged. Only acts while the follow camera is current. */
void follow_camera_set_lateral_spring(s32 player, f32 gain, f32 damping) {
    struct GameCameras *camera = ((u8 *)game_cameras + player * 0x460);
    struct CameraUpdate *camera_obj = camera->object;
    if (camera_obj->class == 0) {
        struct FollowCameraSetLateralSpring *spring = ((u8 *)camera_obj->follow_block) + 0x20;
        if (gain != 0.0f) {
            spring->unk_1C = gain;
        }
        if (damping != 0.0f) {
            spring->damping = damping;
        }
    }
}
/* localdecomp:end func_L11_003C3650 */
