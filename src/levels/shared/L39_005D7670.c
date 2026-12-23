#include "common.h"

/* localdecomp:start func_L39_005D7670 */
extern s32 func_L01_00517688(void);
extern void func_L39_006121B0(s32);
extern u8 D_L39_002435F8[8];
/* Marks the current player's health panel as disabled and releases GUI slot 7. */
void func_L39_005D7670(void) {
    D_L39_002435F8[func_L01_00517688()] = 0;
    func_L39_006121B0(7);
}
/* localdecomp:end func_L39_005D7670 */
