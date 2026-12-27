#include "common.h"
#include "names/i5bootn.h"
#include "structs/weapons_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void exit_with_tlb_reset_i5bootn(int);
/* --- end of declarations from other files --- */

/* declarations of 800488.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_00800790 */
/* Sony 2.9-ee library code: byte copy. */
int exit_k_copy(unsigned char *d, unsigned char *s, unsigned int n) {
    unsigned int i;
    for (i = 0; i < n; i++)
        *d++ = *s++;
    return 0;
}
/* localdecomp:end func_00800790 */

/* localdecomp:start func_008007C0 */
extern void init_tlb(void);
/*
 * Sets the TLB up again before the exit. Sony 2.9-ee library code (sibling call). `init_tlb` is in
 * 8010A8.c.
 */
void exit_init_tlb_i5bootn(void) {
    init_tlb();
}
/* localdecomp:end func_008007C0 */

/* localdecomp:start func_008007C8 */
extern void exit_system_call_i5bootn(int);
/*
 * Sets the TLB up again, then ends the loader. Sony 2.9-ee library code: run
 * `exit_init_tlb_i5bootn`, then the Exit syscall stub `exit_system_call_i5bootn` (a sibling call).
 */
void exit_with_tlb_reset_i5bootn(int code) {
    exit_init_tlb_i5bootn();
    exit_system_call_i5bootn(code);
}
/* localdecomp:end func_008007C8 */

LINKER_REMNANT("asm/i5bootn/remnants", func_008007F0);
