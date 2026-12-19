#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011ADD0 */
s32 func_0011ADD0(StdioState *ptr, const char *mode, s32 *optr)
{
    s32 ret, m, o;

    switch (mode[0]) {
    case 'r':
        ret = 4;
        m = 0;
        o = 0;
        break;
    case 'w':
        ret = 8;
        m = 1;
        o = 0x600;
        break;
    case 'a':
        ret = 0x108;
        m = 1;
        o = 0x208;
        break;
    default:
        ptr->error = 0x16;
        return 0;
    }
    if (mode[1] != 0 && (mode[1] == '+' || mode[2] == '+')) {
        ret = 0x10;
        m = 2;
    }
    *optr = m | o;
    return ret;
}
/* localdecomp:end func_0011ADD0 */
