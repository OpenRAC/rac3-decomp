#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void bigint_init(s32 *);
extern s32 bigint_mul(void *, void *, void *);
extern s32 bigint_mod(void *, void *, void *);
extern s32 bigint_compare(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);

/* localdecomp:start func_L39_005141B0 */
typedef struct { s32 cap; s32 n; long *d; } BigNum;
extern void bigint_free(S_005128F8 *);
extern s32 bigint_copy(void *, void *);
extern s32 bigint_grow_discard(s32, BigNum *);
extern s32 bigint_divmod(void *, void *, void *, void *);
extern s32 bigint_ext_gcd_step(void *, void *, void *, s32 *, s32 *, void *, void *);
extern s32 bigint_sub(s32, s32, s32);
extern s32 bigint_add(void *, void *, void *);

/* Extended Euclidean algorithm: finds the greatest common divisor of a and b together with the
   two coefficients of the Bezout identity, kept as unsigned numbers. It runs on copies with the
   larger number first, tracks the coefficient signs separately, and swaps the coefficients back
   when a was the smaller one. Two zero inputs give 0x10A. Parameters: a and b the numbers,
   a_coef and b_coef receive the coefficients, gcd the divisor. Returns 0 or an error. */
s32 bigint_ext_gcd(BigNum *a, BigNum *b, BigNum *a_coef, BigNum *b_coef, BigNum *gcd) {
    BigNum dividend, divisor, prev_coef, product, sum;
    s32 coef_sign = 1;
    s32 prev_sign = 1;
    BigNum *larger;
    BigNum *smaller;
    s32 a_is_larger;
    s32 err;
    s32 last_step;

    bigint_init((s32 *)&dividend);
    a_is_larger = 0;
    bigint_init((s32 *)&divisor);
    bigint_init((s32 *)&prev_coef);
    bigint_init((s32 *)&product);
    bigint_init((s32 *)&sum);

    do {
        if (bigint_compare(a, b) >= 0) {
            larger = a;
            smaller = b;
            err = bigint_copy(larger, &dividend);
            if (err != 0) break;
            err = bigint_copy(b, &divisor);
            if (err != 0) break;
            a_is_larger = 1;
        } else {
            smaller = a;
            larger = b;
            err = bigint_copy(larger, &dividend);
            if (err != 0) break;
            err = bigint_copy(a, &divisor);
            if (err != 0) break;
            a_is_larger = 0;
        }

        err = bigint_grow_discard(1, &prev_coef);
        if (err != 0) break;
        prev_coef.n = 1;
        prev_coef.d[0] = 1;
        if (a_coef->cap <= 0) {
            err = bigint_grow_discard(1, a_coef);
            if (err != 0) break;
        }
        a_coef->n = 1;
        a_coef->d[0] = 0;

        if (smaller->d[smaller->n - 1] == 0) {
            if (larger->d[larger->n - 1] == 0) {
                err = 0x10A;
                break;
            }
            err = bigint_copy(larger, gcd);
            if (err != 0) break;
            if (b_coef->cap <= 0) {
                err = bigint_grow_discard(1, b_coef);
                if (err != 0) break;
            }
            b_coef->n = 1;
            b_coef->d[0] = 1;
            break;
        }

        err = bigint_divmod(&dividend, &divisor, b_coef, gcd);
        if (err != 0) break;
        if (gcd->d[gcd->n - 1] == 0) {
            b_coef->n = 1;
            b_coef->d[0] = 1;
            err = bigint_copy(smaller, gcd);
            break;
        }

        do {
            err = bigint_ext_gcd_step(&product, &sum, b_coef, &prev_sign, &coef_sign, &prev_coef, a_coef);
            if (err != 0) break;
            err = bigint_divmod(&divisor, gcd, b_coef, &dividend);
            last_step = 1;
            if (err != 0) break;
            if (dividend.d[dividend.n - 1] == 0) break;
            err = bigint_ext_gcd_step(&product, &sum, b_coef, &prev_sign, &coef_sign, &prev_coef, a_coef);
            if (err != 0) break;
            err = bigint_divmod(gcd, &dividend, b_coef, &divisor);
            last_step = 2;
            if (err != 0) break;
            if (divisor.d[divisor.n - 1] == 0) break;
            err = bigint_ext_gcd_step(&product, &sum, b_coef, &prev_sign, &coef_sign, &prev_coef, a_coef);
            if (err != 0) break;
            err = bigint_divmod(&dividend, &divisor, b_coef, gcd);
            last_step = 0;
            if (err != 0) break;
        } while (gcd->d[gcd->n - 1] != 0);

        if (err != 0) break;
        switch (last_step) {
        case 0:
            bigint_copy(&divisor, gcd);
            break;
        case 2:
            bigint_copy(&dividend, gcd);
            break;
        }
        err = bigint_mul(a_coef, larger, &product);
        if (err != 0) break;
        if (coef_sign > 0) {
            err = bigint_sub((s32)&product, (s32)gcd, (s32)&sum);
            if (err != 0) break;
        } else {
            err = bigint_add(&product, gcd, &sum);
            if (err != 0) break;
        }
        err = bigint_divmod(&sum, smaller, b_coef, &product);
        if (err != 0) break;
        if (coef_sign > 0) {
            err = bigint_sub((s32)larger, (s32)b_coef, (s32)&sum);
            if (err != 0) break;
            err = bigint_copy(&sum, b_coef);
        } else {
            err = bigint_sub((s32)smaller, (s32)a_coef, (s32)&sum);
            if (err != 0) break;
            err = bigint_copy(&sum, a_coef);
        }
    } while (0);

    if (a_is_larger == 0 && err == 0) {
        err = bigint_copy(a_coef, &product);
        if (err == 0) {
            err = bigint_copy(b_coef, a_coef);
            if (err == 0) {
                err = bigint_copy(&product, b_coef);
            }
        }
    }
    bigint_free((S_005128F8 *)&dividend);
    bigint_free((S_005128F8 *)&divisor);
    bigint_free((S_005128F8 *)&prev_coef);
    bigint_free((S_005128F8 *)&product);
    bigint_free((S_005128F8 *)&sum);
    return err;
}
/* localdecomp:end func_L39_005141B0 */
