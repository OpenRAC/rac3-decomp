#include "common.h"

/* localdecomp:start func_L30_00359980 */
extern u8 *D_L30_001DF71C;
extern u32 D_00142BC8[];
extern u8 D_L30_001E8DC0[];
extern void func_L01_00456230(void *, s32);
extern void func_00392B20(void *, s32);
extern s32 func_00392C78(void *);

/* Level 35 start-up: triggers the moby named at the start of pvars if there is one, then plays
   the level's opening scene unless its seen bit is already set. */
s32 func_L30_00359980(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 0x68);
    s32 moby_index = *(s32 *)vars;

    if (moby_index != -1) {
        func_L01_00456230(D_L30_001DF71C + (moby_index << 8), 1);
    }
    if (!(D_00142BC8[0] & 0x200)) {
        func_00392B20(D_L30_001E8DC0, 41);
        moby_index = func_00392C78(D_L30_001E8DC0);
        *(s32 *)(vars + 0xD4) = 1;
        return moby_index;
    }
}
/* localdecomp:end func_L30_00359980 */
