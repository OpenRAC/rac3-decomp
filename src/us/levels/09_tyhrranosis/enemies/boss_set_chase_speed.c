#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003BF890 (src/levels/09_tyhrranosis/L09_003BF890.c) */
#include "vu0.h"

/* localdecomp:start func_L09_003BE010 */
extern f32 func_00388800(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 hero_position_us[];
void boss_set_chase_speed(u8 *a0)
{
    f32 d = func_00388800(a0 + 0x10, hero_position_us);
    f32 lo = 0.02291666716337204f;

    if (d >= 40.0f) {
        walker_set_params(a0, 0.004999999888241291f, 0.10000000894069672f, 0.0034906587097793818f, 0.03490658849477768f);
    } else if (d <= 20.0f) {
        walker_set_params(a0, 0.004861111287027597f, lo, 0.0034906587097793818f, 0.03490658849477768f);
    } else {
        walker_set_params(a0, 0.004999999888241291f, (d - 20.0f) / 20.0f * 5.977083206176758f + lo, 0.0034906587097793818f, 0.03490658849477768f);
    }
}
/* localdecomp:end func_L09_003BE010 */
