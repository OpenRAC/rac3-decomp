#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_dma_send.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"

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

LINKER_REMNANT("asm/boot_elf/remnants", func_0012D930);

/* localdecomp:start func_0012D938 */
typedef struct {
    /* 0x00 */ s32 chcr;
    /* 0x04 */ u8 pad4[0x1C];
    /* 0x20 */ s32 qwc;
    /* 0x24 */ u8 pad24[0xC];
    /* 0x30 */ u32 tadr;
} DmaChannelRegs;
extern void dma_wait_channel(DmaChannelRegs *);
/* Starts a source chain transfer on a DMA channel from the tag at tag_addr, after waiting for
   the channel to be idle. */
void sce_dma_send(DmaChannelRegs *channel, s32 tag_addr) {
    s32 address = dma_scratchpad_address(tag_addr);
    dma_wait_channel(channel);
    if (channel->tadr != 0xFFFFFFFF) {
        channel->tadr = address;
    }
    channel->qwc = 0;
    channel->chcr = (channel->chcr & ~0xC) | 0x105;
}
/* localdecomp:end func_0012D938 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0012D9A0);

LINKER_REMNANT("asm/boot_elf/remnants", func_0012D9B8);

/* localdecomp:start func_0012D9C0 */
/* Stops a DMA channel by clearing the start bit of its control register, with interrupts off and
   the DMA controller suspended. Returns the old register value. */
u32 sceDmaPause(volatile u32 *chcr)
{
    u32 old_chcr;
    u32 enable_bits;
    s32 had_interrupts;
    u32 ctrl;

    had_interrupts = DIntr();
    enable_bits = *(volatile u32 *)0x1000F520;
    if (!(enable_bits & 0x10000)) {
        *(volatile u32 *)0x1000F590 = enable_bits | 0x10000;
    }
    ctrl = *(volatile u32 *)0x1000E000;
    old_chcr = *chcr;
    *chcr = old_chcr & 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = enable_bits;
    if (had_interrupts) {
        EIntr();
    }
    return old_chcr;
}
/* localdecomp:end func_0012D9C0 */

LINKER_REMNANT("asm/boot_elf/nonmatchings/core", func_0012DA58);
