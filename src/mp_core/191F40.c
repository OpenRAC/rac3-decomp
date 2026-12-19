#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00191F40 */
extern s32 func_00191F00(void);
extern void func_00126310(u32 *);
extern u8 D_001A37CC[];
s32 func_00191F40(void) {
    u32 buf[4];
    s32 r;
    func_00126310(buf);
    if (func_00191F00() != 0) {
        r = D_001A37CC[0];
    } else {
        func_00126310(buf);
        if (((buf[0] >> 13) & 7) == 0) {
            r = (buf[0] >> 4) & 1;
        } else {
            r = (buf[0] >> 16) & 0x1F;
        }
    }
    return r;
}
/* localdecomp:end func_00191F40 */
