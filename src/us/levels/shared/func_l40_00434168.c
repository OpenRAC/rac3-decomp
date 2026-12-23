#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L40_00434168 */
extern s32 D_001A5FC0 __attribute__((section(".data")));
extern s32 consistency_check_config_us __attribute__((section(".data")));
extern void func_003BD360(u8 *);
extern s32 moby_make_guber(u8 *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* In state 0, removes the moby when D_001A5FC0 is nonzero or `consistency_check_config_us` is zero; otherwise calls
 * `moby_make_guber`, sets its flag byte and two data fields and moves it to state 1. */
void func_L40_00434168(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 104);
    if (a0[32] == 0) {
        if (D_001A5FC0 != 0 || consistency_check_config_us == 0) {
            func_003BD360(a0);
        } else {
            moby_make_guber(a0, -1, 1);
            a0[48] = 16;
            *(s16 *)(p + 30) = 160;
            *(s16 *)(p + 28) = -3;
            moby_set_state(a0, 1, -1);
        }
    }
}
/* localdecomp:end func_L40_00434168 */
