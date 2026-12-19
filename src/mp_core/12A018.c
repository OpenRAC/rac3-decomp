#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A018 */
typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[4]; s32 x18; } T_122A10;
typedef struct { T_122A10 *x0; s32 x4; } S_122A10;
s32 func_0012A018(S_122A10 *p) {
    T_122A10 *q = p->x0;
    if (q == 0 || p->x4 != q->x18 || !(q->x10 & 1)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0012A018 */
