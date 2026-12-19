#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0015EC80(void);
extern s32 func_00152768(void);

/* localdecomp:start func_0015ECC0 */
void func_0015ECC0(s32 *values) {
    u8 i;

    func_0015EC80();
    for (i = 0; i < 16; i++) {
        values[i] = func_00152768();
    }
}
/* localdecomp:end func_0015ECC0 */
