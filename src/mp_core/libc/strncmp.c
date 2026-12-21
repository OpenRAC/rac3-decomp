#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00120B70(const char *, const char *, u32);
/* --- end of declarations from other files --- */

/* strncmp: Compare two strings up to the byte limit and return their ordering. Environment
 * lookup compares just the key. */
ASM_FUNC("asm/mp_core/handwritten", func_00120B70);
/* mp_strncpy: Copy up to the specified count from source to destination with zero padding and
 * return the destination. */
ASM_FUNC("asm/mp_core/handwritten", func_00120D28);
TEXT_FILL(1);
