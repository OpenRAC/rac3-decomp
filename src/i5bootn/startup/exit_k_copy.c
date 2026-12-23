#include "common.h"
#include "names/i5bootn.h"
#include "names/variants/i5bootn/startup/exit_k_copy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void exit_with_tlb_reset_i5bootn(int);
/* --- end of declarations from other files --- */

/* declarations of 800488.c's earlier functions (tools/port_from_us.py) */
typedef struct {
    u32 *dst;
    u32 size;
    u32 pad8;
    u32 entry;
} LauncherPayloadRecord;
extern u8 launcher_unpack_buffer[];
extern u8 launcher_packed_payload[];
extern void func_00800160(void *, void *);
extern void func_008026F0(void);
extern u32 launcher_load_payload(void);

/* localdecomp:start func_00800790 */
/* Sony 2.9-ee library code: byte copy. */
int func_00800790(unsigned char *d, unsigned char *s, unsigned int n) {
    unsigned int i;
    for (i = 0; i < n; i++)
        *d++ = *s++;
    return 0;
}
/* localdecomp:end func_00800790 */

/* localdecomp:start func_008007C0 */
/* Sony 2.9-ee library code (sibling call). func_008010F8 is in 8010A8.c. */
extern void func_008010F8(void);
void exit_init_tlb_i5bootn(void) {
    func_008010F8();
}
/* localdecomp:end func_008007C0 */

/* localdecomp:start func_008007C8 */
/* Sony 2.9-ee library code: run `exit_init_tlb_i5bootn`, then the Exit syscall stub `exit_system_call_i5bootn`
   (a sibling call). */
extern void exit_system_call_i5bootn(int);
void exit_with_tlb_reset_i5bootn(int code) {
    exit_init_tlb_i5bootn();
    exit_system_call_i5bootn(code);
}
/* localdecomp:end func_008007C8 */

LINKER_REMNANT("asm/i5bootn/remnants", func_008007F0);
