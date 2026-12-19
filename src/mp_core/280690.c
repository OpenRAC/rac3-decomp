#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00280920();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00280690);
ASM_FUNC("asm/mp_core/handwritten", func_002808B8);
LINKER_REMNANT("asm/mp_core/remnants", func_002808D8);
ASM_FUNC("asm/mp_core/handwritten", func_002808E0);
ASM_FUNC("asm/mp_core/handwritten", func_00280920);
LINKER_REMNANT("asm/mp_core/remnants", func_00280968);
/* Angle wrap with a second FPU compare in the branch delay slot, boot_elf 0038DE98. */
ASM_FUNC("asm/mp_core/handwritten", func_00280980);
ASM_FUNC("asm/mp_core/handwritten", func_002809C8);
/* Same instruction sequence as the handwritten frontbin routine at 0038DBA0. */
ASM_FUNC("asm/mp_core/handwritten", func_00280A20);
LINKER_REMNANT("asm/mp_core/remnants", func_00280A58);
