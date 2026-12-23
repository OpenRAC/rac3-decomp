#include "common.h"

/* localdecomp:start func_L39_00515030 */
extern void func_L39_004F7538(void *, void *, s32);
typedef struct { s32 cap; s32 n; long *d; } S_00515030;

/* bigint_shift_words_right: Divides a big number by 2^(64 n) by dropping its n lowest words (the number becomes 0 when n is as large as it).
 * Parameters: arg0 the number of words, s the number. Returns 0. */
s32 func_L39_00515030(s32 words, S_00515030 *s) {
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
    func_L39_004F7538(d, (u8 *) d + i, bytes);
    return 0;
}
/* localdecomp:end func_L39_00515030 */
