#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern double func_00136998(double);
/* --- end of declarations from other files --- */

typedef union {
    f32 value;
    u32 word;
} FloatBits_136890;


/* localdecomp:start sine_kernel_f */
/* sine_kernel_f: Return the sine polynomial for a reduced angle. Include the small tail
 * correction when hasTail is set. */
f32 sine_kernel_f(f32 angle, f32 tail, s32 hasTail) {
    f32 square, polynomial, cube;
    s32 magnitude;
    do {
        FloatBits_136890 input;
        input.value = angle;
        magnitude = input.word;
    } while (0);
    magnitude &= 0x7fffffff;
    if (magnitude < 0x32000000) {
        if ((s32)angle == 0)
            return angle;
    }
    square = angle * angle;
    cube = square * angle;
    polynomial = 8.333334e-03f + square * (-1.9841270114e-04f + square * (2.7557314297e-06f + square * (-2.505076e-08f + square * 1.5896909e-10f)));
    if (hasTail == 0)
        return angle + cube * (-1.6666666e-01f + square * polynomial);
    else
        return angle - ((square * (0.5f * tail - cube * polynomial) - tail) - cube * -1.6666666e-01f);
}
/* localdecomp:end sine_kernel_f */
TEXT_FILL(1);
/* localdecomp:start func_00136998 */
typedef union {
    double value;
    struct {
        u32 low;
        u32 high;
    } parts;
} DoubleBits_136998;

/* fabs: Return the absolute value of a double by clearing its sign bit. */
double func_00136998(double value) {
    u32 high;
    do {
        DoubleBits_136998 input;
        input.value = value;
        high = input.parts.high;
    } while (0);
    do {
        DoubleBits_136998 output;
        output.value = value;
        output.parts.high = high & 0x7fffffff;
        value = output.value;
    } while (0);
    return value;
}
/* localdecomp:end func_00136998 */
TEXT_FILL(1);
/* localdecomp:start func_001369D0 */
/* ceilf: Return the smallest integral float at least as large as value. Clear fractional bits
 * after adjusting positive nonintegers. */
f32 func_001369D0(f32 value) {
    s32 bits, exponent;
    u32 fractionMask, magnitude;
    do {
        FloatBits_136890 input;
        input.value = value;
        bits = input.word;
    } while (0);
    magnitude = bits & 0x7fffffff;
    exponent = (magnitude >> 23) - 0x7f;
    if (exponent < 23) {
        if (exponent < 0) {
            if (1.0e30f + value > 0.0f) {
                if (bits < 0) {
                    bits = 0x80000000;
                } else if (!(magnitude < 0x00800000)) {
                    bits = 0x3f800000;
                }
            }
        } else {
            fractionMask = 0x007fffff >> exponent;
            if ((bits & fractionMask) == 0)
                return value;
            if (1.0e30f + value > 0.0f) {
                if (bits > 0)
                    bits += 0x00800000 >> exponent;
                bits &= ~fractionMask;
            }
        }
    } else {
        return value;
    }
    do {
        FloatBits_136890 output;
        output.word = bits;
        value = output.value;
    } while (0);
    return value;
}
/* localdecomp:end func_001369D0 */
