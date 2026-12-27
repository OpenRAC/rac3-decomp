#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00510EF0 */
typedef struct {
    /* 0x00 */ s32 cap;
    /* 0x04 */ s32 n;
    /* 0x08 */ long *d;
} BigNum;
extern s32 bigint_grow_discard(s32, BigNum *);
extern void mem_copy_checked(void *, void *, s32);
/*
 * Copies a big number record (64 bit words) into another, growing the destination when its
 * capacity is too small. Parameters: a the source, b the destination. Returns 0 or the grow error.
 */
s32 bigint_copy(BigNum *src, BigNum *dst) {
    s32 n = src->n;
    s32 r;
    if (dst->cap < n) {
        r = bigint_grow_discard(n, dst);
        if (r != 0) return r;
    }
    mem_copy_checked(dst->d, src->d, n * 8);
    dst->n = n;
    return 0;
}
/* localdecomp:end func_L39_00510EF0 */

/* localdecomp:start func_L39_00510F60 */
typedef struct {
    s32 unk_00;
    s32 top;
    u64 *d;
} BN_00510F60;

/*
 * Compares two big numbers by magnitude: returns 1 when va is larger, -1 when it is smaller and 0
 * when equal (longer first, then word by word from the top). Parameters: va and vb the numbers.
 */
s32 bigint_compare(void *num_a, void *num_b) {
    BN_00510F60 *a = num_a;
    BN_00510F60 *b = num_b;
    s32 na = a->top;
    s32 nb = b->top;
    u64 *ad = a->d;
    u64 *bd = b->d;
    s32 i;
    s32 ret;

    ret = (nb < na) ? 1 : -1;
    if (na == nb) {
        for (i = na - 1; i >= 0; i--) {
            if (ad[i] != bd[i]) {
                break;
            }
        }
        if (i < 0) {
            return 0;
        }
        return (ad[i] > bd[i]) ? 1 : -1;
    }
    return ret;
}
/* localdecomp:end func_L39_00510F60 */
