#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern NetObject *D_001D97B0[4096];

/* localdecomp:start func_0016F020 */
NetObject *func_0016F020(u32 index) {
    return index < 4096 ? D_001D97B0[index] : 0;
}
/* localdecomp:end func_0016F020 */
