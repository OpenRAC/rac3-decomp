#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *D_001E7DF8[4];
extern s32 D_001A30BC;
extern s32 D_001A30C0;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00174B08 */
s32 func_00174B08(void) {
    if (!D_001A30C0) {
        func_0011D534(D_001E7DF8, 0, sizeof(D_001E7DF8));
        D_001A30BC = 1;
    }
    D_001A30C0++;
    return 0;
}
/* localdecomp:end func_00174B08 */
