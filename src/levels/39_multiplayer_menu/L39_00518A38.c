#include "common.h"

/* localdecomp:start func_L39_00518A38 */
/* byte_swap_u32: Reverses the byte order of a 32 bit value (as htonl or ntohl does on a little endian machine).
 * Parameter x is the value. */
u32 func_L39_00518A38(u32 value) {
    u32 t;
    u32 r;
    do { r = value << 24; } while (0);
    t = value & 0xFF00;
    t = t << 8;
    r = r | t;
    t = value >> 8;
    t = t & 0xFF00;
    r = r | t;
    t = value >> 24;
    return r | t;
}
/* localdecomp:end func_L39_00518A38 */

/* localdecomp:start func_L39_00518A60 */
/* byte_swap_u16: Reverses the two bytes of a 16 bit value (as htons or ntohs does).
 * Parameter x is the value. */
u32 func_L39_00518A60(u32 value) {
    u32 t;
    u32 r;
    do { r = value << 8; } while (0);
    r &= 0xFF00;
    t = value >> 8;
    if ((s32)value < 0) {
        t &= 0xFF;
    } else {
        t &= 0xFF;
    }
    return r | t;
}
/* localdecomp:end func_L39_00518A60 */
