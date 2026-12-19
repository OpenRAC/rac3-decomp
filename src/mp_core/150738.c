#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern char *func_00120D28(char *, const char *, u32);
extern SessionApi *D_001A1B70;

/* localdecomp:start func_00150738 */
s32 func_00150738(DmeConnection *connection, s32 index, s32 client, char *name) {
    if (!connection) {
        return -1;
    }
    func_00120D28(connection->name, name, 16);
    return 16;
}
/* localdecomp:end func_00150738 */

/* localdecomp:start func_00150770 */
s32 func_00150770(void *connection, s32 index, s32 client) {
    if (D_001A1B70) {
        D_001A1B70->removeClient(connection, client);
    }
    return 1;
}
/* localdecomp:end func_00150770 */
