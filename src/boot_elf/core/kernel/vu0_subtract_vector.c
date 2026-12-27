#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/vu0_subtract_vector.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/core_types.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012FE78 */
/* VU0 routine that writes the unit vector of the xyz of the vector at a1 to a0, with w set to 0.
   It takes its arguments straight from the registers. */
void vu0_normalize_vector(void) {
    __asm__ __volatile__(
        "sqc2 $vf9, 0($4)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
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
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0012FE78 */

/* localdecomp:start func_0012FED8 */
/* VU0 routine that stores lhs - rhs, all four components, at out. On the way it also overwrites
   the quadword at out+0x30 with whatever VF4 held on entry. */
void vu0_subtract_vector(void *out, void *lhs, void *rhs) {
    __asm__ __volatile__(
        "sq $11, 0x30($4)\n"
        "nop\n"
        "sqc2 $vf4, 0x30($4)\n"
        "nop\n"
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
        "lqc2 $vf5, 0($6)\n"
        "vsub.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0($4)\n"
        : : "r"(out), "r"(lhs), "r"(rhs) : "memory", "$11");
}
/* localdecomp:end func_0012FED8 */

/* localdecomp:start func_0012FF08 */
/* VU0 routine that stores the vector at in multiplied by scale, all four components, at out. */
void vu0_scale_vector_core(void *out, void *in, f32 scale) {
    __asm__ __volatile__(
        "sqc2 $vf6, 0($4)\n"
        "nop\n"
        "lqc2 $vf4, 0($5)\n"
        "mfc1 $8, $f12\n"
        "qmtc2.ni $8, $vf5\n"
        "vmulx.xyzw $vf6, $vf4, $vf5x\n"
        "sqc2 $vf6, 0($4)\n"
    );
}
/* localdecomp:end func_0012FF08 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012FF28);

/* localdecomp:start func_0012FF40 */
/* Writes the 4x4 identity matrix to the 64 bytes at matrix. */
void matrix_unit(void *matrix) {
    __asm__ __volatile__(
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
/* localdecomp:end func_0012FF40 */

ASM_FUNC("asm/boot_elf/handwritten", func_0012FF68);
