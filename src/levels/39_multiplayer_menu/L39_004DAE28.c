#include "common.h"

/* localdecomp:start func_L39_004DAE28 */
extern long func_L39_004DAE48_004DAE28(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/* from rac4-decomp's func_L00_00516C28, renamed */
/* bio_int_ctrl: Pass number by address with command and value to the control method of bio. */
void func_L39_004DAE28(s32 bio, s32 command, s32 value, s32 number) {
    s32 argument = number;
    func_L39_004DAE48_004DAE28(bio, command, value, &argument);
}
/* localdecomp:end func_L39_004DAE28 */
