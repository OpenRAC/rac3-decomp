#include "common.h"

/* localdecomp:start func_L39_0060AA28 */
void func_0011E718(void *, s32);
extern u8 D_L39_00245800[];

/* MPEG error callback: prints the error message and returns 1. */
s32 func_L39_0060AA28(s32 mpeg, void *error_data) {
    func_0011E718(D_L39_00245800, (*(s32 *)((u8 *)error_data + 4)));
    return 1;
}
/* localdecomp:end func_L39_0060AA28 */
