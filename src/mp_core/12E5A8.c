#include "structs/mp_callback.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern EventSlot *D_0019F3B8;
extern u32 D_0019F3BC;
extern EventSlot D_001CA5C8[32];
extern s32 func_0012CD60();
extern s32 func_0012CDB0();

LINKER_REMNANT("asm/mp_core/remnants", func_0012E5A8);
/* localdecomp:start func_0012E5B0 */
s32 func_0012E5B0(s32 id, void *fn, void *arg) {
    EventSlot *table;
    u32 count;
    s32 intr;

    if (id < 0) {
        table = D_001CA5C8;
        id &= 0x7FFFFFFF;
        count = 32;
    } else {
        table = D_0019F3B8;
        count = D_0019F3BC;
    }
    if ((u32)id >= count) {
        return 0x80000069;
    }
    intr = func_0012CD60();
    table[id].fn = fn;
    table[id].arg = arg;
    table[id].gp = CpuGetGp();
    if (intr)
        func_0012CDB0();
    return 0;
}
/* localdecomp:end func_0012E5B0 */
