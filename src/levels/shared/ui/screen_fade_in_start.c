#include "common.h"

/* localdecomp:start func_L01_003F5498 */
typedef struct { char pad[0x128]; float f128; int f12c; char pad2[0x460 - 0x130]; } E_003F5498;
extern float D_L01_001DF950_003F5498[2];
extern E_003F5498 D_L01_001E2A40_003F5498[];

/* Sets the player's fade level (D_L01_001DF950) to 1, stores 1 / frames as its rate at camera
   +0x128 and clears +0x12C; probably starts a fade from black that lasts that many frames. */
void func_L01_003F5498(int player, float frames)
{
    E_003F5498 *camera = D_L01_001E2A40_003F5498 + player;
    float *level = D_L01_001DF950_003F5498 + player;
    float rate = 1.0f / frames;
    *level = 1.0f;
    camera->f12c = 0;
    camera->f128 = rate;
}
/* localdecomp:end func_L01_003F5498 */
