#include "common.h"
#include "structs/mp_libc_dtoa.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start decimal_quotient_digit */
extern s32 decimal_compare_00119238(Bigint_1171C8 *, Bigint_1171C8 *);

/* decimal_quotient_digit: Return one decimal digit of dividend divided by divisor. Leave the
 * remainder in dividend for the next digit. */
s32 decimal_quotient_digit(Bigint_1171C8 *dividend, Bigint_1171C8 *divisor)
{
    s32 topIndex;
    s32 borrow, lowDiff;
    u32 carry, digit, lowProduct;
    u32 *numeratorWord, *numeratorTop, *divisorWord, *divisorTop;
    s32 highDiff;
    u32 factor, highProduct;

    topIndex = divisor->used;
    if (dividend->used < topIndex) {
        return 0;
    }
    divisorWord = divisor->words;
    divisorTop = divisorWord + --topIndex;
    numeratorWord = dividend->words;
    numeratorTop = numeratorWord + topIndex;
    /* Bias the estimate low so the first subtraction cannot overshoot. */
    digit = *numeratorTop / (*divisorTop + 1);
    if (digit) {
        borrow = 0;
        carry = 0;
        do {
            factor = *divisorWord++;
            lowProduct = (factor & 0xFFFF) * digit + carry;
            highProduct = (factor >> 16) * digit + (lowProduct >> 16);
            carry = highProduct >> 16;
            lowDiff = (*numeratorWord & 0xFFFF) - (lowProduct & 0xFFFF) + borrow;
            borrow = lowDiff >> 16;
            highDiff = (*numeratorWord >> 16) - (highProduct & 0xFFFF) + borrow;
            borrow = highDiff >> 16;
            ((u16 *)numeratorWord)[1] = (u16)highDiff;
            ((u16 *)numeratorWord)[0] = (u16)lowDiff;
            numeratorWord++;
        } while (divisorWord <= divisorTop);
        if (!*numeratorTop) {
            numeratorWord = dividend->words;
            while (--numeratorTop > numeratorWord && !*numeratorTop) {
                --topIndex;
            }
            dividend->used = topIndex;
        }
    }
    if (decimal_compare_00119238(dividend, divisor) >= 0) {
        digit++;
        borrow = 0;
        carry = 0;
        numeratorWord = dividend->words;
        divisorWord = divisor->words;
        do {
            factor = *divisorWord++;
            lowProduct = (factor & 0xFFFF) + carry;
            highProduct = (factor >> 16) + (lowProduct >> 16);
            carry = highProduct >> 16;
            lowDiff = (*numeratorWord & 0xFFFF) - (lowProduct & 0xFFFF) + borrow;
            borrow = lowDiff >> 16;
            highDiff = (*numeratorWord >> 16) - (highProduct & 0xFFFF) + borrow;
            borrow = highDiff >> 16;
            ((u16 *)numeratorWord)[1] = (u16)highDiff;
            ((u16 *)numeratorWord)[0] = (u16)lowDiff;
            numeratorWord++;
        } while (divisorWord <= divisorTop);
        numeratorWord = dividend->words;
        numeratorTop = numeratorWord + topIndex;
        if (!*numeratorTop) {
            while (--numeratorTop > numeratorWord && !*numeratorTop) {
                --topIndex;
            }
            dividend->used = topIndex;
        }
    }
    return digit;
}
/* localdecomp:end decimal_quotient_digit */

extern s32 decimal_compare();
extern s32 decimal_quotient_digit();

/* localdecomp:start dtoa_r */
typedef union {
    double value;
    u32 parts[2];
} DoubleBits_1173F8;
typedef struct DecimalContext_1173F8 {
    u8 pad0[0x40];
    Bigint_1171C8 *result;
    s32 resultClass;
} DecimalContext_1173F8;
extern double mp_powers_of_ten[];
extern double mp_large_powers_of_ten[];

/* dtoa_r: Format value into digits owned by context. Mode selects shortest, significant or
 * fractional digits. Return the string and report the decimal point and sign. If supplied,
 * end receives the position past the digits. */
