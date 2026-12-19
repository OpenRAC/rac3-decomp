#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00192048 */
extern s32 func_00191F00(void);
extern void func_00126310(u32 *);
extern s32 func_00126570(u8 *, s32, s32);
extern u8 D_001A37CE[];
s32 func_00192048(void) {
    u32 buf[4];
    s32 r;
    if (func_00191F00() != 0) {
        r = D_001A37CE[0];
    } else {
        func_00126310(buf);
        if (((buf[0] >> 13) & 7) == 0) {
            r = 0;
        } else {
            func_00126570((u8 *)buf + 4, 1, 1);
            r = (((u8 *)buf)[4] >> 4) & 1;
        }
    }
    return r;
}
/* localdecomp:end func_00192048 */
