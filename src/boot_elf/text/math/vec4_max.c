#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 func_0038D248(void *, void *);
extern void func_0038D200(f32 *, void *, f32);
extern void func_0038D270();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038D198 */
/* The VU0 vector maximum, with the store in the return delay slot. */
void func_0038D198(void *out, void *vec_a, void *vec_b) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "vmax.xyzw $vf1, $vf1, $vf2\n\t"
        "nop\n\t"
        "sqc2 $vf1, 0(%0)"
        : : "r"(out), "r"(vec_a), "r"(vec_b) : "memory");
}
/* localdecomp:end func_0038D198 */

/* localdecomp:start func_0038D1B0 */
/* VU0 macro code is inline asm, as in the original. The assembler moves the
   sqc2 into the jr delay slot, like retail. */
void func_0038D1B0(void *out, void *vec_a, void *vec_b) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%1)\n"
        "lqc2 $vf2, 0(%2)\n"
        "vmini.xyzw $vf1, $vf1, $vf2\n"
        "nop\n"
        "sqc2 $vf1, 0(%0)\n"
        : : "r"(out), "r"(vec_a), "r"(vec_b) : "memory");
}
/* localdecomp:end func_0038D1B0 */

/* localdecomp:start func_0038D1C8 */
/* Stores the component-wise absolute value of the vector at the second argument into the first
   (all four components). */
void func_0038D1C8(void) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0($5)\n"
        "vabs.xyzw $vf1, $vf1\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038D1C8 */

/* localdecomp:start func_0038D1D8 */
/* Linear interpolation of xyz: writes a + (b - a) * t to the first argument, where a and b are
   the second and third arguments and t is the float argument. */
void func_0038D1D8(void) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0($5)\n"
        "mfc1 $5, $f12\n"
        "lqc2 $vf2, 0($6)\n"
        "qmtc2.ni $5, $vf3\n"
        "vaddax.xyz ACC, $vf1, $vf0x\n"
        "vmsubax.xyz ACC, $vf1, $vf3x\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038D1D8 */

/* localdecomp:start func_0038D200 */
/* Writes the xyz of the source vector multiplied by scale to the destination. */
void func_0038D200(f32 * out, void * src, f32 scale) {
    __asm__ __volatile__(
        "mfc1 $at, $f12\n"
        "lqc2 $vf1, 0($5)\n"
        "qmtc2.ni $at, $vf2\n"
        "vmulx.xyz $vf1, $vf1, $vf2x\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038D200 */

/* localdecomp:start func_0038D218 */
/* Multiplies the xyz of the vector at the second argument by the float argument, in place; the
   first argument is not used. */
void func_0038D218(void) {
    __asm__ __volatile__(
        "mfc1 $at, $f12\n"
        "lqc2 $vf1, 0($5)\n"
        "qmtc2.ni $at, $vf2\n"
        "vmulx.xyz $vf1, $vf1, $vf2x\n"
        "sqc2 $vf1, 0($5)\n"
    );
}
/* localdecomp:end func_0038D218 */

/* localdecomp:start func_0038D230 */
/* Writes all four components of src multiplied by scale to out. */
void func_0038D230(void *out, void *src, f32 scale) {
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
/* localdecomp:end func_0038D230 */

ASM_FUNC("asm/boot_elf/handwritten", func_0038D248);

/* localdecomp:start func_0038D270 */
/* Writes the cross product of the third argument's vector with the second's (third x second,
   xyz) to the first argument. */
void func_0038D270(void) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0($5)\n"
        "lqc2 $vf2, 0($6)\n"
        "vopmula.xyz ACC, $vf2, $vf1\n"
        "vopmsub.xyz $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0($4)\n"
    );
}
/* localdecomp:end func_0038D270 */
