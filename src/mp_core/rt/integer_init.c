#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_integer_init */
/* rt_integer_init: Clear a 32-word integer and put value in its low word. */
void rt_integer_init(u32 *words, u32 value) {
    func_0011D534(words, 0, 128);
    words[0] = value;
}
/* localdecomp:end rt_integer_init */

/* localdecomp:start rt_integer_even */
/* rt_integer_even: Return whether the low bit of words is clear. */
s32 rt_integer_even(const u32 *words) {
    return (*words & 1) == 0;
}
/* localdecomp:end rt_integer_even */

/* localdecomp:start rt_integer_zero */
/* rt_integer_zero: Return 1 when all 32 words are zero and 0 otherwise. */
s32 rt_integer_zero(const u32 *words) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (*words++) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end rt_integer_zero */
TEXT_PADDING(2);

/* localdecomp:start rt_integer_test_bit */
/* rt_integer_test_bit: Return whether bit is set in the word array. */
s32 rt_integer_test_bit(u32 *words, u32 bit) {
    words += bit >> 5;
    return ((1 << bit) & *words) != 0;
}
/* localdecomp:end rt_integer_test_bit */
/* localdecomp:start rt_integer_set_bit */
/* rt_integer_set_bit: Set bit in the word array used by the modular arithmetic routines. */
void rt_integer_set_bit(u32 *words, u32 bit) {
    words += bit >> 5;
    *words |= 1 << bit;
}
/* localdecomp:end rt_integer_set_bit */
/* localdecomp:start rt_integer_add_word */
/* rt_integer_add_word: Add value to the low word of words and propagate carry across at most 32
 * words. */
void rt_integer_add_word(u32 *words, u32 value) {
    u32 i;

    for (i = 0; i < 32; i++, words++) {
        if (i != 0) {
            *words += 1;
            if (*words != 0)
                return;
        } else {
            *words += value;
            if (*words >= value)
                break;
        }
    }
}
/* localdecomp:end rt_integer_add_word */
LINKER_REMNANT("asm/mp_core/remnants", func_0015B990);

extern void *func_0011D380(void *, const void *, u32);
extern void func_0015C688(u32 *, u32);

/* localdecomp:start rt_integer_reduce_copy */
/* rt_integer_reduce_copy: Reduce a temporary copy of src with the supplied modulus and write
 * the 32-word result to dst. */
void rt_integer_reduce_copy(void *dst, const void *src, u32 modulus) {
    u32 copy[32];

    func_0011D380(copy, src, sizeof(copy));
    func_0015C688(copy, modulus);
    func_0011D380(dst, copy, sizeof(copy));
}
/* localdecomp:end rt_integer_reduce_copy */

extern char rt_integer_diagnostic_source[];
extern char rt_modulus_diagnostic[];
extern void assert_failed(char *, s32, char *);
extern void *func_0011D380(void *, const void *, u32);
extern void rt_integer_init(u32 *, u32);
extern s32 rt_integer_zero(const u32 *);
extern void rt_integer_reduce_copy();
extern u32 func_0015C0C4(const u32 *);
extern void func_0015CC7C(u32 *, const u32 *, const u32 *, const u32 *);

LINKER_REMNANT("asm/mp_core/remnants", func_0015B9F8);
/* localdecomp:start rt_modular_power */
/* rt_modular_power: Raise base to exp modulo mod and write the 32-word result to out. This
 * fallback for even moduli squares and multiplies from the low bit of exp. It reports an
 * invalid modulus and copies it to out. */
void rt_modular_power(u32 *out, const u32 *base, const u32 *exp, const u32 *mod) {
    u32 result[32];
    u32 power[32];
    u32 bits;
    u32 i;
    u32 mask;
    u32 wordIndex;

    mask = 1;
    bits = func_0015C0C4(exp);
    rt_integer_reduce_copy(power, base, mod);
    if (rt_integer_zero(mod)) {
        assert_failed(rt_integer_diagnostic_source, 0x2A7, rt_modulus_diagnostic);
        func_0011D380(out, mod, sizeof(result));
        return;
    }
    rt_integer_init(result, 1);
    wordIndex = 0;
    for (i = 0; i < bits; i++) {
        if (i != 0) {
            mask <<= 1;
            func_0015CC7C(power, power, power, mod);
            if (mask == 0) {
                mask = 1;
                wordIndex++;
            }
        }
        if (mask & exp[wordIndex]) {
            func_0015CC7C(result, result, power, mod);
        }
    }
    func_0011D380(out, result, sizeof(result));
}
/* localdecomp:end rt_modular_power */
