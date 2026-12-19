#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x484];
    u8 reportWorld;
} WorldSession;

extern WorldSession D_001A5CD0;

/* localdecomp:start func_00196468 */
void func_00196468(void)
{
    D_001A5CD0.reportWorld = 1;
}
/* localdecomp:end func_00196468 */
