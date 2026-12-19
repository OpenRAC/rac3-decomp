#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013D568 */
void func_0013D568(void *p, void *q, f32 f) {
    __asm__ __volatile__(
        "sq $11, 0x30($4)\n"
        "nop\n"
        "sqc2 $vf4, 0x30($4)\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
        "mfc1 $8, $f12\n"
        "qmtc2.ni $8, $vf5\n"
        "vmulx.xyzw $vf6, $vf4, $vf5x\n"
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0013D568 */

/* localdecomp:start func_0013D5A8 */
void func_0013D5A8(void *p) {
    __asm__ __volatile__(
        "sqc2 $vf5, 0x30($4)\n"
        "nop\n"
        "sq $6, 0($4)\n"
        "nop\n"
        "sq $9, 0x30($4)\n"
        "nop\n"
        "vsub.xyzw $vf4, $vf0, $vf0\n"
        "vadd.w $vf4, $vf4, $vf0\n"
        "vmr32.xyzw $vf5, $vf4\n"
        "vmr32.xyzw $vf6, $vf5\n"
        "vmr32.xyzw $vf7, $vf6\n"
        "sqc2 $vf4, 0x30($4)\n"
        "sqc2 $vf5, 0x20($4)\n"
        "sqc2 $vf6, 0x10($4)\n"
        "sqc2 $vf7, 0x0($4)\n"
    );
}
/* localdecomp:end func_0013D5A8 */

ASM_FUNC("asm/mp_core/handwritten", func_0013D5E8);
ASM_FUNC("asm/mp_core/handwritten", func_0013D660);
ASM_FUNC("asm/mp_core/handwritten", func_0013D708);
ASM_FUNC("asm/mp_core/handwritten", func_0013D7B0);
LINKER_REMNANT("asm/mp_core/remnants", func_0013D858);
