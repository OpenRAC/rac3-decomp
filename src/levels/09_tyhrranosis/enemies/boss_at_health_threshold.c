#include "common.h"
#include "names/levels/level_09.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003BD860 */
/* Returns 1 when the boss's health has fallen to the current phase threshold (a fraction of its
   maximum). */
s32 boss_at_health_threshold(void *boss) {
    s32 result;
    void *pvars;

    pvars = *(void **)((u8 *)boss + 0x68);
    result = 1;
    if (!(((*(f32 *)((u8 *)pvars + 0x30)) + 1.0f) <= ((f32) (*(s16 *)((u8 *)pvars + 0x34)) * (*(f32 *)((u8 *)pvars + 0xD4C))))) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L09_003BD860 */
