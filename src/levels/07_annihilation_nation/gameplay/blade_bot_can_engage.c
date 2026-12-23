#include "common.h"

/* localdecomp:start func_L07_003CEC48 */
extern s32 D_L07_001DF41C;
s32 func_L07_003BAC58(s32);
s32 func_L07_003BADA8(void);

/* Returns 1 if the robot may engage: its walker flag at 0x144 is 1 and the optional mobys or
   groups it waits for allow it. */
s32 func_L07_003CEC48(void *moby) {
    void *vars;
    s32 link;

    vars = *(void **)((u8 *)moby + 0x68);
    if (*(s16 *)((u8 *)vars + 0x144) != 1) {
        return 0;
    }
    link = *(s32 *)((u8 *)vars + 0x420);
    if (link != -1) {
        if (func_L07_003BAC58(D_L07_001DF41C + (link << 8)) == 0) {
            return 0;
        }
    }
    link = *(s32 *)((u8 *)vars + 0x424);
    if (link != -1) {
        if (func_L07_003BADA8() == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003CEC48 */

/* localdecomp:start func_L07_003CECD0 */
extern f32 D_L07_001DE720_sda;
__asm__(".extern D_L07_001DE720_sda, 4");

/* Returns the byte value b moved toward a by the fraction D_L07_001DE720. */
s32 func_L07_003CECD0(u8 target, u8 base) {
    if (target > base) {
        return (s32)((f32)base + D_L07_001DE720_sda * (f32)(target - base)) & 0xFF;
    }
    return (s32)((f32)base - D_L07_001DE720_sda * (f32)(base - target)) & 0xFF;
}
/* localdecomp:end func_L07_003CECD0 */
