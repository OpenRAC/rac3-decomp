#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/dma_wait_channel.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern int kprintf();
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012D578 */
extern char dma_sync_timeout_message[];
/* Waits for a DMA channel to finish, given its control register. If it stays busy too long,
   prints a message and pauses the channel. */
void dma_wait_channel(volatile s32 *chcr) {
    extern int kprintf();
    extern u32 sceDmaPause(volatile s32 *);
    s32 spins_left = 0x1000000;
    while (*chcr & 0x100) {
        if (--spins_left < 0) {
            kprintf(dma_sync_timeout_message);
            sceDmaPause(chcr);
        }
    }
}
/* localdecomp:end func_0012D578 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012D5E8);

/* localdecomp:start func_0012D5F0 */
/* Converts a scratchpad address (0x7xxxxxxx) into the form the DMA controller expects, with the
   top bit set; other addresses are returned unchanged. */
u32 dma_scratchpad_address(u32 address) {
    if ((address >> 28) == 7) {
        address &= 0x0FFFFFFF;
        address |= 0x80000000;
    }
    return address;
}
/* localdecomp:end func_0012D5F0 */

/* localdecomp:start func_0012D618 */
/* Zeroes n bytes starting at dst. */
void dma_memclr(void *dst, s32 n)
{
    char *cursor = dst;

    while (--n != -1) {
        *cursor++ = 0;
    }
}
/* localdecomp:end func_0012D618 */
