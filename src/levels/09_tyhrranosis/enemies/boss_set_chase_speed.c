#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BF890 */
extern f32 vec_distance_xy(void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 hero_position[];
/* Sets the boss's walker speed from its distance to the hero, with separate settings under 20
   units, between 20 and 40, and beyond. */
void boss_set_chase_speed(u8 *boss)
{
    f32 distance = vec_distance_xy(boss + 0x10, hero_position);
    f32 base_speed = 0.0275000017f;

    if (distance >= 40.0f) {
        walker_set_params(boss, 0.0072000003f, 0.120000005f, 0.0050265486f, 0.041887905f);
    } else if (distance <= 20.0f) {
        walker_set_params(boss, 0.007f, base_speed, 0.0050265486f, 0.041887905f);
    } else {
        walker_set_params(boss, 0.0072000003f, (distance - 20.0f) / 20.0f * 5.9725f + base_speed, 0.0050265486f, 0.041887905f);
    }
}
/* localdecomp:end func_L09_003BF890 */
