#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_13C878;

extern St_13C878 D_001CC810[2][4];
extern s32 D_001CCA00[];
extern u8 D_001CC7C0[];
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_0013C878 */
s32 func_0013C878(s32 port, s32 slot) {
    

    if (D_001CC810[port][slot].open == 0)
        return 0;
    D_001CCA00[0] = 0xE;
    D_001CCA00[1] = port;
    D_001CCA00[2] = slot;
    D_001CCA00[4] = 1;
    if (func_00129E18(D_001CC7C0, 1, 0, D_001CCA00, 0x80, D_001CCA00, 0x80, 0, 0) < 0)
        return 0;
    D_001CC810[port][slot].open = 0;
    return D_001CCA00[3];
}
/* localdecomp:end func_0013C878 */
