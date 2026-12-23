#include "common.h"
#include "names/levels/level_39.h"
/* localdecomp:start func_L39_00512CB0 */
typedef struct BigNum {
    s32 cap;
    s32 count;
    unsigned long *words;
} BigNum;

extern s32 bigint_grow_discard(s32, BigNum *);
extern s32 bigint_copy(BigNum *, BigNum *);
extern s32 bigint_shift_words_left(s32, BigNum *);
extern void bigint_free(BigNum *);

/* Converts a number into Montgomery form, value * R mod modulus: it shifts a copy left by the
   word count of the modulus and reduces it. A value not below the modulus gives 0x108.
   Parameters: value the number, modulus the modulus, result receives the converted number. */
s32 bigint_to_montgomery(BigNum *value, BigNum *modulus, BigNum *result) {
    BigNum shifted_buf;
    BigNum *shifted;
    s32 modulus_words = modulus->count;
    s32 i;
    s32 err;
    s32 capacity;

    if (modulus_words < value->count) {
        return 0x108;
    }
    if (modulus_words == value->count) {
        for (i = modulus_words - 1; i >= 0; i--) {
            if (modulus->words[i] != value->words[i]) {
                break;
            }
        }
        if (i < 0) {
            return 0x108;
        }
        if (modulus->words[i] < value->words[i]) {
            return 0x108;
        }
    }
    do { capacity = modulus_words * 2; } while (0);
    shifted = &shifted_buf;
    capacity += 1;
    bigint_init((s32 *)shifted);
    err = bigint_grow_discard(capacity, shifted);
    if (err == 0) {
        err = bigint_copy(value, shifted);
        if (err == 0) {
            err = bigint_shift_words_left(modulus_words, shifted);
            if (err == 0) {
                err = bigint_mod(shifted, modulus, result);
            }
        }
    }
    bigint_free(shifted);
    return err;
}
/* localdecomp:end func_L39_00512CB0 */
