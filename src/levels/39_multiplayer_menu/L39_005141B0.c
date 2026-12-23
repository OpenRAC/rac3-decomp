#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00513808(void *, void *, void *);
extern s32 func_L39_00510F60(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);

/* localdecomp:start func_L39_005141B0 */
typedef struct { s32 cap; s32 n; long *d; } V_005141B0;
extern void func_L39_005128F8(S_005128F8 *);
extern s32 func_L39_00510EF0(void *, void *);
extern s32 func_L39_00512A40(s32, V_005141B0 *);
extern s32 func_L39_00513470(void *, void *, void *, void *);
extern s32 func_L39_00514750(void *, void *, void *, s32 *, s32 *, void *, void *);
extern s32 func_L39_00511268(s32, s32, s32);
extern s32 func_L39_00510FF0(void *, void *, void *);

/* Extended Euclidean algorithm: finds the greatest common divisor of a and b together with the
   two coefficients of the Bezout identity, kept as unsigned numbers. It runs on copies with the
   larger number first, tracks the coefficient signs separately, and swaps the coefficients back
   when a was the smaller one. Two zero inputs give 0x10A. Parameters: a and b the numbers,
   a_coef and b_coef receive the coefficients, gcd the divisor. Returns 0 or an error. */
s32 func_L39_005141B0(V_005141B0 *a, V_005141B0 *b, V_005141B0 *a_coef, V_005141B0 *b_coef, V_005141B0 *gcd) {
    V_005141B0 dividend, divisor, prev_coef, product, sum;
    s32 coef_sign = 1;
    s32 prev_sign = 1;
    V_005141B0 *larger;
    V_005141B0 *smaller;
    s32 a_is_larger;
    s32 err;
    s32 last_step;

    func_L39_005128E8((s32 *)&dividend);
    a_is_larger = 0;
    func_L39_005128E8((s32 *)&divisor);
    func_L39_005128E8((s32 *)&prev_coef);
    func_L39_005128E8((s32 *)&product);
    func_L39_005128E8((s32 *)&sum);

    do {
        if (func_L39_00510F60(a, b) >= 0) {
            larger = a;
            smaller = b;
            err = func_L39_00510EF0(larger, &dividend);
            if (err != 0) break;
            err = func_L39_00510EF0(b, &divisor);
            if (err != 0) break;
            a_is_larger = 1;
        } else {
            smaller = a;
            larger = b;
            err = func_L39_00510EF0(larger, &dividend);
            if (err != 0) break;
            err = func_L39_00510EF0(a, &divisor);
            if (err != 0) break;
            a_is_larger = 0;
        }

        err = func_L39_00512A40(1, &prev_coef);
        if (err != 0) break;
        prev_coef.n = 1;
        prev_coef.d[0] = 1;
        if (a_coef->cap <= 0) {
            err = func_L39_00512A40(1, a_coef);
            if (err != 0) break;
        }
        a_coef->n = 1;
        a_coef->d[0] = 0;

        if (smaller->d[smaller->n - 1] == 0) {
            if (larger->d[larger->n - 1] == 0) {
                err = 0x10A;
                break;
            }
            err = func_L39_00510EF0(larger, gcd);
            if (err != 0) break;
            if (b_coef->cap <= 0) {
                err = func_L39_00512A40(1, b_coef);
                if (err != 0) break;
            }
            b_coef->n = 1;
            b_coef->d[0] = 1;
            break;
        }

        err = func_L39_00513470(&dividend, &divisor, b_coef, gcd);
        if (err != 0) break;
        if (gcd->d[gcd->n - 1] == 0) {
            b_coef->n = 1;
            b_coef->d[0] = 1;
            err = func_L39_00510EF0(smaller, gcd);
            break;
        }

        do {
            err = func_L39_00514750(&product, &sum, b_coef, &prev_sign, &coef_sign, &prev_coef, a_coef);
            if (err != 0) break;
            err = func_L39_00513470(&divisor, gcd, b_coef, &dividend);
            last_step = 1;
            if (err != 0) break;
            if (dividend.d[dividend.n - 1] == 0) break;
            err = func_L39_00514750(&product, &sum, b_coef, &prev_sign, &coef_sign, &prev_coef, a_coef);
            if (err != 0) break;
            err = func_L39_00513470(gcd, &dividend, b_coef, &divisor);
            last_step = 2;
            if (err != 0) break;
            if (divisor.d[divisor.n - 1] == 0) break;
            err = func_L39_00514750(&product, &sum, b_coef, &prev_sign, &coef_sign, &prev_coef, a_coef);
            if (err != 0) break;
            err = func_L39_00513470(&dividend, &divisor, b_coef, gcd);
            last_step = 0;
            if (err != 0) break;
        } while (gcd->d[gcd->n - 1] != 0);

        if (err != 0) break;
        switch (last_step) {
        case 0:
            func_L39_00510EF0(&divisor, gcd);
            break;
        case 2:
            func_L39_00510EF0(&dividend, gcd);
            break;
        }
        err = func_L39_00513350(a_coef, larger, &product);
        if (err != 0) break;
        if (coef_sign > 0) {
            err = func_L39_00511268((s32)&product, (s32)gcd, (s32)&sum);
            if (err != 0) break;
        } else {
            err = func_L39_00510FF0(&product, gcd, &sum);
            if (err != 0) break;
        }
        err = func_L39_00513470(&sum, smaller, b_coef, &product);
        if (err != 0) break;
        if (coef_sign > 0) {
            err = func_L39_00511268((s32)larger, (s32)b_coef, (s32)&sum);
            if (err != 0) break;
            err = func_L39_00510EF0(&sum, b_coef);
        } else {
            err = func_L39_00511268((s32)smaller, (s32)a_coef, (s32)&sum);
            if (err != 0) break;
            err = func_L39_00510EF0(&sum, a_coef);
        }
    } while (0);

    if (a_is_larger == 0 && err == 0) {
        err = func_L39_00510EF0(a_coef, &product);
        if (err == 0) {
            err = func_L39_00510EF0(b_coef, a_coef);
            if (err == 0) {
                err = func_L39_00510EF0(&product, b_coef);
            }
        }
    }
    func_L39_005128F8((S_005128F8 *)&dividend);
    func_L39_005128F8((S_005128F8 *)&divisor);
    func_L39_005128F8((S_005128F8 *)&prev_coef);
    func_L39_005128F8((S_005128F8 *)&product);
    func_L39_005128F8((S_005128F8 *)&sum);
    return err;
}
/* localdecomp:end func_L39_005141B0 */
