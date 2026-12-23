#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern s32 DIntr();
extern s32 EIntr();
extern void init_tlb_32mb(void);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_001245A0);

LINKER_REMNANT("asm/boot_elf/remnants", func_00124794);

ASM_FUNC("asm/boot_elf/handwritten", func_001247C0);

ASM_FUNC("asm/boot_elf/handwritten", func_00124920);

ASM_FUNC("asm/boot_elf/handwritten", func_00124970);
