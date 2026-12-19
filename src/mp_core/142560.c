#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00142560 */
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} S_134EE0;

extern u32 func_0013FF08();

void func_00142560(S_134EE0 *p)
{
    s32 n;
    s32 i;

    if (p->f14C != 0) {
        if (p->f194 != 0) {
            n = p->f188 ? 3 : 2;
        } else {
            n = 1;
        }
    } else {
        if (p->f184 != 3) {
            n = 1;
        } else {
            n = p->f194 ? 3 : 2;
        }
    }
    for (i = 0; i < n; i++) {
        p->hoff[i] = func_0013FF08(p, 16);
        func_0013FF08(p, 1);
        p->voff[i] = func_0013FF08(p, 16);
        func_0013FF08(p, 1);
    }
}
/* localdecomp:end func_00142560 */
TEXT_FILL(1);
