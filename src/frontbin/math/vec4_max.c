#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE90();
extern void func_0038CE20(f32 *, void *, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038CDB8 */
/* Stores the per-component maximum of the vectors at the second and third arguments into the
   first. */
void func_0038CDB8(void) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0($5)\n"
        "lqc2 $vf2, 0($6)\n"
        "vmax.xyzw $vf1, $vf1, $vf2\n"
        "nop\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038CDB8 */

/* localdecomp:start func_0038CDD0 */
/* Stores the per-component minimum of the vectors a and b in out. */
/* VU0 macro code is inline asm, as in the original. The assembler moves the
   sqc2 into the jr delay slot, like retail. */
void func_0038CDD0(void *out, void *a, void *b) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0(%1)\n"
        "lqc2 $vf2, 0(%2)\n"
        "vmini.xyzw $vf1, $vf1, $vf2\n"
        "nop\n"
        "sqc2 $vf1, 0(%0)\n"
        : : "r"(out), "r"(a), "r"(b) : "memory");
}
/* localdecomp:end func_0038CDD0 */

/* localdecomp:start func_0038CDE8 */
/* Stores the per-component absolute value of the vector at the second argument into the first. */
void func_0038CDE8(void) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0($5)\n"
        "vabs.xyzw $vf1, $vf1\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038CDE8 */

/* localdecomp:start func_0038CDF8 */
/* Linear interpolation: stores a + (b - a) * t into the first argument for x, y and z, where a
   and b are the vectors at the second and third arguments and t is the float argument. w is
   copied from a. */
void func_0038CDF8(void) {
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
/* localdecomp:end func_0038CDF8 */

/* localdecomp:start func_0038CE20 */
/* Stores x, y and z of the vector vec multiplied by scale into out; w is copied from vec. */
void func_0038CE20(f32 * out, void * vec, f32 scale) {
    __asm__ __volatile__(
        "mfc1 $at, $f12\n"
        "lqc2 $vf1, 0($5)\n"
        "qmtc2.ni $at, $vf2\n"
        "vmulx.xyz $vf1, $vf1, $vf2x\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038CE20 */

/* localdecomp:start func_0038CE38 */
/* Multiplies x, y and z of the vector at the second argument by the float argument, in place. */
void func_0038CE38(void) {
    __asm__ __volatile__(
        "mfc1 $at, $f12\n"
        "lqc2 $vf1, 0($5)\n"
        "qmtc2.ni $at, $vf2\n"
        "vmulx.xyz $vf1, $vf1, $vf2x\n"
        "sqc2 $vf1, 0($5)\n"
    );
}
/* localdecomp:end func_0038CE38 */

/* localdecomp:start func_0038CE50 */
/* Stores all four components of the vector at the second argument, multiplied by the float
   argument, into the first. */
void func_0038CE50(void) {
    __asm__ __volatile__(
        "mfc1 $at, $f12\n"
        "lqc2 $vf1, 0($5)\n"
        "qmtc2.ni $at, $vf2\n"
        "vmulx.xyzw $vf1, $vf1, $vf2x\n"
        "sqc2 $vf1, 0($4)\n"
    );
}
/* localdecomp:end func_0038CE50 */

ASM_FUNC("asm/handwritten", func_0038CE68);

/* localdecomp:start func_0038CE90 */
/* Stores the cross product of the vector at the third argument with the one at the second (in
   that order) into the first. */
void func_0038CE90(void) {
    __asm__ __volatile__(
        "lqc2 $vf1, 0($5)\n"
        "lqc2 $vf2, 0($6)\n"
        "vopmula.xyz ACC, $vf2, $vf1\n"
        "vopmsub.xyz $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0($4)\n"
    );
}
/* localdecomp:end func_0038CE90 */
