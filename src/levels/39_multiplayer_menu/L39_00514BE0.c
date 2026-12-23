#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void func_L39_004F74E8(void *, s32, s32);
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void func_L39_004F7510(void *, void *, s32);
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00512A40_Big;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00510FF0(void *, void *, void *);
extern s32 func_L39_00510EF0(void *, void *);
extern s32 func_L39_00511268(s32, s32, s32);

/* localdecomp:start func_L39_00514BE0 */
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00511268(s32, s32, s32);
extern s32 func_L39_00510FF0(void *, void *, void *);

/* Signed subtraction of two big numbers given as magnitudes with signs, result = first - second:
   equal signs subtract the smaller magnitude from the larger, different signs add the
   magnitudes. The larger magnitude decides the sign of the result. Parameters: first and
   first_sign, second and second_sign the operands, result receives the magnitude, result_sign
   the sign. */
s32 func_L39_00514BE0(s32 first, s32 first_sign, s32 second, s32 second_sign, s32 result, s32 *result_sign)
{
    if (func_L39_00510F60((void *)first, (void *)second) >= 0) {
        *result_sign = first_sign;
        if (first_sign == second_sign) {
            return func_L39_00511268(first, second, result);
        }
        return func_L39_00510FF0((void *)first, (void *)second, (void *)result);
    }
    *result_sign = -second_sign;
    if (first_sign == second_sign) {
        return func_L39_00511268(second, first, result);
    }
    return func_L39_00510FF0((void *)first, (void *)second, (void *)result);
}
/* localdecomp:end func_L39_00514BE0 */

/* localdecomp:start func_L39_00514CF8 */
typedef struct { s32 cap; s32 n; unsigned long *d; } S_00514CF8;
extern s32 func_L39_00512A40(s32, void *);
extern void func_L39_005128F8(void *);
extern s32 func_L39_004F7538(void *, void *, s32);

/* Multiplies a big number by 2^(64 * words): moves its words up and zeroes the low ones, growing
   the array when needed. A count of 0 or less does nothing. Parameters: words the number of
   words, num the number. Returns 0 or an error. */
s32 func_L39_00514CF8(s32 words, S_00514CF8 *num) {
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
        while (func_L39_005128E8((s32 *)&copy), (err = func_L39_00510EF0(num, &copy)) == 0 && (err = func_L39_00512A40(new_count + 1, num)) == 0) {
            func_L39_004F74E8(num->d, 0, shift_bytes);
            func_L39_004F7510((u8 *)num->d + shift_bytes, copy.d, old_count * 8);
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
        func_L39_005128F8(&copy);
        return err;
    }
    move_bytes = words * 8;
    func_L39_004F7538((u8 *)num->d + move_bytes, num->d, old_count * 8);
    func_L39_004F74E8(num->d, 0, move_bytes);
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
