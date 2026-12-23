#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BigNumTopView;

/* localdecomp:start func_L39_004FE100 */
/* bn_sub_words: multi-word subtraction with borrow, result = minuend - subtrahend over n words
   of 64 bits, unrolled four times. Returns the final borrow (0 or 1), and 0 at once when n is
   not positive. */
unsigned long bn_sub_words(unsigned long *result, unsigned long *minuend, unsigned long *subtrahend, s32 n) {
    unsigned long borrow = 0;
    unsigned long minuend_word;
    unsigned long subtrahend_word;

    if (n <= 0) {
        return 0;
    }
    {
        for (;;) {
            minuend_word = minuend[0];
            subtrahend_word = subtrahend[0];
            result[0] = minuend_word - subtrahend_word - borrow;
            if (minuend_word != subtrahend_word) {
                borrow = minuend_word < subtrahend_word;
            }
            if (--n <= 0) break;

            minuend_word = minuend[1];
            subtrahend_word = subtrahend[1];
            result[1] = minuend_word - subtrahend_word - borrow;
            if (minuend_word != subtrahend_word) {
                borrow = minuend_word < subtrahend_word;
            }
            if (--n <= 0) break;

            minuend_word = minuend[2];
            subtrahend_word = subtrahend[2];
            result[2] = minuend_word - subtrahend_word - borrow;
            if (minuend_word != subtrahend_word) {
                borrow = minuend_word < subtrahend_word;
            }
            if (--n <= 0) break;

            minuend_word = minuend[3];
            subtrahend_word = subtrahend[3];
            result[3] = minuend_word - subtrahend_word - borrow;
            if (minuend_word != subtrahend_word) {
                borrow = minuend_word < subtrahend_word;
            }
            if (--n <= 0) break;

            minuend += 4;
            subtrahend += 4;
            result += 4;
        }
    }
    return borrow;
}
/* localdecomp:end func_L39_004FE100 */

LINKER_REMNANT("asm/levels", func_L39_004FE1C0);

