#include "common.h"

/* declared by functions of L39_00510EF0.c, which this file was cut from */
typedef struct { s32 cap; s32 n; long *d; } S_00510EF0;
extern s32 func_L39_00512A40(s32, S_00510EF0 *);

/* localdecomp:start func_L39_00510FF0 */
typedef struct { s32 cap; s32 n; unsigned long *d; } S_00510FF0;
extern s32 func_L39_00512948(s32, void *);

/* bigint_add: Adds two big numbers: r = a + b, with carry propagation over 64 bit words and one more word when the carry runs out.
 * Parameters: a, b the operands, r the result (grown when needed). Returns 0 or the grow error. */
s32 func_L39_00510FF0(S_00510FF0 *a, S_00510FF0 *b, S_00510FF0 *r) {
    unsigned long *longer;
    unsigned long *shorter;
    unsigned long *dst;
    unsigned long sum;
    s32 longer_words;
    s32 shorter_words;
    s32 i;
    unsigned long carry;
    s32 err;
    unsigned long t;

    if (a->n >= b->n) {
        longer = a->d;
        longer_words = a->n;
        shorter = b->d;
        shorter_words = b->n;
    } else {
        longer = b->d;
        longer_words = b->n;
        shorter = a->d;
        shorter_words = a->n;
    }
    if (r->cap >= longer_words || (err = func_L39_00512A40(longer_words + 1, (S_00510EF0 *)r)) == 0) {
        dst = r->d;
        carry = 0;
        for (i = 0; i < shorter_words; i++) {
            sum = *shorter + *longer++;
            t = sum + carry;
            carry = 0;
            *dst++ = t;
            if (sum < *shorter++ || t < sum) {
                carry = 1;
            }
        }
        for (; i < longer_words; i++) {
            *dst = *longer + carry;
            carry = *dst++ < *longer++;
        }
        r->n = i;
        if (carry == 0) {
            return 0;
        }
        i++;
        if (r->cap >= i || (err = func_L39_00512948(i, r)) == 0) {
            r->n = i;
            r->d[longer_words] = 1;
            return 0;
        }
    }
    return err;
}
/* localdecomp:end func_L39_00510FF0 */
