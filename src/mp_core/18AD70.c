#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0018AD70(void **);
/* --- end of declarations from other files --- */

extern void (*D_00240784)(void *);

/* localdecomp:start func_0018AD70 */
s32 func_0018AD70(void **data) {
    if (*data) {
        D_00240784(*data);
        *data = 0;
    }
    return 0;
}
/* localdecomp:end func_0018AD70 */
