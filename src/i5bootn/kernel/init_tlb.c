#include "common.h"
#include "names/i5bootn.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_008010F8(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_008010F8 */
extern int get_memory_size_i5bootn(void);
extern void init_tlb_i5bootn(void);
extern void func_00801138(void);

void func_008010F8(void) {
    if (get_memory_size_i5bootn() == 0x2000000) {
        func_00801138();
    } else {
        init_tlb_i5bootn();
    }
}
/* localdecomp:end func_008010F8 */

ASM_FUNC("asm/i5bootn/handwritten", func_00801138);

ASM_FUNC("asm/i5bootn/handwritten", func_00801340);
