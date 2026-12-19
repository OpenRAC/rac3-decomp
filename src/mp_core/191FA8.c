#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00191FA8 */
extern s32 func_00191F00(void);
extern void func_00126310(u32 *);
extern u8 D_001A37CA[];
s32 func_00191FA8(void) {
    u32 buf[4];
    if (func_00191F00() == 0) {
        func_00126310(buf);
        return (buf[0] >> 1) & 3;
    }
    return D_001A37CA[0];
}
/* localdecomp:end func_00191FA8 */
