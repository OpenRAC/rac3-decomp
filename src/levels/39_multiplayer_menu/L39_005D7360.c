#include "common.h"

/* localdecomp:start func_L39_005D7360 */
/*
 * Part of the per-player GUI setup the lobby screens run for each local player (see
 * func_L39_0067C408, screen states 5 and 9). If the flag D_001D7EE8[arg0] is set it selects GUI
 * context arg0 (func_003E82F8), sets flags 0x90000 on (gui_element_set_flags,
 * func_L01_00516AA0) and calls func_L01_00516010 on the element func_L01_00479578 finds for
 * arg0. Returns 1 if it did, else 0.
 */
extern u8 D_001D7EE8_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D7EE8_sda, 8");
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00479578(s32);
extern s32 func_L01_00516010(s32);

s32 func_L39_005D7360(s32 player) {
    if (D_001D7EE8_sda[player] != 0) {
        func_003E82F8(player);
        func_L01_00516AA0(0x90000, 1, 0);
        func_L01_00516010(func_L01_00479578(player));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005D7360 */
