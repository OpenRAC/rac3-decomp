#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001268A8();
extern s32 func_00126828();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00126828 */
extern s32 D_0019DCF8;
s32 func_00126828(s32 fd, const void *buf, s32 count)
{
    extern s32 func_00127950(void);
    extern s32 func_00127708(s8 *buf, s32 len);

    if ((u32)(fd - 1) < 2) {
        if (D_0019DCF8 == 0) {
            if (func_00127950() == 0) {
                return -1;
            }
            D_0019DCF8 = 1;
        }
        return func_00127708((s8 *)buf, count);
    }
    return -1;
}
/* localdecomp:end func_00126828 */

/* localdecomp:start func_001268A8 */
s32 func_001268A8(s32 fd, void *buf, s32 count)
{
    extern s32 func_00127950(void);
    extern int func_00127880(char *buf, int n);

    if (fd == 0) {
        if (D_0019DCF8 == 0) {
            if (func_00127950() == 0) {
                return -1;
            }
            D_0019DCF8 = 1;
        }
        return func_00127880((char *)buf, count);
    }
    return -1;
}
/* localdecomp:end func_001268A8 */
