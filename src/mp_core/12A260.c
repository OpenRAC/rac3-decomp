#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A260 */
/* func_0012A260 (boot_elf, 0x6C bytes). MATCH with @ee29 -O2 -G0 (2.9-ee-991111, libkernl).
 * Earlier near miss: the compare temp was $v0 instead of $v1 because the file declares func_0011EE60 void.
 * The permuter showed that an s32 callee (result discarded) gives retail's $v1. The per-function alias
 * func_001262A0_0012A260 keeps the file's void declaration for the other blocks.
 */
extern void func_0012A070(void);
extern s32 func_001262A0_0012A260(s32);
extern s32 func_00126280(s32);
extern s32 D_0019DDA0;
extern u8 D_001C6800[];

u8 *func_0012A260(s32 fd) {
    u8 *p;
    func_0012A070();
    func_001262A0_0012A260(D_0019DDA0);
    if ((u32)fd >= 0x20) {
        func_00126280(D_0019DDA0);
        return 0;
    }
    p = D_001C6800 + (fd << 4);
    func_00126280(D_0019DDA0);
    return p;
}
/* localdecomp:end func_0012A260 */
