#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u64 func_0012DC60(void);
/* --- end of declarations from other files --- */

/* EE timer read and scale, boot_elf 00125820 with the counter relocated. */
ASM_FUNC("asm/mp_core/handwritten", func_0012DC60);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0012DCB0);
