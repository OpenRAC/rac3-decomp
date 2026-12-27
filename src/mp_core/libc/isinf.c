#include "common.h"
#include "structs/mp_libc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011F9E0 */

/* isinf: Return one for either infinity and zero otherwise. Fold any low fraction bits into
 * the comparison. */
int func_0011F9E0(double value)
{
    s32 high, low;
    do {
        DoubleBits parts;
        parts.value = value;
        high = parts.parts.high;
        low = parts.parts.low;
    } while (0);
    high &= 0x7fffffff;
    high |= (u32)(low | (-low)) >> 31;
    high = 0x7ff00000 - high;
    return 1 - (int)((u32)(high | (-high)) >> 31);
}
/* localdecomp:end func_0011F9E0 */

/* localdecomp:start func_0011FA28 */
/* isnan: Return one when the magnitude bits of value exceed the infinity encoding, zero
 * otherwise. */
int func_0011FA28(double value) {
    s32 high, low;
    do {
        DoubleBits parts;
        parts.value = value;
        high = parts.parts.high;
        low = parts.parts.low;
    } while (0);
    high &= 0x7fffffff;
    high |= (u32)(low | (-low)) >> 31;
    high = 0x7ff00000 - high;
    return (int)(((u32)high) >> 31);
}
/* localdecomp:end func_0011FA28 */
TEXT_FILL(1);
