#include "common.h"

/* declared by functions of L39_00510BA8.c, which this file was cut from */
extern void func_L39_004F74E8(void *, s32, s32);
typedef struct { s32 cap; s32 n; long *d; } S_00510EF0;

/* localdecomp:start func_L39_00511A50 */
extern s32 func_L39_00515F90(void *);
extern s32 func_L39_00510F60(void *, void *);
/* 00512488 is defined later in the file with an anonymous struct type no earlier line can name: declared without a prototype */
extern s32 func_L39_00512488();
extern s32 func_L39_00512EC0(void *, unsigned long *);
extern s32 func_L39_00512620(void *, s32 *, s32 **, s32 *, s32 *);
extern s32 func_L39_00511BA8(void *, s32 *, s32, s32, s32, void *, void *, void *, void *);
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);

/* Modular exponentiation result = base^exp_value mod mod_value. It plans the windows with
   func_L39_00512620, builds the table of odd powers and runs the square and multiply loop. An
   exponent of fewer than 2 bits takes the small path. A base that is not below the modulus gives
   0x108. Parameters: base, exp_value the exponent, mod_value the modulus, result and ctx the
   temporaries. */
s32 func_L39_00511A50(void *base, void *exp_value, void *mod_value, void *result, void *ctx) {
    unsigned long mont_const;
    s32 max_window;
    s32 plan_len;
    s32 *plan;
    s32 window_bits;
    s32 exp_bits;
    s32 err;

    plan_len = 0;
    max_window = 0;
    plan = 0;
    do {
        if ((err = func_L39_00515F90(ctx)) != 0) break;
        if (func_L39_00510F60(base, mod_value) >= 0) {
            err = 0x108;
            break;
        }
        exp_bits = func_L39_00511540(exp_value);
        if (exp_bits < 2) {
            return func_L39_00512488((s32)base, exp_value, (s32)mod_value, (s32)result, exp_bits, (s32)ctx);
        }
        if ((err = func_L39_00512EC0(mod_value, &mont_const)) != 0) break;
        if ((err = func_L39_00512620(exp_value, &window_bits, &plan, &plan_len, &max_window)) != 0) break;
        err = ((s32 (*)(void *, s32 *, s32, s32, s32, void *, unsigned long, void *, void *))func_L39_00511BA8)(base, plan, plan_len, window_bits, max_window, mod_value, mont_const, result, ctx);
    } while (0);
    if (plan != 0) {
        func_L39_004F74E8(plan, 0, plan_len * 4);
        func_L39_004F7620(plan);
    }
    return err;
}
/* localdecomp:end func_L39_00511A50 */

/* localdecomp:start func_L39_00511BA8 */
typedef struct { s32 cap; s32 n; long *d; } S_00511BA8;

extern void func_L39_005128F8(void *);
extern void *func_L39_004F7590(s32);
extern void func_L39_004F7620(void *);
extern s32 func_L39_00512CB0(void *, void *, void *);
extern s32 func_L39_00512F78(void *, void *, void *, void *);
extern s32 func_L39_00515F90(void *);
extern s32 func_L39_00513178(void *, void *, void *, void *, void *);
extern s32 func_L39_00511DB0(void *, s32, s32 *, s32, void *, void *, void *, void *, void *);

/* Builds the table of odd powers of the base (1 << (window_bits - 1) entries, each next one
   multiplied by the base squared) and then runs the exponentiation loop over the planned windows
   with func_L39_00511DB0. The table is cleared and freed afterwards. Parameters: base, plan and
   plan_len the window plan, window_bits the window size, max_window the largest window, modulus
   and mont_const its constant, result the output, ctx the context. */
