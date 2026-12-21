#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void func_00280130(void *, s32, s32);
extern void mp_scale_vector_xyz(f32 *, void *, f32);
extern void mp_cross_product();
extern void func_00280220(void *, void *, s32);
extern void func_00280158(void *, s32);
extern void func_00280248(void *, void *, s32, s32);
extern f32 func_00280380(void *, void *);
extern f32 func_002804C8(f32, f32);
extern f32 func_00280498(f32);
extern void func_00280180();
extern void func_00280180(void *, void *, s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern f32 func_002804B0(f32);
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

ASM_FUNC("asm/mp_core/handwritten", func_00280248);
LINKER_REMNANT("asm/mp_core/remnants", func_00280278);

/* localdecomp:start mp_scale_vector_xyz */
/* mp_scale_vector_xyz: Store src in out with xyz multiplied by scale. Preserve the fourth
   component. */
void mp_scale_vector_xyz(f32 *out, void *src, f32 scale) {
    __asm__ __volatile__(
        ".set noat\n\t"
        "mfc1 $at, %2\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "qmtc2.ni $at, $vf2\n\t"
        "vmulx.xyz $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, 0(%0)\n\t"
        ".set at"
        : : "r"(out), "r"(src), "f"(scale) : "$1", "memory");
}
/* localdecomp:end mp_scale_vector_xyz */

/* localdecomp:start mp_scale_vector_xyzw */
/* mp_scale_vector_xyzw: Multiply all four components of src by scale and store the result in
   out. */
void mp_scale_vector_xyzw(void *out, void *src, f32 scale) {
    __asm__ __volatile__(
        ".set noat\n\t"
        "mfc1 $at, %2\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "qmtc2.ni $at, $vf2\n\t"
        "vmulx.xyzw $vf1, $vf1, $vf2x\n\t"
        "sqc2 $vf1, 0(%0)\n\t"
        ".set at"
        : : "r"(out), "r"(src), "f"(scale) : "$1", "memory");
}
/* localdecomp:end mp_scale_vector_xyzw */

/* EE accumulator dot product, identical to boot_elf 0038D248. */
ASM_FUNC("asm/mp_core/handwritten", func_002802B0);

/* localdecomp:start mp_cross_product */
/* mp_cross_product: Write the xyz cross product of the second vector with the first to out for
   camera basis construction. */
void mp_cross_product(void *out, void *first, void *second) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%1)\n"
        "lqc2 $vf2, 0(%2)\n"
        "vopmula.xyz ACC, $vf2, $vf1\n"
        "vopmsub.xyz $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0(%0)\n"
        : : "r"(out), "r"(first), "r"(second) : "memory");
}
/* localdecomp:end mp_cross_product */

ASM_FUNC("asm/mp_core/handwritten", func_002802F0);
ASM_FUNC("asm/mp_core/handwritten", func_00280320);
ASM_FUNC("asm/mp_core/handwritten", func_00280348);
ASM_FUNC("asm/mp_core/handwritten", func_00280380);
ASM_FUNC("asm/mp_core/handwritten", func_002803B0);
ASM_FUNC("asm/mp_core/handwritten", func_00280400);

/* localdecomp:start mp_transform_direction */
/* mp_transform_direction: Write the linear combination of the first three matrix rows weighted
   by src.xyz to out. Add src.w to the fourth component. */
void mp_transform_direction(void *out, void *src, void *matrix) {
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n"
        "lqc2 $vf1, 0(%2)\n"
        "lqc2 $vf2, 16(%2)\n"
        "lqc2 $vf3, 32(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf5x\n"
        "vmadday.xyzw ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf6, $vf0, $vf5w\n"
        "sqc2 $vf6, 0(%0)\n"
        : : "r"(out), "r"(src), "r"(matrix) : "memory");
}
/* localdecomp:end mp_transform_direction */

ASM_FUNC("asm/mp_core/handwritten", func_00280470);
ASM_FUNC("asm/mp_core/handwritten", func_00280498);
ASM_FUNC("asm/mp_core/handwritten", func_002804B0);
ASM_FUNC("asm/mp_core/handwritten", func_002804C8);
