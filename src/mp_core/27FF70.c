#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00280130(void *, s32, s32);
extern void func_00280220(void *, void *, s32);
extern void func_00280158(void *, s32);
extern void func_00280180();
extern void func_00280180(void *, void *, s32);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* Same conversion block as boot_elf 0038CDE8..0038CEAF with the five constants relocated relative to gp. */
LINKER_REMNANT("asm/mp_core/remnants", func_0027FF70);
ASM_FUNC("asm/mp_core/handwritten", func_0027FFC0);
ASM_FUNC("asm/mp_core/handwritten", func_0027FFD0);
ASM_FUNC("asm/mp_core/handwritten", func_0027FFF8);
ASM_FUNC("asm/mp_core/handwritten", func_00280008);
ASM_FUNC("asm/mp_core/handwritten", func_00280030);
ASM_FUNC("asm/mp_core/handwritten", func_00280040);
ASM_FUNC("asm/mp_core/handwritten", func_00280068);
ASM_FUNC("asm/mp_core/handwritten", func_00280078);
ASM_FUNC("asm/mp_core/handwritten", func_00280088);
ASM_FUNC("asm/mp_core/handwritten", func_002800B8);
/* Same accumulator conversion as 00184C40 and boot_elf 0038CF10. */
ASM_FUNC("asm/mp_core/handwritten", func_002800E8);
ASM_FUNC("asm/mp_core/handwritten", func_00280108);
ASM_FUNC("asm/mp_core/handwritten", func_00280130);
ASM_FUNC("asm/mp_core/handwritten", func_00280158);
ASM_FUNC("asm/mp_core/handwritten", func_00280180);
ASM_FUNC("asm/mp_core/handwritten", func_00280220);
