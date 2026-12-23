#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_U_L39_005B25C8 */
extern s32 func_0019D650(void);

f32 rand_angle_mp_us(void) {
    return (f32)(func_0019D650() - 0x4000) * 3.1415927f * 0.00006103515625f;
}
/* localdecomp:end func_U_L39_005B25C8 */
