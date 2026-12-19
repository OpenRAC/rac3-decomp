#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017DFA8(s32, s32, s32, void *);
/* --- end of declarations from other files --- */

extern void *D_001A30DC;
extern s32 func_0014AC48(s8, void *, s32, s32, s32, s32, void *);

/* localdecomp:start func_0017DFA8 */
s32 func_0017DFA8(s32 group, s32 id, s32 size, void *payload) {
    return func_0014AC48(0x40, D_001A30DC, 0xFFFF, group, id, size, payload);
}
/* localdecomp:end func_0017DFA8 */
