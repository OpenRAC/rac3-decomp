#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void **func_003B4A10(void **);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4A10 */
/* the copy of func_003B4658 */
extern u8 D_001D88D8[];

/* Constructor of an unpack job object: type 1, its vtable and three zeroed words. Returns the
   object. */
void **func_003B4A10(void **job) {
    job[0] = (void *)1;
    job[1] = D_001D88D8;
    job[2] = 0;
    job[3] = 0;
    job[4] = 0;
    return job;
}
/* localdecomp:end func_003B4A10 */

extern u8 D_001D88D8[];
