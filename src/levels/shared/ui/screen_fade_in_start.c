#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/screen_fade_in_start.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003F5498 */
extern float screen_fade_level[2];
extern struct CameraTransform camera_transform[];

/* Sets the player's fade level (`screen_fade_level`) to 1, stores 1 / frames as its rate at camera
   +0x128 and clears +0x12C; probably starts a fade from black that lasts that many frames. */
void screen_fade_in_start(int player, float frames)
{
    struct CameraTransform *camera = camera_transform + player;
    float *level = screen_fade_level + player;
    float rate = 1.0f / frames;
    *level = 1.0f;
    *(s32 *)&camera->unk_12C = 0;
    camera->rate = rate;
}
/* localdecomp:end func_L01_003F5498 */
