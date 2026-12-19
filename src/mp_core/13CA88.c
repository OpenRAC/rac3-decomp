#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013CA88 */
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12F3F8;
extern St_12F3F8 D_001CC810_0013CA88[2][4];
extern void func_0011D380(void *, void *, s32);
s32 func_0013CA88(s32 port, s32 slot, void *dst) {
    Pd_12F2A0 out;
    if (D_001CC810_0013CA88[port][slot].open == 0) {
        return 0;
    }
    func_0013C930(port, slot, &out);
    func_0011D380(dst, &out, ((s32 *)&out)[0x18]);
    return ((s32 *)&out)[0x18];
}
/* localdecomp:end func_0013CA88 */
