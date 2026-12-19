#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011D430();
extern u8 *func_0011D20C(u8 *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011D1D8 */
s32 func_0011D1D8(s32 r, s32 *pwc, u8 *s, u32 n, s32 *state) {
    s32 dummy;
    s32 ret = 0;
    if (pwc == 0) {
        pwc = &dummy;
    }
    if (s != 0) {
        ret = -1;
        if (n != 0) {
            *pwc = *s;
            ret = *s; ret = ret != 0;
        }
    }
    return ret;
}
/* localdecomp:end func_0011D1D8 */
ASM_FUNC("asm/mp_core/handwritten", func_0011D20C);
ASM_FUNC("asm/mp_core/handwritten", func_0011D2EC);
ASM_FUNC("asm/mp_core/handwritten", func_0011D380);
ASM_FUNC("asm/mp_core/handwritten", func_0011D430);
ASM_FUNC("asm/mp_core/handwritten", func_0011D534);
TEXT_FILL(1);
