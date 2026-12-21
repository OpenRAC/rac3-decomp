#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00280920();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_uniform_scale_matrix */
/* mp_uniform_scale_matrix: Write a matrix with scale on the xyz diagonal and one in the
   homogeneous component. */
void mp_uniform_scale_matrix(void *matrix, f32 scale) {
    __asm__ __volatile__(
        ".set push\n\t.set noat\n\t"
        "mfc1 $at, %1\n"
        "qmtc2.ni $at, $vf5\n"
        "vmulx.xyzw $vf1, $vf0, $vf0x\n"
        "vmulx.xyzw $vf2, $vf0, $vf0x\n"
        "vmulx.xyzw $vf3, $vf0, $vf0x\n"
        "vmove.xyzw $vf4, $vf0\n"
        "vaddx.x $vf1, $vf1, $vf5x\n"
        "vaddx.y $vf2, $vf2, $vf5x\n"
        "vaddx.z $vf3, $vf3, $vf5x\n"
        "sqc2 $vf1, 0(%0)\n"
        "sqc2 $vf2, 16(%0)\n"
        "sqc2 $vf3, 32(%0)\n"
        "sqc2 $vf4, 48(%0)\n"
        ".set pop\n"
        : : "r"(matrix), "f"(scale) : "$1", "memory");
}
/* localdecomp:end mp_uniform_scale_matrix */

/* localdecomp:start mp_euler_rows */
/* mp_euler_rows: Convert angles into three rotation rows at out. VU0 program 0xC80 returns them
   in vf20 through vf22. */
void mp_euler_rows(void *out, void *angles) {
    __asm__ __volatile__(
        ".set push\n\t.set noat\n\t"
        ".set noreorder\n"
        "lqc2 $vf1, 0(%1)\n"
        "vcallms 0xC80\n"
        "qmfc2.i $at, $vf20\n"
        "sqc2 $vf20, 0(%0)\n"
        "sqc2 $vf21, 16(%0)\n"
        "sqc2 $vf22, 32(%0)\n"
        ".set reorder\n"
        ".set pop\n"
        : : "r"(out), "r"(angles) : "$1", "memory");
}
/* localdecomp:end mp_euler_rows */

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
