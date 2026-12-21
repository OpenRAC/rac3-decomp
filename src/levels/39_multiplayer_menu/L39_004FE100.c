#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* localdecomp:start func_L39_004FE100 */
/* 64-bit multi-precision subtract with borrow, 4x unrolled, returns final borrow */
/* bn_sub_words: r[i] = a[i] - b[i] - borrow over n digits (here d, a, b, n). Returns the final borrow.
 * Parameters: d result, a, b, n. */
unsigned long func_L39_004FE100(unsigned long *r, unsigned long *a, unsigned long *b, s32 n) {
    unsigned long borrow = 0;
    unsigned long ai;
    unsigned long bi;

    if (n <= 0) {
        return 0;
    }
    {
        for (;;) {
            ai = a[0];
            bi = b[0];
            r[0] = ai - bi - borrow;
            if (ai != bi) {
                borrow = ai < bi;
            }
            if (--n <= 0) break;

            ai = a[1];
            bi = b[1];
            r[1] = ai - bi - borrow;
            if (ai != bi) {
                borrow = ai < bi;
            }
            if (--n <= 0) break;

            ai = a[2];
            bi = b[2];
            r[2] = ai - bi - borrow;
            if (ai != bi) {
                borrow = ai < bi;
            }
            if (--n <= 0) break;

            ai = a[3];
            bi = b[3];
            r[3] = ai - bi - borrow;
            if (ai != bi) {
                borrow = ai < bi;
            }
            if (--n <= 0) break;

            a += 4;
            b += 4;
            r += 4;
        }
    }
    return borrow;
}
/* localdecomp:end func_L39_004FE100 */

LINKER_REMNANT("asm/levels", func_L39_004FE1C0);

