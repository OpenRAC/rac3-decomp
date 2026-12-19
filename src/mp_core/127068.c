#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_001271D0();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00127068);
LINKER_REMNANT("asm/mp_core/remnants", func_00127100);
ASM_FUNC("asm/mp_core/handwritten", func_00127108);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001271D0);
