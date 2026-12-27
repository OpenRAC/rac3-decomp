#include "common.h"
#include "names/us/levels/shared.h"

extern s32 mp_first_level_save_enabled_us __attribute__((section(".data")));
extern s16 D_001FC4E8 __attribute__((section(".data")));
extern s32 D_001D4D58_sda;
extern void level_request_mp_us(s32, s32);

/* localdecomp:start func_L39_005F9608 */
/* Sets three globals to 1 and calls `level_request_mp_us` with 1 and 1. */
void mp_l39_request_first_level_us(void) {
    D_001FC4E8 = (mp_first_level_save_enabled_us = 1);
    D_001D4D58_sda = 1;
    level_request_mp_us(1, 1);
}
/* localdecomp:end func_L39_005F9608 */
