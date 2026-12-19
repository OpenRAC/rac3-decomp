#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00141A40 */
void func_00141A40(u8 *p) {
    *(s32 *)(p + 0xFC) = 0;
    *(s32 *)(p + 0x864) = 1;
    *(s32 *)(p + 0x85C) = *(s32 *)(p + 0x860) + 1;
    func_0013FF08(p, 1);
    func_0013FF08(p, 5);
    func_0013FF08(p, 6);
    func_0013FF08(p, 1);
    func_0013FF08(p, 6);
    func_0013FF08(p, 6);
    *(s32 *)(p + 0x1B4) = func_0013FF08(p, 1);
    *(s32 *)(p + 0x1B8) = func_0013FF08(p, 1);
    func_00142078(p);
}
/* localdecomp:end func_00141A40 */
