#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004B5910 */
/* dnas_swap_u32: Return value with its four bytes reversed for the DNAS wire format. */
u32 dnas_swap_u32(u32 value) {
    u32 swapped;
    u32 part;
    do { swapped = value << 24; } while (0);
    part = value & 0xFF00;
    part <<= 8;
    swapped |= part;
    part = value >> 8;
    part &= 0xFF00;
    swapped |= part;
    part = value >> 24;
    swapped |= part;
    return swapped;
}
/* localdecomp:end func_L39_004B5910 */

/* localdecomp:start func_L39_004B5938 */
/* dnas_swap_u16: Return value with the two bytes exchanged for the wire. */
u32 dnas_swap_u16(u32 value) {
    u32 low;
    u32 high;
    if ((s32)value < 0) {
        high = (value << 8) & 0xFF00;
    } else {
        high = (value << 8) & 0xFF00;
    }
    low = value >> 8;
    if ((s32)value < 0) {
        low &= 0xFF;
    } else {
        low &= 0xFF;
    }
    return high | low;
}
/* localdecomp:end func_L39_004B5938 */
