#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00169E08 */
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern s32 func_0016A480(void);
extern s32 func_0016A488(s32 cause, s32 handler, s32 *count);

/* For INTC causes 0 to 10: adds the empty handler 0016A480 first in line, and 0016A488 removes
   it and adds to *count. 2 without a counter. */
s32 func_00169E08(s32 *count) {
    if (count == 0)
        return 2;
    func_0016A488(0, func_00125F40(0, func_0016A480, -1), count);
    func_0016A488(1, func_00125F40(1, func_0016A480, -1), count);
    func_0016A488(2, func_00125F40(2, func_0016A480, -1), count);
    func_0016A488(3, func_00125F40(3, func_0016A480, -1), count);
    func_0016A488(4, func_00125F40(4, func_0016A480, -1), count);
    func_0016A488(5, func_00125F40(5, func_0016A480, -1), count);
    func_0016A488(6, func_00125F40(6, func_0016A480, -1), count);
    func_0016A488(7, func_00125F40(7, func_0016A480, -1), count);
    func_0016A488(8, func_00125F40(8, func_0016A480, -1), count);
    func_0016A488(9, func_00125F40(9, func_0016A480, -1), count);
    func_0016A488(10, func_00125F40(10, func_0016A480, -1), count);
    return 0;
}
/* localdecomp:end func_00169E08 */
