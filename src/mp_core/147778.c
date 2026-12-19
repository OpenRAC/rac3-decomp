#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00147778();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00147778 */
typedef struct { u8 pad[0xC]; s32 xC; u8 pad2[0x858]; s32 x868; } S_13A0F8;
extern s32 func_001433D0(s32, s32 *);
extern s32 func_00147600(s32);
s32 func_00147778(S_13A0F8 *p, s32 b) {
    s32 q = p->x868;
    if (q != 0 && p != 0 && p->xC != 0) {
        s32 buf[2];
        buf[1] = b;
        buf[0] = 0;
        return func_001433D0(q, buf);
    }
    return func_00147600(b);
}
/* localdecomp:end func_00147778 */
