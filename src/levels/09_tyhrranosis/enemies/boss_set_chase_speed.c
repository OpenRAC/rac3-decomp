#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BF890 */
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern u8 D_001A4C60[];
/* Sets the boss's walker speed from its distance to the hero, with separate settings under 20
   units, between 20 and 40, and beyond. */
void func_L09_003BF890(u8 *boss)
{
    f32 distance = func_0038CF38(boss + 0x10, D_001A4C60);
    f32 base_speed = 0.0275000017f;

    if (distance >= 40.0f) {
        func_L01_0045BD78(boss, 0.0072000003f, 0.120000005f, 0.0050265486f, 0.041887905f);
    } else if (distance <= 20.0f) {
        func_L01_0045BD78(boss, 0.007f, base_speed, 0.0050265486f, 0.041887905f);
    } else {
        func_L01_0045BD78(boss, 0.0072000003f, (distance - 20.0f) / 20.0f * 5.9725f + base_speed, 0.0050265486f, 0.041887905f);
    }
}
/* localdecomp:end func_L09_003BF890 */
