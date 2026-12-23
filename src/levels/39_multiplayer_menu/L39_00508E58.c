#include "common.h"

/* localdecomp:start func_L39_00508E58 */
extern s32 func_L39_00511A50(void);
extern void func_L39_00512018(void);
extern s32 func_L39_005120B0(void);
extern s32 func_L39_00512BA8(void);
extern s32 func_L39_00513808(void);
extern void func_L39_00513FA0(void);
extern s32 func_L39_00512B20(void);

/* Fills a table of seven big number operations: each slot takes the caller's replacement when it
   is non-zero, otherwise the default (modular exponentiation, the two modulus form, the Chinese
   remainder form, the inverse check, modulus, gcd and multiply-modulo). Parameters: table the
   seven slots, the rest the optional replacements. */
void func_L39_00508E58(void **table, void *custom_mod_exp, void *custom_mod_exp_pair, void *custom_mod_exp_crt, void *custom_check_inverse, void *custom_mod, void *custom_gcd, void *custom_mul_mod) {
    if (custom_mod_exp) {
        table[0] = custom_mod_exp;
    } else {
        table[0] = (void *)func_L39_00511A50;
    }
    if (custom_mod_exp_pair) {
        table[1] = custom_mod_exp_pair;
    } else {
        table[1] = (void *)func_L39_00512018;
    }
    if (custom_mod_exp_crt) {
        table[2] = custom_mod_exp_crt;
    } else {
        table[2] = (void *)func_L39_005120B0;
    }
    if (custom_check_inverse) {
        table[3] = custom_check_inverse;
    } else {
        table[3] = (void *)func_L39_00512BA8;
    }
    if (custom_mod) {
        table[4] = custom_mod;
    } else {
        table[4] = (void *)func_L39_00513808;
    }
    if (custom_gcd) {
        table[5] = custom_gcd;
    } else {
        table[5] = (void *)func_L39_00513FA0;
    }
    if (custom_mul_mod) {
        table[6] = custom_mul_mod;
    } else {
        table[6] = (void *)func_L39_00512B20;
    }
}
/* localdecomp:end func_L39_00508E58 */
