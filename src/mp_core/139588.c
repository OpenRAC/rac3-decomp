#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00139588 */
extern s32 func_0012AA38(void *, s32);
extern s32 func_0012B080(s32, void *, s32);
extern s32 func_0012ACC8(s32);
extern s32 func_00118F88(void *);
extern u8 D_001B5D10[];

s32 func_00139588(void) {
    s8 buf[0x100];
    s8 *p;
    s32 fd;
    u32 i;
    s8 c;

    fd = func_0012AA38(D_001B5D10, 1);
    if (fd < 0) {
        return -1;
    }
    i = 0;
    p = buf;
    while (i < 0x100) {
        func_0012B080(fd, p, 1);
        c = *p;
        p++;
        if (c == 0) {
            break;
        }
        i++;
    }
    func_0012ACC8(fd);
    return 0x1315670 < func_00118F88(buf + (i - 9));
}
/* localdecomp:end func_00139588 */
