#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f64 func_00121E88(const char *, char **);
/* --- end of declarations from other files --- */

typedef struct Bigint_120F70 {
    struct Bigint_120F70 *next;
    s32 sizeClass;
    s32 capacity;
    s32 sign;
    s32 used;
    u32 words[1];
} Bigint_120F70;
typedef struct {
    s32 error;
} ParseContext_120F70;
typedef union {
    double value;
    u32 parts[2];
} DoubleBits_120F70;
extern double mp_powers_of_ten[];
extern double mp_large_powers_of_ten[];
extern double mp_negative_powers_of_ten[];
extern double mp_decimal_overflow_result;
extern Bigint_120F70 *decimal_alloc();
extern void decimal_recycle();
extern Bigint_120F70 *decimal_from_digits();
extern Bigint_120F70 *decimal_from_word();
extern Bigint_120F70 *decimal_multiply();
extern Bigint_120F70 *decimal_scale_fives();
extern Bigint_120F70 *decimal_shift_left();
extern s32 decimal_compare();
extern Bigint_120F70 *decimal_subtract();
extern double double_ulp(double);
extern Bigint_120F70 *decimal_unpack_double();
extern double decimal_ratio();
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start strtod_r */
/* strtod_r: Parse text into a double, storing the first unconsumed character through optional
 * end. Use context for scratch integers and range errors. Return the signed result or zero if
 * no number was found. */
