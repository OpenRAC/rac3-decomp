#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00191E90 */
extern s8 D_001A37D0_00191E90[];
extern char D_001C28C0_00191E90[];
extern s32 func_0012AA38();
extern void func_0012B080();
extern s32 func_0012ACC8();

s8 *func_00191E90(void) {
    s32 r;
    if (D_001A37D0_00191E90[0] == 0) {
        r = func_0012AA38(D_001C28C0_00191E90, 1);
        if (r >= 0) {
            func_0012B080(r, D_001A37D0_00191E90, 0xE);
            func_0012ACC8(r);
        }
    }
    return D_001A37D0_00191E90;
}
/* localdecomp:end func_00191E90 */

/* localdecomp:start func_00191F00 */
extern u8 D_001A37D0[];
extern s8 *func_00191E90_00191F00(void);
s32 func_00191F00(void) {
    s8 *p = (s8 *)D_001A37D0;
    if (*p == 0) {
        func_00191E90_00191F00();
    }
    return *(s8 *)(p + 4) == 0x54;
}
/* localdecomp:end func_00191F00 */
