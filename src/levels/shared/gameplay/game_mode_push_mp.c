#include "common.h"

/* localdecomp:start func_L39_005BF798 */
extern s32 D_L39_00242910;
__asm__(".extern D_L39_00242910, 16");
extern u8 D_L39_002428F8[] __attribute__((section(".sdata")));
extern s32 D_L39_0024C130[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C130, 32");
extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern s32 D_001D7D10_sda;
extern s32 D_001D7D14_sda;
extern s32 D_001D7D18_sda;
extern s32 D_001D7D1C_sda;

/* Asks for a change of game mode. Returns 0 if accepted, -1 while another change is pending, -2
   when pushing onto a full stack of 8 and -3 for a barred mode. With push set, the current mode
   is stacked for func_L39_005BF840. */
s32 func_L39_005BF798(s32 mode, s32 push, s32 arg, s32 arg2, s8 *done_flag) {
    s32 result;
    s32 barred;

    if (done_flag != 0) {
        *done_flag = 0;
    }
    result = (D_L39_00242910 == -2) ? 0 : -1;
    if (push == 1 && D_001D7D18_sda >= 8) {
        result = -2;
    }
    barred = (mode >= 0) ? D_L39_002428F8[mode] : 0;
    if (barred != 0) {
        result = -3;
    }
    if (result == 0) {
        D_L39_00242910 = mode;
        D_001D7D10_sda = arg;
        D_001D7D14_sda = arg2;
        D_001D7D1C_sda = (s32)done_flag;
        if (push == 1) {
            D_L39_0024C130[D_001D7D18_sda++] = D_L39_00241128;
        }
    }
    return result;
}
/* localdecomp:end func_L39_005BF798 */

/* localdecomp:start func_L39_005BF840 */
extern s32 D_L39_00242910;
__asm__(".extern D_L39_00242910, 16");
extern s32 D_L39_0024C130[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C130, 32");
extern s32 D_001D7D10_sda;
extern s32 D_001D7D14_sda;
extern s32 D_001D7D18_sda;
extern s32 D_001D7D1C_sda;

/* Asks to return to the mode on top of the stack, passing two arguments. Returns 1 if a change
   is already pending or the stack is empty, otherwise 0. */
s32 func_L39_005BF840(s32 arg, s32 arg2) {
    s32 failed;

    if (D_L39_00242910 != -2) {
        failed = 1;
    } else {
        failed = 0;
    }
    if (D_001D7D18_sda == 0) {
        failed = 1;
    }
    if (failed == 0) {
        D_001D7D10_sda = arg;
        D_001D7D14_sda = arg2;
        D_L39_00242910 = D_L39_0024C130[--D_001D7D18_sda];
        D_001D7D1C_sda = 0;
    }
    return failed;
}
/* localdecomp:end func_L39_005BF840 */
