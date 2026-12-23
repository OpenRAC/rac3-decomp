#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00513808(void *, void *, void *);
extern s32 func_L39_00510F60(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);

/* localdecomp:start func_L39_00513D50 */
extern void func_L39_00513DF0(unsigned long, unsigned long, unsigned long, unsigned long *, unsigned long *);

/* Divides a 128-bit value (dividend_high:dividend_low) by a 64-bit divisor in two 32-bit halves.
   When dividend_high is not below the divisor the quotient is all ones and the remainder 0.
   Parameters: divisor the divisor, dividend_high and dividend_low the dividend words, quotient
   and remainder receive the results. */
void func_L39_00513D50(unsigned long divisor, unsigned long dividend_high, unsigned long dividend_low, unsigned long *quotient, unsigned long *remainder)
{
    unsigned long q1, r1, q2, r2;

    if (dividend_high < divisor) {
        func_L39_00513DF0(divisor, dividend_high, dividend_low, &q1, &r1);
        func_L39_00513DF0(divisor, r1, dividend_low << 32, &q2, &r2);
        *quotient = (q1 << 32) + q2;
        *remainder = r2;
    } else {
        *quotient = -1;
        *remainder = 0;
    }
}
/* localdecomp:end func_L39_00513D50 */

/* localdecomp:start func_L39_00513DF0 */
extern long func_00130760(long, long);
extern unsigned long func_001306F8(unsigned long, unsigned long);

/* One half step of the 128 by 64 bit division: estimates a quotient digit by dividing by the top
   half of the divisor, multiplies it back by the divisor (four 32-bit products) and counts it
   down while the product is larger than the dividend shifted right by 32. Parameters: divisor
   the divisor, dividend_high and dividend_low the dividend, quotient and remainder receive the
   results. */
void func_L39_00513DF0(unsigned long divisor, unsigned long dividend_high, unsigned long dividend_low,
                       unsigned long *quotient, unsigned long *remainder) {
    unsigned long divisor_high;
    unsigned long divisor_low;
    unsigned long estimate;
    unsigned long estimate_low;
    unsigned long estimate_high;
    unsigned long product_low;
    unsigned long product_high;
    unsigned long cross_b;
    unsigned long cross_a;
    unsigned long window_high;
    unsigned long window_low;
    unsigned long cross_sum;

    divisor_high = divisor >> 32;
    window_low = (dividend_high << 32) | (dividend_low >> 32);
    divisor_low = divisor & 0xFFFFFFFF;
    window_high = dividend_high >> 32;
    estimate = func_00130760(dividend_high, divisor_high);
    estimate_low = estimate & 0xFFFFFFFF;
    estimate_high = estimate >> 32;
    product_low = func_001306F8(estimate_low, divisor_low);
    product_high = func_001306F8(estimate_high, divisor_high);
    cross_a = func_001306F8(estimate_low, divisor_high);
    cross_b = func_001306F8(divisor_low, estimate_high);
    cross_sum = cross_a + cross_b;
    if (cross_sum < cross_a) {
        product_high += (unsigned long) 1 << 32;
    }
    product_high += cross_sum >> 32;
    cross_sum <<= 32;
    product_low += cross_sum;
    product_high += product_low < cross_sum;
    while (product_high > window_high || (product_high == window_high && product_low > window_low)) {
        estimate--;
        if (product_low >= divisor) {
            product_low -= divisor;
        } else {
            product_high--;
            product_low = ~(divisor - product_low) + 1;
        }
    }
    *remainder = (product_low <= window_low) ? window_low - product_low : ~(product_low - window_low) + 1;
    *quotient = estimate;
}
/* localdecomp:end func_L39_00513DF0 */

/* localdecomp:start func_L39_00513FA0 */
typedef struct BN_00513FA0 { s32 s; s32 n; u64 *p; s32 pad; } BN_00513FA0;
extern s32 func_L39_00510EF0(void *, void *);
extern void func_L39_005128F8(void *);

/* Greatest common divisor of two big numbers by the Euclidean algorithm, taking repeated
   remainders while the three buffers rotate. A result of zero gives 0x10A. Parameters: first and
   second the numbers, gcd receives the result. Returns 0 or an error. */
s32 func_L39_00513FA0(BN_00513FA0 *first, BN_00513FA0 *second, BN_00513FA0 *gcd)
{
    BN_00513FA0 work0, work1;
    BN_00513FA0 *smaller;
    s32 err;
    s32 last_step;

    func_L39_005128E8((s32 *)&work0);
    func_L39_005128E8((s32 *)&work1);
    goto start;
again:
    err = func_L39_00513808(gcd, &work1, &work0);
    last_step = 2;
    if (err != 0) goto out;
    if (work0.p[work0.n - 1] == 0) goto done;
    err = func_L39_00513808(&work1, &work0, gcd);
    last_step = 1;
    if (err != 0) goto out;
loop:
    if (gcd->p[gcd->n - 1] == 0) goto done;
    err = func_L39_00513808(&work0, gcd, &work1);
    last_step = 0;
    if (err != 0) goto out;
    if (work1.p[work1.n - 1] != 0) goto again;
done:
    if (err == 0) {
        switch (last_step) {
        case 1:
            err = func_L39_00510EF0(&work0, gcd);
            break;
        case 2:
            err = func_L39_00510EF0(&work1, gcd);
            break;
        case 3:
            if (work0.p[work0.n - 1] == 0) {
                err = 0x10A;
            } else {
                err = func_L39_00510EF0(&work0, gcd);
            }
            break;
        }
    }
    goto out;
start:
    if (func_L39_00510F60(first, second) >= 0) {
        err = func_L39_00510EF0(first, &work0);
        if (err != 0) goto out;
        smaller = second;
    } else {
        err = func_L39_00510EF0(second, &work0);
        if (err != 0) goto out;
        smaller = first;
    }
    err = func_L39_00510EF0(smaller, gcd);
    last_step = 3;
    if (err == 0) goto loop;
out:
    func_L39_005128F8(&work0);
    func_L39_005128F8(&work1);
    return err;
}
/* localdecomp:end func_L39_00513FA0 */
