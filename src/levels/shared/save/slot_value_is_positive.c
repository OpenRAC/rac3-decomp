#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_004D5970 */
/* slot_value_is_positive: Tells whether the float that the pointer at index a1 (0x230-byte records at +0x45E4) points to is above 0.
 * @param a0 the base.
 * @param a1 the index.
 */
s32 slot_value_is_positive(u8 *base, s32 index) {
    return 0.0f < **(f32 **)(base + index * 0x230 + 0x45E4);
}
/* localdecomp:end func_L40_004D5970 */
