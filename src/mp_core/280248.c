#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00280248(void *, void *, s32, s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00280248);
LINKER_REMNANT("asm/mp_core/remnants", func_00280278);