char *dtoa_r(DecimalContext_1173F8 *context, double value, s32 mode, s32 digits, s32 *decimalPoint, s32 *negative, char **end)
{
    extern void *decimal_alloc();
    extern void decimal_recycle();
    extern void *decimal_multiply_add();
    extern struct Big_11ADB0 *decimal_unpack_double();
    extern struct Big_11A718 *decimal_from_word();
    extern void *decimal_scale_fives();
    extern struct Bigint_0011A750 *decimal_multiply();
    extern struct Bigint_0011AA60 *decimal_shift_left();
    extern struct Bigint_0011AC20 *decimal_subtract();
    extern s32 func_0011D9D8();
    extern void *func_0011D380();
    s32 significantBits, numTwos, numFives, binaryExponent, digit, index, errorUnits, limit, savedLimit, shorterLimit, shift, comparison, exponent, savedExponent,
        checkExponent, useMargins, marginTwos, marginFives, denTwos, denFives, exactPowerOfTwo, tryFast;
    DoubleBits_1173F8 scaled, normalized, tolerance;
    s32 wholeDigit;
    s32 subnormal;
    u32 leadingBits;
    Bigint_1171C8 *numerator, *product, *difference, *lower, *upper, *denominator;
    double estimate;
    char *cursor, *start;

    scaled.value = value;

    if (context->result) {
        context->result->sizeClass = context->resultClass;
        context->result->capacity = 1 << context->resultClass;
        decimal_recycle(context, context->result);
        context->result = 0;
    }

    if (scaled.parts[1] & 0x80000000) {
        *negative = 1;
        scaled.parts[1] &= ~0x80000000;
    } else {
        *negative = 0;
    }

    if ((scaled.parts[1] & 0x7ff00000) == 0x7ff00000) {
        *decimalPoint = 9999;
        cursor = !scaled.parts[0] && !(scaled.parts[1] & 0xfffff) ? "Infinity" : "NaN";
        if (end) {
            *end = cursor[3] ? cursor + 8 : cursor + 3;
        }
        return cursor;
    }
    if (!scaled.value) {
        *decimalPoint = 1;
        cursor = "0";
        if (end) {
            *end = cursor + 1;
        }
        return cursor;
    }

    numerator = (Bigint_1171C8 *)decimal_unpack_double(context, scaled.value, &binaryExponent, &significantBits);
    if ((index = (s32)(scaled.parts[1] >> 20 & (0x7ff00000 >> 20))) != 0) {
        normalized.value = scaled.value;
        normalized.parts[1] &= 0xfffff;
        normalized.parts[1] |= 0x3ff00000;
        index -= 1023;
        subnormal = 0;
    } else {
        index = significantBits + binaryExponent + (1023 + (53 - 1) - 1);
        leadingBits = index > 32 ? scaled.parts[1] << (64 - index) | scaled.parts[0] >> (index - 32) : scaled.parts[0] << (32 - index);
        normalized.value = leadingBits;
        normalized.parts[1] -= 31 * 0x100000;
        index -= (1023 + (53 - 1) - 1) + 1;
        subnormal = 1;
    }
    estimate = (normalized.value - 1.5) * 0.289529654602168 + 0.1760912590558 + index * 0.301029995663981;
    exponent = (s32)estimate;
    if (estimate < 0. && estimate != exponent) {
        exponent--;
    }
    checkExponent = 1;
    if (exponent >= 0 && exponent <= 22) {
        if (scaled.value < mp_powers_of_ten[exponent]) {
            exponent--;
        }
        checkExponent = 0;
    }
    shift = significantBits - index - 1;
    if (shift >= 0) {
        numTwos = 0;
        denTwos = shift;
    } else {
        numTwos = -shift;
        denTwos = 0;
    }
    if (exponent >= 0) {
        numFives = 0;
        denFives = exponent;
        denTwos += exponent;
    } else {
        numTwos -= exponent;
        numFives = -exponent;
        denFives = 0;
    }
    if (mode < 0 || mode > 9) {
        mode = 0;
    }
    tryFast = 1;
    if (mode > 5) {
        mode -= 4;
        tryFast = 0;
    }
    useMargins = 1;
    limit = shorterLimit = -1;
    /* Modes 0 and 1 find a short representation. The other modes use the requested precision. */
    switch (mode) {
    case 0:
    case 1:
        index = 18;
        digits = 0;
        break;
    case 2:
        useMargins = 0;
        /* fallthrough */
    case 4:
        if (digits <= 0) {
            digits = 1;
        }
        limit = shorterLimit = index = digits;
        break;
    case 3:
        useMargins = 0;
        /* fallthrough */
    case 5:
        index = digits + exponent + 1;
        limit = index;
        shorterLimit = index - 1;
        if (index <= 0) {
            index = 1;
        }
    }
    shift = sizeof(u32);
    for (context->resultClass = 0; sizeof(Bigint_1171C8) - sizeof(u32) + shift <= index; shift <<= 1) {
        context->resultClass++;
    }
    context->result = (Bigint_1171C8 *)decimal_alloc(context, context->resultClass);
    cursor = start = (char *)context->result;

    if (limit >= 0 && limit <= 14 && tryFast) {
        index = 0;
        normalized.value = scaled.value;
        savedExponent = exponent;
        savedLimit = limit;
        errorUnits = 2;
        if (exponent > 0) {
            estimate = mp_powers_of_ten[exponent & 0xf];
            shift = exponent >> 4;
            if (shift & 0x10) {
                shift &= 0x10 - 1;
                scaled.value /= mp_large_powers_of_ten[5 - 1];
                errorUnits++;
            }
            for (; shift; shift >>= 1, index++) {
                if (shift & 1) {
                    errorUnits++;
                    estimate *= mp_large_powers_of_ten[index];
                }
            }
            scaled.value /= estimate;
        } else if ((comparison = -exponent) != 0) {
            scaled.value *= mp_powers_of_ten[comparison & 0xf];
            for (shift = comparison >> 4; shift; shift >>= 1, index++) {
                if (shift & 1) {
                    errorUnits++;
                    scaled.value *= mp_large_powers_of_ten[index];
                }
            }
        }
        if (checkExponent && scaled.value < 1. && limit > 0) {
            if (shorterLimit <= 0) {
                goto fast_failed;
            }
            limit = shorterLimit;
            exponent--;
            scaled.value *= 10.;
            errorUnits++;
        }
        tolerance.value = errorUnits * scaled.value + 7.;
        tolerance.parts[1] -= (53 - 1) * 0x100000;
        if (limit == 0) {
            denominator = upper = 0;
            scaled.value -= 5.;
            if (scaled.value > tolerance.value) {
                goto one_digit;
            }
            if (scaled.value < -tolerance.value) {
                goto no_digits;
            }
            goto fast_failed;
        }
        if (useMargins) {
            tolerance.value = 0.5 / mp_powers_of_ten[limit - 1] - tolerance.value;
            for (index = 0;;) {
                wholeDigit = scaled.value;
                scaled.value -= wholeDigit;
                *cursor++ = '0' + (s32)wholeDigit;
                if (scaled.value < tolerance.value) {
                    goto ret1;
                }
                if (1. - scaled.value < tolerance.value) {
                    goto bump_up;
                }
                if (++index >= limit) {
                    break;
                }
                tolerance.value *= 10.;
                scaled.value *= 10.;
            }
        } else {
            tolerance.value *= mp_powers_of_ten[limit - 1];
            for (index = 1;; index++, scaled.value *= 10.) {
                wholeDigit = scaled.value;
                scaled.value -= wholeDigit;
                *cursor++ = '0' + (s32)wholeDigit;
                if (index == limit) {
                    if (scaled.value > 0.5 + tolerance.value) {
                        goto bump_up;
                    } else if (scaled.value < 0.5 - tolerance.value) {
                        while (*--cursor == '0') {
                        }
                        cursor++;
                        goto ret1;
                    }
                    break;
                }
            }
        }
    fast_failed:
        cursor = start;
        scaled.value = normalized.value;
        exponent = savedExponent;
        limit = savedLimit;
    }

    if (binaryExponent >= 0 && exponent <= 14) {
        estimate = mp_powers_of_ten[exponent];
        if (digits < 0 && limit <= 0) {
            denominator = upper = 0;
            if (limit < 0 || scaled.value <= 5 * estimate) {
                goto no_digits;
            }
            goto one_digit;
        }
        for (index = 1;; index++) {
            wholeDigit = scaled.value / estimate;
            scaled.value -= wholeDigit * estimate;
            *cursor++ = '0' + (s32)wholeDigit;
            if (index == limit) {
                scaled.value += scaled.value;
                if (scaled.value > estimate || (scaled.value == estimate && wholeDigit & 1)) {
                bump_up:
                    while (*--cursor == '9') {
                        if (cursor == start) {
                            exponent++;
                            *cursor = '0';
                            break;
                        }
                    }
                    ++*cursor++;
                }
                break;
            }
            if (!(scaled.value *= 10.)) {
                break;
            }
        }
        goto ret1;
    }

    marginTwos = numTwos;
    marginFives = numFives;
    upper = lower = 0;
    if (useMargins) {
        if (mode < 2) {
            index = subnormal ? binaryExponent + (1023 + (53 - 1) - 1 + 1) : 1 + 53 - significantBits;
        } else {
            shift = limit - 1;
            if (marginFives >= shift) {
                marginFives -= shift;
            } else {
                denFives += shift -= marginFives;
                numFives += shift;
                marginFives = 0;
            }
            if ((index = limit) < 0) {
                marginTwos -= index;
                index = 0;
            }
        }
        numTwos += index;
        denTwos += index;
        /* Track the rounding margins in the same units as the numerator. */
        upper = (Bigint_1171C8 *)decimal_from_word(context, 1);
    }
    if (marginTwos > 0 && denTwos > 0) {
        index = marginTwos < denTwos ? marginTwos : denTwos;
        numTwos -= index;
        marginTwos -= index;
        denTwos -= index;
    }
    if (numFives > 0) {
        if (useMargins) {
            if (marginFives > 0) {
                upper = (Bigint_1171C8 *)decimal_scale_fives(context, upper, marginFives);
                product = (Bigint_1171C8 *)decimal_multiply(context, upper, numerator);
                decimal_recycle(context, numerator);
                numerator = product;
            }
            if ((shift = numFives - marginFives) != 0) {
                numerator = (Bigint_1171C8 *)decimal_scale_fives(context, numerator, shift);
            }
        } else {
            numerator = (Bigint_1171C8 *)decimal_scale_fives(context, numerator, numFives);
        }
    }
    denominator = (Bigint_1171C8 *)decimal_from_word(context, 1);
    if (denFives > 0) {
        denominator = (Bigint_1171C8 *)decimal_scale_fives(context, denominator, denFives);
    }

    exactPowerOfTwo = 0;
    if (mode < 2) {
        if (!scaled.parts[0] && !(scaled.parts[1] & 0xfffff) && scaled.parts[1] & 0x7ff00000) {
            numTwos += 1;
            denTwos += 1;
            exactPowerOfTwo = 1;
        }
    }

    if ((index = ((denFives ? 32 - func_0011D9D8(denominator->words[denominator->used - 1]) : 1) + denTwos) & 0x1f) != 0) {
        index = 32 - index;
    }
    if (index > 4) {
        index -= 4;
        numTwos += index;
        marginTwos += index;
        denTwos += index;
    } else if (index < 4) {
        index += 28;
        numTwos += index;
        marginTwos += index;
        denTwos += index;
    }
    if (numTwos > 0) {
        numerator = (Bigint_1171C8 *)decimal_shift_left(context, numerator, numTwos);
    }
    if (denTwos > 0) {
        denominator = (Bigint_1171C8 *)decimal_shift_left(context, denominator, denTwos);
    }
    if (checkExponent) {
        if (decimal_compare(numerator, denominator) < 0) {
            exponent--;
            numerator = (Bigint_1171C8 *)decimal_multiply_add(context, numerator, 10, 0);
            if (useMargins) {
                upper = (Bigint_1171C8 *)decimal_multiply_add(context, upper, 10, 0);
            }
            limit = shorterLimit;
        }
    }
    if (limit <= 0 && mode > 2) {
        if (limit < 0 || decimal_compare(numerator, denominator = (Bigint_1171C8 *)decimal_multiply_add(context, denominator, 5, 0)) <= 0) {
        no_digits:
            exponent = -1 - digits;
            goto ret;
        }
    one_digit:
        *cursor++ = '1';
        exponent++;
        goto ret;
    }
    if (useMargins) {
        if (marginTwos > 0) {
            upper = (Bigint_1171C8 *)decimal_shift_left(context, upper, marginTwos);
        }

        lower = upper;
        if (exactPowerOfTwo) {
            upper = (Bigint_1171C8 *)decimal_alloc(context, upper->sizeClass);
            func_0011D380((char *)&upper->sign, (char *)&lower->sign, lower->used * sizeof(s32) + 2 * sizeof(int));
            upper = (Bigint_1171C8 *)decimal_shift_left(context, upper, 1);
        }

        for (index = 1;; index++) {
            /* Each division leaves the remainder for the next digit. */
            digit = decimal_quotient_digit(numerator, denominator) + '0';
            shift = decimal_compare(numerator, lower);
            difference = (Bigint_1171C8 *)decimal_subtract(context, denominator, upper);
            comparison = difference->sign ? 1 : decimal_compare(numerator, difference);
            decimal_recycle(context, difference);
            if (comparison == 0 && !mode && !(scaled.parts[0] & 1)) {
                if (digit == '9') {
                    goto round_9_up;
                }
                if (shift > 0) {
                    digit++;
                }
                *cursor++ = digit;
                goto ret;
            }
            if (shift < 0 || (shift == 0 && !mode && !(scaled.parts[0] & 1))) {
                if (comparison > 0) {
                    numerator = (Bigint_1171C8 *)decimal_shift_left(context, numerator, 1);
                    comparison = decimal_compare(numerator, denominator);
                    if ((comparison > 0 || (comparison == 0 && digit & 1)) && digit++ == '9') {
                        goto round_9_up;
                    }
                }
                *cursor++ = digit;
                goto ret;
            }
            if (comparison > 0) {
                if (digit == '9') {
                round_9_up:
                    *cursor++ = '9';
                    goto roundoff;
                }
                *cursor++ = digit + 1;
                goto ret;
            }
            *cursor++ = digit;
            if (index == limit) {
                break;
            }
            numerator = (Bigint_1171C8 *)decimal_multiply_add(context, numerator, 10, 0);
            if (lower == upper) {
                lower = upper = (Bigint_1171C8 *)decimal_multiply_add(context, upper, 10, 0);
            } else {
                lower = (Bigint_1171C8 *)decimal_multiply_add(context, lower, 10, 0);
                upper = (Bigint_1171C8 *)decimal_multiply_add(context, upper, 10, 0);
            }
        }
    } else {
        for (index = 1;; index++) {
            *cursor++ = digit = decimal_quotient_digit(numerator, denominator) + '0';
            if (index >= limit) {
                break;
            }
            numerator = (Bigint_1171C8 *)decimal_multiply_add(context, numerator, 10, 0);
        }
    }

    numerator = (Bigint_1171C8 *)decimal_shift_left(context, numerator, 1);
    shift = decimal_compare(numerator, denominator);
    if (shift > 0 || (shift == 0 && digit & 1)) {
    roundoff:
        while (*--cursor == '9') {
            if (cursor == start) {
                exponent++;
                *cursor++ = '1';
                goto ret;
            }
        }
        ++*cursor++;
    } else {
        while (*--cursor == '0') {
        }
        cursor++;
    }
ret:
    decimal_recycle(context, denominator);
    if (upper) {
        if (lower && lower != upper) {
            decimal_recycle(context, lower);
        }
        decimal_recycle(context, upper);
    }
ret1:
    decimal_recycle(context, numerator);
    *cursor = 0;
    *decimalPoint = exponent + 1;
    if (end) {
        *end = cursor;
    }
    return start;
}
/* localdecomp:end dtoa_r */
TEXT_FILL(1);

/* localdecomp:start environment_lock */
/* environment_lock: Begin environment access for context. The lock hook does nothing in this
 * runtime. */
void environment_lock(void *context) {
}
/* localdecomp:end environment_lock */

/* localdecomp:start environment_unlock */
/* environment_unlock: End environment access for context. The matching unlock hook also does
 * nothing. */
void environment_unlock(void *context) {
}
/* localdecomp:end environment_unlock */
