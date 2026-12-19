#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012D6D0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D6D0 */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_0012D550(int);
extern u64 func_0012DC60(void);
extern void func_0012D768(u64);

s32 func_0012D6D0(void) {
    s32 r = func_0012CD60();
    u32 v = *(volatile u32 *)0x10001010;

    if (v & 0x80) {
        if (r != 0) {
            func_0012CDB0();
        }
        return 1;
    }
    func_0012D550((int)((v & 0xFFFFF3FF) | 0x80));
    func_0012D768(func_0012DC60());
    if (r != 0) {
        func_0012CDB0();
    }
    return 0;
}
/* localdecomp:end func_0012D6D0 */
