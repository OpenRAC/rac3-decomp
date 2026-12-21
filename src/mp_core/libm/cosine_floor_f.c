#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern float func_00136B80(float);
extern f32 func_00136B80(f32);
extern f32 func_00136BA8(f32);
/* --- end of declarations from other files --- */

typedef union {
    f32 value;
    u32 word;
} FloatBits_136AA8;

extern s32 reduce_half_pi_f(f32, f32 *);
extern f32 cosine_kernel_f(f32, f32);
extern f32 sine_kernel_f(f32, f32, s32);

/* localdecomp:start func_00136AA8 */
/* cosf: Return the cosine of angle in radians. Reduce by pi over two and choose the sine or
 * cosine kernel and sign for the quadrant. */
f32 func_00136AA8(f32 angle) {
    f32 remainder[2], zero = 0.0f;
    s32 quadrant, magnitude;
    do {
        FloatBits_136AA8 input;
        input.value = angle;
        magnitude = input.word;
    } while (0);
    magnitude &= 0x7fffffff;
    if (magnitude <= 0x3f490fd8) {
        return cosine_kernel_f(angle, zero);
    } else {
        quadrant = reduce_half_pi_f(angle, remainder);
        switch (quadrant & 3) {
        case 0:
            return cosine_kernel_f(remainder[0], remainder[1]);
        case 1:
            return -sine_kernel_f(remainder[0], remainder[1], 1);
        case 2:
            return -cosine_kernel_f(remainder[0], remainder[1]);
        default:
            return sine_kernel_f(remainder[0], remainder[1], 1);
        }
    }
}
/* localdecomp:end func_00136AA8 */
TEXT_FILL(1);
/* localdecomp:start func_00136B80 */
/* fabsf: Clear the float sign bit and return the magnitude of value. */
f32 func_00136B80(f32 value) {
    u32 bits;
    do {
        FloatBits_136AA8 input;
        input.value = value;
        bits = input.word;
    } while (0);
    do {
        FloatBits_136AA8 output;
        output.word = bits & 0x7fffffff;
        value = output.value;
    } while (0);
    return value;
}
/* localdecomp:end func_00136B80 */
/* localdecomp:start func_00136BA8 */
/* floorf: Return the largest integral float no greater than value. Adjust negative
 * nonintegers before clearing fractional bits. */
f32 func_00136BA8(f32 value) {
    s32 bits, exponent;
    u32 fractionMask, magnitude;
    do {
        FloatBits_136AA8 input;
        input.value = value;
        bits = input.word;
    } while (0);
    magnitude = bits & 0x7fffffff;
    exponent = (magnitude >> 23) - 0x7f;
    if (exponent < 23) {
        if (exponent < 0) {
            if (1.0e30f + value > 0.0f) {
                if (bits >= 0) {
                    bits = 0;
                } else if (!(magnitude < 0x00800000)) {
                    bits = 0xbf800000;
                }
            }
        } else {
            fractionMask = 0x007fffff >> exponent;
            if ((bits & fractionMask) == 0)
                return value;
            if (1.0e30f + value > 0.0f) {
                if (bits < 0)
                    bits += 0x00800000 >> exponent;
                bits &= ~fractionMask;
            }
        }
    } else {
        return value;
    }
    do {
        FloatBits_136AA8 output;
        output.word = bits;
        value = output.value;
    } while (0);
    return value;
}
/* localdecomp:end func_00136BA8 */
