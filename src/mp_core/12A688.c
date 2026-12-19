#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A688 */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; } S_00123080;
extern s32 D_0019DD9C[];
extern u8 D_001B4368[];
extern s32 func_00126260(void *);
void func_0012A688(void) {
    S_00123080 s;
    if (D_0019DD9C[0] == -1) {
        s.f8 = 1;
        s.f4 = 1;
        s.f14 = D_001B4368;
        D_0019DD9C[0] = func_00126260(&s);
    }
}
/* localdecomp:end func_0012A688 */
