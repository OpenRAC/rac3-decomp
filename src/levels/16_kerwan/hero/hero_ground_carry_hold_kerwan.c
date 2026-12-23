#include "common.h"

/* localdecomp:start func_L16_004DCA98 */
extern s32 D_L16_001DFC40;
__asm__(".extern D_L16_001DFC40, 16");
extern s32 D_L16_001DB03C __attribute__((section(".sdata")));

/* Stores D_L16_001DFC40 (probably the game tick counter) plus value in D_L16_001DB03C, probably
   setting a time that many ticks ahead. */
void func_L16_004DCA98(s32 ticks) {
    D_L16_001DB03C = D_L16_001DFC40 + ticks;
}
/* localdecomp:end func_L16_004DCA98 */
