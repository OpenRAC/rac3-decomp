#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_enter_press_mode.h"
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
extern struct PadPortSlots pad_port_slots[2][4];

/* localdecomp:start func_0012FC78 */
/* Sends button mask 0xFFF to an open pad, probably switching on pressure-sensitive mode. Returns
   the reply, or 0 if the port and slot is not open. */
s32 sce_pad_enter_press_mode(s32 port, s32 slot) {
    if (pad_port_slots[port][slot].open == 0) {
        return 0;
    }
    return sce_pad_set_button_mask(port, slot, 0xFFF);
}
/* localdecomp:end func_0012FC78 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012FCD0);

LINKER_REMNANT("asm/boot_elf/remnants", func_0012FCE0);
