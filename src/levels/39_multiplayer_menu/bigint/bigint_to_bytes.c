#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_00510BA8.c, which this file was cut from */
typedef struct { s32 cap; s32 n; unsigned long *d; } BigNum;
extern s32 bigint_to_bytes(void *, u32, u32 *, u8 *);

/* localdecomp:start func_L39_00511848 */
/* Writes a big number as big endian bytes without leading zeros (one 0 byte for the value 0). A
   buffer that is too small gives 0x105. Parameters: num the number, size the buffer size, outLen
   receives the length, buf the output. */
s32 bigint_to_bytes(void *num, u32 size, u32 *outLen, u8 *buf) {
    BigNum *number = num;
    s32 word_count = number->n;
    unsigned long *word_pos;
    unsigned long word;
    s32 i;
    s32 k;
    u8 byte;

    *outLen = word_count * 8;
    word_pos = &number->d[word_count - 1];
    word = *word_pos--;
    i = 7;
    byte = (word >> 56) & 0xFF;
    if (byte == 0) {
        do {
            i--;
            (*outLen)--;
            byte = (word >> (i * 8)) & 0xFF;
        } while (i > 0 && byte == 0);
        if (byte == 0) {
            if (*outLen != 1) {
                return 0x104;
            }
            if (size < *outLen) {
                return 0x105;
            }
            *buf = 0;
            return 0;
        }
    }
    if (size < *outLen) {
        return 0x105;
    }
    *buf++ = byte;
    for (k = i - 1; k >= 0; k--) {
        *buf++ = (word >> (k * 8)) & 0xFF;
    }
    for (i = 1; i < word_count; i++) {
        word = *word_pos--;
        *buf++ = (word >> 56) & 0xFF;
        *buf++ = (word >> 48) & 0xFF;
        *buf++ = (word >> 40) & 0xFF;
        *buf++ = (word >> 32) & 0xFF;
        *buf++ = (word >> 24) & 0xFF;
        *buf++ = (word >> 16) & 0xFF;
        *buf++ = (word >> 8) & 0xFF;
        *buf++ = word & 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L39_00511848 */

/* localdecomp:start func_L39_005119F0 */
typedef struct { s32 cap; s32 n; long *d; } S_005119F0;
extern s32 bigint_grow_discard(s32);
/* Sets a big number to a single word value, growing it when it has no room. Parameters: value
   the word, num the number. Returns 0 or the grow error. */
s32 bigint_set_word(long value, S_005119F0 *num) {
    s32 status;
    if (num->cap <= 0) {
        status = bigint_grow_discard(2);
        if (status != 0) return status;
    }
    num->d[0] = value;
    num->n = 1;
    return 0;
}
/* localdecomp:end func_L39_005119F0 */
