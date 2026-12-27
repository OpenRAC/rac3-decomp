#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_get_req_state.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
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
extern PadDmaData *sce_pad_get_dma_data(s32, s32, PadDmaData *);

/* localdecomp:start func_0012F5A8 */
/* Returns the request state (byte 0x71 of the newest pad block) of a port and slot, or 0 if it
   is not open. */
s32 sce_pad_get_req_state(s32 port, s32 slot) {
    if (pad_port_slots[port][slot].open == 0) {
        return 0;
    }
    return ((u8 *)sce_pad_get_dma_data(port, slot, 0))[0x71];
}
/* localdecomp:end func_0012F5A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012F600);