s32 func_L39_00511BA8(void *base, s32 *plan, s32 plan_len, s32 window_bits, s32 max_window, void *modulus, void *mont_const, void *result, void *ctx) {
    S_00511BA8 base_squared;
    S_00511BA8 *table;
    s32 table_size;
    s32 status;
    s32 i;

    func_L39_005128E8((s32 *) &base_squared);
    do {
        table_size = 1 << (window_bits - 1);
        table = func_L39_004F7590(table_size * sizeof(S_00511BA8));
        if (table == 0) {
            table_size = 0;
            status = 0x100;
            break;
        }
        for (i = 0; i < table_size; i++) {
            func_L39_005128E8((s32 *) &table[i]);
        }
        status = func_L39_00512CB0(base, modulus, table);
        if (status != 0) break;
        if (max_window != 1) {
            status = func_L39_00512F78(table, modulus, mont_const, &base_squared);
            if (status != 0) break;
            status = func_L39_00515F90(ctx);
            if (status != 0) break;
            for (i = 1; i < table_size && 2 * i + 1 <= max_window; i++) {
                status = func_L39_00513178(&table[i - 1], &base_squared, modulus, mont_const, &table[i]);
                if (status != 0) break;
            }
            if (status != 0) break;
        }
        status = func_L39_00511DB0(table, table_size, plan, plan_len, mont_const, &base_squared, modulus, result, ctx);
    } while (0);
    if (table != 0) {
        for (i = 0; i < table_size; i++) {
            func_L39_005128F8(&table[i]);
        }
        func_L39_004F7620(table);
    }
    func_L39_005128F8(&base_squared);
    return status;
}
/* localdecomp:end func_L39_00511BA8 */

/* localdecomp:start func_L39_00511DB0 */
extern s32 func_L39_00515F90(void *);
extern s32 func_L39_00512F78(void *, void *, void *, void *);
extern s32 func_L39_00513178(void *, void *, void *, void *, void *);
extern s32 func_L39_00512E18(void *, void *, void *, void *);

typedef struct { s32 cap; s32 n; long *d; } S_00511DB0;

/* Runs the windowed exponentiation: for each pair (squarings, window) from the plan it squares
   the running value the given number of times and then multiplies by the table entry of that
   window. The value moves between work and result, and ends in result out of Montgomery form.
   Parameters: table and table_size the odd powers, plan and plan_len the pairs, mont_const, work
   a spare number, modulus, result the output, ctx the context. */
s32 func_L39_00511DB0(void *table, s32 table_size, s32 *plan, s32 plan_len, void *mont_const, void *work, void *modulus, void *result, void *ctx) {
    S_00511DB0 *powers = table;
    s32 status;
    s32 i;
    s32 squarings;
    s32 window;
    s32 value_in_result;

    do {
        status = func_L39_00515F90(ctx);
        if (status != 0) break;
        status = func_L39_00510EF0((S_00510EF0 *)powers, work);
        if (status != 0) break;
        squarings = plan[0];
        window = plan[1];
        value_in_result = 0;
        for (i = 2;;) {
            status = func_L39_00515F90(ctx);
            if (status != 0) goto result;
            if (value_in_result == 1) {
                status = func_L39_00512F78(result, modulus, mont_const, work);
                if (status != 0) goto result;
                squarings--;
                value_in_result = 0;
            }
            while (squarings > 0) {
                status = func_L39_00512F78(work, modulus, mont_const, result);
                if (status != 0) break;
                squarings--;
                value_in_result = 1;
                if (squarings <= 0) break;
                status = func_L39_00512F78(result, modulus, mont_const, work);
                if (status != 0) break;
                squarings--;
                value_in_result = 0;
            }
            if (status != 0) goto result;
            if (window != 0) {
                window = (window - 1) >> 1;
                if (value_in_result == 0) {
                    status = func_L39_00513178(&powers[window], work, modulus, mont_const, result);
                    if (status != 0) goto result;
                    value_in_result = 1;
                } else {
                    status = func_L39_00513178(&powers[window], result, modulus, mont_const, work);
                    if (status != 0) goto result;
                    value_in_result = 0;
                }
            }
            if (i >= plan_len) break;
            squarings = plan[i];
            window = plan[i + 1];
            i += 2;
            if (squarings == 0) break;
        }
        if (status != 0) break;
        if (value_in_result == 0) {
            status = func_L39_00512E18(work, modulus, mont_const, result);
        } else {
            status = func_L39_00512E18(result, modulus, mont_const, work);
            if (status != 0) break;
            status = func_L39_00510EF0(work, result);
        }
    } while (0);
result:
    return status;
}
/* localdecomp:end func_L39_00511DB0 */

/* localdecomp:start func_L39_00512018 */
typedef struct { s32 a, b, c; } S_00512018;
typedef struct { S_00512018 p, q; } P_00512018;
extern s32 func_L39_005120B0(s32, s32, P_00512018 *, P_00512018 *, s32, s32, s32);
/* Modular exponentiation through two moduli at once, as used by the two prime form of RSA: it
   packs the two moduli and their exponents and calls func_L39_005120B0 with a count of 2.
   Parameters: base the number, modulus1 and modulus2, exponent1 and exponent2, coefficients,
   result and ctx. */
