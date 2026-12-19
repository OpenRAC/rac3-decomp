#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161D18(s32 *);
/* --- end of declarations from other files --- */

extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_001490A0(void *, void *, void *, s32, void *, u32);
extern u32 func_00160F80(const u8 *);

/* localdecomp:start func_00161D18 */
s32 func_00161D18(s32 *out) {
    u8 data[16];
    u8 info[16];

    func_0011D534(data, 0, sizeof(data));
    if (func_001490A0(D_001D3CC0, D_001D3D00, info, 1, data, 2) < 0) {
        return 1;
    }

    *out = func_00160F80(data);
    return 0;
}
/* localdecomp:end func_00161D18 */
