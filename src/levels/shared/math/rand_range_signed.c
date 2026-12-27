#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00443A18 */
extern s32 random_next(void);
/* Returns a uniform random float in [a, b), negated half the time. */
f32 rand_range_signed(f32 a, f32 b) {
    s32 roll = random_next();
    f32 value = a + (f32)roll * (b - a) * (1.0f / 32768.0f);
    if (roll & 1) {
        value = -value;
    }
    return value;
}
/* localdecomp:end func_L01_00443A18 */
