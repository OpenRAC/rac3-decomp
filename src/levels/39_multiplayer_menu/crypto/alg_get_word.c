#include "common.h"

/* localdecomp:start func_L39_00508448 */
/* alg_get_word: Copies a word: *arg1 = *arg0. Returns 0.
 * Parameters: arg0 the source, arg1 the destination. */
s32 func_L39_00508448(s32 *src, s32 *dst) {
    *dst = *src;
    return 0;
}
/* localdecomp:end func_L39_00508448 */

/* localdecomp:start func_L39_00508458 */
void func_L39_005094F8(void);

/* alg_set_default_hook: Stores the function func_L39_005094F8 at +8 of a record and returns 0.
 * Parameter arg0 is the record. */
s32 func_L39_00508458(void *rec) {
    *(void **)((u8 *)rec + 8) = func_L39_005094F8;
    return 0;
}
/* localdecomp:end func_L39_00508458 */
