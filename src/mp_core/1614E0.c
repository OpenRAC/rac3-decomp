#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001614E0(s32, const void *, u32, u32 *);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_00149788(void *, void *, void *, const void *, u32, u32 *, s32);

/* localdecomp:start func_001614E0 */
s32 func_001614E0(s32 index, const void *arg1, u32 arg2, u32 *out) {
    u32 status = 0;
    s32 result;

    if (!D_001A2A58) {
        return 5;
    }
    if (index < 0) {
        return 2;
    }
    result = func_00149788(D_001D3CC0, D_001D3D00, (void *)index, arg1, arg2, &status, 0);
    if (result < 0) {
        return 1;
    }
    *out = result;
    return 0;
}
/* localdecomp:end func_001614E0 */
