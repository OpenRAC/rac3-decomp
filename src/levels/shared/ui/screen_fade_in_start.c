#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/variants/levels/shared/ui/screen_fade_in_start.h"

/* localdecomp:start func_L01_003F5498 */
typedef struct { char pad[0x128]; float f128; int f12c; char pad2[0x460 - 0x130]; } CameraFadeRecord;
extern float screen_fade_level[2];
extern CameraFadeRecord camera_transform[];

/* Sets the player's fade level (`screen_fade_level`) to 1, stores 1 / frames as its rate at camera
   +0x128 and clears +0x12C; probably starts a fade from black that lasts that many frames. */
void screen_fade_in_start(int player, float frames)
{
    CameraFadeRecord *camera = camera_transform + player;
    float *level = screen_fade_level + player;
    float rate = 1.0f / frames;
    *level = 1.0f;
    camera->f12c = 0;
    camera->f128 = rate;
}
/* localdecomp:end func_L01_003F5498 */
