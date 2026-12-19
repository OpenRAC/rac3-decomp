#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);
/* --- end of declarations from other files --- */

/* EE floating-point accumulator conversion, identical to boot_elf 0038CF10. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C40);
/* ADDA.S and MADD.S use the EE accumulator before CVT.W.S in the return delay slot. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C60);
/* EE accumulator conversion with a second scale and CVT.W.S in the return delay slot. */
ASM_FUNC("asm/mp_core/handwritten", func_00184C80);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00184CA8);
/* localdecomp:start func_00184F08 */
extern char D_2407B8[];
extern s32 func_0011E718(const char *, ...);

/* The unused buffer keeps the original 32-byte frame. */
s32 func_00184F08(s32 failed) {
    char buf[16];

    if (failed != 0) {
        func_0011E718(D_2407B8);
    }
    return 0;
}
/* localdecomp:end func_00184F08 */
ASM_FUNC("asm/mp_core/handwritten", func_00184F30);
ASM_FUNC("asm/mp_core/handwritten", func_00184FF8);
ASM_FUNC("asm/mp_core/handwritten", func_00185108);
LINKER_REMNANT("asm/mp_core/remnants", func_00185178);
ASM_FUNC("asm/mp_core/handwritten", func_00185180);
