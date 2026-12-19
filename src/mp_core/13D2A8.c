#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013D2A8 */
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12FAB8;
extern St_12FAB8 D_001CC810_0013D2A8[2][4];
/* libpad: nonzero when the slot is open and func_0013D148 reports 0x3FFFF; 2.9-ee-991111 */
s32 func_0013D2A8(s32 port, s32 slot)
{
    if (D_001CC810_0013D2A8[port][slot].open == 0) {
        return 0;
    }
    return func_0013D148(port, slot) == 0x3FFFF;
}
/* localdecomp:end func_0013D2A8 */
