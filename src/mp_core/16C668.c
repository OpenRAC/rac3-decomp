#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0016C668(u32);
/* --- end of declarations from other files --- */

extern void *func_0016C630(u32);
extern s32 func_0016C530(void *);

/* localdecomp:start func_0016C668 */
void * func_0016C668(u32 slot) {
    void *record = func_0016C630(slot);

    return func_0016C530(record) ? record : 0;
}
/* localdecomp:end func_0016C668 */
