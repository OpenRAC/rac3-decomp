#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013CB80 */
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} St_12F4F0;

extern St_12F4F0 D_001CC810_0013CB80[2][4];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern Pd_12F2A0 *func_0013C930(s32, s32, Pd_12F2A0 *);
extern void func_00126B28(void *, void *);

s32 func_0013CB80(s32 port, s32 slot, s32 state)
{
    s32 r;
    u8 *pd;

    if (D_001CC810_0013CB80[port][slot].open == 0) {
        return 0;
    }
    r = func_0012CD60();
    pd = (u8 *)func_0013C930(port, slot, 0);
    pd[0x71] = state;
    func_00126B28(pd, pd + 0x7F);
    if (r == 1) {
        func_0012CDB0();
    }
    return 1;
}
/* localdecomp:end func_0013CB80 */
