#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00194A38(s32);
/* --- end of declarations from other files --- */

extern s32 D_00240B8C;
extern s32 D_00240B98;
extern s32 D_002400C0[] __attribute__((section(".sdata")));
extern u8 D_002400FF[] __attribute__((section(".sdata")));
extern s32 func_001384E0(s32);
extern void func_00126C58(void *, void *);
extern s32 func_00193590(void);

/* localdecomp:start func_00194A38 */
s32 func_00194A38(s32 waitMode)
{
    u8 *end;
    s32 notReady;

    if (D_00240B8C == 0) {
        return func_001384E0(waitMode);
    }
    end = D_002400FF;
    func_00126C58(D_002400C0, end);
    notReady = (u32)D_002400C0[0] < 1;
    D_00240B98 = notReady;
    if (notReady == 1) {
        return 0;
    }
    if (waitMode == 1) {
        return 1;
    }
    while (D_00240B98 == 0) {
        func_00193590();
        func_00126C58(D_002400C0, end);
        notReady = (u32)D_002400C0[0] < 1;
        D_00240B98 = notReady;
    }
    return 0;
}
/* localdecomp:end func_00194A38 */
