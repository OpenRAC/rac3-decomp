#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_get_state.h"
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

/* localdecomp:start func_0012F470 */
extern struct PadPortSlots pad_port_slots_0012F470[2][4];

/* Returns the pad state of a port and slot (byte 0x70 of the newest block), or 0x63 if it is not
   open. State 6 is reported as 5 while the request state (byte 0x71) is 2, probably meaning a
   request is still running. */
s32 sce_pad_get_state(s32 port, s32 slot)
{
    PadDmaData data;

    if (pad_port_slots_0012F470[port][slot].open == 0) {
        return 0x63;
    }
    sce_pad_get_dma_data(port, slot, &data);
    if (data.pad5C[0x14] == 6) {
        if (data.pad5C[0x15] == 2) {
            return 5;
        }
    }
    return data.pad5C[0x14];
}
/* localdecomp:end func_0012F470 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012F4E8);

/* localdecomp:start func_0012F4F0 */

extern struct PadPortSlots pad_port_slots_12F4F0[2][4];
extern PadDmaData *sce_pad_get_dma_data(s32, s32, PadDmaData *);
extern void sync_dcache_range(void *, void *);

/* Sets the request state (byte 0x71) in the newest pad block of an open port and slot and syncs
   the cache over it, with interrupts disabled. Returns 1, or 0 if the port and slot is not open. */
s32 sce_pad_set_req_state(s32 port, s32 slot, s32 request_state)
{
    s32 interrupts_were_on;
    u8 *area;

    if (pad_port_slots_12F4F0[port][slot].open == 0) {
        return 0;
    }
    interrupts_were_on = DIntr();
    area = (u8 *)sce_pad_get_dma_data(port, slot, 0);
    area[0x71] = request_state;
    sync_dcache_range(area, area + 0x7F);
    if (interrupts_were_on == 1) {
        EIntr();
    }
    return 1;
}
/* localdecomp:end func_0012F4F0 */
