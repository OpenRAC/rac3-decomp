#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00508448 */
/* alg_get_word: Copies a word: *arg1 = *arg0. Returns 0.
 * Parameters: arg0 the source, arg1 the destination. */
s32 alg_get_word(s32 *src, s32 *dst) {
    *dst = *src;
    return 0;
}
/* localdecomp:end func_L39_00508448 */

/* localdecomp:start func_L39_00508458 */
void rsa_public_key_free(void);

/* alg_set_default_hook: Stores the function `rsa_public_key_free` at +8 of a record and returns 0.
 * Parameter arg0 is the record. */
s32 alg_set_default_hook(void *rec) {
    *(void **)((u8 *)rec + 8) = rsa_public_key_free;
    return 0;
}
/* localdecomp:end func_L39_00508458 */
