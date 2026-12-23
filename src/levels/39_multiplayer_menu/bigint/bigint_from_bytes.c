#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005115B8 */
typedef struct { s32 cap; s32 n; unsigned long *d; } BigNum;
extern s32 bigint_grow_discard(s32, void *);

/* Loads a big number from a big endian byte string: the bytes are packed into 64 bit words from
   the end and leading zero words are removed. An empty string gives 0x102. Parameters: buf the
   bytes, len their count, result the number (grown when needed). Returns 0 or an error. */
s32 bigint_from_bytes(u8 *buf, s32 len, void *result) {
    BigNum *num = result;
    s32 word_count;
    s32 full_words;
    s32 j;
    s32 err;
    s32 i;
    s32 tail_len;
    u8 *src;
    unsigned long *dst;

    if (len == 0) {
        return 0x102;
    }
    i = (len + 7) / sizeof(unsigned long);
    word_count = i ? i : 1;
    full_words = len / sizeof(unsigned long);
    if (num->cap < word_count) {
        err = bigint_grow_discard(word_count + 1, num);
        if (err != 0) {
            return err;
        }
    }
    num->n = word_count;
    src = buf + len - 1;
    dst = num->d;
    for (i = 0; i < full_words; i++) {
        *dst = *src;
        for (j = 1; j < 8; j++) {
            *dst |= (unsigned long) src[-j] << (j * 8);
        }
        src -= 8;
        dst++;
    }
    tail_len = full_words * 8;
    if (tail_len < len) {
        tail_len = len - tail_len;
        *dst = *src;
        for (j = 1; j < tail_len; j++) {
            *dst |= (unsigned long) src[-j] << (j * 8);
        }
    }
    while (num->d[num->n - 1] == 0 && num->n > 1) {
        num->n--;
    }
    return 0;
}
/* localdecomp:end func_L39_005115B8 */
