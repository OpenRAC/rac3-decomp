#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012B8B8 */
typedef struct { u8 pad[0x24]; s32 f24; } Q_123B10;
extern Q_123B10 D_001C6B00;
extern s32 D_0019DDAC;
s32 func_0012B8B8(void) {
    extern s32 func_00129C38(Q_123B10 *, s32, s32);
    s32 i;

    while (1) {
        if (func_00129C38(&D_001C6B00, 0x80000003, 0) < 0) {
            return -1;
        }
        if (D_001C6B00.f24 != 0) {
            D_0019DDAC = 0;
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    return 0;
}
/* localdecomp:end func_0012B8B8 */
