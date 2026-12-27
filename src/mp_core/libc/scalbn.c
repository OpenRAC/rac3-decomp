#include "common.h"
#include "structs/mp_libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const double mp_scalbn_tiny; /* tiny, 1.0e-300 */
extern const double mp_scalbn_huge; /* huge, 1.0e+300 */
extern double func_0011F998(double, double);

/* localdecomp:start func_0011FA68 */
/* scalbn: Return value times two raised to power. Normalize subnormals before changing the
 * exponent and preserve the sign on overflow or underflow. */
double func_0011FA68(double value, s32 power) {
    s32 exponent, high, low;

    do {
        DoubleBits parts;
        parts.value = value;
        high = parts.parts.high;
        low = parts.parts.low;
    } while (0);
    exponent = (high & 0x7ff00000) >> 20;
    if (exponent == 0) {
        if ((low | (high & 0x7fffffff)) == 0)
            return value;
        value *= 1.80143985094819840000e+16;
        do {
            DoubleBits normalized;
            normalized.value = value;
            high = normalized.parts.high;
        } while (0);
        exponent = ((high & 0x7ff00000) >> 20) - 54;
        if (power < -50000)
            return value * mp_scalbn_tiny;
    }
    if (exponent == 0x7ff)
        return value + value;
    exponent = exponent + power;
    if (exponent > 0x7fe)
        return func_0011F998(mp_scalbn_huge, value) * mp_scalbn_huge;
    if (exponent > 0) {
        do {
            DoubleBits result;
            result.value = value;
            result.parts.high = (high & 0x800fffff) | (exponent << 20);
            value = result.value;
        } while (0);
        return value;
    }
    if (exponent <= -54) {
        if (power > 50000)
            return func_0011F998(mp_scalbn_huge, value) * mp_scalbn_huge;
        else
            return func_0011F998(mp_scalbn_tiny, value) * mp_scalbn_tiny;
    }
    exponent += 54;
    do {
        DoubleBits result;
        result.value = value;
        result.parts.high = (high & 0x800fffff) | (exponent << 20);
        value = result.value;
    } while (0);
    return value * 5.55111512312578270212e-17;
}
/* localdecomp:end func_0011FA68 */
TEXT_FILL(1);
