#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001434C0 */
typedef struct { u8 pad[0x184]; s32 x184; } T_135E40;
typedef struct { u8 pad[0x40]; T_135E40 *x40; } S_135E40;
extern s32 func_00142E98(S_135E40 *, s32, s32);
extern s32 func_00143008(S_135E40 *, s32, s32);
void func_001434C0(S_135E40 *p, s32 b, s32 c) {
    if (p->x40->x184 != 3) {
        func_00143008(p, b, c);
    } else {
        func_00142E98(p, b, c);
    }
}
/* localdecomp:end func_001434C0 */
