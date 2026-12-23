#include "common.h"

/* localdecomp:start func_L39_006095C8 */
/* Ported from rac4-decomp/src/game/004F0BE8.c. */
/* Writes chcr to the control register of the IPU output DMA channel, with the DMA controller
   suspended and interrupts off. */
void func_L39_006095C8(s32 chcr) {
    extern void func_12CD60(void);
    extern void func_12CDB0(void);
    func_12CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    func_12CDB0();
}
/* localdecomp:end func_L39_006095C8 */

/* localdecomp:start func_L39_00609638 */
/* Writes chcr to the control register of the IPU input DMA channel, with the DMA controller
   suspended and interrupts off. */
void func_L39_00609638(s32 chcr) {
    extern s32 func_0012CD60(void);
    extern s32 func_0012CDB0(void);
    func_0012CD60();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B400 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & ~0x10000;
    func_0012CDB0();
}
/* localdecomp:end func_L39_00609638 */
