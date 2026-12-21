#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 decimal_compare();
/* --- end of declarations from other files --- */

/* newlib mprec.c (Balloc .. ratio), one translation unit as in boot_elf's
 * src/boot_elf/core/11A3F8.c: multadd only gets retail's bnez with Balloc and
 * Bfree defined in the same unit. */

typedef struct _Bigint {
    struct _Bigint *next;
    s32 sizeClass;
    s32 capacity;
    s32 sign;
    s32 used;
    u32 words[1];
} Bigint;

typedef struct {
    u8 pad[0x48];
    Bigint *powersOfFive;
    Bigint **freeLists;
} DecimalContext_11D6C8;

typedef union {
    f64 value;
    s64 bits;
    struct {
        u32 low;
        s32 high;
    } words;
} DoubleBits;

typedef union {
    f64 value;
    struct {
        u32 low;
        u32 high;
    } word;
} NormalizedDouble_11E280;

typedef union {
    double value64;
    u32 parts[2];
} DoubleParts_11E418;

extern void *calloc_r(void *, u32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern double func_001319E8(double, double);
extern const s32 mp_small_powers_of_five[];

/* localdecomp:start decimal_alloc */
/* decimal_alloc: Return a cleared integer header with capacity for two to the power sizeClass
 * words. Reuse a free entry in context or allocate one. Return null on failure. */
Bigint *decimal_alloc(DecimalContext_11D6C8 *context, s32 sizeClass) {
    s32 capacity;
    Bigint *number;
    if (context->freeLists == 0) {
        context->freeLists = (Bigint **)calloc_r(context, 4, 16);
        if (context->freeLists == 0) {
            return 0;
        }
    }
    if ((number = context->freeLists[sizeClass]) != 0) {
        context->freeLists[sizeClass] = number->next;
    } else {
        capacity = 1 << sizeClass;
        number = (Bigint *)calloc_r(context, 1, 0x18 + (capacity - 1) * 4);
        if (number == 0) {
            return 0;
        }
        number->sizeClass = sizeClass;
        number->capacity = capacity;
    }
    number->sign = number->used = 0;
    return number;
}
/* localdecomp:end decimal_alloc */

/* localdecomp:start decimal_recycle */
/* decimal_recycle: Push number onto the free list for its size class in context. Ignore null. */
void decimal_recycle(DecimalContext_11D6C8 *context, Bigint *number) {
    if (number != 0) {
        Bigint **lists = context->freeLists;
        number->next = lists[number->sizeClass];
        lists[number->sizeClass] = number;
    }
}
/* localdecomp:end decimal_recycle */

/* localdecomp:start decimal_multiply_add */
/* decimal_multiply_add: Multiply number by multiplier and add addend in place. Return the
 * result, replacing the original allocation through context if the carry needs another word. */
Bigint *decimal_multiply_add(DecimalContext_11D6C8 *context, Bigint *number, s32 multiplier, s32 addend) {
    s32 index, used;
    u32 *cursor, low;
    u32 word, high;
    Bigint *larger;

    used = number->used;
    cursor = number->words;
    index = 0;
    do {
        word = *cursor;
        low = (word & 0xffff) * multiplier + addend;
        high = (word >> 16) * multiplier + (low >> 16);
        addend = (s32)(high >> 16);
        *cursor++ = (high << 16) + (low & 0xffff);
    } while (++index < used);
    if (addend) {
        if (used >= number->capacity) {
            larger = decimal_alloc(context, number->sizeClass + 1);
            func_0011D380((char *)&larger->sign, (char *)&number->sign, number->used * sizeof(s32) + 2 * sizeof(s32));
            decimal_recycle(context, number);
            number = larger;
        }
        number->words[used++] = addend;
        number->used = used;
    }
    return number;
}
/* localdecomp:end decimal_multiply_add */

/* localdecomp:start decimal_from_digits */
/* decimal_from_digits: Build an integer in context from digits in text. Start with firstNine
 * and skip the decimal point after beforePoint digits. Return the new integer. */
Bigint *decimal_from_digits(DecimalContext_11D6C8 *context, const char *text, s32 beforePoint, s32 digits, u32 firstNine) {
    Bigint *number;
    s32 index, sizeClass;
    s32 required, capacity;

    required = (digits + 8) / 9;
    for (sizeClass = 0, capacity = 1; required > capacity; capacity <<= 1, sizeClass++)
        ;
    number = decimal_alloc(context, sizeClass);
    number->words[0] = firstNine;
    number->used = 1;
    index = 9;
    if (9 < beforePoint) {
        text += 9;
        do
            number = decimal_multiply_add(context, number, 10, *text++ - '0');
        while (++index < beforePoint);
        text++;
    } else
        text += 10;
    for (; index < digits; index++)
        number = decimal_multiply_add(context, number, 10, *text++ - '0');
    return number;
}
/* localdecomp:end decimal_from_digits */
/* localdecomp:start func_0011D9D8 */
/* count_leading_zeros: Return the number of zero bits above the highest set bit of word, or
 * 32 for zero. */
s32 func_0011D9D8(u32 word)
{
    s32 count = 0;

    if (!(word & 0xffff0000)) {
        count = 16;
        word <<= 16;
    }
    if (!(word & 0xff000000)) {
        count += 8;
        word <<= 8;
    }
    if (!(word & 0xf0000000)) {
        count += 4;
        word <<= 4;
    }
    if (!(word & 0xc0000000)) {
        count += 2;
        word <<= 2;
    }
    if (!(word & 0x80000000)) {
        count++;
        if (!(word & 0x40000000)) {
            return 32;
        }
    }
    return count;
}
/* localdecomp:end func_0011D9D8 */

/* localdecomp:start strip_trailing_zeros */
/* strip_trailing_zeros: Shift the word at value right past its low zero bits and return their
 * count. Return 32 for zero. */
s32 strip_trailing_zeros(u32 *value) {
    s32 count;
    u32 word = *value;
    if (word & 7) {
        if (word & 1) {
            return 0;
        }
        if (word & 2) {
            *value = word >> 1;
            return 1;
        }
        *value = word >> 2;
        return 2;
    }
    count = 0;
    if (!(word & 0xffff)) {
        count = 16;
        word >>= 16;
    }
    if (!(word & 0xff)) {
        count += 8;
        word >>= 8;
    }
    if (!(word & 0xf)) {
        count += 4;
        word >>= 4;
    }
    if (!(word & 0x3)) {
        count += 2;
        word >>= 2;
    }
    if (!(word & 1)) {
        count++;
        word >>= 1;
        if (!word & 1) {
            return 32;
        }
    }
    *value = word;
    return count;
}
/* localdecomp:end strip_trailing_zeros */

/* localdecomp:start decimal_from_word */
/* decimal_from_word: Allocate and return an integer in context with value as its only word. */
Bigint *decimal_from_word(DecimalContext_11D6C8 *context, u32 value) {
    Bigint *number = decimal_alloc(context, 1);

    number->words[0] = value;
    number->used = 1;
    return number;
}
/* localdecomp:end decimal_from_word */

/* localdecomp:start decimal_multiply */
/* decimal_multiply: Return a new product of left and right in context. Accumulate half words
 * to keep the partial products in 32 bits. */
Bigint *decimal_multiply(DecimalContext_11D6C8 *context, Bigint *left, Bigint *right) {
    Bigint *product;
    s32 sizeClass, leftSize, rightSize, productSize;
    u32 carry, factor, low;
    u32 *cursor, *leftStart, *leftEnd, *rightWord, *rightEnd, *output, *rowStart;
    u32 high;

    if (left->used < right->used) {
        product = left;
        left = right;
        right = product;
    }
    sizeClass = left->sizeClass;
    leftSize = left->used;
    rightSize = right->used;
    productSize = leftSize + rightSize;
    if (productSize > left->capacity)
        sizeClass++;
    product = decimal_alloc(context, sizeClass);
    for (cursor = product->words, leftStart = cursor + productSize; cursor < leftStart; cursor++)
        *cursor = 0;
    leftStart = left->words;
    leftEnd = leftStart + leftSize;
    rightWord = right->words;
    rightEnd = rightWord + rightSize;
    rowStart = product->words;
    for (; rightWord < rightEnd; rightWord++, rowStart++) {
        if ((factor = *rightWord & 0xffff) != 0) {
            cursor = leftStart;
            output = rowStart;
            carry = 0;
            do {
                low = (*cursor & 0xffff) * factor + (*output & 0xffff) + carry;
                carry = low >> 16;
                high = (*cursor++ >> 16) * factor + (*output >> 16) + carry;
                carry = high >> 16;
                (((u16 *)output)[1] = (u16)high, ((u16 *)output)[0] = (u16)low, output++);
            } while (cursor < leftEnd);
            *output = carry;
        }
        if ((factor = *rightWord >> 16) != 0) {
            cursor = leftStart;
            output = rowStart;
            carry = 0;
            high = *output;
            do {
                low = (*cursor & 0xffff) * factor + (*output >> 16) + carry;
                carry = low >> 16;
                (((u16 *)output)[1] = (u16)low, ((u16 *)output)[0] = (u16)high, output++);
                high = (*cursor++ >> 16) * factor + (*output & 0xffff) + carry;
                carry = high >> 16;
            } while (cursor < leftEnd);
            *output = high;
        }
    }
    for (rowStart = product->words, output = rowStart + productSize; productSize > 0 && !*--output; --productSize)
        ;
    product->used = productSize;
    return product;
}
/* localdecomp:end decimal_multiply */
/* localdecomp:start decimal_scale_fives */
/* decimal_scale_fives: Multiply number by five to the given exponent. Cache successive
 * squares in context and return the possibly replaced number. */
Bigint *decimal_scale_fives(DecimalContext_11D6C8 *context, Bigint *number, s32 exponent) {
    Bigint *product, *factor, *square;
    s32 remainder;

    if ((remainder = exponent & 3) != 0)
        number = decimal_multiply_add(context, number, mp_small_powers_of_five[remainder - 1], 0);

    if (exponent >>= 2) {
        /* Start at 625, the fourth power of five. The low two exponent bits were handled
         * above. */
        if (!(factor = context->powersOfFive)) {
            factor = context->powersOfFive = decimal_from_word(context, 625);
            factor->next = 0;
        }
        for (;;) {
            if (exponent & 1) {
                product = decimal_multiply(context, number, factor);
                decimal_recycle(context, number);
                number = product;
            }
            if (!(exponent >>= 1))
                break;
            if (!(square = factor->next)) {
                square = factor->next = decimal_multiply(context, factor, factor);
                square->next = 0;
            }
            factor = square;
        }
    }
    return number;
}
/* localdecomp:end decimal_scale_fives */

/* localdecomp:start decimal_shift_left */
/* decimal_shift_left: Shift number left by shift bits. Return the new integer and recycle the
 * old storage in context. */
Bigint *decimal_shift_left(DecimalContext_11D6C8 *context, Bigint *number, s32 shift) {
    Bigint *result;
    s32 words, required, sizeClass, count;
    u32 *source, *end, *output;
    u32 carry;

    words = shift >> 5;
    required = words + number->used + 1;
    sizeClass = number->sizeClass;
    count = number->capacity;
    if (count < required) {
        do {
            count <<= 1;
            ++sizeClass;
        } while (count < required);
    }
    result = decimal_alloc(context, sizeClass);
    output = result->words;
    if (words > 0) {
        count = words;
        do {
            *output++ = 0;
        } while (--count != 0);
    }
    source = number->words;
    end = source + number->used;
    shift &= 31;
    if (shift != 0) {
        sizeClass = 32 - shift;
        carry = 0;
        do {
            *output++ = (*source << shift) | carry;
            carry = *source++ >> sizeClass;
        } while (source < end);
        if ((*output = carry) != 0)
            ++required;
    } else {
        do {
            *output++ = *source++;
        } while (source < end);
    }
    result->used = required - 1;
    decimal_recycle(context, number);
    return result;
}
/* localdecomp:end decimal_shift_left */

/* localdecomp:start decimal_compare */
/* decimal_compare: Compare integer magnitudes by length and then from the high word down.
 * Return negative, zero or positive for left below, equal to or above right. */
s32 decimal_compare(Bigint *left, Bigint *right)
{
    u32 *leftWord;
    u32 *leftStart;
    u32 *rightWord;
    u32 *rightStart;
    s32 difference;
    s32 rightCount;

    difference = left->used;
    rightCount = right->used;
    if ((difference -= rightCount) != 0) {
        return difference;
    }
    leftStart = left->words;
    leftWord = leftStart + rightCount;
    rightStart = right->words;
    rightWord = rightStart + rightCount;
    for (;;) {
        if (*--leftWord != *--rightWord) {
            return *leftWord < *rightWord ? -1 : 1;
        }
        if (leftWord <= leftStart) {
            break;
        }
    }
    return 0;
}
/* localdecomp:end decimal_compare */

/* localdecomp:start decimal_subtract */
/* decimal_subtract: Return left minus right as a new signed magnitude in context. Subtract
 * the smaller magnitude from the larger and record the sign separately. */
Bigint *decimal_subtract(DecimalContext_11D6C8 *context, Bigint *left, Bigint *right)
{
    s32 order;
    s32 leftCount;
    s32 rightCount;
    s32 borrow;
    s32 low;
    s32 high;
    u32 *leftWord;
    u32 *leftEnd;
    u32 *rightWord;
    u32 *rightEnd;
    u32 *output;
    Bigint *result;

    order = decimal_compare(left, right);
    if (!order) {
        result = (Bigint *)decimal_alloc(context, 0);
        result->used = 1;
        result->words[0] = 0;
        return result;
    }
    if (order < 0) {
        result = left;
        left = right;
        right = result;
        order = 1;
    } else {
        order = 0;
    }
    result = (Bigint *)decimal_alloc(context, left->sizeClass);
    result->sign = order;
    leftCount = left->used;
    leftWord = left->words;
    leftEnd = leftWord + leftCount;
    rightCount = right->used;
    rightWord = right->words;
    rightEnd = rightWord + rightCount;
    output = result->words;
    borrow = 0;
    do {
        low = (*leftWord & 0xffff) - (*rightWord & 0xffff) + borrow;
        borrow = low >> 16;
        high = (*leftWord++ >> 16) - (*rightWord++ >> 16) + borrow;
        borrow = high >> 16;
        ((u16 *)output)[1] = (u16)high;
        ((u16 *)output)[0] = (u16)low;
        output++;
    } while (rightWord < rightEnd);
    while (leftWord < leftEnd) {
        low = (*leftWord & 0xffff) + borrow;
        borrow = low >> 16;
        high = (*leftWord++ >> 16) + borrow;
        borrow = high >> 16;
        ((u16 *)output)[1] = (u16)high;
        ((u16 *)output)[0] = (u16)low;
        output++;
    }
    while (!*--output) {
        leftCount--;
    }
    result->used = leftCount;
    return result;
}
/* localdecomp:end decimal_subtract */

/* localdecomp:start double_ulp */
/* double_ulp: Return the spacing between adjacent doubles at the magnitude of value. Clamp
 * the spacing to the smallest subnormal. */
f64 double_ulp(f64 value) {
    DoubleBits source;
    DoubleBits spacing;
    s32 shift;
    u32 bit;

    source.value = value;
    shift = source.words.high & 0x7FF00000;
    shift -= 0x03400000;
    if (shift > 0) {
        spacing.words.high = shift;
        spacing.words.low = 0;
    } else if ((shift = (-shift) >> 20) < 20) {
        spacing.words.high = 0x80000 >> shift;
        spacing.words.low = 0;
    } else {
        shift -= 20;
        spacing.words.high = 0;
        if (shift < 31)
            bit = 1U << (31 - shift);
        else
            bit = 1;
        spacing.words.low = bit;
    }
    return spacing.value;
}
/* localdecomp:end double_ulp */

/* localdecomp:start decimal_normalize */
/* decimal_normalize: Return the leading bits of number as a double in the range from one up
 * to two. Store the bit length of its top word in exponent. */
f64 decimal_normalize(Bigint *number, s32 *exponent) {
    NormalizedDouble_11E280 result;
    u32 *cursor, *base;
    u32 top, middle, tail;
    s32 shift;

    base = number->words;
    cursor = base + number->used;
    top = *--cursor;
    shift = func_0011D9D8(top);
    *exponent = 32 - shift;
    if (shift < 11) {
        result.word.high = 0x3FF00000U | (top >> (11 - shift));
        tail = cursor > base ? *--cursor : 0;
        result.word.low = (top << (21 + shift)) | (tail >> (11 - shift));
        goto done;
    }
    middle = cursor > base ? *--cursor : 0;
    if ((shift -= 11) != 0) {
        result.word.high = 0x3FF00000U | (top << shift) | (middle >> (32 - shift));
        top = cursor > base ? *--cursor : 0;
        result.word.low = (middle << shift) | (top >> (32 - shift));
    } else {
        result.word.high = 0x3FF00000U | top;
        result.word.low = middle;
    }
done:
    return result.value;
}
/* localdecomp:end decimal_normalize */

/* localdecomp:start decimal_unpack_double */
/* decimal_unpack_double: Split the magnitude of value into an odd integer and a binary
 * exponent. Return the integer allocated in context and store its significant bit count in
 * bits. */
Bigint *decimal_unpack_double(DecimalContext_11D6C8 *context, double value, s32 *exponent, s32 *bits) {
    DoubleParts_11E418 parts;
    Bigint *number;
    s32 biasedExponent, count, zeros;
    u32 *words, low, high;
    parts.value64 = value;
    number = (Bigint *)decimal_alloc(context, 1);
    words = number->words;
    high = parts.parts[1] & 0xFFFFF;
    parts.parts[1] &= 0x7FFFFFFF;
    if ((biasedExponent = (s32)(parts.parts[1] >> 20))) {
        high |= 0x100000;
    }
    if (parts.parts[0]) {
        low = parts.parts[0];
        if ((zeros = strip_trailing_zeros(&low))) {
            words[0] = low | high << (32 - zeros);
            high >>= zeros;
        } else {
            words[0] = low;
        }
        count = number->used = (words[1] = high) ? 2 : 1;
    } else {
        zeros = strip_trailing_zeros(&high);
        words[0] = high;
        count = number->used = 1;
        zeros += 32;
    }
    if (biasedExponent) {
        *exponent = biasedExponent - 1075 + zeros;
        *bits = 53 - zeros;
    } else {
        *exponent = biasedExponent - 1075 + 1 + zeros;
        *bits = 32 * count - func_0011D9D8(words[count - 1]);
    }
    return number;
}
/* localdecomp:end decimal_unpack_double */
/* localdecomp:start decimal_ratio */
/* decimal_ratio: Return an approximate double quotient of numerator and denominator by
 * scaling their normalized leading words. */
double decimal_ratio(Bigint *numerator, Bigint *denominator) {
    DoubleParts_11E418 top, bottom;
    s32 shift, topBits, bottomBits;

    top.value64 = decimal_normalize(numerator, &topBits);
    bottom.value64 = decimal_normalize(denominator, &bottomBits);
    shift = topBits - bottomBits + 32 * (numerator->used - denominator->used);
    if (shift > 0)
        top.parts[1] += shift * 0x100000;
    else {
        shift = -shift;
        bottom.parts[1] += shift * 0x100000;
    }
    return func_001319E8(top.value64, bottom.value64);
}
/* localdecomp:end decimal_ratio */
