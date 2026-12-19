#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_00177330(s32 *session, s32 index);
/* --- end of declarations from other files --- */

extern void *func_00179090(void *, s32);

/* localdecomp:start func_00177330 */
void *func_00177330(s32 *session, s32 index) {
    return func_00179090((void *)session[25], index);
}
/* localdecomp:end func_00177330 */
