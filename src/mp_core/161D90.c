#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161D90(s32 *);
/* --- end of declarations from other files --- */

extern s32 D_001A2A64;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00148B40(void *, void *, s32, s32, void *, u32);
extern u32 func_00160F80(const u8 *);

/* localdecomp:start func_00161D90 */
s32 func_00161D90(s32 *out) {
    u8 buffer[16];

    if (D_001A2A64 < 0) {
        return 1;
    }

    func_0011D534(buffer, 0, sizeof(buffer));
    if (func_00148B40(D_001D3CC0, D_001D3D00, D_001A2A64, 11, buffer, sizeof(buffer)) != 0) {
        return 1;
    }

    *out = func_00160F80(buffer);
    return 0;
}
/* localdecomp:end func_00161D90 */
TEXT_FILL(1);
