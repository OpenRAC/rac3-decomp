#include "common.h"

/* localdecomp:start func_L39_004F57A0 */
extern void func_L39_004F6A30();

/* des3_method_init_a: Calls func_L39_004F6A30 and returns 0. */
s32 func_L39_004F57A0(void) {
    func_L39_004F6A30();
    return 0;
}
/* localdecomp:end func_L39_004F57A0 */

/* localdecomp:start func_L39_004F57C0 */
/* des3_method_const_9_a: Returns the constant 9. */
s32 func_L39_004F57C0(void) {
    return 9;
}
/* localdecomp:end func_L39_004F57C0 */

/* localdecomp:start func_L39_004F57C8 */
/* des3_method_block_size_a: Stores 8 (the block size in bytes) in *out and returns 0. The first argument is unused. */
s32 func_L39_004F57C8(void *arg0, s32 *out) {
    *out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F57C8 */

/* localdecomp:start func_L39_004F57D8 */
/* des3_method_schedule_size_b: Stores 0x180 (three DES key schedules) in *out and returns 0. */
s32 func_L39_004F57D8(s32 *out) {
    *out = 0x180;
    return 0;
}
/* localdecomp:end func_L39_004F57D8 */
