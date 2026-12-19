#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern ClientInfo **D_001CCD20;
extern void *func_0014C1E8(u32 size);

/* localdecomp:start func_0014A4F0 */
ClientInfo *func_0014A4F0(DmeConnection *connection, s32 index) {
    if ((u32)index >= 256) {
        return 0;
    }
    if (connection) {
        return D_001CCD20[index] = func_0014C1E8(sizeof(ClientInfo));
    }
    return 0;
}
/* localdecomp:end func_0014A4F0 */
