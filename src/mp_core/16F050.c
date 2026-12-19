#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeConnection *D_001D8788;
extern NetObject *func_0016F020(u32);

/* localdecomp:start func_0016F050 */
s32 func_0016F050(u16 *count) {
    u32 index = 0;
    DmeConnection *session;
    NetObject *entry;
    DmeConnection **current;

    if (!count) {
        return 0x17;
    }
    current = &D_001D8788;
    *count = 0;
    session = *current;
    if (!session) {
        return 0;
    }
    if (session->index == 0x100) {
        return 8;
    }

    do {
        entry = func_0016F020(index++);
        if (!entry)
            continue;
        if (entry->state != 3 && entry->state != 4)
            continue;
        if (session->index == entry->creator)
            ++*count;
    } while (index < 0x1000);
    return 0;
}
/* localdecomp:end func_0016F050 */
