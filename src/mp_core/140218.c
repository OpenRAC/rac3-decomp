#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00140308();
extern void func_00140218();
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00140218);
/* Embeds its 0x00FF00FF masks in the code and uses the trapping ADDI with MMI byte operations. */
ASM_FUNC("asm/mp_core/handwritten", func_00140308);
