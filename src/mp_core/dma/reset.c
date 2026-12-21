#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sce_dma_reset */
extern s32 mp_dma_channels[];
/* libdma: sceDmaReset; 2.9-ee-991111 */
typedef struct { u8 bytes[0x14]; } DmaDefaults_12D678;

extern void dma_clear_bytes(void *, s32);
extern s32 dma_set_environment_0013AB78(void *);

extern s32 mp_dma_reset_mask[];

/* sce_dma_reset: Reset the selected DMA channels and apply an empty environment. Enable DMA
 * for mode one. Return the previous enable bit. */
s32 sce_dma_reset(s32 mode) {
    DmaDefaults_12D678 defaults;
    s32 wasEnabled;
    s32 index;

    wasEnabled = *(volatile u32 *)0x1000E000 & 1;
    for (index = 0; index < 10; index++) {
        if (mp_dma_reset_mask[index] != 0) {
            u32 *channel = (u32 *)mp_dma_channels[index];
            channel[0x00 / 4] = 0;
            channel[0x30 / 4] = 0;
            channel[0x10 / 4] = 0;
            channel[0x50 / 4] = 0;
            channel[0x40 / 4] = 0;
            channel[0x80 / 4] = 0;
        }
    }
    *(volatile u32 *)0x1000E010 = 0xFF1F;
    *(u32 *)0x1000E010 &= 0xFF1F0000;
    dma_clear_bytes(&defaults, 0x14);
    dma_set_environment_0013AB78(&defaults);
    if (mode == 1) {
        *(volatile u32 *)0x1000E000 |= 1;
    }
    return wasEnabled;
}
/* localdecomp:end sce_dma_reset */

/* localdecomp:start dma_set_environment */
typedef struct {
    u8 stallSource;
    u8 stallDestination;
    u8 fifoDrain;
    u8 releaseCycle;
    u16 express;
    u16 notify;
    u16 skipWords;
    u16 transferWords;
    void *ringBase;
    u32 ringMask;
} DmaEnvironment_12D758;

extern u8 mp_dma_stall_sources[];
extern u8 mp_dma_stall_destinations[];
extern u8 mp_dma_fifo_drains[];
extern DmaEnvironment_12D758 mp_dma_environment;

/* dma_set_environment: Validate environment and apply the DMA stall, FIFO, release cycle and
 * ring settings. Return zero or a negative error identifying the invalid selector. */
s32 dma_set_environment(DmaEnvironment_12D758 *environment)
{
    u32 control;
    u32 priority;
    u32 skipTransfer;
    u32 ringBase;
    u32 ringMask;

    control = *(volatile u32 *)0x1000E000;
    priority = *(volatile u32 *)0x1000E020;
    skipTransfer = *(volatile u32 *)0x1000E030;
    ringBase = *(volatile u32 *)0x1000E050;
    ringMask = *(volatile u32 *)0x1000E040;
    if (environment->stallSource >= 10) {
        return -1;
    }
    if (environment->stallDestination >= 10) {
        return -2;
    }
    if (environment->fifoDrain >= 10) {
        return -3;
    }
    if (environment->releaseCycle >= 7) {
        return -4;
    }
    control = (control & ~0x30) | (mp_dma_stall_sources[environment->stallSource] << 4);
    control = (control & ~0xC0) | (mp_dma_stall_destinations[environment->stallDestination] << 6);
    control = (control & ~0xC) | (mp_dma_fifo_drains[environment->fifoDrain] << 2);
    if (environment->releaseCycle != 0) {
        control |= 2;
        control = (control & ~0x300) | ((environment->releaseCycle - 1) << 8);
    } else {
        control &= ~2;
    }
    priority = (environment->express << 16) | environment->notify;
    skipTransfer = (environment->transferWords << 16) | environment->skipWords;
    ringBase = (u32)environment->ringBase;
    ringMask = environment->ringMask;
    *(volatile u32 *)0x1000E000 = control;
    *(volatile u32 *)0x1000E020 = priority;
    *(volatile u32 *)0x1000E030 = skipTransfer;
    *(volatile u32 *)0x1000E050 = ringBase;
    *(volatile u32 *)0x1000E040 = ringMask;
    mp_dma_environment = *environment;
    return 0;
}
/* localdecomp:end dma_set_environment */

LINKER_REMNANT("asm/mp_core/remnants", func_0013AE30);

/* localdecomp:start mp_sce_dma_send */
typedef struct { s32 control; u8 pad4[0x1C]; s32 quadwordCount; u8 pad24[0xC]; u32 tagAddress; } DmaChannel_12D938;
extern void dma_wait_idle(DmaChannel_12D938 *);
/* mp_sce_dma_send: Wait for channel to become idle and start a send from the tag chain,
 * translating scratchpad addresses. */
void mp_sce_dma_send(DmaChannel_12D938 *channel, s32 chain) {
    s32 address = dma_encode_address(chain);
    dma_wait_idle(channel);
    if (channel->tagAddress != 0xFFFFFFFF) {
        channel->tagAddress = address;
    }
    channel->quadwordCount = 0;
    /* Select chain mode, memory to device direction and the start bit. */
    channel->control = (channel->control & ~0xC) | 0x105;
}
/* localdecomp:end mp_sce_dma_send */

LINKER_REMNANT("asm/mp_core/remnants", func_0013AEA0);

/* localdecomp:start dma_stop_channel */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern int func_0012CD60();
/* dma_stop_channel: Suspend DMA updates while clearing the channel start bit in control.
 * Restore the prior enable and interrupt state and return the old control word. */
u32 dma_stop_channel(volatile u32 *control)
{
    u32 previous;
    u32 enable;
    s32 restoreInterrupts;
    u32 readback;

    restoreInterrupts = func_0012CD60();
    enable = *(volatile u32 *)0x1000F520;
    if (!(enable & 0x10000)) {
        *(volatile u32 *)0x1000F590 = enable | 0x10000;
    }
    readback = *(volatile u32 *)0x1000E000;
    previous = *control;
    *control = previous & 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = enable;
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    return previous;
}
/* localdecomp:end dma_stop_channel */

LINKER_REMNANT("asm/mp_core/remnants", func_0013AF58);
