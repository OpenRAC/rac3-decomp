#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016EA98();
/* --- end of declarations from other files --- */

/* Reads $2, which it never sets, and spins in two nop-padded delay loops. */
ASM_FUNC("asm/mp_core/handwritten", func_0016EA98);
TEXT_FILL(1);
