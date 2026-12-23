#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/dma_ipu_from_set_chcr_mp.h"

/* localdecomp:start func_L39_006095C8 */
/* Ported from rac4-decomp/src/game/004F0BE8.c. */
/* Writes chcr to the control register of the IPU output DMA channel, with the DMA controller
   suspended and interrupts off. */
void dma_ipu_from_set_chcr_mp(s32 chcr) {
    extern void mp_disable_interrupts_short(void);
    extern void mp_enable_interrupts_short(void);
    mp_disable_interrupts_short();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    mp_enable_interrupts_short();
}
/* localdecomp:end func_L39_006095C8 */

/* localdecomp:start func_L39_00609638 */
/* Writes chcr to the control register of the IPU input DMA channel, with the DMA controller
   suspended and interrupts off. */
void dma_ipu_to_set_chcr_mp(s32 chcr) {
    extern s32 mp_disable_interrupts(void);
    extern s32 mp_enable_interrupts(void);
    mp_disable_interrupts();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    mp_enable_interrupts();
}
/* localdecomp:end func_L39_00609638 */
