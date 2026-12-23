#include "common.h"

/* localdecomp:start func_L21_00338D38 */
extern u8 *D_001A73E8[];

/* Returns 1 if the moby at D_001A73E8 exists and its class is 0x1C6B, 0x1C6C or 0x1C6D. */
s32 func_L21_00338D38(void) {
    u8 *other = D_001A73E8[0];
    u8 result;
    return result = other != 0 && (u32)(*(u16 *)(other + 0xAA) - 0x1C6B) < 3;
}
/* localdecomp:end func_L21_00338D38 */
