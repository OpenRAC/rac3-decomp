#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00161098(void);
/* --- end of declarations from other files --- */

extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 D_001A2A64;
extern s32 D_001A2A58;
extern s32 func_00149F88(void *, void *);
extern s32 func_00148DB0(void *, void *);
extern s32 func_00148CF0(void *);

/* localdecomp:start func_00161098 */
void func_00161098(void)
{
    func_00149F88(D_001D3CC0, D_001D3D00);
    if (func_00148DB0(D_001D3CC0, D_001D3D00) >= 0) {
        func_00148CF0(D_001D3CC0);
        D_001A2A64 = -1;
        D_001A2A58 = 0;
    }
}
/* localdecomp:end func_00161098 */
