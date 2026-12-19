/* Near miss of func_001593A0 (src/mp_core/1593A0.c, the only function of that file).
   Committed flags of 1593A0.c (-O2 -G8 -fopt-stack -mno-check-zero-division): 25 diff
   (tools/check.py --target mp_core). The retail code is ee-gcc 2.96's (daddu moves, `b; nop`,
   no $gp): with @ee296 @newas -O2 -G0 on the line this C gives 10 diff. The flags line was
   not changed, as the function does not match either way.
   What differs (@ee296): retail copies session to $v1 and onEnd to $v0 at entry and sets
   $v0 = 0 after the stores; this C hoists ret = 0 into $v0 and keeps session in $a0. The
   early-return form (return 3 / return 0) gets everything but retail's `move $v1, $a0`, which
   shifts the rest: 24 diff; also with a void * parameter cast to a local, an if/else with a
   ret variable, onStart stored first, or the stores in an `if (session != 0)` block (23-24). */
#include "common.h"

typedef struct { u8 pad0[0x8C1C]; void *onStart; u8 pad1[0xC]; void *onEnd; } XmlCallbacks_1593A0;
extern const char D_001B8690[], D_001B86C8[], D_001B87D0[];
extern s32 func_0011E718(const char *format, ...);
s32 func_001593A0(XmlCallbacks_1593A0 *session, void *onStart, void *onEnd)
{
    s32 ret = 0;
    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 374, D_001B87D0);
        ret = 3;
    } else {
        session->onEnd = onEnd;
        session->onStart = onStart;
    }
    return ret;
}
