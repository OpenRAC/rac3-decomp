#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F57A0 */
extern void des3_crypt_block();

/* des3_method_init_a: Calls `des3_crypt_block` and returns 0. */
s32 des3_method_init_a(void) {
    des3_crypt_block();
    return 0;
}
/* localdecomp:end func_L39_004F57A0 */

/* localdecomp:start func_L39_004F57C0 */
/* des3_method_const_9_a: Returns the constant 9. */
s32 des3_method_const_9_a(void) {
    return 9;
}
/* localdecomp:end func_L39_004F57C0 */

/* localdecomp:start func_L39_004F57C8 */
/* des3_method_block_size_a: Stores 8 (the block size in bytes) in *out and returns 0. The first argument is unused. */
s32 des3_method_block_size_a(void *arg0, s32 *out) {
    *out = 8;
    return 0;
}
/* localdecomp:end func_L39_004F57C8 */

/* localdecomp:start func_L39_004F57D8 */
/* des3_method_schedule_size_b: Stores 0x180 (three DES key schedules) in *out and returns 0. */
s32 des3_method_schedule_size_b(s32 *out) {
    *out = 0x180;
    return 0;
}
/* localdecomp:end func_L39_004F57D8 */
