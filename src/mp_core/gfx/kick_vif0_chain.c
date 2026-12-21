#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_kick_vif0_chain(u32);
extern void mp_kick_vif0_chain(u32 a);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_kick_vif0_chain */
extern void func_00280108();
/* mp_kick_vif0_chain: Wait for VIF0 DMA to idle, start the chain at the supplied address and
   wait for it to finish. */
void mp_kick_vif0_chain(u32 chainAddress) {
    while (*(volatile u32 *)0x10008000 & 0x100) {
        func_00280108(0x10);
    }
    *(volatile u32 *)0x10008020 = 0;
    /* The channel takes a physical tag address. Bit 8 of the control register starts DMA. */
    *(volatile u32 *)0x10008030 = chainAddress & 0xFFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
    while (*(volatile u32 *)0x10008000 & 0x100) {
        func_00280108(0x10);
    }
}
/* localdecomp:end mp_kick_vif0_chain */
