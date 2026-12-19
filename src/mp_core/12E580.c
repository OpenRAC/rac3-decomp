#include "structs/mp_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0012E580(void);
/* --- end of declarations from other files --- */

extern EventSlot *D_0019F3B8;
extern u32 D_0019F3BC;
extern EventSlot D_001CA5C8[32];
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0012E580 */
void func_0012E580(void) {
    D_0019F3B8 = 0;
    D_0019F3BC = 0;
    func_0011D534(D_001CA5C8, 0, 0x200);
}
/* localdecomp:end func_0012E580 */
