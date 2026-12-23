#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BigNumTopView;

/* localdecomp:start func_L39_004FC318 */
/* bn_fix_top: Trims a big number: drops leading zero words so the top word is non-zero (or the length is 0).
 * Parameter p is the big number. */
void bn_fix_top(void *bn) {
    BigNumTopView *a = bn;
    s32 top = a->f4;
    if (top > 0) {
        unsigned long *ptr = &a->f0[top - 1];
        if (*ptr-- == 0) {
            while ((a->f4 = top - 1) > 0 && *ptr-- == 0) {
                top = a->f4;
            }
        }
    }
}
/* localdecomp:end func_L39_004FC318 */
