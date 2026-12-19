#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00150410(void);
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;

/* localdecomp:start func_00150410 */
s32 func_00150410(void) {
    if (D_001A1B70 && D_001A1B70->connection) {
        return D_001A1B70->connection->slot;
    }
    return -1;
}
/* localdecomp:end func_00150410 */