void func_L39_00512018(s32 base, S_00512018 *modulus1, S_00512018 *modulus2, S_00512018 *exponent1, S_00512018 *exponent2, s32 coefficients, s32 result, s32 ctx) {
    P_00512018 moduli;
    P_00512018 exponents;
    moduli.p = *modulus1;
    moduli.q = *modulus2;
    exponents.p = *exponent1;
    exponents.q = *exponent2;
    func_L39_005120B0(base, 2, &moduli, &exponents, coefficients, result, ctx);
}
/* localdecomp:end func_L39_00512018 */

/* localdecomp:start func_L39_005120B0 */
typedef struct { s32 cap; s32 n; long *d; } BN_005120B0;

extern void func_L39_005128F8(void *);
extern void *func_L39_004F7590(s32);
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
extern s32 func_L39_00510EB0(void *, void *);
extern s32 func_L39_00510EF0(S_00510EF0 *, S_00510EF0 *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00511268(void *, void *, void *);
extern s32 func_L39_00511A50(void *, void *, void *, void *, void *);
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00513808(void *, void *, void *);
extern s32 func_L39_005148F8(void *, void *);
extern s32 func_L39_00514BE0(void *, s32, void *, s32, void *, s32 *);
extern s32 func_L39_00515F90(void *);

/* Chinese remainder form of a modular exponentiation: for each of count moduli it reduces the
   input, raises it to that modulus's exponent, then combines the residues one modulus at a time
   into the result. Parameters: input the number, count the number of moduli, moduli and
   exponents, coeff_list the recombination coefficients, result_arg the output, ctx_arg the
   temporaries. */
s32 func_L39_005120B0(s32 input, s32 count, P_00512018 *moduli, P_00512018 *exponents, s32 coeff_list, s32 result_arg, s32 ctx_arg) {
    void *input_num = (void *)input;
    BN_005120B0 *coeffs = (BN_005120B0 *)coeff_list;
    BN_005120B0 *result = (BN_005120B0 *)result_arg;
    void *temps = (void *)ctx_arg;
    BN_005120B0 accum;
    BN_005120B0 tmp;
    s32 sign;
    BN_005120B0 **residues = 0;
    s32 err;
    s32 i;

    func_L39_005128E8((s32 *)&tmp);
    func_L39_005128E8((s32 *)&accum);
    /* Swaps the first two moduli (and exponents); they are swapped back before returning. */
    func_L39_00510EB0(((BN_005120B0 *)moduli), ((BN_005120B0 *)moduli) + 1);
    func_L39_00510EB0(((BN_005120B0 *)exponents), ((BN_005120B0 *)exponents) + 1);
    do {
        if ((err = func_L39_00515F90(temps)) != 0) break;
        residues = func_L39_004F7590(count * 4);
        if (residues == 0) {
            err = 0x100;
            break;
        }
        func_L39_004F74E8(residues, 0, count * 4);
        for (i = 0; i < count; i++) {
            if (i == 0) {
                residues[0] = result;
            } else {
                if ((residues[i] = func_L39_004F7590(sizeof(BN_005120B0))) == 0) {
                    err = 0x100;
                    break;
                }
                func_L39_005128E8((s32 *)residues[i]);
            }
            if ((err = func_L39_00513808(input_num, &((BN_005120B0 *)moduli)[i], &tmp)) != 0) break;
            if ((err = func_L39_00511A50(&tmp, &((BN_005120B0 *)exponents)[i], &((BN_005120B0 *)moduli)[i], residues[i], temps)) != 0) break;
        }
        if (err != 0) break;
        if ((err = func_L39_00510EF0((S_00510EF0 *)((BN_005120B0 *)moduli), (S_00510EF0 *)&accum)) != 0) break;
        for (i = 1; ; i++) {
            if ((err = func_L39_00514BE0(residues[i], 1, residues[0], 1, &tmp, &sign)) != 0) break;
            if (sign < 0) {
                if (func_L39_00510F60(&((BN_005120B0 *)moduli)[i], &tmp) >= 0) {
                    if ((err = func_L39_00511268(&((BN_005120B0 *)moduli)[i], &tmp, residues[i])) != 0) break;
                } else {
                    if ((err = func_L39_00513808(&tmp, &((BN_005120B0 *)moduli)[i], residues[i])) != 0) break;
                    if ((err = func_L39_00511268(&((BN_005120B0 *)moduli)[i], residues[i], &tmp)) != 0) break;
                    func_L39_00510EB0(&tmp, residues[i]);
                }
            } else {
                func_L39_00510EB0(&tmp, residues[i]);
            }
            if ((err = func_L39_00513350(residues[i], &coeffs[i - 1], &tmp)) != 0) break;
            if ((err = func_L39_00513808(&tmp, &((BN_005120B0 *)moduli)[i], residues[i])) != 0) break;
            if (func_L39_00513350(&accum, residues[i], &tmp) != 0) break;
            if (func_L39_005148F8(&tmp, residues[0]) != 0) break;
            if (i >= count - 1) break;
            if ((err = func_L39_00513350(&accum, &((BN_005120B0 *)moduli)[i], &tmp)) != 0) break;
            if ((err = func_L39_00510EB0(&accum, &tmp)) != 0) break;
        }
    } while (0);
    if (residues != 0) {
        for (i = 1; i < count; i++) {
            if (residues[i] != 0) {
                func_L39_005128F8(residues[i]);
                func_L39_004F7620(residues[i]);
            }
        }
        func_L39_004F7620(residues);
    }
    func_L39_005128F8(&tmp);
    func_L39_005128F8(&accum);
    func_L39_00510EB0(((BN_005120B0 *)moduli), ((BN_005120B0 *)moduli) + 1);
    func_L39_00510EB0(((BN_005120B0 *)exponents), ((BN_005120B0 *)exponents) + 1);
    return err;
}
/* localdecomp:end func_L39_005120B0 */

/* localdecomp:start func_L39_00512488 */
extern s32 func_L39_005119F0(s32, s32);
extern s32 func_L39_00512510(s32, s32, s32, s32);
extern s32 func_L39_00512B20(s32, s32, s32, s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s64 *unk8;
} S_00512488;

/* Modular exponentiation for a short exponent: an exponent of 0 gives 1 and one bit gives a copy
   of the base; otherwise an exponent of 3 takes two multiply steps and any other value squares
   the base. Parameters: base, exponent, modulus, result, exp_bits the exponent's bit length, ctx
   the temporaries. */
s32 func_L39_00512488(s32 base, S_00512488 *exponent, s32 modulus, s32 result, s32 exp_bits, s32 ctx)
{
    if (exp_bits < 2) {
        if (*exponent->unk8 == 0) {
            return func_L39_005119F0(1, result);
        }
        return func_L39_00510EF0((S_00510EF0 *)base, (S_00510EF0 *)result);
    }
    if (*exponent->unk8 == 3) {
        return func_L39_00512510(base, modulus, result, ctx);
    }
    return func_L39_00512B20(base, base, modulus, result);
}
/* localdecomp:end func_L39_00512488 */

/* localdecomp:start func_L39_00512510 */
typedef struct { s32 cap; s32 n; long *d; } S_00512510;
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00513470(void *, void *, void *, void *);

/* Computes base^3 mod modulus: squares the base and reduces, then multiplies by the base and
   reduces again. Parameters: base, modulus, result and ctx the temporaries. Returns 0 or an
   error. */
s32 func_L39_00512510(s32 base, s32 modulus, s32 result, s32 ctx) {
    S_00512510 product;
    S_00512510 quotient;
    s32 status;

    func_L39_005128E8((s32 *) &product);
    func_L39_005128E8((s32 *) &quotient);
    do {
        if ((status = func_L39_00513350((void *)base, (void *)base, &product)) != 0) break;
        if ((status = func_L39_00513470(&product, (void *)modulus, &quotient, (void *)result)) != 0) break;
        if ((status = func_L39_00515F90((void *)ctx)) != 0) break;
        if ((status = func_L39_00513350((void *)base, (void *)result, &product)) != 0) break;
        status = func_L39_00513470(&product, (void *)modulus, &quotient, (void *)result);
    } while (0);
    func_L39_005128F8(&product);
    func_L39_005128F8(&quotient);
    return status;
}
/* localdecomp:end func_L39_00512510 */
