#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00519438 */
/*
 * net_port_to_wire: Converts a port to the library's form: 0 stays -1 (unset), else the low 16
 * bits are byte swapped with htons (`byte_swap_u16`).
 */
extern s32 byte_swap_u16(u32);

/* from rac4-decomp's func_L00_00566D30, renamed */
s32 net_port_to_wire(u32 port) {
    if (port != 0) {
        return byte_swap_u16(port & 0xFFFF);
    }
    return -1;
}
/* localdecomp:end func_L39_00519438 */
