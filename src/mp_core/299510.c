#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00299510();
extern void func_00299610();
/* --- end of declarations from other files --- */

/* Matches boot 003A9EF8 and frontbin 003A9B40 apart from GP-relative offsets. */
ASM_FUNC("asm/mp_core/handwritten", func_00299510);
ASM_FUNC("asm/mp_core/handwritten", func_00299610);
LINKER_REMNANT("asm/mp_core/remnants", func_00299640);
