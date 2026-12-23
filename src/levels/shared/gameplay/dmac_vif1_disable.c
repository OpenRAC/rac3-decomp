#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_005FD458.c, which this file was cut from */
extern s32 vif1_dma_handler_id_mp;
extern s32 dma_channel15_handler_id_mp;

/* localdecomp:start func_L39_005FD6F8 */
extern s32 vif1_dma_handler_id_mp;
extern s32 dma_channel15_handler_id_mp;
__asm__(".extern D_L39_0024CAE8, 16");
__asm__(".extern D_L39_0024CAEC, 16");
extern void mp_remove_dmac_handler(s32, s32);
extern void mp_mask_dma_interrupt(s32);

/* Disables the VIF1 DMA interrupt and removes the two handlers installed by func_L39_005FD668. */
void func_L39_005FD6F8(void)
{
    if (*(volatile u32 *)0x1000E010 & 0x20000) { /* D_STAT */
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    mp_remove_dmac_handler(1, vif1_dma_handler_id_mp);
    mp_remove_dmac_handler(0xF, dma_channel15_handler_id_mp);
    mp_mask_dma_interrupt(1);
    vif1_dma_handler_id_mp = 0;
    dma_channel15_handler_id_mp = 0;
}
/* localdecomp:end func_L39_005FD6F8 */
