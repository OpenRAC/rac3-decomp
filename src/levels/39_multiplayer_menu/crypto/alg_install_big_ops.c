#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00508E58 */
extern s32 bigint_mod_exp(void);
extern void bigint_mod_exp_pair(void);
extern s32 bigint_mod_exp_crt(void);
extern s32 bigint_check_inverse_exists(void);
extern s32 bigint_mod(void);
extern void bigint_gcd(void);
extern s32 bigint_mul_mod(void);

/* Fills a table of seven big number operations: each slot takes the caller's replacement when it
   is non-zero, otherwise the default (modular exponentiation, the two modulus form, the Chinese
   remainder form, the inverse check, modulus, gcd and multiply-modulo). Parameters: table the
   seven slots, the rest the optional replacements. */
void alg_install_big_ops(void **table, void *custom_mod_exp, void *custom_mod_exp_pair, void *custom_mod_exp_crt, void *custom_check_inverse, void *custom_mod, void *custom_gcd, void *custom_mul_mod) {
    if (custom_mod_exp) {
        table[0] = custom_mod_exp;
    } else {
        table[0] = (void *)bigint_mod_exp;
    }
    if (custom_mod_exp_pair) {
        table[1] = custom_mod_exp_pair;
    } else {
        table[1] = (void *)bigint_mod_exp_pair;
    }
    if (custom_mod_exp_crt) {
        table[2] = custom_mod_exp_crt;
    } else {
        table[2] = (void *)bigint_mod_exp_crt;
    }
    if (custom_check_inverse) {
        table[3] = custom_check_inverse;
    } else {
        table[3] = (void *)bigint_check_inverse_exists;
    }
    if (custom_mod) {
        table[4] = custom_mod;
    } else {
        table[4] = (void *)bigint_mod;
    }
    if (custom_gcd) {
        table[5] = custom_gcd;
    } else {
        table[5] = (void *)bigint_gcd;
    }
    if (custom_mul_mod) {
        table[6] = custom_mul_mod;
    } else {
        table[6] = (void *)bigint_mul_mod;
    }
}
/* localdecomp:end func_L39_00508E58 */
