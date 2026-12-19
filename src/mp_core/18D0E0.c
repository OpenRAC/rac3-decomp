#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void (*D_00240784)(void *);

/* localdecomp:start func_0018D0E0 */
void func_0018D0E0(void **data) {
    if (*data) {
        D_00240784(*data);
        *data = 0;
    }
}
/* localdecomp:end func_0018D0E0 */
