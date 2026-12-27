#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"

/* localdecomp:start func_L22_0051CFC8 */
extern void begin_dma_section();

/* Calls `begin_dma_section` (the per-frame effects reset) with 0. */
void mylon_begin_dma_section(void) {
    begin_dma_section(0);
}
/* localdecomp:end func_L22_0051CFC8 */
