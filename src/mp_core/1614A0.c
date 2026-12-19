#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001614A0(s32);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_00149270(void *, void *, s32, u32);

/* localdecomp:start func_001614A0 */
void func_001614A0(s32 index) {
    if (D_001A2A58 && index >= 0) {
        func_00149270(D_001D3CC0, D_001D3D00, index, 500);
    }
}
/* localdecomp:end func_001614A0 */
