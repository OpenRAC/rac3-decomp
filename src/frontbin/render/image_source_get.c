#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern s32 *image_source_get();

extern s32 D_001DA12C;
extern s32 D_001DA120;
extern u8 *D_001DA124[];
extern u8 D_001D88B8[];
/* localdecomp:start func_003B4380 */
/* Returns the single image source with the vtable D_001D88B8, setting it up on first use. */
s32 *image_source_get(void) {
    if (D_001DA12C == 0) {
        D_001DA124[0] = D_001D88B8;
        D_001DA120 = 1;
        D_001DA12C = 1;
    }
    return &D_001DA120;
}
/* localdecomp:end func_003B4380 */
