#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013C930 */
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;

typedef struct {
    Pd_12F2A0 *area;
    u8 pad4[0x1C - 4];
} St_12F2A0;

extern St_12F2A0 D_001CC810[2][4];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_00126CD8(void *, void *);

Pd_12F2A0 *func_0013C930(s32 port, s32 slot, Pd_12F2A0 *out)
{
    s32 r;
    Pd_12F2A0 *pd;
    s32 i;

    r = func_0012CD60();
    pd = D_001CC810[port][slot].area;
    func_00126CD8(pd, (u8 *)pd + 0xFF);
    i = pd[0].frame < pd[1].frame;
    if (out != 0) {
        *out = pd[i];
    }
    if (r == 1) {
        func_0012CDB0();
    }
    return &pd[i];
}
/* localdecomp:end func_0013C930 */
