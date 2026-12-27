#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void bigint_init(s32 *);

/* localdecomp:start func_L39_00512E18 */
typedef struct {
    /* 0x00 */ s32 capacity;
    /* 0x04 */ s32 count;
    /* 0x08 */ unsigned long *words;
} BigNum;
extern s32 bigint_grow_discard(s32, BigNum *);
extern s32 montgomery_multiply(s32, BigNum *, s32, s32, s32);
extern void bigint_free(BigNum *);
/* Converts a number out of Montgomery form by a Montgomery multiplication with 1. Parameters:
   value the number, modulus the modulus, mont_constant its Montgomery constant, result receives
   the converted number. */
s32 bigint_from_montgomery(s32 value, s32 modulus, s32 mont_constant, s32 result) {
    BigNum one;
    s32 err;
    bigint_init((s32 *)&one);
    do {
        err = bigint_grow_discard(1, &one);
        if (err != 0) break;
        *one.words = 1;
        one.count = 1;
        err = montgomery_multiply(value, &one, modulus, mont_constant, result);
    } while (0);
    bigint_free(&one);
    return err;
}
/* localdecomp:end func_L39_00512E18 */
