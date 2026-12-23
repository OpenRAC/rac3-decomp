#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void bigint_init(s32 *);
extern s32 bigint_mul(void *, void *, void *);
extern s32 bigint_mod(void *, void *, void *);
extern s32 bigint_compare(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);

/* localdecomp:start func_L39_00514750 */
extern s32 bigint_mul(void *, void *, void *);
extern s32 bigint_sub_signed(void *, void *, s32 *, void *);
extern s32 bigint_add(void *, void *, void *);
extern s32 bigint_copy(void *, void *);

/* One step of the extended Euclidean coefficient update: the new coefficient is the previous one
   combined with quotient * current coefficient, with the sign tracked apart from the magnitude.
   The current coefficient becomes the previous one. Parameters: sum and product are work
   numbers, quotient the division quotient, prev_sign and sign the two signs (updated), prev_coef
   and coef the two coefficients (updated). Returns 0 or an error. */
s32 bigint_ext_gcd_step(void *sum, void *product, void *quotient, s32 *prev_sign, s32 *sign, void *prev_coef, void *coef) {
    s32 old_sign;
    s32 err;
    s32 diff_sign;

    old_sign = *prev_sign;
    *prev_sign = *sign;
    do {
        err = bigint_mul(quotient, coef, product);
        if (err != 0) {
            break;
        }
        if (*sign != old_sign) {
            err = bigint_add(prev_coef, product, sum);
            if (err != 0) {
                break;
            }
            *sign = -*sign;
        } else {
            if (bigint_sub_signed(prev_coef, product, &diff_sign, sum) != err) {
                break;
            }
            *sign = *sign * diff_sign;
        }
        err = bigint_copy(coef, prev_coef);
        if (err == 0) {
            err = bigint_copy(sum, coef);
        }
    } while (0);
    return err;
}
/* localdecomp:end func_L39_00514750 */

/* localdecomp:start func_L39_00514868 */
extern s32 bigint_compare(void *, void *);
extern s32 bigint_sub(s32, s32, s32);

/* Stores the absolute difference and sets sign to 1 if the first number is at least as large as
   the second, or -1 otherwise. Returns the subtraction status. */
s32 bigint_sub_signed(void *first, void *second, s32 *sign, void *difference)
{
    if (bigint_compare(first, second) >= 0) {
        *sign = 1;
        return bigint_sub((s32)first, (s32)second, (s32)difference);
    }
    *sign = -1;
    return bigint_sub((s32)second, (s32)first, (s32)difference);
}
/* localdecomp:end func_L39_00514868 */
