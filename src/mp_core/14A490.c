#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;
extern ClientInfo **D_001CCD20;

/* localdecomp:start func_0014A490 */
ClientInfo *func_0014A490(DmeConnection *connection, s32 index) {
    if (D_001A1B70 && connection && connection == D_001A1B70->connection && (u32)index < 256 && D_001CCD20) {
        return D_001CCD20[index];
    }
    return 0;
}
/* localdecomp:end func_0014A490 */
