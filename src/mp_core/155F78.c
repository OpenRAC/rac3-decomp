#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00155F78 */
void func_00155F78(s32 **session, s32 status) {
    if (session) {
        if (!status) {
            session[14][3] = 2;
        } else {
            session[14][3] = 8;
        }
    }
}
/* localdecomp:end func_00155F78 */
