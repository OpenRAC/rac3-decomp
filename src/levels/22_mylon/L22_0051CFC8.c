#include "common.h"
#include "names/levels/frontbin.h"

/* localdecomp:start func_L22_0051CFC8 */
extern void begin_dma_section();

/* Calls `begin_dma_section` (the per-frame effects reset) with 0. */
void func_L22_0051CFC8(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_L22_0051CFC8 */
