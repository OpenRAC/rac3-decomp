#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00513808(void *, void *, void *);
extern s32 func_L39_00510F60(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);

/* localdecomp:start func_L39_00514750 */
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00514868(void *, void *, s32 *, void *);
extern s32 func_L39_00510FF0(void *, void *, void *);
extern s32 func_L39_00510EF0(void *, void *);

/* One step of the extended Euclidean coefficient update: the new coefficient is the previous one
   combined with quotient * current coefficient, with the sign tracked apart from the magnitude.
   The current coefficient becomes the previous one. Parameters: sum and product are work
   numbers, quotient the division quotient, prev_sign and sign the two signs (updated), prev_coef
   and coef the two coefficients (updated). Returns 0 or an error. */
s32 func_L39_00514750(void *sum, void *product, void *quotient, s32 *prev_sign, s32 *sign, void *prev_coef, void *coef) {
    s32 old_sign;
    s32 err;
    s32 diff_sign;

    old_sign = *prev_sign;
    *prev_sign = *sign;
    do {
        err = func_L39_00513350(quotient, coef, product);
        if (err != 0) {
            break;
        }
        if (*sign != old_sign) {
            err = func_L39_00510FF0(prev_coef, product, sum);
            if (err != 0) {
                break;
            }
            *sign = -*sign;
        } else {
            if (func_L39_00514868(prev_coef, product, &diff_sign, sum) != err) {
                break;
            }
            *sign = *sign * diff_sign;
        }
        err = func_L39_00510EF0(coef, prev_coef);
        if (err == 0) {
            err = func_L39_00510EF0(sum, coef);
        }
    } while (0);
    return err;
}
/* localdecomp:end func_L39_00514750 */

/* localdecomp:start func_L39_00514868 */
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00511268(s32, s32, s32);

/* Stores the absolute difference and sets sign to 1 if the first number is at least as large as
   the second, or -1 otherwise. Returns the subtraction status. */
s32 func_L39_00514868(void *first, void *second, s32 *sign, void *difference)
{
    if (func_L39_00510F60(first, second) >= 0) {
        *sign = 1;
        return func_L39_00511268((s32)first, (s32)second, (s32)difference);
    }
    *sign = -1;
    return func_L39_00511268((s32)second, (s32)first, (s32)difference);
}
/* localdecomp:end func_L39_00514868 */