double strtod_r(ParseContext_120F70 *context, const char *text, char **end)
{
    s32 binaryTwos, binaryFives, binaryExponent, decimalTwos, decimalFives, binaryBits, scaleTwos, character, belowTarget, scaleExponent, exponentNegative, index, shift,
        power, digitCount, beforePoint, fractionalDigits, pendingZeros, leadingZeros, negative;
    long exponent;
    const char *cursor, *firstDigit, *exponentStart;
    double distance, signedDistance, adjustment;
    long integerPart;
    unsigned long trailingDigits;
    u32 firstNine;
    DoubleBits_120F70 result, previous;
    Bigint_120F70 *binary, *product, *decimal, *exact, *halfUlp, *difference;

    negative = leadingZeros = pendingZeros = 0;
    result.value = 0.;
    for (cursor = text;; cursor++)
        switch (*cursor) {
        case '-':
            negative = 1;
        case '+':
            if (*++cursor)
                goto break2;
        case 0:
            cursor = text;
            goto ret;
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            continue;
        default:
            goto break2;
        }
break2:
    if (*cursor == '0') {
        leadingZeros = 1;
        while (*++cursor == '0')
            ;
        if (!*cursor)
            goto ret;
    }
    firstDigit = cursor;
    firstNine = trailingDigits = 0;
    for (digitCount = fractionalDigits = 0; (character = *cursor) >= '0' && character <= '9'; digitCount++, cursor++)
        if (digitCount < 9)
            firstNine = 10 * firstNine + character - '0';
        else if (digitCount < 16)
            trailingDigits = 10 * trailingDigits + character - '0';
    beforePoint = digitCount;
    if (character == '.') {
        character = *++cursor;
        if (!digitCount) {
            for (; character == '0'; character = *++cursor)
                pendingZeros++;
            if (character > '0' && character <= '9') {
                firstDigit = cursor;
                fractionalDigits += pendingZeros;
                pendingZeros = 0;
                goto have_dig;
            }
            goto dig_done;
        }
        for (; character >= '0' && character <= '9'; character = *++cursor) {
        have_dig:
            pendingZeros++;
            if (character -= '0') {
                fractionalDigits += pendingZeros;
                for (index = 1; index < pendingZeros; index++)
                    if (digitCount++ < 9)
                        firstNine *= 10;
                    else if (digitCount <= 15 + 1)
                        trailingDigits *= 10;
                if (digitCount++ < 9)
                    firstNine = 10 * firstNine + character;
                else if (digitCount <= 15 + 1)
                    trailingDigits = 10 * trailingDigits + character;
                pendingZeros = 0;
            }
        }
    }
dig_done:
    exponent = 0;
    if (character == 'e' || character == 'E') {
        if (!digitCount && !pendingZeros && !leadingZeros) {
            cursor = text;
            goto ret;
        }
        text = cursor;
        exponentNegative = 0;
        switch (character = *++cursor) {
        case '-':
            exponentNegative = 1;
        case '+':
            character = *++cursor;
        }
        if (character >= '0' && character <= '9') {
            while (character == '0')
                character = *++cursor;
            if (character > '0' && character <= '9') {
                exponent = character - '0';
                exponentStart = cursor;
                while ((character = *++cursor) >= '0' && character <= '9')
                    exponent = 10 * exponent + character - '0';
                if (cursor - exponentStart > 8)
                    exponent = 9999999L;
                if (exponentNegative)
                    exponent = -exponent;
            } else
                exponent = 0;
        } else
            cursor = text;
    }
    if (!digitCount) {
        if (!pendingZeros && !leadingZeros)
            cursor = text;
        goto ret;
    }
    scaleExponent = exponent -= fractionalDigits;

    if (!beforePoint)
        beforePoint = digitCount;
    power = digitCount < 15 + 1 ? digitCount : 15 + 1;
    result.value = firstNine;
    if (power > 9)
        result.value = mp_powers_of_ten[power - 9] * result.value + trailingDigits;
    exact = 0;
    /* newlib's nd <= DBL_DIG fast path is compiled out: it needs FLT_ROUNDS == 1, and this
     * toolchain's FLT_ROUNDS is 0 (which also adds the aadj1 += 0.5 below). */
    scaleExponent += digitCount - power;

    if (scaleExponent > 0) {
        if ((index = scaleExponent & 15) != 0)
            result.value *= mp_powers_of_ten[index];
        if (scaleExponent &= ~15) {
            if (scaleExponent > 308) {
            ovfl:
                context->error = 34;
                result.value = mp_decimal_overflow_result;
                if (exact)
                    goto retfree;
                goto ret;
            }
            if (scaleExponent >>= 4) {
                for (shift = 0; scaleExponent > 1; shift++, scaleExponent >>= 1)
                    if (scaleExponent & 1)
                        result.value *= mp_large_powers_of_ten[shift];
                result.parts[1] -= 53 * 0x100000;
                result.value *= mp_large_powers_of_ten[shift];
                if ((trailingDigits = result.parts[1] & 0x7ff00000) > 0x100000 * (1024 + 1023 - 53))
                    goto ovfl;
                if (trailingDigits > 0x100000 * (1024 + 1023 - 1 - 53)) {
                    result.parts[1] = 0xfffff | 0x100000 * (1024 + 1023 - 1);
                    result.parts[0] = 0xffffffff;
                } else
                    result.parts[1] += 53 * 0x100000;
            }
        }
    } else if (scaleExponent < 0) {
        scaleExponent = -scaleExponent;
        if ((index = scaleExponent & 15) != 0)
            result.value /= mp_powers_of_ten[index];
        if (scaleExponent &= ~15) {
            scaleExponent >>= 4;
            if (scaleExponent >= 1 << 5)
                goto undfl;
            for (shift = 0; scaleExponent > 1; shift++, scaleExponent >>= 1)
                if (scaleExponent & 1)
                    result.value *= mp_negative_powers_of_ten[shift];
            previous.value = result.value;
            result.value *= mp_negative_powers_of_ten[shift];
            if (!result.value) {
                result.value = 2. * previous.value;
                result.value *= mp_negative_powers_of_ten[shift];
                if (!result.value) {
                undfl:
                    result.value = 0.;
                    context->error = 34;
                    if (exact)
                        goto retfree;
                    goto ret;
                }
                result.parts[1] = 0;
                result.parts[0] = 1;
            }
        }
    }

    /* Recover the exact decimal integer to check the initial floating point estimate. */
    exact = decimal_from_digits(context, firstDigit, beforePoint, digitCount, firstNine);

    for (;;) {
        decimal = decimal_alloc(context, exact->sizeClass);
        func_0011D380((char *)&decimal->sign, (char *)&exact->sign, exact->used * sizeof(s32) + 2 * sizeof(s32));
        binary = decimal_unpack_double(context, result.value, &binaryExponent, &binaryBits);
        halfUlp = decimal_from_word(context, 1);

        if (exponent >= 0) {
            binaryTwos = binaryFives = 0;
            decimalTwos = decimalFives = exponent;
        } else {
            binaryTwos = binaryFives = -exponent;
            decimalTwos = decimalFives = 0;
        }
        if (binaryExponent >= 0)
            binaryTwos += binaryExponent;
        else
            decimalTwos -= binaryExponent;
        scaleTwos = binaryTwos;
        index = binaryExponent + binaryBits - 1;
        if (index < -1022)
            shift = binaryExponent + (53 + 1022);
        else
            shift = 53 + 1 - binaryBits;
        binaryTwos += shift;
        decimalTwos += shift;
        index = binaryTwos < decimalTwos ? binaryTwos : decimalTwos;
        if (index > scaleTwos)
            index = scaleTwos;
        if (index > 0) {
            binaryTwos -= index;
            decimalTwos -= index;
            scaleTwos -= index;
        }
        if (binaryFives > 0) {
            halfUlp = decimal_scale_fives(context, halfUlp, binaryFives);
            product = decimal_multiply(context, halfUlp, binary);
            decimal_recycle(context, binary);
            binary = product;
        }
        if (binaryTwos > 0)
            binary = decimal_shift_left(context, binary, binaryTwos);
        if (decimalFives > 0)
            decimal = decimal_scale_fives(context, decimal, decimalFives);
        if (decimalTwos > 0)
            decimal = decimal_shift_left(context, decimal, decimalTwos);
        if (scaleTwos > 0)
            halfUlp = decimal_shift_left(context, halfUlp, scaleTwos);
        /* Compare the scaled error with half the gap between adjacent doubles. */
        difference = decimal_subtract(context, binary, decimal);
        belowTarget = difference->sign;
        difference->sign = 0;
        index = decimal_compare(difference, halfUlp);
        if (index < 0) {
            if (belowTarget || result.parts[0] || result.parts[1] & 0xfffff)
                break;
            difference = decimal_shift_left(context, difference, 1);
            if (decimal_compare(difference, halfUlp) > 0)
                goto drop_down;
            break;
        }
        if (index == 0) {
            if (belowTarget) {
                if ((result.parts[1] & 0xfffff) == 0xfffff && result.parts[0] == 0xffffffff) {
                    result.parts[1] = (result.parts[1] & 0x7ff00000) + 0x100000;
                    result.parts[0] = 0;
                    break;
                }
            } else if (!(result.parts[1] & 0xfffff) && !result.parts[0]) {
            drop_down:
                integerPart = (result.parts[1] & 0x7ff00000) - 0x100000;
                result.parts[1] = integerPart | 0xfffff;
                result.parts[0] = 0xffffffff;
                break;
            }
            if (!(result.parts[0] & 1))
                break;
            if (belowTarget)
                result.value += double_ulp(result.value);
            else {
                result.value -= double_ulp(result.value);
                if (!result.value)
                    goto undfl;
            }
            break;
        }
        if ((distance = decimal_ratio(difference, halfUlp)) <= 2.) {
            if (belowTarget)
                distance = signedDistance = 1.;
            else if (result.parts[0] || result.parts[1] & 0xfffff) {
                if (result.parts[0] == 1 && !result.parts[1])
                    goto undfl;
                distance = 1.;
                signedDistance = -1.;
            } else {
                if (distance < 2. / 2)
                    distance = 1. / 2;
                else
                    distance *= 0.5;
                signedDistance = -distance;
            }
        } else {
            distance *= 0.5;
            signedDistance = belowTarget ? distance : -distance;
            signedDistance += 0.5;
        }
        firstNine = result.parts[1] & 0x7ff00000;

        if (firstNine == 0x100000 * (1024 + 1023 - 1)) {
            previous.value = result.value;
            result.parts[1] -= 53 * 0x100000;
            adjustment = signedDistance * double_ulp(result.value);
            result.value += adjustment;
            if ((result.parts[1] & 0x7ff00000) >= 0x100000 * (1024 + 1023 - 53)) {
                if (previous.parts[1] == (0xfffff | 0x100000 * (1024 + 1023 - 1)) && previous.parts[0] == 0xffffffff)
                    goto ovfl;
                result.parts[1] = 0xfffff | 0x100000 * (1024 + 1023 - 1);
                result.parts[0] = 0xffffffff;
                goto cont;
            } else
                result.parts[1] += 53 * 0x100000;
        } else {
            if (firstNine <= (53 - 1) * 0x100000 && distance >= 1.) {
                signedDistance = (double)(s32)(distance + 0.5);
                if (!belowTarget)
                    signedDistance = -signedDistance;
            }
            adjustment = signedDistance * double_ulp(result.value);
            result.value += adjustment;
        }
        trailingDigits = result.parts[1] & 0x7ff00000;
        if (firstNine == trailingDigits) {
            integerPart = distance;
            distance -= integerPart;
            if (belowTarget || result.parts[0] || result.parts[1] & 0xfffff) {
                if (distance < .4999999 || distance > .5000001)
                    break;
            } else if (distance < .4999999 / 2)
                break;
        }
    cont:
        decimal_recycle(context, binary);
        decimal_recycle(context, decimal);
        decimal_recycle(context, halfUlp);
        decimal_recycle(context, difference);
    }
retfree:
    decimal_recycle(context, binary);
    decimal_recycle(context, decimal);
    decimal_recycle(context, halfUlp);
    decimal_recycle(context, exact);
    decimal_recycle(context, difference);
ret:
    if (end)
        *end = (char *)cursor;
    return negative ? -result.value : result.value;
}
/* localdecomp:end strtod_r */

extern void *mp_libc_context[];
extern double strtod_r(ParseContext_120F70 *, const char *, char **);

/* localdecomp:start func_00121E88 */
/* strtod: Parse text with the current context. Return the double and store the first
 * unconsumed position if end is supplied. */
f64 func_00121E88(const char *text, char **end) {
    return strtod_r(mp_libc_context[0], text, end);
}
/* localdecomp:end func_00121E88 */
