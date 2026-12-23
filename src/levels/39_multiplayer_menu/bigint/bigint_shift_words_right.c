#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00515030 */
extern void mem_move_checked(void *, void *, s32);
typedef struct { s32 cap; s32 n; long *d; } BigNum;

/* bigint_shift_words_right: Divides a big number by 2^(64 n) by dropping its n lowest words (the number becomes 0 when n is as large as it).
 * Parameters: arg0 the number of words, s the number. Returns 0. */
s32 bigint_shift_words_right(s32 words, BigNum *s) {
    long *d;
    s32 i = words * 8;
    s32 n = s->n - words;
    s32 bytes = n * 8;

    s->n = n;
    if (n <= 0) {
        d = s->d;
        do {
            i = 1;
            s->n = i;
            *d = 0;
        } while (0);
        return 0;
    }
    d = s->d;
    mem_move_checked(d, (u8 *) d + i, bytes);
    return 0;
}
/* localdecomp:end func_L39_00515030 */
