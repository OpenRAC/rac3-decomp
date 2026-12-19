#include "common.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152E30(s32 *, u32, ReceiveHandler);
/* --- end of declarations from other files --- */

extern u8 D_001A27C4;
extern ReceiveHandler *D_001A27CC;
extern u32 *D_001A27D0;
extern u32 D_001D21F0;
extern u32 D_001D21F4;

/* localdecomp:start func_00152E30 */
s32 func_00152E30(s32 *out, u32 kind, ReceiveHandler handler) {
    u32 id = 0;

    if (D_001A27C4 != 1) {
        return 3;
    }
    if (!D_001A27CC) {
        return 3;
    }
    if (!D_001A27D0) {
        return 3;
    }
    if (!out) {
        return 2;
    }
    if (kind >= D_001D21F4) {
        return 2;
    }
    if (D_001A27D0[kind] > D_001D21F0) {
        return 5;
    }
    id = D_001A27D0[kind];
    D_001A27D0[kind]++;
    D_001A27CC[kind * D_001D21F0 + id] = handler;
    *out = id;
    return 0;
}
/* localdecomp:end func_00152E30 */
