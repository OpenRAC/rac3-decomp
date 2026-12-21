#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start vu0_normalize_xyz */
/* vu0_normalize_xyz: Use VU0 to divide the source XYZ vector by its length. Store the unit
 * vector in destination with W cleared. The opening stores precede the source load. */
void vu0_normalize_xyz(void *destination, void *source) {
    __asm__ __volatile__(
        "sqc2 $vf9, 0(%0)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "sqc2 $vf6, 0(%0)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "lqc2 $vf4, 0(%1)\n"
        "vmul.xyz $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        "vsqrt Q, $vf5x\n"
        "vwaitq\n"
        "vaddq.x $vf5, $vf0, Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf5x\n"
        "vsub.xyzw $vf6, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf6, $vf4, Q\n"
        "sqc2 $vf6, 0(%0)\n"
        : : "r"(destination), "r"(source) : "memory");
}
/* localdecomp:end vu0_normalize_xyz */

/* localdecomp:start vu0_scale_vector */
/* vu0_scale_vector: Multiply all four source components by scale in VU0 and store the result
 * in destination. The opening stores also touch destination at offset 0x30. */
void vu0_scale_vector(void *destination, void *source, f32 scale) {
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
/* localdecomp:end vu0_scale_vector */

/* localdecomp:start vu0_identity_matrix */
/* vu0_identity_matrix: Write a four by four identity matrix to destination. The sequence
 * starting at 0x13D5C0 rotates a single one across the four vector lanes. */
void vu0_identity_matrix(void *destination) {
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
/* localdecomp:end vu0_identity_matrix */

ASM_FUNC("asm/mp_core/handwritten", func_0013D5E8);
/* sce_vu0_rot_matrix_z: Rotate the input matrix about Z by the supplied angle and write the
 * output matrix. OpenRAC identifies this assembly entry by its VU0 stand-in. */
ASM_FUNC("asm/mp_core/handwritten", func_0013D660);
/* sce_vu0_rot_matrix_x: Rotate the input matrix about X by the supplied angle and write the
 * output matrix. OpenRAC identifies this assembly entry by its VU0 stand-in. */
ASM_FUNC("asm/mp_core/handwritten", func_0013D708);
ASM_FUNC("asm/mp_core/handwritten", func_0013D7B0);
LINKER_REMNANT("asm/mp_core/remnants", func_0013D858);
