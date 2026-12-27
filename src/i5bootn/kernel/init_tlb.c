#include "common.h"
#include "names/i5bootn.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void init_tlb(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_008010F8 */
extern int get_memory_size_i5bootn(void);
extern void init_tlb_i5bootn(void);
extern void func_00801138(void);

/* Sets up the TLB for the size of the memory: 32 MB, or the larger one of a development kit. */
void init_tlb(void) {
    if (get_memory_size_i5bootn() == 0x2000000) {
        func_00801138();
    } else {
        init_tlb_i5bootn();
    }
}
/* localdecomp:end func_008010F8 */

ASM_FUNC("asm/i5bootn/handwritten", func_00801138);

ASM_FUNC("asm/i5bootn/handwritten", func_00801340);
