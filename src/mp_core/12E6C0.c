#include "structs/mp_callback.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0012E6C0(s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012E6C0 */
extern EventSlot *D_0019F3B8;
extern u32 D_0019F3BC;
extern EventSlot D_001CA5C8[32];
#include "cpu.h"

void func_0012E6C0(s32 useDefault, s32 event) {
    EventSlot *table;
    s32 count;
    void *savedGp;

    if (useDefault != 0) {
        table = D_001CA5C8;
        count = 32;
    } else {
        table = D_0019F3B8;
        count = D_0019F3BC;
    }
    savedGp = CpuGetGp();
    if (count > 0) {
        EventSlot *slot = table;
        s32 remaining = count;
        do {
            if (slot->fn != 0) {
                CpuSwapGp(slot->gp);
                slot->fn(event, slot->arg);
            }
            slot++;
        } while (--remaining != 0);
    }
    CpuSwapGp(savedGp);
}
/* localdecomp:end func_0012E6C0 */
