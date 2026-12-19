#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001874A0(s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001874A0 */
s32 func_001874A0(s32 delta, s32 start, s32 count) {
    return (count + (start + delta % count)) % count;
}
/* localdecomp:end func_001874A0 */
