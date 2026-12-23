#include "common.h"

/* localdecomp:start func_L39_004C4EF8 */
extern s32 D_L39_00465100[];

/* ssl_clear_algorithm_flags: Reset the registered algorithm mask and return 1. */
s32 func_L39_004C4EF8(void) {
    D_L39_00465100[0] = 0;
    return 1;
}
/* localdecomp:end func_L39_004C4EF8 */

/* localdecomp:start func_L39_004C4F08 */
/* ssl_enable_algorithms: Add mask to the registered SSL algorithms and return 1. */
s32 func_L39_004C4F08(s64 mask) {
    D_L39_00465100[0] |= mask;
    return 1;
}
/* localdecomp:end func_L39_004C4F08 */

LINKER_REMNANT("asm/levels", func_L39_004C4F28);

/* localdecomp:start func_L39_004C4F30 */
extern s32 D_L39_00465100[];

/* ssl_test_algorithms: Return the enabled algorithm bits selected by mask. */
s32 func_L39_004C4F30(s64 mask) {
    return D_L39_00465100[0] & mask;
}
/* localdecomp:end func_L39_004C4F30 */
