#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_read.h"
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

/* localdecomp:start func_0012F3F8 */
extern struct PadPortSlots pad_port_slots[2][4];
extern void mem_copy(void *, void *, s32);
/* Reads the latest button data of an open pad into dst and returns the number of bytes copied,
   or 0 if the port and slot is not open. */
s32 sce_pad_read(s32 port, s32 slot, void *dst) {
    PadDmaData data;
    if (pad_port_slots[port][slot].open == 0) {
        return 0;
    }
    sce_pad_get_dma_data(port, slot, &data);
    mem_copy(dst, &data, data.unk_60);
    return data.unk_60;
}
/* localdecomp:end func_0012F3F8 */
