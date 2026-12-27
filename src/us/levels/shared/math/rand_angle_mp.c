#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_U_L39_005B25C8 */
extern s32 mp_rand_us(void);

/* Returns a random angle in radians from -pi up to pi. */
f32 rand_angle_mp_us(void) {
    return (f32)(mp_rand_us() - 0x4000) * 3.1415927f * 0.00006103515625f;
}
/* localdecomp:end func_U_L39_005B25C8 */
