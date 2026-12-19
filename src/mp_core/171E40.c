#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi D_001D86A0;
extern void func_0014C228(void *);
extern s32 func_00151638(DmeRing *);

/* localdecomp:start func_00171E40 */
s32 func_00171E40(void) {
    u32 i;

    if (!D_001D86A0.sessionData) {
        return 0;
    }

    for (i = 0; i < 0x800; i++) {
        if (((ObjectSlot *)D_001D86A0.sessionData)[i].destination) {
            func_0014C228(&((ObjectSlot *)D_001D86A0.sessionData)[i].destination);
        }
        if (&((ObjectSlot *)D_001D86A0.sessionData)[i].buffer != 0) {
            func_00151638(&((ObjectSlot *)D_001D86A0.sessionData)[i].buffer);
        }
    }
    return 0;
}
/* localdecomp:end func_00171E40 */
