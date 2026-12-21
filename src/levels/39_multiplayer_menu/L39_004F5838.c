#include "common.h"

/* declared by functions of L39_004F4FD8.c, which this file was cut from */
extern void func_L39_004F6A30();

/* localdecomp:start func_L39_004F5838 */
extern void func_L39_004F6A30();
/* des3_method_init_b: Calls func_L39_004F6A30 and returns 0. */
s32 func_L39_004F5838(void) {
    func_L39_004F6A30();
    return 0;
}
/* localdecomp:end func_L39_004F5838 */

/* localdecomp:start func_L39_004F5858 */
/* des3_method_const_9_b: Returns the constant 9. */
s32 func_L39_004F5858(void) {
    return 9;
}
/* localdecomp:end func_L39_004F5858 */

/* localdecomp:start func_L39_004F5860 */
/* des3_method_block_size_b: Stores 8 (the block size in bytes) in *a1 and returns 0. The first argument is unused. */
s32 func_L39_004F5860(s32 a0, s32 *size_out) {
    *size_out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F5860 */

/* localdecomp:start func_L39_004F5870 */
/* cipher_method_block_size_8: Stores 8 in *p and returns 0 (a block or size query). */
s32 func_L39_004F5870(s32 *size_out) {
    *size_out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F5870 */
