#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 client[0x24];
    void *server;
} Input_190CE8;

extern Input_190CE8 D_001EB760;
extern void func_00129490(s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00129C38(void *, u32, s32);

LINKER_REMNANT("asm/mp_core/remnants", func_00190CE8);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00190CF0);
/* localdecomp:start func_00190DF8 */
s32 func_00190DF8(void) {
    s32 i;

    func_00129490(0);
    func_0011D534(&D_001EB760, 0, 0x28);
    while (1) {
        if (func_00129C38(&D_001EB760, 0x61766973, 0) < 0) {
            while (1) {
            }
        }
        if (D_001EB760.server != 0) {
            break;
        }
        i = 0x10000;
        while (i--) {
        }
    }
    return 0;
}
/* localdecomp:end func_00190DF8 */
