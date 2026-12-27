#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void mat4_from_quat_frontbin(void *, void *);
extern void quat_rotate_vec(void *, void *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038D830 */
/* the boot_elf twin `mat4_from_quat_frontbin`'s VU0 block, with the pointers as operands (`front_mat3_from_quat` with
   the fourth row stored from vf0) */
void mat4_from_quat_frontbin(void *in, void *out) {
    __asm__ __volatile__(
        "lqc2 $vf8, 0(%0)\n"
        "vcallms 0xE98\n"
        "vnop\n"
        "sqc2 $vf14, 0(%1)\n"
        "sqc2 $vf15, 16(%1)\n"
        "sqc2 $vf16, 32(%1)\n"
        "sqc2 $vf0, 48(%1)\n"
        : : "r"(in), "r"(out) : "vf8", "vf9", "vf10", "vf11", "vf12", "vf13", "vf14", "vf15", "vf16", "memory");
}
/* localdecomp:end func_0038D830 */

ASM_FUNC("asm/handwritten", func_0038D850);

LINKER_REMNANT("asm/remnants", func_0038D888);

ASM_FUNC("asm/handwritten", func_0038D890);
