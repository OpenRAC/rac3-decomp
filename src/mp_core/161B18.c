#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161B18();
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern s32 func_00149C78(void *);

/* localdecomp:start func_00161B18 */
s32 func_00161B18(void) {
    if (!D_001A2A58) {
        return 5;
    }
    return func_00149C78(D_001D3CC0) != 0;
}
/* localdecomp:end func_00161B18 */
