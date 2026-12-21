#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
/* --- end of declarations from other files --- */

/* set_tlb_entry: Install an entry in the processor's address translation table. */
ASM_FUNC("asm/mp_core/handwritten", func_0012C988);

/* localdecomp:start runtime_init_tlb */
extern s32 func_001266C0(void);
extern void func_0012C9D8(void);
extern void func_001266D0(void);
/* runtime_init_tlb: Select the translation table initializer for 32 MiB of memory or use the
 * kernel initializer for other sizes. */
void runtime_init_tlb(void) {
    if (func_001266C0() == 0x2000000) {
        func_0012C9D8();
    } else {
        func_001266D0();
    }
}
/* localdecomp:end runtime_init_tlb */

/* mp_init_tlb_32mb: Initialize address translation on the 32 MiB configuration. */
ASM_FUNC("asm/mp_core/handwritten", func_0012C9D8);
TEXT_FILL(13);
ASM_FUNC("asm/mp_core/handwritten", func_0012CC00);
/* disable_interrupts: Disable processor interrupts and return whether the caller should
 * enable them again. */
ASM_FUNC("asm/mp_core/handwritten", func_0012CD60);
/* enable_interrupts: Enable processor interrupts on leaving a critical section. */
ASM_FUNC("asm/mp_core/handwritten", func_0012CDB0);
