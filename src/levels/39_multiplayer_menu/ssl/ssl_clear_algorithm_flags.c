#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C4EF8 */
extern s32 ssl_algorithm_flags[];

/* ssl_clear_algorithm_flags: Reset the registered algorithm mask and return 1. */
s32 ssl_clear_algorithm_flags(void) {
    ssl_algorithm_flags[0] = 0;
    return 1;
}
/* localdecomp:end func_L39_004C4EF8 */

/* localdecomp:start func_L39_004C4F08 */
/* ssl_enable_algorithms: Add mask to the registered SSL algorithms and return 1. */
s32 ssl_enable_algorithms(s64 mask) {
    ssl_algorithm_flags[0] |= mask;
    return 1;
}
/* localdecomp:end func_L39_004C4F08 */

LINKER_REMNANT("asm/levels", func_L39_004C4F28);

/* localdecomp:start func_L39_004C4F30 */
extern s32 ssl_algorithm_flags[];

/* ssl_test_algorithms: Return the enabled algorithm bits selected by mask. */
s32 ssl_test_algorithms(s64 mask) {
    return ssl_algorithm_flags[0] & mask;
}
/* localdecomp:end func_L39_004C4F30 */
