#include "common.h"

/* localdecomp:start func_L39_00519438 */
/*
 * net_port_to_wire: Converts a port to the library's form: 0 stays -1 (unset), else the low 16
 * bits are byte swapped with htons (func_L39_00518A60).
 */
extern s32 func_L39_00518A60(u32);

/* from rac4-decomp's func_L00_00566D30, renamed */
s32 func_L39_00519438(u32 port) {
    if (port != 0) {
        return func_L39_00518A60(port & 0xFFFF);
    }
    return -1;
}
/* localdecomp:end func_L39_00519438 */
