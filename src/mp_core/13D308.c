#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013D308 */
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12FAB8;
extern St_12FAB8 D_001CC810_0013D308[2][4];
s32 func_0013D308(s32 port, s32 slot) {
    if (D_001CC810_0013D308[port][slot].open == 0) {
        return 0;
    }
    return func_0013D1F8(port, slot, 0xFFF);
}
/* localdecomp:end func_0013D308 */
