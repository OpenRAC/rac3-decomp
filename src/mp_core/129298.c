#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00129298();
extern void func_001293E0(void *, s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00129298);
ASM_FUNC("asm/mp_core/handwritten", func_001293E0);

/* The cache loop has already returned here, as in boot_elf at 0x121FE4. */
LINKER_REMNANT("asm/mp_core/remnants", func_0012948C);
