#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/level_11.h"

/* localdecomp:start func_L11_003C3650 */
typedef struct { u8 pad0[0x50]; u8 *object; u8 pad54[0x40C]; } LateralSpringGameCamera;
extern LateralSpringGameCamera game_cameras[];
/* Sets the follow camera's lateral spring for a player, probably its gain and damping; a zero
   leaves that value unchanged. Only acts while the follow camera is current. */
void func_L11_003C3650(s32 player, f32 gain, f32 damping) {
    LateralSpringGameCamera *camera = (LateralSpringGameCamera *)((u8 *)game_cameras + player * 0x460);
    u8 *camera_obj = camera->object;
    if (*(s16 *)(camera_obj + 0x86) == 0) {
        u8 *spring = *(u8 **)(camera_obj + 0x70) + 0x20;
        if (gain != 0.0f) {
            *(f32 *)(spring + 0x1C) = gain;
        }
        if (damping != 0.0f) {
            *(f32 *)(spring + 0x20) = damping;
        }
    }
}
/* localdecomp:end func_L11_003C3650 */
