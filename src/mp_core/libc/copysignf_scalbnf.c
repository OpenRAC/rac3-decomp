#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef union {
    float value;
    u32 word;
} CopysignFloatBits;

extern float func_0011FCA8(float, float);

/* localdecomp:start func_0011FCA8 */
/* copysignf: Return the magnitude of the first float with the sign bit of signSource. */
float func_0011FCA8(float magnitude, float signSource) {
    u32 magnitudeBits, signBits;
    do {
        CopysignFloatBits input;
        input.value = magnitude;
        magnitudeBits = input.word;
    } while (0);
    do {
        CopysignFloatBits input;
        input.value = signSource;
        signBits = input.word;
    } while (0);
    do {
        CopysignFloatBits result;
        result.word = (magnitudeBits & 0x7fffffff) | (signBits & 0x80000000);
        magnitude = result.value;
    } while (0);
    return magnitude;
}
/* localdecomp:end func_0011FCA8 */
TEXT_FILL(1);
/* localdecomp:start func_0011FCE8 */
/* scalbnf: Scale value by two raised to power by adjusting the float exponent. Return zero
 * and subnormal inputs unchanged. */
float func_0011FCE8(float value, s32 power) {
    s32 exponent, bits;
    u32 magnitude;

    do {
        CopysignFloatBits input;
        input.value = value;
        bits = input.word;
    } while (0);
    magnitude = bits & 0x7fffffff;
    exponent = magnitude >> 23;
    if (magnitude < 0x00800000)
        return value;
    exponent = exponent + power;
    if (exponent > 0xff)
        return 1.0e+30f * func_0011FCA8(1.0e+30f, value);
    if (exponent > 0) {
        do {
            CopysignFloatBits result;
            result.word = (bits & 0x807fffff) | (exponent << 23);
            value = result.value;
        } while (0);
        return value;
    }
    if (power > 50000)
        return 1.0e+30f * func_0011FCA8(1.0e+30f, value);
    else
        return 1.0e-30f * func_0011FCA8(1.0e-30f, value);
}
/* localdecomp:end func_0011FCE8 */
