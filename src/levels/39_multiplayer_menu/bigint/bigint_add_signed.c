#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void mem_copy_checked(void *, void *, s32);
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00512A40_Big;
extern void bigint_init(s32 *);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_add(void *, void *, void *);
extern s32 bigint_copy(void *, void *);
extern s32 bigint_sub(s32, s32, s32);

/* localdecomp:start func_L39_00514BE0 */
extern s32 bigint_compare(void *, void *);
extern s32 bigint_sub(s32, s32, s32);
extern s32 bigint_add(void *, void *, void *);

/* Signed subtraction of two big numbers given as magnitudes with signs, result = first - second:
   equal signs subtract the smaller magnitude from the larger, different signs add the
   magnitudes. The larger magnitude decides the sign of the result. Parameters: first and
   first_sign, second and second_sign the operands, result receives the magnitude, result_sign
   the sign. */
s32 bigint_add_signed(s32 first, s32 first_sign, s32 second, s32 second_sign, s32 result, s32 *result_sign)
{
    if (bigint_compare((void *)first, (void *)second) >= 0) {
        *result_sign = first_sign;
        if (first_sign == second_sign) {
            return bigint_sub(first, second, result);
        }
        return bigint_add((void *)first, (void *)second, (void *)result);
    }
    *result_sign = -second_sign;
    if (first_sign == second_sign) {
        return bigint_sub(second, first, result);
    }
    return bigint_add((void *)first, (void *)second, (void *)result);
}
/* localdecomp:end func_L39_00514BE0 */

/* localdecomp:start func_L39_00514CF8 */
typedef struct { s32 cap; s32 n; unsigned long *d; } S_00514CF8;
extern s32 bigint_grow_discard(s32, void *);
extern void bigint_free(void *);
extern s32 mem_move_checked(void *, void *, s32);

/* Multiplies a big number by 2^(64 * words): moves its words up and zeroes the low ones, growing
   the array when needed. A count of 0 or less does nothing. Parameters: words the number of
   words, num the number. Returns 0 or an error. */
s32 bigint_shift_words_left(s32 words, S_00514CF8 *num) {
    S_00514CF8 copy;
    s32 old_count;
    s32 new_count;
    s32 err;
    s32 shift_bytes;
    s32 move_bytes;
    unsigned long *top;
    unsigned long *scan;

    if (words <= 0) {
        return 0;
    }
    old_count = num->n;
    new_count = old_count + words;
    if (num->cap < new_count) {
        shift_bytes = words * 8;
        while (bigint_init((s32 *)&copy), (err = bigint_copy(num, &copy)) == 0 && (err = bigint_grow_discard(new_count + 1, num)) == 0) {
            mem_set_checked(num->d, 0, shift_bytes);
            mem_copy_checked((u8 *)num->d + shift_bytes, copy.d, old_count * 8);
            top = &num->d[new_count - 1];
            if (*top == 0 && new_count > 1) {
                scan = top;
                do {
                    scan--;
                    new_count--;
                } while (*scan == 0 && new_count > 1);
            }
            num->n = new_count;
            break;
        }
        bigint_free(&copy);
        return err;
    }
    move_bytes = words * 8;
    mem_move_checked((u8 *)num->d + move_bytes, num->d, old_count * 8);
    mem_set_checked(num->d, 0, move_bytes);
    top = &num->d[new_count - 1];
    if (*top == 0 && new_count > 1) {
        scan = top;
        do {
            scan--;
            new_count--;
        } while (*scan == 0 && new_count > 1);
    }
    num->n = new_count;
    return 0;
}
/* localdecomp:end func_L39_00514CF8 */
