#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x2D4];
    void *request;
    s32 field2D8;
    s32 error;
} RequestSession;

extern RequestSession D_001A5CD0;

/* localdecomp:start func_00198560 */
void func_00198560(void)
{
    D_001A5CD0.error = 0;
    D_001A5CD0.request = 0;
    D_001A5CD0.field2D8 = 0;
}
/* localdecomp:end func_00198560 */
