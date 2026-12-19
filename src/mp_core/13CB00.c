#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013CB00 */
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12F470;
extern St_12F470 D_001CC810_0013CB00[2][4];

s32 func_0013CB00(s32 port, s32 slot)
{
    Pd_12F2A0 out;

    if (D_001CC810_0013CB00[port][slot].open == 0) {
        return 0x63;
    }
    func_0013C930(port, slot, &out);
    if (out.pad5C[0x14] == 6) {
        if (out.pad5C[0x15] == 2) {
            return 5;
        }
    }
    return out.pad5C[0x14];
}
/* localdecomp:end func_0013CB00 */
