#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_001772F0();
/* --- end of declarations from other files --- */

extern void *func_00178E70(void **, void *, void *, u32);

/* localdecomp:start func_001772F0 */
void * func_001772F0(void **session, void *record, u32 index) {
    void *entry = func_00178E70(session, session[25], record, index);

    if (!session[25]) {
        session[25] = entry;
    }
    return entry;
}
/* localdecomp:end func_001772F0 */
