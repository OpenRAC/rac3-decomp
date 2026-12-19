#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_0019FC48;
extern void *D_001CADC8;
extern void *D_001CADCC;
extern s32 D_001CADD0;
extern s32 func_00138268(void);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* localdecomp:start func_00138190 */
void *func_00138190(void *handler, s32 arg) {
    void *old;
    s32 intr;

    if (D_0019FC48 < 0)
        func_00138268();
    intr = func_0012CD60();
    old = D_001CADC8;
    D_001CADD0 = arg;
    D_001CADC8 = handler;
    CpuStoreGp(&D_001CADCC);
    if (intr)
        func_0012CDB0();
    return old;
}
/* localdecomp:end func_00138190 */
