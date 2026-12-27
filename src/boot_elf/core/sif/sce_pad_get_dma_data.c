#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_get_dma_data.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
extern s32 EIntr(void);
extern int DIntr();
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012F2A0 */


extern struct PadPortSlots pad_port_slots[2][4];
extern void dcache_writeback_aligned_range(void *, void *);

/* Picks the newer of the two 0x80-byte blocks in this port and slot's pad area, by frame
   counter. Copies it to out if out is not null and returns its address in the pad area. */
PadDmaData *sce_pad_get_dma_data(s32 port, s32 slot, PadDmaData *out)
{
    s32 interrupts_were_on;
    PadDmaData *area;
    s32 newest;

    interrupts_were_on = DIntr();
    area = (PadDmaData *)pad_port_slots[port][slot].area;
    dcache_writeback_aligned_range(area, (u8 *)area + 0xFF);
    newest = area[0].frame < area[1].frame;
    if (out != 0) {
        *out = area[newest];
    }
    if (interrupts_were_on == 1) {
        EIntr();
    }
    return &area[newest];
}
/* localdecomp:end func_0012F2A0 */
