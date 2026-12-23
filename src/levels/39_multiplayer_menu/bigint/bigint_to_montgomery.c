#include "common.h"
/* localdecomp:start func_L39_00512CB0 */
typedef struct Big_00512CB0 {
    s32 cap;
    s32 count;
    unsigned long *words;
} Big_00512CB0;

extern s32 func_L39_00512A40(s32, Big_00512CB0 *);
extern s32 func_L39_00510EF0(Big_00512CB0 *, Big_00512CB0 *);
extern s32 func_L39_00514CF8(s32, Big_00512CB0 *);
extern void func_L39_005128F8(Big_00512CB0 *);

/* Converts a number into Montgomery form, value * R mod modulus: it shifts a copy left by the
   word count of the modulus and reduces it. A value not below the modulus gives 0x108.
   Parameters: value the number, modulus the modulus, result receives the converted number. */
s32 func_L39_00512CB0(Big_00512CB0 *value, Big_00512CB0 *modulus, Big_00512CB0 *result) {
    Big_00512CB0 shifted_buf;
    Big_00512CB0 *shifted;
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
    func_L39_005128E8((s32 *)shifted);
    err = func_L39_00512A40(capacity, shifted);
    if (err == 0) {
        err = func_L39_00510EF0(value, shifted);
        if (err == 0) {
            err = func_L39_00514CF8(modulus_words, shifted);
            if (err == 0) {
                err = func_L39_00513808(shifted, modulus, result);
            }
        }
    }
    func_L39_005128F8(shifted);
    return err;
}
/* localdecomp:end func_L39_00512CB0 */
