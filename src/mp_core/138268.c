#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00138268(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00138268 */
extern s32 D_0019FC24_00138268[];
extern s32 D_0019FC48_00138268[];
extern void func_00138210(void);
extern void func_00129018();
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

s32 func_00138268(void) {
    s32 r;
    D_0019FC24_00138268[0] = 1;
    r = func_0012CD60();
    func_00129018(0x80000012, func_00138210, 0);
    if (r != 0) {
        func_0012CDB0();
    }
    D_0019FC24_00138268[0] = 0;
    D_0019FC48_00138268[0] = 1;
    return 1;
}
/* localdecomp:end func_00138268 */
