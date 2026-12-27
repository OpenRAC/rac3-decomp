#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"


/* localdecomp:start func_L39_004FC318 */
/*
 * Trims a big number: drops leading zero words so the top word is non-zero (or the length is 0).
 * Parameter p is the big number.
 */
void bn_fix_top(void *bn) {
    BigNumTopView *a = bn;
    s32 top = a->top;
    if (top > 0) {
        unsigned long *ptr = &a->unk_00[top - 1];
        if (*ptr-- == 0) {
            while ((a->top = top - 1) > 0 && *ptr-- == 0) {
                top = a->top;
            }
        }
    }
}
/* localdecomp:end func_L39_004FC318 */
