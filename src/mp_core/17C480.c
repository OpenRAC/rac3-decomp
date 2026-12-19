#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017C480(u32);
/* --- end of declarations from other files --- */

extern void func_0017C468(void *, void *, s32);
extern s32 func_00126150(void);
extern s32 func_00125FE0(u32, void (*)(void *, void *, s32), s32);
extern void func_00126180(void);

/* localdecomp:start func_0017C480 */
void func_0017C480(u32 delay) {
    func_00125FE0(delay & 0xFFFF, func_0017C468, func_00126150());
    func_00126180();
}
/* localdecomp:end func_0017C480 */
